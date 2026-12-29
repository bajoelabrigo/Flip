// Scene templates (CapCut-style): insert a packaged little edit as one composition, list its
// slots and texts, and fill them. See engine/SceneTemplateCatalog.h for the package format.

#include "AppController.h"

#include "AssetLibrary.h"
#include "MarketClient.h"
#include "MediaBinController.h"
#include "McpController.h"
#include "McpDetail.h"
#include "core/SceneTemplateLayout.h"
#include "core/SceneTemplateTools.h"
#include "core/TemplateHold.h"
#include "core/TimelineOps.h"
#include "core/TextAnimationPreset.h"
#include "core/TextPresetStore.h"
#include "core/Transition.h"
#include "engine/AudioOnsets.h"
#include "engine/EffectCatalog.h"
#include "engine/TransitionCatalog.h"
#include "engine/MediaProbe.h"
#include "engine/FrameCompositor.h"
#include "engine/GpuCompositor.h"
#include "engine/SceneTemplateCatalog.h"
#include "engine/TextLayout.h"

#include <QCryptographicHash>
#include <functional>
#include <QMetaMethod>
#include <QDateTime>
#include <QFontDatabase>
#include <QLocale>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPointer>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QUrl>
#include <QRegularExpression>
#include <QUuid>
#include <cmath>
#include <QLineF>
#include <QtConcurrent>
#include <QtMath>

#include <limits>
#include <optional>

#include <algorithm>
#include <memory>

namespace {

const QLatin1String kSceneTemplateKind("scene-template");

QJsonObject sceneGenerator(const drift::MediaAsset &asset)
{
    if (asset.kind != drift::MediaKind::Composite
        || asset.generator.value(QStringLiteral("kind")).toString() != kSceneTemplateKind) {
        return {};
    }
    return asset.generator;
}

drift::Clip *findClipAnywhere(drift::Project &project, const QString &clipId)
{
    drift::Clip *found = nullptr;
    project.forEachTrackList([&](QList<drift::Track> &tracks) {
        for (drift::Track &track : tracks) {
            for (drift::Clip &clip : track.clips) {
                if (!found && clip.id == clipId)
                    found = &clip;
            }
        }
    });
    return found;
}

// The slot's box at its first frame: what a filling picture is cut to match.
// A template text the user changed shrinks into its box, as CapCut does (0.32.3, window QA: a longer text wrapped
// over the other texts, spilled out of a lower third's bar or was cut by the composition). A text that already fits
// keeps its size; the box stays the template's (shrink to fit never grows it).
// The masks linked to a text (an AE reveal: the words rise into a window) are in the text box's own 0..1 space: a
// narrower box shrank its window with it and cut a longer text's last letters («new» -> «nuev», Spanish cards QA,
// 0.32.4). The window keeps its place on the design, measured on the new box.
void keepLinkedMasks(QList<drift::Track> &tracks, const QString &clipId, double oldX, double oldW, double newX,
                     double newW)
{
    if (newW <= 0.0 || oldW <= 0.0)
        return;
    const double scale = oldW / newW;
    const double offset = (oldX - newX) / newW;
    for (drift::Track &track : tracks) {
        for (drift::Clip &mask : track.clips) {
            if (mask.type != drift::ClipType::Adjustment || mask.adjustmentKind != drift::AdjustmentKind::Mask
                || mask.linkedClipId != clipId)
                continue;
            drift::Mask &m = mask.mask;
            m.x = m.x * scale + offset;
            m.w = m.w * scale;
            for (const auto &[key, size] : {std::pair{QStringLiteral("x"), false}, std::pair{QStringLiteral("w"), true}}) {
                auto it = m.keyframes.find(key);
                if (it == m.keyframes.end() || it->isEmpty())
                    continue;
                const QMap<drift::TimeUs, drift::Keyframe<double>> keys = it->keyframes();
                for (auto key = keys.constBegin(); key != keys.constEnd(); ++key) {
                    drift::Keyframe<double> moved = key.value();
                    moved.value = moved.value * scale + (size ? 0.0 : offset);
                    moved.inDy *= scale;
                    moved.outDy *= scale;
                    it->setKeyframe(key.key(), moved);
                }
            }
        }
    }
}

// The same, for a text somewhere in the project (its masks are on its own composition's tracks).
std::function<void(double, double, double, double)> keepMasksIn(drift::Project &project, const QString &clipId)
{
    return [&project, clipId](double oldX, double oldW, double newX, double newW) {
        project.forEachTrackList([&](QList<drift::Track> &tracks) {
            keepLinkedMasks(tracks, clipId, oldX, oldW, newX, newW);
        });
    };
}

// Every key says the same (a box written key by key that never changes size).
bool stillTrack(const drift::KeyframeTrack<double> &track)
{
    const QMap<drift::TimeUs, drift::Keyframe<double>> &keys = track.keyframes();
    if (keys.isEmpty())
        return false;
    const double first = keys.first().value;
    return std::all_of(keys.constBegin(), keys.constEnd(),
                       [first](const drift::Keyframe<double> &key) { return qAbs(key.value - first) < 0.5; });
}

void mapKeys(drift::KeyframeTrack<double> &track, const std::function<double(drift::TimeUs, double)> &to, double slope)
{
    const QMap<drift::TimeUs, drift::Keyframe<double>> keys = track.keyframes();
    for (auto it = keys.constBegin(); it != keys.constEnd(); ++it) {
        drift::Keyframe<double> key = it.value();
        key.value = to(it.key(), key.value);
        key.inDy *= slope;
        key.outDy *= slope;
        track.setKeyframe(it.key(), key);
    }
}

// Resizes a text's box by `fx` and `fy`, holding the side its letters start from: the left edge of a left-aligned
// text stays where it is, also on a turned one, and at every key of a moving one.
void resizeTextBox(drift::Clip &clip, double fx, double fy)
{
    const drift::KeyframeTrack<double> w = clip.transformW;
    const drift::KeyframeTrack<double> h = clip.transformH;
    if (w.isEmpty() && h.isEmpty())
        return;
    const drift::TextAlign align = clip.textStyle.align;
    const double partX = align == drift::TextAlign::Right ? 1.0 : align == drift::TextAlign::Center ? 0.5 : 0.0;
    const drift::TextVAlign valign = clip.textStyle.valign;
    const double partY = valign == drift::TextVAlign::Bottom ? 1.0 : valign == drift::TextVAlign::Middle ? 0.5 : 0.0;
    if (clip.transformX.isEmpty())
        clip.transformX.setKeyframe(0, 0.0);
    if (clip.transformY.isEmpty())
        clip.transformY.setKeyframe(0, 0.0);
    const drift::KeyframeTrack<double> rotation = clip.rotation;
    const auto moved = [&](drift::TimeUs t) {
        const double dw = w.isEmpty() ? 0.0 : w.evaluateAt(t) * (1.0 - fx);
        const double dh = h.isEmpty() ? 0.0 : h.evaluateAt(t) * (1.0 - fy);
        const double a = rotation.isEmpty() ? 0.0 : qDegreesToRadians(rotation.evaluateAt(t));
        const double lx = (partX - 0.5) * dw;
        const double ly = (partY - 0.5) * dh;
        return QPointF(dw / 2.0 + std::cos(a) * lx - std::sin(a) * ly, dh / 2.0 + std::sin(a) * lx + std::cos(a) * ly);
    };
    mapKeys(clip.transformX, [&](drift::TimeUs t, double v) { return v + moved(t).x(); }, 1.0);
    mapKeys(clip.transformY, [&](drift::TimeUs t, double v) { return v + moved(t).y(); }, 1.0);
    mapKeys(clip.transformW, [&](drift::TimeUs, double v) { return v * fx; }, fx);
    mapKeys(clip.transformH, [&](drift::TimeUs, double v) { return v * fy; }, fy);
}

// How much of the box's width, from the side the text starts, its reveal windows leave in sight once open (1 = all).
double revealReach(const QList<drift::Track> &tracks, const drift::Clip &text)
{
    double reach = 1.0;
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type != drift::ClipType::Adjustment || clip.adjustmentKind != drift::AdjustmentKind::Mask
                || clip.linkedClipId != text.id || !clip.mask.enabled || clip.mask.invert
                || clip.mask.shape != drift::MaskShape::Rectangle)
                continue;
            double bestX = clip.mask.x;
            double bestW = -1.0;
            const auto keyed = [&clip](const char *name, double plain, drift::TimeUs t) {
                const auto it = clip.mask.keyframes.constFind(QLatin1String(name));
                return it == clip.mask.keyframes.constEnd() || it->isEmpty() ? plain : it->evaluateAt(t);
            };
            for (const double f : {0.3, 0.4, 0.5, 0.6, 0.7}) {
                const drift::TimeUs t = drift::TimeUs(double(text.timelineDuration) * f);
                const double w = keyed("w", clip.mask.w, t);
                if (w > bestW) {
                    bestW = w;
                    bestX = keyed("x", clip.mask.x, t);
                }
            }
            const double left = bestX - bestW / 2.0;
            const double right = bestX + bestW / 2.0;
            const drift::TextAlign align = text.textStyle.align;
            const double seen = align == drift::TextAlign::Right ? 1.0 - left
                                : align == drift::TextAlign::Center ? 2.0 * qMin(0.5 - left, right - 0.5) : right;
            if (seen > 0.05)
                reach = qMin(reach, seen);
        }
    }
    return reach;
}

// The same, for the plate the design's text sits on and for the text beside it (a name and its surname): how much of
// the box is free once the template has settled (0.32.6, window QA: a longer name ran past its plate or over the
// surname). 1 when there is neither.
double roomReach(const QList<drift::Track> &tracks, const drift::Clip &text, const QString &designText)
{
    bool here = false;
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips)
            here = here || clip.id == text.id;
    }
    if (!here || text.type != drift::ClipType::Text || text.transformX.isEmpty() || text.transformY.isEmpty()
        || text.transformW.isEmpty() || text.transformH.isEmpty() || designText.contains(QLatin1Char('\n')))
        return 1.0;
    const auto lineWidth = [](const drift::Clip &clip, const QString &words, double boxW) {
        drift::TextStyle style = clip.textStyle;
        style.wordWrap = false;
        style.runs.clear();
        return drift::text::naturalTextSize(words, style, boxW).width();
    };
    // Where a text's line is drawn at `at` (the composition's time).
    const auto lineOf = [](const drift::Clip &clip, double width, drift::TimeUs at) {
        const drift::TimeUs t = at - clip.timelineStart;
        const double x = clip.transformX.evaluateAt(t);
        const double w = clip.transformW.evaluateAt(t);
        const double em = clip.textStyle.pixelSize;
        const double left = clip.textStyle.align == drift::TextAlign::Right ? x + w - width
                            : clip.textStyle.align == drift::TextAlign::Center ? x + (w - width) / 2.0 : x;
        const double h = clip.transformH.evaluateAt(t);
        const double line = em * qMax(0.5, clip.textStyle.lineHeight);
        const double top = clip.transformY.evaluateAt(t)
                           + (clip.textStyle.valign == drift::TextVAlign::Bottom ? h - line
                              : clip.textStyle.valign == drift::TextVAlign::Middle ? (h - line) / 2.0 : 0.0);
        return QRectF(left, top, width, line);
    };
    const auto turned = [](const drift::Clip &clip) {
        return !clip.rotation.isEmpty() && qAbs(clip.rotation.evaluateAt(clip.timelineDuration / 2)) > 2.0;
    };
    const double boxW = text.transformW.evaluateAt(text.timelineDuration / 2);
    const double width = lineWidth(text, designText, boxW);
    const double em = text.textStyle.pixelSize;
    if (boxW <= 1.0 || width <= 0.0 || width > boxW * 1.02 || turned(text))
        return 1.0;
    const drift::TextAlign align = text.textStyle.align;
    double reach = 1.0;
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips) {
            const bool plate = clip.type == drift::ClipType::Shape;
            if ((!plate && clip.type != drift::ClipType::Text) || clip.id == text.id || clip.parentId != text.parentId
                || clip.transformX.isEmpty() || clip.transformY.isEmpty() || clip.transformW.isEmpty()
                || clip.transformH.isEmpty() || turned(clip))
                continue;
            const double otherWidth = plate ? 0.0
                : qMin(lineWidth(clip, clip.textContent, boxW), clip.transformW.evaluateAt(clip.timelineDuration / 2));
            int met = 0;
            double room = 0.0; // the most it leaves: a plate still opening is not its size yet
            for (const double f : {0.35, 0.45, 0.5, 0.55, 0.65}) {
                const drift::TimeUs at = text.timelineStart + drift::TimeUs(double(text.timelineDuration) * f);
                if (at < clip.timelineStart || at >= clip.timelineStart + clip.timelineDuration)
                    continue;
                const QRectF line = lineOf(text, width, at);
                const double x = text.transformX.evaluateAt(at - text.timelineStart);
                double left = -1e9;
                double right = 1e9;
                if (plate) {
                    const drift::TimeUs t = at - clip.timelineStart;
                    const QRectF box(clip.transformX.evaluateAt(t), clip.transformY.evaluateAt(t),
                                     clip.transformW.evaluateAt(t), clip.transformH.evaluateAt(t));
                    const double cy = line.center().y();
                    if (box.left() > line.left() + em * 0.1 || box.right() < line.right() - em * 0.1
                        || box.top() > cy - em * 0.25 || box.bottom() < cy + em * 0.25)
                        continue;
                    const double air = qBound(em * 0.12, align == drift::TextAlign::Right ? box.right() - line.right()
                                                                                         : line.left() - box.left(),
                                              em * 0.5);
                    left = box.left() + air;
                    right = box.right() - air;
                } else {
                    const QRectF other = lineOf(clip, otherWidth, at);
                    if (qAbs(other.center().y() - line.center().y()) > 0.5 * qMax(em, clip.textStyle.pixelSize))
                        continue;
                    if (other.left() >= line.right() - em * 0.1)
                        right = other.left() - qBound(em * 0.1, other.left() - line.right(), em * 0.3);
                    else if (other.right() <= line.left() + em * 0.1)
                        left = other.right() + qBound(em * 0.1, line.left() - other.right(), em * 0.3);
                    else
                        continue;
                }
                ++met;
                const double middle = x + boxW / 2.0;
                room = qMax(room, align == drift::TextAlign::Right ? x + boxW - left
                                  : align == drift::TextAlign::Center ? 2.0 * qMin(middle - left, right - middle)
                                                                       : right - x);
            }
            if (met >= 3 && room > 0.0)
                reach = qMin(reach, room / boxW);
        }
    }
    return reach;
}

double textReach(const QList<drift::Track> &tracks, const drift::Clip &text, const QString &designText)
{
    return qMin(revealReach(tracks, text), roomReach(tracks, text, designText));
}

double textReachIn(drift::Project &project, const drift::Clip &text, const QString &designText)
{
    double reach = 1.0;
    project.forEachTrackList([&](QList<drift::Track> &tracks) { reach = qMin(reach, textReach(tracks, text, designText)); });
    return reach;
}

// Whether a long title may go to two lines (0.32.8, Jorge: «prefiero que la caja sea más grande para que entre todo el
// texto»): only in a title, not a lower third (a name stays on one line, 0.32.6), not on a plate or shape made for one
// line (the second line would leave it), and the other texts of the template, where the taller box must not land.
struct TwoLineRoom
{
    bool allowed = false;
    QList<QRectF> others; // the other texts' and the slots' boxes at the text's middle time
    double visibleW = 0.0; // how much of the box's line the frame shows, around its centre (0: all of it)
    QSizeF frame;          // the template's frame, where a grown box has to stay
};

TwoLineRoom twoLineRoom(const drift::Project &project, const drift::Clip &text)
{
    TwoLineRoom out;
    if (text.type != drift::ClipType::Text || text.transformX.isEmpty() || text.transformY.isEmpty()
        || text.transformW.isEmpty() || text.transformH.isEmpty())
        return out;
    QString sequenceId;
    for (const QString &id : project.sequenceIds()) {
        for (const drift::Track &track : project.sequenceTracks(id))
            for (const drift::Clip &clip : track.clips)
                if (clip.id == text.id)
                    sequenceId = id;
    }
    const SceneTemplateEntry *entry = nullptr;
    QSizeF frame(project.width(), project.height());
    for (const drift::MediaAsset &asset : project.assets()) {
        if (!sequenceId.isEmpty() && asset.sequenceId == sequenceId
            && asset.generator.value(QStringLiteral("kind")).toString() == kSceneTemplateKind) {
            entry = sceneTemplateForId(asset.generator.value(QStringLiteral("templateId")).toString());
            if (asset.width > 0 && asset.height > 0)
                frame = QSizeF(asset.width, asset.height);
        }
    }
    // A box larger than the frame (tit6-look's giant «look», tit2-creative-inclinado's slanted word): the design's
    // word may be cropped on purpose, a longer title must not be (0.32.8, «Receta fácil…» showed «para toda»).
    if (text.parentId.isEmpty())
        out.frame = frame;
    if (text.parentId.isEmpty() && frame.width() > 0.0 && frame.height() > 0.0) {
        const drift::TimeUs at = text.timelineDuration / 2;
        const QRectF b(text.transformX.evaluateAt(at), text.transformY.evaluateAt(at), text.transformW.evaluateAt(at),
                       text.transformH.evaluateAt(at));
        const double angle = text.rotation.isEmpty() ? 0.0 : qDegreesToRadians(text.rotation.evaluateAt(at));
        const double dx = std::cos(angle), dy = std::sin(angle);
        const QPointF c = b.center();
        // From the centre along the line, the distance to the frame's edge on the nearer side.
        double edge = b.width() / 2.0;
        const auto limit = [&](double from, double d, double size) {
            if (std::abs(d) < 1e-6)
                return;
            edge = qMin(edge, qMin(std::abs((size - from) / d), std::abs(from / d)));
        };
        if (QRectF(QPointF(0, 0), frame).contains(c)) {
            limit(c.x(), dx, frame.width());
            limit(c.y(), dy, frame.height());
            if (edge * 2.0 < b.width() * 0.98)
                out.visibleW = edge * 2.0;
        }
    }
    if (!entry || entry->category == QLatin1String("lowerthird"))
        return out;
    for (const QString &tag : entry->tags) {
        if (tag.startsWith(QLatin1String("kit:lowerthirds")) || tag == QLatin1String("kit:tercios")
            || tag == QLatin1String("tercio") || tag == QLatin1String("vfx:tercios"))
            return out;
    }
    const drift::TimeUs mid = text.timelineStart + text.timelineDuration / 2;
    const auto rectAt = [](const drift::Clip &clip, drift::TimeUs at) {
        const drift::TimeUs t = at - clip.timelineStart;
        return QRectF(clip.transformX.evaluateAt(t), clip.transformY.evaluateAt(t), clip.transformW.evaluateAt(t),
                      clip.transformH.evaluateAt(t));
    };
    const QRectF box = rectAt(text, mid);
    const double line = text.textStyle.pixelSize * qMax(0.5, text.textStyle.lineHeight);
    for (const drift::Track &track : project.sequenceTracks(sequenceId)) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.id == text.id || clip.parentId != text.parentId || mid < clip.timelineStart
                || mid >= clip.timelineStart + clip.timelineDuration || clip.transformX.isEmpty()
                || clip.transformY.isEmpty() || clip.transformW.isEmpty() || clip.transformH.isEmpty())
                continue;
            const QRectF r = rectAt(clip, mid);
            if (clip.type == drift::ClipType::Shape) {
                // A plate under the text about one line tall: the title stays on one line, smaller.
                if (r.contains(box.center()) && r.height() < line * 2.6)
                    return out;
            } else if (clip.type == drift::ClipType::Text && !clip.textContent.trimmed().isEmpty()) {
                out.others.append(r);
            } else if ((clip.type == drift::ClipType::Video || clip.type == drift::ClipType::Image)
                       && !clip.placeholderId.isEmpty() && !r.contains(box.center())) {
                // A photo or video slot beside the title (not the one it is written on): the second line went under
                // it (r-unboxing, window QA 0.32.9: «EDICION» half hidden by the box's photo).
                out.others.append(r);
            }
        }
    }
    out.allowed = true;
    return out;
}

// The words of a text as [start, end).
QList<QPair<int, int>> wordSpans(const QString &text)
{
    QList<QPair<int, int>> out;
    for (int at = 0; at < text.size();) {
        while (at < text.size() && text.at(at).isSpace())
            ++at;
        const int start = at;
        while (at < text.size() && !text.at(at).isSpace())
            ++at;
        if (at > start)
            out.append({start, at});
    }
    return out;
}

// A styled part of the sample («BEVAN **PETERSON**») goes to the words that take its place: by letters, the surname's
// bold landed in the middle of a longer name (window QA, 0.32.6).
void moveRunsToWords(drift::TextStyle &style, const QString &before, const QString &after)
{
    const QList<QPair<int, int>> from = wordSpans(before);
    const QList<QPair<int, int>> to = wordSpans(after);
    if (style.runs.isEmpty() || before == after || from.isEmpty() || to.isEmpty())
        return;
    QList<drift::TextRun> runs;
    for (drift::TextRun run : std::as_const(style.runs)) {
        int first = -1;
        int last = -1;
        for (int i = 0; i < from.size(); ++i) {
            if (from.at(i).second > run.start && from.at(i).first < run.end) {
                first = first < 0 ? i : first;
                last = i;
            }
        }
        if (first < 0)
            continue;
        if (run.start > from.at(first).first || run.end < from.at(last).second) { // part of a word: its letters
            runs.append(run);
            continue;
        }
        const double scale = double(to.size()) / double(from.size());
        const int a = qBound(0, int(std::lround(first * scale)), int(to.size()) - 1);
        const int b = qBound(a, int(std::lround((last + 1) * scale)) - 1, int(to.size()) - 1);
        run.start = to.at(a).first;
        run.end = to.at(b).second;
        runs.append(run);
    }
    style.runs = runs;
}

// A text that comes in letter by letter takes as long as the sample did: a longer name was still being written when
// it was time to leave.
void keepAnimationLength(drift::TextAnimationSlot &slot, const QString &before, const QString &after)
{
    const auto stagger = slot.params.find(QStringLiteral("stagger"));
    if (!slot.isActive() || stagger == slot.params.end() || stagger->type != drift::VectorSlotValue::Type::Scalar)
        return;
    const QString unit = slot.params.value(QStringLiteral("unit")).text;
    const bool words = unit == QLatin1String("word");
    const int from = words ? int(wordSpans(before).size()) : int(before.size());
    const int to = words ? int(wordSpans(after).size()) : int(after.size());
    // Both ways, so typing a long name and then a short one ends where it began; a few letters are never slowed much.
    const int shortest = words ? 2 : 6;
    stagger->scalar *= double(qMax(shortest, from - 1)) / double(qMax(shortest, to - 1));
}

