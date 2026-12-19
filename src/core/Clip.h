#pragma once

#include <cmath>
#include <QPointF>
#include <QColor>

#include "BlendMode.h"
#include "ClipAnimation.h"
#include "Effect.h"
#include "FadeShape.h"
#include "Keyframe.h"
#include "Mask.h"
#include "MediaAsset.h"
#include "MotionTrack.h"
#include "ShapeStyle.h"
#include "SpeedCurve.h"
#include "SubtitleCue.h"
#include "TextStyle.h"
#include "Time.h"
#include "Model3dSource.h"
#include "PdfSource.h"
#include "VectorSource.h"

#include <QList>
#include <QPointF>
#include <QString>
#include <QTransform>

namespace drift {

// Vector is a Lottie animation or SVG document, Model3d a glTF binary and Pdf a PDF; like Image and Shape
// they have no media file behind their source range, so they are synthetic and unbounded.
// Composite plays a nested timeline (Project::sequenceTracks(sequenceId)) as its source.
enum class ClipType { Video, Audio, Image, Text, Subtitle, Shape, Adjustment, Vector, Model3d, Pdf, Composite };

QString clipTypeToString(ClipType type);
ClipType clipTypeFromString(const QString &type);

// Which of an adjustment clip's payload members is the meaningful one. An adjustment carries
// the same `effects` / `audioEffects` / `mask` members every clip has; the kind says which one
// it is for, and drives the inspector tab and timeline tint. Transform is the odd one out: its
// payload is the clip's own transform, applied as a parent to every track its Range track covers.
// Camera is the other odd one: its payload is the clip's transform read as the sequence's shared
// viewpoint (see engine/SceneCamera3d.h), so it has no pixels of its own and covers no range —
// one camera serves the whole sequence for as long as the clip lasts.
enum class AdjustmentKind { VideoEffects, AudioEffects, Mask, Transform, Camera };

QString adjustmentKindToString(AdjustmentKind kind);
AdjustmentKind adjustmentKindFromString(const QString &kind);

enum class StabilizeMode { Bake, Keyframes };

QString stabilizeModeToString(StabilizeMode mode);
StabilizeMode stabilizeModeFromString(const QString &mode);

struct Clip
{
    QString id;
    QString assetId;
    // Shared by linked video/audio companions; empty when unlinked.
    QString linkId;
    // A loose link (created by Link on unrelated clips) moves, splits, selects and deletes
    // together with its partners, and a trim moves their matching edge by the same amount, but
    // it keeps its own duration, speed and fades.
    bool linkLoose = false;
    ClipType type = ClipType::Video;

    // Adjustment clips only.
    AdjustmentKind adjustmentKind = AdjustmentKind::VideoEffects;
    // Id of the media clip this adjustment is pinned to; empty when unlinked. While set, the
    // adjustment is *shown* on the host's lane and applies only to that clip, but its own
    // timeline extent is its own: it starts out covering the whole host clip and can then be
    // trimmed or moved, which is what makes an effect a layer rather than a property of the clip.
    // Directional, unlike `linkId`, which symmetrically pairs A/V companions.
    QString linkedClipId;
    // True once the user has given this adjustment a range of its own. From then on
    // syncLinkedAdjustments() leaves its extent alone, so an edit to the host clip can no longer
    // stretch the effect back over the whole clip and undo the trim.
    bool independentRange = false;

    // Switched off (Premiere's "Enable" unticked): the clip keeps its place and every setting, but
    // the compositor leaves it out. Saved only when true, so older projects read as before.
    bool disabled = false;

    // A standalone adjustment layer's further masks, after `mask` in the stack (each folds into
    // the ones before it by its op). Saved as "extraMasks" only when there are any.
    QList<Mask> extraMasks;
    // Which of the stack the inspector, the preview handles and the "mask.<key>" keyframes edit:
    // 0 is `mask`, i is extraMasks[i - 1]. Editing state, not saved.
    int maskFocus = 0;
    Mask &focusedMask()
    {
        return maskFocus > 0 && maskFocus <= extraMasks.size() ? extraMasks[maskFocus - 1] : mask;
    }
    const Mask &focusedMask() const
    {
        return maskFocus > 0 && maskFocus <= extraMasks.size() ? extraMasks.at(maskFocus - 1) : mask;
    }
    // `mask` and extraMasks, in fold order.
    QList<Mask> maskStack() const
    {
        QList<Mask> all{mask};
        all += extraMasks;
        return all;
    }

