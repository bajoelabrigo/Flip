#include "Effect.h"

#include <QColor>
#include <QJsonArray>
#include <QJsonObject>

#include <cmath>

namespace drift {

QString loopModeToString(LoopMode mode)
{
    switch (mode) {
    case LoopMode::Cycle:
        return QStringLiteral("cycle");
    case LoopMode::PingPong:
        return QStringLiteral("pingpong");
    case LoopMode::Offset:
        return QStringLiteral("offset");
    case LoopMode::Continue:
        return QStringLiteral("continue");
    case LoopMode::None:
        break;
    }
    return QStringLiteral("none");
}

LoopMode loopModeFromString(const QString &mode)
{
    if (mode == QLatin1String("cycle"))
        return LoopMode::Cycle;
    if (mode == QLatin1String("pingpong"))
        return LoopMode::PingPong;
    if (mode == QLatin1String("offset"))
        return LoopMode::Offset;
    if (mode == QLatin1String("continue"))
        return LoopMode::Continue;
    return LoopMode::None;
}

QJsonObject keyframesToJson(const KeyframeTrack<double> &track)
{
    QJsonArray keyframes;
    for (auto it = track.keyframes().constBegin(); it != track.keyframes().constEnd(); ++it) {
        const Keyframe<double> &key = it.value();
        QJsonObject object{
            {QStringLiteral("timeUs"), static_cast<double>(it.key())},
            {QStringLiteral("value"), key.value},
        };
        // Tangents are omitted when they are the straight-line default, which keeps files
        // written by the common case no larger than they were before handles existed.
        if (!qFuzzyIsNull(key.inDx) || !qFuzzyIsNull(key.inDy) || !qFuzzyIsNull(key.outDx)
            || !qFuzzyIsNull(key.outDy)) {
            object.insert(QStringLiteral("inDx"), key.inDx);
            object.insert(QStringLiteral("inDy"), key.inDy);
            object.insert(QStringLiteral("outDx"), key.outDx);
            object.insert(QStringLiteral("outDy"), key.outDy);
        }
        if (key.corner)
            object.insert(QStringLiteral("corner"), true);
        if (key.hold)
            object.insert(QStringLiteral("hold"), true);
        // Joined Position's own handles (0.30); the distances are worked out again on loading.
        if (key.spatial) {
            object.insert(QStringLiteral("spIn"), key.spIn);
            object.insert(QStringLiteral("spOut"), key.spOut);
            if (!key.spatialAuto)
                object.insert(QStringLiteral("spAuto"), false);
        }
        keyframes.append(object);
    }
    QJsonObject out{{QStringLiteral("keyframes"), keyframes}};
    // Written only when switched off, so files from the common case are byte-identical to before.
    if (!track.enabled())
        out.insert(QStringLiteral("enabled"), false);
    if (track.stopwatch())
        out.insert(QStringLiteral("stopwatch"), true);
    // The behaviour (0.26), only when there is one.
    if (const TrackBehavior &b = track.behavior(); b.isActive() || !b.expression.isEmpty()) {
        QJsonObject behavior;
        if (b.loop != LoopMode::None)
            behavior.insert(QStringLiteral("loop"), loopModeToString(b.loop));
        if (b.speed != 0.0)
            behavior.insert(QStringLiteral("speed"), b.speed);
        if (b.hasWiggle()) {
            behavior.insert(QStringLiteral("wiggleFrequency"), b.wiggleFrequency);
            behavior.insert(QStringLiteral("wiggleAmount"), b.wiggleAmount);
            if (b.wiggleSeed != 0)
                behavior.insert(QStringLiteral("wiggleSeed"), b.wiggleSeed);
        }
        if (!b.expression.isEmpty())
            behavior.insert(QStringLiteral("expression"), b.expression);
        if (!b.expression.isEmpty() && !b.expressionEnabled)
            behavior.insert(QStringLiteral("expressionEnabled"), false);
        if (b.elapsedUs != 0)
            behavior.insert(QStringLiteral("elapsedUs"), double(b.elapsedUs));
        if (b.settle != TrackBehavior::Settle::None) {
            behavior.insert(QStringLiteral("settle"), b.settle == TrackBehavior::Settle::Elastic ? QStringLiteral("elastic")
                                                                                                : QStringLiteral("bounce"));
            behavior.insert(QStringLiteral("settleAmplitude"), b.settleAmplitude);
            behavior.insert(QStringLiteral("settleFrequency"), b.settleFrequency);
            behavior.insert(QStringLiteral("settleDecay"), b.settleDecay);
            if (b.settle == TrackBehavior::Settle::Bounce) {
                behavior.insert(QStringLiteral("bounceElasticity"), b.bounceElasticity);
                behavior.insert(QStringLiteral("bounceGravity"), b.bounceGravity);
                behavior.insert(QStringLiteral("bounceMaxJumps"), b.bounceMaxJumps);
                if (b.bounceJumpOut)
                    behavior.insert(QStringLiteral("bounceJumpOut"), true);
            }
        }
        out.insert(QStringLiteral("behavior"), behavior);
    }
    return out;
}

KeyframeTrack<double> keyframesFromJson(const QJsonObject &object)
{
    KeyframeTrack<double> track;
    track.setEnabled(object.value(QStringLiteral("enabled")).toBool(true));
    track.setStopwatch(object.value(QStringLiteral("stopwatch")).toBool(false));
    if (object.contains(QStringLiteral("behavior"))) {
        const QJsonObject b = object.value(QStringLiteral("behavior")).toObject();
        TrackBehavior behavior;
        // Bounded as the editor bounds them: a negative decay grew without end, a huge wiggle
        // frequency overflowed the noise index, and NaN from a hand-edited file spread to every frame.
        const auto num = [&b](const char *key, double fallback, double lo, double hi) {
            const double v = b.value(QLatin1String(key)).toDouble(fallback);
            return std::isfinite(v) ? qBound(lo, v, hi) : fallback;
        };
        behavior.loop = loopModeFromString(b.value(QStringLiteral("loop")).toString());
        behavior.speed = num("speed", 0.0, -1e6, 1e6);
        behavior.wiggleFrequency = num("wiggleFrequency", 0.0, 0.0, 1000.0);
        behavior.wiggleAmount = num("wiggleAmount", 0.0, -1e6, 1e6);
        behavior.wiggleSeed = b.value(QStringLiteral("wiggleSeed")).toInt(0);
        const QString settle = b.value(QStringLiteral("settle")).toString();
        behavior.settle = settle == QLatin1String("elastic")  ? TrackBehavior::Settle::Elastic
                          : settle == QLatin1String("bounce") ? TrackBehavior::Settle::Bounce
                                                              : TrackBehavior::Settle::None;
        behavior.settleAmplitude = num("settleAmplitude", 0.05, 0.0, 10.0);
        behavior.settleFrequency = num("settleFrequency", 3.0, 0.01, 200.0);
        behavior.settleDecay = num("settleDecay", 5.0, 0.0, 1000.0);
        behavior.bounceElasticity = num("bounceElasticity", 0.6, 0.0, 1.0);
        behavior.bounceGravity = num("bounceGravity", 1.0, 0.01, 100.0);
        behavior.bounceMaxJumps = qBound(0, b.value(QStringLiteral("bounceMaxJumps")).toInt(5), 50);
        behavior.bounceJumpOut = b.value(QStringLiteral("bounceJumpOut")).toBool(false);
        behavior.elapsedUs = TimeUs(num("elapsedUs", 0.0, -1e13, 1e13));
        behavior.expression = b.value(QStringLiteral("expression")).toString();
        behavior.expressionEnabled = b.value(QStringLiteral("expressionEnabled")).toBool(true);
        track.setBehavior(behavior);
    }

    // Projects written before keyframes had tangents carry one interpolation mode for the
    // whole track. Both legacy shapes are reproduced exactly by handles — Linear by
    // zero-length ones, Ease by flat tangents at a third of each gap — so the migration is
    // applied after loading, once every neighbour is known, and changes nothing on screen.
    const QString legacyMode = object.value(QStringLiteral("interpolation")).toString();

    for (const QJsonValue &value : object.value(QStringLiteral("keyframes")).toArray()) {
        const QJsonObject keyframe = value.toObject();
        Keyframe<double> key;
        key.value = keyframe.value(QStringLiteral("value")).toDouble(1.0);
        key.inDx = keyframe.value(QStringLiteral("inDx")).toDouble(0.0);
        key.inDy = keyframe.value(QStringLiteral("inDy")).toDouble(0.0);
        key.outDx = keyframe.value(QStringLiteral("outDx")).toDouble(0.0);
        key.outDy = keyframe.value(QStringLiteral("outDy")).toDouble(0.0);
        key.corner = keyframe.value(QStringLiteral("corner")).toBool(false);
        key.hold = keyframe.value(QStringLiteral("hold")).toBool(false);
        if (keyframe.contains(QStringLiteral("spOut")) || keyframe.contains(QStringLiteral("spIn"))) {
            key.spatial = true;
            key.spIn = keyframe.value(QStringLiteral("spIn")).toDouble(0.0);
            key.spOut = keyframe.value(QStringLiteral("spOut")).toDouble(0.0);
            key.spatialAuto = keyframe.value(QStringLiteral("spAuto")).toBool(true);
        }
        track.setKeyframe(static_cast<TimeUs>(keyframe.value(QStringLiteral("timeUs")).toDouble()),
                          key);
    }

    if (!legacyMode.isEmpty()) {
        const Interpolation mode = interpolationFromString(legacyMode);
        if (mode != Interpolation::Linear) {
            const QList<TimeUs> times = track.keyframes().keys();
            for (TimeUs at : times)
                track.setEasing(at, mode);
        }
    }
    return track;
}

QJsonArray effectsToJson(const QList<Effect> &effects)
{
    QJsonArray array;
    for (const Effect &effect : effects) {
        QJsonObject params;
        for (auto it = effect.parameters.constBegin(); it != effect.parameters.constEnd(); ++it)
            params.insert(it.key(), QJsonValue::fromVariant(it.value()));
        QJsonObject paramKeyframes;
        for (auto it = effect.paramKeyframes.constBegin(); it != effect.paramKeyframes.constEnd(); ++it) {
            // Tangents live on the keys now, so an empty track no longer carries a user choice
            // worth persisting the way a track-wide interpolation mode used to.
            if (!it->isEmpty())
                paramKeyframes.insert(it.key(), keyframesToJson(it.value()));
        }
        QJsonObject object{
            {QStringLiteral("name"), effect.name},
            {QStringLiteral("catalogId"), effect.catalogId},
            {QStringLiteral("parameters"), params},
        };
        if (!effect.enabled)
            object.insert(QStringLiteral("enabled"), false);
        if (!effect.label.isEmpty())
            object.insert(QStringLiteral("label"), effect.label);
        if (!paramKeyframes.isEmpty())
            object.insert(QStringLiteral("paramKeyframes"), paramKeyframes);
        if (effect.templateTag.isValid()) {
            const EffectTemplateTag &tag = effect.templateTag;
            QJsonArray points;
            for (TimeUs t : tag.points)
                points.append(static_cast<double>(t));
            QJsonObject templ{
                {QStringLiteral("id"), tag.templateId},
                {QStringLiteral("instance"), tag.instance},
                {QStringLiteral("layer"), tag.layer},
                {QStringLiteral("sync"), tag.sync},
                {QStringLiteral("intensity"), tag.intensity},
                {QStringLiteral("decay"), tag.decay},
                {QStringLiteral("points"), points},
            };
            if (tag.speedApplied)
                templ.insert(QStringLiteral("speedApplied"), true);
            if (tag.steadyBeat)
                templ.insert(QStringLiteral("steadyBeat"), true);
            if (tag.spanDuration >= 0) {
                templ.insert(QStringLiteral("span"),
                             QJsonArray{static_cast<double>(tag.spanStart),
                                        static_cast<double>(tag.spanDuration)});
            }
            object.insert(QStringLiteral("template"), templ);
        }
        array.append(object);
    }
    return array;
}

QList<Effect> effectsFromJson(const QJsonArray &array)
{
    QList<Effect> effects;
    for (const QJsonValue &value : array) {
        const QJsonObject object = value.toObject();
        Effect effect;
        effect.name = object.value(QStringLiteral("name")).toString();
        effect.catalogId = object.value(QStringLiteral("catalogId")).toString();
        effect.enabled = object.value(QStringLiteral("enabled")).toBool(true);
        effect.label = object.value(QStringLiteral("label")).toString();
        const QJsonObject params = object.value(QStringLiteral("parameters")).toObject();
        for (auto it = params.constBegin(); it != params.constEnd(); ++it)
            effect.parameters.insert(it.key(), it.value().toVariant());
        const QJsonObject paramKeyframes = object.value(QStringLiteral("paramKeyframes")).toObject();
        for (auto it = paramKeyframes.constBegin(); it != paramKeyframes.constEnd(); ++it)
            effect.paramKeyframes.insert(it.key(), keyframesFromJson(it.value().toObject()));
        const QJsonObject templ = object.value(QStringLiteral("template")).toObject();
        if (!templ.isEmpty()) {
            EffectTemplateTag &tag = effect.templateTag;
            tag.templateId = templ.value(QStringLiteral("id")).toString();
            tag.instance = templ.value(QStringLiteral("instance")).toString();
            tag.layer = templ.value(QStringLiteral("layer")).toInt(-1);
            tag.sync = templ.value(QStringLiteral("sync")).toString();
            tag.intensity = templ.value(QStringLiteral("intensity")).toDouble(1.0);
            tag.decay = templ.value(QStringLiteral("decay")).toDouble(1.0);
            for (const QJsonValue &t : templ.value(QStringLiteral("points")).toArray())
                tag.points.append(static_cast<TimeUs>(t.toDouble()));
            tag.speedApplied = templ.value(QStringLiteral("speedApplied")).toBool(false);
            tag.steadyBeat = templ.value(QStringLiteral("steadyBeat")).toBool(false);
            const QJsonArray span = templ.value(QStringLiteral("span")).toArray();
            if (span.size() == 2) {
                tag.spanStart = static_cast<TimeUs>(span.at(0).toDouble());
                tag.spanDuration = static_cast<TimeUs>(span.at(1).toDouble());
            }
        }
        effects.append(effect);
    }
    return effects;
}

void rescaleEffectKeyframes(QList<Effect> &effects, TimeUs fromDurationUs, TimeUs toDurationUs)
{
    if (fromDurationUs <= 0 || toDurationUs <= 0 || fromDurationUs == toDurationUs)
        return;

    const double scale = static_cast<double>(toDurationUs) / static_cast<double>(fromDurationUs);
    for (Effect &effect : effects) {
        for (auto it = effect.paramKeyframes.begin(); it != effect.paramKeyframes.end(); ++it) {
            const KeyframeTrack<double> &track = it.value();
            if (track.isEmpty())
                continue;

            KeyframeTrack<double> out;
            // A track switched off keeps its keys, and must keep being switched off.
            out.copySettingsFrom(track);
            for (auto k = track.keyframes().constBegin(); k != track.keyframes().constEnd(); ++k) {
                Keyframe<double> key = k.value();
                // Handles live in curve space: dx is microseconds on the same axis as the key
                // time, dy is in the parameter's own units. Stretching x alone is exactly the
                // affine map applied to the times, so the curve keeps its shape; scaling dy too
                // would flatten or exaggerate every ease.
                key.inDx *= scale;
                key.outDx *= scale;
                out.setKeyframe(
                    static_cast<TimeUs>(llround(static_cast<double>(k.key()) * scale)), key);
            }
            it.value() = out;
        }
    }
}

QString Effect::filterGraphString() const
{
    if (name.isEmpty())
        return {};

    QStringList parts;
    for (auto it = parameters.constBegin(); it != parameters.constEnd(); ++it) {
        const QString value = it.value().toString();
        if (!value.isEmpty())
            parts.append(QStringLiteral("%1=%2").arg(it.key(), value));
    }

    if (parts.isEmpty())
        return name;

    return QStringLiteral("%1=%2").arg(name, parts.join(QLatin1Char(':')));
}

QVariant Effect::valueAt(const QString &key, TimeUs clipTimeUs) const
{
    const auto it = paramKeyframes.constFind(key);
    if (it == paramKeyframes.constEnd() || it->isEmpty())
        return parameters.value(key);
    return it->evaluateAt(clipTimeUs);
}

Effect Effect::resolvedAt(TimeUs clipTimeUs) const
{
    Effect out = *this;
    for (auto it = paramKeyframes.constBegin(); it != paramKeyframes.constEnd(); ++it) {
        if (!it->isEmpty())
            out.parameters.insert(it.key(), it->evaluateAt(clipTimeUs));
    }
    // A colour animates as four channel tracks, "<key>.r/.g/.b/.a" in 0..1, and is folded back
    // into the hex the rest of the pipeline reads. #rrggbbaa is kept when the static value had
    // an alpha, or when the alpha channel itself is animated.
    for (auto it = paramKeyframes.constBegin(); it != paramKeyframes.constEnd(); ++it) {
        if (!it.key().endsWith(QLatin1String(".r")) || it->isEmpty())
            continue;
        const QString base = it.key().chopped(2);
        // An effect whose colour was never set by hand has no stored value (the catalog's default is
        // filled in later): its keys still decide the colour (0.30 tests, Fill's Color animated
        // straight away stayed at the default red).
        const QString stored = parameters.value(base).toString();
        const QString hex = stored.startsWith(QLatin1Char('#')) ? stored : QStringLiteral("#ffffff");
        const auto channel = [&](const char *suffix, double fallback) {
            const auto t = paramKeyframes.constFind(base + QLatin1String(suffix));
            const double v = (t == paramKeyframes.constEnd() || t->isEmpty()) ? fallback
                                                                              : t->evaluateAt(clipTimeUs);
            return qBound(0, int(std::lround(v * 255.0)), 255);
        };
        const QColor base0(hex.left(7));
        // Only a colour that has an alpha (stored as #rrggbbaa) gets one back: the inspector keys all four
        // channels, and an "#rrggbbaa" bound to a vec3 uniform does not bind at all (0.30 tests: Fill's
        // animated Color stayed red).
        const bool hasAlpha = hex.size() == 9;
        const double a0 = hex.size() == 9 ? hex.right(2).toInt(nullptr, 16) / 255.0 : 1.0;
        QString composed = QStringLiteral("#%1%2%3")
                               .arg(channel(".r", base0.redF()), 2, 16, QLatin1Char('0'))
                               .arg(channel(".g", base0.greenF()), 2, 16, QLatin1Char('0'))
                               .arg(channel(".b", base0.blueF()), 2, 16, QLatin1Char('0'));
        if (hasAlpha)
            composed += QStringLiteral("%1").arg(channel(".a", a0), 2, 16, QLatin1Char('0'));
        out.parameters.insert(base, composed);
    }
    return out;
}

} // namespace drift
