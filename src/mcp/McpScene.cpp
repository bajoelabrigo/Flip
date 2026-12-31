#include "mcp/McpScene.h"

#include "core/Project.h"
#include "engine/FrameSheet.h"
#include "core/Transcript.h"
#include "engine/MatteWriter.h"
#include "engine/MediaWaveform.h"
#include "engine/SceneRenderer.h"
#include "engine/SoundEffectCatalog.h"
#include "mcp/McpDispatcher.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"
#include "models/JobRegistry.h"
#include "models/McpController.h"

#include <QRectF>
#include <QBuffer>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPainter>
#include <QPointer>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QStorageInfo>
#include <QtConcurrent>

#include <algorithm>
#include <cmath>
#include <functional>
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

// Guides that are not a style but serve several: light, physics, directing.
QStringList guideTopics()
{
    QStringList out;
    const QStringList known = styles();
    const QDir guides(QDir(sceneKitDir()).filePath(QStringLiteral("guides")));
    for (const QFileInfo &file : guides.entryInfoList({QStringLiteral("*.md")}, QDir::Files, QDir::Name)) {
        const QString name = file.completeBaseName();
        if (name != QLatin1String("index") && !known.contains(name))
            out.append(name);
    }
    return out;
}

QJsonObject guide(const QString &style)
{
    const QDir kit(sceneKitDir());
    const QStringList known = styles();
    const QStringList topics = guideTopics();
    if (style.isEmpty())
        return ok({{QStringLiteral("guide"), readText(kit.filePath(QStringLiteral("guides/index.md")))},
                   {QStringLiteral("styles"), QJsonArray::fromStringList(known)},
                   {QStringLiteral("topics"), QJsonArray::fromStringList(topics)}});
    if (topics.contains(style))
        return ok({{QStringLiteral("topic"), style},
                   {QStringLiteral("guide"), readText(kit.filePath(QStringLiteral("guides/%1.md").arg(style)))}});
    if (!known.contains(style))
        return err("not_found", QStringLiteral("style must be one of %1").arg((known + topics).join(QStringLiteral(", "))));
    return ok({{QStringLiteral("style"), style},
               {QStringLiteral("guide"), readText(kit.filePath(QStringLiteral("guides/%1.md").arg(style)))},
               {QStringLiteral("example"), readText(kit.filePath(QStringLiteral("examples/%1.js").arg(style)))}});
}

// Every line of the guides and of the kit's own notes that has the words asked for, the ones with most of them first.
QJsonObject guideSearch(const QString &query)
{
    const QStringList words = query.toLower().split(QRegularExpression(QStringLiteral("[^\\p{L}\\p{N}]+")), Qt::SkipEmptyParts);
    if (words.isEmpty())
        return err("bad_args", QStringLiteral("search needs a word"));
    // The word itself counts far more than one that only begins with it: "wind" is not "window".
    QList<QRegularExpression> whole;
    for (const QString &word : words)
        whole.append(QRegularExpression(QStringLiteral("(?<![\\p{L}\\p{N}])%1(?:s|ing|ed)?(?![\\p{L}\\p{N}])").arg(QRegularExpression::escape(word)), QRegularExpression::UseUnicodePropertiesOption));
    struct Found { int score; QString where; QString text; };
    QList<Found> found;
    const QDir kit(sceneKitDir());
    for (const auto &[folder, pattern] : {std::pair{QStringLiteral("guides"), QStringLiteral("*.md")}, std::pair{QStringLiteral("kit"), QStringLiteral("*.js")}}) {
        const QDir dir(kit.filePath(folder));
        for (const QFileInfo &file : dir.entryInfoList({pattern}, QDir::Files, QDir::Name)) {
            const bool code = file.suffix() == QLatin1String("js");
            const QStringList lines = readText(file.filePath()).split(QLatin1Char('\n'));
            for (int i = 0; i < lines.size(); ++i) {
                // Of the code, only its notes and the first line of what it offers.
                const QString line = lines.at(i).trimmed();
                if (line.isEmpty() || line.contains(QLatin1String("scene_guide({search")) || (code && !line.startsWith(QLatin1String("//")) && !line.startsWith(QLatin1String("export"))))
                    continue;
                const QString low = line.left(1200).toLower();
                int score = 0;
                for (int w = 0; w < words.size(); ++w)
                    score += low.contains(whole.at(w)) ? 4 : low.contains(words.at(w)) ? 1 : 0;
                if (score == 0)
                    continue;
                QString text = line.left(code && line.startsWith(QLatin1String("export")) ? 260 : 700);
                // A note says what the line under it does: its name comes along.
                if (code && line.startsWith(QLatin1String("//")) && i + 1 < lines.size() && lines.at(i + 1).startsWith(QLatin1String("export")))
                    text += QLatin1Char('\n') + lines.at(i + 1).left(200);
                found.append({score * 10 + (code ? 0 : 1), code ? QStringLiteral("flip/%1").arg(file.fileName()) : file.completeBaseName(), text});
            }
        }
    }
    std::stable_sort(found.begin(), found.end(), [](const Found &a, const Found &b) { return a.score > b.score; });
    QJsonArray hits;
    for (const Found &one : found.mid(0, 14))
        hits.append(QJsonObject{{QStringLiteral("in"), one.where}, {QStringLiteral("text"), one.text}});
    return ok({{QStringLiteral("found"), hits}, {QStringLiteral("total"), int(found.size())}});
}