void fitEditedTemplateText(drift::Clip &clip, const QString &designText,
                           const std::function<void(double, double, double, double)> &narrowed, double reach,
                           const TwoLineRoom &twoLines = {})
{
    if (clip.type != drift::ClipType::Text)
        return;
    moveRunsToWords(clip.textStyle, designText, clip.textContent);
    keepAnimationLength(clip.textStyle.animation.in, designText, clip.textContent);
    keepAnimationLength(clip.textStyle.animation.out, designText, clip.textContent);
    // The box is measured against the design's own words: only the first edit, or a short name typed before a long one
    // left the long one tiny (a template's texts come without shrink to fit; the first edit turns it on).
    if (!clip.textStyle.shrinkToFit && !designText.trimmed().isEmpty() && stillTrack(clip.transformW)) {
        const double boxW = clip.transformW.keyframes().first().value;
        drift::TextStyle oneLine = clip.textStyle;
        oneLine.wordWrap = false;
        oneLine.runs.clear();
        const QSizeF natural = drift::text::naturalTextSize(designText, oneLine, boxW);
        if (natural.isValid() && natural.width() > 0.0 && boxW > 1.0) {
            // A box far wider than the design's own text (the drawn effects' texts are 95% of the frame wide) let any
            // text "fit": a long name spilled out of a lower third's pill and off a Short (window QA, 2026-12-03). The
            // box becomes the design text's width with some room, anchored where the text is aligned.
            // (The kits' own boxes, written key by key, are already as wide as their plate.)
            const bool wide = clip.transformW.keyframes().size() == 1 && boxW > 1000.0 && boxW > natural.width() * 1.6;
            double target = wide ? natural.width() * 1.12 + clip.textStyle.pixelSize * 0.2 : boxW;
            // And no wider than the window it appears in, its plate, or the room before the text beside it (0.32.6).
            if (reach < 0.985)
                target = qMin(target, qMax(boxW * reach, natural.width() * 1.05));
            // A text the user wrote stays inside the frame, even where the design's word runs off it.
            if (twoLines.visibleW > 0.0 && clip.textContent != designText)
                target = qMin(target, twoLines.visibleW * 0.94);
            if (target < boxW * 0.99) {
                const double x = clip.transformX.isEmpty() ? 0.0 : clip.transformX.evaluateAt(0);
                resizeTextBox(clip, target / boxW, 1.0);
                if (narrowed)
                    narrowed(x, boxW, clip.transformX.evaluateAt(0), target);
            }
            // One line in the design is one line with a longer text too: wrapped, it broke in the middle of a word
            // and left its plate. A box with room for more lines keeps them.
            const double lineH = clip.textStyle.pixelSize * qMax(0.5, clip.textStyle.lineHeight);
            const double boxH = clip.transformH.isEmpty() ? 0.0 : clip.transformH.evaluateAt(0);
            const double lines = lineH > 0.0 ? boxH / lineH : 0.0;
            if (!designText.contains(QLatin1Char('\n')) && !clip.textContent.contains(QLatin1Char('\n'))
                && natural.width() <= boxW * 1.02
                && (lines < 2.05 || (wide && lines < 2.75))) {
                clip.textStyle.wordWrap = false;
                // A title that would keep less than three quarters of its size on one line goes to two, split at a
                // space, and its box grows to hold them: on a phone a title at half size is hard to read (CapCut and
                // Canva wrap long titles too). Only where twoLineRoom allows it.
                const QString words = clip.textContent.simplified();
                const double nowW = clip.transformW.evaluateAt(0);
                const double room = nowW - qMax(2.0, nowW * 0.03);
                const double oneW = drift::text::naturalTextSize(words, oneLine, 1.0e6).width();
                const double oneScale = oneW > 0.0 ? qMin(1.0, room / oneW) : 1.0;
                if (twoLines.allowed && words.contains(QLatin1Char(' ')) && oneScale < 0.75 && boxH > 0.0) {
                    double best = 1.0e18;
                    QString split;
                    for (int at = words.indexOf(QLatin1Char(' ')); at > 0; at = words.indexOf(QLatin1Char(' '), at + 1)) {
                        const QString two = words.left(at) + QLatin1Char('\n') + words.mid(at + 1);
                        const double w = drift::text::naturalTextSize(two, oneLine, 1.0e6).width();
                        if (w > 0.0 && w < best) {
                            best = w;
                            split = two;
                        }
                    }
                    const double twoScale = best < 1.0e17 ? qMin(1.0, room / best) : 0.0;
                    const QSizeF twoSize = drift::text::naturalTextSize(split, oneLine, 1.0e6);
                    const double needH = twoSize.height() * twoScale * 1.08;
                    const double fy = qMax(1.0, needH / boxH);
                    // The taller box, where it would be: not over another text of the template.
                    const QRectF now(clip.transformX.evaluateAt(0), clip.transformY.evaluateAt(0), nowW, boxH);
                    const double partY = clip.textStyle.valign == drift::TextVAlign::Bottom   ? 1.0
                                         : clip.textStyle.valign == drift::TextVAlign::Middle ? 0.5
                                                                                               : 0.0;
                    QRectF grown(now.x(), now.y() - (fy - 1.0) * boxH * partY, nowW, boxH * fy);
                    // Inside the frame: a title at the top grew up past it and lost its first line (h-texto-receta,
                    // window QA 2026-12-07); it moves down (or up, at the bottom) instead.
                    double slideY = 0.0;
                    const double frameH = twoLines.frame.height();
                    if (frameH > 0.0 && grown.height() < frameH * 0.96) {
                        const double margin = frameH * 0.02;
                        if (grown.top() < margin && now.top() >= -1.0)
                            slideY = margin - grown.top();
                        else if (grown.bottom() > frameH - margin && now.bottom() <= frameH + 1.0)
                            slideY = frameH - margin - grown.bottom();
                        grown.translate(0.0, slideY);
                    }
                    const QRectF lines2 = grown.adjusted(0.0, (grown.height() - needH) / 2.0, 0.0,
                                                         -(grown.height() - needH) / 2.0);
                    bool clear = true;
                    for (const QRectF &other : twoLines.others)
                        clear = clear && !lines2.adjusted(nowW * 0.1, 0.0, -nowW * 0.1, 0.0).intersects(other);
                    if (twoSize.isValid() && twoScale > oneScale * 1.2 && clear) {
                        if (fy > 1.0)
                            resizeTextBox(clip, 1.0, fy);
                        if (slideY != 0.0)
                            mapKeys(clip.transformY, [&](drift::TimeUs, double v) { return v + slideY; }, 1.0);
                        clip.textStyle.wordWrap = true;
                    } else if (twoSize.isValid() && !clear) {
                        // No room to grow (tit2-big-black: «BIG» over «BLACK»): two lines inside the box as it is,
                        // when that is still larger than one (0.32.8, a sentence in «BIG» came out at a third).
                        const double inBox = qMin(twoScale, boxH / (twoSize.height() * 1.08));
                        if (inBox > oneScale * 1.2)
                            clip.textStyle.wordWrap = true;
                    }
                }
            }
        }
    }
    // A box that grows or shrinks with the template (its keys scale it): one line in the design is one line here too,
    // at its widest key. Wrapped, a longer title stacked a second line over the text under it (0.32.7, «LIKE» →
    // «TRUCOS DE SKATE» over the counter).
    if (!clip.textStyle.shrinkToFit && clip.textStyle.wordWrap && !designText.trimmed().isEmpty()
        && !designText.contains(QLatin1Char('\n')) && !clip.textContent.contains(QLatin1Char('\n'))
        && clip.transformW.keyframes().size() > 1 && !stillTrack(clip.transformW) && !clip.transformH.isEmpty()) {
        drift::TimeUs widest = clip.transformW.keyframes().firstKey();
        for (auto it = clip.transformW.keyframes().constBegin(); it != clip.transformW.keyframes().constEnd(); ++it) {
            if (it.value().value > clip.transformW.evaluateAt(widest))
                widest = it.key();
        }
        double boxW = clip.transformW.evaluateAt(widest);
        const double boxH = clip.transformH.evaluateAt(widest);
        drift::TextStyle oneLine = clip.textStyle;
        oneLine.wordWrap = false;
        oneLine.runs.clear();
        const auto size = clip.textStyle.keyframes.constFind(QStringLiteral("pixelSize"));
        if (size != clip.textStyle.keyframes.constEnd() && !size->isEmpty())
            oneLine.pixelSize = size->evaluateAt(widest);
        const QSizeF natural = drift::text::naturalTextSize(designText, oneLine, boxW);
        const double lineH = oneLine.pixelSize * qMax(0.5, clip.textStyle.lineHeight);
        // A keyed box far wider than its own word (tit5-rombo: «GROW» in a box 2.6 times as wide, its diamond
        // much narrower) let a longer title run off the plate at full size (0.32.7). Like the still boxes: the
        // design text's width with some room, at every key.
        if (natural.isValid() && natural.width() > 0.0 && boxW > natural.width() * 1.6) {
            double target = natural.width() * 1.12 + oneLine.pixelSize * 0.2;
            if (reach < 0.985)
                target = qMin(target, qMax(boxW * reach, natural.width() * 1.05));
            if (target < boxW * 0.99) {
                const double x = clip.transformX.isEmpty() ? 0.0 : clip.transformX.evaluateAt(widest);
                resizeTextBox(clip, target / boxW, 1.0);
                if (narrowed)
                    narrowed(x, boxW, clip.transformX.evaluateAt(widest), target);
                boxW = target;
            }
        }
        if (natural.isValid() && natural.width() > 0.0 && natural.width() <= boxW * 1.02 && lineH > 0.0
            && boxH / lineH < 2.05)
            clip.textStyle.wordWrap = false;
    }
    clip.textStyle.shrinkToFit = true;
    clip.textAutoFit = false;
}

QSizeF slotSize(const drift::Clip &clip, int canvasW, int canvasH)
{
    const double w = clip.transformW.isEmpty() ? canvasW : clip.transformW.evaluateAt(0);
    const double h = clip.transformH.isEmpty() ? canvasH : clip.transformH.evaluateAt(0);
    return QSizeF(qMax(1.0, w), qMax(1.0, h));
}

// placeholderId -> the text as the template's package has it, cached by file and time.
void localizeTemplateTracks(QList<drift::Track> &tracks, const SceneTemplateEntry &entry, double frameW);

QHash<QString, QString> originalTemplateTexts(const QString &templateId)
{
    struct Cached
    {
        QDateTime modified;
        QHash<QString, QString> texts;
    };
    static QHash<QString, Cached> cache;
    const SceneTemplateEntry *entry = templateId.isEmpty() ? nullptr : sceneTemplateForId(templateId);
    if (!entry)
        return {};
    const QDateTime modified = QFileInfo(entry->projectPath).lastModified();
    const auto it = cache.constFind(entry->projectPath);
    if (it != cache.constEnd() && it->modified == modified)
        return it->texts;
    QHash<QString, QString> texts;
    QFile file(entry->projectPath);
    if (file.open(QIODevice::ReadOnly)) {
        const QJsonObject root = QJsonDocument::fromJson(file.readAll()).object();
        for (const QJsonValue &track : root.value(QStringLiteral("tracks")).toArray()) {
            for (const QJsonValue &value : track.toObject().value(QStringLiteral("clips")).toArray()) {
                const QJsonObject clip = value.toObject();
                const QString slot = clip.value(QStringLiteral("placeholderId")).toString();
                const QString type = clip.value(QStringLiteral("type")).toString();
                if (slot.isEmpty() || (type != QLatin1String("text") && type != QLatin1String("subtitle")))
                    continue;
                QString text = clip.value(QStringLiteral("textContent")).toString();
                if (text.isEmpty())
                    text = clip.value(QStringLiteral("name")).toString();
                // As the package says it in the UI language: what the user sees when it goes in (0.32.3).
                texts.insert(slot, entry->localizedTexts.value(text, text));
            }
        }
    }
    cache.insert(entry->projectPath, {modified, texts});
    return texts;
}

// Fits a picture whole inside its slot's box, at every key the box has. `share` is how much of that fit it keeps,
// for a box that was cut to a circle.
void containInBox(drift::Clip &clip, const QSizeF &media, int canvasW, int canvasH, double share = 1.0)
{
    if (media.isEmpty())
        return;
    const auto fit = [&media, share](drift::KeyframeTrack<double> &pos, drift::KeyframeTrack<double> &size,
                                     const drift::KeyframeTrack<double> &other, double canvas, double otherCanvas,
                                     bool isWidth) {
        const drift::KeyframeTrack<double> oldPos = pos;
        const drift::KeyframeTrack<double> oldSize = size;
        const auto fitted = [&](drift::TimeUs at) {
            const double own = oldSize.isEmpty() ? canvas : oldSize.evaluateAt(at);
            const double across = other.isEmpty() ? otherCanvas : other.evaluateAt(at);
            const double w = isWidth ? own : across;
            const double h = isWidth ? across : own;
            const double scale = qMin(w / media.width(), h / media.height()) * share;
            return qMakePair(own, (isWidth ? media.width() : media.height()) * scale);
        };
        // A key keeps its own curve when only its value changes; a still box has a single one.
        QSet<drift::TimeUs> times;
        for (const auto *track : {&oldSize, &other}) {
            if (track->keyframes().size() > 1) {
                for (auto it = track->keyframes().constBegin(); it != track->keyframes().constEnd(); ++it)
                    times.insert(it.key());
            }
        }
        const auto timesOf = [&times](const drift::KeyframeTrack<double> &track) {
            QSet<drift::TimeUs> all = times;
            for (auto it = track.keyframes().constBegin(); it != track.keyframes().constEnd(); ++it)
                all.insert(it.key());
            if (all.isEmpty())
                all.insert(0);
            return all;
        };
        for (drift::TimeUs at : timesOf(oldPos)) {
            const auto [own, now] = fitted(at);
            pos.setKeyframe(at, (oldPos.isEmpty() ? 0.0 : oldPos.evaluateAt(at)) + (own - now) / 2.0);
        }
        for (drift::TimeUs at : timesOf(oldSize))
            size.setKeyframe(at, fitted(at).second);
    };
    const drift::KeyframeTrack<double> boxW = clip.transformW;
    const drift::KeyframeTrack<double> boxH = clip.transformH;
    fit(clip.transformX, clip.transformW, boxH, canvasW, canvasH, true);
    fit(clip.transformY, clip.transformH, boxW, canvasH, canvasW, false);
}

// The stand-in a slot shows until it is filled: dark card, a picture glyph, its number and
// "Your photo here". Cached by size and text, so re-inserting a template draws nothing.
QString slotPicture(const QSizeF &slot, int number, const QString &caption)
{
    const double fit = qMin(1.0, 720.0 / qMax(slot.width(), slot.height()));
    const QSize size(qMax(16, qRound(slot.width() * fit)), qMax(16, qRound(slot.height() * fit)));
    const QString key = QStringLiteral("%1x%2-%3-%4").arg(size.width()).arg(size.height()).arg(number).arg(caption);
    const QString dir = QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation))
                            .filePath(QStringLiteral("cache/template-slots"));
    QDir().mkpath(dir);
    const QString path = QDir(dir).filePath(
        QString::fromLatin1(QCryptographicHash::hash(key.toUtf8(), QCryptographicHash::Sha1).toHex().left(16))
        + QStringLiteral(".png"));
    if (QFileInfo::exists(path))
        return path;

    QImage image(size, QImage::Format_ARGB32_Premultiplied);
    QPainter p(&image);
    p.setRenderHint(QPainter::Antialiasing);
    QLinearGradient bg(0, 0, size.width(), size.height());
    bg.setColorAt(0, QColor(0x2b, 0x2f, 0x3d));
    bg.setColorAt(1, QColor(0x17, 0x19, 0x22));
    p.fillRect(image.rect(), bg);

    const double unit = qMin(size.width(), size.height());
    const double margin = unit * 0.06;
    QPen dash(QColor(255, 255, 255, 90), qMax(2.0, unit * 0.008), Qt::DashLine);
    p.setPen(dash);
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(QRectF(margin, margin, size.width() - 2 * margin, size.height() - 2 * margin),
                      unit * 0.04, unit * 0.04);

    // Picture glyph: a frame with a sun and two hills.
    const double g = unit * 0.26;
    const QRectF glyph(size.width() / 2.0 - g / 2.0, size.height() / 2.0 - g * 0.85, g, g * 0.78);
    p.setPen(QPen(QColor(255, 255, 255, 200), qMax(2.0, unit * 0.012)));
    p.drawRoundedRect(glyph, g * 0.1, g * 0.1);
    p.setBrush(QColor(255, 255, 255, 200));
    p.drawEllipse(QPointF(glyph.left() + g * 0.3, glyph.top() + g * 0.27), g * 0.08, g * 0.08);
    QPainterPath hills;
    hills.moveTo(glyph.left() + g * 0.08, glyph.bottom() - g * 0.08);
    hills.lineTo(glyph.left() + g * 0.4, glyph.top() + g * 0.42);
    hills.lineTo(glyph.left() + g * 0.58, glyph.top() + g * 0.58);
    hills.lineTo(glyph.left() + g * 0.72, glyph.top() + g * 0.46);
    hills.lineTo(glyph.right() - g * 0.08, glyph.bottom() - g * 0.08);
    hills.closeSubpath();
    p.setPen(Qt::NoPen);
    p.drawPath(hills);

    QFont font;
    font.setBold(true);
    font.setPixelSize(qMax(10, qRound(unit * 0.11)));
    p.setFont(font);
    p.setPen(QColor(255, 255, 255, 235));
    p.drawText(QRectF(0, glyph.bottom() + unit * 0.03, size.width(), unit * 0.14), Qt::AlignCenter,
               QString::number(number));
    font.setBold(false);
    font.setPixelSize(qMax(9, qRound(unit * 0.06)));
    p.setFont(font);
    p.setPen(QColor(255, 255, 255, 170));
    p.drawText(QRectF(margin, glyph.bottom() + unit * 0.17, size.width() - 2 * margin, unit * 0.2),
               Qt::AlignHCenter | Qt::AlignTop | Qt::TextWordWrap, caption);
    p.end();
    image.save(path);
    return path;
}

} // namespace

void AppController::setMarketClient(MarketClient *client)
{
    if (m_marketClient) {
        disconnect(m_marketClient, nullptr, this, nullptr);
        m_marketClient->setStockInstaller({});
    }
    m_marketClient = client;
    if (!client)
        return;
    connect(client, &MarketClient::sceneTemplateReady, this, [this](const QString &templateId, bool use) {
        emit sceneTemplatesChanged();
        if (!use)
            return;
        // Asked for from "Use with my photos" or "Change template": it goes in with that.
        const bool pending = m_pendingTemplateId == templateId;
        const QList<QUrl> urls = pending ? m_pendingTemplateUrls : QList<QUrl>();
        const QString swap = pending ? m_pendingTemplateSwap : QString();
        if (pending) {
            m_pendingTemplateId.clear();
            m_pendingTemplateUrls.clear();
            m_pendingTemplateSwap.clear();
        }
        // A liquid transition dropped on a cut before it was here: onto that cut, if its clip is still there.
        if (m_pendingTransitionTemplateId == templateId && !m_pendingTransitionClipId.isEmpty()) {
            const QString clipId = m_pendingTransitionClipId;
            m_pendingTransitionTemplateId.clear();
            m_pendingTransitionClipId.clear();
            for (int t = 0; t < m_project.tracks().size(); ++t) {
                const QList<drift::Clip> &clips = m_project.tracks().at(t).clips;
                for (int c = 0; c < clips.size(); ++c) {
                    if (clips.at(c).id == clipId && transitionCutUs(t, c) >= 0) {
                        placeTransitionTemplate(templateId, t, c);
                        return;
                    }
                }
            }
        }
        if (!swap.isEmpty())
            swapSceneTemplate(swap, templateId);
        else if (!urls.isEmpty())
            insertSceneTemplateWithMedia(templateId, urls);
        else
            insertSceneTemplate(templateId);
    });
    // LUTs, looks, text styles and animations, transitions and shapes from Stock.
    QPointer<AppController> self(this);
    client->setStockInstaller([self](const QString &delivery, const QString &path, const QString &title,
                                     const MarketClient::InstallDone &done) {
        if (!self) {
            done(false, QString(), QString(), QStringLiteral("the editor is gone"), QString());
            return;
        }
        self->installStockFile(delivery, path, title, done);
    });
    // Mi cuenta › Stock downloads › "Add to track" / "Apply": what was downloaded for it goes in.
    const auto placeWhenReady = [this](const QString &itemId) {
        if (!m_pendingStockPlace.contains(itemId) || !m_marketClient)
            return;
        const QString name = m_pendingStockPlace.take(itemId);
        const QVariantMap info = m_marketClient->downloadInfo(itemId);
        placeStockItem(itemId, info.value(QStringLiteral("delivery")).toString(), name,
                       info.value(QStringLiteral("installedId")).toString(),
                       info.value(QStringLiteral("filePath")).toString(),
                       info.value(QStringLiteral("assetId")).toString());
    };
    connect(client, &MarketClient::downloadImported, this,
            [placeWhenReady](const QString &itemId, const QString &) { placeWhenReady(itemId); });
    connect(client, &MarketClient::downloadInstalled, this,
            [placeWhenReady](const QString &itemId, const QString &, const QString &) { placeWhenReady(itemId); });
    connect(client, &MarketClient::downloadFailed, this,
            [this](const QString &itemId, const QString &, const QString &) { m_pendingStockPlace.remove(itemId); });
    connect(client, &MarketClient::favoritesFetched, this, &AppController::mergeAccountFavorites);
    connect(client, &MarketClient::favoritesPushed, this, [](const QDateTime &updatedAt) {
        QSettings settings;
        settings.setValue(QStringLiteral("assetFavoritesSync/dirty"), false);
        if (updatedAt.isValid())
            settings.setValue(QStringLiteral("assetFavoritesSync/at"), updatedAt);
    });
}

void AppController::mergeAccountFavorites(const QVariantMap &server, const QDateTime &updatedAt)
{
    QSettings settings;
    const QDateTime lastSync = settings.value(QStringLiteral("assetFavoritesSync/at")).toDateTime();
    const bool dirty = settings.value(QStringLiteral("assetFavoritesSync/dirty"), false).toBool();
    QHash<QString, QSet<QString>> fromServer;
    for (auto it = server.cbegin(); it != server.cend(); ++it) {
        const QStringList ids = it.value().toStringList();
        if (!it.key().isEmpty() && !ids.isEmpty())
            fromServer.insert(it.key(), QSet<QString>(ids.cbegin(), ids.cend()));
    }

    // Never synced from here, or changed here since: keep both sides and send the union. Synced
    // and unchanged here: the account is newer, so it wins (a favorite removed on another
    // computer goes here too).
    const bool takeServer = lastSync.isValid() && !dirty && (!updatedAt.isValid() || updatedAt > lastSync);
    const bool nothingNew = lastSync.isValid() && !dirty && updatedAt.isValid() && updatedAt <= lastSync;
    if (nothingNew)
        return;
    QHash<QString, QSet<QString>> merged = takeServer ? fromServer : m_assetFavorites;
    if (!takeServer) {
        for (auto it = fromServer.cbegin(); it != fromServer.cend(); ++it)
            merged[it.key()].unite(it.value());
    }
    const QStringList tabs = QStringList(m_assetFavorites.keyBegin(), m_assetFavorites.keyEnd())
                             + QStringList(merged.keyBegin(), merged.keyEnd());
    m_assetFavorites = merged;
    for (const QString &tab : tabs)
        saveAssetFavorites(tab);
    emit assetFavoritesChanged();
    if (takeServer) {
        if (updatedAt.isValid())
            settings.setValue(QStringLiteral("assetFavoritesSync/at"), updatedAt);
        return;
    }
    settings.setValue(QStringLiteral("assetFavoritesSync/dirty"), true);
    if (m_marketClient)
        m_marketClient->pushFavorites(assetFavoritesMap());
}

QVariantMap AppController::assetFavoritesMap() const
{
    QVariantMap out;
    for (auto it = m_assetFavorites.cbegin(); it != m_assetFavorites.cend(); ++it) {
        if (it.key().isEmpty() || it.value().isEmpty())
            continue;
        QStringList ids(it.value().cbegin(), it.value().cend());
        ids.sort();
        out.insert(it.key(), ids);
    }
    return out;
}

QVariantList AppController::sceneTemplates() const
{
    QVariantList out;
    for (const SceneTemplateEntry &entry : sceneTemplateCatalog()) {
        // Stock's wide templates ship their 16:9 frame next to the 9:16 storyboard card (thumbnail-wide.png):
        // a card the template's own shape instead of a strip in the middle of a tall black one.
        const QString wideThumb = entry.thumbnailPath.isEmpty()
                                      ? QString()
                                      : QFileInfo(entry.thumbnailPath).absolutePath() + QStringLiteral("/thumbnail-wide.png");
        out.append(QVariantMap{
            {QStringLiteral("id"), entry.id},
            {QStringLiteral("name"), entry.displayName},
            {QStringLiteral("category"), entry.category},
            {QStringLiteral("categoryLabel"), sceneTemplateCategoryLabel(entry.category)},
            {QStringLiteral("thumbnail"),
             entry.thumbnailPath.isEmpty() ? QString() : QUrl::fromLocalFile(entry.thumbnailPath).toString()},
            {QStringLiteral("thumbnailWide"),
             !wideThumb.isEmpty() && QFileInfo::exists(wideThumb) ? QUrl::fromLocalFile(wideThumb).toString() : QString()},
            {QStringLiteral("preview"),
             entry.previewPath.isEmpty() ? QString() : QUrl::fromLocalFile(entry.previewPath).toString()},
            {QStringLiteral("slots"), entry.slotCount},
            {QStringLiteral("texts"), entry.textCount},
            {QStringLiteral("durationSec"), drift::usToSeconds(entry.durationUs)},
            {QStringLiteral("width"), entry.width},
            {QStringLiteral("height"), entry.height},
            {QStringLiteral("premium"), entry.premium},
            {QStringLiteral("tags"), entry.tags},
            {QStringLiteral("mine"), entry.origin == QLatin1String("user")},
            {QStringLiteral("deletable"), sceneTemplateDeletable(entry)},
        });
    }
    return out;
}

QVariantList AppController::sceneTemplateCategoryList() const
{
    QVariantList out;
    for (const auto &category : sceneTemplateCategories())
        out.append(QVariantMap{{QStringLiteral("id"), category.first}, {QStringLiteral("label"), category.second}});
    return out;
}

QString AppController::sceneTemplateCategoryLabelFor(const QString &categoryId) const
{
    return sceneTemplateCategoryLabel(categoryId);
}

namespace {
// The YouTube kit (Stock, category ytkit) is overlays drawn for one shape of video and used on any: they get the
// Short or Video choice and are fitted by what they draw. Lower thirds sit on the lower part of the frame; the
// rest keep their place. Its transitions are whole scenes and are fitted whole, like any template.
bool isOverlayTemplate(const SceneTemplateEntry &entry)
{
    if (entry.tags.contains(QStringLiteral("kit:transiciones")))
        return false;
    // The TikTok and Instagram kits (2026-11-09) are fitted the same way: a story in a wide video, a logo in a Short.
    return entry.category == QLatin1String("ytkit") || entry.category == QLatin1String("tiktok")
        || entry.category == QLatin1String("instagram") || entry.tags.contains(QStringLiteral("kit:lowerthirds"))
        || entry.tags.contains(QStringLiteral("tercio"));
}

// Whether a kit overlay fitted to another shape still has a piece of its design off the frame once it is all
// there (from a quarter of the piece on): a card, a list row, a word. The backdrops, pictures behind a window and
// boxes as big as the frame are left out (they are meant to fill it). 0.32.3 window QA: a dozen YouTube-kit end
// screens and lists came out cut at both sides of a Short.
bool designOffFrame(const QList<drift::Track> &tracks, const QList<drift::Track> &source, int fromW, int toW, int toH)
{
    drift::TimeUs first = std::numeric_limits<drift::TimeUs>::max();
    drift::TimeUs last = 0;
    for (const drift::Track &track : tracks)
        for (const drift::Clip &clip : track.clips) {
            first = qMin(first, clip.timelineStart);
            last = qMax(last, clip.timelineStart + clip.timelineDuration);
        }
    if (last <= first)
        return false;
    const QRectF frame(-0.02 * toW, -0.02 * toH, 1.04 * toW, 1.04 * toH);
    const auto at = [](const drift::KeyframeTrack<double> &track, drift::TimeUs t, double fallback) {
        return track.isEmpty() ? fallback : track.evaluateAt(t);
    };
    for (int ti = 0; ti < tracks.size(); ++ti) {
        const drift::Track &track = tracks.at(ti);
        if (track.type == drift::TrackType::Audio)
            continue;
        for (int ci = 0; ci < track.clips.size(); ++ci) {
            const drift::Clip &clip = track.clips.at(ci);
            // A wall of words or a word zooming past the frame is the design: a turned text, or one that already
            // spans most of the template's width (window QA: kinetic walls and a zoomed «THE BEST» opener).
            if (ti < source.size() && ci < source.at(ti).clips.size()) {
                const drift::Clip &was = source.at(ti).clips.at(ci);
                bool turned = false;
                for (const auto &key : was.rotation.keyframes())
                    turned = turned || qAbs(std::remainder(key.value, 180.0)) > 3.0;
                double widest = 0.0;
                for (const auto &key : was.transformW.keyframes())
                    widest = qMax(widest, qAbs(key.value));
                if (turned || widest >= 0.8 * fromW)
                    continue;
            }
            // Only words count: a decoration reaching past the edge is the design (a corner bracket, a flying
            // shape), and falling back for those turned full-frame openers into a band (window QA).
            if ((clip.type != drift::ClipType::Text && clip.type != drift::ClipType::Subtitle)
                || clip.layoutRole == QLatin1String("backdrop") || clip.layoutRole == QLatin1String("cover")
                || clip.transformW.isEmpty() || clip.transformH.isEmpty() || clip.textContent.trimmed().isEmpty())
                continue;
            for (const double f : {0.25, 0.4, 0.55, 0.7, 0.85, 0.95}) {
                const drift::TimeUs t = first + drift::TimeUs(double(last - first) * f);
                if (t < clip.timelineStart || t >= clip.timelineStart + clip.timelineDuration)
                    continue;
                const drift::TimeUs rel = t - clip.timelineStart;
                if (at(clip.opacity, rel, 1.0) < 0.02)
                    continue;
                QRectF box = QRectF(at(clip.transformX, rel, 0.0), at(clip.transformY, rel, 0.0),
                                    at(clip.transformW, rel, 0.0), at(clip.transformH, rel, 0.0)).normalized();
                if (box.width() < 2.0 || box.height() < 2.0)
                    continue;
                // The letters, not the box (a text box is often far wider than its words).
                drift::TextStyle oneLine = clip.textStyle;
                const QSizeF ink = drift::text::naturalTextSize(clip.textContent, oneLine, box.width());
                if (ink.isValid() && ink.width() > 0.0 && ink.width() < box.width()) {
                    const double w = ink.width();
                    if (clip.textStyle.align == drift::TextAlign::Left || clip.textStyle.align == drift::TextAlign::Justify)
                        box.setWidth(w);
                    else if (clip.textStyle.align == drift::TextAlign::Right)
                        box.setLeft(box.right() - w);
                    else
                        box = QRectF(box.center().x() - w / 2.0, box.y(), w, box.height());
                }
                if (box.left() < frame.left() || box.right() > frame.right())
                    return true;
            }
        }
    }
    return false;
}

drift::OverlayFit overlayFitFor(const SceneTemplateEntry &entry)
{
    const bool lowerThird = entry.tags.contains(QStringLiteral("kit:lowerthirds"))
        || entry.tags.contains(QStringLiteral("kit:tercios")) || entry.tags.contains(QStringLiteral("tercio"));
    return lowerThird ? drift::OverlayFit::LowerThird : drift::OverlayFit::Keep;
}
} // namespace

