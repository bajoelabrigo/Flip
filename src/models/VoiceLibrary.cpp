#include "VoiceLibrary.h"

#include "AppController.h"
#include "JobRegistry.h"
#include "TtsController.h"
#include "engine/AddonRegistry.h"
#include "engine/AudioFileWriter.h"
#include "engine/GpuPackageParse.h"
#include "engine/MediaProbe.h"
#include "engine/SpeechAudio.h"

#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>
#include <QPointer>
#include <QSet>
#include <QStandardPaths>
#include <QUuid>

#include <algorithm>

namespace {

const QString kNaturalCache = QStringLiteral("voice-natural.bin");
const QString kDefaultId = QStringLiteral("default");
// The extra as it is published («Voz con IA»); the older id is still read for installs made before.
const QString kModelId = QStringLiteral("voz.chatterbox");
const QString kOldModelId = QStringLiteral("tts.chatterbox-multilingual");

QString voicesDir()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation))
        .filePath(QStringLiteral("voices"));
}

const QString kReadyPrefix = QStringLiteral("pack-");

// The recording of the voice that comes with the model: both extras carry it.
QString defaultReference()
{
    for (const QString &dir : {drift::resolveChatterboxModelDir(), drift::resolveQwenTtsModelDir()}) {
        const QString path = dir.isEmpty() ? QString() : QDir(dir).filePath(QStringLiteral("default_voice.wav"));
        if (!path.isEmpty() && QFile::exists(path))
            return path;
    }
    return {};
}

// The built-in voices' references live in the addons; only their encoded cache is kept here.
QString voiceDir(const QString &id)
{
    if (id.isEmpty() || id.contains(QLatin1Char('/')) || id.contains(QLatin1Char('\\')) || id.startsWith(QLatin1Char('.')))
        return {};
    if (id == kDefaultId)
        return QDir(voicesDir()).filePath(QStringLiteral("_default"));
    if (id.startsWith(kReadyPrefix))
        return QDir(voicesDir()).filePath(QLatin1Char('_') + id);
    return QDir(voicesDir()).filePath(id);
}

QString modelVersion()
{
    const drift::addon::InstalledAddon *addon = drift::addon::installedAddon(kModelId);
    if (!addon)
        addon = drift::addon::installedAddon(kOldModelId);
    return addon ? addon->version : QString();
}

QJsonObject readMeta(const QString &dir)
{
    QFile file(QDir(dir).filePath(QStringLiteral("voice.json")));
    if (!file.open(QIODevice::ReadOnly))
        return {};
    return QJsonDocument::fromJson(file.readAll()).object();
}

bool writeMeta(const QString &dir, const QJsonObject &meta)
{
    QFile file(QDir(dir).filePath(QStringLiteral("voice.json")));
    return file.open(QIODevice::WriteOnly | QIODevice::Truncate)
           && file.write(QJsonDocument(meta).toJson(QJsonDocument::Indented)) >= 0;
}

bool writeBytes(const QString &path, const QByteArray &bytes)
{
    QFile file(path);
    return file.open(QIODevice::WriteOnly | QIODevice::Truncate) && file.write(bytes) == bytes.size();
}

constexpr drift::TimeUs kMaxReferenceUs = 20 * drift::kUsPerSecond;

} // namespace

VoiceLibrary::VoiceLibrary(AppController *app, TtsController *tts, QObject *parent)
    : QAbstractListModel(parent)
    , m_app(app)
    , m_tts(tts)
    , m_recorder(this)
{
    connect(&m_recorder, &drift::AudioRecorder::recordingStateChanged, this, &VoiceLibrary::recordingChanged);
    connect(&m_recorder, &drift::AudioRecorder::recordedSecondsChanged, this, &VoiceLibrary::recordingSecondsChanged);
    // A voice takes 20 s at most: the recording stops there by itself, ready to save (past it,
    // the rest was cut without a word).
    connect(&m_recorder, &drift::AudioRecorder::recordedSecondsChanged, this, [this] {
        if (m_recorder.isRecording() && m_recorder.recordedSeconds() >= double(kMaxReferenceUs) / drift::kUsPerSecond)
            m_recorder.pause();
    });
    connect(&m_recorder, &drift::AudioRecorder::audioLevelChanged, this, &VoiceLibrary::levelChanged);
    connect(m_app->m_jobs, &JobRegistry::jobChanged, this, [this](const QString &id) {
        if (id.isEmpty() || id != m_encodeJobId)
            return;
        const QJsonObject job = m_app->m_jobs->job(id);
        m_encodeProgress = job.value(QStringLiteral("progress")).toDouble();
        const QString status = job.value(QStringLiteral("status")).toString();
        if (!status.isEmpty())
            m_encodeStatus = status;
        emit encodeProgressChanged();
    });
    connect(&m_recorder, &drift::AudioRecorder::recordingError, this, &VoiceLibrary::error);

    m_entries.append({kDefaultId, tr("Default"), QStringLiteral("builtin"), {}, true});
    m_entries.append(readyVoices());
    QList<Entry> saved;
    const QDir dir(voicesDir());
    for (const QString &name : dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot)) {
        if (name.startsWith(QLatin1Char('_')))
            continue;
        const QJsonObject meta = readMeta(dir.filePath(name));
        if (meta.value(QStringLiteral("name")).toString().isEmpty()
            || !QFile::exists(dir.filePath(name + QStringLiteral("/reference.flac"))))
            continue;
        saved.append({name, meta.value(QStringLiteral("name")).toString(),
                      meta.value(QStringLiteral("source")).toString(),
                      QDateTime::fromString(meta.value(QStringLiteral("created")).toString(), Qt::ISODate), false});
    }
    std::sort(saved.begin(), saved.end(), [](const Entry &a, const Entry &b) { return a.created < b.created; });
    m_entries.append(saved);
}