// What a character says, as the scene gets it: how loud it is 60 times a second, 0 to 1, and when each word is
// said if the clip was transcribed. `what` is a clip, an asset of the bin or an absolute path.
QJsonObject readVoice(AppController *controller, const QString &what, QJsonObject *voice)
{
    const Project &project = *controller->project();
    QString path;
    QString assetId;
    double from = 0.0;
    double length = 0.0;
    const QPair<int, int> at = controller->mcp()->locateClip(what);
    if (at.first >= 0) {
        const Clip &clip = project.tracks().at(at.first).clips.at(at.second);
        assetId = clip.assetId;
        from = usToSeconds(clip.srcIn);
        length = usToSeconds(clip.timelineDuration);
    } else if (project.asset(what)) {
        assetId = what;
    } else if (QFileInfo(what).isAbsolute() && QFileInfo(what).isFile()) {
        path = what;
        for (const MediaAsset &asset : project.assets()) {
            if (QFileInfo(asset.path) == QFileInfo(what))
                assetId = asset.id;
        }
    } else {
        return err("not_found", QStringLiteral("voice must be a clip id, an asset id or the absolute path of a sound"));
    }
    if (path.isEmpty())
        path = project.asset(assetId) ? project.asset(assetId)->path : QString();
    constexpr int kRate = 60;
    const MediaWaveform::Dense dense = MediaWaveform::densePeaks(path, kRate);
    if (dense.peaks.isEmpty() || dense.durationSeconds <= 0.0)
        return err("bad_args", QStringLiteral("voice has no sound"));
    if (length <= 0.0)
        length = dense.durationSeconds - from;
    length = std::clamp(length, 0.0, kMaxSeconds);

    // Loud words are 1 whatever the recording's volume, so that a quiet take opens the mouth as much.
    const double perSecond = double(dense.peaks.size()) / dense.durationSeconds;
    QList<float> levels;
    for (int i = 0; i < int(std::ceil(length * kRate)); ++i) {
        const qsizetype k = qsizetype((from + double(i) / kRate) * perSecond);
        levels.append(k >= 0 && k < dense.peaks.size() ? dense.peaks.at(k) : 0.0f);
    }
    QList<float> sorted = levels;
    std::sort(sorted.begin(), sorted.end());
    const float loud = sorted.isEmpty() ? 0.0f : sorted.at(qsizetype(double(sorted.size() - 1) * 0.97));
    QJsonArray out;
    for (float level : std::as_const(levels))
        out.append(std::round(std::min(1.0, loud > 0.0f ? double(level / loud) : 0.0) * 100.0) / 100.0);

    QJsonArray words;
    if (const TranscriptPtr transcript = project.transcript(assetId)) {
        for (const TranscriptWord &word : transcript->words) {
            const double t = usToSeconds(word.startUs) - from;
            const double end = usToSeconds(word.endUs) - from;
            // A loose full stop also comes as a word: nobody says it.
            const bool said = std::any_of(word.text.cbegin(), word.text.cend(), [](QChar c) { return c.isLetterOrNumber(); });
            if (word.type != TranscriptTokenType::Word || !said || end <= 0.0 || t >= length)
                continue;
            words.append(QJsonObject{{QStringLiteral("t"), std::round(std::max(0.0, t) * 1000.0) / 1000.0},
                                     {QStringLiteral("end"), std::round(end * 1000.0) / 1000.0},
                                     {QStringLiteral("w"), word.text.trimmed()}});
        }
    }
    *voice = {{QStringLiteral("duration"), std::round(length * 1000.0) / 1000.0},
              {QStringLiteral("rate"), kRate},
              {QStringLiteral("levels"), out},
              {QStringLiteral("words"), words}};
    return {};
}

// Where a clip is at every moment, as parts of the picture and from its own start: what a scene over the video pins its
// drawings to. A clip that follows something (motion tracking) has its place in its keys, so its own path is enough.
QJsonObject readTrack(AppController *controller, const QString &what, QJsonObject *track)
{
    const Project &project = *controller->project();
    const QPair<int, int> at = controller->mcp()->locateClip(what);
    if (at.first < 0)
        return err("not_found", QStringLiteral("track must be a clip id"));
    const Clip &clip = project.tracks().at(at.first).clips.at(at.second);
    const double w = std::max(1, project.width()), h = std::max(1, project.height());
    const double length = std::min(usToSeconds(clip.timelineDuration), kMaxSeconds);
    if (clip.transformX.isEmpty() || clip.transformY.isEmpty() || length <= 0.0)
        return err("bad_args", QStringLiteral("The clip of track has no place of its own on the picture: track something with a text or a sticker first"));
    constexpr int kRate = 60;
    const auto part = [](double v) { return std::round(v * 1e5) / 1e5; };
    QJsonArray points;
    for (int i = 0; i <= int(std::ceil(length * kRate)); ++i) {
        const TimeUs t = std::min(secondsToUs(double(i) / kRate), clip.timelineDuration);
        const double cw = clip.transformW.isEmpty() ? w : clip.transformW.evaluateAt(t);
        const double ch = clip.transformH.isEmpty() ? h : clip.transformH.evaluateAt(t);
        points.append(QJsonArray{part((clip.transformX.evaluateAt(t) + cw / 2.0) / w), part((clip.transformY.evaluateAt(t) + ch / 2.0) / h),
                                 part(cw / w), part(ch / h),
                                 clip.rotation.isEmpty() ? 0.0 : part(clip.rotation.evaluateAt(t))});
    }
    *track = {{QStringLiteral("duration"), std::round(length * 1000.0) / 1000.0}, {QStringLiteral("rate"), kRate}, {QStringLiteral("points"), points}};
    return {};
}

QJsonObject brandFor(AppController *controller)
{
    const QVariantMap kit = controller->brandKit();
    if (kit.value(QStringLiteral("empty")).toBool())
        return {};
    return {{QStringLiteral("name"), kit.value(QStringLiteral("name")).toString()},
            {QStringLiteral("colors"), QJsonArray::fromStringList(kit.value(QStringLiteral("colors")).toStringList())},
            {QStringLiteral("font"), kit.value(QStringLiteral("font")).toString()},
            {QStringLiteral("tone"), kit.value(QStringLiteral("tone")).toString()},
            {QStringLiteral("logo"), kit.value(QStringLiteral("logoPath")).toString()}};
}

