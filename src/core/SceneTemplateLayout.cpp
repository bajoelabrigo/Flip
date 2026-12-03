#include "SceneTemplateLayout.h"

#include "core/TimelineOps.h"

#include <QHash>
#include <algorithm>
#include <limits>

#include <tuple>

namespace drift {

namespace {

// value → value * scale + offset, tangents included (their dy is in value units).
void mapTrack(KeyframeTrack<double> &track, double scale, double offset, double implicitValue)
{
    if (track.isEmpty()) {
        track.setKeyframe(0, implicitValue * scale + offset);
        return;
    }
    KeyframeTrack<double> mapped;
    mapped.copySettingsFrom(track);
    const QMap<TimeUs, Keyframe<double>> &keys = track.keyframes();
    for (auto it = keys.constBegin(); it != keys.constEnd(); ++it) {
        Keyframe<double> key = it.value();
        key.value = key.value * scale + offset;
        key.inDy *= scale;
        key.outDy *= scale;
        mapped.setKeyframe(it.key(), key);
    }
    track = mapped;
}

void scaleKeyed(QMap<QString, KeyframeTrack<double>> &keyframes, const QString &name, double scale)
{
    auto it = keyframes.find(name);
    if (it != keyframes.end() && !it->isEmpty())
        mapTrack(*it, scale, 0.0, 0.0);
}

// A shape's lengths in project px grown with its box (0.32, the cartoon packs: a brush stroke in a Short kept its
// full width while the drawing shrank). Corner radius, the paint stack's widths, offsets and blurs (as a text's),
// and the operators measured in px, their keys too.
void scaleShapeStyle(ShapeStyle &s, double f)
{
    if (!(f > 0.0) || qFuzzyCompare(f, 1.0))
        return;
    for (double ShapeStyle::*field : {&ShapeStyle::cornerRadius, &ShapeStyle::wiggleSize, &ShapeStyle::wiggleDetail,
                                      &ShapeStyle::offsetPath, &ShapeStyle::zigzagSize, &ShapeStyle::repeatX,
                                      &ShapeStyle::repeatY, &ShapeStyle::erodeSize, &ShapeStyle::dripLength,
                                      &ShapeStyle::dripWidth, &ShapeStyle::dripFall})
        s.*field *= f;
    for (const char *key : {"cornerRadius", "wiggleSize", "wiggleDetail", "offsetPath", "zigzagSize", "repeatX",
                            "repeatY", "erodeSize", "dripLength", "dripWidth", "dripFall"})
        scaleKeyed(s.keyframes, QLatin1String(key), f);
    for (TextShadingLayer &layer : s.layers) {
        layer.offsetX *= f;
        layer.offsetY *= f;
        layer.blur *= f;
        layer.width *= f;
        layer.spread *= f;
        layer.sketchLength *= f;
        layer.sketchDeviation *= f;
        for (const char *field : {"width", "offsetX", "offsetY", "blur"})
            scaleKeyed(s.keyframes, QStringLiteral("layer.%1.%2").arg(layer.id, QLatin1String(field)), f);
    }
}

// A mask measured on the canvas (0..1 of fromW×fromH) moved with the art, px → px * scale + offset, and
// measured again on the toW×toH canvas: centre, size, outline points and their keys, and the feather (px) and
// expand (a fraction of the short side) grown the same.
void mapCanvasMask(Mask &m, int fromW, int fromH, int toW, int toH, double scale, double offsetX, double offsetY)
{
    const double ax = fromW * scale / toW;
    const double ay = fromH * scale / toH;
    const double bx = offsetX / toW;
    const double by = offsetY / toH;
    const double expandScale = double(qMin(fromW, fromH)) * scale / qMax(1, qMin(toW, toH));
    m.x = m.x * ax + bx;
    m.y = m.y * ay + by;
    m.w *= ax;
    m.h *= ay;
    m.feather *= scale;
    m.expand *= expandScale;
    const auto mapPoint = [&](QPointF &p) { p = QPointF(p.x() * ax + bx, p.y() * ay + by); };
    for (QPointF &p : m.points)
        mapPoint(p);
    for (auto it = m.pathKeys.begin(); it != m.pathKeys.end(); ++it) {
        for (QPointF &p : it.value())
            mapPoint(p);
    }
    for (auto it = m.keyframes.begin(); it != m.keyframes.end(); ++it) {
        if (it->isEmpty())
            continue;
        if (it.key() == QLatin1String("x"))
            mapTrack(*it, ax, bx, 0.0);
        else if (it.key() == QLatin1String("y"))
            mapTrack(*it, ay, by, 0.0);
        else if (it.key() == QLatin1String("w"))
            mapTrack(*it, ax, 0.0, 0.0);
        else if (it.key() == QLatin1String("h"))
            mapTrack(*it, ay, 0.0, 0.0);
        else if (it.key() == QLatin1String("feather"))
            mapTrack(*it, scale, 0.0, 0.0);
        else if (it.key() == QLatin1String("expand"))
            mapTrack(*it, expandScale, 0.0, 0.0);
    }
}

} // namespace

namespace {

// Every visual clip's box, value → value * scale + offset. A loose adjustment layer (over everything below, not
// a lane of one clip) measures its masks on the canvas: they move with the art too (0.32, the glass lower
// thirds: the blur under the glass stayed where the glass had been).
void mapLayout(QList<Track> &tracks, int fromW, int fromH, int toW, int toH, double scale, double offsetX,
               double offsetY, const QList<const Clip *> &leave = {}, bool masks = true)
{
    for (Track &track : tracks) {
        if (!masks)
            break;
        if (track.type == TrackType::Audio || track.isAdjustmentLane())
            continue;
        for (Clip &clip : track.clips) {
            // Its own box does not matter (it may be stretched with the backdrops); one pinned to a clip measures
            // its masks on that clip instead.
            if (clip.type != ClipType::Adjustment || !clip.linkedClipId.isEmpty())
                continue;
            mapCanvasMask(clip.mask, fromW, fromH, toW, toH, scale, offsetX, offsetY);
            for (Mask &extra : clip.extraMasks)
                mapCanvasMask(extra, fromW, fromH, toW, toH, scale, offsetX, offsetY);
        }
    }
    for (Track &track : tracks) {
        if (track.type == TrackType::Audio)
            continue;
        for (Clip &clip : track.clips) {
            if (clip.type == ClipType::Audio)
                continue;
            // A box that is the canvas itself (transform layers) follows the canvas, not the art.
            if (clipBoxIsCanvasReferenced(clip) || leave.contains(&clip))
                continue;
            mapTrack(clip.transformX, scale, offsetX, 0.0);
            mapTrack(clip.transformY, scale, offsetY, 0.0);
            mapTrack(clip.transformW, scale, 0.0, fromW);
            mapTrack(clip.transformH, scale, 0.0, fromH);
            if (!clip.positionZ.isEmpty())
                mapTrack(clip.positionZ, scale, 0.0, 0.0);
            // The parent's pose at the link moves the same way as the parent, so the child keeps its place on it.
            if (!clip.parentId.isEmpty())
                clip.parentRest = clip.parentRest * QTransform(scale, 0.0, 0.0, scale, offsetX, offsetY);
            if (clip.type == ClipType::Text || clip.type == ClipType::Subtitle) {
                scaleTextStyle(clip.textStyle, scale);
            } else if (clip.type == ClipType::Shape) {
                scaleShapeStyle(clip.shapeStyle, scale);
            }
        }
    }
}

double valueAtKey(const KeyframeTrack<double> &track, TimeUs at, double implicitValue)
{
    return track.isEmpty() ? implicitValue : track.evaluateAt(at);
}

} // namespace

void scaleTemplateLayout(QList<Track> &tracks, int fromW, int fromH, int toW, int toH)
{
    if (fromW <= 0 || fromH <= 0 || toW <= 0 || toH <= 0 || (fromW == toW && fromH == toH))
        return;
    const double scale = qMin(double(toW) / fromW, double(toH) / fromH);
    mapLayout(tracks, fromW, fromH, toW, toH, scale, (toW - fromW * scale) / 2.0, (toH - fromH * scale) / 2.0);
}

void coverTemplateLayout(QList<Track> &tracks, int fromW, int fromH, int toW, int toH)
{
    if (fromW <= 0 || fromH <= 0 || toW <= 0 || toH <= 0 || (fromW == toW && fromH == toH))
        return;
    const double scale = qMax(double(toW) / fromW, double(toH) / fromH);
    const double offsetX = (toW - fromW * scale) / 2.0;
    const double offsetY = (toH - fromH * scale) / 2.0;
    // Its titles are not cut (0.32.3, a wipe with a title in a Short: grown with the wipe, the words fell off the
    // sides). All of them together (a title split in words or letters stays one title): the middle of what they draw
    // goes where the cover puts it, and they grow only as much as fitting the whole template inside would, never
    // wider than the frame's safe width, and kept on the frame.
    QList<const Clip *> texts;
    QList<const Clip *> others;
    QRectF textArt;
    // Non-const on purpose: detaches the lists now, so the pointers still match when mapLayout walks them.
    for (Track &track : tracks) {
        if (track.type == TrackType::Audio)
            continue;
        for (Clip &clip : track.clips) {
            if (clip.type == ClipType::Audio || clipBoxIsCanvasReferenced(clip))
                continue;
            if (clip.type != ClipType::Text && clip.type != ClipType::Subtitle) {
                others.append(&clip);
                continue;
            }
            texts.append(&clip);
            QList<TimeUs> times{0};
            for (const KeyframeTrack<double> *t : {&clip.transformX, &clip.transformY, &clip.transformW, &clip.transformH})
                for (auto it = t->keyframes().constBegin(); it != t->keyframes().constEnd(); ++it)
                    times.append(it.key());
            for (const TimeUs at : std::as_const(times)) {
                const QRectF box = QRectF(valueAtKey(clip.transformX, at, 0.0), valueAtKey(clip.transformY, at, 0.0),
                                          valueAtKey(clip.transformW, at, fromW), valueAtKey(clip.transformH, at, fromH))
                                       .normalized();
                if (box.width() > 0 && box.height() > 0)
                    textArt = textArt.isNull() ? box : textArt.united(box);
            }
        }
    }
    if (texts.isEmpty() || textArt.isNull()) {
        mapLayout(tracks, fromW, fromH, toW, toH, scale, offsetX, offsetY);
        return;
    }
    mapLayout(tracks, fromW, fromH, toW, toH, scale, offsetX, offsetY, texts);
    const double safeLeft = toW * 0.04;
    const double safeWidth = toW * 0.92;
    double textScale = qMin(double(toW) / fromW, double(toH) / fromH);
    textScale = qMin(textScale, qMin(safeWidth / textArt.width(), double(toH) / textArt.height()));
    const QPointF centre(textArt.center().x() * scale + offsetX, textArt.center().y() * scale + offsetY);
    const double w = textArt.width() * textScale;
    const double h = textArt.height() * textScale;
    const double x = qBound(safeLeft, centre.x() - w / 2.0, qMax(safeLeft, safeLeft + safeWidth - w));
    const double y = qBound(0.0, centre.y() - h / 2.0, qMax(0.0, toH - h));
    mapLayout(tracks, fromW, fromH, toW, toH, textScale, x - textArt.x() * textScale, y - textArt.y() * textScale,
              others, false);
}

namespace {

// A box drawn over the whole canvas at every key (a backdrop, a shade, a flash): it keeps covering the canvas.
bool coversCanvas(const Clip &clip, int fromW, int fromH)
{
    QList<TimeUs> times{0};
    for (const KeyframeTrack<double> *t : {&clip.transformX, &clip.transformY, &clip.transformW, &clip.transformH})
        for (auto it = t->keyframes().constBegin(); it != t->keyframes().constEnd(); ++it)
            times.append(it.key());
    for (const TimeUs at : std::as_const(times)) {
        const double w = valueAtKey(clip.transformW, at, fromW);
        const double h = valueAtKey(clip.transformH, at, fromH);
        if (w < fromW * 0.98 || h < fromH * 0.98)
            return false;
    }
    return true;
}

} // namespace

namespace {

// Where the art (template px) goes on the toW×toH canvas: value → value * scale + offset.
void overlayMapping(const QRectF &art, int fromW, int fromH, int toW, int toH, OverlayFit fit, double *scale,
                    double *offsetX, double *offsetY)
{
    const bool tall = toH > toW;
    if (fit == OverlayFit::LowerThird) {
        // As wide as 92 % of the frame, never taller than a third of it, never more than twice its own size.
        *scale = qMin(2.0, qMin(toW * 0.92 / art.width(), toH * 0.34 / art.height()));
        *offsetX = (toW - art.width() * *scale) / 2.0 - art.x() * *scale;
        // Its bottom on the lower part of the frame: a Short keeps clear of the captions and buttons near the
        // bottom; a wide video sits on its usual lower third.
        const double bottom = tall ? toH * 0.74 : toH * 0.88;
        *offsetY = bottom - (art.y() + art.height()) * *scale;
    } else {
        // Same size against the short side (what reads the same on a phone and on a TV), kept where it was
        // (a corner stays a corner, the middle the middle), inside the part of the frame nothing covers: a Short
        // keeps clear of the captions and buttons at the bottom and on the right.
        const QRectF safe = tall ? QRectF(toW * 0.04, toH * 0.06, toW * 0.92, toH * 0.74)
                                 : QRectF(toW * 0.04, toH * 0.05, toW * 0.92, toH * 0.90);
        const double shortSide = double(qMin(toW, toH)) / qMax(1, qMin(fromW, fromH));
        *scale = qMin(qMin(2.0, shortSide), qMin(safe.width() / art.width(), safe.height() / art.height()));
        const double w = art.width() * *scale;
        const double h = art.height() * *scale;
        double x = art.center().x() / fromW * toW - w / 2.0;
        double y = art.center().y() / fromH * toH - h / 2.0;
        x = qBound(safe.left(), x, safe.right() - w);
        y = qBound(safe.top(), y, safe.bottom() - h);
        *offsetX = x - art.x() * *scale;
        *offsetY = y - art.y() * *scale;
    }
}

} // namespace

void fitOverlayLayout(QList<Track> &tracks, int fromW, int fromH, int toW, int toH, OverlayFit fit,
                      const QRectF *artOverride, const QRectF *minArt)
{
    if (fromW <= 0 || fromH <= 0 || toW <= 0 || toH <= 0)
        return;
    if (artOverride && artOverride->width() > 0 && artOverride->height() > 0) {
        // The package says what it draws: every clip follows that box, the canvas-sized drawing included.
        double scale = 1.0;
        double offsetX = 0.0;
        double offsetY = 0.0;
        overlayMapping(*artOverride, fromW, fromH, toW, toH, fit, &scale, &offsetX, &offsetY);
        mapLayout(tracks, fromW, fromH, toW, toH, scale, offsetX, offsetY);
        return;
    }
    const QRectF canvas(0, 0, fromW, fromH);
    // What it draws: every visual clip's box at each of its keys (and at its start), the part on the canvas (a
    // piece that slides in from outside is not drawn out there).
    QRectF art;
    QList<Clip *> backdrops;
    QList<const Clip *> leave;
    QList<const Clip *> artClips;
    TimeUs firstStart = std::numeric_limits<TimeUs>::max();
    TimeUs lastEnd = 0;
    for (Track &track : tracks) {
        if (track.type == TrackType::Audio)
            continue;
        for (Clip &clip : track.clips) {
            if (clip.type == ClipType::Audio || clipBoxIsCanvasReferenced(clip))
                continue;
            firstStart = qMin(firstStart, clip.timelineStart);
            lastEnd = qMax(lastEnd, clip.timelineStart + clip.timelineDuration);
            const bool text = clip.type == ClipType::Text || clip.type == ClipType::Subtitle;
            if (clip.layoutRole == QLatin1String("backdrop") || clip.layoutRole == QLatin1String("cover")
                || (clip.layoutRole.isEmpty() && !text && coversCanvas(clip, fromW, fromH))) {
                backdrops.append(&clip);
                continue;
            }
            artClips.append(&clip);
            QList<TimeUs> times{0};
            for (const KeyframeTrack<double> *t : {&clip.transformX, &clip.transformY, &clip.transformW, &clip.transformH})
                for (auto it = t->keyframes().constBegin(); it != t->keyframes().constEnd(); ++it)
                    times.append(it.key());
            for (const TimeUs at : std::as_const(times)) {
                QRectF box(valueAtKey(clip.transformX, at, 0.0), valueAtKey(clip.transformY, at, 0.0),
                           valueAtKey(clip.transformW, at, fromW), valueAtKey(clip.transformH, at, fromH));
                box = box.normalized().intersected(canvas);
                // A box as big as the canvas is a backdrop, not the art.
                if (box.width() <= 0 || box.height() <= 0 || (box.width() >= fromW * 0.98 && box.height() >= fromH * 0.98))
                    continue;
                art = art.isNull() ? box : art.united(box);
            }
        }
    }
    // The design where it holds still (2026-11-09, the LOGO pack: a line flying in from the side, glitch slices
    // sweeping across, made the design look as wide as the frame and it came out small and off to one side in a
    // Short): what is on screen at the middle of the piece. Everything it did before or after is left out; with
    // nothing on screen there, every key counts as before.
    if (!art.isNull() && lastEnd > firstStart) {
        QRectF hold;
        for (const double f : {0.5, 0.6, 0.7}) {
            const TimeUs at = firstStart + TimeUs(double(lastEnd - firstStart) * f);
            for (const Clip *clip : std::as_const(artClips)) {
                if (at < clip->timelineStart || at >= clip->timelineStart + clip->timelineDuration)
                    continue;
                const TimeUs rel = at - clip->timelineStart;
                if (valueAtKey(clip->opacity, rel, 1.0) < 0.02)
                    continue;
                QRectF box(valueAtKey(clip->transformX, rel, 0.0), valueAtKey(clip->transformY, rel, 0.0),
                           valueAtKey(clip->transformW, rel, fromW), valueAtKey(clip->transformH, rel, fromH));
                box = box.normalized().intersected(canvas);
                if (box.width() <= 0 || box.height() <= 0
                    || (box.width() >= fromW * 0.98 && box.height() >= fromH * 0.98))
                    continue;
                hold = hold.isNull() ? box : hold.united(box);
            }
        }
        if (!hold.isNull() && hold.width() > 0 && hold.height() > 0)
            art = hold;
    }
    // The design once it is all there: from a quarter of the piece to its end (an end screen's video cards and
    // a list's rows come in after the middle; measured at the middle only, the fit grew the design until they
    // were cut at both sides of a Short, window QA 0.32.3). The fly-ins of the first quarter stay out.
    QRectF settled;
    if (!art.isNull() && lastEnd > firstStart) {
        for (const double f : {0.25, 0.35, 0.45, 0.55, 0.65, 0.75, 0.85, 0.95}) {
            const TimeUs at = firstStart + TimeUs(double(lastEnd - firstStart) * f);
            for (const Clip *clip : std::as_const(artClips)) {
                if (at < clip->timelineStart || at >= clip->timelineStart + clip->timelineDuration)
                    continue;
                const TimeUs rel = at - clip->timelineStart;
                if (valueAtKey(clip->opacity, rel, 1.0) < 0.02)
                    continue;
                QRectF box(valueAtKey(clip->transformX, rel, 0.0), valueAtKey(clip->transformY, rel, 0.0),
                           valueAtKey(clip->transformW, rel, fromW), valueAtKey(clip->transformH, rel, fromH));
                box = box.normalized().intersected(canvas);
                if (box.width() <= 0 || box.height() <= 0
                    || (box.width() >= fromW * 0.98 && box.height() >= fromH * 0.98))
                    continue;
                settled = settled.isNull() ? box : settled.united(box);
            }
        }
    }
    if (art.isNull() || art.width() <= 0 || art.height() <= 0) {
        // A template that is all background (2026-11-09: the spiral, the arcs, the lines of the YouTube pack): the
        // whole drawing grows evenly about the middle until it covers the frame, like a video put in another shape,
        // so its pieces stay together. Without a "cover" piece it fits inside the frame as before.
        const bool cover = std::any_of(backdrops.cbegin(), backdrops.cend(),
                                       [](const Clip *c) { return c->layoutRole == QLatin1String("cover"); });
        if (cover && (fromW != toW || fromH != toH)) {
            const double s = qMax(double(toW) / fromW, double(toH) / fromH);
            mapLayout(tracks, fromW, fromH, toW, toH, s, (toW - fromW * s) / 2.0, (toH - fromH * s) / 2.0);
            return;
        }
        scaleTemplateLayout(tracks, fromW, fromH, toW, toH);
        return;
    }
    if (minArt && !minArt->isEmpty()) {
        art = art.united(*minArt);
        settled = QRectF();
    }
    double scale = 1.0;
    double offsetX = 0.0;
    double offsetY = 0.0;
    overlayMapping(art, fromW, fromH, toW, toH, fit, &scale, &offsetX, &offsetY);
    if (!settled.isNull() && fit == OverlayFit::Keep) {
        // Whatever of the settled design would fall off the frame: fit that whole instead.
        const QRectF placed(settled.x() * scale + offsetX, settled.y() * scale + offsetY, settled.width() * scale,
                            settled.height() * scale);
        const double slack = 0.01 * qMin(toW, toH);
        if (placed.left() < -slack || placed.top() < -slack || placed.right() > toW + slack
            || placed.bottom() > toH + slack)
            overlayMapping(settled.united(art), fromW, fromH, toW, toH, fit, &scale, &offsetX, &offsetY);
    }
    // The backdrops go on covering the frame: stretched to it, not moved with the art.
    const double sx = double(toW) / fromW;
    const double sy = double(toH) / fromH;
    for (Clip *clip : std::as_const(backdrops)) {
        if (clip->type == ClipType::Text || clip->type == ClipType::Subtitle) {
            // A word behind (a giant ghost, a wall of words) keeps its size and moves with the frame: its centre
            // goes where the frame takes it, so it is not squeezed into another wrap.
            QList<TimeUs> times{0};
            for (const KeyframeTrack<double> *t : {&clip->transformX, &clip->transformY, &clip->transformW, &clip->transformH})
                for (auto it = t->keyframes().constBegin(); it != t->keyframes().constEnd(); ++it)
                    times.append(it.key());
            const double w0 = valueAtKey(clip->transformW, 0, fromW);
            const double h0 = valueAtKey(clip->transformH, 0, fromH);
            mapTrack(clip->transformX, 1.0, (sx - 1.0) * (valueAtKey(clip->transformX, 0, 0.0) + w0 / 2.0), 0.0);
            mapTrack(clip->transformY, 1.0, (sy - 1.0) * (valueAtKey(clip->transformY, 0, 0.0) + h0 / 2.0), 0.0);
            leave.append(clip);
            continue;
        }
        // A band or a panel stretches with the frame; a round shape, a star or a picture would turn into an oval or
        // a squashed photo, so those grow evenly about the middle until they cover as much as before.
        // A "cover" piece grows evenly whatever it is, so the pieces of one drawing stay together.
        const bool even = clip->layoutRole == QLatin1String("cover")
            || clip->type == ClipType::Image || clip->type == ClipType::Video
            || clip->type == ClipType::Vector
            || (clip->type == ClipType::Shape && clip->shapeStyle.kind != ShapeKind::Rectangle
                && clip->shapeStyle.kind != ShapeKind::RoundedRectangle);
        if (even) {
            const double s = qMax(sx, sy);
            mapTrack(clip->transformX, s, (toW - fromW * s) / 2.0, 0.0);
            mapTrack(clip->transformY, s, (toH - fromH * s) / 2.0, 0.0);
            mapTrack(clip->transformW, s, 0.0, fromW);
            mapTrack(clip->transformH, s, 0.0, fromH);
            if (clip->type == ClipType::Shape)
                scaleShapeStyle(clip->shapeStyle, s);
            leave.append(clip);
            continue;
        }
        mapTrack(clip->transformX, sx, 0.0, 0.0);
        mapTrack(clip->transformY, sy, 0.0, 0.0);
        mapTrack(clip->transformW, sx, 0.0, fromW);
        mapTrack(clip->transformH, sy, 0.0, fromH);
        if (clip->type == ClipType::Shape)
            scaleShapeStyle(clip->shapeStyle, qMin(sx, sy));
        leave.append(clip);
    }
    // A photo that fills the frame behind the design and shows only through a mask (a word, a strip, a window):
    // the photo goes on filling the frame, the window follows the design (it would be stretched with the frame).
    QHash<QString, const Clip *> backdropById;
    for (const Clip *clip : std::as_const(backdrops)) {
        // A "cover" picture grows evenly with its mask (2026-11-09): the mask is in its own box and follows it.
        if (clip->layoutRole != QLatin1String("cover"))
            backdropById.insert(clip->id, clip);
    }
    for (Track &track : tracks) {
        for (Clip &clip : track.clips) {
            if (clip.type != ClipType::Adjustment || clip.adjustmentKind != AdjustmentKind::Mask
                || clip.linkedClipId.isEmpty() || !backdropById.contains(clip.linkedClipId))
                continue;
            // The mask is in the photo's own box, and the photo is no longer the frame's size: one grown evenly to
            // cover a Short is far wider than it (window QA 0.32.3: an end screen's video windows came out three
            // times too wide, cut at both sides). The window keeps its place on the design, measured on the photo.
            const Clip *photo = backdropById.value(clip.linkedClipId);
            const double boxX = valueAtKey(photo->transformX, 0, 0.0);
            const double boxY = valueAtKey(photo->transformY, 0, 0.0);
            const double boxW = qMax(1.0, valueAtKey(photo->transformW, 0, toW));
            const double boxH = qMax(1.0, valueAtKey(photo->transformH, 0, toH));
            const auto remap = [&](double norm, bool horizontal, bool size) {
                const double from = horizontal ? fromW : fromH;
                const double to = horizontal ? boxW : boxH;
                const double offset = (horizontal ? offsetX : offsetY) - (horizontal ? boxX : boxY);
                return size ? norm * from * scale / to : (norm * from * scale + offset) / to;
            };
            Mask &m = clip.mask;
            m.x = remap(m.x, true, false);
            m.y = remap(m.y, false, false);
            m.w = remap(m.w, true, true);
            m.h = remap(m.h, false, true);
            for (const auto &[key, horizontal, size] : {std::tuple{QStringLiteral("x"), true, false},
                                                       std::tuple{QStringLiteral("y"), false, false},
                                                       std::tuple{QStringLiteral("w"), true, true},
                                                       std::tuple{QStringLiteral("h"), false, true}}) {
                auto it = m.keyframes.find(key);
                if (it == m.keyframes.end() || it->isEmpty())
                    continue;
                const double from = horizontal ? fromW : fromH;
                const double to = horizontal ? boxW : boxH;
                const double offset = (horizontal ? offsetX : offsetY) - (horizontal ? boxX : boxY);
                mapTrack(*it, from * scale / to, size ? 0.0 : offset / to, 0.0);
            }
        }
    }
    mapLayout(tracks, fromW, fromH, toW, toH, scale, offsetX, offsetY, leave);
}

void fitLowerThirdLayout(QList<Track> &tracks, int fromW, int fromH, int toW, int toH)
{
    fitOverlayLayout(tracks, fromW, fromH, toW, toH, OverlayFit::LowerThird);
}

QRectF coverSourceFrame(const QSizeF &mediaSize, const QSizeF &slotSize, const QRectF &within)
{
    if (mediaSize.width() <= 0 || mediaSize.height() <= 0 || slotSize.width() <= 0
        || slotSize.height() <= 0 || within.width() <= 0 || within.height() <= 0) {
        return within;
    }
    const double mediaAspect = (mediaSize.width() * within.width()) / (mediaSize.height() * within.height());
    const double slotAspect = slotSize.width() / slotSize.height();
    QRectF frame = within;
    if (mediaAspect > slotAspect) {
        // Wider than the slot: keep the full height, take the middle of the width.
        const double w = within.width() * slotAspect / mediaAspect;
        frame.setX(within.x() + (within.width() - w) / 2.0);
        frame.setWidth(w);
    } else if (mediaAspect < slotAspect) {
        const double h = within.height() * mediaAspect / slotAspect;
        frame.setY(within.y() + (within.height() - h) / 2.0);
        frame.setHeight(h);
    }
    return frame;
}

} // namespace drift