    // A media clip's masks (its Mask lanes) limit where its effects land instead of cutting the
    // clip: inside, the effects; outside, the clip as it was. Saved only when true.
    bool masksLimitEffects = false;
    // A slot of a scene template ("Your photo here"): the composition's Fill template panel lists
    // these, and filling one swaps the media while the slot keeps its frame, timing and motion.
    // On a text clip it marks the text the panel offers to edit. Saved only when set.
    QString placeholderId;
    QString placeholderLabel;
    // How a template fitted into a frame of another shape treats this clip (2026-11-08, Jorge: every title has to
    // work in a Short and in a normal video): "backdrop" goes on covering the frame (a background, a transition
    // sweep, a giant word behind), "art" is the design that is scaled and placed; empty = guessed from its box.
    // Saved only when set.
    QString layoutRole;
    // After Effects' Essential Graphics (0.26): this clip's properties offered as controls on the
    // composition that holds it ("content", "textColor", "x", "y", "rotation", "opacity",
    // "text.pixelSize"). Saved only when set.
    QStringList essentialProps;
    // The slot still shows the template's stand-in picture rather than the user's media.
    bool placeholderEmpty = false;
    // A scene template's brand mark (My brand kit): "logo" on a media slot takes the logo;
    // "primary"|"secondary"|"accent" on a shape or text takes that brand colour; "text" on a text
    // takes the brand text colour; "title" on a text takes the brand font only. Saved only when set.
    QString brandRole;

    // When true, AudioMixer skips this video clip's embedded audio (companion audio track plays it).
    bool suppressEmbeddedAudio = false;
    // An After Effects Solid (0.25): a shape made by «Solid…», which keeps its Solid settings.
    bool isSolid = false;
    // The size that is 100 % in Transform's Scale X / Scale Y (0.29, as After Effects' layer scale): the box when
    // the scale was first split, or set again with «This size is 100 %». 0 = not set.
    double scaleRefW = 0.0;
    double scaleRefH = 0.0;
    // A label that fits a text (0.29, lower thirds): this shape is that text's box plus a margin, and follows it
    // when the words change. Empty = free.
    QString fitTextId;
    double fitPadX = 32.0;
    double fitPadY = 16.0;
    // A bar beside the text instead of a label around it (0.29, a lower third's line): this wide, its left edge
    // fitPadX before the text, as tall as the label (fitPadY above and below); negative = on the right, mirrored.
    // 0 = a label.
    double fitBarWidth = 0.0;
    // After Effects' Null Object (0.26): a shape that draws nothing, only its frame while selected,
    // there to be a parent the other layers follow.
    bool nullObject = false;
    // After Effects' Light layers (0.26): on a null-like clip (it never paints), it lights the 3D
    // layers that accept lights. Kind 0 = not a light; 1 point, 2 spot, 3 parallel, 4 ambient. The
    // light sits at the clip's centre and depth; a spot or a parallel light aims at the frame's
    // centre, turned by the clip's X/Y tilts. The clip's opacity scales the intensity, so a light
    // fades and keys like any layer. Lengths are project px.
    struct Light
    {
        int kind = 0;
        QColor color = QColor(255, 246, 232);
        double intensity = 100.0;    // percent
        double coneAngle = 90.0;     // spot: the whole cone, degrees
        double coneFeather = 50.0;   // spot: percent of the cone that fades out
        double falloffRadius = 0.0;  // full strength up to here (0 with no distance = no falloff)
        double falloffDistance = 0.0; // then fades to nothing over this
    };
    Light light;
    // A 3D layer's material option, as in After Effects: lights change it. On by default.
    bool acceptsLights = true;
    // After Effects' Parent (0.26): the clip whose motion this one follows, anywhere on the same
    // timeline; empty for none. `parentRest` is the parent's world pose (unit box centred on the
    // origin → project px, see engine/TransformLayer.h) when the link was made, so linking never
    // moves the clip: it follows only what the parent does from there.
    QString parentId;
    QTransform parentRest;
    // After Effects' Motion Blur switch (0.26): the frame is averaged over the shutter the project
    // sets (Project::motionBlurShutterDeg / motionBlurSamples) while the clip moves.
    bool motionBlur = false;
    // After Effects' Posterize Time (0.32, cartoon VFX: «animated on twos»): everything the clip animates — its
    // transform, keys, path morph, wiggles, effects and the media frame — is sampled at posterizeFps frames a second
    // and held in between, whatever the project's rate. 0 = off (every frame, as before).
    double posterizeFps = 0.0;
    // The timeline time the clip is drawn at for `timelineUs`: with Posterize Time, the start of the
    // 1/posterizeFps-second step it falls in (counted from the clip's start); else `timelineUs` itself.
    TimeUs posterizedTimelineUs(TimeUs timelineUs) const
    {
        if (!(posterizeFps > 0.0) || timelineUs <= timelineStart)
            return timelineUs;
        const double steps = std::floor(double(timelineUs - timelineStart) * posterizeFps / 1e6 + 1e-4);
        return timelineStart + static_cast<TimeUs>(std::llround(steps * 1e6 / posterizeFps));
    }
    // Photoshop's Pass Through group (0.32): a composite whose layers join the timeline's own stack instead of
    // being flattened first, so an adjustment layer inside it (the frosted blur under a glass lower third) reaches
    // what is under the composite. Only while the composite sits as it is (fills the frame, unmoved, opaque, no
    // effects, masks, matte or blend of its own); otherwise it is drawn as a plain composite.
    bool passThrough = false;
    // A template stretched past its end plays again from the start, as often as it takes (0.32.5). The source range
    // just keeps counting (srcOut goes past the nested timeline), so cutting, trimming and speed work as ever; whoever
    // reads the nested timeline folds the time back into it (nestedTimeUs).
    bool repeat = false;
    // Stretched the other way (0.34, Jorge: «ponerle un tiempo de duración antes del ease out»): the template plays up
    // to holdAtUs (a time of its nested timeline), stays there for holdUs and only then goes on to its exit. -1 = not
    // held. Like `repeat`, the source range just keeps counting: srcOut reaches the nested length plus holdUs.
    TimeUs holdAtUs = -1;
    TimeUs holdUs = 0;
    bool held() const { return holdAtUs >= 0; }
    // After Effects' Track Matte (0.26): this clip shows only where `matteClipId` (any clip on
    // the same timeline) covers it, by its alpha or its luma, straight or inverted. The matte
    // clip itself is not drawn while it is one. Empty id = no matte.
    enum class TrackMatte { None, Alpha, AlphaInverted, Luma, LumaInverted };
    TrackMatte matteMode = TrackMatte::None;
    QString matteClipId;
    // The matte clip stays on screen too (0.29, lower thirds): a name shown only inside its label, and the
    // label still drawn. After Effects needs a copy of the label for that.
    bool matteKeepsSource = false;
    // 0-based index among the audio streams in `path` (for multi-track video/audio files from OBS, etc.)
    int audioStreamIndex = 0;
    // Stereo balance: -1 hard left, 0 centre, +1 hard right. A balance law rather than a
    // constant-power pan — it attenuates one side and is unity at centre, so the default
    // leaves the mix bit-identical to a project that never set it.
    double pan = 0.0;