QString AppController::insertSceneTemplate(const QString &templateId, bool ask)
{
    // A YouTube-kit overlay into an empty timeline: the shape is the user's to choose (a Short or a normal video), not
    // the template's. Asked only where a window listens (the tests and MCP go straight in).
    if (const SceneTemplateEntry *entry = sceneTemplateForId(templateId); entry && isOverlayTemplate(*entry)) {
        bool timelineEmpty = true;
        for (const drift::Track &track : m_project.tracks())
            timelineEmpty = timelineEmpty && track.clips.isEmpty();
        static const QMetaMethod asked = QMetaMethod::fromSignal(&AppController::templateFormatRequested);
        if (ask && timelineEmpty && isSignalConnected(asked)) {
            emit templateFormatRequested(templateId, entry->displayName);
            return {};
        }
    }
    // A liquid / VFX transition goes on a cut when there is one to take (0.32.2), as the Transitions panel puts it:
    // the same cut (0.32.3: the nearest one at any distance, not only within 2 s of the playhead); the playhead only
    // when the timeline has no cut.
    if (const SceneTemplateEntry *entry = sceneTemplateForId(templateId);
        entry && sceneTemplateIsTransition(*entry) && m_project.activeSequenceId().isEmpty()) {
        int track = -1;
        int clip = -1;
        if (transitionTemplateCut(&track, &clip))
            return placeTransitionTemplate(templateId, track, clip);
    }
    return placeSceneTemplate(templateId, true, true);
}

QString AppController::placeTransitionTemplate(const QString &templateId, int trackIndex, int leftClip)
{
    if (trackIndex >= 0 && trackIndex < m_project.tracks().size()
        && m_project.tracks().at(trackIndex).type == drift::TrackType::Audio) {
        setLastMessage(tr("That transition has no sound; audio tracks take crossfade or dip"),
                       QStringLiteral("warning"));
        return {};
    }
    const drift::TimeUs cut = transitionCutUs(trackIndex, leftClip);
    if (cut < 0) {
        setLastMessage(tr("Select the first of the two clips on the timeline."), QStringLiteral("info"));
        return {};
    }
    const SceneTemplateEntry *entry = sceneTemplateForId(templateId);
    if (!entry) {
        // From Stock and not here yet: downloaded first, then onto this cut (sceneTemplateReady).
        if (!m_marketClient) {
            setLastMessage(tr("That template is not installed"), QStringLiteral("warning"));
            return {};
        }
        m_pendingTransitionTemplateId = templateId;
        m_pendingTransitionClipId = m_project.tracks().at(trackIndex).clips.at(leftClip).id;
        m_marketClient->useSceneTemplate(QStringLiteral("flip:template:") + templateId);
        return {};
    }
    // Its fullest moment on the cut; right above the track with the cut, so it covers both clips and only them: the
    // titles and lower thirds above stay over it (0.32.3, window QA: on top of the stack it wiped them too), as
    // CapCut's transition affects only the clips at the cut.
    const QString cutClipId = m_project.tracks().at(trackIndex).clips.at(leftClip).id;
    const QString placed = placeSceneTemplate(templateId, true, true,
                                              qMax<drift::TimeUs>(0, cut - sceneTemplateCutUs(*entry)), trackIndex);
    if (!placed.isEmpty()) {
        m_lastSceneTransitionClipId = placed;
        m_lastSceneTransitionCutClipId = cutClipId;
    }
    return placed;
}

QString AppController::insertSceneTemplateAs(const QString &templateId, const QString &format)
{
    m_templateFormat = format;
    const QString placed = placeSceneTemplate(templateId, true, true);
    m_templateFormat.clear();
    return placed;
}

QString AppController::placeSceneTemplate(const QString &templateId, bool recordUndo, bool allowResize,
                                          drift::TimeUs startAt, int aboveTrack)
{
    const SceneTemplateEntry *entry = sceneTemplateForId(templateId);
    if (!entry) {
        setLastMessage(tr("That template is not installed"), QStringLiteral("warning"));
        return {};
    }
    if (!m_project.activeSequenceId().isEmpty()) {
        setLastMessage(tr("Templates go on the main timeline: close the composition first"),
                       QStringLiteral("warning"));
        return {};
    }
    QFile file(entry->projectPath);
    if (!file.open(QIODevice::ReadOnly)) {
        setLastMessage(tr("Could not read the template"), QStringLiteral("error"));
        return {};
    }
    QString error;
    drift::Project content = drift::Project::fromJson(QJsonDocument::fromJson(file.readAll()).object(), &error);
    if (!error.isEmpty() || content.tracks().isEmpty()) {
        qWarning("insertSceneTemplate: %s: %s", qPrintable(templateId), qPrintable(error));
        setLastMessage(tr("Could not read the template"), QStringLiteral("error"));
        return {};
    }

    setPlaying(false);
    const drift::Project before = m_project.detachedCopy();

    // An empty project takes the template's shape; anything else keeps its own and the template
    // is fitted into it.
    bool timelineEmpty = true;
    for (const drift::Track &track : m_project.tracks())
        timelineEmpty = timelineEmpty && track.clips.isEmpty();
    const bool overlay = isOverlayTemplate(*entry);
    if (allowResize && timelineEmpty && overlay && (m_templateFormat == QLatin1String("short")
                                                       || m_templateFormat == QLatin1String("video"))) {
        // The shape the user picked for the video (Short or Video), not the template's.
        if (m_templateFormat == QLatin1String("short"))
            m_project.setResolution(1080, 1920);
        else
            m_project.setResolution(1920, 1080);
    } else if (allowResize && timelineEmpty
               && (m_project.width() != content.width() || m_project.height() != content.height())) {
        m_project.setResolution(content.width(), content.height());
    }

    QList<drift::Track> tracks = content.tracks();
    localizeTemplateTracks(tracks, *entry, content.width());
    // A kit overlay in a video of another shape is fitted by what it draws (a 16:9 one in a Short came out a
    // third of the width, in the middle: Jorge, 0.30); any other template is fitted whole.
    const double fromAspect = double(content.width()) / qMax(1, content.height());
    const double toAspect = double(m_project.width()) / qMax(1, m_project.height());
    // A Stock VFX is drawn in one shape clip as big as its canvas (0.32.3, Jorge: in a Short the transitions only
    // covered a band in the middle and the lower thirds sat small in the middle): a transition grows until it covers
    // the frame; one whose package says where its drawing is (artBox) is fitted by that box, a lower third on the
    // lower part of the frame and the rest at their size.
    const bool reshaped = qAbs(fromAspect - toAspect) > 0.1 * toAspect;
    // A VFX whose drawing fills its canvas (an explosion or electricity wipe outside the transition category) is a
    // full-screen effect too: it covers the frame like a transition.
    const QRectF &artBox = entry->artBox;
    const double canvasW = qMax(1, content.width());
    const double canvasH = qMax(1, content.height());
    const bool fullScreenArt = !artBox.isEmpty()
        && ((artBox.width() >= 0.9 * canvasW && artBox.height() >= 0.9 * canvasH)
            || artBox.width() * artBox.height() >= 0.85 * canvasW * canvasH);
    if (reshaped && (sceneTemplateIsTransition(*entry) || fullScreenArt))
        drift::coverTemplateLayout(tracks, content.width(), content.height(), m_project.width(), m_project.height());
    else if (reshaped && !entry->artBox.isEmpty())
        drift::fitOverlayLayout(tracks, content.width(), content.height(), m_project.width(), m_project.height(),
                                overlayFitFor(*entry), &entry->artBox);
    else if (overlay && reshaped) {
        const QList<drift::Track> untouched = tracks;
        drift::fitOverlayLayout(tracks, content.width(), content.height(), m_project.width(), m_project.height(),
                                overlayFitFor(*entry));
        // Fitted by what it draws, part of the design falls off the frame: the whole template goes in instead,
        // smaller but nothing cut.
        if (overlayFitFor(*entry) == drift::OverlayFit::Keep
            && designOffFrame(tracks, untouched, content.width(), m_project.width(), m_project.height())) {
            // The whole template's design in the frame, its backdrops still covering it.
            tracks = untouched;
            const QRectF whole(0, 0, content.width(), content.height());
            drift::fitOverlayLayout(tracks, content.width(), content.height(), m_project.width(), m_project.height(),
                                    drift::OverlayFit::Keep, nullptr, &whole);
        }
    }
    else
        drift::scaleTemplateLayout(tracks, content.width(), content.height(), m_project.width(), m_project.height());

    // My brand: Business templates, and any that mark a brand role or a logo slot, take the kit's
    // colours and font now and its logo once the slots exist.
    QStringList logoSlots;
    {
        const drift::BrandKit kit = currentBrandKit();
        if (!kit.isEmpty() && brandKitAutoApply() && templateWantsBrand(entry->category, entry->tags, tracks))
            logoSlots = drift::applyBrandKit(tracks, kit).logoSlots;
    }

    // Its media goes in a bin folder of its own, so the slot pictures and the music do not crowd
    // the user's.
    drift::BinFolder folder;
    folder.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    folder.name = tr("Template: %1").arg(entry->displayName);
    folder.parentId = m_bin ? m_bin->currentFolderId() : QString();
    m_project.addBinFolder(folder);

    // New ids for everything, so the same template can go in twice.
    QHash<QString, QString> assetIds;
    for (const drift::MediaAsset &source : content.assets()) {
        drift::MediaAsset asset = source;
        if (asset.kind == drift::MediaKind::Composite)
            continue; // one level of nesting: a template holds no compositions of its own
        asset.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        if (!asset.path.isEmpty() && QDir::isRelativePath(asset.path))
            asset.path = QDir(entry->packageDir).absoluteFilePath(asset.path);
        asset.folderId = folder.id;
        assetIds.insert(source.id, m_project.addAsset(asset));
    }

    bool hasMusic = false;
    for (const drift::Track &track : tracks)
        hasMusic = hasMusic || (track.type == drift::TrackType::Audio && !track.clips.isEmpty());

    const drift::TimeUs startUs = startAt >= 0 ? startAt : m_playheadUs;
    QSet<QString> ids;
    // Slots are numbered in the order they appear, as the Fill template panel lists them (by time,
    // then bottom track first), so the stand-in showing "3" is the panel's slot 3.
    QHash<QString, int> slotNumbers;
    {
        struct First
        {
            drift::TimeUs start;
            int track;
            QString id;
        };
        QHash<QString, First> firsts;
        for (int t = 0; t < tracks.size(); ++t) {
            for (const drift::Clip &clip : tracks.at(t).clips) {
                if (clip.placeholderId.isEmpty() || clip.type == drift::ClipType::Text
                    || clip.type == drift::ClipType::Subtitle)
                    continue;
                auto it = firsts.find(clip.placeholderId);
                if (it == firsts.end() || clip.timelineStart < it->start)
                    firsts.insert(clip.placeholderId, {clip.timelineStart, t, clip.placeholderId});
            }
        }
        QList<First> order = firsts.values();
        std::sort(order.begin(), order.end(), [](const First &a, const First &b) {
            return a.start != b.start ? a.start < b.start : a.track > b.track;
        });
        for (int i = 0; i < order.size(); ++i)
            slotNumbers.insert(order.at(i).id, i + 1);
    }
    const int slotNumber = int(slotNumbers.size());
    QHash<QString, QString> standIns; // placeholderId -> its stand-in picture
    // Old clip id -> new, across every track: a matte, a lane's clip or a parent can live on another track
    // (2026-11-09: a track matte or a parent in a Stock template pointed at the old ids once placed).
    QHash<QString, QString> clipIds;
    for (drift::Track &track : tracks) {
        track.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        track.locked = false;
        for (drift::Clip &clip : track.clips) {
            const QString newId = QUuid::createUuid().toString(QUuid::WithoutBraces);
            clipIds.insert(clip.id, newId);
            clip.id = newId;
            clip.timelineStart += startUs;
            if (assetIds.contains(clip.assetId)) {
                clip.assetId = assetIds.value(clip.assetId);
                if (const drift::MediaAsset *asset = m_project.asset(clip.assetId)) {
                    clip.path = asset->path;
                    clip.thumbnailPath = asset->thumbnailPath;
                    clip.filmstripPath = asset->filmstripPath;
                }
            }
            if (!clip.placeholderId.isEmpty() && clip.type != drift::ClipType::Text
                && clip.type != drift::ClipType::Subtitle && standIns.contains(clip.placeholderId)) {
                // A repeat of a slot: the same stand-in.
                const drift::MediaAsset *picture = m_project.asset(standIns.value(clip.placeholderId));
                clip.assetId = picture->id;
                clip.type = drift::ClipType::Image;
                clip.path = picture->path;
                clip.thumbnailPath = picture->path;
                clip.sourceFrame = QRectF(0, 0, 1, 1);
                clip.srcIn = 0;
                clip.srcOut = clip.timelineDuration;
                clip.placeholderEmpty = true;
            } else if (!clip.placeholderId.isEmpty() && clip.type != drift::ClipType::Text
                && clip.type != drift::ClipType::Subtitle) {
                const int number = slotNumbers.value(clip.placeholderId);
                const QSizeF box = slotSize(clip, m_project.width(), m_project.height());
                drift::MediaAsset picture;
                picture.kind = drift::MediaKind::Image;
                picture.name = clip.placeholderLabel.isEmpty() ? tr("Slot %1").arg(number) : clip.placeholderLabel;
                picture.path = slotPicture(box, number, tr("Your photo or video here"));
                const QImage probe(picture.path);
                picture.width = probe.width();
                picture.height = probe.height();
                picture.folderId = folder.id;
                clip.assetId = m_project.addAsset(picture);
                standIns.insert(clip.placeholderId, clip.assetId);
                clip.type = drift::ClipType::Image;
                clip.path = picture.path;
                clip.thumbnailPath = picture.path;
                clip.sourceFrame = QRectF(0, 0, 1, 1);
                clip.srcIn = 0;
                clip.srcOut = clip.timelineDuration;
                clip.placeholderEmpty = true;
                if (clip.placeholderLabel.isEmpty())
                    clip.placeholderLabel = tr("Photo %1").arg(number);
            }
            if (hasMusic && clip.type == drift::ClipType::Video)
                clip.suppressEmbeddedAudio = true;
            ids.insert(clip.id);
        }
        for (drift::Transition &transition : track.transitions) {
            transition.fromClipId = clipIds.value(transition.fromClipId, transition.fromClipId);
            transition.toClipId = clipIds.value(transition.toClipId, transition.toClipId);
        }
    }
    for (drift::Track &track : tracks) {
        for (drift::Clip &clip : track.clips) {
            if (!clip.linkedClipId.isEmpty())
                clip.linkedClipId = clipIds.value(clip.linkedClipId, clip.linkedClipId);
            if (!clip.matteClipId.isEmpty())
                clip.matteClipId = clipIds.value(clip.matteClipId, clip.matteClipId);
            if (!clip.parentId.isEmpty())
                clip.parentId = clipIds.value(clip.parentId, clip.parentId);
        }
    }
    // Lanes point at their parent by track id; keep that pairing under the new ids.
    {
        QHash<QString, QString> trackIds;
        const QList<drift::Track> &old = content.tracks();
        for (int i = 0; i < tracks.size() && i < old.size(); ++i)
            trackIds.insert(old.at(i).id, tracks.at(i).id);
        for (drift::Track &track : tracks) {
            if (!track.parentTrackId.isEmpty())
                track.parentTrackId = trackIds.value(track.parentTrackId);
            if (!track.spanEndTrackId.isEmpty())
                track.spanEndTrackId = trackIds.value(track.spanEndTrackId);
        }
    }
    if (ids.isEmpty()) {
        m_project = before;
        setLastMessage(tr("This template is empty"), QStringLiteral("warning"));
        return {};
    }

    // On top of the stack (or right above `aboveTrack` and its lanes), then folded into one composition there.
    int insertAt = 0;
    if (aboveTrack >= 0 && aboveTrack < m_project.tracks().size()) {
        insertAt = aboveTrack;
        for (const int lane : drift::adjustmentLaneIndexes(m_project, aboveTrack))
            insertAt = qMin(insertAt, lane);
    }
    for (int i = tracks.size() - 1; i >= 0; --i)
        m_project.tracks().insert(insertAt, tracks.at(i));
    const QString compositeId = buildCompositeFromClipIds(ids, entry->displayName, {});
    if (compositeId.isEmpty()) {
        m_project = before;
        setLastMessage(tr("Could not place the template"), QStringLiteral("error"));
        return {};
    }
    // Into a row next to it that has room, instead of a new row each time: an empty video track (0.32.3, window QA) or
    // a row of templates free at that moment (0.34: ten titles over a 26-minute video made ten rows, and the video was
    // out of sight under them). Nothing that plays at that moment lies between, so what covers what does not change;
    // the nearest wins.
    {
        QList<drift::Track> &all = m_project.tracks();
        int own = -1;
        for (int t = 0; t < all.size() && own < 0; ++t) {
            for (const drift::Clip &clip : all.at(t).clips) {
                if (clip.id == compositeId)
                    own = t;
            }
        }
        const bool alone = own >= 0 && all.at(own).clips.size() == 1;
        const drift::TimeUs from = alone ? all.at(own).clips.first().timelineStart : 0;
        const drift::TimeUs to = alone ? all.at(own).clips.first().timelineEnd() : 0;
        const auto clear = [&](int t) {
            const drift::Track &track = all.at(t);
            if (track.clips.isEmpty())
                return true;
            if (track.isAdjustment() || track.isAdjustmentLane())
                return false;
            return std::none_of(track.clips.cbegin(), track.clips.cend(), [&](const drift::Clip &clip) {
                return clip.timelineStart < to && clip.timelineEnd() > from;
            });
        };
        const auto takes = [&](int t) {
            const drift::Track &track = all.at(t);
            if (track.isAdjustment() || !track.parentTrackId.isEmpty() || track.locked || track.hidden || track.muted
                || !track.allowsClipType(drift::ClipType::Composite))
                return false;
            if (track.clips.isEmpty())
                return track.type == drift::TrackType::Video;
            // Effects, masks or a transform given to the whole row are not for this one.
            if (std::any_of(all.cbegin(), all.cend(),
                            [&](const drift::Track &other) { return other.parentTrackId == track.id; }))
                return false;
            return std::all_of(track.clips.cbegin(), track.clips.cend(), [&](const drift::Clip &clip) {
                const drift::MediaAsset *asset =
                    clip.type == drift::ClipType::Composite ? m_project.asset(clip.assetId) : nullptr;
                return asset && !sceneGenerator(*asset).isEmpty();
            });
        };
        int target = -1;
        if (alone) {
            int below = -1;
            for (int t = own + 1; t < all.size() && clear(t) && below < 0; ++t)
                below = takes(t) ? t : -1;
            int above = -1;
            for (int t = own - 1; t >= 0 && clear(t) && above < 0; --t)
                above = takes(t) ? t : -1;
            target = below >= 0 && (above < 0 || below - own <= own - above) ? below : above;
        }
        if (target >= 0) {
            const drift::Clip moved = all.at(own).clips.first();
            QList<drift::Clip> &row = all[target].clips;
            int at = 0;
            while (at < row.size() && row.at(at).timelineStart < moved.timelineStart)
                ++at;
            row.insert(at, moved);
            all.removeAt(own);
        } else if (own >= 0 && all.at(own).clips.size() == 1) {
            all[own].name.clear(); // the row was one of the template's layers («Background», «Arrow»): not its name
        }
    }
    drift::Clip *composite = findClipAnywhere(m_project, compositeId);
    if (composite) {
        // A template whose adjustment layers are meant for the video under it (the frosted glass of a lower
        // third, 0.32) asks for Pass Through, so they reach past the composite.
        composite->passThrough = entry->passThrough;
        if (drift::MediaAsset *asset = m_project.asset(composite->assetId)) {
            asset->generator = QJsonObject{
                {QStringLiteral("kind"), kSceneTemplateKind},
                {QStringLiteral("templateId"), entry->id},
                {QStringLiteral("templateName"), entry->displayName},
                {QStringLiteral("binFolderId"), folder.id},
            };
        }
    }
    // Nothing to keep in its folder (a title, a lower third): no empty folder in Media for each one added (0.32.6).
    const QList<drift::MediaAsset> kept = m_project.assets().values();
    if (std::none_of(kept.cbegin(), kept.cend(), [&](const drift::MediaAsset &a) { return a.folderId == folder.id; })) {
        m_project.binFolders().remove(folder.id);
        m_project.binFolderOrder().removeAll(folder.id);
    }
    if (m_assetLibrary)
        m_assetLibrary->syncToProject();
    if (composite && !logoSlots.isEmpty()) {
        if (const drift::MediaAsset *asset = m_project.asset(composite->assetId))
            fillLogoSlots(asset->sequenceId, logoSlots);
    }
    // The slot that took the video under it is not one left to fill (the notice below counts the rest).
    const int slotsLeft = slotNumber
                          - (recordUndo && !entry->slotFromTimeline.isEmpty()
                                     && fillSlotFromTimeline(compositeId, entry->slotFromTimeline)
                                 ? 1
                                 : 0);
    if (!recordUndo)
        return compositeId;
    pushProjectEdit(before, tr("Add template"));
    finishEdit(QString());
    // Where it went may be scrolled out of sight (a track far down, a cut far along): bring it into view.
    {
        int t = -1;
        int c = -1;
        drift::mcpdetail::findClipById(m_project, compositeId, &t, &c);
        if (t >= 0) {
            const drift::Clip &placed = m_project.tracks().at(t).clips.at(c);
            emit revealClipRequested(t, drift::usToSeconds(placed.timelineStart),
                                     drift::usToSeconds(placed.timelineEnd()));
        }
    }
    const QStringList missingFonts = missingTemplateFonts(tracks);
    if (!missingFonts.isEmpty()) {
        // It still goes in: the text falls back to another font until these are installed.
        setLastMessage(tr("Template added, but it uses fonts this computer does not have: %1. Install the "
                          "Fonts packs from Extras so it looks as designed.").arg(missingFonts.join(QStringLiteral(", "))),
                       QStringLiteral("warning"));
        selectClipById(compositeId);
        emit sequenceTabsChanged();
        return compositeId;
    }
    setLastMessage(slotsLeft > 0 ? tr("Template added: fill its %n slot(s) in the panel on the right", "", slotsLeft)
                                  : tr("Template added"),
                   QStringLiteral("info"));
    selectClipById(compositeId);
    emit sequenceTabsChanged();
    return compositeId;
}

// A template made of the user's own video (the YouTube page ones: the video shrinks into the page and grows back,
// 0.32.4, Jorge: filling it meant cutting the right piece of the video by hand). Over a video on the timeline, its slot
// takes that video from the moment the template starts, at the same speed and silent (the clip under it goes on
// sounding), so the page comes out of the video without a jump. Nothing under it: the stand-in stays, as before.
bool AppController::fillSlotFromTimeline(const QString &compositeId, const QString &placeholderId)
{
    const drift::Clip *placed = findClipAnywhere(m_project, compositeId);
    if (!placed)
        return false;
    const drift::TimeUs at = placed->timelineStart;
    const drift::TimeUs compositeSrcIn = placed->srcIn;
    const drift::MediaAsset *compositeAsset = m_project.asset(placed->assetId);
    if (!compositeAsset)
        return false;
    const QString sequenceId = compositeAsset->sequenceId;
    // The top video showing at that moment, the template itself aside.
    std::optional<drift::Clip> under;
    for (const drift::Track &track : m_project.tracks()) {
        if (under || track.type != drift::TrackType::Video || track.hidden || track.isAdjustment())
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Video && clip.id != compositeId && !clip.disabled
                && clip.timelineStart <= at && at < clip.timelineEnd() && clip.timeRemap.isEmpty()
                && !clip.hasSpeedCurve()) {
                under = clip;
                break;
            }
        }
    }
    if (!under)
        return false;
    const drift::MediaAsset *media = m_project.asset(under->assetId);
    if (!media || media->kind != drift::MediaKind::Video)
        return false;
    QStringList slotIds;
    for (const drift::Track &track : m_project.sequenceTracks(sequenceId)) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.placeholderId == placeholderId && clip.type != drift::ClipType::Text)
                slotIds.append(clip.id);
        }
    }
    if (slotIds.isEmpty() || !fillTemplateSlotWithAsset(slotIds.first(), media->id, false))
        return false;
    for (const QString &slotId : std::as_const(slotIds)) {
        drift::Clip *slot = findClipAnywhere(m_project, slotId);
        if (!slot || slot->type != drift::ClipType::Video)
            continue;
        // Where this piece of the slot is on the main timeline, and so which moment of the video it shows.
        const drift::TimeUs onTimeline = at + (slot->timelineStart - compositeSrcIn);
        const double speed = under->effectiveSpeed();
        drift::TimeUs srcIn = qMax<drift::TimeUs>(0, under->timelineToSourceUsUnclamped(onTimeline));
        const drift::TimeUs span = drift::TimeUs(llround(double(slot->timelineDuration) * speed));
        const drift::TimeUs length = media->durationUs > 0 ? media->durationUs : srcIn + span;
        if (srcIn >= length)
            srcIn = qMax<drift::TimeUs>(0, length - span);
        slot->srcIn = srcIn;
        slot->srcOut = qMin(length, srcIn + span);
        // Too little video after that moment: slowed to cover the slot rather than leaving a hole.
        slot->speed = slot->srcOut - slot->srcIn >= span
                          ? speed
                          : qMax(0.1, double(slot->srcOut - slot->srcIn) / double(qMax<drift::TimeUs>(1, slot->timelineDuration)));
        slot->reverse = under->reverse;
        slot->suppressEmbeddedAudio = true;
    }
    if (m_assetLibrary)
        m_assetLibrary->syncToProject();
    return true;
}

QString AppController::sceneTemplateAssetAt(int trackIndex, int clipIndex) const
{
    // Inside the composition: the template is the one being edited.
    const QString active = m_project.activeSequenceId();
    if (!active.isEmpty()) {
        for (const drift::MediaAsset &asset : m_project.assets()) {
            if (asset.sequenceId == active && !sceneGenerator(asset).isEmpty())
                return asset.id;
        }
        return {};
    }
    if (!isValidClipIndex(trackIndex, clipIndex))
        return {};
    const drift::Clip &clip = m_project.tracks().at(trackIndex).clips.at(clipIndex);
    const drift::MediaAsset *asset = m_project.asset(clip.assetId);
    return asset && !sceneGenerator(*asset).isEmpty() ? asset->id : QString();
}