// Fills `request` from the arguments preview_scene, check_scene and render_scene take; the error, or empty.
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
    request->transparent = args.value(QStringLiteral("transparent")).toBool(false);
    if (args.value(QStringLiteral("brand")).toBool(true)) {
        request->brand = brandFor(controller);
        // The scene reads the logo as any other asset, under a name of its own.
        const QString logo = request->brand.take(QStringLiteral("logo")).toString();
        const QString name = QStringLiteral("brand-logo.%1").arg(QFileInfo(logo).suffix().toLower());
        if (!logo.isEmpty() && !request->assets.contains(name) && sceneAssetProblem(name, logo).isEmpty()) {
            request->assets.insert(name, logo);
            request->brand.insert(QStringLiteral("logo"), name);
        }
    }
    const QString voice = args.value(QStringLiteral("voice")).toString();
    if (!voice.isEmpty()) {
        const QJsonObject problem = readVoice(controller, voice, &request->voice);
        if (!problem.isEmpty())
            return problem;
    }
    const QString track = args.value(QStringLiteral("track")).toString();
    if (!track.isEmpty()) {
        const QJsonObject problem = readTrack(controller, track, &request->track);
        if (!problem.isEmpty())
            return problem;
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

// Runs a scene off the interface's thread and waits for it. The wait runs the event loop, so a second call can
// arrive before the first is back: `drawing` refuses it.
bool drawing = false;

SceneResult drawAndWait(const SceneRequest &request, const std::function<bool(int, double, const QImage &)> &onFrame)
{
    drawing = true;
    QFutureWatcher<SceneResult> watcher;
    QEventLoop loop;
    QObject::connect(&watcher, &QFutureWatcher<SceneResult>::finished, &loop, &QEventLoop::quit);
    watcher.setFuture(QtConcurrent::run([&request, &onFrame]() { return renderScene(request, onFrame, {}); }));
    if (!watcher.isFinished())
        loop.exec();
    drawing = false;
    return watcher.result();
}

// The scene looks at itself: texts cut, hidden, too small or too short, nothing moving, an empty start or end.
QJsonObject check(AppController *controller, const QJsonObject &args)
{
    if (drawing)
        return err("busy", QStringLiteral("Another scene is being looked at"));
    SceneRequest request;
    const QJsonObject problem = readRequest(controller, args, &request);
    if (!problem.isEmpty())
        return problem;
    request.check = true;
    for (const QJsonValue &v : args.value(QStringLiteral("inspect")).toArray()) {
        const double t = v.toDouble(-1.0);
        if (!std::isfinite(t) || t < 0.0 || t > kMaxSeconds || request.inspect.size() >= kMaxTimes)
            return err("bad_args", QStringLiteral("inspect is up to %1 seconds of the scene").arg(kMaxTimes));
        request.inspect.append(t);
    }
    const SceneResult result = drawAndWait(request, [](int, double, const QImage &) { return true; });
    if (!result.ok)
        return failure(result);
    QJsonObject out = result.report;
    if (!result.log.isEmpty())
        out.insert(QStringLiteral("log"), QJsonArray::fromStringList(result.log));
    return ok(out);
}

QJsonObject pictureReply(const QJsonObject &meta, const QString &jpeg)
{
    return {{QStringLiteral("content"),
             QJsonArray{QJsonObject{{QStringLiteral("type"), QStringLiteral("text")},
                                    {QStringLiteral("text"), QString::fromUtf8(QJsonDocument(meta).toJson(QJsonDocument::Compact))}},
                        QJsonObject{{QStringLiteral("type"), QStringLiteral("image")},
                                    {QStringLiteral("mimeType"), QStringLiteral("image/jpeg")},
                                    {QStringLiteral("data"), jpeg}}}},
            {QStringLiteral("isError"), false}};
}

QJsonObject preview(AppController *controller, const QJsonObject &args)
{
    if (drawing)
        return err("busy", QStringLiteral("Another scene preview is being drawn"));

    SceneRequest request;
    const QJsonObject problem = readRequest(controller, args, &request);
    if (!problem.isEmpty())
        return problem;
    // One instant and what is round it: a hit, a join, a jump. The middle one is the instant itself.
    if (args.contains(QStringLiteral("around"))) {
        const double middle = args.value(QStringLiteral("around")).toDouble(-1.0);
        const double step = args.value(QStringLiteral("step")).toDouble(1.0 / 30.0);
        if (!std::isfinite(middle) || middle < 0.0 || middle > kMaxSeconds || !(step >= 0.001 && step <= 2.0))
            return err("bad_args", QStringLiteral("around is a second of the scene, and step 0.001 to 2"));
        for (int i = -4; i <= 4; ++i)
            if (middle + i * step >= 0.0)
                request.times.append(middle + i * step);
    }
    const QJsonArray cropArg = args.value(QStringLiteral("crop")).toArray();
    QRectF crop(0, 0, 1, 1);
    if (!cropArg.isEmpty()) {
        crop = QRectF(cropArg.at(0).toDouble(-1), cropArg.at(1).toDouble(-1), cropArg.at(2).toDouble(), cropArg.at(3).toDouble());
        if (cropArg.size() != 4 || crop.x() < 0 || crop.y() < 0 || crop.width() < 0.02 || crop.height() < 0.02
            || crop.right() > 1.0001 || crop.bottom() > 1.0001)
            return err("bad_args", QStringLiteral("crop is [x, y, width, height] as parts of the picture, 0 to 1"));
    }
    request.draft = args.value(QStringLiteral("draft")).toBool(false);
    for (const QJsonValue &v : args.value(QStringLiteral("times")).toArray()) {
        const double t = v.toDouble(-1.0);
        if (!std::isfinite(t) || t < 0.0 || t > kMaxSeconds)
            return err("bad_args", QStringLiteral("times are seconds from the start of the scene"));
        request.times.append(t);
    }
    if (request.times.size() > kMaxTimes)
        return err("bad_args", QStringLiteral("At most %1 times").arg(kMaxTimes));
    if (request.times.isEmpty())
        request.moments = 8;
    // One line of the picture through all of the time: what moves well is a clean curve, what trembles has teeth.
    if (args.contains(QStringLiteral("slice"))) {
        request.slice = args.value(QStringLiteral("slice")).toDouble(-1.0);
        request.sliceRow = args.value(QStringLiteral("row")).toBool(false);
        if (!(request.slice >= 0.0 && request.slice <= 1.0))
            return err("bad_args", QStringLiteral("slice is a part of the width, 0 to 1 (of the height with row)"));
        request.times.clear();
        request.check = true;
        const SceneResult cut = drawAndWait(request, [](int, double, const QImage &) { return true; });
        if (!cut.ok)
            return failure(cut);
        const QString picture = cut.report.value(QStringLiteral("slice")).toString();
        const QString head = QStringLiteral("data:image/jpeg;base64,");
        if (!picture.startsWith(head))
            return err("internal", QStringLiteral("The slice came back empty"));
        return pictureReply({{QStringLiteral("ok"), true}, {QStringLiteral("seconds"), cut.report.value(QStringLiteral("seconds"))},
                             {QStringLiteral("across"), QStringLiteral("time, from left to right")}}, picture.mid(head.size()));
    }
    // A picture to compare with, beside the moments.
    const QString besidePath = args.value(QStringLiteral("beside")).toString();
    QImage beside;
    if (!besidePath.isEmpty()) {
        if (!QFileInfo(besidePath).isAbsolute() || !beside.load(besidePath))
            return err("bad_args", QStringLiteral("beside must be the absolute path of a picture"));
    }

    QList<framesheet::Tile> tiles;
    const framesheet::Layout layout =
        framesheet::layoutFor((request.times.isEmpty() ? request.moments : int(request.times.size())) + (beside.isNull() ? 0 : 1),
                              request.size.width() * crop.width() / (request.size.height() * crop.height()),
                              args.value(QStringLiteral("cols")).toInt(0),
                              std::min(request.size.width(), 640));
    const SceneResult result = drawAndWait(request, [&tiles, &layout, &crop](int, double t, const QImage &whole) {
        const QImage frame = crop.width() < 1.0 || crop.height() < 1.0
                                 ? whole.copy(int(crop.x() * whole.width()), int(crop.y() * whole.height()),
                                              std::max(1, int(crop.width() * whole.width())), std::max(1, int(crop.height() * whole.height())))
                                 : whole;
        QImage tile = frame.scaled(layout.tile, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        if (tile.hasAlphaChannel()) {
            // Dark and light squares under a transparent scene: an edge that only looks right on one of them shows.
            QImage over(tile.size(), QImage::Format_RGB32);
            over.fill(QColor(0x20, 0x22, 0x26));
            QPainter painter(&over);
            const int side = std::max(8, std::min(tile.width(), tile.height()) / 4);
            for (int y = 0; y * side < tile.height(); ++y)
                for (int x = y % 2; x * side < tile.width(); x += 2)
                    painter.fillRect(x * side, y * side, side, side, QColor(0xd6, 0xd9, 0xde));
            painter.drawImage(0, 0, tile);
            painter.end();
            tile = over;
        }
        tiles.append({tile, QStringLiteral("%1s").arg(t, 0, 'f', 2)});
        return true;
    });
    if (!result.ok)
        return failure(result);
    if (!beside.isNull())
        tiles.append({beside.scaled(layout.tile, Qt::KeepAspectRatio, Qt::SmoothTransformation).convertToFormat(QImage::Format_RGB32), QStringLiteral("beside")});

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
    return pictureReply(meta, QString::fromLatin1(jpeg.toBase64()));
}

// A video to draw: the scene, its frame and its file.
struct Drawing
{
    SceneRequest request;
    QString format; // "9:16", or empty when only one was asked for
    QString path;
};

QString besideVideo(const QString &video, const QString &suffix)
{
    return QFileInfo(video).absolutePath() + QLatin1Char('/') + QFileInfo(video).completeBaseName() + suffix;
}

// What a video was made from goes beside it, so that it can be changed later without writing it again:
// <video>.js, the code, <video>.scene.json, everything else, and <video>.wav, the sound the scene made for itself.
QString keepSource(const Drawing &drawing, const SceneResult &result)
{
    const QString code = besideVideo(drawing.path, QStringLiteral(".js"));
    QFile source(code);
    if (source.exists() || !source.open(QIODevice::WriteOnly) || source.write(drawing.request.code) != drawing.request.code.size())
        return {};
    source.close();
    QJsonObject assets;
    for (auto it = drawing.request.assets.begin(); it != drawing.request.assets.end(); ++it)
        assets.insert(it.key(), it.value());
    const QJsonObject made{{QStringLiteral("code"), QFileInfo(code).fileName()},
                           {QStringLiteral("data"), drawing.request.data},
                           {QStringLiteral("assets"), assets},
                           {QStringLiteral("width"), drawing.request.size.width()},
                           {QStringLiteral("height"), drawing.request.size.height()},
                           {QStringLiteral("fps"), drawing.request.fps},
                           {QStringLiteral("seconds"), drawing.request.seconds},
                           {QStringLiteral("captions"), drawing.request.captions},
                           {QStringLiteral("transparent"), drawing.request.transparent},
                           {QStringLiteral("brand"), drawing.request.brand},
                           {QStringLiteral("voice"), drawing.request.voice},
                           {QStringLiteral("track"), drawing.request.track},
                           {QStringLiteral("events"), result.events}};
    QFile sound(besideVideo(drawing.path, QStringLiteral(".wav")));
    if (!result.sound.isEmpty() && !sound.exists() && sound.open(QIODevice::WriteOnly))
        sound.write(result.sound);
    QFile json(besideVideo(drawing.path, QStringLiteral(".scene.json")));
    if (json.open(QIODevice::WriteOnly))
        json.write(QJsonDocument(made).toJson(QJsonDocument::Compact));
    return code;
}

// Where the slow frames of this very scene are kept while it is drawn: the same code, data, files, kit and size give
// the same folder, anything else another one. Empty when there is no room. Only the last few stopped ones stay.
QString partsFolder(const SceneRequest &request)
{
    QCryptographicHash hash(QCryptographicHash::Sha1);
    const auto file = [&hash](const QString &name, const QFileInfo &info) {
        hash.addData(QStringLiteral("%1|%2|%3\n").arg(name).arg(info.size()).arg(info.lastModified().toMSecsSinceEpoch()).toUtf8());
    };
    hash.addData(request.code);
    const QJsonObject given{{QStringLiteral("data"), request.data}, {QStringLiteral("brand"), request.brand},
                            {QStringLiteral("voice"), request.voice}, {QStringLiteral("track"), request.track},
                            {QStringLiteral("w"), request.size.width()}, {QStringLiteral("h"), request.size.height()},
                            {QStringLiteral("fps"), request.fps}, {QStringLiteral("seconds"), request.seconds},
                            {QStringLiteral("from"), request.from}, {QStringLiteral("draft"), request.draft},
                            {QStringLiteral("captions"), request.captions}, {QStringLiteral("transparent"), request.transparent}};
    hash.addData(QJsonDocument(given).toJson(QJsonDocument::Compact));
    QStringList names = request.assets.keys();
    names.sort();
    for (const QString &name : std::as_const(names))
        file(name, QFileInfo(request.assets.value(name)));
    QStringList kit;
    for (QDirIterator it(request.kitDir, {QStringLiteral("*.js"), QStringLiteral("*.html")}, QDir::Files, QDirIterator::Subdirectories); it.hasNext();)
        kit.append(it.next());
    kit.sort();
    for (const QString &path : std::as_const(kit))
        file(path.mid(request.kitDir.size()), QFileInfo(path));

    const QDir root(QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("scenes/parts")));
    const QString own = QString::fromLatin1(hash.result().toHex());
    int others = 0;
    for (const QFileInfo &old : root.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Time)) {
        if (old.fileName() != own && ++others > 2)
            QDir(old.absoluteFilePath()).removeRecursively();
    }
    if (!root.mkpath(own) || QStorageInfo(root.absolutePath()).bytesAvailable() < 3LL * 1024 * 1024 * 1024)
        return {};
    return root.filePath(own);
}