    TimeUs timelineStart = 0;
    TimeUs timelineDuration = 0;
    TimeUs srcIn = 0;
    TimeUs srcOut = 0;

    QString name;
    QString textContent;
    TextStyle textStyle; // meaningful when type == Text or Subtitle
    // A text whose box hugs its words: editing the text or a style that changes its size refits
    // the box (AppController). Set on texts added from 0.19 on; a deliberate wrap width (dragging a
    // side of the box) clears it. Older projects never have it, so their boxes never move.
    // Saved only when true.
    bool textAutoFit = false;
    QList<SubtitleCue> subtitleCues; // only meaningful when type == Subtitle
    QList<SubtitleSpeaker> subtitleSpeakers; // the voices those cues name (cue.speaker), if told apart
    ShapeStyle shapeStyle; // only meaningful when type == Shape
    VectorSource vector;   // only meaningful when type == Vector
    Model3dSource model3d; // only meaningful when type == Model3d
    PdfSource pdf;         // only meaningful when type == Pdf
    // Nested timeline this clip plays: set on a Composite clip and on the Audio companion that
    // "Separate audio" splits off it.
    QString sequenceId;

    QRectF sourceFrame{0, 0, 1, 1};

    QString path;
    QString thumbnailPath;
    QString filmstripPath;

    // Set on image clips added from the emoji picker. `path` points at a rasterised glyph in the
    // app data cache, which another machine will not have — keeping the sequence lets the load
    // re-render it instead of leaving a broken clip.
    QString emoji;

