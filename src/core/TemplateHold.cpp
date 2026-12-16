#include "core/TemplateHold.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QSet>

#include <algorithm>
#include <cmath>

namespace drift {

namespace {

constexpr TimeUs kFrameUs = 33'333;

using Span = QPair<TimeUs, TimeUs>;

bool sameKeyValue(const QJsonObject &a, const QJsonObject &b)
{
    static const QSet<QString> notValue{QStringLiteral("timeUs"), QStringLiteral("inDx"),   QStringLiteral("inDy"),
                                        QStringLiteral("outDx"),  QStringLiteral("outDy"),  QStringLiteral("interp"),
                                        QStringLiteral("hold"),   QStringLiteral("ease"),
                                        QStringLiteral("interpolation")};
    for (const QJsonObject &side : {a, b}) {
        for (auto it = side.constBegin(); it != side.constEnd(); ++it) {
            if (!notValue.contains(it.key()) && a.value(it.key()) != b.value(it.key()))
                return false;
        }
    }
    return true;
}

// Every keyframe track of the clip, whatever property it belongs to: the saved form names them all alike.
void collectMotion(const QJsonValue &value, QList<Span> &out)
{
    if (value.isArray()) {
        const QJsonArray items = value.toArray();
        for (const QJsonValue &item : items)
            collectMotion(item, out);
        return;
    }
    if (!value.isObject())
        return;
    const QJsonObject object = value.toObject();
    for (auto it = object.constBegin(); it != object.constEnd(); ++it) {
        if (it.key() == QLatin1String("keyframes") && it.value().isArray()) {
            const QJsonArray keys = it.value().toArray();
            for (int i = 1; i < keys.size(); ++i) {
                const QJsonObject a = keys.at(i - 1).toObject();
                const QJsonObject b = keys.at(i).toObject();
                if (a.contains(QStringLiteral("timeUs")) && b.contains(QStringLiteral("timeUs")) && !sameKeyValue(a, b))
                    out.append({TimeUs(a.value(QStringLiteral("timeUs")).toDouble()),
                                TimeUs(b.value(QStringLiteral("timeUs")).toDouble())});
            }
        }
        collectMotion(it.value(), out);
    }
}

// How long the clip's entrance or exit lasts: its body animation, its text animation or its fade, the longest.
TimeUs edgeAnimationUs(const QJsonObject &clip, bool in)
{
    TimeUs out = TimeUs(clip.value(in ? QStringLiteral("fadeInUs") : QStringLiteral("fadeOutUs")).toDouble());
    const QJsonObject body = clip.value(in ? QStringLiteral("animIn") : QStringLiteral("animOut")).toObject();
    const QString kind = body.value(QStringLiteral("kind")).toString();
    if (!kind.isEmpty() && kind != QLatin1String("none"))
        out = qMax(out, TimeUs(body.value(QStringLiteral("durationUs")).toDouble(500'000)));
    const QJsonObject slot = clip.value(QStringLiteral("textStyle")).toObject().value(QStringLiteral("animation"))
                                 .toObject().value(in ? QStringLiteral("in") : QStringLiteral("out")).toObject();
    if (!slot.isEmpty()) {
        const double seconds = slot.value(QStringLiteral("params")).toObject().value(QStringLiteral("duration"))
                                   .toObject().value(QStringLiteral("value")).toDouble(0.6);
        out = qMax(out, qMax(TimeUs(slot.value(QStringLiteral("durationUs")).toDouble()), secondsToUs(seconds))
                            + TimeUs(slot.value(QStringLiteral("delayUs")).toDouble()));
    }
    return out;
}

struct Layer
{
    const Clip *clip;
    bool upAt(TimeUs us) const
    {
        const TimeUs t = us - clip->timelineStart;
        const auto gone = [t](const KeyframeTrack<double> &track) {
            return !track.isEmpty() && qAbs(track.evaluateAt(t)) < 1e-6;
        };
        return clip->containsTime(us) && !gone(clip->opacity) && !gone(clip->transformW) && !gone(clip->transformH);
    }
};

// What is left of the clip's file after its source range, for a video or audio clip.
TimeUs sourceLeftUs(const Project &project, const Clip &clip)
{
    if ((clip.type != ClipType::Video && clip.type != ClipType::Audio) || clip.reverse || clip.hasSpeedCurve()
        || !clip.sequenceId.isEmpty())
        return 0;
    const MediaAsset *asset = project.asset(clip.assetId);
    return asset ? qMax<TimeUs>(0, asset->durationUs - clip.srcOut) : 0;
}

// A video of the nested timeline that is on screen when the hold starts.
bool playsAtHold(const Clip &inner, const Clip &clip)
{
    return clip.held() && inner.type == ClipType::Video && inner.timelineStart < clip.holdAtUs
           && inner.timelineEnd() >= clip.holdAtUs;
}

} // namespace

TimeUs templateExitUs(const QList<Track> &tracks)
{
    QList<Layer> layers;
    QList<Span> motion;
    TimeUs total = 0;
    for (const Track &track : tracks) {
        for (const Clip &clip : track.clips)
            total = qMax(total, clip.timelineEnd());
    }
    if (total <= 2 * kFrameUs)
        return total;
    const TimeUs last = total - kFrameUs;
    for (const Track &track : tracks) {
        if (track.hidden || track.type == TrackType::Audio)
            continue;
        for (const Clip &clip : track.clips) {
            if (clip.disabled)
                continue;
            const TimeUs start = clip.timelineStart;
            const TimeUs length = clip.timelineDuration;
            const TimeUs end = start + length;
            layers.append({&clip});
            // A layer that comes or goes is a change too.
            if (start > 1000)
                motion.append({start, start + kFrameUs});
            if (end < total - kFrameUs)
                motion.append({end - kFrameUs, end});
            const QJsonObject json = clipJson(clip);
            QList<Span> keys;
            collectMotion(json, keys);
            for (const Span &key : std::as_const(keys)) {
                if (key.second > 0 && key.first < length)
                    motion.append({start + qMax<TimeUs>(0, key.first), start + qMin(length, key.second)});
            }
            if (const TimeUs in = qMin(length, edgeAnimationUs(json, true)); in > 0)
                motion.append({start, start + in});
            if (const TimeUs out = qMin(length, edgeAnimationUs(json, false)); out > 0)
                motion.append({end - out, end});
        }
    }
    // A slow drift under everything (a backdrop that creeps for seconds) is not an entrance nor an exit.
    motion.removeIf([total](const Span &span) { return (span.second - span.first) * 2 >= total; });
    std::sort(motion.begin(), motion.end());

    const auto upAt = [&layers](TimeUs us) {
        return int(std::count_if(layers.cbegin(), layers.cend(), [us](const Layer &layer) { return layer.upAt(us); }));
    };
    int most = 0;
    for (int i = 0; i < 40; ++i)
        most = qMax(most, upAt(total * i / 40));
    const int enough = qMax(1, int(std::ceil(most * 0.4)));

    QList<Span> rests;
    TimeUs cursor = 0;
    TimeUs longest = 0;
    const auto rest = [&](TimeUs from, TimeUs to) {
        if (to <= from || upAt((from + to) / 2) < enough)
            return;
        rests.append({from, to});
        longest = qMax(longest, to - from);
    };
    for (const Span &span : std::as_const(motion)) {
        rest(cursor, span.first);
        cursor = qMax(cursor, span.second);
    }
    rest(cursor, total);
    for (int i = int(rests.size()) - 1; i >= 0; --i) {
        const TimeUs length = rests.at(i).second - rests.at(i).first;
        if (length >= 150'000 && length * 20 >= longest * 7 && rests.at(i).second * 10 > total * 3)
            return qMin(rests.at(i).second, last);
    }

    // It never rests: the moment of its second half with the least moving, the later the better.
    TimeUs best = last;
    double bestMotion = 1e9;
    for (TimeUs us = total * 2 / 5; us < total * 23 / 25; us += kFrameUs) {
        const int up = upAt(us);
        if (up < enough)
            continue;
        const auto moving = std::count_if(motion.cbegin(), motion.cend(), [us](const Span &span) {
            return span.first <= us && us < span.second;
        });
        if (const double share = double(moving) / up; share <= bestMotion) {
            bestMotion = share;
            best = us;
        }
    }
    return qMin(best, last);
}

bool sequenceSounds(const Project &project, const QString &sequenceId)
{
    for (const Track &track : project.sequenceTracks(sequenceId)) {
        for (const Clip &clip : track.clips) {
            if (clip.disabled)
                continue;
            if (clip.type == ClipType::Audio)
                return true;
            const MediaAsset *asset =
                clip.type == ClipType::Video && !clip.suppressEmbeddedAudio ? project.asset(clip.assetId) : nullptr;
            if (asset && (asset->hasAudioKnown ? asset->hasAudio : asset->channels > 0 || asset->sampleRate > 0))
                return true;
        }
    }
    return false;
}

void settleTemplateStretch(Clip &clip, TimeUs oldSrcOut, TimeUs cycleUs)
{
    if (cycleUs <= 0)
        return;
    if (!clip.held()) {
        clip.repeat = clip.srcOut > cycleUs + 1000;
        return;
    }
    clip.repeat = false;
    // The edge of a whole held template moves its hold, and the exit stays at the end. One cut short (a half left by
    // a split) only uncovers what it had, until there is no more.
    const TimeUs whole = cycleUs + clip.holdUs;
    if (oldSrcOut >= whole - 1000 || clip.srcOut > whole)
        clip.holdUs = qMax<TimeUs>(0, clip.srcOut - cycleUs);
}

bool videoRunsThroughHold(const Project &project, const QList<Track> &tracks, const Clip &clip)
{
    for (const Track &track : tracks) {
        for (const Clip &inner : track.clips) {
            if (playsAtHold(inner, clip) && sourceLeftUs(project, inner) > 0)
                return true;
        }
    }
    return false;
}

void runVideosThroughHold(const Project &project, QList<Track> &tracks, const Clip &clip, TimeUs elapsedUs)
{
    for (Track &track : tracks) {
        for (Clip &inner : track.clips) {
            if (!playsAtHold(inner, clip))
                continue;
            const TimeUs shift = qMin(inner.sourceDeltaForTimelineDelta(elapsedUs), sourceLeftUs(project, inner));
            inner.srcIn += shift;
            inner.srcOut += shift;
        }
    }
}

void openHoldForAudio(const Project &project, QList<Track> &tracks, const Clip &clip)
{
    if (!clip.held() || clip.holdUs <= 0)
        return;
    for (Track &track : tracks) {
        for (Clip &inner : track.clips) {
            if (inner.timelineStart >= clip.holdAtUs) {
                inner.timelineStart += clip.holdUs;
                continue;
            }
            if (inner.timelineEnd() < clip.holdAtUs)
                continue;
            const TimeUs left = sourceLeftUs(project, inner);
            const TimeUs source = qMin(inner.sourceDeltaForTimelineDelta(clip.holdUs), left);
            if (source <= 0)
                continue;
            inner.srcOut += source;
            inner.timelineDuration += TimeUs(std::llround(double(source) / inner.effectiveSpeed()));
        }
    }
}

} // namespace drift