// Draws one video inside a job; empty and job.fail() when it does not work.
QJsonObject drawVideo(JobContext &job, const Drawing &drawing, double from, double to)
{
    MatteWriter writer;
    QString writeError;
    if (!writer.open(drawing.path, drawing.request.size, drawing.request.fps, 1, &writeError,
                     drawing.request.transparent ? MatteWriter::Mode::Alpha : MatteWriter::Mode::Video)) {
        job.fail(QStringLiteral("write_failed"), writeError);
        return {};
    }
    SceneRequest request = drawing.request;
    request.partsDir = partsFolder(request);
    const SceneResult result = renderScene(
        request, [&](int, double, const QImage &frame) { return writer.writeFrame(frame, &writeError); },
        [&](double fraction) {
            job.progress(from + (to - from) * fraction, QStringLiteral("Drawing the scene"));
            return !job.cancelled();
        });
    if (!result.ok || !writeError.isEmpty() || !writer.finish(&writeError)) {
        writer.abort();
        // What the scene wrote to its console is what the agent needs to fix it.
        QString why = result.ok ? writeError : (QStringList{result.message} + result.log.mid(0, 10)).join(QLatin1Char('\n'));
        if (!request.partsDir.isEmpty() && !QDir(request.partsDir).isEmpty(QDir::Files))
            why += QStringLiteral("\nIts slow frames are kept: the same call again goes on where it stopped");
        job.fail(result.ok || result.code.isEmpty() ? QStringLiteral("write_failed") : result.code, why);
        return {};
    }
    QJsonObject out{{QStringLiteral("path"), drawing.path}, {QStringLiteral("seconds"), result.seconds}, {QStringLiteral("frames"), result.frames}};
    if (result.reused > 0)
        out.insert(QStringLiteral("reused_frames"), result.reused);
    if (!request.partsDir.isEmpty())
        QDir(request.partsDir).removeRecursively();
    if (!drawing.format.isEmpty())
        out.insert(QStringLiteral("format"), drawing.format);
    const QString code = keepSource(drawing, result);
    if (!code.isEmpty())
        out.insert(QStringLiteral("code_path"), code);
    if (!result.sound.isEmpty() && QFileInfo::exists(besideVideo(drawing.path, QStringLiteral(".wav"))))
        out.insert(QStringLiteral("sound_path"), besideVideo(drawing.path, QStringLiteral(".wav")));
    if (!result.events.isEmpty())
        out.insert(QStringLiteral("events"), result.events);
    if (!result.log.isEmpty())
        out.insert(QStringLiteral("log"), QJsonArray::fromStringList(result.log));
    return out;
}