    BlendMode blendMode = BlendMode::Normal;
    double speed = 1.0; // 1.0 = realtime; >1 faster, <1 slower
    // Variable rate across the clip. When set it supersedes `speed` outright rather than
    // multiplying with it, so there is only ever one number describing the rate at a given
    // moment. The source range stays fixed and the timeline duration is what the ramp derives.
    SpeedCurve speedCurve;
    bool reverse = false; // play source range backward; speed still applies as magnitude
    bool flipH = false;
    bool flipV = false;
    // Corner pin (0.22.1, After Effects' Corner Pin / CapCut's «Deformar»): each corner of the
    // placed picture moved by this many project px — top-left, top-right, bottom-right,
    // bottom-left — a perspective warp drawn by the compositor (FrameCompositor applyCornerPin).
    bool cornerPinEnabled = false;
    QList<QPointF> cornerPin{QPointF(), QPointF(), QPointF(), QPointF()};
    // Meaningful on a Mask-kind adjustment clip and nowhere else — a media clip's masks live on
    // the adjustments pinned to it, which is what makes them timed, stackable and visible on the
    // timeline. Reach them through drift::laneMasksAt / setLinkedMask, never through this.
    Mask mask;

    // Baked face landmarks driving the face warp effects, written once by the detect job and read
    // back per frame at composite time. Like a matte it covers the detected source range, so it is
    // indexed at (sourceUs - faceTrackSrcOffsetUs).
    QString faceTrackPath;
    TimeUs faceTrackSrcOffsetUs = 0;

    // Baked body pose (PoseTrack) driving the Retouch › Body warps. Same conventions as the face
    // track: written by the analysis job, indexed at (sourceUs - poseTrackSrcOffsetUs).
    QString poseTrackPath;
    TimeUs poseTrackSrcOffsetUs = 0;

    // On an element that follows something in the video under it (Transform › Tracking): what the
    // tracking found, kept so it can be baked again without re-analysing (see MotionTrack.h).
    std::optional<MotionTrack> motionTrack;

    // Estimated depth (DepthSidecar) driving the depth effects. Timestamped in source time, so
    // unlike a matte it needs no offset to be looked up; it only has to be dropped whenever the
    // pixels it was estimated from change.
    QString depthPath;

    // Stabilize settings, and the ones the last run used. Bake mode renders a new
    // "(stabilized)" bin asset and points the clip at it; keyframe mode writes sparse
    // transformX/Y keys instead. `stabilizing` is transient UI state and is not saved.
    //
    // legacyStabilizePath is only ever read: projects from before stabilized videos were bin
    // assets kept a whole-source render here, and StabilizeController::migrateLegacyClips
    // turns it into an asset on load.
    QString legacyStabilizePath;
    bool stabilizing = false;
    StabilizeMode stabilizeMode = StabilizeMode::Bake;
    int stabilizeSmoothing = 15;
    bool stabilizeTripod = false;
    int stabilizeAppliedSmoothing = -1;
    bool stabilizeAppliedTripod = false;
    StabilizeMode stabilizeAppliedMode = StabilizeMode::Bake;
    // Layout snapshot taken before keyframe stabilize, so Update/Remove can
    // rebuild or restore without stacking offsets on an already-shifted pose.
    bool stabilizeHasRestPose = false;
    double stabilizeRestX = 0.0;
    double stabilizeRestY = 0.0;
    double stabilizeRestW = 0.0;
    double stabilizeRestH = 0.0;
    double stabilizeRestRot = 0.0;

    // Fades are edge-relative ramps applied multiplicatively on top of opacity
    // (visual clips) or volume (audio). They auto-follow trims and speed changes.
    TimeUs fadeInUs = 0;
    TimeUs fadeOutUs = 0;
    FadeCurve fadeCurve = FadeCurve::Smooth;
    // Used when fadeCurve == Custom; shared by fade-in and fade-out.
    FadeShape fadeShape;
    // Audio-only edge ramps: the de-click at cut points made by remove_silence, cut_words and
    // keep_ranges. Unlike fadeInUs/fadeOutUs they never touch opacity, so a cut in a talking-head
    // clip doesn't flash the picture.
    TimeUs audioFadeInUs = 0;
    TimeUs audioFadeOutUs = 0;

    // CapCut-style body intro/outro (whole-clip opacity/transform motion).
    ClipAnimation animIn;
    ClipAnimation animOut;
    // One motion over the clip (or its first durationUs) that both brings it in and takes it out.
    ClipAnimation animCombo;

