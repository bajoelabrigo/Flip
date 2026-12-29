// The Scene tab (0.41): the texts and colours of a video drawn by code, changed without touching the code.
// What it was drawn with is in <video>.scene.json, which render_scene leaves beside the video.
#include "models/AppController.h"

#include "core/Project.h"
#include "mcp/McpDispatcher.h"
#include "models/JobRegistry.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>

namespace {

QString sidecarOf(const QString &video)
{
    return QFileInfo(video).absolutePath() + QLatin1Char('/') + QFileInfo(video).completeBaseName() + QStringLiteral(".scene.json");
}

// "cardTitle" and "card_title" read as "Card title".
QString readable(QString key)
{
    key.replace(QRegularExpression(QStringLiteral("([a-z])([A-Z])")), QStringLiteral("\\1 \\2"));
    key.replace(QLatin1Char('_'), QLatin1Char(' '));
    key = key.toLower();
    if (!key.isEmpty())
        key[0] = key.at(0).toUpper();
    return key;
}

// Every text and colour inside `value`, with where it is. A word that is not for reading (the name of an icon, of a
// gesture, of a file) is told apart by its key or by having no capital, space or sign in it.
void collect(const QJsonValue &value, const QStringList &path, const QString &label, QVariantList *out)
{
    static const QRegularExpression colour(QStringLiteral("^#[0-9a-fA-F]{6}$"));
    static const QRegularExpression code(QStringLiteral("^[a-z0-9_.:/-]*$"));
    static const QStringList names{QStringLiteral("icon"), QStringLiteral("look"), QStringLiteral("style"), QStringLiteral("kind"),
                                   QStringLiteral("sound"), QStringLiteral("image"), QStringLiteral("picture"), QStringLiteral("doing")};
    if (value.isObject()) {
        const QJsonObject object = value.toObject();
        for (auto it = object.begin(); it != object.end(); ++it) {
            if (names.contains(it.key()))
                continue;
            collect(it.value(), path + QStringList{it.key()}, label.isEmpty() ? readable(it.key()) : label + QStringLiteral(" · ") + readable(it.key()), out);
        }
    } else if (value.isArray()) {
        const QJsonArray array = value.toArray();
        for (int i = 0; i < array.size(); ++i)
            collect(array.at(i), path + QStringList{QString::number(i)}, QStringLiteral("%1 %2").arg(label).arg(i + 1), out);
    } else if (value.isString()) {
        const QString text = value.toString();
        const bool isColour = colour.match(text).hasMatch();
        if (!isColour && code.match(text).hasMatch())
            return;
        out->append(QVariantMap{{QStringLiteral("path"), path},
                                {QStringLiteral("label"), label},
                                {QStringLiteral("colour"), isColour},
                                {QStringLiteral("value"), text}});
    }
}

QJsonValue changed(const QJsonValue &in, const QStringList &path, const QString &value)
{
    if (path.isEmpty())
        return value;
    if (in.isArray()) {
        QJsonArray array = in.toArray();
        const int i = path.first().toInt();
        if (i >= 0 && i < array.size())
            array.replace(i, changed(array.at(i), path.mid(1), value));
        return array;
    }
    QJsonObject object = in.toObject();
    if (object.contains(path.first()))
        object.insert(path.first(), changed(object.value(path.first()), path.mid(1), value));
    return object;
}

} // namespace

QString AppController::drawnSceneOf(int trackIndex, int clipIndex) const
{
    if (!isValidClipIndex(trackIndex, clipIndex))
        return {};
    const drift::MediaAsset *asset = m_project.asset(m_project.tracks().at(trackIndex).clips.at(clipIndex).assetId);
    if (!asset || (!asset->path.endsWith(QLatin1String(".mp4"), Qt::CaseInsensitive) && !asset->path.endsWith(QLatin1String(".webm"), Qt::CaseInsensitive)))
        return {};
    const QString sidecar = sidecarOf(asset->path);
    return QFileInfo::exists(sidecar) ? sidecar : QString();
}

QVariantMap AppController::drawnSceneInfo(int trackIndex, int clipIndex) const
{
    QFile file(drawnSceneOf(trackIndex, clipIndex));
    if (file.fileName().isEmpty() || !file.open(QIODevice::ReadOnly))
        return {};
    QVariantList fields;
    collect(QJsonDocument::fromJson(file.readAll()).object().value(QStringLiteral("data")), {}, {}, &fields);
    return {{QStringLiteral("fields"), fields},
            {QStringLiteral("events"), QJsonDocument::fromJson([&] { file.seek(0); return file.readAll(); }()).object().value(QStringLiteral("events")).toArray().size()}};
}

bool AppController::drawnSceneBusy() const
{
    return m_jobs && m_jobs->hasActive(QStringLiteral("render_scene"), QStringLiteral("scene"));
}

bool AppController::updateDrawnScene(int trackIndex, int clipIndex, const QVariantList &changes)
{
    QFile file(drawnSceneOf(trackIndex, clipIndex));
    if (changes.isEmpty() || file.fileName().isEmpty() || !file.open(QIODevice::ReadOnly))
        return false;
    QJsonValue data = QJsonDocument::fromJson(file.readAll()).object().value(QStringLiteral("data"));
    for (const QVariant &change : changes) {
        const QVariantMap one = change.toMap();
        data = changed(data, one.value(QStringLiteral("path")).toStringList(), one.value(QStringLiteral("value")).toString());
    }
    const QJsonObject reply = drift::mcp::McpDispatcher(this).applyOne(
        QStringLiteral("edit_scene"),
        {{QStringLiteral("clip"), m_project.tracks().at(trackIndex).clips.at(clipIndex).id}, {QStringLiteral("data"), data}});
    if (!reply.value(QStringLiteral("ok")).toBool()) {
        setLastMessage(tr("The scene could not be drawn: %1").arg(reply.value(QStringLiteral("detail")).toString()), QStringLiteral("warning"));
        return false;
    }
    const QString id = reply.value(QStringLiteral("job_id")).toString();
    setLastMessage(tr("Drawing the scene again…"), QStringLiteral("info"));
    emit drawnSceneChanged();
    auto *watch = new QObject(this);
    connect(m_jobs, &JobRegistry::jobFinished, watch, [this, watch, id](const QString &finished, bool ok) {
        if (finished != id)
            return;
        watch->deleteLater();
        setLastMessage(ok ? tr("The scene is updated") : tr("The scene could not be drawn"), ok ? QStringLiteral("info") : QStringLiteral("error"));
        emit drawnSceneChanged();
    });
    return true;
}

bool AppController::addDrawnSceneSounds(int trackIndex, int clipIndex)
{
    if (!isValidClipIndex(trackIndex, clipIndex))
        return false;
    const QJsonObject reply = drift::mcp::McpDispatcher(this).applyOne(
        QStringLiteral("add_scene_sounds"), {{QStringLiteral("clip"), m_project.tracks().at(trackIndex).clips.at(clipIndex).id}});
    if (reply.value(QStringLiteral("ok")).toBool()) {
        setLastMessage(tr("Sounds added: %1").arg(reply.value(QStringLiteral("clips")).toArray().size()), QStringLiteral("info"));
        return true;
    }
    setLastMessage(reply.value(QStringLiteral("error")).toString() == QLatin1String("not_installed")
                       ? tr("Install the sound effects first, in Stock")
                       : tr("No sound goes with this scene"),
                   QStringLiteral("warning"));
    return false;
}
