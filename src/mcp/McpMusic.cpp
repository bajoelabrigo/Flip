#include "mcp/McpMusic.h"

#include "mcp/McpDispatcher.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/JobRegistry.h"

#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkProxy>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QPointer>
#include <QRandomGenerator>
#include <QStandardPaths>
#include <QThread>
#include <QUrl>
#include <QUrlQuery>

#include <cmath>

namespace drift::mcp {
namespace {

constexpr auto kModelPage = "https://huggingface.co/Comfy-Org/ACE-Music-V1-Flash";
constexpr qint64 kMaxSongBytes = 512ll * 1024 * 1024;

struct Answer
{
    bool ok = false;
    int status = 0;
    QByteArray body;
};

// One request to the ComfyUI on this computer; runs its own small event loop, on any thread.
Answer ask(int port, const QString &path, const QJsonObject &post = {}, int timeoutMs = 20000, const QUrlQuery &query = {})
{
    QUrl url(QStringLiteral("http://127.0.0.1:%1%2").arg(port).arg(path));
    if (!query.isEmpty())
        url.setQuery(query);
    QNetworkAccessManager network;
    network.setProxy(QNetworkProxy::NoProxy);
    QNetworkRequest request(url);
    request.setTransferTimeout(timeoutMs);
    request.setAttribute(QNetworkRequest::RedirectPolicyAttribute, QNetworkRequest::ManualRedirectPolicy);
    if (!post.isEmpty())
        request.setHeader(QNetworkRequest::ContentTypeHeader, QStringLiteral("application/json"));
    QNetworkReply *reply = post.isEmpty() ? network.get(request)
                                          : network.post(request, QJsonDocument(post).toJson(QJsonDocument::Compact));
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    QObject::connect(reply, &QNetworkReply::downloadProgress, reply, [reply](qint64 got, qint64) {
        if (got > kMaxSongBytes)
            reply->abort();
    });
    if (!reply->isFinished())
        loop.exec(QEventLoop::ExcludeUserInputEvents);
    return {reply->error() == QNetworkReply::NoError,
            reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt(), reply->readAll()};
}

QJsonObject json(const Answer &answer)
{
    return QJsonDocument::fromJson(answer.body).object();
}

struct Setup
{
    bool open = false;
    QString checkpoint;
    bool canLower = false;
};

Setup findSetup(int port)
{
    Setup setup;
    const Answer loader = ask(port, QStringLiteral("/object_info/CheckpointLoaderSimple"), {}, 4000);
    setup.open = loader.ok;
    if (!setup.open)
        return setup;
    const QJsonArray names = json(loader).value(QStringLiteral("CheckpointLoaderSimple")).toObject()
                                 .value(QStringLiteral("input")).toObject().value(QStringLiteral("required")).toObject()
                                 .value(QStringLiteral("ckpt_name")).toArray().at(0).toArray();
    for (const QJsonValue &v : names) {
        const QString name = v.toString();
        if (name.contains(QLatin1String("ace_music"), Qt::CaseInsensitive) && name.contains(QLatin1String("flash"), Qt::CaseInsensitive))
            setup.checkpoint = name;
    }
    // An older ComfyUI may have the file and not the pieces that run it.
    if (!setup.checkpoint.isEmpty() && json(ask(port, QStringLiteral("/object_info/TextEncodeAceMusicFlash"), {}, 4000)).isEmpty())
        setup.checkpoint.clear();
    setup.canLower = !json(ask(port, QStringLiteral("/object_info/AudioAdjustVolume"), {}, 4000)).isEmpty();
    return setup;
}

QJsonObject notReady(const Setup &setup)
{
    if (!setup.open)
        return err("no_comfyui", QStringLiteral("ComfyUI is not open on this computer. It is optional: ask the user to open it, "
                                                "or use a song from list_sounds instead."));
    return err("no_model", QStringLiteral("ComfyUI is open but lacks the ACE Music V1 Flash model (6.9 GB, checkpoints folder) or "
                                          "is too old for it: %1. Or use a song from list_sounds.").arg(QLatin1String(kModelPage)));
}

QJsonObject generate(AppController *controller, int port, const QJsonObject &args)
{
    const QString style = args.value(QStringLiteral("style")).toString().trimmed();
    if (style.isEmpty())
        return err("bad_args", QStringLiteral("style is required: describe the sound"));
    const QString lyrics = args.value(QStringLiteral("lyrics")).toString().trimmed();
    const double seconds = args.value(QStringLiteral("seconds")).toDouble(30.0);
    if (!std::isfinite(seconds) || seconds < 5.0 || seconds > 600.0)
        return err("bad_args", QStringLiteral("seconds must be 5 to 600"));
    const qint64 seed = args.contains(QStringLiteral("seed")) ? qint64(args.value(QStringLiteral("seed")).toDouble())
                                                              : qint64(QRandomGenerator::global()->bounded(1u << 30));
    if (seed < 0)
        return err("bad_args", QStringLiteral("seed must not be negative"));
    if (controller->jobRegistry()->hasActive(QStringLiteral("music"), QStringLiteral("music")))
        return err("busy", QStringLiteral("A song is already being made; wait for its get_job"));
    const Setup setup = findSetup(port);
    if (setup.checkpoint.isEmpty())
        return notReady(setup);

    const QDir dir(QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("music")));
    if (!QDir().mkpath(dir.path()))
        return err("internal", QStringLiteral("Could not create the music folder"));
    const QString path = dir.filePath(QStringLiteral("song-%1.flac").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss-zzz"))));
    const QJsonObject graph = musicGraph(setup.checkpoint, style, lyrics, seconds, seed, setup.canLower);

    const auto work = [port, graph, path, seed, seconds](JobContext &job) {
        const Answer sent = ask(port, QStringLiteral("/prompt"), {{QStringLiteral("prompt"), graph}});
        const QString id = json(sent).value(QStringLiteral("prompt_id")).toString();
        if (id.isEmpty()) {
            job.fail(QStringLiteral("comfyui_refused"), QStringLiteral("ComfyUI refused the song: %1").arg(QString::fromUtf8(sent.body.left(600))));
            return;
        }
        QElapsedTimer running;
        int silent = 0;
        while (true) {
            if (job.cancelled()) {
                // Only ours: another program may have its own work in the same queue.
                ask(port, QStringLiteral("/queue"), {{QStringLiteral("delete"), QJsonArray{id}}});
                if (running.isValid())
                    ask(port, QStringLiteral("/interrupt"), {{QStringLiteral("prompt_id"), id}});
                return;
            }
            const Answer answer = ask(port, QStringLiteral("/history/") + id);
            if (!answer.ok) {
                if (++silent > 15) {
                    job.fail(QStringLiteral("no_comfyui"), QStringLiteral("ComfyUI stopped answering"));
                    return;
                }
                QThread::sleep(2);
                continue;
            }
            silent = 0;
            const QJsonObject done = json(answer).value(id).toObject();
            if (!done.isEmpty()) {
                QJsonObject file;
                const QJsonObject outputs = done.value(QStringLiteral("outputs")).toObject();
                for (const QJsonValue &out : outputs) {
                    const QJsonArray audio = out.toObject().value(QStringLiteral("audio")).toArray();
                    if (!audio.isEmpty())
                        file = audio.first().toObject();
                }
                if (file.isEmpty()) {
                    const QJsonObject status = done.value(QStringLiteral("status")).toObject();
                    job.fail(QStringLiteral("comfyui_failed"),
                             QStringLiteral("ComfyUI could not make the song: %1")
                                 .arg(QString::fromUtf8(QJsonDocument(status.value(QStringLiteral("messages")).toArray()).toJson(QJsonDocument::Compact)).right(800)));
                    return;
                }
                QUrlQuery query;
                for (const char *key : {"filename", "subfolder", "type"})
                    query.addQueryItem(QLatin1String(key), QString::fromLatin1(QUrl::toPercentEncoding(file.value(QLatin1String(key)).toString())));
                const Answer song = ask(port, QStringLiteral("/view"), {}, 120000, query);
                QFile save(path);
                if (!song.ok || song.body.isEmpty() || !save.open(QIODevice::WriteOnly) || save.write(song.body) != song.body.size()) {
                    job.fail(QStringLiteral("write_failed"), QStringLiteral("Could not save the song"));
                    return;
                }
                job.succeed({{QStringLiteral("path"), path}, {QStringLiteral("seed"), seed}});
                return;
            }
            if (!running.isValid()) {
                const QJsonArray now = json(ask(port, QStringLiteral("/queue"))).value(QStringLiteral("queue_running")).toArray();
                for (const QJsonValue &v : now) {
                    if (v.toArray().at(1).toString() == id)
                        running.start();
                }
                job.progress(0.02, QStringLiteral("Waiting for ComfyUI"));
            } else {
                // ComfyUI does not say how far it is: about 40 s to load and one second of work per second of song.
                job.progress(std::min(0.95, running.elapsed() / 1000.0 / (40.0 + seconds)), QStringLiteral("Making the music"));
            }
            QThread::msleep(1000);
        }
    };
    const bool place = args.value(QStringLiteral("place")).toBool(true);
    const QPointer<AppController> app(controller);
    const auto done = [app, path, place](const QJsonObject &job) -> QJsonObject {
        if (!app || !job.value(QStringLiteral("ok")).toBool())
            return {};
        McpDispatcher dispatcher(app);
        const QJsonObject imported = dispatcher.applyOne(QStringLiteral("import_media"), {{QStringLiteral("paths"), QJsonArray{path}}});
        const QString asset = imported.value(QStringLiteral("assets")).toArray().at(0).toObject().value(QStringLiteral("id")).toString();
        if (asset.isEmpty())
            return {{QStringLiteral("import_error"), imported}};
        QJsonObject out{{QStringLiteral("asset"), asset}};
        if (place && app->project()->durationUs() > 0)
            out.insert(QStringLiteral("bed"), dispatcher.applyOne(QStringLiteral("add_music_bed"), {{QStringLiteral("asset"), asset}}));
        return out;
    };
    const QString id = controller->jobRegistry()->start(QStringLiteral("music"), QStringLiteral("music"), JobRegistry::Lane::Network, work, done);
    return ok({{QStringLiteral("job_id"), id},
               {QStringLiteral("seed"), seed},
               {QStringLiteral("note"), QStringLiteral("Async: one to four minutes on a graphics card; wait with get_job.")}});
}

} // namespace

QJsonObject musicGraph(const QString &checkpoint, const QString &style, const QString &lyrics, double seconds,
                       qint64 seed, bool canLower)
{
    const auto node = [](const char *type, const QJsonObject &inputs) {
        return QJsonObject{{QStringLiteral("class_type"), QLatin1String(type)}, {QStringLiteral("inputs"), inputs}};
    };
    const auto from = [](const char *id, int output) { return QJsonArray{QLatin1String(id), output}; };
    QJsonObject words{{QStringLiteral("clip"), from("model", 1)}, {QStringLiteral("caption"), style},
                      {QStringLiteral("lyrics"), lyrics}, {QStringLiteral("duration"), seconds}, {QStringLiteral("seed"), seed}};
    QJsonObject score = words;
    score.insert(QStringLiteral("max_abc_tokens"), 8192);
    score.insert(QStringLiteral("plan_mode"), QStringLiteral("generate"));
    words.insert(QStringLiteral("use_abc"), false);
    words.insert(QStringLiteral("plan_mode"), QStringLiteral("use supplied plan"));
    words.insert(QStringLiteral("plan_mode.plan"), from("score", 1));
    words.insert(QStringLiteral("abc"), from("score", 0));
    QJsonObject graph{
        {QStringLiteral("model"), node("CheckpointLoaderSimple", {{QStringLiteral("ckpt_name"), checkpoint}})},
        {QStringLiteral("score"), node("AceMusicFlashGenerateABC", score)},
        {QStringLiteral("words"), node("TextEncodeAceMusicFlash", words)},
        {QStringLiteral("empty"), node("EmptyAceMusicFlashLatentAudio", {{QStringLiteral("seconds"), from("words", 1)}, {QStringLiteral("batch_size"), 1}})},
        {QStringLiteral("none"), node("ConditioningZeroOut", {{QStringLiteral("conditioning"), from("words", 0)}})},
        {QStringLiteral("play"), node("KSampler", {{QStringLiteral("model"), from("model", 0)}, {QStringLiteral("seed"), seed},
                                                    {QStringLiteral("steps"), 15}, {QStringLiteral("cfg"), 1.0},
                                                    {QStringLiteral("sampler_name"), QStringLiteral("ab3")},
                                                    {QStringLiteral("scheduler"), QStringLiteral("simple")},
                                                    {QStringLiteral("denoise"), 1.0}, {QStringLiteral("positive"), from("words", 0)},
                                                    {QStringLiteral("negative"), from("none", 0)}, {QStringLiteral("latent_image"), from("empty", 0)}})},
        {QStringLiteral("sound"), node("VAEDecodeAudio", {{QStringLiteral("samples"), from("play", 0)}, {QStringLiteral("vae"), from("model", 2)}})},
    };
    // Its songs come out a little over full scale.
    if (canLower)
        graph.insert(QStringLiteral("lower"), node("AudioAdjustVolume", {{QStringLiteral("audio"), from("sound", 0)}, {QStringLiteral("volume"), -3}}));
    graph.insert(QStringLiteral("save"), node("SaveAudio", {{QStringLiteral("audio"), from(canLower ? "lower" : "sound", 0)},
                                                             {QStringLiteral("filename_prefix"), QStringLiteral("flip-studio/song")}}));
    return graph;
}

QJsonObject musicOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled)
{
    *handled = tool == QLatin1String("music_status") || tool == QLatin1String("music_generate");
    if (!*handled)
        return {};
    const int port = args.value(QStringLiteral("port")).toInt(8188);
    if (port < 1 || port > 65535)
        return err("bad_args", QStringLiteral("port must be 1 to 65535"));
    if (tool == QLatin1String("music_generate"))
        return generate(controller, port, args);
    const Setup setup = findSetup(port);
    QJsonObject out{{QStringLiteral("ready"), !setup.checkpoint.isEmpty()}, {QStringLiteral("comfyui"), setup.open}};
    if (setup.checkpoint.isEmpty())
        out.insert(QStringLiteral("hint"), notReady(setup).value(QStringLiteral("detail")));
    return ok(out);
}

} // namespace drift::mcp