    // Layout on the project canvas in pixels: top-left origin, size in px.
    // Empty tracks use defaults (0,0,projectW,projectH) at evaluate time.
    KeyframeTrack<double> opacity;
    KeyframeTrack<double> transformX;
    KeyframeTrack<double> transformY;
    KeyframeTrack<double> transformW;
    KeyframeTrack<double> transformH;
    KeyframeTrack<double> rotation;
    // 3D pose on top of the layout (see engine/ClipTransform3d.h). layer3d is the inspector's
    // "3D layer" switch: on whenever any of the four tracks has data, and switching it off clears
    // them, so a flat clip never carries a pose. It can also be on with all four empty. Empty
    // tracks mean 0 for the tilts and depth, and kDefaultClipPerspective px for the eye distance.
    bool layer3d = false;
    KeyframeTrack<double> rotationX;
    KeyframeTrack<double> rotationY;
    KeyframeTrack<double> positionZ;
    KeyframeTrack<double> perspective;
    // Let depth decide what covers what, for this clip, instead of the track order that normally
    // does. Off by default, and ignored unless layer3d is on: without a 3D pose there is no depth
    // to sort by. Only clips that opt in take part — one at a depth behind an opted-in clip still
    // draws over it if its track is higher, which is what keeps the usual compositing rules
    // intact for everything else on the timeline.
    bool depthOcclude = false;
    // Discrete pixel-orientation correction (0/90/180/270), applied losslessly at decode time —
    // distinct from `rotation` above, which is a free decorative spin effect. Relative, not
    // absolute: added on top of whatever display-matrix rotation the file actually being decoded
    // carries. That is what lets one value stay right across every file a clip can read from —
    // the original, a reverse proxy (tag preserved) or a stabilized render (autorotated pixels,
    // tag dropped). 0 = show the file as its own tag says.
    int rotationCorrection = 0;
    KeyframeTrack<double> volume;
    // The balance animated (0.25, as Premiere's Pan): when it has keys it wins over `pan`, which
    // keeps the last static value. Key times relative to the clip's start, like `volume`.
    KeyframeTrack<double> panKeys;
    // After Effects' Anchor Point (0.25): the point of the box the clip turns around, as a
    // fraction of its width and height (0.5, 0.5 is the centre, and what an empty track means).
    // Rendering shifts the box by anchorShift() so the turn pivots there.
    KeyframeTrack<double> anchorX;
    KeyframeTrack<double> anchorY;
    // After Effects' Time Remap (0.26): with keys, which second of the clip's material (counted
    // from srcIn) shows at each moment, replacing speed, curves and reverse while it has keys.
    // Key times relative to the clip's start, like every other track.
    KeyframeTrack<double> timeRemap;
    // After Effects' Auto-Orient along path (0.26): the clip turns to face the way Position moves,
    // added to its own Rotation.
    bool autoOrient = false;
    // After Effects' Position as one property (0.30, core/PositionPath): the path has its own
    // handles and the timing is the distance along it. Switched on when Position starts moving,
    // unless the user chose Separate Dimensions (positionSeparated); projects from before load
    // separate, as they were made.
    bool positionJoined = false;
    bool positionSeparated = false;
    // After Effects' roving keys (0.30): the inner Position keys follow the path at one speed,
    // spread again after every edit, until locked to time.
    bool positionRoving = false;
    // The roving run's ease (0.30.2, as After Effects): the first key's outgoing and the last key's
    // incoming handle over the whole run, not their own stretch. Reach is the share of the run's time,
    // speed is along the path in px per microsecond. A reach below 0 is not set yet (an even run).
    double roveOutReach = -1.0;
    double roveOutSpeed = 0.0;
    double roveInReach = -1.0;
    double roveInSpeed = 0.0;
    // A shape's or a text's own size, Scale's 100 % (0.30, After Effects' layer size): kept from the
    // size it had before it was ever scaled, so keying Scale no longer makes the new size the 100 %
    // (a 130 % read 100 %) and the anchor's numbers stay put. 0 = not known yet.
    double restW = 0.0;
    double restH = 0.0;
    // The size the box had when its size got its stopwatch (0.30): the stored X/Y place the box at
    // it, and any keyed size grows around the anchor from there, even with one key (the stopwatch
    // and a typed 130 at the same moment left one key, the 130, and the box grew from its corner).
    // 0 = from before: the first of two keys or more, as it was.
    double sizePivotW = 0.0;
    double sizePivotH = 0.0;