QList<VoiceLibrary::Entry> VoiceLibrary::readyVoices() const
{
    struct Ready
    {
        Entry entry;
        int order = 0;
    };
    QList<Ready> found;
    QSet<QString> seen;
    const QStringList roots = GpuPackageParse::defaultSearchPaths(
        QStringLiteral("DRIFT_TTS_VOICES_DIR"), QStringLiteral("tts-voices"), QStringLiteral("tts-voices"));
    for (const QString &root : roots) {
        const QDir dir(root);
        for (const QString &folder : dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name)) {
            const QString path = dir.filePath(folder);
            const QJsonObject meta = readMeta(path);
            const QString reference = QDir(path).filePath(QStringLiteral("reference.flac"));
            const QString name = meta.value(QStringLiteral("name")).toString();
            if (name.isEmpty() || !QFile::exists(reference) || seen.contains(folder))
                continue;
            seen.insert(folder);
            Entry e;
            e.id = kReadyPrefix + folder;
            e.name = name;
            e.source = QStringLiteral("ready");
            e.builtIn = true;
            e.gender = meta.value(QStringLiteral("gender")).toString();
            e.style = meta.value(QStringLiteral("style")).toString();
            e.reference = reference;
            const QString sample = QDir(path).filePath(QStringLiteral("sample.flac"));
            e.sample = QFile::exists(sample) ? sample : reference;
            const QString photo = QDir(path).filePath(QStringLiteral("portrait.jpg"));
            if (QFile::exists(photo))
                e.photo = photo;
            found.append({e, meta.value(QStringLiteral("order")).toInt(found.size())});
        }
    }
    std::stable_sort(found.begin(), found.end(), [](const Ready &a, const Ready &b) { return a.order < b.order; });
    QList<Entry> out;
    for (const Ready &r : std::as_const(found))
        out.append(r.entry);
    return out;
}

QVariantList VoiceLibrary::allVoices() const
{
    QVariantList out;
    for (const Entry &e : m_entries) {
        out.append(QVariantMap{{QStringLiteral("id"), e.id},
                               {QStringLiteral("name"), e.name},
                               {QStringLiteral("builtIn"), e.builtIn},
                               {QStringLiteral("ready"), e.id.startsWith(kReadyPrefix)},
                               {QStringLiteral("gender"), e.gender},
                               {QStringLiteral("style"), e.style},
                               {QStringLiteral("photo"), e.photo.isEmpty() ? QString()
                                                                           : QUrl::fromLocalFile(e.photo).toString()}});
    }
    return out;
}

void VoiceLibrary::reloadReadyVoices()
{
    QList<Entry> next;
    for (const Entry &e : std::as_const(m_entries)) {
        if (e.id == kDefaultId)
            next.append(e);
    }
    next.append(readyVoices());
    for (const Entry &e : std::as_const(m_entries)) {
        if (!e.builtIn)
            next.append(e);
    }
    beginResetModel();
    m_entries = next;
    endResetModel();
}

int VoiceLibrary::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant VoiceLibrary::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_entries.size())
        return {};
    const Entry &e = m_entries.at(index.row());
    switch (role) {
    case IdRole:
        return e.id;
    case NameRole:
    case Qt::DisplayRole:
        return e.name;
    case BuiltInRole:
        return e.builtIn;
    case SourceRole:
        return e.source;
    case CreatedRole:
        return e.created;
    case GenderRole:
        return e.gender;
    case StyleRole:
        return e.style;
    case PhotoRole:
        return e.photo.isEmpty() ? QString() : QUrl::fromLocalFile(e.photo).toString();
    }
    return {};
}

