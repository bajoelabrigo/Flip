#include "VoxTts.h"

#include "GpuPackageParse.h"
#include "SpeechTail.h"

#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QDebug>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QHostAddress>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkProxy>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSet>
#include <QTcpServer>
#include <QThread>
#include <QTimer>

#include <algorithm>
#include <cmath>
#include <cstring>

#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace drift {

namespace {

constexpr char kBackbone[] = "VoxCPM2-Q8_0.gguf";
constexpr char kProjector[] = "mmproj-VoxCPM2-BF16.gguf";
constexpr int kModelRate = 48000;
constexpr double kFramesPerSecond = 6.25; // a frame is 160 ms
constexpr int kOpenSeconds = 120;    // a slow disk reads 3.6 GB
constexpr int kSilentSeconds = 600;  // without a sound from it, on the processor of an old computer

QString failure(const QString &why)
{
    return QCoreApplication::translate("VoxTts", "The sentence could not be spoken: %1").arg(why);
}

} // namespace

QString resolveVoxModelDir()
{
    const QStringList roots = GpuPackageParse::defaultSearchPaths(QStringLiteral("DRIFT_VOX_MODEL_DIR"), QStringLiteral("models/voxcpm2"),
                                                                  QStringLiteral("vox-tts-model"));
    for (const QString &root : roots) {
        if (QFile::exists(QDir(root).filePath(QLatin1String(kBackbone))) && QFile::exists(QDir(root).filePath(QLatin1String(kProjector))))
            return root;
    }
    return {};
}

QString resolveVoxServer()
{
#ifdef Q_OS_WIN
    const QString name = QStringLiteral("llama-server.exe");
#else
    const QString name = QStringLiteral("llama-server");
#endif
    const QDir app(QCoreApplication::applicationDirPath());
    for (const QString &dir : {qEnvironmentVariable("DRIFT_VOX_SERVER_DIR"), app.filePath(QStringLiteral("voice-engine")),
                               app.filePath(QStringLiteral("../Resources/voice-engine")), app.filePath(QStringLiteral("../lib/voice-engine"))}) {
        if (!dir.isEmpty() && QFile::exists(QDir(dir).filePath(name)))
            return QDir(dir).filePath(name);
    }
    return {};
}

// A QProcess belongs to the thread that started it, and the sentences come from any of the job threads: it
// lives in one of its own, and is asked from there.
struct VoxTts::Impl
{
    QThread thread;
    QObject *home = new QObject;
    QProcess *process = nullptr; // only touched in `thread`
#ifdef Q_OS_WIN
    HANDLE job = nullptr;
#endif
    quint16 port = 0;
    QByteArray key;
    bool open = false;
    // The card could not: not tried again until the app is closed. DRIFT_VOX_DEVICE=cpu leaves it alone.
    bool onProcessor = qEnvironmentVariable("DRIFT_VOX_DEVICE") == QLatin1String("cpu");

    Impl()
    {
        home->moveToThread(&thread);
        thread.start();
    }
    ~Impl()
    {
        close();
        home->deleteLater();
        thread.quit();
        thread.wait();
    }

    template<typename F>
    void there(F &&f)
    {
        QMetaObject::invokeMethod(home, std::forward<F>(f), Qt::BlockingQueuedConnection);
    }

    bool alive()
    {
        bool running = false;
        there([&] { running = process && process->state() == QProcess::Running; });
        return running;
    }

    void close()
    {
        open = false;
        there([this] {
#ifdef Q_OS_WIN
            if (job) {
                TerminateJobObject(job, 0);
                CloseHandle(job);
                job = nullptr;
            }
#endif
            if (!process)
                return;
            if (process->state() != QProcess::NotRunning) {
                process->kill();
                process->waitForFinished(5000);
            }
            delete process;
            process = nullptr;
        });
    }