    // The turn Auto-Orient adds at clip time `relative`, in degrees (0 when off or still).
    double autoOrientDegrees(TimeUs relative) const
    {
        if (!autoOrient || (transformX.keyframes().size() < 2 && transformY.keyframes().size() < 2))
            return 0.0;
        constexpr TimeUs step = 5000;
        const auto at = [this](TimeUs t) {
            const double w = transformW.isEmpty() ? 0.0 : transformW.evaluateAt(t);
            const double h = transformH.isEmpty() ? 0.0 : transformH.evaluateAt(t);
            return QPointF((transformX.isEmpty() ? 0.0 : transformX.evaluateAt(t)) + w / 2.0,
                           (transformY.isEmpty() ? 0.0 : transformY.evaluateAt(t)) + h / 2.0);
        };
        QPointF d = at(relative + step) - at(qMax<TimeUs>(0, relative - step));
        // Standing still at an end: face the way it last moved (or will move).
        if (qAbs(d.x()) + qAbs(d.y()) < 1e-6)
            d = at(relative) - at(qMax<TimeUs>(0, relative - 4 * step));
        if (qAbs(d.x()) + qAbs(d.y()) < 1e-6)
            d = at(relative + 4 * step) - at(relative);
        if (qAbs(d.x()) + qAbs(d.y()) < 1e-6)
            return 0.0;
        return std::atan2(d.y(), d.x()) * 180.0 / 3.14159265358979323846;
    }

    // A text whose size is keyed about its anchor is scaled like a layer in After Effects (0.37): its letters are
    // drawn at the box's scale from the size it grows from, not laid out again in a smaller box (a Scale key at 5 %
    // wrapped and cut «WOW» on the way up, tutorial 09). 0 when it is not, or when X and Y scale apart.
    double keyedTextScale(TimeUs relative) const
    {
        if (anchorX.isEmpty() && anchorY.isEmpty())
            return 0.0;
        // Only a size keyed since its stopwatch (a pivot, 0.30): templates that key a text's box to reveal it
        // keep laying it out in the box.
        const auto scaleOf = [relative](const KeyframeTrack<double> &track, double pivot) {
            // A behaviour on top (Motion Tools' Elastic / Bounce) swings the scale too: with it the letters
            // fell back to the box layout and stayed at the 5 % size (tutorial 09).
            if (pivot <= 0.0 || !track.stopwatch() || track.isEmpty())
                return 0.0;
            return track.evaluateAt(relative) / pivot;
        };
        const double sx = scaleOf(transformW, sizePivotW);
        const double sy = scaleOf(transformH, sizePivotH);
        if (sx <= 0.0 || sy <= 0.0 || qAbs(sx - sy) > 0.02 * qMax(sx, sy))
            return 0.0;
        return (sx + sy) / 2.0;
    }