// --- Titles drawn letter by letter -------------------------------------------------------------
//
// Some Stock titles are one text clip per letter, each with its own reveal (the liquid titles, a few kit ones), often
// in several layers (the letter, a base and a shadow, or the same ring of letters in three placements). Their letters
// were not editable (0.32.3, Jorge: «quiero que ese cambio aparezca en esta versión»): the form now shows one field
// per title, found from the clips themselves (no rebuilt package needed), and a new text is laid out along the old
// letters' path, each new letter taking the layers and the reveal of the old letter at the same place in the word.
namespace {

struct LetterMember
{
    int track = 0;
    QString clipId;
    QPointF centre;
};

struct LetterCell
{
    QString ch;
    double px = 0.0;
    int order = 0;
    QList<LetterMember> members; // the first is the topmost (the anchor)
    const drift::TextStyle *style = nullptr;
    QPointF centre() const { return members.first().centre; }
};

struct LetterLine
{
    QList<LetterCell> cells; // in reading order
    double px = 0.0;
    QString text;            // the letters, with a space where the gap is wide
};

struct LetterTitle
{
    QString key;             // the anchor clip of the first cell of the first line
    QString text;
    QList<LetterLine> lines; // the layers / placements of the same title
    drift::TimeUs start = 0;
    int track = 0;
    double px = 0.0;
};

// Where a letter sits: the mean of its keys, so a letter that jumps or bounces (Instagram's «SWIPE UP») is placed by
// its baseline, not by wherever its last key left it (window QA: the new word came out in a zigzag).
double restValue(const drift::KeyframeTrack<double> &track, double fallback)
{
    if (track.isEmpty())
        return fallback;
    double sum = 0.0;
    for (const auto &key : track.keyframes())
        sum += key.value;
    return sum / double(track.keyframes().size());
}

int placeholderNumber(const QString &placeholderId)
{
    static const QRegularExpression tail(QStringLiteral("(\\d+)$"));
    const QRegularExpressionMatch m = tail.match(placeholderId);
    return m.hasMatch() ? m.captured(1).toInt() : -1;
}

QString letterOf(const drift::Clip &clip)
{
    const QString t = clip.textContent.trimmed();
    return t.size() == 1 || (t.size() == 2 && t.at(0).isHighSurrogate()) ? t : QString();
}

// The arc length along `pts` and the point at a given length (straight on past either end).
QPointF pointAlong(const QList<QPointF> &pts, const QList<double> &at, double s)
{
    if (pts.size() == 1)
        return pts.first();
    int i = 0;
    if (s <= 0.0)
        i = 0;
    else if (s >= at.last())
        i = int(pts.size()) - 2;
    else
        while (i < pts.size() - 2 && at.at(i + 1) < s)
            ++i;
    const double seg = at.at(i + 1) - at.at(i);
    const double u = seg > 1e-9 ? (s - at.at(i)) / seg : 0.0;
    return pts.at(i) + (pts.at(i + 1) - pts.at(i)) * u;
}

QList<double> characterCentres(const QString &text, const drift::TextStyle &style);

// The letters a rewrite laid out are numbered from a block of their own, one per rewrite (see retitleLetters).
constexpr int kLetterBlock = 100000;
int letterBlock(int order) { return order / kLetterBlock; }

QList<LetterTitle> findLetterTitles(const QList<drift::Track> &tracks)
{
    struct Item
    {
        int track;
        const drift::Clip *clip;
        QString ch;
        double px;
        int order;
        QPointF centre;
    };
    QList<Item> items;
    for (int t = 0; t < tracks.size(); ++t) {
        for (const drift::Clip &clip : tracks.at(t).clips) {
            if (clip.type != drift::ClipType::Text || clip.placeholderId.isEmpty())
                continue;
            const QString ch = letterOf(clip);
            const int order = placeholderNumber(clip.placeholderId);
            if (ch.isEmpty() || order < 0 || clip.textStyle.pixelSize <= 0.0)
                continue;
            const double x = restValue(clip.transformX, 0.0);
            const double y = restValue(clip.transformY, 0.0);
            const double w = restValue(clip.transformW, 0.0);
            const double h = restValue(clip.transformH, 0.0);
            items.append({t, &clip, ch, clip.textStyle.pixelSize, order, QPointF(x + w / 2.0, y + h / 2.0)});
        }
    }
    if (items.size() < 3)
        return {};
    std::sort(items.begin(), items.end(), [](const Item &a, const Item &b) { return a.order < b.order; });
    const auto samePx = [](double a, double b) { return qAbs(a - b) <= 0.03 * qMax(a, b); };

    // Cells: the layers of one letter (same letter, same size, nearly the same place).
    QList<LetterCell> cells;
    for (const Item &it : items) {
        bool placed = false;
        for (LetterCell &cell : cells) {
            if (cell.ch == it.ch && samePx(cell.px, it.px)
                && QLineF(cell.members.first().centre, it.centre).length() < 0.3 * it.px) {
                cell.members.append({it.track, it.clip->id, it.centre});
                placed = true;
                break;
            }
        }
        if (!placed)
            cells.append({it.ch, it.px, it.order, {{it.track, it.clip->id, it.centre}}, &it.clip->textStyle});
    }
    for (LetterCell &cell : cells)
        std::sort(cell.members.begin(), cell.members.end(),
                  [](const LetterMember &a, const LetterMember &b) { return a.track < b.track; });

    // Lines: cells of one size, in their order, split where the next letter is far away.
    QList<LetterLine> lines;
    QList<bool> used(cells.size(), false);
    for (int i = 0; i < cells.size(); ++i) {
        if (used.at(i))
            continue;
        LetterLine line;
        line.px = cells.at(i).px;
        for (int j = i; j < cells.size(); ++j) {
            if (used.at(j) || !samePx(cells.at(j).px, line.px))
                continue;
            // A new line starts where the next letter is far away, where the path turns sharply (the next line's
            // first letter sits under this line's last, window QA: two lines read as one after an edit), or where
            // the numbering jumps to another block (the letters a new word was laid out with).
            bool breakHere = false;
            if (!line.cells.isEmpty()) {
                const QPointF step = cells.at(j).centre() - line.cells.last().centre();
                breakHere = std::hypot(step.x(), step.y()) > 2.2 * line.px
                            || cells.at(j).order - line.cells.last().order > 500;
                if (!breakHere && line.cells.size() >= 2) {
                    const QPointF prev = line.cells.last().centre() - line.cells.at(line.cells.size() - 2).centre();
                    const double lens = std::hypot(prev.x(), prev.y()) * std::hypot(step.x(), step.y());
                    breakHere = lens > 1e-9 && (prev.x() * step.x() + prev.y() * step.y()) / lens < 0.5; // > 60°
                }
            }
            if (breakHere) {
                if (line.cells.size() >= 3)
                    break; // the next line of the same size starts here
                line.cells.clear(); // a lone letter or two (a counter's digits): not a title
            }
            line.cells.append(cells.at(j));
            used[j] = true;
        }
        if (line.cells.size() < 3)
            continue;
        // Reading order: left to right along the chord.
        if (line.cells.last().centre().x() < line.cells.first().centre().x())
            std::reverse(line.cells.begin(), line.cells.end());
        // A space where the step between two letters is wider than those two letters need: each step against
        // the pair measured in the letters' own font (a narrow «Í» next to a wide «U» made a plain median miss the
        // space of «TU TÍTULO», window QA).
        // The step is then set against both readings, the pair side by side and the pair with a space between, at
        // the line's own scale: a fixed 1.3 lost narrow spaces («QUITA EL» in a condensed face read «QUITAEL»).
        QList<double> ratios, steps, tight, spaced;
        for (int k = 1; k < line.cells.size(); ++k) {
            const LetterCell &a = line.cells.at(k - 1);
            const LetterCell &b = line.cells.at(k);
            const QList<double> c = characterCentres(a.ch + b.ch, *a.style);
            const QList<double> w = characterCentres(a.ch + QLatin1Char(' ') + b.ch, *a.style);
            const double expected = c.size() == 2 ? qMax(1e-3, c.at(1) - c.at(0)) : 0.6 * line.px;
            const double withSpace = w.size() == 3 ? qMax(expected, w.at(2) - w.at(0)) : 1.3 * expected;
            const double step = QLineF(a.centre(), b.centre()).length();
            ratios.append(step / expected);
            steps.append(step);
            tight.append(expected);
            spaced.append(withSpace);
        }
        QList<double> sorted = ratios;
        std::sort(sorted.begin(), sorted.end());
        const double median = qMax(1e-6, sorted.at(sorted.size() / 2));
        line.text = line.cells.first().ch;
        for (int k = 1; k < line.cells.size(); ++k) {
            const double step = steps.at(k - 1) / median; // in the font's own units
            const double between = (tight.at(k - 1) + spaced.at(k - 1)) / 2.0;
            const bool space = spaced.at(k - 1) > tight.at(k - 1) * 1.02 ? step > between : ratios.at(k - 1) > 1.3 * median;
            line.text += (space ? QStringLiteral(" ") : QString()) + line.cells.at(k).ch;
        }
        lines.append(line);
    }

    // Titles: the lines that spell the same letters (the layers or placements of one title), laid out together: a
    // title rewritten with another title's word is still its own title (0.37.1, tutorials: «ANIMATION» written over
    // «SMOOOOTH» joined the «ANIMATION» below it, the form lost a field and the next edit wrote «CURVES» twice).
    // Each rewrite numbers its letters in a block of its own (retitleLetters); the template's are in block 0.
    QList<LetterTitle> titles;
    for (const LetterLine &line : std::as_const(lines)) {
        QString letters = line.text;
        letters.remove(QLatin1Char(' '));
        bool joined = false;
        for (LetterTitle &title : titles) {
            QString theirs = title.text;
            theirs.remove(QLatin1Char(' '));
            if (theirs == letters && title.lines.first().cells.size() == line.cells.size()
                && letterBlock(title.lines.first().cells.first().order) == letterBlock(line.cells.first().order)) {
                title.lines.append(line);
                joined = true;
                break;
            }
        }
        if (!joined) {
            LetterTitle title;
            title.key = line.cells.first().members.first().clipId;
            title.text = line.text;
            title.lines.append(line);
            title.px = line.px;
            titles.append(title);
        }
    }
    for (LetterTitle &title : titles) {
        title.start = std::numeric_limits<drift::TimeUs>::max();
        title.track = std::numeric_limits<int>::max();
        for (const LetterLine &line : std::as_const(title.lines)) {
            for (const LetterCell &cell : line.cells) {
                for (const LetterMember &m : cell.members) {
                    for (const Item &it : std::as_const(items)) {
                        if (it.clip->id == m.clipId) {
                            title.start = qMin(title.start, it.clip->timelineStart);
                            title.track = qMin(title.track, it.track);
                        }
                    }
                }
            }
        }
    }
    return titles;
}

// Where each character's centre falls along a line of `text` in `style` (unwrapped), in px from its left edge.
QList<double> characterCentres(const QString &text, const drift::TextStyle &style)
{
    drift::TextStyle oneLine = style;
    oneLine.wordWrap = false;
    const auto width = [&](const QString &s) {
        if (s.isEmpty())
            return 0.0;
        // A trailing space is not measured by the paragraph: a sentinel letter keeps it.
        const QSizeF withX = drift::text::naturalTextSize(s + QStringLiteral("X"), oneLine, 1.0e6);
        const QSizeF x = drift::text::naturalTextSize(QStringLiteral("X"), oneLine, 1.0e6);
        if (!withX.isValid() || !x.isValid())
            return double(s.size()) * style.pixelSize * 0.6; // no Skia: an even advance
        return withX.width() - x.width();
    };
    QList<double> out;
    for (int i = 0; i < text.size(); ++i)
        out.append((width(text.left(i)) + width(text.left(i + 1))) / 2.0);
    return out;
}

// Lays `newText` out as `title`'s letters: every line (layer, placement) keeps its path, each new letter takes the
// clips and the reveal of the old letter at the same place in the word. Replaces the clips and their tracks.
bool retitleLetters(QList<drift::Track> &tracks, const LetterTitle &title, const QString &newText, double frameW)
{
    QString chars;
    for (const QChar c : newText) {
        if (!c.isSpace() || (!chars.isEmpty() && !chars.endsWith(QLatin1Char(' '))))
            chars += c.isSpace() ? QChar(QLatin1Char(' ')) : c;
    }
    chars = chars.trimmed();
    if (chars.isEmpty())
        return false;
    QHash<QString, const drift::Clip *> byId;
    for (const drift::Track &track : tracks)
        for (const drift::Clip &clip : track.clips)
            byId.insert(clip.id, &clip);
    int base = 0;
    for (const drift::Track &track : tracks)
        for (const drift::Clip &clip : track.clips)
            base = qMax(base, placeholderNumber(clip.placeholderId));
    base = (base / kLetterBlock + 1) * kLetterBlock; // its own block: see findLetterTitles

    QHash<int, QList<drift::Clip>> clonesByTrack;
    QSet<QString> removed;
    int lineNo = 0;
    for (const LetterLine &line : title.lines) {
        const drift::Clip *anchor = byId.value(line.cells.first().members.first().clipId);
        if (!anchor)
            return false;
        // The old letters' path and where each letter sits on it.
        QList<QPointF> pts;
        QList<double> at;
        for (const LetterCell &cell : line.cells) {
            if (!pts.isEmpty())
                at.append(at.last() + QLineF(pts.last(), cell.centre()).length());
            else
                at.append(0.0);
            pts.append(cell.centre());
        }
        const double pathLen = at.last();
        double bend = 0.0;
        const QLineF chord(pts.first(), pts.last());
        for (const QPointF &p : std::as_const(pts)) {
            const QPointF d = chord.p2() - chord.p1();
            const double len = qMax(1e-9, chord.length());
            bend = qMax(bend, qAbs((p.x() - chord.x1()) * d.y() - (p.y() - chord.y1()) * d.x()) / len);
        }
        const bool straight = bend < 0.25 * line.px;
        // A straight line is laid out on its chord: past either end a word that grew goes on along the line, not
        // along the tilt of its first or last step (fx-y92-e05: the new letters ran down into the next line).
        if (straight && pts.size() > 2) {
            QPointF a = pts.first(), b = pts.last();
            // Nearly level (under 8°, the letters' bounce tilts the chord a little): level, at their mean height,
            // or a longer word climbs into the line above or below (fx-y92-e05).
            if (qAbs(b.y() - a.y()) < 0.14 * qAbs(b.x() - a.x())) {
                double y = 0.0;
                for (const QPointF &p : std::as_const(pts))
                    y += p.y();
                y /= double(pts.size());
                a.setY(y);
                b.setY(y);
            }
            pts = {a, b};
            at = {0.0, pathLen};
        }
        // Old text measured with the anchor's style: how its px map to the path.
        const QList<double> oldC = characterCentres(line.text, anchor->textStyle);
        QList<double> oldLetters;
        for (int i = 0; i < line.text.size(); ++i)
            if (!line.text.at(i).isSpace())
                oldLetters.append(oldC.at(i));
        const double oldSpan = oldLetters.last() - oldLetters.first();
        const double scale = oldSpan > 1e-6 ? pathLen / oldSpan : 1.0;
        const QList<double> newC = characterCentres(chars, anchor->textStyle);
        QList<int> newIdx;
        for (int i = 0; i < chars.size(); ++i)
            if (!chars.at(i).isSpace())
                newIdx.append(i);
        const int m = int(newIdx.size());
        const int n = int(line.cells.size());
        const double newFirst = newC.at(newIdx.first());
        const double newLast = newC.at(newIdx.last());
        double span = (newLast - newFirst) * scale;
        // A straight line may grow up to the frame's edges around its middle (not to twice its old length: a long
        // word typed over a short one came out squeezed into the short one's room, fx-y92 window QA).
        // A title set against an edge (fx-y92: bottom right) slides inwards rather than shrinking.
        double allowed = pathLen * 1.15;
        if (straight)
            allowed = qMax(allowed, frameW * 0.92);
        const double fit = span > allowed && span > 1e-6 ? allowed / span : 1.0;
        const double mid = pathLen / 2.0;
        const double newMid = (newFirst + newLast) / 2.0;
        // Keep a straight line inside the frame: half a letter of margin past the outer centres, 4 % of the frame.
        QPointF slide;
        if (straight && frameW > 0.0) {
            const QPointF midPt = pointAlong(pts, at, mid);
            const double half = span * fit / 2.0 + 0.4 * line.px * fit;
            const double lo = 0.04 * frameW, hi = 0.96 * frameW;
            if (2.0 * half > hi - lo)
                slide.setX(frameW / 2.0 - midPt.x());
            else if (midPt.x() + half > hi)
                slide.setX(hi - half - midPt.x());
            else if (midPt.x() - half < lo)
                slide.setX(lo + half - midPt.x());
        }
        for (int j = 0; j < m; ++j) {
            const int src = m > 1 ? qRound(double(j) * (n - 1) / double(m - 1)) : n / 2;
            const LetterCell &cell = line.cells.at(src);
            const QPointF target = pointAlong(pts, at, mid + (newC.at(newIdx.at(j)) - newMid) * scale * fit) + slide;
            const QPointF anchorAt = cell.centre();
            for (int k = 0; k < cell.members.size(); ++k) {
                const LetterMember &member = cell.members.at(k);
                const drift::Clip *source = byId.value(member.clipId);
                if (!source)
                    return false;
                drift::Clip clone = *source;
                clone.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
                clone.textContent = QString(chars.at(newIdx.at(j)));
                clone.placeholderLabel = clone.textContent;
                clone.placeholderId = QStringLiteral("t%1").arg(base + lineNo * 1000 + j * 8 + qMin(k, 7));
                const QPointF delta = target + (member.centre - anchorAt) * fit - member.centre;
                const auto shift = [](drift::KeyframeTrack<double> &track, double by) {
                    if (track.isEmpty()) {
                        track.setKeyframe(0, by);
                        return;
                    }
                    const auto keys = track.keyframes();
                    for (auto it = keys.cbegin(); it != keys.cend(); ++it) {
                        drift::Keyframe<double> key = it.value();
                        key.value += by;
                        track.setKeyframe(it.key(), key);
                    }
                };
                shift(clone.transformX, delta.x());
                shift(clone.transformY, delta.y());
                clone.textStyle.pixelSize = source->textStyle.pixelSize * fit;
                // An animated size wins over the plain one: scale its keys too (fx-y92 letters overlapped).
                const auto sized = clone.textStyle.keyframes.find(QStringLiteral("pixelSize"));
                if (sized != clone.textStyle.keyframes.end() && fit != 1.0) {
                    const auto keys = sized->keyframes();
                    for (auto it = keys.cbegin(); it != keys.cend(); ++it) {
                        drift::Keyframe<double> key = it.value();
                        key.value *= fit;
                        sized->setKeyframe(it.key(), key);
                    }
                }
                clonesByTrack[member.track].append(clone);
            }
        }
        for (const LetterCell &cell : line.cells)
            for (const LetterMember &member : cell.members)
                removed.insert(member.clipId);
        ++lineNo;
    }

    QList<drift::Track> out;
    for (int t = 0; t < tracks.size(); ++t) {
        for (const drift::Clip &clone : clonesByTrack.value(t)) {
            drift::Track own = tracks.at(t);
            own.id.clear();
            own.clips = {clone};
            out.append(own);
        }
        drift::Track rest = tracks.at(t);
        bool hadLetters = false;
        for (int c = int(rest.clips.size()) - 1; c >= 0; --c) {
            if (removed.contains(rest.clips.at(c).id)) {
                rest.clips.removeAt(c);
                hadLetters = true;
            }
        }
        if (!hadLetters || !rest.clips.isEmpty())
            out.append(rest);
    }
    drift::ensureTrackIds(out);
    tracks = out;
    return true;
}

// The composition that holds a clip, and its width.
QString sequenceOfClip(const drift::Project &project, const QString &clipId)
{
    for (const QString &id : project.sequenceIds()) {
        for (const drift::Track &track : project.sequenceTracks(id))
            for (const drift::Clip &clip : track.clips)
                if (clip.id == clipId)
                    return id;
    }
    return {};
}

double sequenceWidth(const drift::Project &project, const QString &sequenceId)
{
    for (const drift::MediaAsset &asset : project.assets())
        if (asset.sequenceId == sequenceId && asset.width > 0)
            return asset.width;
    return project.width() > 0 ? project.width() : 1920.0;
}


// A package's sample texts in the UI language (template.json "sampleTexts", 0.32.3): each text clip that says one of them
// takes the translation and fits it into its box (a longer word shrinks instead of spilling), and a title drawn letter
// by letter is laid out again from the translated word.
void localizeTemplateTracks(QList<drift::Track> &tracks, const SceneTemplateEntry &entry, double frameW)
{
    if (entry.localizedTexts.isEmpty())
        return;
    QHash<QString, QString> byLetters;
    for (auto it = entry.localizedTexts.constBegin(); it != entry.localizedTexts.constEnd(); ++it) {
        QString key = it.key();
        key.remove(QLatin1Char(' '));
        byLetters.insert(key, it.value());
    }
    QSet<QString> done;
    for (int pass = 0; pass < 32; ++pass) {
        bool changed = false;
        for (const LetterTitle &title : findLetterTitles(tracks)) {
            QString key = title.text;
            key.remove(QLatin1Char(' '));
            if (done.contains(title.key) || !byLetters.contains(key))
                continue;
            const QString word = byLetters.value(key);
            QString compact = word;
            compact.remove(QLatin1Char(' '));
            if (compact == key) {
                done.insert(title.key);
                continue;
            }
            if (retitleLetters(tracks, title, word, frameW)) {
                changed = true;
                // The new letters' first clip: never translated twice.
                for (const LetterTitle &again : findLetterTitles(tracks)) {
                    QString theirs = again.text;
                    theirs.remove(QLatin1Char(' '));
                    if (theirs == compact)
                        done.insert(again.key);
                }
                break; // the tracks changed: look again
            }
            done.insert(title.key);
        }
        if (!changed)
            break;
    }
    // A title's echoes (the same word behind or around it, not editable) are translated with it.
    QSet<QString> editable;
    for (const drift::Track &track : std::as_const(tracks)) {
        for (const drift::Clip &clip : track.clips) {
            if (!clip.placeholderId.isEmpty())
                editable.insert(clip.textContent);
        }
    }
    for (drift::Track &track : tracks) {
        for (drift::Clip &clip : track.clips) {
            if ((clip.type != drift::ClipType::Text && clip.type != drift::ClipType::Subtitle)
                || (clip.placeholderId.isEmpty() && !editable.contains(clip.textContent)))
                continue;
            const QString original = clip.textContent;
            QString localized = entry.localizedTexts.value(original);
            if (localized.isEmpty())
                localized = entry.localizedTexts.value(original.trimmed());
            if (localized.isEmpty() || localized == original)
                continue;
            clip.textContent = localized;
            fitEditedTemplateText(clip, original, [&](double oldX, double oldW, double newX, double newW) {
                keepLinkedMasks(tracks, clip.id, oldX, oldW, newX, newW);
            }, textReach(tracks, clip, original));
        }
    }
}

// Templates made from a reference keep extra copies of a text numbered t900 and up (the same name in
// the bar of an exit wipe, a word repeated across a wall). One with the same text as a lower-numbered
// field is that field's copy: not a field of its own, and it follows what the user types (0.32.7,
// llt3-inclinada-gris kept «Leona Goodwin» in its exit bar).
int templateSlotNumber(const QString &placeholderId)
{
    bool ok = false;
    const int n = placeholderId.startsWith(QLatin1Char('t')) ? placeholderId.mid(1).toInt(&ok) : -1;
    return ok ? n : -1;
}

// Whether two texts sit on the same spot while both show: the centre of one inside the other's box.
bool sameTemplateSpot(const drift::Clip &a, const drift::Clip &b)
{
    const drift::TimeUs from = qMax(a.timelineStart, b.timelineStart);
    const drift::TimeUs to = qMin(a.timelineStart + a.timelineDuration, b.timelineStart + b.timelineDuration);
    if (to <= from || a.transformX.isEmpty() || a.transformY.isEmpty() || a.transformW.isEmpty() || a.transformH.isEmpty()
        || b.transformX.isEmpty() || b.transformY.isEmpty() || b.transformW.isEmpty() || b.transformH.isEmpty())
        return false;
    const drift::TimeUs at = from + (to - from) / 2;
    const auto rect = [at](const drift::Clip &c) {
        const drift::TimeUs t = at - c.timelineStart;
        return QRectF(c.transformX.evaluateAt(t), c.transformY.evaluateAt(t), c.transformW.evaluateAt(t),
                      c.transformH.evaluateAt(t));
    };
    const QRectF ra = rect(a), rb = rect(b);
    return rb.contains(ra.center()) || ra.contains(rb.center());
}

// A copy of a lower-numbered field: numbered t900 and up with its text, or any field with its text on the same spot
// (0.32.8, tit2-creative-relieve: a smaller «creative» in relief over the big one stayed when the title changed).
bool isCopyOfField(const drift::Clip &clip, const drift::Clip &field, const QString &text)
{
    const int number = templateSlotNumber(clip.placeholderId);
    const int fieldNumber = templateSlotNumber(field.placeholderId);
    if (clip.id == field.id || clip.type != drift::ClipType::Text || field.type != drift::ClipType::Text
        || number < 0 || fieldNumber < 0 || fieldNumber >= number || clip.textContent != text)
        return false;
    return number >= 900 || sameTemplateSpot(clip, field);
}

// A field on another field's spot is its copy only when the template made them say the same (0.32.9, ad-v-evento:
// typing one field's text into another hid that field from the panel once the boxes grew over each other).
bool isTemplateTextCopy(const QList<drift::Track> &tracks, const drift::Clip &clip, const QString &text,
                        const QHash<QString, QString> &originals = {})
{
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &other : track.clips) {
            if (other.textContent != text || !isCopyOfField(clip, other, text))
                continue;
            const QString mine = originals.value(clip.placeholderId);
            const QString theirs = originals.value(other.placeholderId);
            if (templateSlotNumber(clip.placeholderId) < 900 && !mine.isEmpty() && !theirs.isEmpty() && mine != theirs)
                continue;
            return true;
        }
    }
    return false;
}

} // namespace