    bool start(const QString &server, const QString &models)
    {
        close();
        {
            QTcpServer probe;
            if (!probe.listen(QHostAddress::LocalHost))
                return false;
            port = probe.serverPort();
        }
        quint32 noise[8];
        QRandomGenerator::system()->fillRange(noise);
        key = QByteArray(reinterpret_cast<const char *>(noise), sizeof(noise)).toHex();

        const int cores = QThread::idealThreadCount();
        QStringList args{QStringLiteral("-m"), QDir(models).filePath(QLatin1String(kBackbone)),
                         QStringLiteral("-mm"), QDir(models).filePath(QLatin1String(kProjector)),
                         QStringLiteral("--host"), QStringLiteral("127.0.0.1"), QStringLiteral("--port"), QString::number(port),
                         QStringLiteral("--offline"), QStringLiteral("-np"), QStringLiteral("1"),
                         QStringLiteral("-t"), QString::number(std::clamp(cores / 2, 2, 12))};
        // On the card, how much of it goes there is for the program to fit in the memory that is free.
        if (onProcessor)
            args << QStringLiteral("-dev") << QStringLiteral("none") << QStringLiteral("-ngl") << QStringLiteral("0")
                 << QStringLiteral("--no-mmproj-offload") << QStringLiteral("-mmdev") << QStringLiteral("none");
        bool started = false;
        there([&] {
            process = new QProcess(home);
            process->setProcessChannelMode(QProcess::MergedChannels);
            process->setStandardOutputFile(QProcess::nullDevice());
            process->setStandardInputFile(QProcess::nullDevice());
            process->setWorkingDirectory(QFileInfo(server).absolutePath());
            QProcessEnvironment environment = QProcessEnvironment::systemEnvironment();
            // Settings of a llama.cpp the person uses for something else are not for this one.
            const QStringList names = environment.keys();
            for (const QString &name : names) {
                if (name.startsWith(QLatin1String("LLAMA_"), Qt::CaseInsensitive) || name.startsWith(QLatin1String("MTMD_"), Qt::CaseInsensitive))
                    environment.remove(name);
            }
            environment.insert(QStringLiteral("LLAMA_API_KEY"), QString::fromLatin1(key)); // not in the arguments, which others can read
            process->setProcessEnvironment(environment);
#ifdef Q_OS_WIN
            process->setCreateProcessArgumentsModifier([](QProcess::CreateProcessArguments *a) { a->flags |= CREATE_NO_WINDOW; });
#endif
            process->start(server, args);
            started = process->waitForStarted(20000);
#ifdef Q_OS_WIN
            if (!started)
                return;
            // Closed with the app, also when the app falls.
            job = CreateJobObjectW(nullptr, nullptr);
            if (!job)
                return;
            JOBOBJECT_EXTENDED_LIMIT_INFORMATION info{};
            info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
            SetInformationJobObject(job, JobObjectExtendedLimitInformation, &info, sizeof(info));
            if (HANDLE handle = OpenProcess(PROCESS_SET_QUOTA | PROCESS_TERMINATE, FALSE, DWORD(process->processId()))) {
                AssignProcessToJobObject(job, handle);
                CloseHandle(handle);
            }
#endif
        });
        if (!started) {
            close();
            return false;
        }
        for (QDeadlineTimer limit(kOpenSeconds * 1000); !limit.hasExpired();) {
            if (!alive())
                break;
            if (ask(QStringLiteral("/health"), {}, 3000, {}).status == 200) {
                open = true;
                return true;
            }
            QThread::msleep(200);
        }
        close();
        return false;
    }

    struct Answer
    {
        int status = 0; // 0: nobody answered
        bool cancelled = false;
        QByteArray body;
    };

    // progress is told the bytes that came so far; false cancels.
    Answer ask(const QString &path, const QByteArray &json, int silentMs, const std::function<bool(qint64)> &progress)
    {
        QNetworkAccessManager net;
        net.setProxy(QNetworkProxy::NoProxy);
        QNetworkRequest request(QUrl(QStringLiteral("http://127.0.0.1:%1%2").arg(port).arg(path)));
        request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
        request.setRawHeader("Authorization", "Bearer " + key);
        std::unique_ptr<QNetworkReply> reply(json.isEmpty() ? net.get(request) : net.post(request, json));
        Answer answer;
        QEventLoop loop;
        QObject::connect(reply.get(), &QNetworkReply::finished, &loop, &QEventLoop::quit);
        QTimer tick;
        QDeadlineTimer silent(silentMs);
        QObject::connect(reply.get(), &QNetworkReply::readyRead, &loop, [&] {
            answer.body += reply->readAll();
            silent.setRemainingTime(silentMs);
        });
        QObject::connect(&tick, &QTimer::timeout, &loop, [&] {
            if (progress && !progress(answer.body.size())) {
                answer.cancelled = true;
                reply->abort();
            } else if (silent.hasExpired()) {
                reply->abort();
            }
        });
        tick.start(100);
        if (!reply->isFinished())
            loop.exec();
        tick.stop();
        if (answer.cancelled)
            return answer;
        answer.body += reply->readAll();
        if (reply->error() == QNetworkReply::NoError || reply->error() >= QNetworkReply::ContentAccessDenied)
            answer.status = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        return answer;
    }
};