QString scenesFile(const QString &suffix)
{
    const QDir dir(QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("scenes")));
    return dir.filePath(QStringLiteral("scene-%1%2").arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss-zzz")), suffix));
}

QString importVideo(McpDispatcher &dispatcher, const QString &path, QJsonObject *reply)
{
    const QJsonObject imported = dispatcher.applyOne(QStringLiteral("import_media"), {{QStringLiteral("paths"), QJsonArray{path}}});
    const QString asset = imported.value(QStringLiteral("assets")).toArray().at(0).toObject().value(QStringLiteral("id")).toString();
    if (asset.isEmpty())
        reply->insert(QStringLiteral("import_error"), imported);
    return asset;
}

// "9:16" with the project's short side: 1080 x 1920. Empty when it is not a shape we can draw.
QSize sizeOfFormat(const QString &format, const QSize &like)
{
    static const QHash<QString, QPair<int, int>> shapes{{QStringLiteral("9:16"), {9, 16}}, {QStringLiteral("16:9"), {16, 9}},
                                                        {QStringLiteral("1:1"), {1, 1}},   {QStringLiteral("4:5"), {4, 5}}};
    if (!shapes.contains(format))
        return {};
    const QPair<int, int> shape = shapes.value(format);
    const int side = std::min({like.width(), like.height(), 2160});
    const auto even = [](double v) { return int(std::round(v / 2.0)) * 2; };
    const double unit = double(side) / std::min(shape.first, shape.second);
    return {even(shape.first * unit), even(shape.second * unit)};
}

// Whether something is seen on the timeline while this asset would be there.
static bool pictureBetween(AppController *app, double at, const QString &assetId)
{
    const Project &project = *app->project();
    const MediaAsset *asset = project.asset(assetId);
    const TimeUs from = secondsToUs(at);
    const TimeUs to = from + (asset ? asset->durationUs : 0);
    for (const Track &track : project.tracks()) {
        if (track.type == TrackType::Audio)
            continue;
        for (const Clip &clip : track.clips) {
            if (clip.timelineStart < to && clip.timelineStart + clip.timelineDuration > from)
                return true;
        }
    }
    return false;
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
    request.draft = args.value(QStringLiteral("draft")).toBool(false);
    if (request.draft) {
        // Half the size and few exposures: to watch the movement, not the picture.
        const auto half = [](int v) { return std::max(64, v / 4 * 2); };
        request.size = {half(request.size.width()), half(request.size.height())};
    }
    request.from = args.value(QStringLiteral("from")).toDouble(0.0);
    if (!std::isfinite(request.from) || request.from < 0.0 || request.from > kMaxSeconds)
        return err("bad_args", QStringLiteral("from must be up to %1").arg(kMaxSeconds));
    request.seconds = args.value(QStringLiteral("seconds")).toDouble(0.0);
    if (!std::isfinite(request.seconds) || request.seconds < 0.0 || request.seconds > kMaxSeconds)
        return err("bad_args", QStringLiteral("seconds must be up to %1").arg(kMaxSeconds));

    QStringList formats;
    for (const QJsonValue &v : args.value(QStringLiteral("formats")).toArray()) {
        if (sizeOfFormat(v.toString(), request.size).isEmpty())
            return err("bad_args", QStringLiteral("formats are 9:16, 1:1, 4:5 and 16:9"));
        if (!formats.contains(v.toString()))
            formats.append(v.toString());
    }
    if (controller->jobRegistry()->hasActive(QStringLiteral("render_scene"), QStringLiteral("scene")))
        return err("busy", QStringLiteral("A scene is already being rendered; wait for its get_job"));

    const QString suffix = request.transparent ? QStringLiteral(".webm") : QStringLiteral(".mp4");
    QString path = args.value(QStringLiteral("path")).toString();
    if (path.isEmpty())
        path = scenesFile(suffix);
    else if (!QFileInfo(path).isAbsolute() || !path.endsWith(suffix, Qt::CaseInsensitive))
        return err("bad_args", QStringLiteral("path must be absolute and end in %1").arg(suffix));

    QList<Drawing> drawings;
    int first = 0; // the one that goes on the timeline: the shape of the project
    const double shape = double(controller->project()->width()) / std::max(1, controller->project()->height());
    double nearest = 1e9;
    for (const QString &format : std::as_const(formats)) {
        Drawing drawing{request, format, besideVideo(path, QLatin1Char('-') + QString(format).replace(QLatin1Char(':'), QLatin1Char('x')) + suffix)};
        drawing.request.size = sizeOfFormat(format, request.size);
        const double far = std::abs(double(drawing.request.size.width()) / drawing.request.size.height() - shape);
        if (far < nearest) {
            nearest = far;
            first = int(drawings.size());
        }
        drawings.append(drawing);
    }
    if (drawings.isEmpty())
        drawings.append({request, {}, path});
    QJsonArray paths;
    for (const Drawing &drawing : std::as_const(drawings)) {
        if (QFileInfo::exists(drawing.path))
            return err("bad_args", QStringLiteral("There is already a file at path"));
        paths.append(drawing.path);
    }
    if (!QDir().mkpath(QFileInfo(path).absolutePath()))
        return err("bad_args", QStringLiteral("Could not create the folder of path"));

    const bool place = args.value(QStringLiteral("place")).toBool(true);
    const double at = args.value(QStringLiteral("at")).toDouble(controller->playheadSeconds());
    const auto work = [drawings, first](JobContext &job) {
        QJsonArray videos;
        for (int i = 0; i < drawings.size(); ++i) {
            const QJsonObject one = drawVideo(job, drawings.at(i), double(i) / drawings.size(), double(i + 1) / drawings.size());
            if (one.isEmpty())
                return;
            videos.append(one);
        }
        QJsonObject out = videos.at(first).toObject();
        if (videos.size() > 1)
            out.insert(QStringLiteral("videos"), videos);
        job.succeed(out);
    };
    const QPointer<AppController> app(controller);
    const QString placed = drawings.at(first).path;
    const bool over = request.transparent;
    const auto done = [app, paths, placed, place, at, over](const QJsonObject &job) -> QJsonObject {
        if (!app || !job.value(QStringLiteral("ok")).toBool())
            return {};
        McpDispatcher dispatcher(app);
        QJsonObject out;
        QJsonObject assets;
        for (const QJsonValue &path : paths) {
            const QString asset = importVideo(dispatcher, path.toString(), &out);
            if (asset.isEmpty())
                return out;
            assets.insert(path.toString(), asset);
        }
        const QString asset = assets.value(placed).toString();
        out.insert(QStringLiteral("asset"), asset);
        if (paths.size() > 1)
            out.insert(QStringLiteral("assets"), assets);
        if (place) {
            QJsonObject where{{QStringLiteral("asset"), asset}, {QStringLiteral("at"), at}};
            // Without a background it is meant to go over the picture: on a track of its own on top, nothing pushed.
            if (over && pictureBetween(app, at, asset))
                where.insert(QStringLiteral("new_track"), true);
            const QJsonObject clip = dispatcher.applyOne(QStringLiteral("place_clip"), where);
            if (clip.contains(QStringLiteral("id")))
                out.insert(QStringLiteral("clip"), clip.value(QStringLiteral("id")));
            else
                out.insert(QStringLiteral("place_error"), clip);
        }
        return out;
    };
    const QString id = controller->jobRegistry()->start(QStringLiteral("render_scene"), QStringLiteral("scene"),
                                                         JobRegistry::Lane::Network, work, done);
    return ok({{QStringLiteral("job_id"), id}, {QStringLiteral("path"), placed}});
}