QVariantMap AppController::sceneTemplateInfo(const QString &compositeAssetId) const
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || sceneGenerator(*asset).isEmpty())
        return {};

    struct Slot
    {
        drift::TimeUs start;
        int track;
        QVariantMap map;
    };
    QList<Slot> media;
    QList<Slot> texts;
    const QList<drift::Track> &tracks = m_project.sequenceTracks(asset->sequenceId);
    QSet<QString> seenSlots;
    const QHash<QString, QString> originals = originalTemplateTexts(asset->generator.value(QStringLiteral("templateId")).toString());
    // Top of the stack is index 0; reading bottom-up numbers slots the way they were laid out.
    for (int t = 0; t < tracks.size(); ++t) {
        for (const drift::Clip &clip : tracks.at(t).clips) {
            if (clip.placeholderId.isEmpty())
                continue;
            const bool isText = clip.type == drift::ClipType::Text || clip.type == drift::ClipType::Subtitle;
            QVariantMap map{
                {QStringLiteral("clipId"), clip.id},
                {QStringLiteral("slotId"), clip.placeholderId},
                {QStringLiteral("label"), clip.placeholderLabel},
                {QStringLiteral("startSec"), drift::usToSeconds(clip.timelineStart)},
                {QStringLiteral("durationSec"), drift::usToSeconds(clip.timelineDuration)},
            };
            if (isText && isTemplateTextCopy(tracks, clip, clip.textContent, originals))
                continue;
            if (isText) {
                map.insert(QStringLiteral("text"), clip.textContent);
                map.insert(QStringLiteral("pixelSize"), clip.textStyle.pixelSize);
                // Where it is read, at the middle of its time: an agent lists the texts as they are seen (0.35).
                const drift::TimeUs middle = clip.timelineDuration / 2;
                map.insert(QStringLiteral("x"), clip.transformX.evaluateAt(middle) + clip.transformW.evaluateAt(middle) / 2.0);
                map.insert(QStringLiteral("y"), clip.transformY.evaluateAt(middle) + clip.transformH.evaluateAt(middle) / 2.0);
                texts.append({clip.timelineStart, t, map});
            } else if (seenSlots.contains(clip.placeholderId)) {
                // A repeat of a slot already listed: one fill fills them all. The slot is numbered by
                // where it shows first, as its stand-in picture is (0.32.7: «Intro fitness» showed «1» on
                // the canvas and «4» in the panel, its p1 being on screen at 0 s and again at 2 s).
                for (Slot &listed : media) {
                    if (listed.map.value(QStringLiteral("slotId")).toString() == clip.placeholderId
                        && (clip.timelineStart < listed.start || (clip.timelineStart == listed.start && t > listed.track))) {
                        listed.start = clip.timelineStart;
                        listed.track = t;
                        listed.map.insert(QStringLiteral("startSec"), drift::usToSeconds(clip.timelineStart));
                    }
                }
                continue;
            } else {
                seenSlots.insert(clip.placeholderId);
                const drift::MediaAsset *media_ = m_project.asset(clip.assetId);
                map.insert(QStringLiteral("empty"), clip.placeholderEmpty);
                map.insert(QStringLiteral("off"), clip.disabled);
                map.insert(QStringLiteral("assetId"), clip.placeholderEmpty ? QString() : clip.assetId);
                map.insert(QStringLiteral("kind"), clip.type == drift::ClipType::Video ? QStringLiteral("video")
                                                                                       : QStringLiteral("image"));
                map.insert(QStringLiteral("mediaName"), media_ && !clip.placeholderEmpty ? media_->name : QString());
                const QString thumb = !clip.thumbnailPath.isEmpty() ? clip.thumbnailPath : clip.path;
                map.insert(QStringLiteral("thumbnail"),
                           thumb.isEmpty() ? QString() : QUrl::fromLocalFile(thumb).toString());
                media.append({clip.timelineStart, t, map});
            }
        }
    }
    const auto byTime = [](const Slot &a, const Slot &b) {
        return a.start != b.start ? a.start < b.start : a.track > b.track;
    };
    std::sort(media.begin(), media.end(), byTime);
    std::sort(texts.begin(), texts.end(), byTime);
    QVariantList mediaList;
    int emptyCount = 0;
    int offCount = 0;
    for (int i = 0; i < media.size(); ++i) {
        media[i].map.insert(QStringLiteral("number"), i + 1);
        const bool off = media.at(i).map.value(QStringLiteral("off")).toBool();
        offCount += off ? 1 : 0;
        emptyCount += !off && media.at(i).map.value(QStringLiteral("empty")).toBool() ? 1 : 0;
        mediaList.append(media.at(i).map);
    }
    // The form names each text by what it is for: the original text says it best ("+51 999…" is
    // a phone even after the user typed theirs), else what it says now.
    // A title animated letter by letter is one text clip per letter (0.32.3, window QA: «LIQUID TITLES» listed 13
    // fields «Title 1: L», «Title 2: I»…): letters of a word are not something to edit one by one.
    // Only the letters of such a title go: a word of one letter on its own («NO VAS A CREER», one word at a time,
    // 0.37 reels) is still a field, or it stays in the video saying «A» after the others were rewritten.
    const QList<LetterTitle> letterTitles = findLetterTitles(tracks);
    QSet<QString> letterClips;
    for (const LetterTitle &title : letterTitles)
        for (const LetterLine &line : title.lines)
            for (const LetterCell &cell : line.cells)
                for (const LetterMember &member : cell.members)
                    letterClips.insert(member.clipId);
    texts.erase(std::remove_if(texts.begin(), texts.end(),
                               [&](const Slot &slot) {
                                   const QString current = slot.map.value(QStringLiteral("text")).toString();
                                   const QString slotId = slot.map.value(QStringLiteral("slotId")).toString();
                                   return originals.value(slotId, current).trimmed().size() == 1
                                          && letterClips.contains(slot.map.value(QStringLiteral("clipId")).toString());
                               }),
                texts.end());
    // ...each title drawn letter by letter is one field instead, written as a word (see findLetterTitles).
    for (const LetterTitle &title : letterTitles) {
        const QString key = QStringLiteral("letters:") + title.key;
        texts.append({title.start, title.track,
                      QVariantMap{{QStringLiteral("clipId"), key},
                                  {QStringLiteral("slotId"), key},
                                  {QStringLiteral("label"), title.text},
                                  {QStringLiteral("text"), title.text},
                                  {QStringLiteral("letters"), true},
                                  {QStringLiteral("x"), title.lines.first().cells.first().centre().x()},
                                  {QStringLiteral("y"), title.lines.first().cells.first().centre().y()},
                                  {QStringLiteral("pixelSize"), title.px},
                                  {QStringLiteral("startSec"), drift::usToSeconds(title.start)}}});
    }
    std::sort(texts.begin(), texts.end(), byTime);
    int largest = 0;
    for (const Slot &slot : texts)
        largest = qMax(largest, slot.map.value(QStringLiteral("pixelSize")).toInt());
    QHash<QString, int> kindCount;
    QVariantList textList;
    for (Slot &slot : texts) {
        const QString current = slot.map.value(QStringLiteral("text")).toString();
        const QString slotId = slot.map.value(QStringLiteral("slotId")).toString();
        // A template no longer installed has no sample to compare with: count its texts as the user's.
        const bool known = originals.contains(slotId);
        const QString original = originals.value(slotId, current);
        const bool isLargest = largest > 0 && slot.map.value(QStringLiteral("pixelSize")).toInt() >= largest;
        const QString kind = drift::guessTemplateTextKind(original, slot.map.value(QStringLiteral("label")).toString(),
                                                          isLargest);
        const int n = ++kindCount[kind];
        slot.map.insert(QStringLiteral("kind"), kind);
        slot.map.insert(QStringLiteral("original"), original);
        slot.map.insert(QStringLiteral("edited"), slot.map.value(QStringLiteral("letters")).toBool()
                                                        ? false
                                                        : known ? current != original : !current.isEmpty());
        slot.map.insert(QStringLiteral("kindIndex"), n);
        textList.append(slot.map);
    }
    // "Title", "Title 2"…: a number only when a kind repeats.
    for (QVariant &value : textList) {
        QVariantMap map = value.toMap();
        const QString kind = map.value(QStringLiteral("kind")).toString();
        QString label = templateTextKindLabel(kind);
        if (kindCount.value(kind) > 1)
            label = QStringLiteral("%1 %2").arg(label).arg(map.value(QStringLiteral("kindIndex")).toInt());
        map.insert(QStringLiteral("fieldLabel"), label);
        value = map;
    }

    QString musicName;
    bool hasMusic = false;
    for (const drift::Track &track : tracks) {
        if (track.type != drift::TrackType::Audio)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (hasMusic)
                break;
            hasMusic = true;
            const drift::MediaAsset *music = m_project.asset(clip.assetId);
            musicName = music ? music->name : clip.name;
        }
    }
    return QVariantMap{
        {QStringLiteral("assetId"), asset->id},
        {QStringLiteral("templateId"), asset->generator.value(QStringLiteral("templateId")).toString()},
        {QStringLiteral("name"), asset->generator.value(QStringLiteral("templateName")).toString()},
        {QStringLiteral("slots"), mediaList},
        {QStringLiteral("texts"), textList},
        {QStringLiteral("emptySlots"), emptyCount},
        {QStringLiteral("offSlots"), offCount},
        {QStringLiteral("hasMusic"), hasMusic},
        {QStringLiteral("musicName"), musicName},
        {QStringLiteral("inside"), m_project.activeSequenceId() == asset->sequenceId},
    };
}

bool AppController::fillTemplateSlotWithAsset(const QString &slotClipId, const QString &mediaAssetId,
                                              bool recordUndo, bool contain)
{
    const drift::MediaAsset *media = m_project.asset(mediaAssetId);
    if (!media || (media->kind != drift::MediaKind::Image && media->kind != drift::MediaKind::Video)) {
        setLastMessage(tr("A slot takes a photo or a video"), QStringLiteral("warning"));
        return false;
    }
    drift::Project before;
    if (recordUndo)
        before = m_project.detachedCopy();
    const drift::Clip *picked = findClipAnywhere(m_project, slotClipId);
    if (!picked || picked->placeholderId.isEmpty())
        return false;
    const QString placeholderId = picked->placeholderId;

    // A slot may show up more than once (a picture repeated on the beat): every clip of it, in the
    // same template, takes the picture.
    QList<drift::Clip *> targets;
    QHash<QString, drift::Clip *> cutouts; // the circle or rounded box a slot is cut to, by the slot's clip
    m_project.forEachTrackList([&](QList<drift::Track> &tracks) {
        bool here = false;
        for (const drift::Track &track : tracks) {
            for (const drift::Clip &clip : track.clips)
                here = here || clip.id == slotClipId;
        }
        if (!here)
            return;
        for (drift::Track &track : tracks) {
            for (drift::Clip &clip : track.clips) {
                const drift::Mask &mask = clip.mask;
                if (clip.adjustmentKind == drift::AdjustmentKind::Mask && !clip.linkedClipId.isEmpty() && mask.enabled
                    && !mask.invert && mask.w > 0.98 && mask.h > 0.98
                    && (mask.shape == drift::MaskShape::Ellipse || mask.shape == drift::MaskShape::Freeform)) {
                    cutouts.insert(clip.linkedClipId, &clip);
                }
            }
        }
        for (drift::Track &track : tracks) {
            for (drift::Clip &clip : track.clips) {
                if (clip.placeholderId == placeholderId && clip.type != drift::ClipType::Text)
                    targets.append(&clip);
            }
        }
    });

    QSet<QString> standIns;
    for (drift::Clip *clip : std::as_const(targets)) {
        if (clip->placeholderEmpty && clip->assetId != mediaAssetId)
            standIns.insert(clip->assetId);
        clip->assetId = media->id;
        clip->type = media->kind == drift::MediaKind::Video ? drift::ClipType::Video : drift::ClipType::Image;
        clip->name = media->name;
        clip->path = media->path;
        clip->thumbnailPath = media->thumbnailPath.isEmpty() ? media->path : media->thumbnailPath;
        clip->filmstripPath = media->filmstripPath;
        clip->rotationCorrection = drift::rotationCorrectionOf(*media);
        clip->faceTrackPath.clear();
        clip->poseTrackPath.clear();
        clip->depthPath.clear();
        clip->placeholderEmpty = false;
        clip->disabled = false; // filling a slot that was off asks for it
        // Fill the slot's box without stretching: the middle of the picture, cut on its long side.
        QSizeF mediaSize(media->width, media->height);
        if (clip->rotationCorrection == 90 || clip->rotationCorrection == 270)
            mediaSize.transpose();
        if (contain) {
            // A logo is shown whole, fitted inside the slot's box (or the circle it is cut to), never cut.
            double share = 1.0;
            if (drift::Clip *cutout = cutouts.value(clip->id)) {
                const double w = mediaSize.width() * clip->sourceFrame.width();
                const double h = mediaSize.height() * clip->sourceFrame.height();
                const double flat = qMin(w, h) / qMax(1.0, qMax(w, h)); // its corners touch the circle
                share = cutout->mask.shape == drift::MaskShape::Ellipse ? 1.0 / std::sqrt(1.0 + flat * flat) : 0.86;
                cutout->mask.enabled = false;
            }
            clip->sourceFrame = media->sourceFrame.isValid() ? media->sourceFrame : QRectF(0, 0, 1, 1);
            containInBox(*clip,
                         QSizeF(mediaSize.width() * clip->sourceFrame.width(),
                                mediaSize.height() * clip->sourceFrame.height()),
                         m_project.width(), m_project.height(), share);
        } else {
            clip->sourceFrame = drift::coverSourceFrame(
                mediaSize, slotSize(*clip, m_project.width(), m_project.height()), media->sourceFrame);
        }
        clip->reverse = false;
        clip->speedCurve = {};
        clip->srcIn = 0;
        if (clip->type == drift::ClipType::Video && media->durationUs > 0) {
            // A clip shorter than its slot is slowed to cover it rather than leaving a hole.
            clip->speed = media->durationUs >= clip->timelineDuration
                              ? 1.0
                              : qMax(0.1, double(media->durationUs) / double(clip->timelineDuration));
            clip->srcOut = qMin<drift::TimeUs>(media->durationUs, clip->sourceSpanUs());
        } else {
            clip->speed = 1.0;
            clip->srcOut = clip->timelineDuration;
        }
    }

    // The stand-in pictures go once nothing shows them any more.
    for (const QString &oldAssetId : std::as_const(standIns)) {
        bool used = false;
        m_project.forEachTrackList([&](QList<drift::Track> &tracks) {
            for (const drift::Track &track : tracks) {
                for (const drift::Clip &other : track.clips)
                    used = used || other.assetId == oldAssetId;
            }
        });
        if (!used) {
            m_project.assets().remove(oldAssetId);
            m_project.assetOrder().removeAll(oldAssetId);
        }
    }
    if (m_assetLibrary)
        m_assetLibrary->syncToProject();
    if (recordUndo) {
        pushProjectEdit(before, tr("Fill template"));
        finishEdit(QString());
    }
    return true;
}

bool AppController::fillTemplateSlot(const QString &slotClipId, const QString &mediaAssetId)
{
    return fillTemplateSlotWithAsset(slotClipId, mediaAssetId, true);
}

int AppController::fillTemplateSlotsFromUrls(const QString &compositeAssetId, const QString &firstSlotClipId,
                                             const QList<QUrl> &urls)
{
    if (!m_assetLibrary || urls.isEmpty())
        return 0;
    QStringList paths;
    for (const QUrl &url : urls) {
        const QString path = url.isLocalFile() ? url.toLocalFile() : url.toString();
        if (AssetLibrary::isImagePath(path) || AssetLibrary::isVideoPath(path))
            paths.append(path);
    }
    if (paths.isEmpty()) {
        setLastMessage(tr("A slot takes a photo or a video"), QStringLiteral("warning"));
        return 0;
    }

    // The clicked slot first, then the empty ones after it in order.
    const QVariantList slotList = sceneTemplateInfo(compositeAssetId).value(QStringLiteral("slots")).toList();
    QStringList targets;
    bool reached = firstSlotClipId.isEmpty();
    for (const QVariant &value : slotList) {
        const QVariantMap slot = value.toMap();
        const QString clipId = slot.value(QStringLiteral("clipId")).toString();
        if (clipId == firstSlotClipId) {
            reached = true;
            targets.append(clipId);
            continue;
        }
        if (reached && slot.value(QStringLiteral("empty")).toBool() && !slot.value(QStringLiteral("off")).toBool())
            targets.append(clipId);
    }
    if (targets.isEmpty())
        return 0;

    const QStringList assetIds = m_assetLibrary->importLocalPaths(paths);
    const int count = qMin(targets.size(), assetIds.size());
    QList<QPair<QString, QString>> fills;
    for (int i = 0; i < count; ++i)
        fills.append({targets.at(i), assetIds.at(i)});

    // A fresh import is probed off the GUI thread; its size and length arrive a moment later, and
    // the cut that fits the slot needs both. Each fill waits for its own asset.
    auto pending = std::make_shared<QList<QPair<QString, QString>>>();
    const drift::Project before = m_project.detachedCopy();
    bool changed = false;
    for (const auto &fill : std::as_const(fills)) {
        if (m_assetLibrary->isImportPending(fill.second))
            pending->append(fill);
        else
            changed = fillTemplateSlotWithAsset(fill.first, fill.second, false) || changed;
    }
    if (changed) {
        pushProjectEdit(before, tr("Fill template"));
        finishEdit(QString());
    }
    if (!pending->isEmpty()) {
        auto connection = std::make_shared<QMetaObject::Connection>();
        *connection = connect(m_assetLibrary, &AssetLibrary::assetMetadataChanged, this,
                              [this, pending, connection](const QString &assetId) {
                                  for (int i = pending->size() - 1; i >= 0; --i) {
                                      if (pending->at(i).second != assetId
                                          || m_assetLibrary->isImportPending(assetId))
                                          continue;
                                      fillTemplateSlotWithAsset(pending->at(i).first, assetId, true);
                                      pending->removeAt(i);
                                  }
                                  if (pending->isEmpty())
                                      disconnect(*connection);
                              });
    }
    return count;
}

drift::TimeUs AppController::templateCycleUs(const drift::Clip &clip) const
{
    const drift::MediaAsset *asset = clip.sequenceId.isEmpty() ? nullptr : m_project.asset(clip.assetId);
    if (!asset || sceneGenerator(*asset).isEmpty() || clip.reverse || clip.hasSpeedCurve())
        return 0;
    return m_project.sequenceDurationUs(clip.sequenceId);
}

QVariantMap AppController::templateStretch(int trackIndex, int clipIndex) const
{
    if (!isValidClipIndex(trackIndex, clipIndex))
        return {};
    const drift::Clip &clip = m_project.tracks().at(trackIndex).clips.at(clipIndex);
    const drift::TimeUs cycle = clip.type == drift::ClipType::Composite ? templateCycleUs(clip) : 0;
    if (cycle <= 0)
        return {};
    return {
        {QStringLiteral("available"), true},
        {QStringLiteral("mode"), clip.held() ? QStringLiteral("hold") : QStringLiteral("repeat")},
        {QStringLiteral("holdSec"), drift::usToSeconds(clip.holdUs) / clip.effectiveSpeed()},
        {QStringLiteral("exitSec"), drift::usToSeconds(clip.held() ? clip.holdAtUs : 0)},
        {QStringLiteral("lengthSec"), drift::usToSeconds(cycle)},
        {QStringLiteral("hasSound"), drift::sequenceSounds(m_project, clip.sequenceId)},
        {QStringLiteral("soundOn"), !clip.suppressEmbeddedAudio},
    };
}

void AppController::setTemplateStretchMode(int trackIndex, int clipIndex, const QString &mode)
{
    const QVariantMap now = templateStretch(trackIndex, clipIndex);
    if (now.isEmpty() || now.value(QStringLiteral("mode")).toString() == mode)
        return;
    const drift::Project before = m_project.detachedCopy();
    drift::Clip &clip = m_project.tracks()[trackIndex].clips[clipIndex];
    const drift::TimeUs cycle = templateCycleUs(clip);
    if (mode == QLatin1String("hold")) {
        clip.holdAtUs = drift::templateExitUs(m_project.sequenceTracks(clip.sequenceId));
        clip.holdUs = qMax<drift::TimeUs>(0, clip.srcOut - cycle);
        clip.repeat = false;
    } else {
        clip.holdAtUs = -1;
        clip.holdUs = 0;
        clip.repeat = clip.srcOut > cycle + 1000;
    }
    const QString text = mode == QLatin1String("hold") ? tr("The template stays on screen before its exit")
                                                       : tr("The template repeats");
    pushProjectEdit(before, text);
    finishEdit(text);
}

void AppController::setTemplateHoldSeconds(int trackIndex, int clipIndex, double seconds)
{
    if (templateStretch(trackIndex, clipIndex).isEmpty())
        return;
    const drift::Project before = m_project.detachedCopy();
    drift::Clip &clip = m_project.tracks()[trackIndex].clips[clipIndex];
    const drift::TimeUs cycle = templateCycleUs(clip);
    if (!clip.held()) {
        clip.holdAtUs = drift::templateExitUs(m_project.sequenceTracks(clip.sequenceId));
        clip.repeat = false;
    }
    // Asking for a hold asks for the exit after it: a template cut short gets its end back.
    const double speed = clip.effectiveSpeed();
    const drift::TimeUs wanted = drift::secondsToUs(qBound(0.0, seconds, 3600.0) * speed);
    const drift::TimeUs length = drift::TimeUs(std::llround(double(cycle + wanted - clip.srcIn) / speed));
    clip.holdUs = qMax<drift::TimeUs>(0, clip.srcOut - cycle);
    const double end = drift::usToSeconds(clip.timelineStart + length);
    const TrimComputation computed = computeTrimRight(trackIndex, clipIndex, end, false);
    if (computed.changed)
        applyTrim(trackIndex, clipIndex, computed, 1);
    const QString text = tr("Time on screen updated");
    pushProjectEdit(before, text);
    finishEdit(text);
    if (computed.changed && computed.clip.timelineDuration + 1000 < length)
        setLastMessage(tr("The next clip is in the way: the template stays until it starts"),
                       QStringLiteral("warning"));
}

void AppController::setTemplateExitUs(int trackIndex, int clipIndex, drift::TimeUs exitUs)
{
    const drift::Project before = m_project.detachedCopy();
    drift::Clip &clip = m_project.tracks()[trackIndex].clips[clipIndex];
    const drift::TimeUs cycle = templateCycleUs(clip);
    const drift::TimeUs frame = drift::kUsPerSecond / qMax(1, m_project.fps());
    if (!clip.held())
        clip.holdUs = qMax<drift::TimeUs>(0, clip.srcOut - cycle);
    clip.repeat = false;
    clip.holdAtUs = qBound<drift::TimeUs>(1, exitUs, qMax<drift::TimeUs>(1, cycle - frame));
    pushProjectEdit(before, tr("Template exit updated"));
    finishEdit(tr("Template exit updated"));
}

void AppController::setTemplateExitAtPlayhead(int trackIndex, int clipIndex)
{
    if (templateStretch(trackIndex, clipIndex).isEmpty())
        return;
    const drift::Clip &clip = m_project.tracks().at(trackIndex).clips.at(clipIndex);
    if (!clip.containsTime(m_playheadUs)) {
        setLastMessage(tr("Put the playhead over the template first"), QStringLiteral("warning"));
        return;
    }
    setTemplateExitUs(trackIndex, clipIndex,
                      drift::nestedTimeUs(m_project, clip, clip.timelineToSourceUs(m_playheadUs)) + 1);
}

void AppController::setTemplateExitAutomatic(int trackIndex, int clipIndex)
{
    if (templateStretch(trackIndex, clipIndex).isEmpty())
        return;
    const drift::Clip &clip = m_project.tracks().at(trackIndex).clips.at(clipIndex);
    setTemplateExitUs(trackIndex, clipIndex, drift::templateExitUs(m_project.sequenceTracks(clip.sequenceId)));
}

void AppController::setTemplateSound(int trackIndex, int clipIndex, bool on)
{
    const QVariantMap now = templateStretch(trackIndex, clipIndex);
    if (now.isEmpty() || now.value(QStringLiteral("soundOn")).toBool() == on)
        return;
    const drift::Project before = m_project.detachedCopy();
    m_project.tracks()[trackIndex].clips[clipIndex].suppressEmbeddedAudio = !on;
    const QString text = on ? tr("Template sound on") : tr("Template sound off");
    pushProjectEdit(before, text);
    finishEdit(text);
}

void AppController::setTemplateSlotShown(const QString &compositeAssetId, const QString &slotId, bool on)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || sceneGenerator(*asset).isEmpty())
        return;
    const QString sequenceId = asset->sequenceId;
    const drift::Project before = m_project.detachedCopy();
    QList<drift::Track> *tracks = m_project.mutableSequenceTracks(sequenceId);
    if (!tracks)
        return;
    bool changed = false;
    for (drift::Track &track : *tracks) {
        for (drift::Clip &clip : track.clips) {
            // Every clip of the slot: a picture repeated on the beat goes away whole.
            if (clip.placeholderId.isEmpty() || clip.type == drift::ClipType::Text
                || clip.type == drift::ClipType::Subtitle || clip.disabled == !on
                || (!slotId.isEmpty() && clip.placeholderId != slotId))
                continue;
            clip.disabled = !on;
            changed = true;
        }
    }
    if (!changed)
        return;
    const QString text = on ? tr("Photo or video shown") : tr("Photo or video hidden");
    pushProjectEdit(before, text);
    finishEdit(text);
}

void AppController::retypeTemplateEchoes(const QString &textClipId, const QString &design)
{
    QList<drift::Track> *tracks = m_project.mutableSequenceTracks(sequenceOfClip(m_project, textClipId));
    const drift::Clip *source = findClipAnywhere(m_project, textClipId);
    if (!tracks || !source || design.trimmed().isEmpty())
        return;
    const QString text = source->textContent;
    const drift::TimeUs start = source->timelineStart;
    const drift::TimeUs end = start + source->timelineDuration;
    // Copies of this field (t900 and up, or on its spot, with the text it had): they say what it says now.
    QSet<QString> copies;
    for (const drift::Track &track : std::as_const(*tracks)) {
        for (const drift::Clip &clip : track.clips) {
            drift::Clip field = *source; // as it was: its design text
            field.textContent = design;
            if (isCopyOfField(clip, field, design))
                copies.insert(clip.id);
        }
    }
    bool onlyOne = true; // another editable text still says it: only the echoes on screen with this one are its own
    for (const drift::Track &track : std::as_const(*tracks)) {
        for (const drift::Clip &clip : track.clips)
            onlyOne = onlyOne && (clip.placeholderId.isEmpty() || copies.contains(clip.id) || clip.textContent != design);
    }
    for (drift::Track &track : *tracks) {
        for (drift::Clip &clip : track.clips) {
            if (copies.contains(clip.id)) {
                clip.textContent = text;
                fitEditedTemplateText(clip, design, keepMasksIn(m_project, clip.id), textReachIn(m_project, clip, design),
                                      twoLineRoom(m_project, clip));
                continue;
            }
            if (clip.type != drift::ClipType::Text || !clip.placeholderId.isEmpty() || clip.textContent != design)
                continue;
            if (!onlyOne && (clip.timelineStart >= end || clip.timelineStart + clip.timelineDuration <= start))
                continue;
            clip.textContent = text;
            fitEditedTemplateText(clip, design, keepMasksIn(m_project, clip.id), textReachIn(m_project, clip, design),
                                      twoLineRoom(m_project, clip));
        }
    }
}