VoxTts::VoxTts() = default;
VoxTts::~VoxTts() = default;

QStringList VoxTts::supportedLanguages()
{
    return {QStringLiteral("ar"), QStringLiteral("da"), QStringLiteral("de"), QStringLiteral("el"), QStringLiteral("en"), QStringLiteral("es"),
            QStringLiteral("fi"), QStringLiteral("fr"), QStringLiteral("he"), QStringLiteral("hi"), QStringLiteral("id"), QStringLiteral("it"),
            QStringLiteral("ja"), QStringLiteral("km"), QStringLiteral("ko"), QStringLiteral("lo"), QStringLiteral("ms"), QStringLiteral("my"),
            QStringLiteral("nl"), QStringLiteral("no"), QStringLiteral("pl"), QStringLiteral("pt"), QStringLiteral("ru"), QStringLiteral("sv"),
            QStringLiteral("sw"), QStringLiteral("th"), QStringLiteral("tl"), QStringLiteral("tr"), QStringLiteral("vi"), QStringLiteral("zh")};
}

bool VoxTts::load(QString *err)
{
    if (!d)
        d = std::make_unique<Impl>();
    if (d->open && d->alive())
        return true;
    const QString models = resolveVoxModelDir();
    if (models.isEmpty()) {
        if (err)
            *err = QCoreApplication::translate("VoxTts", "The natural voice is not installed. Install it in Extras.");
        return false;
    }
    const QString server = resolveVoxServer();
    if (!server.isEmpty()) {
        if (d->start(server, models))
            return true;
        if (!d->onProcessor) {
            d->onProcessor = true;
            if (d->start(server, models))
                return true;
            d->onProcessor = false;
        }
    }
    if (err)
        *err = QCoreApplication::translate("VoxTts", "The natural voice could not be opened. Close other programs that use a lot of memory and try again.");
    return false;
}

void VoxTts::unload()
{
    if (d)
        d->close();
}

QString VoxTts::plainWords(const QString &text)
{
    static const QRegularExpression lead(QStringLiteral("^\\s*[(（]([^)）]*)[)）]\\s*"));
    QString words = text.simplified();
    const QRegularExpressionMatch m = lead.match(words);
    if (m.hasMatch()) // the words are still said, as part of the sentence
        words = (m.captured(1).trimmed() + QStringLiteral(", ") + words.mid(m.capturedEnd())).trimmed();
    return words;
}

QString VoxTts::leadFor(const QString &words, const QString &lang)
{
    if (lang != QLatin1String("es"))
        return {};
    static const QSet<QString> shared = [] {
        const QString list = QStringLiteral(
            "actor actual animal area arena ante base capital carbon central chocolate color come control combine con "
            "crisis criminal cultural dame dice digital dime director doctor don editor elevator error fatal final fine "
            "formal general global habitual honor horror hospital hotel idea ideal individual invisible lame late legal "
            "local mandate mango manual me mental metal miles mate mayor mete moral more motor musical natural normal "
            "no once oral original pan panel particular pasta personal piano pies pine plan plural popular radio red "
            "regular religion real rival sale same sane sensible series sin similar simple social solar solo son superior "
            "tales terror ten tenor total tractor tropical tribunal unas use van virus vine visible visual vital vulgar");
        const QStringList all = list.split(QLatin1Char(' '));
        return QSet<QString>(all.cbegin(), all.cend());
    }();
    static const QRegularExpression first(QStringLiteral("^[^\\p{L}]*(\\p{L}+)"));
    return shared.contains(first.match(words).captured(1).toLower()) ? QStringLiteral("Entonces... ") : QString();
}