QHash<int, QByteArray> VoiceLibrary::roleNames() const
{
    return {{IdRole, "id"}, {NameRole, "name"}, {BuiltInRole, "builtIn"}, {SourceRole, "source"},
            {CreatedRole, "created"}, {GenderRole, "gender"}, {StyleRole, "style"},
            {PhotoRole, "photo"}};
}

int VoiceLibrary::indexOfId(const QString &id) const
{
    for (int i = 0; i < m_entries.size(); ++i)
        if (m_entries.at(i).id == id)
            return i;
    return -1;
}

QString VoiceLibrary::nameFor(const QString &id) const
{
    const int i = indexOfId(id);
    return i < 0 ? QString() : m_entries.at(i).name;
}

QUrl VoiceLibrary::referenceUrl(const QString &id) const
{
    if (indexOfId(id) < 0)
        return {};
    if (id == kDefaultId) {
        const QString path = defaultReference();
        return path.isEmpty() ? QUrl() : QUrl::fromLocalFile(path);
    }
    if (id.startsWith(kReadyPrefix))
        return QUrl::fromLocalFile(m_entries.at(indexOfId(id)).sample);
    return QUrl::fromLocalFile(QDir(voiceDir(id)).filePath(QStringLiteral("reference.flac")));
}

void VoiceLibrary::setEncoding(bool encoding)
{
    if (m_encoding == encoding)
        return;
    m_encoding = encoding;
    emit encodingChanged();
}

bool VoiceLibrary::writeFlac24k(const QString &path, const std::vector<float> &pcm, QString *err)
{
    drift::AudioFileWriter writer;
    if (!writer.open(path, drift::ChatterboxTts::kSampleRate, 1, err))
        return false;
    if (!writer.writeFrames(pcm.data(), static_cast<int>(pcm.size()), err)) {
        writer.abort();
        return false;
    }
    return writer.finish(err);
}

void VoiceLibrary::addFromMedia(const QString &path, double inSeconds, double outSeconds, const QString &name)
{
    addVoice(path, inSeconds, outSeconds, name, QStringLiteral("clip"), false);
}

void VoiceLibrary::addFromFile(const QString &path, const QString &name)
{
    addVoice(path, 0.0, -1.0, name, QStringLiteral("file"), false);
}