// ---- Changing a scene already drawn (0.41)

// The bin asset and the source of a clip that render_scene drew. An error, or empty.
QJsonObject sceneOfClip(AppController *controller, const QString &clipId, QString *assetId, QString *video, QJsonObject *made)
{
    const QPair<int, int> at = controller->mcp()->locateClip(clipId);
    if (at.first < 0)
        return err("not_found", QStringLiteral("Unknown clip"));
    *assetId = controller->project()->tracks().at(at.first).clips.at(at.second).assetId;
    const MediaAsset *asset = controller->project()->asset(*assetId);
    *video = asset ? asset->path : QString();
    *made = QJsonDocument::fromJson(readText(besideVideo(*video, QStringLiteral(".scene.json"))).toUtf8()).object();
    if (made->isEmpty())
        return err("not_a_scene", QStringLiteral("This clip was not drawn with render_scene, or its .scene.json is gone"));
    return {};
}

// Objects are merged key by key; anything else, lists too, is replaced.
QJsonObject merged(QJsonObject base, const QJsonObject &changes)
{
    for (auto it = changes.begin(); it != changes.end(); ++it) {
        if (it.value().isObject() && base.value(it.key()).isObject())
            base.insert(it.key(), merged(base.value(it.key()).toObject(), it.value().toObject()));
        else
            base.insert(it.key(), it.value());
    }
    return base;
}

QJsonObject editScene(AppController *controller, const QJsonObject &args)
{
    QString assetId;
    QString video;
    QJsonObject made;
    const QJsonObject problem = sceneOfClip(controller, args.value(QStringLiteral("clip")).toString(), &assetId, &video, &made);
    if (!problem.isEmpty())
        return problem;
    if (!args.contains(QStringLiteral("data")) && !args.contains(QStringLiteral("voice")))
        return ok({{QStringLiteral("data"), made.value(QStringLiteral("data"))},
                   {QStringLiteral("transparent"), made.value(QStringLiteral("transparent"))},
                   {QStringLiteral("events"), made.value(QStringLiteral("events"))}});
    if (controller->jobRegistry()->hasActive(QStringLiteral("render_scene"), QStringLiteral("scene")))
        return err("busy", QStringLiteral("A scene is already being rendered; wait for its get_job"));

    Drawing drawing;
    SceneRequest &request = drawing.request;
    request.code = readText(QFileInfo(video).absolutePath() + QLatin1Char('/') + QFileInfo(made.value(QStringLiteral("code")).toString()).fileName()).toUtf8();
    if (request.code.isEmpty())
        return err("not_found", QStringLiteral("The code of this scene is gone"));
    request.data = merged(made.value(QStringLiteral("data")).toObject(), args.value(QStringLiteral("data")).toObject());
    const QJsonObject assets = made.value(QStringLiteral("assets")).toObject();
    for (auto it = assets.begin(); it != assets.end(); ++it) {
        const QString wrong = sceneAssetProblem(it.key(), it.value().toString());
        if (!wrong.isEmpty())
            return err("not_found", wrong);
        request.assets.insert(it.key(), it.value().toString());
    }
    request.size = {made.value(QStringLiteral("width")).toInt(1080), made.value(QStringLiteral("height")).toInt(1920)};
    request.fps = std::clamp(made.value(QStringLiteral("fps")).toInt(30), 10, 60);
    request.seconds = made.value(QStringLiteral("seconds")).toDouble();
    request.captions = made.value(QStringLiteral("captions")).toBool(true);
    request.transparent = made.value(QStringLiteral("transparent")).toBool();
    request.brand = made.value(QStringLiteral("brand")).toObject();
    request.voice = made.value(QStringLiteral("voice")).toObject();
    request.track = made.value(QStringLiteral("track")).toObject();
    if (args.contains(QStringLiteral("voice"))) {
        const QJsonObject wrong = readVoice(controller, args.value(QStringLiteral("voice")).toString(), &request.voice);
        if (!wrong.isEmpty())
            return wrong;
    }
    request.kitDir = sceneKitDir();
    drawing.path = scenesFile(request.transparent ? QStringLiteral(".webm") : QStringLiteral(".mp4"));
    if (!QDir().mkpath(QFileInfo(drawing.path).absolutePath()))
        return err("write_failed", QStringLiteral("Could not create the scenes folder"));

    const QPointer<AppController> app(controller);
    const QString id = controller->jobRegistry()->start(
        QStringLiteral("render_scene"), QStringLiteral("scene"), JobRegistry::Lane::Network,
        [drawing](JobContext &job) {
            const QJsonObject out = drawVideo(job, drawing, 0.0, 1.0);
            if (!out.isEmpty())
                job.succeed(out);
        },
        [app, assetId, path = drawing.path, video](const QJsonObject &job) -> QJsonObject {
            if (!app || !job.value(QStringLiteral("ok")).toBool())
                return {};
            // Every clip of it takes the new one, in its place and with its effects.
            const QJsonObject swapped = McpDispatcher(app).applyOne(
                QStringLiteral("replace_asset"), {{QStringLiteral("asset"), assetId}, {QStringLiteral("path"), path}});
            if (!swapped.value(QStringLiteral("ok")).toBool())
                return {{QStringLiteral("replace_error"), swapped}};
            return {{QStringLiteral("asset"), assetId}, {QStringLiteral("before"), video}};
        });
    return ok({{QStringLiteral("job_id"), id}, {QStringLiteral("path"), drawing.path}});
}

// ---- Sounds of a scene (0.41)