bool AppController::setTemplateText(const QString &textClipId, const QString &text)
{
    // A title drawn letter by letter: the form's own path lays the new word out along its letters.
    if (textClipId.startsWith(QLatin1String("letters:"))) {
        if (setTemplateTexts({{textClipId, text}}) > 0)
            return true;
        // It already says so: not a failure (0.36, like a plain text since 0.34).
        const QString key = textClipId.mid(8);
        for (const LetterTitle &title : findLetterTitles(m_project.sequenceTracks(sequenceOfClip(m_project, key))))
            if (title.key == key)
                return title.text == text.simplified();
        return false;
    }
    drift::Clip *probe = findClipAnywhere(m_project, textClipId);
    if (!probe || probe->placeholderId.isEmpty())
        return false;
    if (probe->textContent == text)
        return true; // it already says so: nothing to undo, and not a failure (0.34)
    const drift::Project before = m_project.detachedCopy();
    drift::Clip *clip = findClipAnywhere(m_project, textClipId);
    const QString design = clip->textContent;
    clip->textContent = text;
    fitEditedTemplateText(*clip, design, keepMasksIn(m_project, clip->id), textReachIn(m_project, *clip, design),
                                  twoLineRoom(m_project, *clip));
    retypeTemplateEchoes(textClipId, design);
    pushProjectEdit(before, tr("Template text"));
    finishEdit(QString());
    return true;
}

bool AppController::setTemplateTextSize(const QString &textClipId, double pixelSize)
{
    // A title drawn letter by letter: every letter grows on its own centre and the letters move apart from the
    // line's middle, so the word grows as one (0.36: size did nothing on them and the call failed).
    if (textClipId.startsWith(QLatin1String("letters:"))) {
        const QString key = textClipId.mid(8);
        const QString sequenceId = sequenceOfClip(m_project, key);
        QList<drift::Track> *tracks = m_project.mutableSequenceTracks(sequenceId);
        if (!tracks)
            return false;
        LetterTitle found;
        for (const LetterTitle &title : findLetterTitles(*tracks))
            if (title.key == key)
                found = title;
        if (found.key.isEmpty() || found.px <= 0.0)
            return false;
        const double factor = qBound(8.0, pixelSize, 800.0) / found.px;
        if (qAbs(factor - 1.0) < 0.002)
            return true;
        const drift::Project before = m_project.detachedCopy();
        tracks = m_project.mutableSequenceTracks(sequenceId);
        QHash<QString, drift::Clip *> byId;
        for (drift::Track &track : *tracks)
            for (drift::Clip &clip : track.clips)
                byId.insert(clip.id, &clip);
        for (const LetterLine &line : std::as_const(found.lines)) {
            QPointF middle;
            for (const LetterCell &cell : line.cells)
                middle += cell.centre();
            middle /= double(qMax<qsizetype>(1, line.cells.size()));
            for (const LetterCell &cell : line.cells) {
                for (const LetterMember &member : cell.members) {
                    drift::Clip *clip = byId.value(member.clipId);
                    if (!clip)
                        continue;
                    resizeTextBox(*clip, factor, factor);
                    drift::scaleTextStyle(clip->textStyle, factor); // its animated size too
                    const QPointF move = (member.centre - middle) * (factor - 1.0);
                    if (clip->transformX.isEmpty())
                        clip->transformX.setKeyframe(0, 0.0);
                    if (clip->transformY.isEmpty())
                        clip->transformY.setKeyframe(0, 0.0);
                    mapKeys(clip->transformX, [move](drift::TimeUs, double v) { return v + move.x(); }, 1.0);
                    mapKeys(clip->transformY, [move](drift::TimeUs, double v) { return v + move.y(); }, 1.0);
                }
            }
        }
        pushProjectEdit(before, tr("Text size"));
        finishEdit(QString());
        return true;
    }
    const drift::Clip *probe = findClipAnywhere(m_project, textClipId);
    if (!probe || probe->type != drift::ClipType::Text || probe->textStyle.pixelSize <= 0.0)
        return false;
    const QString text = probe->textContent;
    const double oldSize = probe->textStyle.pixelSize;
    const double factor = qBound(8.0, pixelSize, 800.0) / oldSize;
    if (qAbs(factor - 1.0) < 0.002)
        return false;
    const drift::Project before = m_project.detachedCopy();
    const QString sequenceId = sequenceOfClip(m_project, textClipId);
    QList<drift::Track> *tracks = m_project.mutableSequenceTracks(sequenceId);
    if (!tracks)
        return false;
    for (drift::Track &track : *tracks) {
        for (drift::Clip &clip : track.clips) {
            if (clip.type != drift::ClipType::Text || clip.textContent != text
                || qAbs(clip.textStyle.pixelSize - oldSize) > 0.5)
                continue;
            resizeTextBox(clip, factor, factor);
            drift::scaleTextStyle(clip.textStyle, factor);
        }
    }
    pushProjectEdit(before, tr("Text size"));
    finishEdit(QString());
    return true;
}

// --- Templates of one's own ------------------------------------------------------------------

namespace {

bool isTextKind(drift::ClipType type)
{
    return type == drift::ClipType::Text || type == drift::ClipType::Subtitle;
}

bool isMediaSlotKind(drift::ClipType type)
{
    return type == drift::ClipType::Image || type == drift::ClipType::Video;
}

// "Mi reel de viaje" -> "mi-reel-de-viaje": the readable part of a user template's id.
QString slugFor(const QString &name)
{
    QString s = name.normalized(QString::NormalizationForm_D).toLower();
    QString out;
    for (const QChar c : s) {
        if (c.isLetterOrNumber() && c.unicode() < 128)
            out.append(c);
        else if ((c.isSpace() || c == QLatin1Char('-') || c == QLatin1Char('_')) && !out.endsWith(QLatin1Char('-')))
            out.append(QLatin1Char('-'));
    }
    while (out.endsWith(QLatin1Char('-')))
        out.chop(1);
    return out.left(40).isEmpty() ? QStringLiteral("plantilla") : out.left(40);
}

} // namespace

QVariantMap AppController::clipPlaceholderState(int trackIndex, int clipIndex) const
{
    // Slots are marked inside a composition: that is what a template is made of.
    if (m_project.activeSequenceId().isEmpty() || !isValidClipIndex(trackIndex, clipIndex))
        return {};
    const drift::Clip &clip = m_project.tracks().at(trackIndex).clips.at(clipIndex);
    const bool text = isTextKind(clip.type);
    if (!text && !isMediaSlotKind(clip.type) && clip.placeholderId.isEmpty())
        return {};
    return QVariantMap{
        {QStringLiteral("kind"), text ? QStringLiteral("text") : QStringLiteral("media")},
        {QStringLiteral("marked"), !clip.placeholderId.isEmpty()},
        {QStringLiteral("label"), clip.placeholderLabel},
    };
}

bool AppController::setClipPlaceholder(int trackIndex, int clipIndex, bool marked)
{
    if (clipPlaceholderState(trackIndex, clipIndex).isEmpty())
        return false;
    const drift::Project before = m_project.detachedCopy();
    drift::Clip &clip = m_project.tracks()[trackIndex].clips[clipIndex];
    if (marked == !clip.placeholderId.isEmpty())
        return false;
    if (!marked) {
        clip.placeholderId.clear();
        clip.placeholderLabel.clear();
        clip.placeholderEmpty = false;
    } else if (isTextKind(clip.type)) {
        clip.placeholderId = QStringLiteral("t") + QUuid::createUuid().toString(QUuid::Id128).left(8);
        const QString text = clip.textContent.simplified();
        clip.placeholderLabel = text.size() > 24 ? text.left(23) + QChar(0x2026) : text;
        if (clip.placeholderLabel.isEmpty())
            clip.placeholderLabel = tr("Text");
    } else {
        QSet<QString> slotIds;
        for (const drift::Track &track : m_project.tracks()) {
            for (const drift::Clip &other : track.clips) {
                if (!other.placeholderId.isEmpty() && !isTextKind(other.type))
                    slotIds.insert(other.placeholderId);
            }
        }
        clip.placeholderId = QStringLiteral("p") + QUuid::createUuid().toString(QUuid::Id128).left(8);
        clip.placeholderLabel = tr("Photo %1").arg(slotIds.size() + 1);
        clip.placeholderEmpty = false;
    }
    pushProjectEdit(before, marked ? tr("Make slot") : tr("Remove slot"));
    finishEdit(QString());
    return true;
}

QString AppController::clipAssetId(int trackIndex, int clipIndex) const
{
    return isValidClipIndex(trackIndex, clipIndex) ? m_project.tracks().at(trackIndex).clips.at(clipIndex).assetId
                                                   : QString();
}

void AppController::requestSaveTemplate(const QString &compositeAssetId)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || asset->kind != drift::MediaKind::Composite)
        return;
    emit saveTemplateRequested(compositeAssetId, asset->name);
}

QVariantMap AppController::compositeTemplateSummary(const QString &compositeAssetId) const
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || asset->kind != drift::MediaKind::Composite)
        return {};
    QSet<QString> slotIds;
    int texts = 0;
    for (const drift::Track &track : m_project.sequenceTracks(asset->sequenceId)) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.placeholderId.isEmpty())
                continue;
            if (isTextKind(clip.type))
                ++texts;
            else
                slotIds.insert(clip.placeholderId);
        }
    }
    return QVariantMap{
        {QStringLiteral("name"), asset->name},
        {QStringLiteral("slots"), int(slotIds.size())},
        {QStringLiteral("texts"), texts},
    };
}

QString AppController::saveCompositeAsTemplate(const QString &compositeAssetId, const QString &name,
                                               const QString &category)
{
    const drift::MediaAsset *composite = m_project.asset(compositeAssetId);
    if (!composite || composite->kind != drift::MediaKind::Composite) {
        setLastMessage(tr("Only a composition can be saved as a template"), QStringLiteral("warning"));
        return {};
    }
    const QString title = name.trimmed().isEmpty() ? composite->name : name.trimmed();
    const QString root = userSceneTemplatesDir();
    const QString id = QStringLiteral("mine-%1-%2").arg(slugFor(title),
                                                      QUuid::createUuid().toString(QUuid::Id128).left(6));
    const QString dir = QDir(root).filePath(id);
    if (root.isEmpty() || !QDir().mkpath(QDir(dir).filePath(QStringLiteral("media")))) {
        setLastMessage(tr("Could not create the template folder"), QStringLiteral("error"));
        return {};
    }

    // The composition's own timeline, with its pictures copied into the package (slots excepted:
    // whoever uses the template brings their own) and its paths made relative.
    drift::Project content;
    content.setResolution(m_project.width(), m_project.height());
    content.setFps(m_project.fps());
    content.tracks() = m_project.sequenceTracks(composite->sequenceId);
    QHash<QString, QString> copied; // asset id -> relative path
    QSet<QString> slotIds;
    int texts = 0;
    int fileNumber = 0;
    for (drift::Track &track : content.tracks()) {
        for (drift::Clip &clip : track.clips) {
            if (!clip.placeholderId.isEmpty()) {
                if (isTextKind(clip.type)) {
                    ++texts;
                    continue;
                }
                slotIds.insert(clip.placeholderId);
                clip.assetId.clear();
                clip.path.clear();
                clip.thumbnailPath.clear();
                clip.filmstripPath.clear();
                clip.faceTrackPath.clear();
                clip.poseTrackPath.clear();
                clip.depthPath.clear();
                clip.sourceFrame = QRectF(0, 0, 1, 1);
                continue;
            }
            if (clip.assetId.isEmpty())
                continue;
            const drift::MediaAsset *media = m_project.asset(clip.assetId);
            if (!media || media->path.isEmpty())
                continue;
            if (!copied.contains(media->id)) {
                const QString rel = QStringLiteral("media/%1-%2").arg(++fileNumber).arg(QFileInfo(media->path).fileName());
                if (!QFile::copy(media->path, QDir(dir).filePath(rel))) {
                    QDir(dir).removeRecursively();
                    setLastMessage(tr("Could not copy %1 into the template").arg(media->name), QStringLiteral("error"));
                    return {};
                }
                drift::MediaAsset packed = *media;
                packed.path = rel;
                packed.thumbnailPath.clear();
                packed.filmstripPath.clear();
                packed.folderId.clear();
                content.addAsset(packed);
                copied.insert(media->id, rel);
            }
            clip.path = copied.value(media->id);
            clip.thumbnailPath.clear();
            clip.filmstripPath.clear();
            clip.faceTrackPath.clear();
            clip.poseTrackPath.clear();
            clip.depthPath.clear();
        }
    }
    {
        QFile file(QDir(dir).filePath(QStringLiteral("project.json")));
        if (!file.open(QIODevice::WriteOnly) || file.write(QJsonDocument(content.toJson(false)).toJson()) <= 0) {
            QDir(dir).removeRecursively();
            setLastMessage(tr("Could not save the template"), QStringLiteral("error"));
            return {};
        }
    }

    // The card: the composition at the middle of its length, as the compositor draws it.
    const drift::TimeUs durationUs = m_project.sequenceDurationUs(composite->sequenceId);
    {
        const drift::Project view = m_project.sequenceView(composite->sequenceId);
        FrameCompositor compositor;
        compositor.setProject(&view);
        FrameCompositor::RenderOptions options;
        options.previewScale = qMin(1.0, 768.0 / qMax(1, qMax(view.width(), view.height())));
        QImage frame = GpuCompositor::isAvailable() ? compositor.compositeAt(durationUs / 2, options) : QImage();
        if (frame.isNull()) {
            frame = QImage(432, 768, QImage::Format_RGB32);
            frame.fill(QColor(0x2b, 0x2f, 0x3d));
        }
        frame.save(QDir(dir).filePath(QStringLiteral("thumbnail.png")));
    }

    const QString locale = QLocale().name().section(QLatin1Char('_'), 0, 0);
    QJsonObject names{{QStringLiteral("en"), title}};
    names.insert(locale.isEmpty() ? QStringLiteral("es") : locale, title);
    const QJsonObject manifest{
        {QStringLiteral("id"), id},
        {QStringLiteral("displayName"), title},
        {QStringLiteral("names"), names},
        {QStringLiteral("category"), category.trimmed().isEmpty() ? QStringLiteral("mine") : category.trimmed()},
        // Ahead of ours: a person's own templates are the first thing they look for.
        {QStringLiteral("order"), -1000},
        {QStringLiteral("width"), m_project.width()},
        {QStringLiteral("height"), m_project.height()},
        {QStringLiteral("durationSec"), drift::usToSeconds(durationUs)},
        {QStringLiteral("slots"), int(slotIds.size())},
        {QStringLiteral("texts"), texts},
        {QStringLiteral("origin"), QStringLiteral("user")},
        {QStringLiteral("createdAt"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate)},
    };
    QFile manifestFile(QDir(dir).filePath(QStringLiteral("template.json")));
    if (!manifestFile.open(QIODevice::WriteOnly) || manifestFile.write(QJsonDocument(manifest).toJson()) <= 0) {
        QDir(dir).removeRecursively();
        setLastMessage(tr("Could not save the template"), QStringLiteral("error"));
        return {};
    }
    manifestFile.close();
    reloadSceneTemplateCatalog();
    emit sceneTemplatesChanged();
    setLastMessage(slotIds.isEmpty()
                       ? tr("Saved in Templates › Scenes. It has no slots yet: open the composition and make "
                            "photos into slots with a right click.")
                       : tr("Saved in Templates › Scenes, with %n slot(s)", "", int(slotIds.size())),
                   slotIds.isEmpty() ? QStringLiteral("warning") : QStringLiteral("info"));
    return id;
}

bool AppController::deleteUserSceneTemplate(const QString &templateId)
{
    const SceneTemplateEntry *entry = sceneTemplateForId(templateId);
    const QString root = userSceneTemplatesDir();
    if (!entry || entry->origin != QLatin1String("user") || root.isEmpty()
        || !QDir::cleanPath(entry->packageDir).startsWith(QDir::cleanPath(root) + QLatin1Char('/'))) {
        return false;
    }
    if (!QDir(entry->packageDir).removeRecursively())
        return false;
    reloadSceneTemplateCatalog();
    emit sceneTemplatesChanged();
    setLastMessage(tr("Template deleted"), QStringLiteral("info"));
    return true;
}

int AppController::deleteSceneTemplates(const QStringList &templateIds)
{
    QStringList deleted;
    QStringList listedOnly; // on the account's My templates but not on this computer: only off the list
    for (const QString &id : templateIds) {
        if (id.isEmpty() || deleted.contains(id) || listedOnly.contains(id))
            continue;
        const SceneTemplateEntry *entry = sceneTemplateForId(id);
        if (!entry) {
            if (m_marketClient && m_marketClient->knowsTemplate(id))
                listedOnly.append(id);
            continue;
        }
        if (!sceneTemplateDeletable(*entry))
            continue;
        if (QDir(entry->packageDir).removeRecursively())
            deleted.append(id);
    }
    if (deleted.isEmpty() && listedOnly.isEmpty())
        return 0;
    if (!deleted.isEmpty())
        reloadSceneTemplateCatalog();
    deleted += listedOnly;
    if (m_marketClient)
        m_marketClient->forgetSceneTemplates(deleted);
    emit sceneTemplatesChanged();
    setLastMessage(tr("%n template(s) deleted", "", int(deleted.size())), QStringLiteral("info"));
    return int(deleted.size());
}

QStringList AppController::missingTemplateFonts(const QList<drift::Track> &tracks)
{
    QSet<QString> wanted;
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips) {
            if (isTextKind(clip.type) && !clip.textStyle.fontFamily.isEmpty())
                wanted.insert(clip.textStyle.fontFamily);
        }
    }
    const QStringList installed = QFontDatabase::families();
    QStringList missing;
    for (const QString &family : std::as_const(wanted)) {
        if (!installed.contains(family, Qt::CaseInsensitive))
            missing.append(family);
    }
    std::sort(missing.begin(), missing.end());
    return missing;
}

// --- Faster use (0.14.0): with my photos, change template, cuts to the beat, text form, brand ----

namespace {

// The tracks of a timeline wherever they live right now, writable. Null for an unknown id.
QList<drift::Track> *writableSequenceTracks(drift::Project &project, const QString &sequenceId)
{
    // A const lookup then a non-const walk compared addresses across a detach of the shared
    // sequence storage: they never matched on a copied project, so the first edit did nothing.
    return project.mutableSequenceTracks(sequenceId);
}

// A picture's or a video's size as it shows (rotation applied), without importing it.
QSize displayedSize(const QString &path)
{
    if (AssetLibrary::isImagePath(path)) {
        QImageReader reader(path);
        reader.setAutoTransform(true);
        QSize size = reader.size();
        if (reader.transformation() & QImageIOHandler::TransformationRotate90)
            size.transpose();
        return size;
    }
    const MediaInfo info = MediaProbe::probe(path);
    for (const StreamInfo &stream : info.streams) {
        if (stream.type != StreamInfo::Type::Video || stream.attachedPicture)
            continue;
        QSize size(stream.width, stream.height);
        if (stream.rotationDegrees == 90 || stream.rotationDegrees == 270)
            size.transpose();
        return size;
    }
    return {};
}

QVariantList sortedSuggestions(const QVariantList &templates, int count, const QString &shape,
                               const QString &projectShape, const QString &excludeId)
{
    QList<QPair<double, QVariantMap>> scored;
    for (const QVariant &value : templates) {
        QVariantMap t = value.toMap();
        if (t.value(QStringLiteral("id")).toString() == excludeId)
            continue;
        const QString tShape = drift::shapeOfSize(t.value(QStringLiteral("width")).toInt(),
                                                  t.value(QStringLiteral("height")).toInt());
        const double score = drift::sceneTemplateMatchScore(t.value(QStringLiteral("slots")).toInt(), tShape, count,
                                                            shape, projectShape);
        if (score < 0)
            continue;
        t.insert(QStringLiteral("score"), score);
        t.insert(QStringLiteral("shape"), tShape);
        scored.append({score, t});
    }
    std::stable_sort(scored.begin(), scored.end(),
                     [](const auto &a, const auto &b) { return a.first > b.first; });
    QVariantList out;
    for (int i = 0; i < scored.size() && i < 36; ++i)
        out.append(scored.at(i).second);
    return out;
}

const QLatin1String kBrandGroup("brandKit");

} // namespace

QString AppController::templateTextKindLabel(const QString &kind)
{
    if (kind == QLatin1String("business"))
        return tr("Business name");
    if (kind == QLatin1String("phone"))
        return tr("Phone");
    if (kind == QLatin1String("price"))
        return tr("Price");
    if (kind == QLatin1String("discount"))
        return tr("Discount");
    if (kind == QLatin1String("date"))
        return tr("Date");
    if (kind == QLatin1String("time"))
        return tr("Hours");
    if (kind == QLatin1String("web"))
        return tr("Website");
    if (kind == QLatin1String("email"))
        return tr("Email");
    if (kind == QLatin1String("handle"))
        return tr("Social media user");
    if (kind == QLatin1String("address"))
        return tr("Address");
    if (kind == QLatin1String("cta"))
        return tr("Call to action");
    if (kind == QLatin1String("title"))
        return tr("Title");
    if (kind == QLatin1String("subtitle"))
        return tr("Subtitle");
    return tr("Text");
}

// --- Use with my photos ---------------------------------------------------------------------

QVariantMap AppController::suggestSceneTemplatesForMedia(const QList<QUrl> &urls) const
{
    int vertical = 0;
    int horizontal = 0;
    int square = 0;
    int count = 0;
    for (const QUrl &url : urls) {
        const QString path = url.isLocalFile() ? url.toLocalFile() : url.toString();
        if (!AssetLibrary::isImagePath(path) && !AssetLibrary::isVideoPath(path))
            continue;
        ++count;
        const QSize size = displayedSize(path);
        const QString shape = drift::shapeOfSize(size.width(), size.height());
        vertical += shape == QLatin1String("vertical") ? 1 : 0;
        horizontal += shape == QLatin1String("horizontal") ? 1 : 0;
        square += shape == QLatin1String("square") ? 1 : 0;
    }
    bool timelineEmpty = true;
    for (const drift::Track &track : m_project.rootTracks())
        timelineEmpty = timelineEmpty && track.clips.isEmpty();
    const QString projectShape = timelineEmpty ? QString() : drift::shapeOfSize(m_project.width(), m_project.height());
    const QString shape = drift::majorityShape(vertical, horizontal, square);
    const QString bucket = drift::photoCountBucket(count);
    return QVariantMap{
        {QStringLiteral("count"), count},
        {QStringLiteral("shape"), shape},
        // What Stock is asked for: the shape the result will have (the project's, once it has one).
        {QStringLiteral("stockShape"), projectShape.isEmpty() ? shape : projectShape},
        {QStringLiteral("bucket"), bucket},
        {QStringLiteral("nextBucket"), drift::nextPhotoCountBucket(bucket)},
        {QStringLiteral("installed"), sortedSuggestions(sceneTemplates(), count, shape, projectShape, {})},
    };
}

QVariantMap AppController::suggestSceneTemplatesForSwap(const QString &compositeAssetId) const
{
    const QVariantMap info = sceneTemplateInfo(compositeAssetId);
    if (info.isEmpty())
        return {};
    const QVariantList slotList = info.value(QStringLiteral("slots")).toList();
    const int filled = int(slotList.size()) - info.value(QStringLiteral("emptySlots")).toInt();
    const int count = filled > 0 ? filled : int(slotList.size());
    const QString shape = drift::shapeOfSize(m_project.width(), m_project.height());
    const QString currentId = info.value(QStringLiteral("templateId")).toString();
    if (slotList.isEmpty()) {
        // No photos to carry (a liquid title, a VFX): templates like it, not the photo ones (0.32.3, window QA: a
        // title was offered "templates for your 0 photos"). Same category first, then shared tags, then the shape.
        const SceneTemplateEntry *current = sceneTemplateForId(currentId);
        QList<QPair<double, QVariantMap>> scored;
        for (const QVariant &value : sceneTemplates()) {
            QVariantMap t = value.toMap();
            if (t.value(QStringLiteral("id")).toString() == currentId || t.value(QStringLiteral("slots")).toInt() > 0)
                continue;
            double score = 0.0;
            if (current) {
                if (t.value(QStringLiteral("category")).toString() == current->category)
                    score += 100.0;
                // Every drawn effect carries "vfx" and "videos-base": shared by a title and a fireball, they made any
                // effect "like" a title (window QA). Only the telling tags count (the section, the pack).
                static const QSet<QString> generic{QStringLiteral("vfx"), QStringLiteral("videos-base")};
                for (const QString &tag : t.value(QStringLiteral("tags")).toStringList())
                    score += !generic.contains(tag) && current->tags.contains(tag) ? 10.0 : 0.0;
            }
            if (score <= 0.0)
                continue;
            const QString tShape = drift::shapeOfSize(t.value(QStringLiteral("width")).toInt(),
                                                      t.value(QStringLiteral("height")).toInt());
            score += tShape == shape ? 25.0 : 0.0;
            t.insert(QStringLiteral("score"), score);
            t.insert(QStringLiteral("shape"), tShape);
            scored.append({score, t});
        }
        std::stable_sort(scored.begin(), scored.end(), [](const auto &a, const auto &b) { return a.first > b.first; });
        QVariantList similar;
        for (int i = 0; i < scored.size() && i < 36; ++i)
            similar.append(scored.at(i).second);
        return QVariantMap{
            {QStringLiteral("count"), 0},
            {QStringLiteral("shape"), shape},
            {QStringLiteral("stockShape"), shape},
            {QStringLiteral("similar"), true},
            {QStringLiteral("currentId"), currentId},
            {QStringLiteral("installed"), similar},
        };
    }
    const QString bucket = drift::photoCountBucket(count);
    return QVariantMap{
        {QStringLiteral("count"), count},
        {QStringLiteral("shape"), shape},
        {QStringLiteral("stockShape"), shape},
        {QStringLiteral("bucket"), bucket},
        {QStringLiteral("nextBucket"), drift::nextPhotoCountBucket(bucket)},
        {QStringLiteral("currentId"), currentId},
        {QStringLiteral("installed"), sortedSuggestions(sceneTemplates(), count, shape, shape, currentId)},
    };
}

QString AppController::insertSceneTemplateWithMedia(const QString &templateId, const QList<QUrl> &urls)
{
    const QString compositeId = insertSceneTemplate(templateId);
    if (compositeId.isEmpty() || urls.isEmpty())
        return compositeId;
    const drift::Clip *composite = findClipAnywhere(m_project, compositeId);
    const QString assetId = composite ? composite->assetId : QString();
    const int slotCount = int(sceneTemplateInfo(assetId).value(QStringLiteral("slots")).toList().size());
    const int filled = fillTemplateSlotsFromUrls(assetId, QString(), urls);
    int media = 0;
    for (const QUrl &url : urls) {
        const QString path = url.isLocalFile() ? url.toLocalFile() : url.toString();
        media += AssetLibrary::isImagePath(path) || AssetLibrary::isVideoPath(path) ? 1 : 0;
    }
    if (media > filled && filled > 0) {
        setLastMessage(tr("Template added with %n of your photos. The rest did not fit: it has %1 slot(s).", "", filled)
                           .arg(slotCount),
                       QStringLiteral("info"));
    } else if (filled > 0) {
        setLastMessage(slotCount > filled
                           ? tr("Template added with your %n photo(s). Fill the other slots in the panel on the right.",
                                "", filled)
                           : tr("Template added with your %n photo(s)", "", filled),
                       QStringLiteral("info"));
    }
    return compositeId;
}