void VoiceLibrary::addVoice(const QString &mediaPath, double inSeconds, double outSeconds, const QString &name,
                            const QString &source, bool removeSource)
{
    struct Outcome
    {
        QString error;
        QDateTime created;
    };
    const QUrl url(mediaPath);
    const QString path = url.isLocalFile() ? url.toLocalFile() : mediaPath;
    const QString trimmed = name.trimmed();
    if (m_encoding) {
        emit error(tr("Another voice is still being prepared"));
        return;
    }
    if (trimmed.isEmpty() || path.isEmpty()) {
        emit error(tr("A voice needs a name and a recording"));
        return;
    }
    const QString id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    const QDateTime created = QDateTime::currentDateTimeUtc();
    auto outcome = std::make_shared<Outcome>();
    setEncoding(true);
    m_encodeProgress = 0.0;
    m_encodeStatus = tr("Reading the recording…");
    emit encodeProgressChanged();
    const QPointer<VoiceLibrary> self(this);
    TtsController *tts = m_tts;
    m_encodeJobId = m_app->m_jobs->start(
        QStringLiteral("voice-encode"), QStringLiteral("chatterbox"), JobRegistry::Lane::Model,
        [=](JobContext &ctx) {
            ctx.progress(0.05, QCoreApplication::translate("VoiceLibrary", "Reading the recording…"));
            drift::TimeUs inUs = drift::secondsToUs(qMax(0.0, inSeconds));
            drift::TimeUs outUs = outSeconds < 0 ? MediaProbe::probe(path).durationUs
                                                  : drift::secondsToUs(outSeconds);
            outUs = qMin(outUs, inUs + kMaxReferenceUs);
            const std::vector<float> pcm = drift::readMono(path, inUs, outUs, drift::ChatterboxTts::kSampleRate);
            if (removeSource)
                QFile::remove(path);
            if (pcm.size() < static_cast<size_t>(kMinReferenceSeconds * drift::ChatterboxTts::kSampleRate)) {
                outcome->error = QObject::tr("The voice sample must be at least %1 seconds of speech")
                                     .arg(static_cast<int>(kMinReferenceSeconds));
                return ctx.fail(QStringLiteral("bad_args"), outcome->error);
            }
            if (ctx.cancelled())
                return;
            const QString dir = voiceDir(id);
            QString err;
            QDir().mkpath(dir);
            ctx.progress(0.2, QCoreApplication::translate("VoiceLibrary", "Loading voice model…"));
            if (!tts->ensureLoaded(&err)) {
                outcome->error = err;
                return ctx.fail(QStringLiteral("internal"), err);
            }
            ctx.progress(0.7, QCoreApplication::translate("VoiceLibrary", "Learning the voice…"));
            const bool natural = tts->naturalSpeaks();
            QByteArray prepared;
            if (natural) {
                if (const auto voice = tts->naturalEngine().encodeVoice(pcm, &err))
                    prepared = voice->serialize();
            } else if (const auto voice = tts->engine().encodeVoice(pcm, &err)) {
                prepared = voice->serialize();
            }
            if (prepared.isEmpty()) {
                outcome->error = err;
                return ctx.fail(QStringLiteral("internal"), err);
            }
            if (!writeFlac24k(QDir(dir).filePath(QStringLiteral("reference.flac")), pcm, &err)
                || !writeBytes(QDir(dir).filePath(natural ? kNaturalCache : QStringLiteral("conditioning.bin")), prepared)
                || !writeMeta(dir, {{QStringLiteral("name"), name.trimmed()},
                                    {QStringLiteral("created"), created.toString(Qt::ISODate)},
                                    {QStringLiteral("source"), source},
                                    {QStringLiteral("modelId"), kModelId},
                                    {QStringLiteral("modelVersion"), modelVersion()}})) {
                outcome->error = err.isEmpty() ? QObject::tr("Could not save the voice") : err;
                return ctx.fail(QStringLiteral("internal"), outcome->error);
            }
            ctx.succeed({});
        },
        [self, id, trimmed, source, created, outcome](const QJsonObject &job) {
            if (!self)
                return QJsonObject{};
            self->m_encodeJobId.clear();
            self->setEncoding(false);
            if (!job.value(QStringLiteral("ok")).toBool()) {
                QDir(voiceDir(id)).removeRecursively();
                if (job.value(QStringLiteral("error")).toObject().value(QStringLiteral("code")).toString()
                    != QLatin1String("cancelled"))
                    emit self->error(outcome->error.isEmpty() ? VoiceLibrary::tr("Could not prepare the voice") : outcome->error);
                return QJsonObject{};
            }
            const int row = self->m_entries.size();
            self->beginInsertRows({}, row, row);
            self->m_entries.append({id, trimmed, source, created, false});
            self->endInsertRows();
            emit self->voiceAdded(id);
            return QJsonObject{};
        });
}

void VoiceLibrary::rename(const QString &id, const QString &name)
{
    const int row = indexOfId(id);
    const QString trimmed = name.trimmed();
    if (row < 0 || m_entries.at(row).builtIn || trimmed.isEmpty())
        return;
    const QString dir = voiceDir(id);
    QJsonObject meta = readMeta(dir);
    meta.insert(QStringLiteral("name"), trimmed);
    writeMeta(dir, meta);
    m_entries[row].name = trimmed;
    emit dataChanged(index(row), index(row), {NameRole, Qt::DisplayRole});
}

void VoiceLibrary::remove(const QString &id)
{
    const int row = indexOfId(id);
    if (row < 0 || m_entries.at(row).builtIn)
        return;
    QDir(voiceDir(id)).removeRecursively();
    beginRemoveRows({}, row, row);
    m_entries.removeAt(row);
    endRemoveRows();
}

void VoiceLibrary::startRecording()
{
    if (m_recorder.isRecording() || m_app->m_audioRecorder.isRecording()) {
        emit error(tr("A recording is already in progress"));
        return;
    }
    const QString deviceName = m_app->m_audioRecorder.currentDeviceName();
    for (const QVariant &d : m_app->m_audioRecorder.availableDevices()) {
        const QVariantMap device = d.toMap();
        if (device.value(QStringLiteral("name")).toString() == deviceName) {
            m_recorder.selectDevice(device.value(QStringLiteral("id")).toString());
            break;
        }
    }
    m_recorder.setGain(m_app->m_audioRecorder.gain());
    m_recordingPath = QDir(QStandardPaths::writableLocation(QStandardPaths::TempLocation))
                          .filePath(QStringLiteral("drift-voice-%1.flac")
                                        .arg(QUuid::createUuid().toString(QUuid::Id128).left(8)));
    QString err;
    if (!m_recorder.startRecording(-1, m_recordingPath, &err))
        emit error(err.isEmpty() ? tr("Failed to start audio recording") : err);
}