    // How far the box moves so that turning `rotationDeg` pivots on the anchor instead of the
    // centre, for a box w × h (project px) at clip time `relative`: a − R·a, with a the anchor
    // relative to the centre. Zero for a centred anchor or no turn.
    //
    // With an anchor point of its own the box also grows and shrinks around it, as After Effects
    // scales around the anchor: the stored X/Y place the box at its first keyframed size, and at any
    // other size it moves by anchor × (that size − this size). Without an anchor, nothing changes
    // (old projects and templates animate size with their own position keys).
    QPointF anchorShift(TimeUs relative, double w, double h, double rotationDeg) const
    {
        // A size moved by a behaviour (an expression, a loop, a wiggle) grows around the anchor too (0.30,
        // Academy capture: a circle scaled by a Slider grew from its top-left corner).
        const bool sizeBehavior = transformW.behavior().isActive() || transformH.behavior().isActive();
        if (anchorX.isEmpty() && anchorY.isEmpty() && !sizeBehavior)
            return {};
        const double fx = anchorX.isEmpty() ? 0.5 : anchorX.evaluateAt(relative);
        const double fy = anchorY.isEmpty() ? 0.5 : anchorY.evaluateAt(relative);
        // w, h may be scaled for the canvas: the size change is taken as a ratio of the stored one.
        const auto sizeShift = [relative](const KeyframeTrack<double> &track, double drawn, double fraction,
                                          double pivot) {
            // A behaviour on the size: it grows from the size its keys give (or its own value) at this moment.
            // A size keyed since its stopwatch keeps growing from its pivot, the behaviour's swing included.
            const bool pivoted = pivot > 0.0 && track.stopwatch() && !track.isEmpty();
            if (track.behavior().isActive() && !track.isEmpty() && !pivoted) {
                const double now = track.evaluateAt(relative);
                const double rest = track.evaluateKeys(relative);
                if (std::abs(now) < 1e-9)
                    return 0.0;
                return fraction * (drawn * rest / now - drawn);
            }
            // With a pivot: while the size is keyed (its stopwatch on, even with one key).
            const bool keyed = track.keyframes().size() >= 2 || (track.stopwatch() && !track.isEmpty());
            if (!keyed || (pivot <= 0.0 && track.keyframes().size() < 2))
                return 0.0;
            const double now = track.evaluateAt(relative);
            const double rest = pivot > 0.0 ? pivot : track.keyframes().first().value;
            if (std::abs(now) < 1e-9)
                return 0.0;
            return fraction * (drawn * rest / now - drawn);
        };
        QPointF shift(sizeShift(transformW, w, fx, sizePivotW), sizeShift(transformH, h, fy, sizePivotH));
        const double ax = (fx - 0.5) * w;
        const double ay = (fy - 0.5) * h;
        if ((ax == 0.0 && ay == 0.0) || rotationDeg == 0.0)
            return shift;
        const double r = rotationDeg * 3.14159265358979323846 / 180.0;
        const double c = std::cos(r);
        const double s = std::sin(r);
        return shift + QPointF(ax - (c * ax - s * ay), ay - (s * ax + c * ay));
    }
    QList<Effect> effects;
    QList<Effect> audioEffects; // libavfilter chains applied to this clip's audio in the mixer

    TimeUs timelineEnd() const { return timelineStart + timelineDuration; }

    double effectiveSpeed() const { return speed <= 0.0 ? 1.0 : speed; }

    TimeUs sourceSpanUs() const
    {
        return static_cast<TimeUs>(llround(static_cast<double>(timelineDuration) * effectiveSpeed()));
    }

    TimeUs sourceDeltaForTimelineDelta(TimeUs timelineDelta) const
    {
        return static_cast<TimeUs>(llround(static_cast<double>(timelineDelta) * effectiveSpeed()));
    }

    bool hasSpeedCurve() const { return !speedCurve.isEmpty(); }

    TimeUs timelineToSourceUs(TimeUs timelineUs) const
    {
        const TimeUs rel = qBound(TimeUs{0}, timelineUs - timelineStart, timelineDuration);
        if (!timeRemap.isEmpty() && timeRemap.enabled()) {
            const TimeUs range = qMax<TimeUs>(0, srcOut - srcIn);
            const TimeUs at = static_cast<TimeUs>(llround(timeRemap.evaluateAt(rel) * 1e6));
            return srcIn + (range > 0 ? qBound(TimeUs{0}, at, range) : qMax<TimeUs>(0, at));
        }
        const TimeUs offset =
            hasSpeedCurve() ? speedCurve.sourceOffsetForTimelineOffset(rel, srcOut - srcIn)
                            : sourceDeltaForTimelineDelta(rel);
        if (!reverse)
            return srcIn + offset;

        if (srcOut <= srcIn)
            return srcIn;
        const TimeUs range = srcOut - srcIn;
        return srcOut - qMin(offset, range);
    }

    // Constant-speed mapping that keeps going past either end of the clip, into the media on
    // either side of its trim: where a transition handle reads from. Ramped clips have no handles,
    // so this ignores the curve.
    TimeUs timelineToSourceUsUnclamped(TimeUs timelineUs) const
    {
        const TimeUs rel = timelineUs - timelineStart;
        const TimeUs offset = static_cast<TimeUs>(llround(static_cast<double>(rel) * effectiveSpeed()));
        return reverse ? srcOut - offset : srcIn + offset;
    }

    // Inverse of timelineToSourceUs relative to timelineStart: source time → clip-local time.
    TimeUs sourceUsToClipLocalUs(TimeUs sourceUs) const
    {
        const TimeUs range = srcOut - srcIn;
        if (range <= 0)
            return 0;
        TimeUs offset = reverse ? (srcOut - sourceUs) : (sourceUs - srcIn);
        offset = qBound(TimeUs{0}, offset, range);
        if (hasSpeedCurve())
            return speedCurve.timelineOffsetForSourceOffset(offset, range);
        return static_cast<TimeUs>(llround(static_cast<double>(offset) / effectiveSpeed()));
    }