size_t VoxTts::findAfterLead(const std::vector<float> &pcm, int sampleRate)
{
    const size_t step = size_t(sampleRate) / 100;
    const size_t frames = std::min(pcm.size() / std::max<size_t>(step, 1), size_t(300));
    std::vector<double> level(frames);
    for (size_t f = 0; f < frames; ++f) {
        double sum = 0.0;
        for (size_t i = f * step; i < (f + 1) * step; ++i)
            sum += double(pcm[i]) * pcm[i];
        level[f] = std::sqrt(sum / double(step));
    }
    const double quiet = frames ? *std::max_element(level.cbegin(), level.cend()) * 0.05 : 0.0;
    size_t spoken = 0, pause = 0;
    for (size_t f = 0; f < frames; ++f) {
        if (level[f] <= quiet) {
            ++pause;
            continue;
        }
        // 120 ms of silence behind 300 ms of voice; the closed lips inside a word are shorter.
        if (spoken >= 30 && pause >= 12)
            return (f - 2) * step;
        ++spoken;
        pause = 0;
    }
    return 0;
}

double VoxTts::longestSeconds(const QString &words, const QString &lang)
{
    // A character of these is a syllable or more.
    const bool dense = lang == QLatin1String("zh") || lang == QLatin1String("ja") || lang == QLatin1String("ko");
    return 3.0 + double(words.size()) * (dense ? 0.45 : 0.16);
}

std::vector<float> VoxTts::halved(const std::vector<float> &pcm48k)
{
    // One sample of every two, through a windowed sinc under 11.4 kHz.
    constexpr int kHalf = 48;
    constexpr double kPi = 3.14159265358979323846;
    constexpr double kCut = 2.0 * 11400.0 / kModelRate;
    static const std::vector<float> weights = [] {
        std::vector<double> w(2 * kHalf + 1);
        double sum = 0.0;
        for (int k = -kHalf; k <= kHalf; ++k) {
            const double sinc = k == 0 ? 1.0 : std::sin(kPi * kCut * k) / (kPi * kCut * k);
            w[size_t(k + kHalf)] = sinc * (0.5 + 0.5 * std::cos(kPi * k / (kHalf + 1)));
            sum += w[size_t(k + kHalf)];
        }
        std::vector<float> out;
        for (const double v : w)
            out.push_back(float(v / sum));
        return out;
    }();
    const qint64 n = qint64(pcm48k.size());
    std::vector<float> out(size_t((n + 1) / 2));
    for (qint64 i = 0; i < qint64(out.size()); ++i) {
        float v = 0.0f;
        for (int k = -kHalf; k <= kHalf; ++k) {
            const qint64 at = i * 2 + k;
            if (at >= 0 && at < n)
                v += pcm48k[size_t(at)] * weights[size_t(k + kHalf)];
        }
        out[size_t(i)] = v;
    }
    return out;
}

QByteArray VoxTts::wav(const std::vector<float> &pcm, int sampleRate)
{
    QByteArray out;
    const auto number = [&out](quint32 v, int bytes) {
        for (int i = 0; i < bytes; ++i)
            out.append(char((v >> (8 * i)) & 0xff));
    };
    const quint32 size = quint32(pcm.size() * 2);
    out.reserve(qsizetype(size) + 44);
    out.append("RIFF");
    number(36 + size, 4);
    out.append("WAVEfmt ");
    number(16, 4);
    number(1, 2); // whole numbers
    number(1, 2); // mono
    number(quint32(sampleRate), 4);
    number(quint32(sampleRate) * 2, 4);
    number(2, 2);
    number(16, 2);
    out.append("data");
    number(size, 4);
    for (const float v : pcm)
        number(quint32(qint32(std::lround(std::clamp(v, -1.0f, 1.0f) * 32767.0f))), 2);
    return out;
}

std::vector<float> VoxTts::synthesize(const QString &text, const QString &lang, const VoxVoice &voice,
                                      const std::function<bool(double)> &progress, QString *err, unsigned variant)
{
    if (voice.recording.size() < size_t(kSampleRate)) {
        if (err)
            *err = QCoreApplication::translate("VoxTts", "The voice's recording is too short.");
        return {};
    }
    const QString words = plainWords(text);
    return read({}, words, lang, &voice, progress, err, variant);
}

std::vector<float> VoxTts::design(const QString &text, const QString &lang, const QString &description,
                                  const std::function<bool(double)> &progress, QString *err, unsigned variant)
{
    const QString words = plainWords(text);
    QString described = description.simplified();
    described.remove(QRegularExpression(QStringLiteral("[()（）]"))); // one would end it early, and the rest be read aloud
    return read(QLatin1Char('(') + described + QLatin1Char(')'), words, lang, nullptr, progress, err, variant);
}