void AppController::useStockSceneTemplate(const QString &itemId, const QString &title, const QList<QUrl> &urls,
                                          const QString &swapAssetId)
{
    if (!m_marketClient)
        return;
    m_pendingTemplateId = m_marketClient->sceneTemplateIdForItem(itemId);
    m_pendingTemplateUrls = urls;
    m_pendingTemplateSwap = swapAssetId;
    m_marketClient->useSceneTemplate(itemId, title);
}

// --- Change template --------------------------------------------------------------------------

QString AppController::swapSceneTemplate(const QString &compositeAssetId, const QString &templateId)
{
    const drift::MediaAsset *oldAsset = m_project.asset(compositeAssetId);
    if (!oldAsset || sceneGenerator(*oldAsset).isEmpty())
        return {};
    if (!m_project.activeSequenceId().isEmpty()) {
        setLastMessage(tr("Templates are changed on the main timeline: close the composition first"),
                       QStringLiteral("warning"));
        return {};
    }
    if (!sceneTemplateForId(templateId)) {
        setLastMessage(tr("That template is not installed"), QStringLiteral("warning"));
        return {};
    }
    // The instance to replace: the selected one, else the first on the timeline.
    int t = -1;
    int c = -1;
    if (isValidClipIndex(m_selectedTrack, m_selectedClip)
        && m_project.tracks().at(m_selectedTrack).clips.at(m_selectedClip).assetId == compositeAssetId) {
        t = m_selectedTrack;
        c = m_selectedClip;
    }
    for (int i = 0; t < 0 && i < m_project.tracks().size(); ++i) {
        for (int j = 0; j < m_project.tracks().at(i).clips.size(); ++j) {
            if (m_project.tracks().at(i).clips.at(j).assetId == compositeAssetId) {
                t = i;
                c = j;
                break;
            }
        }
    }
    if (t < 0) {
        setLastMessage(tr("Put the template on the timeline first"), QStringLiteral("warning"));
        return {};
    }

    // What the user put in: pictures by slot number, and the texts they changed.
    const QVariantMap oldInfo = sceneTemplateInfo(compositeAssetId);
    QStringList pictures;
    for (const QVariant &value : oldInfo.value(QStringLiteral("slots")).toList()) {
        const QString assetId = value.toMap().value(QStringLiteral("assetId")).toString();
        if (!assetId.isEmpty())
            pictures.append(assetId);
    }
    const QVariantList oldTexts = oldInfo.value(QStringLiteral("texts")).toList();
    const QString oldFolderId = oldAsset->generator.value(QStringLiteral("binFolderId")).toString();

    setPlaying(false);
    const drift::Project before = m_project.detachedCopy();
    const drift::Clip oldClip = m_project.tracks().at(t).clips.at(c);
    const QString oldTrackId = m_project.tracks().at(t).id;
    {
        drift::Track &track = m_project.tracks()[t];
        track.clips.removeAt(c);
        for (int i = int(track.transitions.size()) - 1; i >= 0; --i) {
            if (track.transitions.at(i).fromClipId == oldClip.id || track.transitions.at(i).toClipId == oldClip.id)
                track.transitions.removeAt(i);
        }
    }
    const drift::TimeUs playhead = m_playheadUs;
    m_playheadUs = oldClip.timelineStart;
    const QString newClipId = placeSceneTemplate(templateId, false, false);
    m_playheadUs = playhead;
    if (newClipId.isEmpty()) {
        m_project = before;
        if (m_assetLibrary)
            m_assetLibrary->syncToProject();
        return {};
    }

    // The old one's timing and placement (0.32.3, window QA: a title trimmed to 2 s came back 5.6 s long): its trim
    // and length when the new template is long enough and no photo slot falls outside them, its flip and its
    // transform keys.
    if (drift::Clip *fresh = findClipAnywhere(m_project, newClipId)) {
        const drift::TimeUs natural = fresh->srcOut - fresh->srcIn;
        const drift::TimeUs length = oldClip.timelineDuration;
        const QVariantList slotRows = sceneTemplateInfo(fresh->assetId).value(QStringLiteral("slots")).toList();
        const auto fits = [&](drift::TimeUs in) {
            if (in < 0 || length <= 0 || in + length > natural)
                return false;
            for (const QVariant &value : slotRows) {
                const QVariantMap slot = value.toMap();
                const drift::TimeUs start = drift::secondsToUs(slot.value(QStringLiteral("startSec")).toDouble());
                const drift::TimeUs end =
                    start + drift::secondsToUs(slot.value(QStringLiteral("durationSec")).toDouble());
                if (start >= in + length || end <= in)
                    return false;
            }
            return true;
        };
        const bool plain = qFuzzyCompare(oldClip.speed, 1.0) && !oldClip.reverse;
        const drift::TimeUs in = !plain ? -1 : fits(oldClip.srcIn) ? oldClip.srcIn : fits(0) ? 0 : -1;
        if (in >= 0) {
            fresh->srcIn = in;
            fresh->srcOut = in + length;
            fresh->timelineDuration = length;
        } else if (plain && (oldClip.repeat || oldClip.held()) && length > natural) {
            // Stretched past the new one's end: the same length, filled the same way.
            fresh->srcOut = fresh->srcIn + length;
            fresh->timelineDuration = length;
            if (oldClip.held())
                fresh->holdAtUs = drift::templateExitUs(m_project.sequenceTracks(fresh->sequenceId));
            drift::settleTemplateStretch(*fresh, fresh->srcOut, m_project.sequenceDurationUs(fresh->sequenceId));
        }
        fresh->flipH = oldClip.flipH;
        fresh->flipV = oldClip.flipV;
        fresh->opacity = oldClip.opacity;
        fresh->transformX = oldClip.transformX;
        fresh->transformY = oldClip.transformY;
        fresh->transformW = oldClip.transformW;
        fresh->transformH = oldClip.transformH;
        fresh->rotation = oldClip.rotation;
        fresh->anchorX = oldClip.anchorX;
        fresh->anchorY = oldClip.anchorY;
        fresh->layer3d = oldClip.layer3d;
        fresh->rotationX = oldClip.rotationX;
        fresh->rotationY = oldClip.rotationY;
        fresh->positionZ = oldClip.positionZ;
        fresh->perspective = oldClip.perspective;
    }

    // Back on the old one's track when there is room there, so the stack keeps its order.
    int nt = -1;
    int nc = -1;
    drift::mcpdetail::findClipById(m_project, newClipId, &nt, &nc);
    const int ot = m_project.trackIndexById(oldTrackId);
    if (nt >= 0 && ot >= 0 && ot != nt) {
        const drift::Clip placed = m_project.tracks().at(nt).clips.at(nc);
        const drift::Track &target = m_project.tracks().at(ot);
        bool room = target.allowsClipType(placed.type) && !target.isAdjustment();
        for (const drift::Clip &other : target.clips)
            room = room && (other.timelineEnd() <= placed.timelineStart || other.timelineStart >= placed.timelineEnd());
        if (room) {
            m_project.tracks()[nt].clips.removeAt(nc);
            const bool emptied = m_project.tracks().at(nt).clips.isEmpty();
            drift::Track &dest = m_project.tracks()[ot];
            int at = 0;
            while (at < dest.clips.size() && dest.clips.at(at).timelineStart < placed.timelineStart)
                ++at;
            dest.clips.insert(at, placed);
            if (emptied)
                m_project.tracks().removeAt(nt);
        }
    }
    // Effect or mask lanes the user pinned to the old one follow the new one.
    m_project.forEachTrackList([&](QList<drift::Track> &tracks) {
        for (drift::Track &track : tracks) {
            for (drift::Clip &clip : track.clips) {
                if (clip.linkedClipId == oldClip.id)
                    clip.linkedClipId = newClipId;
            }
        }
    });

    // Refill: pictures in slot order, texts by what they are for (then by position).
    const drift::Clip *placedClip = findClipAnywhere(m_project, newClipId);
    const QString newAssetId = placedClip ? placedClip->assetId : QString();
    const QVariantMap newInfo = sceneTemplateInfo(newAssetId);
    const QVariantList newSlots = newInfo.value(QStringLiteral("slots")).toList();
    const int fills = int(qMin(pictures.size(), newSlots.size()));
    for (int i = 0; i < fills; ++i)
        fillTemplateSlotWithAsset(newSlots.at(i).toMap().value(QStringLiteral("clipId")).toString(), pictures.at(i),
                                  false);
    const QVariantList newTexts = newInfo.value(QStringLiteral("texts")).toList();
    QSet<int> taken;
    int carriedTexts = 0;
    for (int i = 0; i < oldTexts.size(); ++i) {
        const QVariantMap old = oldTexts.at(i).toMap();
        if (!old.value(QStringLiteral("edited")).toBool())
            continue;
        int pick = -1;
        for (int j = 0; j < newTexts.size() && pick < 0; ++j) {
            if (!taken.contains(j)
                && newTexts.at(j).toMap().value(QStringLiteral("kind")) == old.value(QStringLiteral("kind")))
                pick = j;
        }
        if (pick < 0 && i < newTexts.size() && !taken.contains(i))
            pick = i;
        if (pick < 0)
            continue;
        taken.insert(pick);
        if (drift::Clip *clip = findClipAnywhere(m_project, newTexts.at(pick).toMap().value(QStringLiteral("clipId")).toString())) {
            const QString design = clip->textContent;
            clip->textContent = old.value(QStringLiteral("text")).toString();
            fitEditedTemplateText(*clip, design, keepMasksIn(m_project, clip->id), textReachIn(m_project, *clip, design),
                                  twoLineRoom(m_project, *clip));
            ++carriedTexts;
        }
    }

    // The old composition goes when nothing shows it any more, with the stand-ins and music of its folder.
    bool used = false;
    m_project.forEachTrackList([&](const QList<drift::Track> &tracks) {
        for (const drift::Track &track : tracks) {
            for (const drift::Clip &clip : track.clips)
                used = used || clip.assetId == compositeAssetId;
        }
    });
    if (!used) {
        m_project.assets().remove(compositeAssetId);
        m_project.assetOrder().removeAll(compositeAssetId);
        pruneOrphanSequences();
        if (!oldFolderId.isEmpty()) {
            QSet<QString> inUse;
            m_project.forEachTrackList([&](const QList<drift::Track> &tracks) {
                for (const drift::Track &track : tracks) {
                    for (const drift::Clip &clip : track.clips)
                        inUse.insert(clip.assetId);
                }
            });
            bool folderEmpty = true;
            for (const QString &id : QStringList(m_project.assetOrder())) {
                const drift::MediaAsset *asset = m_project.asset(id);
                if (!asset || asset->folderId != oldFolderId)
                    continue;
                if (inUse.contains(id)) {
                    folderEmpty = false;
                    continue;
                }
                m_project.assets().remove(id);
                m_project.assetOrder().removeAll(id);
            }
            bool hasChildren = false;
            for (const drift::BinFolder &folder : m_project.binFolders())
                hasChildren = hasChildren || folder.parentId == oldFolderId;
            if (folderEmpty && !hasChildren) {
                m_project.binFolders().remove(oldFolderId);
                m_project.binFolderOrder().removeAll(oldFolderId);
            }
        }
    }
    if (m_assetLibrary)
        m_assetLibrary->syncToProject();
    pushProjectEdit(before, tr("Change template"));
    finishEdit(QString());
    selectClipById(newClipId);
    emit sequenceTabsChanged();
    const int lost = int(pictures.size()) - fills;
    // No "0 photos carried over" for a template without photos.
    QString message;
    if (fills > 0) {
        message = tr("Template changed: %n photo(s) carried over", "", fills);
        if (carriedTexts > 0)
            message += QStringLiteral(", ") + tr("%n text(s)", "", carriedTexts);
    } else if (carriedTexts > 0) {
        message = tr("Template changed: %n text(s) carried over", "", carriedTexts);
    } else {
        message = tr("Template changed");
    }
    if (lost > 0)
        message += QStringLiteral(". ") + tr("%n photo(s) did not fit in the new one", "", lost);
    setLastMessage(message, lost > 0 ? QStringLiteral("warning") : QStringLiteral("info"));
    return newClipId;
}

// --- Text form --------------------------------------------------------------------------------

int AppController::setTemplateTexts(const QVariantMap &textsByClipId)
{
    int changes = 0;
    // A title drawn letter by letter ("letters:<its first letter's clip>"): laid out again from the new word.
    struct Retitle
    {
        QString sequenceId;
        QString key;
        QString text;
    };
    QList<Retitle> retitles;
    for (auto it = textsByClipId.cbegin(); it != textsByClipId.cend(); ++it) {
        if (!it.key().startsWith(QLatin1String("letters:")))
            continue;
        const QString key = it.key().mid(8);
        const QString sequenceId = sequenceOfClip(m_project, key);
        if (sequenceId.isEmpty())
            continue;
        for (const LetterTitle &title : findLetterTitles(m_project.sequenceTracks(sequenceId))) {
            if (title.key == key && title.text != it.value().toString().simplified()
                && !it.value().toString().trimmed().isEmpty())
                retitles.append({sequenceId, key, it.value().toString()});
        }
    }
    changes += int(retitles.size());
    for (auto it = textsByClipId.cbegin(); it != textsByClipId.cend(); ++it) {
        const drift::Clip *clip = findClipAnywhere(m_project, it.key());
        changes += clip && !clip->placeholderId.isEmpty() && clip->textContent != it.value().toString() ? 1 : 0;
    }
    if (changes == 0)
        return 0;
    const drift::Project before = m_project.detachedCopy();
    for (const Retitle &r : std::as_const(retitles)) {
        QList<drift::Track> *tracks = m_project.mutableSequenceTracks(r.sequenceId);
        if (!tracks)
            continue;
        for (const LetterTitle &title : findLetterTitles(*tracks)) {
            if (title.key == r.key) {
                retitleLetters(*tracks, title, r.text, sequenceWidth(m_project, r.sequenceId));
                break;
            }
        }
    }
    for (auto it = textsByClipId.cbegin(); it != textsByClipId.cend(); ++it) {
        drift::Clip *clip = findClipAnywhere(m_project, it.key());
        if (clip && !clip->placeholderId.isEmpty() && clip->textContent != it.value().toString()) {
            const QString design = clip->textContent;
            clip->textContent = it.value().toString();
            fitEditedTemplateText(*clip, design, keepMasksIn(m_project, clip->id), textReachIn(m_project, *clip, design),
                                  twoLineRoom(m_project, *clip));
            retypeTemplateEchoes(it.key(), design);
        }
    }
    pushProjectEdit(before, tr("Template texts"));
    finishEdit(QString());
    setLastMessage(tr("%n text(s) changed", "", changes), QStringLiteral("info"));
    return changes;
}

// --- Cuts to the beat ---------------------------------------------------------------------------

void AppController::fitTemplateCutsToBeat(const QString &compositeAssetId)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || sceneGenerator(*asset).isEmpty() || m_templateBeatFitRunning)
        return;
    const QString sequenceId = asset->sequenceId;
    bool ownMusic = false;
    for (const drift::Track &track : m_project.sequenceTracks(sequenceId)) {
        if (track.type == drift::TrackType::Audio && !track.muted)
            ownMusic = ownMusic || !track.clips.isEmpty();
    }
    // Its own music when it has some; else whatever plays under it on the main timeline.
    drift::Project snap;
    drift::TimeUs startUs = 0;
    drift::TimeUs durUs = m_project.sequenceDurationUs(sequenceId);
    drift::TimeUs offsetUs = 0; // analysis time - offset = time inside the composition
    if (ownMusic) {
        snap = m_project.sequenceView(sequenceId);
    } else {
        const drift::Clip *instance = nullptr;
        for (const drift::Track &track : m_project.rootTracks()) {
            for (const drift::Clip &clip : track.clips) {
                if (!instance && clip.assetId == compositeAssetId)
                    instance = &clip;
            }
        }
        if (!instance) {
            setLastMessage(tr("The template has no music: change its music first"), QStringLiteral("warning"));
            return;
        }
        snap = m_project.sequenceView(QString());
        startUs = instance->timelineStart;
        durUs = instance->timelineDuration;
        offsetUs = instance->timelineStart - instance->srcIn;
    }
    if (durUs <= 0)
        return;
    m_templateBeatFitRunning = true;
    emit templateBeatFitChanged();
    setLastMessage(tr("Listening to the music to find its beat…"), QStringLiteral("info"));
    const quint64 generation = ++m_templateBeatFitGeneration;
    (void)QtConcurrent::run([this, snap, startUs, durUs, offsetUs, generation, compositeAssetId] {
        const AudioBeatAnalysis analysis =
            drift::mcpdetail::runBeatAnalysis(snap, startUs, durUs, drift::usToSeconds(startUs));
        QMetaObject::invokeMethod(
            this,
            [this, analysis, offsetUs, generation, compositeAssetId] {
                if (generation != m_templateBeatFitGeneration)
                    return;
                m_templateBeatFitRunning = false;
                emit templateBeatFitChanged();
                applyTemplateBeatFit(compositeAssetId, analysis, offsetUs);
            },
            Qt::QueuedConnection);
    });
}

void AppController::applyTemplateBeatFit(const QString &compositeAssetId, const AudioBeatAnalysis &analysis,
                                         drift::TimeUs offsetUs)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset)
        return;
    const QString sequenceId = asset->sequenceId;
    const drift::TimeUs lengthUs = m_project.sequenceDurationUs(sequenceId);
    QList<drift::TimeUs> beats;
    for (const double b : analysis.beats)
        beats.append(drift::secondsToUs(b) - offsetUs);
    if (beats.size() < 2) {
        // No steady tempo: the strong hits will do.
        for (const AudioOnset &onset : analysis.onsets) {
            if (onset.strength >= 0.35f)
                beats.append(drift::secondsToUs(onset.seconds) - offsetUs);
        }
        std::sort(beats.begin(), beats.end());
    }
    const bool steady = beats.size() < 2;
    if (steady)
        beats = drift::steadyBeatGrid(0, lengthUs); // silence: the 120 BPM the effect templates use

    QList<drift::Track> *tracks = writableSequenceTracks(m_project, sequenceId);
    if (!tracks)
        return;
    const drift::Project before = m_project.detachedCopy();
    tracks = writableSequenceTracks(m_project, sequenceId);
    const int moved = drift::retimeTemplateSlotsToBeats(
        *tracks, beats, drift::secondsToUs(0.4), [this](const QString &assetId) -> drift::TimeUs {
            const drift::MediaAsset *media = m_project.asset(assetId);
            return media ? media->durationUs : 0;
        });
    if (moved == 0) {
        setLastMessage(tr("The cuts already fall on the beat"), QStringLiteral("info"));
        return;
    }
    pushProjectEdit(before, tr("Fit cuts to the beat"));
    finishEdit(QString());
    setLastMessage(steady ? tr("No beat found in the music: %n cut(s) now follow a steady 120 BPM beat", "", moved)
                          : tr("%n cut(s) moved to the beat of the music", "", moved),
                   QStringLiteral("info"));
}

void AppController::replaceTemplateMusic(const QString &compositeAssetId, const QUrl &url, bool fitCuts)
{
    const QString path = url.isLocalFile() ? url.toLocalFile() : url.toString();
    if (!m_assetLibrary || !m_project.asset(compositeAssetId))
        return;
    if (!AssetLibrary::isAudioPath(path) && !AssetLibrary::isVideoPath(path)) {
        setLastMessage(tr("Choose a song or an audio file"), QStringLiteral("warning"));
        return;
    }
    const QStringList ids = m_assetLibrary->importLocalPaths({path});
    if (ids.isEmpty())
        return;
    const QString musicId = ids.first();
    const auto apply = [this, compositeAssetId, musicId, fitCuts] {
        if (setTemplateMusicAsset(compositeAssetId, musicId) && fitCuts)
            fitTemplateCutsToBeat(compositeAssetId);
    };
    if (!m_assetLibrary->isImportPending(musicId)) {
        apply();
        return;
    }
    auto connection = std::make_shared<QMetaObject::Connection>();
    *connection = connect(m_assetLibrary, &AssetLibrary::assetMetadataChanged, this,
                          [this, musicId, apply, connection](const QString &assetId) {
                              if (assetId != musicId || m_assetLibrary->isImportPending(assetId))
                                  return;
                              disconnect(*connection);
                              apply();
                          });
}

bool AppController::setTemplateMusicAsset(const QString &compositeAssetId, const QString &musicAssetId)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    const drift::MediaAsset *music = m_project.asset(musicAssetId);
    if (!asset || !music || music->durationUs <= 0 || !(music->kind == drift::MediaKind::Audio || music->hasAudio)) {
        setLastMessage(tr("That file has no sound to use as music"), QStringLiteral("warning"));
        return false;
    }
    const QString sequenceId = asset->sequenceId;
    const drift::TimeUs lengthUs = m_project.sequenceDurationUs(sequenceId);
    const drift::Project before = m_project.detachedCopy();
    QList<drift::Track> *tracks = writableSequenceTracks(m_project, sequenceId);
    if (!tracks || lengthUs <= 0)
        return false;
    music = m_project.asset(musicAssetId);

    int audioTrack = -1;
    for (int t = 0; t < tracks->size(); ++t) {
        drift::Track &track = (*tracks)[t];
        if (track.type != drift::TrackType::Audio)
            continue;
        if (audioTrack < 0)
            audioTrack = t;
        track.clips.clear();
        track.transitions.clear();
    }
    if (audioTrack < 0) {
        drift::Track track;
        track.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
        track.type = drift::TrackType::Audio;
        track.name = tr("Music");
        tracks->append(track);
        audioTrack = int(tracks->size()) - 1;
    }
    drift::Clip clip;
    clip.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    clip.type = drift::ClipType::Audio;
    clip.assetId = music->id;
    clip.path = music->path;
    clip.name = music->name;
    clip.timelineStart = 0;
    clip.timelineDuration = qMin(lengthUs, music->durationUs);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    clip.fadeOutUs = qMin<drift::TimeUs>(500'000, clip.timelineDuration / 4);
    (*tracks)[audioTrack].clips.append(clip);
    // The music plays instead of the videos' own sound, as when a template comes with music.
    for (drift::Track &track : *tracks) {
        for (drift::Clip &other : track.clips) {
            if (other.type == drift::ClipType::Video)
                other.suppressEmbeddedAudio = true;
        }
    }
    pushProjectEdit(before, tr("Template music"));
    finishEdit(QString());
    setLastMessage(tr("New music: %1").arg(music->name), QStringLiteral("info"));
    return true;
}

// --- My brand ---------------------------------------------------------------------------------

drift::BrandKit AppController::currentBrandKit() const
{
    QSettings settings;
    settings.beginGroup(kBrandGroup);
    drift::BrandKit kit;
    kit.logoPath = settings.value(QStringLiteral("logo")).toString();
    if (!kit.logoPath.isEmpty() && !QFileInfo::exists(kit.logoPath))
        kit.logoPath.clear();
    for (const QString &name : settings.value(QStringLiteral("colors")).toStringList()) {
        const QColor color(name);
        if (color.isValid())
            kit.colors.append(color);
    }
    kit.fontFamily = settings.value(QStringLiteral("font")).toString();
    return kit;
}

bool AppController::brandKitAutoApply() const
{
    QSettings settings;
    return settings.value(QStringLiteral("brandKit/autoApply"), true).toBool();
}

bool AppController::templateWantsBrand(const QString &category, const QStringList &tags,
                                       const QList<drift::Track> &tracks)
{
    if (category == QLatin1String("business") || tags.contains(QStringLiteral("logo"), Qt::CaseInsensitive)
        || tags.contains(QStringLiteral("brand"), Qt::CaseInsensitive))
        return true;
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips) {
            if (!clip.brandRole.isEmpty() || clip.placeholderLabel.contains(QLatin1String("logo"), Qt::CaseInsensitive))
                return true;
        }
    }
    return false;
}

QVariantMap AppController::brandKit() const
{
    const drift::BrandKit kit = currentBrandKit();
    QStringList colors;
    for (const QColor &color : kit.colors)
        colors.append(color.name(QColor::HexRgb));
    QSettings settings;
    settings.beginGroup(kBrandGroup);
    const QString name = settings.value(QStringLiteral("name")).toString();
    const QString tone = settings.value(QStringLiteral("tone")).toString();
    return QVariantMap{
        {QStringLiteral("name"), name},
        {QStringLiteral("tone"), tone},
        {QStringLiteral("logo"), kit.logoPath.isEmpty() ? QString() : QUrl::fromLocalFile(kit.logoPath).toString()},
        {QStringLiteral("logoPath"), kit.logoPath},
        {QStringLiteral("colors"), colors},
        {QStringLiteral("font"), kit.fontFamily},
        {QStringLiteral("autoApply"), brandKitAutoApply()},
        {QStringLiteral("empty"), kit.isEmpty()},
    };
}

namespace {
// The brands kept by name, as one JSON object: {"Name": {logo, colors, font, tone, autoApply}}.
QJsonObject savedBrands()
{
    return QJsonDocument::fromJson(QSettings().value(QStringLiteral("brandKit/saved")).toString().toUtf8()).object();
}

void saveBrands(const QJsonObject &brands)
{
    QSettings().setValue(QStringLiteral("brandKit/saved"),
                         QString::fromUtf8(QJsonDocument(brands).toJson(QJsonDocument::Compact)));
}

// Our copy of a logo goes only when no kept brand still shows it.
void dropBrandLogo(const QString &path, const QString &dir)
{
    if (path.isEmpty() || QDir::cleanPath(QFileInfo(path).absolutePath()) != QDir::cleanPath(dir))
        return;
    const QJsonObject brands = savedBrands();
    for (const QJsonValue &brand : brands) {
        if (brand.toObject().value(QStringLiteral("logo")).toString() == path)
            return;
    }
    QFile::remove(path);
}

QString brandDir()
{
    return QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("brand"));
}
} // namespace

QStringList AppController::brandKitNames() const
{
    return savedBrands().keys();
}

bool AppController::useBrandKit(const QString &name)
{
    const QJsonObject brands = savedBrands();
    if (!brands.contains(name))
        return false;
    const QJsonObject brand = brands.value(name).toObject();
    QSettings settings;
    settings.beginGroup(kBrandGroup);
    settings.setValue(QStringLiteral("name"), name);
    settings.setValue(QStringLiteral("logo"), brand.value(QStringLiteral("logo")).toString());
    settings.setValue(QStringLiteral("colors"), brand.value(QStringLiteral("colors")).toVariant().toStringList());
    settings.setValue(QStringLiteral("font"), brand.value(QStringLiteral("font")).toString());
    settings.setValue(QStringLiteral("tone"), brand.value(QStringLiteral("tone")).toString());
    settings.setValue(QStringLiteral("autoApply"), brand.value(QStringLiteral("autoApply")).toBool(true));
    settings.endGroup();
    emit brandKitChanged();
    return true;
}