    void syncSrcOutFromSpeed(TimeUs maxSourceUs)
    {
        const TimeUs span = sourceSpanUs();
        srcOut = qMin(srcIn + span, maxSourceUs);
        if (effectiveSpeed() > 0.0) {
            const TimeUs actualSpan = srcOut - srcIn;
            timelineDuration = static_cast<TimeUs>(llround(static_cast<double>(actualSpan) / effectiveSpeed()));
            timelineDuration = qMax(timelineDuration, TimeUs{1});
        }
    }

    // Curved clips invert the scalar relationship: the source range is what the user framed
    // and the ramp decides how long it takes to play.
    void syncDurationFromSpeedCurve()
    {
        if (!hasSpeedCurve())
            return;
        timelineDuration = qMax(speedCurve.retimedDurationUs(srcOut - srcIn), TimeUs{1});
    }

    bool containsTime(TimeUs time) const
    {
        return time >= timelineStart && time < timelineEnd();
    }

    // Fade gain in [0,1] at a timeline time. CapCut Fade In/Out animations own
    // the ramp when set; otherwise edge fadeInUs/Out + clip fadeCurve apply
    // (audio, timeline handles, legacy projects).
    // skipIn/skipOut drop that edge's ramp, for an edge an audio transition already shapes.
    double fadeMultiplier(TimeUs timelineUs, bool skipIn = false, bool skipOut = false) const
    {
        const bool animFadeIn = !skipIn && animIn.kind == ClipAnimKind::Fade && animIn.durationUs > 0;
        const bool animFadeOut = !skipOut && animOut.kind == ClipAnimKind::Fade && animOut.durationUs > 0;
        if (!animFadeIn && !animFadeOut && fadeInUs <= 0 && fadeOutUs <= 0)
            return 1.0;

        const TimeUs rel = qBound(TimeUs{0}, timelineUs - timelineStart, timelineDuration);
        const TimeUs fromEnd = timelineDuration - rel;

        double in = 1.0;
        if (animFadeIn && rel < animIn.durationUs) {
            const double t = static_cast<double>(rel) / static_cast<double>(animIn.durationUs);
            in = shapedProgress(t, animIn.curve, animIn.shape);
        } else if (!skipIn && fadeInUs > 0 && rel < fadeInUs) {
            in = shapedProgress(static_cast<double>(rel) / static_cast<double>(fadeInUs),
                                fadeCurve, fadeShape);
        }

        double out = 1.0;
        if (animFadeOut && fromEnd < animOut.durationUs) {
            const double t = static_cast<double>(fromEnd) / static_cast<double>(animOut.durationUs);
            out = shapedProgress(t, animOut.curve, animOut.shape);
        } else if (!skipOut && fadeOutUs > 0 && fromEnd < fadeOutUs) {
            out = shapedProgress(static_cast<double>(fromEnd) / static_cast<double>(fadeOutUs),
                                 fadeCurve, fadeShape);
        }

        return in * out;
    }

    // Gain from audioFadeInUs/audioFadeOutUs. Clamped at the edges like fadeMultiplier: the mixer
    // times samples by truncated µs, so the first sample of a clip can read as a hair before it.
    double audioEdgeMultiplier(TimeUs timelineUs, bool skipIn = false, bool skipOut = false) const
    {
        if ((audioFadeInUs <= 0 || skipIn) && (audioFadeOutUs <= 0 || skipOut))
            return 1.0;
        const TimeUs rel = qBound(TimeUs{0}, timelineUs - timelineStart, timelineDuration);
        const TimeUs half = qMax<TimeUs>(1, timelineDuration / 2);
        const TimeUs inLen = qMin(audioFadeInUs, half);
        const TimeUs outLen = qMin(audioFadeOutUs, half);
        const TimeUs fromEnd = timelineDuration - rel;
        double gain = 1.0;
        if (!skipIn && inLen > 0 && rel < inLen)
            gain *= shapedProgress(static_cast<double>(rel) / static_cast<double>(inLen), FadeCurve::Smooth, {});
        if (!skipOut && outLen > 0 && fromEnd < outLen)
            gain *= shapedProgress(static_cast<double>(fromEnd) / static_cast<double>(outLen), FadeCurve::Smooth, {});
        return gain;
    }
};

} // namespace drift