// Which sounds of the pack go with what the scene says happens; the first that is installed is used, and the next
// time another, so that two in a row are not the same.
QStringList soundsFor(const QString &sound, const QString &what)
{
    static const QHash<QString, QStringList> named{
        {QStringLiteral("whoosh"), {QStringLiteral("whoosh-rapido"), QStringLiteral("whoosh"), QStringLiteral("whoosh-grave")}},
        {QStringLiteral("swoosh"), {QStringLiteral("deslizar"), QStringLiteral("swoosh-bajada"), QStringLiteral("whoosh-rapido")}},
        {QStringLiteral("slide"), {QStringLiteral("deslizar"), QStringLiteral("swoosh-bajada")}},
        {QStringLiteral("pop"), {QStringLiteral("pop"), QStringLiteral("burbuja")}},
        {QStringLiteral("click"), {QStringLiteral("clic")}},
        {QStringLiteral("type"), {QStringLiteral("teclado")}},
        {QStringLiteral("ding"), {QStringLiteral("ding"), QStringLiteral("notificacion")}},
        {QStringLiteral("success"), {QStringLiteral("correcto"), QStringLiteral("ding")}},
        {QStringLiteral("error"), {QStringLiteral("error")}},
        {QStringLiteral("hit"), {QStringLiteral("golpe-sordo"), QStringLiteral("golpe")}},
        {QStringLiteral("boom"), {QStringLiteral("boom")}},
        {QStringLiteral("rise"), {QStringLiteral("subida")}},
        {QStringLiteral("fall"), {QStringLiteral("caida"), QStringLiteral("swoosh-bajada")}},
        {QStringLiteral("magic"), {QStringLiteral("destellos"), QStringLiteral("magia")}},
        {QStringLiteral("camera"), {QStringLiteral("camara")}},
        {QStringLiteral("glitch"), {QStringLiteral("glitch")}},
        {QStringLiteral("boing"), {QStringLiteral("boing")}},
        {QStringLiteral("cash"), {QStringLiteral("caja-registradora")}},
        {QStringLiteral("applause"), {QStringLiteral("aplausos")}},
        {QStringLiteral("wind"), {QStringLiteral("viento")}},
        {QStringLiteral("heartbeat"), {QStringLiteral("latido")}},
    };
    if (sound == QLatin1String("none"))
        return {};
    if (named.contains(sound))
        return named.value(sound);
    if (!sound.isEmpty())
        return {sound};
    static const QList<QPair<QRegularExpression, QString>> words = [] {
        QList<QPair<QRegularExpression, QString>> list;
        const auto add = [&list](const char *pattern, const char *name) {
            list.append({QRegularExpression(QStringLiteral("\\b(?:%1)").arg(QLatin1String(pattern)), QRegularExpression::CaseInsensitiveOption),
                         QLatin1String(name)});
        };
        add("typ|key|writ|escrib|tecl", "type");
        add("click|tap|press|button|switch|clic|toca|pulsa|bot", "click");
        add("camera|photo|shutter|foto", "camera");
        add("glitch|static|noise", "glitch");
        add("wrong|error|fail|cross", "error");
        add("check|done|success|correct|listo", "success");
        add("spark|magic|shine|glow|light|star|brill|luz|estrella", "magic");
        add("coin|money|price|cash|dinero|precio", "cash");
        add("wind|snow|storm|viento|nieve", "wind");
        add("explo|boom|slam|crash", "boom");
        add("fall|drop|cae|baja", "fall");
        add("land|hit|stamp|step|knock|thud|bounce|golpe|sello|paso", "hit");
        add("rise|grow|count|climb|sube|crece", "rise");
        add("pop|appear|card|icon|bubble|sticker|aparece|tarjeta", "pop");
        add("leave|slide|page|sale|desliza", "slide");
        add("whoosh|fly|move|cut|wipe|turn|enter|arriv|swap|title|word|vuela|entra|corte", "whoosh");
        return list;
    }();
    for (const auto &[pattern, name] : words) {
        if (pattern.match(what).hasMatch())
            return named.value(name);
    }
    return {};
}