bool AppController::removeBrandKit(const QString &name)
{
    QJsonObject brands = savedBrands();
    if (!brands.contains(name))
        return false;
    const QString logo = brands.take(name).toObject().value(QStringLiteral("logo")).toString();
    saveBrands(brands);
    QSettings settings;
    settings.beginGroup(kBrandGroup);
    if (settings.value(QStringLiteral("name")).toString() == name) {
        for (const char *key : {"name", "logo", "colors", "font", "tone"})
            settings.remove(QLatin1String(key));
    }
    settings.endGroup();
    dropBrandLogo(logo, brandDir());
    emit brandKitChanged();
    return true;
}

bool AppController::setBrandKit(const QVariantMap &values)
{
    QSettings settings;
    settings.beginGroup(kBrandGroup);
    const QString name = values.value(QStringLiteral("name")).toString().trimmed().left(60);
    const QString previous = settings.value(QStringLiteral("logo")).toString();
    // The logo is copied in, so the kit survives the original being moved or deleted.
    const QString logoUrl = values.value(QStringLiteral("logo")).toString();
    QString logo = logoUrl.startsWith(QLatin1String("file:")) ? QUrl(logoUrl).toLocalFile() : logoUrl;
    const QString dir = QDir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)).filePath(QStringLiteral("brand"));
    if (!logo.isEmpty() && QDir::cleanPath(QFileInfo(logo).absolutePath()) != QDir::cleanPath(dir)) {
        if (!AssetLibrary::isImagePath(logo) || QImageReader(logo).size().isEmpty()) {
            setLastMessage(tr("The logo has to be a picture (PNG, JPG, WebP…)"), QStringLiteral("warning"));
            return false;
        }
        QDir().mkpath(dir);
        const QString target = QDir(dir).filePath(
            QStringLiteral("logo-%1.%2").arg(QDateTime::currentMSecsSinceEpoch()).arg(QFileInfo(logo).suffix().toLower()));
        if (!QFile::copy(logo, target)) {
            setLastMessage(tr("Could not copy the logo"), QStringLiteral("error"));
            return false;
        }
        logo = target;
    }
    QStringList colors;
    for (const QVariant &value : values.value(QStringLiteral("colors")).toList()) {
        const QColor color(value.toString());
        if (color.isValid() && colors.size() < 4)
            colors.append(color.name(QColor::HexRgb));
    }
    settings.setValue(QStringLiteral("logo"), logo);
    settings.setValue(QStringLiteral("colors"), colors);
    const QString font = values.value(QStringLiteral("font")).toString().trimmed();
    const QString tone = values.value(QStringLiteral("tone")).toString().trimmed().left(500);
    const bool autoApply = values.value(QStringLiteral("autoApply"), true).toBool();
    settings.setValue(QStringLiteral("font"), font);
    settings.setValue(QStringLiteral("name"), name);
    settings.setValue(QStringLiteral("tone"), tone);
    settings.setValue(QStringLiteral("autoApply"), autoApply);
    settings.endGroup();
    QStringList dropped{previous};
    if (!name.isEmpty()) {
        QJsonObject brands = savedBrands();
        dropped.append(brands.value(name).toObject().value(QStringLiteral("logo")).toString());
        brands.insert(name, QJsonObject{{QStringLiteral("logo"), logo},
                                        {QStringLiteral("colors"), QJsonArray::fromStringList(colors)},
                                        {QStringLiteral("font"), font},
                                        {QStringLiteral("tone"), tone},
                                        {QStringLiteral("autoApply"), autoApply}});
        saveBrands(brands);
    }
    for (const QString &old : std::as_const(dropped)) {
        if (old != logo)
            dropBrandLogo(old, dir);
    }
    emit brandKitChanged();
    setLastMessage(tr("My brand saved"), QStringLiteral("info"));
    return true;
}

bool AppController::applyBrandKitToTemplate(const QString &compositeAssetId)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    const drift::BrandKit kit = currentBrandKit();
    if (!asset || sceneGenerator(*asset).isEmpty())
        return false;
    if (kit.isEmpty()) {
        setLastMessage(tr("Set up My brand first (Templates › My brand)"), QStringLiteral("warning"));
        return false;
    }
    const QString sequenceId = asset->sequenceId;
    const drift::Project before = m_project.detachedCopy();
    QList<drift::Track> *tracks = writableSequenceTracks(m_project, sequenceId);
    if (!tracks)
        return false;
    const drift::BrandApplyResult result = drift::applyBrandKit(*tracks, kit);
    const int logos = fillLogoSlots(sequenceId, result.logoSlots);
    if (result.recoloured + result.refonted + logos == 0) {
        setLastMessage(tr("This template has no logo slot or brand texts to change"), QStringLiteral("info"));
        return false;
    }
    if (m_assetLibrary)
        m_assetLibrary->syncToProject();
    pushProjectEdit(before, tr("Apply my brand"));
    finishEdit(QString());
    setLastMessage(tr("My brand applied"), QStringLiteral("info"));
    return true;
}

namespace {

// The template's timeline and those of the compositions inside it, each once.
QStringList templateSequenceIds(const drift::Project &project, const QString &sequenceId)
{
    QStringList ids{sequenceId};
    for (int i = 0; i < ids.size(); ++i) {
        if (!project.hasSequence(ids.at(i)))
            continue;
        for (const drift::Track &track : project.sequenceTracks(ids.at(i))) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.type != drift::ClipType::Composite)
                    continue;
                const drift::MediaAsset *inner = project.asset(clip.assetId);
                if (inner && !inner->sequenceId.isEmpty() && !ids.contains(inner->sequenceId))
                    ids.append(inner->sequenceId);
            }
        }
    }
    return ids;
}

} // namespace

QVariantList AppController::templateColours(const QString &compositeAssetId) const
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    if (!asset || sceneGenerator(*asset).isEmpty())
        return {};
    QList<const QList<drift::Track> *> lists;
    for (const QString &id : templateSequenceIds(m_project, asset->sequenceId)) {
        if (m_project.hasSequence(id))
            lists.append(&m_project.sequenceTracks(id));
    }
    QVariantList out;
    for (const drift::TemplateColour &colour : drift::templateColours(lists, 10)) {
        out.append(QVariantMap{{QStringLiteral("hex"), colour.color.name(QColor::HexRgb)},
                               {QStringLiteral("uses"), colour.uses}});
    }
    return out;
}

bool AppController::replaceTemplateColour(const QString &compositeAssetId, const QString &fromHex, const QString &toHex)
{
    const drift::MediaAsset *asset = m_project.asset(compositeAssetId);
    const QColor from(fromHex);
    const QColor to(toHex);
    if (!asset || sceneGenerator(*asset).isEmpty() || !from.isValid() || !to.isValid())
        return false;
    if (from.rgb() == to.rgb())
        return false;
    const QStringList ids = templateSequenceIds(m_project, asset->sequenceId);
    const drift::Project before = m_project.detachedCopy();
    QList<QList<drift::Track> *> lists;
    for (const QString &id : ids) {
        if (QList<drift::Track> *tracks = writableSequenceTracks(m_project, id))
            lists.append(tracks);
    }
    if (drift::replaceTemplateColour(lists, from, to) == 0)
        return false;
    pushProjectEdit(before, tr("Change a template colour"));
    finishEdit(QString());
    return true;
}

int AppController::fillLogoSlots(const QString &sequenceId, const QStringList &placeholderIds)
{
    const drift::BrandKit kit = currentBrandKit();
    if (placeholderIds.isEmpty() || kit.logoPath.isEmpty() || !m_assetLibrary)
        return 0;
    // One asset for the logo per project.
    QString logoId;
    for (const drift::MediaAsset &asset : m_project.assets()) {
        if (asset.kind == drift::MediaKind::Image && QFileInfo(asset.path) == QFileInfo(kit.logoPath))
            logoId = asset.id;
    }
    if (logoId.isEmpty()) {
        QImageReader reader(kit.logoPath);
        reader.setAutoTransform(true);
        QSize size = reader.size();
        if (reader.transformation() & QImageIOHandler::TransformationRotate90)
            size.transpose();
        if (size.isEmpty())
            return 0;
        drift::MediaAsset logo;
        logo.kind = drift::MediaKind::Image;
        logo.name = tr("My logo");
        logo.path = kit.logoPath;
        logo.thumbnailPath = kit.logoPath;
        logo.width = size.width();
        logo.height = size.height();
        logoId = m_assetLibrary->addGeneratedAsset(logo);
    }
    if (logoId.isEmpty())
        return 0;
    int filled = 0;
    for (const QString &placeholderId : placeholderIds) {
        QString clipId;
        for (const drift::Track &track : m_project.sequenceTracks(sequenceId)) {
            for (const drift::Clip &clip : track.clips) {
                if (clipId.isEmpty() && clip.placeholderId == placeholderId && !isTextKind(clip.type))
                    clipId = clip.id;
            }
        }
        if (!clipId.isEmpty() && fillTemplateSlotWithAsset(clipId, logoId, false, true))
            ++filled;
    }
    return filled;
}

// --- Mi cuenta › Stock downloads: keep it, or put it in the edit -------------------------------

namespace {

// The slug a Stock package names its ids after ("flip:effect:Luz-del-sol 05" -> luz_del_sol_05),
// as tools/effects_trends and tools/transitions_stock write them.
QString stockPackageSlug(const QString &itemId)
{
    const QString last = itemId.section(QLatin1Char(':'), -1).toLower();
    QString out;
    bool gap = false;
    for (const QChar ch : last) {
        const bool keep = (ch >= QLatin1Char('a') && ch <= QLatin1Char('z'))
                          || (ch >= QLatin1Char('0') && ch <= QLatin1Char('9'));
        if (!keep) {
            gap = true;
            continue;
        }
        if (gap && !out.isEmpty())
            out.append(QLatin1Char('_'));
        gap = false;
        out.append(ch);
    }
    return out;
}

// Takes video effects: a picture clip, or an effects adjustment layer.
bool clipTakesVideoEffects(const drift::Clip &clip)
{
    if (clip.type == drift::ClipType::Adjustment)
        return clip.adjustmentKind == drift::AdjustmentKind::VideoEffects;
    return clip.type != drift::ClipType::Audio && clip.type != drift::ClipType::Subtitle;
}

// How a clip is called in a message: a text by its first line.
QString clipDisplayName(const drift::Clip &clip)
{
    if (clip.type == drift::ClipType::Text) {
        const QString line = clip.textContent.section(QLatin1Char('\n'), 0, 0).trimmed().left(30);
        if (!line.isEmpty())
            return line;
    }
    return clip.name;
}

} // namespace

QVariantMap AppController::stockHistoryEntry(const QString &itemId) const
{
    if (!m_marketClient)
        return {};
    // A download finished in this run knows best (the history may be older, or not kept).
    const QVariantMap job = m_marketClient->downloadInfo(itemId);
    if (job.value(QStringLiteral("status")).toString() == QLatin1String("done")
        && !job.value(QStringLiteral("filePath")).toString().isEmpty()) {
        return QVariantMap{{QStringLiteral("itemId"), itemId},
                           {QStringLiteral("filePath"), job.value(QStringLiteral("filePath"))},
                           {QStringLiteral("installedId"), job.value(QStringLiteral("installedId"))},
                           {QStringLiteral("delivery"), job.value(QStringLiteral("delivery"))}};
    }
    for (const QVariant &row : m_marketClient->downloadHistory()) {
        const QVariantMap entry = row.toMap();
        if (entry.value(QStringLiteral("itemId")).toString() == itemId)
            return entry;
    }
    return {};
}

QString AppController::stockLibraryDelivery(const QVariantMap &item) const
{
    const QString own = item.value(QStringLiteral("delivery")).toString();
    if (!own.isEmpty())
        return own;
    const QString itemId = item.value(QStringLiteral("id")).toString();
    const QString kept = stockHistoryEntry(itemId).value(QStringLiteral("delivery")).toString();
    if (!kept.isEmpty())
        return kept;
    // "flip:<type>:<id>": our own packs say their type in the id.
    const QStringList parts = itemId.split(QLatin1Char(':'));
    if (parts.size() == 3 && parts.first() == QLatin1String("flip")) {
        static const QHash<QString, QString> byType{
            {QStringLiteral("template"), QStringLiteral("scene-template")},
            {QStringLiteral("lut"), QStringLiteral("lut")},
            {QStringLiteral("look"), QStringLiteral("effect-preset")},
            {QStringLiteral("text-style"), QStringLiteral("text-style")},
            {QStringLiteral("text-animation"), QStringLiteral("text-animation")},
            {QStringLiteral("transition"), QStringLiteral("transition")},
            {QStringLiteral("effect"), QStringLiteral("effect")},
            {QStringLiteral("shape"), QStringLiteral("shape")},
        };
        return byType.value(parts.at(1), QStringLiteral("media"));
    }
    return m_marketClient ? m_marketClient->deliveryForItem(item) : QStringLiteral("media");
}

QString AppController::installedStockId(const QString &delivery, const QString &itemId,
                                        const QVariantMap &local) const
{
    const QString keptId = local.value(QStringLiteral("installedId")).toString();
    const QString filePath = local.value(QStringLiteral("filePath")).toString();
    if (delivery == QLatin1String("effect")) {
        const QString id = QStringLiteral("stockfx_") + stockPackageSlug(itemId);
        return effectDefForId(id) ? id : QString();
    }
    if (delivery == QLatin1String("transition")) {
        const QString id = QStringLiteral("stock.") + stockPackageSlug(itemId);
        return transitionDefForId(id) ? id : QString();
    }
    if (delivery == QLatin1String("text-style")) {
        const QString byStock = stockTextPresetId(itemId);
        if (!byStock.isEmpty())
            return byStock;
        return !keptId.isEmpty() && drift::TextPresetStore::instance().presetForId(keptId).has_value() ? keptId
                                                                                                      : QString();
    }
    if (delivery == QLatin1String("effect-preset")) {
        return !keptId.isEmpty() && drift::EffectStackStore::instance().presetForId(keptId).has_value() ? keptId
                                                                                                        : QString();
    }
    if (delivery == QLatin1String("text-animation")) {
        return !keptId.isEmpty() && drift::TextAnimationPresetCatalog::instance().presetForId(keptId).has_value()
                   ? keptId
                   : QString();
    }
    if (delivery == QLatin1String("shape"))
        return !keptId.isEmpty() && QFileInfo::exists(filePath) ? keptId : QString();
    if (delivery == QLatin1String("lut"))
        return !filePath.isEmpty() && QFileInfo::exists(filePath) ? filePath : QString();
    return {};
}

void AppController::useStockLibraryItem(const QVariantMap &item, const QString &mode)
{
    if (!m_marketClient)
        return;
    const QString itemId = item.value(QStringLiteral("id")).toString();
    if (itemId.isEmpty())
        return;
    const QString title = item.value(QStringLiteral("title")).toString().trimmed();
    const QString name = title.isEmpty() ? tr("Stock item") : title;
    const QString delivery = stockLibraryDelivery(item);
    const bool place = mode == QLatin1String("place");

    if (delivery == QLatin1String("scene-template")) {
        // "Use" in Stock › Templates: downloaded first when needed, then at the playhead.
        if (place) {
            m_marketClient->useSceneTemplate(itemId, title);
            return;
        }
        if (m_marketClient->sceneTemplateInstalled(itemId)) {
            setLastMessage(tr("“%1” is already in Templates.").arg(name), QStringLiteral("info"));
            return;
        }
        m_marketClient->download(itemId, QString(), QUrl(), title, QStringLiteral("template"));
        return;
    }

    const QVariantMap local = stockHistoryEntry(itemId);
    const QString filePath = local.value(QStringLiteral("filePath")).toString();
    if (delivery == QLatin1String("media")) {
        // Still on this computer: back into Media without downloading it again (the bin keeps one
        // asset per file).
        if (m_assetLibrary && !filePath.isEmpty() && QFileInfo::exists(filePath)) {
            const QStringList ids = m_assetLibrary->importLocalPaths({filePath});
            if (!ids.isEmpty()) {
                if (place)
                    placeStockItem(itemId, delivery, name, QString(), filePath, ids.first());
                else
                    setLastMessage(tr("“%1” is in Media.").arg(name), QStringLiteral("success"));
                return;
            }
        }
    } else {
        const QString installedId = installedStockId(delivery, itemId, local);
        if (!installedId.isEmpty()) {
            if (place) {
                placeStockItem(itemId, delivery, name, installedId, filePath, QString());
            } else {
                setLastMessage(tr("“%1” is already installed. Find it in its panel.").arg(name),
                               QStringLiteral("info"));
            }
            return;
        }
    }

    if (place)
        m_pendingStockPlace.insert(itemId, name);
    else
        m_pendingStockPlace.remove(itemId);
    const QString kind = item.value(QStringLiteral("media_kind"), item.value(QStringLiteral("type"))).toString();
    m_marketClient->download(itemId, QString(), QUrl(), title, kind);
}

void AppController::placeStockItem(const QString &itemId, const QString &delivery, const QString &name,
                                   const QString &installedId, const QString &filePath, const QString &assetId)
{
    const QList<drift::Track> &tracks = m_project.tracks();
    const bool hasSelection = m_selectedTrack >= 0 && m_selectedTrack < tracks.size() && m_selectedClip >= 0
                              && m_selectedClip < tracks.at(m_selectedTrack).clips.size();
    const drift::Clip *selected = hasSelection ? &tracks.at(m_selectedTrack).clips.at(m_selectedClip) : nullptr;
    const bool pictureSelected = selected && clipTakesVideoEffects(*selected) && !isTrackLocked(m_selectedTrack);
    const bool textSelected = selected && selected->type == drift::ClipType::Text && !isTrackLocked(m_selectedTrack);
    const QString selectedName = selected ? clipDisplayName(*selected) : QString();

    if (delivery == QLatin1String("media")) {
        if (!m_assetLibrary || assetId.isEmpty()) {
            setLastMessage(tr("Could not add “%1” to the timeline.").arg(name), QStringLiteral("error"));
            return;
        }
        {
            // Placing needs the probed duration (a first import still holds a placeholder one).
            QEventLoop loop;
            QTimer timeout;
            timeout.setSingleShot(true);
            timeout.start(15000);
            connect(&timeout, &QTimer::timeout, &loop, &QEventLoop::quit);
            connect(m_assetLibrary, &AssetLibrary::assetMetadataChanged, &loop, &QEventLoop::quit);
            while (timeout.isActive() && m_assetLibrary->isImportPending(assetId))
                loop.exec();
        }
        const int index = m_assetLibrary->indexOfId(assetId);
        if (index < 0) {
            setLastMessage(tr("Could not add “%1” to the timeline.").arg(name), QStringLiteral("error"));
            return;
        }
        // Music and sounds land on an audio track, pictures on a video one: each by its kind.
        addClipFromAsset(index);
        setLastMessage(tr("“%1” was added to the timeline at the playhead.").arg(name), QStringLiteral("success"));
        return;
    }

    if (delivery == QLatin1String("effect")) {
        const QString effectId = installedId.isEmpty() ? QStringLiteral("stockfx_") + stockPackageSlug(itemId)
                                                       : installedId;
        if (!effectDefForId(effectId)) {
            setLastMessage(tr("“%1” is in Effects › Trending.").arg(name), QStringLiteral("info"));
            return;
        }
        if (pictureSelected) {
            addEffect(m_selectedTrack, m_selectedClip, effectId);
            setLastMessage(tr("“%1” is on “%2”.").arg(name, selectedName), QStringLiteral("success"));
        } else {
            addAdjustmentClipWithEffect(effectId, -1, -1.0);
            setLastMessage(tr("“%1” is on an adjustment layer: it changes everything below it.").arg(name),
                           QStringLiteral("success"));
        }
        return;
    }

    if (delivery == QLatin1String("effect-preset")) {
        const std::optional<drift::EffectStackPreset> preset =
            installedId.isEmpty() ? std::optional<drift::EffectStackPreset>()
                                  : drift::EffectStackStore::instance().presetForId(installedId);
        if (!preset) {
            setLastMessage(tr("“%1” is in My presets.").arg(name), QStringLiteral("info"));
            return;
        }
        // A voice (audio effects only) goes on a clip with sound; an adjustment layer has none.
        const bool voice = preset->effects.isEmpty() && !preset->audioEffects.isEmpty();
        if (voice) {
            if (!selected) {
                setLastMessage(tr("“%1” is in My presets. Select a clip with sound to change its voice.").arg(name),
                               QStringLiteral("info"));
                return;
            }
            applyEffectPreset(m_selectedTrack, m_selectedClip, installedId);
            setLastMessage(tr("“%1” is on “%2”.").arg(name, selectedName), QStringLiteral("success"));
            return;
        }
        if (pictureSelected) {
            applyEffectPreset(m_selectedTrack, m_selectedClip, installedId);
            setLastMessage(tr("Look “%1” is on “%2” and saved in My presets.").arg(name, selectedName),
                           QStringLiteral("success"));
            return;
        }
        m_mcpController->beginBatch();
        addAdjustmentClipWithEffect(QString(), -1, -1.0);
        if (m_selectedTrack >= 0 && m_selectedClip >= 0)
            applyEffectPreset(m_selectedTrack, m_selectedClip, installedId);
        m_mcpController->endBatch(tr("Add adjustment layer"), true);
        setLastMessage(tr("Look “%1” is on an adjustment layer and saved in My presets.").arg(name),
                       QStringLiteral("success"));
        return;
    }

    if (delivery == QLatin1String("lut")) {
        // A LUT's id in its panel is "user:<file>", not a path: the file is what the clip points at.
        const QString lutPath = QFileInfo::exists(installedId) ? installedId : filePath;
        if (lutPath.isEmpty() || !QFileInfo::exists(lutPath)) {
            setLastMessage(tr("“%1” is in Filters.").arg(name), QStringLiteral("info"));
            return;
        }
        // As Filters and Adjust › LUT do: the clip's color.lut effect, pointed at the file.
        const auto lutIndex = [this] {
            const QVariantList effects = selectedClipEffects();
            for (int i = int(effects.size()) - 1; i >= 0; --i) {
                if (effects.at(i).toMap().value(QStringLiteral("catalogId")).toString() == QLatin1String("color.lut"))
                    return i;
            }
            return -1;
        };
        m_mcpController->beginBatch();
        if (pictureSelected) {
            if (lutIndex() < 0)
                addEffect(m_selectedTrack, m_selectedClip, QStringLiteral("color.lut"));
        } else {
            addAdjustmentClipWithEffect(QStringLiteral("color.lut"), -1, -1.0);
        }
        const int index = lutIndex();
        if (index >= 0) {
            setEffectStringParam(m_selectedTrack, m_selectedClip, index, QStringLiteral("lut"),
                                 QUrl::fromLocalFile(lutPath));
        }
        m_mcpController->endBatch(tr("Apply LUT"), true);
        if (index < 0) {
            setLastMessage(tr("“%1” is in Filters.").arg(name), QStringLiteral("info"));
            return;
        }
        setLastMessage(pictureSelected
                           ? tr("Filter “%1” is on “%2”.").arg(name, selectedName)
                           : tr("Filter “%1” is on an adjustment layer: it changes everything below it.").arg(name),
                       QStringLiteral("success"));
        return;
    }

    if (delivery == QLatin1String("transition")) {
        const QString kind = installedId.isEmpty() ? QStringLiteral("stock.") + stockPackageSlug(itemId) : installedId;
        if (!transitionDefForId(kind)) {
            setLastMessage(tr("“%1” is in Transitions.").arg(name), QStringLiteral("info"));
            return;
        }
        // On the best cut, as the Transitions panel puts it (applyTransitionToBestCut says so when there is none).
        if (!applyTransitionToBestCut(kind, 0.5))
            return;
        const QList<drift::Track> &placedTracks = m_project.tracks();
        const QString leftName = m_selectedTransitionTrack >= 0 && m_selectedTransitionTrack < placedTracks.size()
                && m_selectedTransitionLeftClip >= 0
                && m_selectedTransitionLeftClip < placedTracks.at(m_selectedTransitionTrack).clips.size()
            ? clipDisplayName(placedTracks.at(m_selectedTransitionTrack).clips.at(m_selectedTransitionLeftClip))
            : QString();
        if (!leftName.isEmpty())
            setLastMessage(tr("Transition “%1” is on the cut after “%2”.").arg(name, leftName), QStringLiteral("success"));
        return;
    }

    if (delivery == QLatin1String("shape")) {
        if (installedId.isEmpty()) {
            setLastMessage(tr("“%1” is in Shapes.").arg(name), QStringLiteral("info"));
            return;
        }
        addShapeClipAt(installedId, -1, -1.0);
        setLastMessage(tr("Shape “%1” was added at the playhead.").arg(name), QStringLiteral("success"));
        return;
    }

    if (delivery == QLatin1String("text-style")) {
        const QString presetId = installedId.isEmpty() ? stockTextPresetId(itemId) : installedId;
        if (presetId.isEmpty()) {
            setLastMessage(tr("“%1” is in Titles › Trending.").arg(name), QStringLiteral("info"));
            return;
        }
        if (textSelected) {
            applyTextPreset(m_selectedTrack, m_selectedClip, presetId);
            setLastMessage(tr("Style “%1” is on the text “%2”.").arg(name, selectedName), QStringLiteral("success"));
        } else {
            addTextClip(QString(), -1.0, presetId);
            setLastMessage(tr("A text with the style “%1” was added at the playhead.").arg(name),
                           QStringLiteral("success"));
        }
        return;
    }

    if (delivery == QLatin1String("text-animation")) {
        const std::optional<drift::TextAnimationPreset> preset =
            installedId.isEmpty() ? std::optional<drift::TextAnimationPreset>()
                                  : drift::TextAnimationPresetCatalog::instance().presetForId(installedId);
        if (!preset) {
            setLastMessage(tr("“%1” is in Text › Animation.").arg(name), QStringLiteral("info"));
            return;
        }
        // An entrance when it is one, else the first slot it is made for.
        QString slot = QStringLiteral("in");
        if (!preset->slotKinds.isEmpty() && !preset->slotKinds.contains(drift::textAnimSlotKindFromString(slot)))
            slot = drift::textAnimSlotKindToString(preset->slotKinds.first());
        const QVariantMap patch{{QStringLiteral("preset"), installedId}};
        if (textSelected) {
            setTextAnimationSlot(m_selectedTrack, m_selectedClip, slot, patch);
            setLastMessage(tr("Animation “%1” is on the text “%2”.").arg(name, selectedName), QStringLiteral("success"));
            return;
        }
        m_mcpController->beginBatch();
        addTextClip(QString(), -1.0);
        if (m_selectedTrack >= 0 && m_selectedClip >= 0)
            setTextAnimationSlot(m_selectedTrack, m_selectedClip, slot, patch);
        m_mcpController->endBatch(tr("Add text"), true);
        setLastMessage(tr("A text with the animation “%1” was added at the playhead.").arg(name),
                       QStringLiteral("success"));
        return;
    }

    setLastMessage(tr("“%1” needs a newer Flip Studio.").arg(name), QStringLiteral("warning"));
}