void VoiceLibrary::stopRecordingAndAdd(const QString &name)
{
    if (!m_recorder.isRecording())
        return;
    drift::TimeUs durationUs = 0;
    const QString path = m_recorder.stopRecording(&durationUs);
    if (path.isEmpty())
        return;
    if (durationUs < drift::secondsToUs(kMinReferenceSeconds)) {
        QFile::remove(path);
        emit error(tr("The recording is too short: record at least %1 seconds").arg(static_cast<int>(kMinReferenceSeconds)));
        return;
    }
    addVoice(path, 0.0, -1.0, name, QStringLiteral("mic"), true);
}

void VoiceLibrary::cancelEncoding()
{
    if (!m_encodeJobId.isEmpty())
        m_app->m_jobs->cancel(m_encodeJobId);
}

void VoiceLibrary::cancelRecording()
{
    if (m_recorder.isRecording())
        m_recorder.cancelRecording();
}

std::optional<SpeechVoice> VoiceLibrary::conditioning(const QString &id, QString *err)
{
    const QString voiceId = id.isEmpty() ? kDefaultId : id;
    const QString dir = voiceDir(voiceId);
    QString reference;
    if (dir.isEmpty()) {
        *err = QCoreApplication::translate("VoiceLibrary", "Unknown voice");
        return std::nullopt;
    }
    if (voiceId == kDefaultId) {
        reference = defaultReference();
        QDir().mkpath(dir);
    } else if (voiceId.startsWith(kReadyPrefix)) {
        const int row = indexOfId(voiceId);
        if (row >= 0)
            reference = m_entries.at(row).reference;
        QDir().mkpath(dir);
    } else {
        reference = QDir(dir).filePath(QStringLiteral("reference.flac"));
    }
    if (reference.isEmpty() || !QFile::exists(reference)) {
        *err = QCoreApplication::translate("VoiceLibrary", "The reference recording for this voice is missing");
        return std::nullopt;
    }

    if (m_tts->naturalSpeaks()) {
        // The same file whatever the version: it carries its own, and the network that makes it does not change.
        const QString cachePath = QDir(dir).filePath(kNaturalCache);
        QFile file(cachePath);
        if (file.open(QIODevice::ReadOnly)) {
            if (auto cached = drift::QwenVoice::deserialize(file.readAll()))
                return SpeechVoice{{}, std::move(*cached)};
        }
        const std::vector<float> pcm = drift::readMono(reference, 0, kMaxReferenceUs, drift::QwenTts::kSampleRate);
        if (pcm.empty()) {
            *err = QCoreApplication::translate("VoiceLibrary", "Could not read the reference recording");
            return std::nullopt;
        }
        if (!m_tts->ensureLoaded(err))
            return std::nullopt;
        auto fresh = m_tts->naturalEngine().encodeVoice(pcm, err);
        if (!fresh)
            return std::nullopt;
        file.close();
        writeBytes(cachePath, fresh->serialize());
        return SpeechVoice{{}, std::move(*fresh)};
    }

    const QString version = modelVersion();
    QJsonObject meta = readMeta(dir);
    const QString cachePath = QDir(dir).filePath(QStringLiteral("conditioning.bin"));
    if (meta.value(QStringLiteral("modelVersion")).toString() == version && QFile::exists(cachePath)) {
        QFile file(cachePath);
        if (file.open(QIODevice::ReadOnly)) {
            if (auto cached = drift::VoiceConditioning::deserialize(file.readAll()))
                return SpeechVoice{std::move(*cached), {}};
        }
    }

    if (!m_tts->ensureLoaded(err))
        return std::nullopt;
    const std::vector<float> pcm = drift::readMono(reference, 0, kMaxReferenceUs, drift::ChatterboxTts::kSampleRate);
    if (pcm.empty()) {
        *err = QCoreApplication::translate("VoiceLibrary", "Could not read the reference recording");
        return std::nullopt;
    }
    auto fresh = m_tts->engine().encodeVoice(pcm, err);
    if (!fresh)
        return std::nullopt;
    if (writeBytes(cachePath, fresh->serialize())) {
        meta.insert(QStringLiteral("modelId"), kModelId);
        meta.insert(QStringLiteral("modelVersion"), version);
        writeMeta(dir, meta);
    }
    return SpeechVoice{std::move(*fresh), {}};
}