QJsonObject addSceneSounds(AppController *controller, const QJsonObject &args)
{
    QString assetId;
    QString video;
    QJsonObject made;
    const QString clipId = args.value(QStringLiteral("clip")).toString();
    const QJsonObject problem = sceneOfClip(controller, clipId, &assetId, &video, &made);
    if (!problem.isEmpty())
        return problem;
    const QJsonArray events = made.value(QStringLiteral("events")).toArray();
    // A scene that made its own sound gets that one, whole; the library then only adds what the scene or the caller names.
    const QString own = QFileInfo::exists(besideVideo(video, QStringLiteral(".wav"))) ? besideVideo(video, QStringLiteral(".wav")) : QString();
    if (events.isEmpty() && own.isEmpty())
        return err("no_events", QStringLiteral("This scene does not say when things happen: return events from it (see scene_guide)"));
    QHash<QString, SoundEffectEntry> pack;
    for (const SoundEffectEntry &entry : ::soundEffects())
        pack.insert(entry.id.section(QLatin1Char('/'), -1), entry);
    const QJsonObject chosen = args.value(QStringLiteral("sounds")).toObject();
    if (pack.isEmpty() && chosen.isEmpty() && own.isEmpty())
        return err("not_installed", QStringLiteral("Install the sound effects first: install_addon({id:\"sonidos.efectos\"})"));

    const QPair<int, int> at = controller->mcp()->locateClip(clipId);
    const Clip clip = controller->project()->tracks().at(at.first).clips.at(at.second);
    const double start = usToSeconds(clip.timelineStart);
    const double in = usToSeconds(clip.srcIn);
    const double length = usToSeconds(clip.timelineDuration);
    const double volume = std::clamp(args.value(QStringLiteral("volume")).toDouble(0.55), 0.0, 2.0);

    struct Sound
    {
        QString path;
        QString what;
        double at = 0.0;
        double in = 0.0;
        double duration = 0.0;
        double gain = 1.0;
        double fade = 0.0;
        int row = 0;
    };
    QList<Sound> sounds;
    QJsonArray silent;
    QHash<QString, int> turn;            // how many times each kind has sounded
    QHash<QString, double> peakAt;       // second of the loudest instant of each file
    QList<double> last;                  // when each new row is free again
    double before = -1.0;
    if (!own.isEmpty()) {
        const double left = MediaWaveform::densePeaks(own, 100).durationSeconds - in;
        if (left > 0.05) {
            Sound sound{own, QStringLiteral("own")};
            sound.in = in;
            sound.duration = std::min(left, length);
            sound.gain = std::clamp(args.value(QStringLiteral("volume")).toDouble(1.0), 0.0, 2.0);
            sounds.append(sound);
            last.append(length);
        }
    }
    for (const QJsonValue &value : events) {
        const QJsonObject event = value.toObject();
        const QString what = event.value(QStringLiteral("what")).toString();
        const double t = event.value(QStringLiteral("t")).toDouble() - in;
        if (t < 0.0 || t >= length)
            continue;
        QString path;
        double whole = 0.0;
        const QString picked = chosen.value(what).toString();
        if (!own.isEmpty() && picked.isEmpty() && event.value(QStringLiteral("sound")).toString().isEmpty())
            continue;
        if (picked == QLatin1String("none"))
            continue;
        if (!picked.isEmpty() && QFileInfo(picked).isAbsolute()) {
            if (!QFileInfo(picked).isFile())
                return err("not_found", QStringLiteral("There is no sound at %1").arg(picked));
            path = picked;
            whole = MediaWaveform::densePeaks(path, 100).durationSeconds;
        } else {
            QStringList names = soundsFor(picked.isEmpty() ? event.value(QStringLiteral("sound")).toString() : picked.section(QLatin1Char('/'), -1), what);
            names.removeIf([&](const QString &name) { return !pack.contains(name); });
            if (names.isEmpty()) {
                if (event.value(QStringLiteral("sound")).toString() != QLatin1String("none") && !silent.contains(what))
                    silent.append(what);
                continue;
            }
            const SoundEffectEntry entry = pack.value(names.at(turn[names.first()]++ % names.size()));
            path = entry.path;
            whole = entry.duration;
        }
        // Several things at the same instant are heard as one.
        if (std::abs(t - before) < 0.06)
            continue;
        before = t;
        if (!peakAt.contains(path)) {
            const MediaWaveform::Dense dense = MediaWaveform::densePeaks(path, 100);
            const auto top = std::max_element(dense.peaks.cbegin(), dense.peaks.cend());
            peakAt.insert(path, dense.peaks.isEmpty() ? 0.0 : double(top - dense.peaks.cbegin()) * dense.durationSeconds / dense.peaks.size());
        }
        Sound sound{path, what};
        sound.gain = event.value(QStringLiteral("gain")).toDouble(1.0) * volume;
        const double until = event.value(QStringLiteral("until")).toDouble(-1.0) - in;
        if (until > t) {
            sound.at = t;
            sound.duration = std::min({until - t + 0.15, whole, length - t});
            sound.fade = std::min(0.15, sound.duration / 3.0);
        } else {
            // The loudest instant of the sound falls on the moment it goes with.
            const double lead = std::min(peakAt.value(path), 1.2);
            sound.at = std::max(0.0, t - lead);
            sound.in = std::max(0.0, lead - t);
            sound.duration = std::min(whole - sound.in, length - sound.at);
        }
        if (sound.duration < 0.05)
            continue;
        while (sound.row < last.size() && last.at(sound.row) > sound.at + 1e-6)
            ++sound.row;
        if (sound.row == last.size())
            last.append(0.0);
        last[sound.row] = sound.at + sound.duration;
        sounds.append(sound);
    }
    if (sounds.isEmpty())
        return err("no_sounds", QStringLiteral("No sound goes with these moments: give sounds {what: id or path}"));

    McpDispatcher dispatcher(controller);
    controller->mcp()->beginBatch();
    QStringList clips;
    QStringList rows;                    // the first clip of each new row: numbers move, ids do not
    QHash<QString, QString> assets;
    QJsonObject failed;
    for (const Sound &sound : std::as_const(sounds)) {
        QString asset = assets.value(sound.path);
        if (asset.isEmpty()) {
            for (const MediaAsset &known : controller->project()->assets()) {
                if (known.path == sound.path)
                    asset = known.id;
            }
            if (asset.isEmpty())
                asset = importVideo(dispatcher, sound.path, &failed);
            if (asset.isEmpty())
                break;
            assets.insert(sound.path, asset);
        }
        while (rows.size() <= sound.row)
            rows.append(QString());
        const bool fresh = rows.at(sound.row).isEmpty();
        QJsonObject place{{QStringLiteral("asset"), asset}, {QStringLiteral("at"), start + sound.at},
                          {QStringLiteral("in"), sound.in}, {QStringLiteral("duration"), sound.duration},
                          {QStringLiteral("volume"), sound.gain}, {QStringLiteral("fade_out"), sound.fade},
                          {QStringLiteral("track"), fresh ? int(controller->project()->tracks().size())
                                                          : controller->mcp()->locateClip(rows.at(sound.row)).first}};
        if (fresh)
            place.insert(QStringLiteral("new_track"), true);
        const QJsonObject placed = dispatcher.applyOne(QStringLiteral("place_clip"), place);
        const QString id = placed.value(QStringLiteral("id")).toString();
        if (id.isEmpty()) {
            failed = placed;
            break;
        }
        if (fresh)
            rows[sound.row] = id;
        clips.append(id);
    }
    controller->mcp()->endBatch(QStringLiteral("MCP: add_scene_sounds"), !clips.isEmpty());
    if (clips.isEmpty())
        return failed.isEmpty() ? err("failed", QStringLiteral("The sounds were not placed")) : failed;
    QJsonObject out{{QStringLiteral("clips"), QJsonArray::fromStringList(clips)}, {QStringLiteral("rows"), rows.size()}};
    if (!silent.isEmpty())
        out.insert(QStringLiteral("without_sound"), silent);
    if (!failed.isEmpty())
        out.insert(QStringLiteral("stopped_by"), failed);
    return ok(out);
}

} // namespace

QJsonObject brandOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled)
{
    *handled = tool == QLatin1String("get_brand") || tool == QLatin1String("set_brand");
    if (!*handled)
        return {};
    const QString name = args.value(QStringLiteral("name")).toString().trimmed();
    if (tool == QLatin1String("set_brand")) {
        const bool known = controller->brandKitNames().contains(name);
        const bool only = args.size() == 1 && !name.isEmpty();
        if (name.isEmpty())
            return err("bad_args", QStringLiteral("name required: the brand's"));
        if (only && !known)
            return err("not_found", QStringLiteral("No brand is called %1").arg(name));
        if (known && !controller->useBrandKit(name))
            return err("failed", QStringLiteral("The brand could not be used"));
        if (!only) {
            // What is not given stays as it was; a new brand starts empty.
            QVariantMap kit = known ? controller->brandKit() : QVariantMap{};
            kit.insert(QStringLiteral("name"), name);
            for (const char *key : {"colors", "font", "tone", "logo"}) {
                if (args.contains(QLatin1String(key)))
                    kit.insert(QLatin1String(key), args.value(QLatin1String(key)).toVariant());
            }
            if (!controller->setBrandKit(kit))
                return err("bad_args", QStringLiteral("The logo has to be the absolute path of a picture"));
        }
    }
    QJsonObject out = brandFor(controller);
    out.insert(QStringLiteral("saved"), QJsonArray::fromStringList(controller->brandKitNames()));
    return ok(out);
}

QJsonObject sceneOp(AppController *controller, const QString &tool, const QJsonObject &args, bool *handled)
{
    const QJsonObject brand = brandOp(controller, tool, args, handled);
    if (*handled)
        return brand;
    *handled = tool == QLatin1String("scene_guide") || tool == QLatin1String("preview_scene")
               || tool == QLatin1String("render_scene") || tool == QLatin1String("check_scene")
               || tool == QLatin1String("edit_scene") || tool == QLatin1String("add_scene_sounds");
    if (!*handled)
        return {};
    if (tool == QLatin1String("add_scene_sounds"))
        return addSceneSounds(controller, args);
    if (sceneKitDir().isEmpty())
        return err("not_installed", QStringLiteral("The scene-kit folder is missing from this installation"));
    if (tool == QLatin1String("scene_guide"))
        return args.contains(QStringLiteral("search")) ? guideSearch(args.value(QStringLiteral("search")).toString())
                                                       : guide(args.value(QStringLiteral("style")).toString());
    if (sceneBrowserPath().isEmpty())
        return err("no_browser", QStringLiteral("Drawing scenes needs Microsoft Edge or Google Chrome installed"));
    if (tool == QLatin1String("preview_scene"))
        return preview(controller, args);
    if (tool == QLatin1String("check_scene"))
        return check(controller, args);
    return tool == QLatin1String("edit_scene") ? editScene(controller, args) : render(controller, args);
}

} // namespace drift::mcp
