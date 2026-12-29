#include "mcp/McpScene.h"

#include "core/Project.h"
#include "engine/FrameSheet.h"
#include "engine/MatteWriter.h"
#include "engine/SceneRenderer.h"
#include "mcp/McpDispatcher.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/JobRegistry.h"

#include <QBuffer>
#include <QDateTime>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPointer>
#include <QStandardPaths>
#include <QtConcurrent>

#include <algorithm>
#include <cmath>
#include <memory>

namespace drift::mcp {
namespace {

constexpr qint64 kMaxCodeBytes = 2 * 1024 * 1024;
constexpr double kMaxSeconds = 600.0;
constexpr int kMaxTimes = 12;

QString readText(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
}

QStringList styles()
{
    QStringList out;
    const QDir examples(QDir(sceneKitDir()).filePath(QStringLiteral("examples")));
    for (const QFileInfo &file : examples.entryInfoList({QStringLiteral("*.js")}, QDir::Files, QDir::Name))
        out.append(file.completeBaseName());
    return out;
}

QJsonObject guide(const QString &style)
{
    const QDir kit(sceneKitDir());
    const QStringList known = styles();
    if (style.isEmpty())
        return ok({{QStringLiteral("guide"), readText(kit.filePath(QStringLiteral("guides/index.md")))},
                   {QStringLiteral("styles"), QJsonArray::fromStringList(known)}});
    if (!known.contains(style))
        return err("not_found", QStringLiteral("style must be one of %1").arg(known.join(QStringLiteral(", "))));
    return ok({{QStringLiteral("style"), style},
               {QStringLiteral("guide"), readText(kit.filePath(QStringLiteral("guides/%1.md").arg(style)))},
               {QStringLiteral("example"), readText(kit.filePath(QStringLiteral("examples/%1.js").arg(style)))}});
}

// Fills `request` from the arguments both preview_scene and render_scene take; the error, or empty.
QJsonObject readRequest(AppController *controller, const QJsonObject &args, SceneRequest *request)
{
    const QString code = args.value(QStringLiteral("code")).toString();
    const QString path = args.value(QStringLiteral("code_path")).toString();
    const QString style = args.value(QStringLiteral("example")).toString();
    if (int(!code.isEmpty()) + int(!path.isEmpty()) + int(!style.isEmpty()) != 1)
        return err("bad_args", QStringLiteral("Pass one of code, code_path or example"));
    if (!style.isEmpty()) {
        if (!styles().contains(style))
            return err("not_found", QStringLiteral("example must be one of %1").arg(styles().join(QStringLiteral(", "))));
        request->code = readText(QDir(sceneKitDir()).filePath(QStringLiteral("examples/%1.js").arg(style))).toUtf8();
    } else if (!path.isEmpty()) {
        const QFileInfo info(path);
        const QString suffix = info.suffix().toLower();
        if (!info.isAbsolute() || !info.isFile() || (suffix != QLatin1String("js") && suffix != QLatin1String("mjs")))
            return err("bad_args", QStringLiteral("code_path must be the absolute path of a .js file"));
        if (info.size() > kMaxCodeBytes)
            return err("bad_args", QStringLiteral("The scene is over 2 MB"));
        request->code = readText(path).toUtf8();
    } else {
        request->code = code.toUtf8();
    }
    if (request->code.size() > kMaxCodeBytes)
        return err("bad_args", QStringLiteral("The scene is over 2 MB"));

    const Project &project = *controller->project();
    request->size = {args.value(QStringLiteral("width")).toInt(project.width()),
                     args.value(QStringLiteral("height")).toInt(project.height())};
    if (request->size.isEmpty())
        request->size = {1080, 1920};
    const auto fits = [](int v) { return v >= 64 && v <= 3840 && v % 2 == 0; };
    if (!fits(request->size.width()) || !fits(request->size.height()))
        return err("bad_args", QStringLiteral("width and height must be even, 64 to 3840"));
    request->data = args.value(QStringLiteral("data")).toObject();
    request->captions = args.value(QStringLiteral("captions")).toBool(true);
    const QJsonObject assets = args.value(QStringLiteral("assets")).toObject();
    for (auto it = assets.begin(); it != assets.end(); ++it) {
        const QString problem = sceneAssetProblem(it.key(), it.value().toString());
        if (!problem.isEmpty())
            return err("bad_args", problem);
        request->assets.insert(it.key(), it.value().toString());
    }
    request->kitDir = sceneKitDir();
    return {};
}

QJsonObject failure(const SceneResult &result)
{
    QJsonObject out = err(result.code.toUtf8().constData(), result.message);
    if (!result.log.isEmpty())
        out.insert(QStringLiteral("log"), QJsonArray::fromStringList(result.log));
    return out;
}

QJsonObject preview(AppController *controller, const QJsonObject &args)
{
    // The wait below runs the event loop, so a second call can arrive before the first is back.
    static bool busy = false;
    if (busy)
        return err("busy", QStringLiteral("Another scene preview is being drawn"));

    SceneRequest request;
    const QJsonObject problem = readRequest(controller, args, &request);
    if (!problem.isEmpty())
        return problem;
    for (const QJsonValue &v : args.value(QStringLiteral("times")).toArray()) {
        const double t = v.toDouble(-1.0);
        if (!std::isfinite(t) || t < 0.0 || t > kMaxSeconds)
            return err("bad_args", QStringLiteral("times are seconds from the start of the scene"));
        request.times.append(t);
    }
    if (request.times.size() > kMaxTimes)
        return err("bad_args", QStringLiteral("At most %1 times").arg(kMaxTimes));
    if (request.times.isEmpty())
        request.times = {0.5, 1.5, 3.0, 4.5};

    QList<framesheet::Tile> tiles;
    const framesheet::Layout layout =
        framesheet::layoutFor(int(request.times.size()), double(request.size.width()) / request.size.height(),
                              args.value(QStringLiteral("cols")).toInt(0),
                              std::min(request.size.width(), 640));
    busy = true;
    QFutureWatcher<SceneResult> watcher;
    QEventLoop loop;
    QObject::connect(&watcher, &QFutureWatcher<SceneResult>::finished, &loop, &QEventLoop::quit);
    watcher.setFuture(QtConcurrent::run([&request, &tiles, &layout]() {
        return renderScene(
            request,
            [&tiles, &layout](int, double t, const QImage &frame) {
                tiles.append({frame.scaled(layout.tile, Qt::KeepAspectRatio, Qt::SmoothTransformation),
                              QStringLiteral("%1s").arg(t, 0, 'f', 2)});
                return true;
            },
            {});
    }));
    if (!watcher.isFinished())
        loop.exec();
    busy = false;
    const SceneResult result = watcher.result();
    if (!result.ok)
        return failure(result);

    QByteArray jpeg;
    QBuffer buffer(&jpeg);
    buffer.open(QIODevice::WriteOnly);
    if (!framesheet::compose(layout, tiles, true).save(&buffer, "JPEG", 85))
        return err("internal", QStringLiteral("Could not encode the picture"));
    QJsonObject meta{{QStringLiteral("ok"), true}, {QStringLiteral("seconds"), result.seconds}};
    if (!result.events.isEmpty())
        meta.insert(QStringLiteral("events"), result.events);
    if (!result.log.isEmpty())
        meta.insert(QStringLiteral("log"), QJsonArray::fromStringList(result.log));
    return {{QStringLiteral("content"),
             QJsonArray{QJsonObject{{QStringLiteral("type"), QStringLiteral("text")},
                                    {QStringLiteral("text"), QString::fromUtf8(QJsonDocument(meta).toJson(QJsonDocument::Compact))}},
                        QJsonObject{{QStringLiteral("type"), QStringLiteral("image")},
                                    {QStringLiteral("mimeType"), QStringLiteral("image/jpeg")},
                                    {QStringLiteral("data"), QString::fromLatin1(jpeg.toBase64())}}}},
            {QStringLiteral("isError"), false}};
}

QJsonObject render(AppController *controller, const QJsonObject &args)
{
    SceneRequest request;
    const QJsonObject problem = readRequest(controller, args, &request);
    if (!problem.isEmpty())
        return problem;
    const int fps = args.value(QStringLiteral("fps")).toInt(std::clamp(controller->project()->fps(), 10, 60));
    if (fps < 10 || fps > 60)
        return err("bad_args", QStringLiteral("fps must be 10 to 60"));
    request.fps = fps;
    request.seconds = args.value(QStringLiteral("seconds")).toDouble(0.0);
    if (!std::isfinite(request.seconds) || request.seconds < 0.0 || request.seconds > kMaxSeconds)
        return err("bad_args", QStringLiteral("seconds must be up to %1").arg(kMaxSeconds));
    if (controller->jobRegistry()->hasActive(QStringLiteral("render_scene"), QStringLiteral("scene")))
        return err("busy", QStringLiteral("A scene is already being rendered; wait for its get_job"));

    QString path = args.value(QStringLiteral("path")).toString();
    if (path.isEmpty()) {
        const QDir dir(QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("scenes")));
        path = dir.filePath(QStringLiteral("scene-%1.mp4").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss-zzz"))));
    } else if (!QFileInfo(path).isAbsolute() || !path.endsWith(QLatin1String(".mp4"), Qt::CaseInsensitive)) {
        return err("bad_args", QStringLiteral("path must be absolute and end in .mp4"));
    }
    if (QFileInfo::exists(path))
        return err("bad_args", QStringLiteral("There is already a file at path"));
    if (!QDir().mkpath(QFileInfo(path).absolutePath()))
        return err("bad_args", QStringLiteral("Could not create the folder of path"));

    const bool place = args.value(QStringLiteral("place")).toBool(true);
    const double at = args.value(QStringLiteral("at")).toDouble(controller->playheadSeconds());
    const auto work = [request, path, fps](JobContext &job) {
        MatteWriter writer;
        QString writeError;
        if (!writer.open(path, request.size, fps, 1, &writeError, MatteWriter::Mode::Video)) {
            job.fail(QStringLiteral("write_failed"), writeError);
            return;
        }
        const SceneResult result = renderScene(
            request, [&](int, double, const QImage &frame) { return writer.writeFrame(frame, &writeError); },
            [&job](double fraction) {
                job.progress(fraction, QStringLiteral("Drawing the scene"));
                return !job.cancelled();
            });
        if (!result.ok || !writeError.isEmpty() || !writer.finish(&writeError)) {
            writer.abort();
            // What the scene wrote to its console is what the agent needs to fix it.
            const QString why = result.ok ? writeError : (QStringList{result.message} + result.log.mid(0, 10)).join(QLatin1Char('\n'));
            job.fail(result.ok || result.code.isEmpty() ? QStringLiteral("write_failed") : result.code, why);
            return;
        }
        // The code goes beside the video, so the scene can be changed and rendered again.
        QFile source(QFileInfo(path).absolutePath() + QLatin1Char('/') + QFileInfo(path).completeBaseName() + QStringLiteral(".js"));
        QJsonObject out{{QStringLiteral("path"), path}, {QStringLiteral("seconds"), result.seconds}, {QStringLiteral("frames"), result.frames}};
        if (!source.exists() && source.open(QIODevice::WriteOnly) && source.write(request.code) == request.code.size())
            out.insert(QStringLiteral("code_path"), source.fileName());
        if (!result.events.isEmpty())
            out.insert(QStringLiteral("events"), result.events);
        if (!result.log.isEmpty())
            out.insert(QStringLiteral("log"), QJsonArray::fromStringList(result.log));
        job.succeed(out);
    };
    const QPointer<AppController> app(controller);
    const auto done = [app, path, place, at](const QJsonObject &job) -> QJsonObject {
        if (!app || !job.value(QStringLiteral("ok")).toBool())
            return {};
        McpDispatcher dispatcher(app);
        const QJsonObject imported = dispatcher.applyOne(QStringLiteral("import_media"), {{QStringLiteral("paths"), QJsonArray{path}}});
        const QString asset = imported.value(QStringLiteral("assets")).toArray().at(0).toObject().value(QStringLiteral("id")).toString();
        if (asset.isEmpty())
            return {{QStringLiteral("import_error"), imported}};
        QJsonObject out{{QStringLiteral("asset"), asset}};
        if (place) {
            const QJsonObject placed = dispatcher.applyOne(QStringLiteral("place_clip"),
                                                           {{QStringLiteral("asset"), asset}, {QStringLiteral("at"), at}});
            if (placed.contains(QStringLiteral("id")))
                out.insert(QStringLiteral("clip"), placed.value(QStringLiteral("id")));
            else
                out.insert(QStringLiteral("place_error"), placed);
        }
        return out;
    };
    const QString id = controller->jobRegistry()->start(QStringLiteral("render_scene"), QStringLiteral("scene"),
                                                         JobRegistry::Lane::Network, work, done);
    return ok({{QStringLiteral("job_id"), id}, {QStringLiteral("path"), path}});
}

} // namespace

QJsonObject sceneOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled)
{
    *handled = tool == QLatin1String("scene_guide") || tool == QLatin1String("preview_scene")
               || tool == QLatin1String("render_scene");
    if (!*handled)
        return {};
    if (sceneKitDir().isEmpty())
        return err("not_installed", QStringLiteral("The scene-kit folder is missing from this installation"));
    if (tool == QLatin1String("scene_guide"))
        return guide(args.value(QStringLiteral("style")).toString());
    if (sceneBrowserPath().isEmpty())
        return err("no_browser", QStringLiteral("Drawing scenes needs Microsoft Edge or Google Chrome installed"));
    return tool == QLatin1String("preview_scene") ? preview(controller, args) : render(controller, args);
}

} // namespace drift::mcp
