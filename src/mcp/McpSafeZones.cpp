#include "mcp/McpSafeZones.h"

#include "core/Clip.h"
#include "core/Project.h"
#include "core/SubtitleCue.h"
#include "core/TextStyle.h"
#include "core/Track.h"
#include "engine/FrameCompositor.h"
#include "engine/TextLayout.h"
#include "mcp/McpJson.h"
#include "models/AppController.h"

#include <QJsonArray>
#include <QPainterPath>
#include <QSet>
#include <QTransform>

#include <algorithm>
#include <cmath>
#include <optional>

namespace drift::mcp {
namespace {

// 1080x1920 margins, from the published guides for each app (December 2026), rounded up.
// TikTok: caption and buttons at the bottom, the action column on the right, tabs on top.
// Reels: the header and the longer caption block take more at both ends.
// Shorts: a slimmer right column, the title and channel row at the bottom.
struct Reference
{
    const char *name;
    double top, bottom, left, right;
};
constexpr Reference kReferences[] = {
    {"tiktok", 160, 400, 60, 140},
    {"reels", 220, 420, 60, 140},
    {"shorts", 200, 380, 60, 120},
};

QJsonObject rectJson(const QRectF &r)
{
    return QJsonObject{{QStringLiteral("x"), qRound(r.x())},
                       {QStringLiteral("y"), qRound(r.y())},
                       {QStringLiteral("w"), qRound(r.width())},
                       {QStringLiteral("h"), qRound(r.height())}};
}

double roundSeconds(TimeUs us)
{
    return std::round(usToSeconds(us) * 100.0) / 100.0;
}

QString kindName(ClipType type)
{
    switch (type) {
    case ClipType::Text: return QStringLiteral("text");
    case ClipType::Subtitle: return QStringLiteral("subtitle");
    case ClipType::Image: return QStringLiteral("image");
    case ClipType::Video: return QStringLiteral("video");
    case ClipType::Shape: return QStringLiteral("shape");
    case ClipType::Vector: return QStringLiteral("vector");
    case ClipType::Model3d: return QStringLiteral("model3d");
    case ClipType::Pdf: return QStringLiteral("pdf");
    case ClipType::Composite: return QStringLiteral("composite");
    default: return QStringLiteral("other");
    }
}

// The rect `local` (block-local, w x h at the layout's top-left) covers on the canvas once the
// layer is turned about the layout's centre.
QRectF placed(const QRectF &local, const FrameCompositor::TextEditGeometry &geometry)
{
    const QPointF centre = geometry.layoutRect.center();
    QTransform toCanvas;
    toCanvas.translate(centre.x(), centre.y());
    toCanvas.rotate(geometry.rotation);
    toCanvas.translate(-centre.x(), -centre.y());
    toCanvas.translate(geometry.layoutRect.x(), geometry.layoutRect.y());
    return toCanvas.mapRect(local);
}

// The area a clip draws at `at`, canvas px. Texts and captions use their glyphs' ink (a wide
// text box with a short word in it only counts the word); everything else its placed rect.
// Empty when nothing is drawn then.
QRectF drawnRect(const Clip &clip, TimeUs at, int w, int h)
{
    QString shown;
    std::optional<TextStyle> style;
    QString place;
    if (clip.type == ClipType::Text) {
        shown = clip.textContent.isEmpty() ? clip.name : clip.textContent;
    } else if (clip.type == ClipType::Subtitle) {
        const SubtitleCue *cue = activeSubtitleCueAt(clip.subtitleCues, at - clip.timelineStart);
        if (!cue || cue->text.trimmed().isEmpty())
            return {};
        shown = cue->text;
        if (!cue->styleId.isEmpty())
            style = textStyleForPresetId(cue->styleId);
        place = cue->place;
    }
    const FrameCompositor::TextEditGeometry geometry =
        FrameCompositor::textEditGeometry(clip, shown, at, w, h, 1.0);
    if (geometry.layoutRect.width() <= 0.5 || geometry.layoutRect.height() <= 0.5)
        return {};
    if (clip.type != ClipType::Text && clip.type != ClipType::Subtitle)
        return placed(QRectF(QPointF(0, 0), geometry.layoutRect.size()), geometry);

    if (!style)
        style = clip.textStyle.isAnimated() ? clip.textStyle.resolvedAt(at - clip.timelineStart) : clip.textStyle;
    QRectF ink;
#ifdef DRIFT_WITH_SKIA
    for (const text::CharacterOutline &letter :
         text::characterOutlines(shown, *style, geometry.layoutRect.width(), geometry.layoutRect.height()))
        ink = ink.united(letter.path.boundingRect());
#endif
    if (ink.isEmpty()) // no glyph outlines (a build without Skia): fall back on the text box
        ink = QRectF(QPointF(0, 0), geometry.layoutRect.size());
    // A caption line can be moved to the top or the middle on its own, as the renderer does.
    FrameCompositor::TextEditGeometry moved = geometry;
    if (place == QLatin1String("top"))
        moved.layoutRect.moveTop(h * 0.08);
    else if (place == QLatin1String("middle"))
        moved.layoutRect.moveCenter(QPointF(moved.layoutRect.center().x(), h * 0.5));
    return placed(ink, moved);
}

// The moments worth looking at: inside each caption, or a few points across any other clip
// (start, middle, end) so a keyframed move is caught.
QList<TimeUs> sampleTimes(const Clip &clip, TimeUs from, TimeUs to)
{
    QList<TimeUs> out;
    auto add = [&](TimeUs t) {
        if (t >= std::max(from, clip.timelineStart) && t < std::min(to, clip.timelineEnd()))
            out.append(t);
    };
    if (clip.type == ClipType::Subtitle) {
        for (const SubtitleCue &cue : clip.subtitleCues)
            add(clip.timelineStart + (cue.startUs + cue.endUs) / 2);
    } else {
        const TimeUs d = clip.timelineDuration;
        for (double f : {0.1, 0.5, 0.9})
            add(clip.timelineStart + static_cast<TimeUs>(d * f));
    }
    return out;
}

} // namespace

QRectF clipInkRect(const Clip &clip, TimeUs at, int canvasWidth, int canvasHeight)
{
    return drawnRect(clip, at, canvasWidth, canvasHeight);
}

SafeMargins safeMarginsFor(const QString &platform, int canvasWidth, int canvasHeight)
{
    const double sx = canvasWidth / 1080.0;
    const double sy = canvasHeight / 1920.0;
    SafeMargins m;
    const QString key = platform.trimmed().toLower();
    for (const Reference &r : kReferences) {
        if (key != QLatin1String("all") && key != QLatin1String(r.name))
            continue;
        m.top = std::max(m.top, r.top * sy);
        m.bottom = std::max(m.bottom, r.bottom * sy);
        m.left = std::max(m.left, r.left * sx);
        m.right = std::max(m.right, r.right * sx);
    }
    if (m.top == 0 && m.bottom == 0) // unknown name: the strictest
        return safeMarginsFor(QStringLiteral("all"), canvasWidth, canvasHeight);
    return m;
}

QRectF safeRect(const SafeMargins &m, int canvasWidth, int canvasHeight)
{
    return QRectF(m.left, m.top, canvasWidth - m.left - m.right, canvasHeight - m.top - m.bottom);
}

QJsonObject checkSafeZones(const AppController *controller, const QJsonObject &args)
{
    const Project *project = controller->project();
    const int w = project->width();
    const int h = project->height();
    if (w <= 0 || h <= 0)
        return err("bad_args", QStringLiteral("The project has no canvas size"));
    const QString platform = args.value(QStringLiteral("platform")).toString(QStringLiteral("all"));
    const SafeMargins margins = safeMarginsFor(platform, w, h);
    const QRectF safe = safeRect(margins, w, h);
    const bool vertical = h > w;

    TimeUs end = 0;
    for (const Track &track : project->tracks())
        for (const Clip &clip : track.clips)
            end = std::max(end, clip.timelineEnd());
    const TimeUs from = args.contains(QStringLiteral("start"))
                            ? secondsToUs(args.value(QStringLiteral("start")).toDouble()) : 0;
    const TimeUs to = args.contains(QStringLiteral("end"))
                          ? secondsToUs(args.value(QStringLiteral("end")).toDouble()) : end;
    const double tolerance = std::max(0.0, args.value(QStringLiteral("tolerance")).toDouble(4.0));
    const QRectF loose = safe.adjusted(-tolerance, -tolerance, tolerance, tolerance);
    // A clip that fills most of the frame is a background or the footage itself: it is
    // supposed to run under the buttons.
    const double fullArea = 0.85 * w * h;

    QJsonArray issues;
    int checked = 0;
    const QList<Track> &tracks = project->tracks();
    for (int t = 0; t < tracks.size(); ++t) {
        const Track &track = tracks.at(t);
        if (track.hidden)
            continue;
        for (int c = 0; c < track.clips.size(); ++c) {
            const Clip &clip = track.clips.at(c);
            if (clip.type == ClipType::Audio || clip.type == ClipType::Adjustment)
                continue;
            QRectF worst;
            QSet<QString> edges;
            TimeUs firstAt = -1, lastAt = -1;
            for (TimeUs at : sampleTimes(clip, from, to)) {
                const QRectF r = drawnRect(clip, at, w, h);
                if (r.isEmpty())
                    continue;
                ++checked;
                if (r.width() * r.height() >= fullArea || loose.contains(r))
                    continue;
                if (r.top() < loose.top()) edges.insert(QStringLiteral("top"));
                if (r.bottom() > loose.bottom()) edges.insert(QStringLiteral("bottom"));
                if (r.left() < loose.left()) edges.insert(QStringLiteral("left"));
                if (r.right() > loose.right()) edges.insert(QStringLiteral("right"));
                worst = worst.united(r);
                if (firstAt < 0)
                    firstAt = at;
                lastAt = at;
            }
            if (edges.isEmpty())
                continue;
            QStringList edgeList(edges.begin(), edges.end());
            std::sort(edgeList.begin(), edgeList.end());
            QJsonObject row{{QStringLiteral("clip"), clip.id},
                            {QStringLiteral("track"), t},
                            {QStringLiteral("index"), c},
                            {QStringLiteral("kind"), kindName(clip.type)},
                            {QStringLiteral("name"), clip.name},
                            {QStringLiteral("rect"), rectJson(worst)},
                            {QStringLiteral("edges"), QJsonArray::fromStringList(edgeList)},
                            {QStringLiteral("first"), roundSeconds(firstAt)},
                            {QStringLiteral("last"), roundSeconds(lastAt)}};
            if (clip.type == ClipType::Text)
                row.insert(QStringLiteral("text"), clip.textContent.left(80));
            issues.append(row);
        }
    }

    QJsonObject out{{QStringLiteral("platform"), platform.toLower()},
                    {QStringLiteral("canvas"), QJsonObject{{QStringLiteral("w"), w}, {QStringLiteral("h"), h}}},
                    {QStringLiteral("safe"), rectJson(safe)},
                    {QStringLiteral("margins"),
                     QJsonObject{{QStringLiteral("top"), qRound(margins.top)},
                                 {QStringLiteral("bottom"), qRound(margins.bottom)},
                                 {QStringLiteral("left"), qRound(margins.left)},
                                 {QStringLiteral("right"), qRound(margins.right)}}},
                    {QStringLiteral("issues"), issues},
                    {QStringLiteral("n"), issues.size()},
                    {QStringLiteral("checked"), checked}};
    if (!vertical)
        out.insert(QStringLiteral("note"),
                   QStringLiteral("The canvas is not vertical: these margins are meant for 9:16 Shorts, Reels and TikTok"));
    return ok(out);
}

} // namespace drift::mcp