std::vector<float> VoxTts::read(const QString &description, const QString &words, const QString &lang, const VoxVoice *voice,
                                const std::function<bool(double)> &progress, QString *err, unsigned variant)
{
    if (words.isEmpty())
        return {};
    if (!supportedLanguages().contains(lang)) {
        if (err)
            *err = QCoreApplication::translate("VoxTts", "The natural voice does not speak this language: %1").arg(lang);
        return {};
    }
    const QString lead = leadFor(words, lang);
    const double longest = longestSeconds(words, lang);
    const double expected = longest * 0.4; // for the bar: what it usually takes
    QJsonObject body{{QStringLiteral("response_format"), QStringLiteral("pcm")},
                     {QStringLiteral("stream"), true},
                     {QStringLiteral("n_predict"), int(std::ceil((longest + (lead.isEmpty() ? 0.0 : 2.0)) * kFramesPerSecond)) + 8}};
    if (voice)
        body.insert(QStringLiteral("speaker_ref_b64"), QString::fromLatin1(wav(voice->recording, kSampleRate).toBase64()));

    std::vector<float> best;
    // A reading that never ends, or that ends before the words can fit, is said again: the program does not.
    const int kReadings = lead.isEmpty() ? 3 : 5;
    for (int reading = 0; reading < kReadings; ++reading) {
        if (!load(err))
            return {};
        const bool led = !lead.isEmpty() && reading + 1 < kReadings; // the last one, as it comes
        body.insert(QStringLiteral("input"), description + (led ? lead : QString()) + words);
        body.insert(QStringLiteral("seed"), qint64((variant * 31u + unsigned(reading) * 104729u + 1u) & 0x7fffffffu));
        const Impl::Answer said = d->ask(QStringLiteral("/tts"), QJsonDocument(body).toJson(QJsonDocument::Compact), kSilentSeconds * 1000,
                                         [&](qint64 bytes) {
                                             const double seconds = double(bytes) / sizeof(float) / kModelRate;
                                             return !progress || progress(std::min(0.95, seconds / expected));
                                         });
        if (said.cancelled)
            return {};
        if (said.status != 200 || said.body.size() < qsizetype(sizeof(float))) {
            // It fell, most often for want of memory on the card: once more, on the processor.
            if (!d->onProcessor) {
                d->close();
                d->onProcessor = true;
                continue;
            }
            if (!best.empty())
                break;
            if (err)
                *err = failure(words);
            return {};
        }
        std::vector<float> pcm(size_t(said.body.size()) / sizeof(float));
        std::memcpy(pcm.data(), said.body.constData(), pcm.size() * sizeof(float));
        for (float &v : pcm)
            v = std::isfinite(v) ? std::clamp(v, -1.0f, 1.0f) : 0.0f;
        std::vector<float> sound = halved(pcm);
        if (led) {
            const size_t behind = findAfterLead(sound, kSampleRate);
            if (qEnvironmentVariableIsSet("DRIFT_VOX_TRACE"))
                qInfo() << "lead" << reading << words << double(behind) / kSampleRate << double(sound.size()) / kSampleRate;
            if (behind == 0)
                continue;
            sound.erase(sound.begin(), sound.begin() + std::ptrdiff_t(behind));
        }
        const SpeechTail tail = findSpeechTail(sound, kSampleRate);
        sound.resize(std::min(sound.size(), tail.end + size_t(kSampleRate) * 15 / 100));
        const double seconds = double(tail.end) / kSampleRate;
        const bool dense = lang == QLatin1String("zh") || lang == QLatin1String("ja") || lang == QLatin1String("ko");
        const double least = double(words.size()) / (dense ? 11.0 : 26.0); // at the fastest anyone reads
        const size_t from = findSpeechStart(sound, kSampleRate);
        sound.erase(sound.begin(), sound.begin() + std::ptrdiff_t(from));
        if (!tail.droned && seconds >= least && seconds < longest) {
            best = std::move(sound);
            break;
        }
        if (sound.size() > best.size() && seconds < longest)
            best = std::move(sound);
    }
    if (best.empty()) {
        if (err)
            *err = failure(words);
        return {};
    }
    if (progress && !progress(1.0))
        return {};
    return best;
}

} // namespace drift
