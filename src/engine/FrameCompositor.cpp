#include "FrameCompositor.h"

#include "StillImage.h"

#include "ClipReaderPool.h"
#include "CompositorFrameHistory.h"
#include "EffectCatalog.h"
#include "EffectProcessor.h"
#include "ExpressionEngine.h"
#include "FaceTrack.h"
#include "PoseTrack.h"
#include "GpuCompositor.h"
#include "GpuEffectExecutor.h"
#include "MaskApplier.h"
#include "MediaProbe.h"
#include "ReverseProxyCache.h"
#include "TextLayout.h"
#include "TransformLayer.h"
#include "core/TextAnimationPreset.h"
#include "TransitionCatalog.h"
#include "ModelAsset.h"
#include "ModelClipRenderer.h"
#include "VectorClipRenderer.h"
#include "PdfClipRenderer.h"
#include "core/Clip.h"
#include "core/ClipAnimation.h"
#include "core/MediaAsset.h"
#include "core/ShapePath.h"
#include "core/SubtitleCue.h"
#include "core/TemplateHold.h"
#include "core/TextStyle.h"
#include "core/Time.h"
#include "core/TimelineOps.h"
#include "core/Transition.h"
#ifdef DRIFT_WITH_SKIA
#include "SkiaShapePainter.h"
#include "SkiaTextPainter.h"
#endif

#include <QBrush>
#include <QColor>
#include <QFileInfo>
#include <QFont>
#include <QFontMetrics>
#include <QImageReader>
#include <QMutex>
#include <QPainter>
#include <QPainterPath>
#include <QPolygonF>
#include <QTransform>
#include <QSet>
#include <cmath>
#include <QtMath>

#include <unordered_map>

namespace {

// RenderOptions::allowProxies for the prepare() running on this thread. Preview and export can
// composite concurrently on different threads, and the flag is needed several helpers deep, so
// it rides a thread_local rather than every helper's signature.
thread_local bool t_allowProxies = false;

struct AllowProxiesScope
{
    explicit AllowProxiesScope(bool allow) : previous(t_allowProxies) { t_allowProxies = allow; }
    ~AllowProxiesScope() { t_allowProxies = previous; }
    bool previous;
};

// Mixed into every decode stream id while a composite's timeline is being read. The pool keeps
// one cursor per stream id, so without it two instances of one composite (or one instance and
// the composite's own tab) would share a cursor for each inner clip and seek it back and forth.
thread_local quint64 t_streamSalt = 0;
// Sequences being rendered on this thread, outermost first.
thread_local QStringList t_sequenceChain;
// Nested timelines already resolved for the frame prepare() is building.
thread_local QHash<QString, std::shared_ptr<const drift::Project>> *t_nestedViews = nullptr;

constexpr int kMaxCompositeDepth = 4;
// How far ahead of the first frame a clip needs its decoder opens: covers a cold 4K software
// seek or a MediaCodec open, a few hundred ms each.
constexpr drift::TimeUs kClipLookaheadUs = 1'000'000;

quint64 streamIdFor(const QString &clipId)
{
    return ClipReaderPool::streamIdForClip(clipId) ^ t_streamSalt;
}

struct NestedScope
{
    explicit NestedScope(const drift::Clip &instance) : previousSalt(t_streamSalt)
    {
        t_streamSalt = qHashMulti(t_streamSalt, instance.id);
        t_sequenceChain.append(instance.sequenceId);
    }
    ~NestedScope()
    {
        t_streamSalt = previousSalt;
        t_sequenceChain.removeLast();
    }
    quint64 previousSalt;
};

// The timeline a composite clip plays, or null when there is none or reading it would recurse.
const drift::Project *nestedProject(const drift::Project &parent, const drift::Clip &clip)
{
    if (clip.sequenceId.isEmpty() || !parent.hasSequence(clip.sequenceId)
        || t_sequenceChain.contains(clip.sequenceId) || t_sequenceChain.size() >= kMaxCompositeDepth)
        return nullptr;
    if (!t_nestedViews)
        return nullptr;
    auto it = t_nestedViews->constFind(clip.sequenceId);
    if (it == t_nestedViews->constEnd()) {
        it = t_nestedViews->insert(
            clip.sequenceId,
            std::make_shared<const drift::Project>(parent.sequenceView(clip.sequenceId)));
    }
    return it->get();
}

// The timeline inside a composite as it is at `timelineUs`, and where in it that is. A held template (0.34) stands
// still, but the videos in it play on, so it gets a view of its own for that moment.
const drift::Project *nestedProjectAt(const drift::Project &parent, const drift::Clip &clip, drift::TimeUs timelineUs,
                                      drift::TimeUs *innerUs)
{
    const drift::TimeUs sourceUs = clip.timelineToSourceUs(timelineUs);
    *innerUs = drift::nestedTimeUs(parent, clip, sourceUs);
    const drift::Project *plain = nestedProject(parent, clip);
    if (!plain || !clip.held() || sourceUs < clip.holdAtUs
        || !drift::videoRunsThroughHold(*plain, plain->tracks(), clip))
        return plain;
    const drift::TimeUs elapsedUs = qMin(clip.holdUs, sourceUs - clip.holdAtUs);
    auto view = std::make_shared<drift::Project>(*plain);
    drift::runVideosThroughHold(*plain, view->tracks(), clip, elapsedUs);
    return t_nestedViews->insert(clip.sequenceId + QLatin1Char('#') + clip.id, std::move(view))->get();
}

struct NestedViewsScope
{
    explicit NestedViewsScope(QHash<QString, std::shared_ptr<const drift::Project>> &views)
        : previous(t_nestedViews)
    {
        t_nestedViews = &views;
    }
    ~NestedViewsScope() { t_nestedViews = previous; }
    QHash<QString, std::shared_ptr<const drift::Project>> *previous;
};

// The source time a mask's media is read at. Deliberately the *host clip's* source time, not the
// mask adjustment's own span: a segmentation matte is traced from one clip's source range, so a
// later head-trim (which moves srcIn but not mediaSrcOffsetUs) or a speed change would otherwise
// slide the coverage off the picture. Every reader of a media mask must agree on this number, or
// the warm request and the composite read land on different frames.
drift::TimeUs maskMediaSourceUs(const drift::Clip &host, const drift::Mask &mask,
                                drift::TimeUs timelineUs)
{
    return qMax<drift::TimeUs>(0, host.timelineToSourceUs(timelineUs) - mask.mediaSrcOffsetUs);
}

// A mask's media can be a still as easily as a video, and the two decode through different paths.
// Suffix rather than header sniffing: this is consulted per clip per frame, and a stat plus a
// header read on every one of them would cost more than the answer is worth.
bool maskMediaIsStillImage(const QString &path)
{
    // Off the shared suffix list, not QImageReader::supportedImageFormats(). Deriving it from the
    // deployed plugins meant a build without qtimageformats classified a .webp mask as *video* and
    // handed it to FFmpeg — which decoded it, so masks quietly worked on exactly the builds where
    // image clips rendered as nothing. Same answer everywhere now; decodedStillImage has its own
    // FFmpeg fallback for the formats Qt cannot take.
    static const QSet<QString> suffixes = [] {
        QSet<QString> out;
        for (const QString &suffix : drift::imageExtensions())
            out.insert(suffix.toLower());
        return out;
    }();
    const int dot = path.lastIndexOf(QLatin1Char('.'));
    if (dot < 0)
        return false;
    return suffixes.contains(path.mid(dot + 1).toLower());
}

// Length of a looping mask video. Probing opens the file, which is far too expensive to repeat per
// frame, so the answer is cached per path — keyed on mtime and size like decodedStillImage, since
// the same path can hold different media over time.
drift::TimeUs maskMediaDurationUs(const QString &path)
{
    struct Entry
    {
        qint64 mtimeMs = 0;
        qint64 fileSize = 0;
        drift::TimeUs durationUs = 0;
    };
    static QMutex mutex;
    static std::unordered_map<QString, Entry> cache;

    const QFileInfo info(path);
    if (!info.exists())
        return 0;

    const QMutexLocker lock(&mutex);
    const auto it = cache.find(path);
    if (it != cache.end() && it->second.mtimeMs == info.lastModified().toMSecsSinceEpoch()
        && it->second.fileSize == info.size()) {
        return it->second.durationUs;
    }

    const MediaInfo probed = MediaProbe::probe(path);
    Entry entry;
    entry.mtimeMs = info.lastModified().toMSecsSinceEpoch();
    entry.fileSize = info.size();
    entry.durationUs = drift::TimeUs(probed.durationUs);
    cache[path] = entry;
    return entry.durationUs;
}

// maskMediaSourceUs, folded into the media's length for a looping mask video. The coverage read,
// its sidecar and the warm-up all use this, so the warm lands on the frame the read asks for.
drift::TimeUs maskMediaTimeUs(const drift::Clip &host, const drift::Mask &mask, drift::TimeUs timelineUs)
{
    drift::TimeUs mediaUs = maskMediaSourceUs(host, mask, timelineUs);
    if (mask.mediaLoop && !maskMediaIsStillImage(mask.mediaPath)) {
        // Wrapping needs the media's length, which only a probe knows; asking for it per frame is
        // a cache hit after the first.
        const drift::TimeUs span = maskMediaDurationUs(mask.mediaPath);
        if (span > 0)
            mediaUs = ((mediaUs % span) + span) % span;
    }
    return mediaUs;
}

// Visit every (host clip, media mask) pair that contributes at `timelineUs`, with the stream id
// the mask's media decodes under. Shared by the two collectors below and mirrored by
// buildGpuLayer, so retention, warming and the composite cannot disagree about what is read.
//
// The stream id is the *adjustment's*, not the host's: the pool keys workers by path but the
// cursor by stream id, so reusing the host's id would make the coverage fight the host's own
// media read for one cursor.
template <typename Visit>
void forEachMediaMask(const drift::Project &project, drift::TimeUs timelineUs, Visit &&visit)
{
    const QList<drift::Track> &tracks = project.tracks();
    for (int t = 0; t < tracks.size(); ++t) {
        const drift::Track &track = tracks.at(t);
        if (track.hidden)
            continue;
        // A lane's masks are gathered through the track they are nested in, where the host clips
        // that give them a source time live.
        if (track.isAdjustmentLane())
            continue;

        if (track.isAdjustment()) {
            // Standalone: it masks the canvas snapshot, so it is its own host.
            for (const drift::Clip &clip : track.clips) {
                if (clip.adjustmentKind != drift::AdjustmentKind::Mask)
                    continue;
                if (!clip.containsTime(timelineUs) || !clip.mask.isMedia())
                    continue;
                visit(clip, clip.mask, streamIdFor(clip.id));
            }
            continue;
        }

        for (const drift::Clip &clip : track.clips) {
            if (!clip.containsTime(timelineUs))
                continue;
            const QList<drift::LaneMask> laneMasks = drift::laneMasksAt(project, t, timelineUs, clip.id);
            for (const drift::LaneMask &laneMask : laneMasks) {
                if (!laneMask.mask.isMedia())
                    continue;
                visit(clip, laneMask.mask,
                      streamIdFor(laneMask.adjustmentId));
            }
            // An effects adjustment on a lane can carry a media mask of its own (the hair colour
            // of Retouch › Hair is one): it limits where its effects land, and its media is read
            // in the host clip's frame under the adjustment's id, as laneAdjustmentChain does.
            for (const int laneIndex : drift::adjustmentLaneIndexes(project, t)) {
                const drift::Track &lane = tracks.at(laneIndex);
                if (lane.hidden)
                    continue;
                for (const drift::Clip &adjustment : lane.clips) {
                    if (adjustment.adjustmentKind != drift::AdjustmentKind::VideoEffects)
                        continue;
                    if (!adjustment.containsTime(timelineUs) || adjustment.disabled)
                        continue;
                    if (!adjustment.linkedClipId.isEmpty() && adjustment.linkedClipId != clip.id)
                        continue;
                    for (const drift::Mask &mask : adjustment.maskStack()) {
                        if (mask.contributes() && mask.isMedia())
                            visit(clip, mask, streamIdFor(adjustment.id));
                    }
                }
            }
        }
    }
}

// An adjacent-clip transition draws both clips across a window centred on the cut, so each is on
// screen for part of it outside its own range, where containsTime says it is not.
QSet<QString> activeTransitionClipIds(const drift::Track &track, drift::TimeUs timelineUs)
{
    drift::TimeUs startUs = 0;
    drift::TimeUs endUs = 0;
    const drift::Transition *transition = drift::activeTransitionAt(track, timelineUs, startUs, endUs);
    if (!transition)
        return {};
    return {transition->fromClipId, transition->toClipId};
}

// Where the timeline first draws `clip`: its start, or earlier when a transition leads into it.
drift::TimeUs firstDrawnUs(const drift::Track &track, const drift::Clip &clip)
{
    drift::TimeUs firstUs = clip.timelineStart;
    for (const drift::Transition &transition : track.transitions) {
        drift::TimeUs startUs = 0;
        drift::TimeUs endUs = 0;
        if (transition.toClipId == clip.id && drift::transitionWindow(track, transition, startUs, endUs))
            firstUs = qMin(firstUs, startUs);
    }
    return firstUs;
}

void collectActivePaths(const drift::Project *project, drift::TimeUs timelineUs, QSet<QString> &videoPaths,
                        QSet<QString> &audioPaths)
{
    if (!project)
        return;

    // Retained separately from clip.path: mask media has its own reader, and dropping it here
    // would tear the worker down and re-open the file every frame.
    forEachMediaMask(*project, timelineUs,
                     [&](const drift::Clip &, const drift::Mask &mask, quint64) {
                         videoPaths.insert(mask.mediaPath);
                         if (!mask.mediaFgrPath.isEmpty() && !mask.invert)
                             videoPaths.insert(mask.mediaFgrPath);
                     });

    for (const drift::Track &track : project->tracks()) {
        if (track.hidden)
            continue;

        const QSet<QString> transitionClipIds = activeTransitionClipIds(track, timelineUs);
        for (const drift::Clip &clip : track.clips) {
            if (!clip.containsTime(timelineUs) && !transitionClipIds.contains(clip.id))
                continue;

            // A composite and its separated audio both read the nested timeline.
            if (!clip.sequenceId.isEmpty()) {
                drift::TimeUs innerUs = 0;
                if (const drift::Project *nested = nestedProjectAt(*project, clip, timelineUs, &innerUs)) {
                    const NestedScope scope(clip);
                    collectActivePaths(nested, innerUs, videoPaths, audioPaths);
                }
                continue;
            }

            if (clip.path.isEmpty())
                continue;
            // A vector clip's path is a .json/.svg, a model clip's a .glb and a PDF clip's a .pdf
            // the decoders must never open.
            if (clip.type == drift::ClipType::Shape || clip.type == drift::ClipType::Vector
                || clip.type == drift::ClipType::Model3d || clip.type == drift::ClipType::Pdf)
                continue;

            if ((track.type == drift::TrackType::Video || track.type == drift::TrackType::Shape)
                && clip.type != drift::ClipType::Text) {
                // The reversed proxy, when there is one, is what the composite actually reads —
                // retaining clip.path instead would tear down the proxy's worker every frame.
                videoPaths.insert(drift::videoReadPath(clip, t_allowProxies));
            }
            if (track.type == drift::TrackType::Audio
                || (track.isPictureTrack() && clip.type == drift::ClipType::Video)) {
                audioPaths.insert(clip.path);
            }
        }
    }
}

// Every video frame this composite will need, so the readers can decode them
// concurrently on their own threads instead of one clip at a time on ours.
//
// With `lookaheadUs` set, a video clip first drawn within that much of `timelineUs` is warmed at
// its first frame too. Otherwise its decoder only opens on the frame that needs it, and a cold open
// and seek of a 4K file stalls playback for a few hundred ms at every cut and transition.
QList<ClipReaderPool::VideoRequest> collectVideoRequests(const drift::Project *project,
                                                         drift::TimeUs timelineUs, int maxWidth,
                                                         int maxHeight, drift::TimeUs lookaheadUs)
{
    QList<ClipReaderPool::VideoRequest> requests;
    if (!project)
        return requests;

    // Mask media decodes like any other video, so warm it alongside the sources rather than
    // stalling the composite on a serial read later.
    forEachMediaMask(*project, timelineUs,
                     [&](const drift::Clip &host, const drift::Mask &mask, quint64 streamId) {
                         const drift::TimeUs mediaUs = maskMediaTimeUs(host, mask, timelineUs);
                         if (!maskMediaIsStillImage(mask.mediaPath)) {
                             requests.append(ClipReaderPool::VideoRequest{
                                 mask.mediaPath, streamId, mediaUs, maxWidth, maxHeight});
                         }
                         // The pool keys workers by path, so the sidecar reusing the mask's stream
                         // id gets its own reader rather than fighting the coverage for one.
                         if (!mask.mediaFgrPath.isEmpty() && !mask.invert
                             && !maskMediaIsStillImage(mask.mediaFgrPath)) {
                             requests.append(ClipReaderPool::VideoRequest{
                                 mask.mediaFgrPath, streamId, mediaUs, maxWidth, maxHeight});
                         }
                     });

    for (const drift::Track &track : project->tracks()) {
        if (track.hidden || track.type == drift::TrackType::Audio)
            continue;

        const QSet<QString> transitionClipIds = activeTransitionClipIds(track, timelineUs);
        for (const drift::Clip &clip : track.clips) {
            drift::TimeUs readUs = timelineUs;
            if (!clip.containsTime(timelineUs) && !transitionClipIds.contains(clip.id)) {
                if (lookaheadUs <= 0 || clip.type != drift::ClipType::Video || clip.path.isEmpty())
                    continue;
                readUs = firstDrawnUs(track, clip);
                if (readUs <= timelineUs || readUs - timelineUs > lookaheadUs)
                    continue;
            }

            if (clip.type == drift::ClipType::Composite) {
                drift::TimeUs innerUs = 0;
                if (const drift::Project *nested = nestedProjectAt(*project, clip, timelineUs, &innerUs)) {
                    const NestedScope scope(clip);
                    requests.append(collectVideoRequests(nested, innerUs, maxWidth, maxHeight, lookaheadUs));
                }
                continue;
            }

            if (clip.type != drift::ClipType::Video || clip.path.isEmpty())
                continue;

            const drift::VideoRead read = drift::resolveVideoRead(clip, readUs, t_allowProxies);
            requests.append(ClipReaderPool::VideoRequest{read.path,
                                                        streamIdFor(clip.id),
                                                        read.sourceUs,
                                                        qCeil(maxWidth / clip.sourceFrame.width()),
                                                        qCeil(maxHeight / clip.sourceFrame.height()),
                                                        clip.rotationCorrection});
        }
    }
    return requests;
}

const drift::Effect *findTimeEchoEffect(const QList<drift::Effect> &effects)
{
    for (const drift::Effect &effect : effects) {
        if (!effect.enabled)
            continue;
        if (effect.catalogId == QStringLiteral("time_echo"))
            return &effect;
    }
    return nullptr;
}

// Only worth touching the face track when something in the chain actually consumes it, so a clip
// that has been detected but is running ordinary effects pays nothing.
bool chainNeedsFace(const QList<drift::Effect> &effects)
{
    for (const drift::Effect &effect : effects) {
        if (!effect.enabled)
            continue;
        const EffectPresetEntry *def =
            effect.catalogId.isEmpty() ? nullptr : effectDefForId(effect.catalogId);
        if (def && def->needsFace)
            return true;
    }
    return false;
}

// This frame's anchors for a clip, or an empty list when nothing in the chain wants them. Shared by
// the CPU and GPU compositing paths so a face warp cannot come out differently between preview and
// export depending on which one ran.
QList<drift::FaceAnchors> faceSlotsForClip(const drift::Clip &clip,
                                           const QList<drift::Effect> &effects,
                                           drift::TimeUs timelineUs)
{
    if (clip.faceTrackPath.isEmpty() || !chainNeedsFace(effects))
        return {};
    const auto track = drift::loadFaceTrackCached(clip.faceTrackPath);
    if (!track)
        return {};
    return track->sampleAll(clip.timelineToSourceUs(timelineUs) - clip.faceTrackSrcOffsetUs);
}

bool chainNeedsPose(const QList<drift::Effect> &effects)
{
    for (const drift::Effect &effect : effects) {
        if (!effect.enabled)
            continue;
        const EffectPresetEntry *def =
            effect.catalogId.isEmpty() ? nullptr : effectDefForId(effect.catalogId);
        if (def && def->needsPose)
            return true;
    }
    return false;
}

// This frame's body pose for a clip, invalid when nothing in the chain wants it or the clip has
// not been analysed. Shared by the CPU and GPU paths, like faceSlotsForClip.
drift::BodyPose bodyPoseForClip(const drift::Clip &clip, const QList<drift::Effect> &effects,
                                drift::TimeUs timelineUs)
{
    if (clip.poseTrackPath.isEmpty() || !chainNeedsPose(effects))
        return {};
    const auto track = drift::loadPoseTrackCached(clip.poseTrackPath);
    if (!track)
        return {};
    return track->sample(clip.timelineToSourceUs(timelineUs) - clip.poseTrackSrcOffsetUs);
}

bool chainNeedsDepth(const QList<drift::Effect> &effects)
{
    for (const drift::Effect &effect : effects) {
        if (!effect.enabled)
            continue;
        const EffectPresetEntry *def =
            effect.catalogId.isEmpty() ? nullptr : effectDefForId(effect.catalogId);
        if (def && def->needsDepth)
            return true;
    }
    return false;
}

// This frame's depth map for a clip, or null when nothing in the chain wants it or the clip has
// none. Like faceSlotsForClip, shared by the CPU and GPU paths.
std::shared_ptr<const drift::DepthFrame> depthFrameForClip(const drift::Clip &clip,
                                                           const QList<drift::Effect> &effects,
                                                           drift::TimeUs timelineUs)
{
    if (clip.depthPath.isEmpty() || !chainNeedsDepth(effects))
        return nullptr;
    const auto sidecar = drift::loadDepthSidecarCached(clip.depthPath);
    if (!sidecar)
        return nullptr;
    return sidecar->frameAt(clip.timelineToSourceUs(timelineUs));
}

// A video or image clip drawn so far, as a candidate for layers above it to sit inside. The frame
// is only decoded once a layer actually asks for it; sidecar is null until the clip's depth has
// been estimated.
struct DepthOccluder
{
    int item = -1;
    std::shared_ptr<const drift::DepthSidecar> sidecar;
    drift::TimeUs sourceUs = 0;
};

bool projectHasClip(const drift::Project &project, const QString &id)
{
    bool found = false;
    project.forEachTrackList([&](const QList<drift::Track> &tracks) {
        for (const drift::Track &track : tracks) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.id == id)
                    found = true;
            }
        }
    });
    return found;
}

// "depth.occlude" places a layer at a distance inside a clip below it, so whatever in that clip is
// nearer passes in front. Its "target" param names the clip; empty — or naming a clip that no
// longer exists — means the nearest video or image clip beneath. A chosen clip that is not on
// screen at this instant occludes nothing. The effect has no pixels of its own: it only tells the
// compositor to lay the clip's depth out on the canvas and test this layer against it. Clips are
// looked for in the same scene, so inside a composite clip they stay inside it.
void applyDepthOcclusion(const drift::Project &project, GpuScene &scene, GpuLayer &layer,
                         const DepthOccluder &nearest,
                         const QHash<QString, DepthOccluder> &occluders)
{
    const drift::Effect *occlude = nullptr;
    for (const drift::Effect &effect : std::as_const(layer.effects)) {
        if (effect.enabled && effect.catalogId == QLatin1String("depth.occlude"))
            occlude = &effect;
    }
    if (!occlude)
        return;
    const EffectPresetEntry *def = effectDefForId(occlude->catalogId);
    if (!def)
        return;
    const QMap<QString, QVariant> params = resolvedEffectParameters(*occlude, *def);

    const QString target = params.value(QStringLiteral("target")).toString();
    DepthOccluder occluder = nearest;
    if (!target.isEmpty() && projectHasClip(project, target))
        occluder = occluders.value(target);
    if (occluder.item < 0 || !occluder.sidecar)
        return;

    GpuLayer &host = scene.items[occluder.item].layer;
    if (!host.emitDepthCanvas) {
        if (!host.depth)
            host.depth = occluder.sidecar->frameAt(occluder.sourceUs);
        if (!host.depth)
            return;
        host.emitDepthCanvas = true;
    }
    layer.occluderItem = occluder.item;
    layer.occludeDepth = float(params.value(QStringLiteral("depth")).toDouble());
    layer.occludeSoftness = float(params.value(QStringLiteral("softness")).toDouble());
    layer.occludeCutout = params.value(QStringLiteral("cutoutEdges")).toBool();
}

// The clip's chain as it should render *this* frame: time_echo dropped (its trail is assembled
// before the chain runs) and every keyframed parameter baked down to its value at clipTimeUs.
// Both the CPU and GPU paths go through here, so an animated parameter cannot come out different
// between preview and export.
QList<drift::Effect> resolvedClipEffects(const drift::Clip &clip, drift::TimeUs clipTimeUs)
{
    QList<drift::Effect> filtered;
    filtered.reserve(clip.effects.size());
    for (const drift::Effect &effect : clip.effects) {
        if (!effect.enabled)
            continue;
        if (effect.catalogId != QStringLiteral("time_echo"))
            filtered.append(effect.resolvedAt(clipTimeUs));
    }
    return filtered;
}

// The chain the nested adjustment lanes on `trackIndex` contribute at this instant.
//
// A lane is scoped to one track, so its effects fold into each of that track's clips inside the
// clip's own layer pass — the same place Clip::effects used to run, which is what keeps the
// clip's transform, opacity and blend carrying them. A standalone adjustment track is the other
// thing entirely: it emits its own item and snapshots the canvas.
//
// An unpinned adjustment applies by time alone: a clip is emitted only when it contains
// `timelineUs`, so a lane adjustment containing that instant overlaps it. A pinned one applies to
// `hostClipId` only — a transition draws its neighbour across the same instant.
//
// Keyframes resolve against the adjustment's own start, so an unlinked lane adjustment spanning
// several clips animates over its own span rather than restarting on each one. For a linked
// adjustment the two coincide, which is why migrated effects keyframe exactly as before.
//
// An adjustment layer's own masks scope its effects: they show only inside them, in the host
// clip's frame (where the viewer puts their handles). They ride along index-parallel in `masks`.
struct LaneChain
{
    QList<drift::Effect> effects;
    // Index-parallel with `effects`: the masks of the adjustment the effect came from, resolved at
    // this instant; empty when it has none.
    QList<QList<drift::LaneMask>> masks;
};

LaneChain laneAdjustmentChain(const drift::Project &project, int trackIndex, drift::TimeUs timelineUs,
                              const QString &hostClipId)
{
    LaneChain result;
    for (const int laneIndex : drift::adjustmentLaneIndexes(project, trackIndex)) {
        const drift::Track &lane = project.tracks().at(laneIndex);
        if (lane.hidden)
            continue;
        for (const drift::Clip &adjustment : lane.clips) {
            if (adjustment.adjustmentKind != drift::AdjustmentKind::VideoEffects)
                continue;
            if (!adjustment.containsTime(timelineUs) || adjustment.disabled)
                continue;
            if (!adjustment.linkedClipId.isEmpty() && adjustment.linkedClipId != hostClipId)
                continue;
            const drift::TimeUs localUs = timelineUs - adjustment.timelineStart;
            QList<drift::LaneMask> masks;
            for (const drift::Mask &mask : adjustment.maskStack()) {
                if (mask.contributes())
                    masks.append(drift::LaneMask{mask.isAnimated() ? mask.resolvedAt(localUs) : mask, adjustment.id});
            }
            // time_echo stays in: buildGpuLayer lifts it out for the decode, which is the only
            // place a trail can be built. Resolved here, against the adjustment's own start.
            for (const drift::Effect &effect : adjustment.effects) {
                if (!effect.enabled)
                    continue;
                result.effects.append(effect.resolvedAt(localUs));
                result.masks.append(masks);
            }
        }
    }
    return result;
}

QList<drift::Effect> laneAdjustmentEffects(const drift::Project &project, int trackIndex,
                                           drift::TimeUs timelineUs, const QString &hostClipId)
{
    return laneAdjustmentChain(project, trackIndex, timelineUs, hostClipId).effects;
}

QList<drift::Mask> plainMasks(const QList<drift::LaneMask> &laneMasks)
{
    QList<drift::Mask> out;
    out.reserve(laneMasks.size());
    for (const drift::LaneMask &laneMask : laneMasks)
        out.append(laneMask.mask);
    return out;
}

// Keyed on mtime and size as well as path: the same path can hold different
// pixels over time, and serving a stale decode would silently render the old
// image.
struct StillKey
{
    QString path;
    qint64 mtimeMs = 0;
    qint64 fileSize = 0;
    int w = 0;
    int h = 0;
    bool operator==(const StillKey &other) const
    {
        return path == other.path && mtimeMs == other.mtimeMs && fileSize == other.fileSize
               && w == other.w && h == other.h;
    }
};
struct StillKeyHash
{
    size_t operator()(const StillKey &k) const
    {
        return qHash(k.path) ^ size_t(k.mtimeMs) ^ (size_t(k.fileSize) << 7)
               ^ (size_t(k.w) << 1) ^ (size_t(k.h) << 17);
    }
};

QMutex g_stillMutex;
std::unordered_map<StillKey, QImage, StillKeyHash> g_stillCache;
// Least-recently-used first. Entries are scaled *up* to the render canvas when the source is
// smaller, so a sticker costs as much as a full frame — 32 of them is ~265 MB of RGBA8888 at
// 1080p export scale. The count cap alone never noticed that.
QList<StillKey> g_stillLru;
qint64 g_stillBytes = 0;
constexpr size_t kMaxStillEntries = 32;
#ifdef Q_OS_ANDROID
// Phones only. A desktop canvas at 4K makes one entry ~33 MB, so any fixed byte cap worth having
// there would cut the cache to a handful of entries and put per-frame still decoding back — the
// exact cost this cache exists to avoid. Desktop keeps the count cap it always had; the LRU
// eviction below is still an improvement on the wholesale clear it replaced.
constexpr qint64 kMaxStillBytes = 48LL * 1024 * 1024;
#endif

// Still images never change frame to frame, but decodeClipMediaFrame used to
// re-read and re-decode the file on every composited frame. Cache the scaled
// result per (path, size).
QImage decodedStillImage(const QString &path, int maxWidth, int maxHeight)
{
    const QFileInfo info(path);
    const StillKey key{path, info.lastModified().toMSecsSinceEpoch(), info.size(), maxWidth, maxHeight};
    {
        QMutexLocker lock(&g_stillMutex);
        const auto it = g_stillCache.find(key);
        if (it != g_stillCache.end()) {
            g_stillLru.removeOne(key);
            g_stillLru.append(key);
            return it->second;
        }
    }

    QImage image = drift::decodeStillImage(path);
    if (image.isNull())
        return {};
    image = image.convertToFormat(QImage::Format_RGBA8888);
    // Downscale only: a cropped clip asks for a bound enlarged by 1/crop, which would otherwise
    // upscale a small photo many times over just to cut most of it away again.
    if (image.width() > maxWidth || image.height() > maxHeight)
        image = image.scaled(maxWidth, maxHeight, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    const qint64 imageBytes = qint64(image.sizeInBytes());
    QMutexLocker lock(&g_stillMutex);
    // Two compositors (preview and export) can decode the same key at once; drop the older copy
    // rather than letting its bytes stay on the total forever.
    if (g_stillLru.removeOne(key)) {
        g_stillBytes -= qint64(g_stillCache[key].sizeInBytes());
        g_stillCache.erase(key);
    }
    while (!g_stillLru.isEmpty()
           && (g_stillCache.size() >= kMaxStillEntries
#ifdef Q_OS_ANDROID
               || g_stillBytes + imageBytes > kMaxStillBytes
#endif
               )) {
        const StillKey oldest = g_stillLru.takeFirst();
        g_stillBytes -= qint64(g_stillCache[oldest].sizeInBytes());
        g_stillCache.erase(oldest);
    }
    g_stillCache.emplace(key, image);
    g_stillLru.append(key);
    g_stillBytes += imageBytes;
    return image;
}

// maxWidth/maxHeight bound the decode buffer. They are deliberately *not* the
// clip's layout rect: the layout rect moves every frame under a scale keyframe,
// and a changing decode size invalidates the decoder's frame cache and forces a
// keyframe seek per frame. Decoding to a stable, canvas-bounded size and letting
// the draw step scale is both stable and cheaper.
QImage decodeClipMediaFrame(const drift::Clip &clip, drift::TimeUs timelineUs, int maxWidth, int maxHeight)
{
    if (clip.path.isEmpty())
        return {};

    if (clip.type != drift::ClipType::Image && clip.type != drift::ClipType::Video)
        return {};

    const QRectF crop = clip.sourceFrame;
    const bool framed = crop != QRectF(0, 0, 1, 1);
    // A still in steps of 256 px: one that grows a little each frame (a slow zoom, a pop) keeps the same
    // decoded picture, so its crop does not jump by a rounded pixel every frame (Jorge, 2026-10-30: pictures
    // shook) and the decode is reused; the GPU scales it onto the exact box. Video quantizes its own decode
    // size (ClipReader::decodeSizeFor).
    const bool still = clip.type == drift::ClipType::Image;
    const auto step = [still](int px) { return still ? qMax(256, (qMin(px, 65536) + 255) / 256 * 256) : px; };
    const int boundW = step(framed ? qCeil(maxWidth / crop.width()) : maxWidth);
    const int boundH = step(framed ? qCeil(maxHeight / crop.height()) : maxHeight);
    QImage image;
    if (clip.type == drift::ClipType::Image) {
        image = decodedStillImage(clip.path, boundW, boundH);
    } else {
        const drift::VideoRead read = drift::resolveVideoRead(clip, timelineUs, t_allowProxies);
        image = ClipReaderPool::instance().readVideoFrame(read.path, streamIdFor(clip.id), read.sourceUs,
                                                          boundW, boundH, clip.rotationCorrection);
    }
    if (framed && !image.isNull()) {
        const int left = qBound(0, qRound(crop.x() * image.width()), image.width() - 1);
        const int top = qBound(0, qRound(crop.y() * image.height()), image.height() - 1);
        image = image.copy(left, top,
                           qBound(1, qRound(crop.width() * image.width()), image.width() - left),
                           qBound(1, qRound(crop.height() * image.height()), image.height() - top));
    }
    return image;
}

// maxWidth/maxHeight bound the decoded frame; the returned image may be smaller
// (source-limited) and is scaled to the clip's layout rect at draw time.
// `laneMasks` is the mask stack the clip's track contributes at this instant; only the parametric
// entries apply here, since this path has no decoded media coverage to fold in.
// `laneEffects` is what the clip's lanes add (laneAdjustmentEffects), after its own chain.
QImage imageForClip(const drift::Clip &clip, const QList<drift::Mask> &laneMasks,
                    drift::TimeUs timelineUs, int maxWidth, int maxHeight,
                    int projectFps, int maxTimeEchoHistoryFrames,
                    const QList<drift::Effect> &laneEffects = {})
{
    if (clip.path.isEmpty())
        return {};

    const drift::TimeUs clipTimeUs = timelineUs - clip.timelineStart;
    const drift::Effect *timeEcho = findTimeEchoEffect(clip.effects);
    QList<drift::Effect> otherEffects = resolvedClipEffects(clip, clipTimeUs);
    for (const drift::Effect &effect : laneEffects) {
        if (effect.catalogId != QStringLiteral("time_echo"))
            otherEffects.append(effect);
        else if (!timeEcho)
            timeEcho = &effect;
    }

    QImage image;
    if (timeEcho) {
        const EffectPresetEntry *def = effectDefForId(timeEcho->catalogId);
        if (!def)
            return {};

        const QMap<QString, QVariant> params =
            resolvedEffectParameters(timeEcho->resolvedAt(clipTimeUs), *def);
        int frameCount = qBound(1, params.value(QStringLiteral("frames"), 4).toInt(), 10);
        if (maxTimeEchoHistoryFrames >= 0)
            frameCount = qMin(frameCount, maxTimeEchoHistoryFrames);
        const double decay = qBound(0.0, params.value(QStringLiteral("decay"), 0.55).toDouble(), 1.0);
        const auto blendMode =
            CompositorFrameHistory::parseEchoBlendMode(params.value(QStringLiteral("blendMode")).toString());

        const drift::TimeUs frameStepUs = drift::frameDurationUs(projectFps);
        QList<QImage> samples;
        samples.reserve(frameCount + 1);

        const QImage current = decodeClipMediaFrame(clip, timelineUs, maxWidth, maxHeight);
        if (current.isNull())
            return {};
        samples.append(current);

        for (int i = 1; i <= frameCount; ++i) {
            const drift::TimeUs pastClipUs = clipTimeUs - static_cast<drift::TimeUs>(i) * frameStepUs;
            if (pastClipUs < 0)
                break;
            const drift::TimeUs pastTimelineUs = clip.timelineStart + pastClipUs;
            const QImage past = decodeClipMediaFrame(clip, pastTimelineUs, maxWidth, maxHeight);
            if (!past.isNull())
                samples.append(past);
        }

        image = CompositorFrameHistory::applyTimeEcho(samples, decay, blendMode);
    } else {
        image = decodeClipMediaFrame(clip, timelineUs, maxWidth, maxHeight);
    }

    if (image.isNull())
        return image;

    // Mask geometry is normalized, so it applies at whatever size the decode
    // actually produced.
    if (!otherEffects.isEmpty()) {
        // Baked anchors, so this is a lookup rather than an inference: no ONNX ever runs on the
        // compositor thread, and preview and export read the same numbers.
        image = EffectProcessor::applyEffects(image, otherEffects, clipTimeUs,
                                              faceSlotsForClip(clip, otherEffects, timelineUs),
                                              depthFrameForClip(clip, otherEffects, timelineUs),
                                              bodyPoseForClip(clip, otherEffects, timelineUs));
    }
    if (!drift::masksAreInert(laneMasks))
        image = drift::applyMask(image, laneMasks, image.width(), image.height());
    return image;
}


double opacityForClip(const drift::Clip &clip, drift::TimeUs timelineUs)
{
    double value = 1.0;
    if (!clip.opacity.isEmpty()) {
        const drift::TimeUs relative = timelineUs - clip.timelineStart;
        value = qBound(0.0, clip.opacity.evaluateAt(relative), 1.0);
    }
    // Edge-relative fades ride on top of any opacity keyframes.
    return value * clip.fadeMultiplier(timelineUs);
}

double transformValue(const drift::KeyframeTrack<double> &track, drift::TimeUs relative, double defaultValue)
{
    if (track.isEmpty())
        return defaultValue;
    return track.evaluateAt(relative);
}

// Layout is stored in project pixels. Preview/export canvases may be scaled
// via renderScale — always map project → canvas here so WYSIWYG handles match.
void layoutRectForClip(const drift::Clip &clip, drift::TimeUs timelineUs, int projectWidth, int projectHeight,
                       double renderScale, double extraScale, double *xOut, double *yOut, double *wOut, double *hOut,
                       double *rotationOut = nullptr)
{
    const drift::TimeUs relative = timelineUs - clip.timelineStart;
    const double scale = renderScale * extraScale;
    *xOut = transformValue(clip.transformX, relative, 0.0) * renderScale;
    *yOut = transformValue(clip.transformY, relative, 0.0) * renderScale;
    *wOut = transformValue(clip.transformW, relative, static_cast<double>(projectWidth)) * scale;
    *hOut = transformValue(clip.transformH, relative, static_cast<double>(projectHeight)) * scale;
    const double rotation = transformValue(clip.rotation, relative, 0.0) + clip.autoOrientDegrees(relative);
    if (rotationOut)
        *rotationOut = rotation;
    // The anchor point (0.25): the box moves so the turn pivots there rather than on its centre.
    // Also without anchor keys: a size moved by a behaviour (an expression reading a Slider) grows around
    // the centre (0.30 Academy: the circle grew from its top-left corner). anchorShift is zero otherwise.
    {
        const QPointF shift = clip.anchorShift(relative, *wOut / renderScale, *hOut / renderScale, rotation);
        *xOut += shift.x() * renderScale;
        *yOut += shift.y() * renderScale;
    }
}

// The bottommost active video/image frame at this time, used to derive a blur fill.
// Track 0 is topmost, so walk tracks back-to-front and take the first hit.
QImage bottommostVisualFrame(const drift::Project &project, drift::TimeUs timelineUs, int width, int height)
{
    const QList<drift::Track> &tracks = project.tracks();
    for (int ti = tracks.size() - 1; ti >= 0; --ti) {
        const drift::Track &track = tracks.at(ti);
        if (track.hidden || track.type == drift::TrackType::Audio)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (!clip.containsTime(timelineUs))
                continue;
            if (clip.type != drift::ClipType::Video && clip.type != drift::ClipType::Image)
                continue;
            // The fill blurs the clip as it looks, lane grade included, but whole: its masks shape the
            // clip on top, not the fill behind it (as CapCut's canvas blur). With them a video cut to a
            // rounded card left a dark halo instead of filling the frame (2026-12-20).
            QImage frame = imageForClip(clip, {},
                                        timelineUs, width, height, project.fps(), -1,
                                        laneAdjustmentEffects(project, ti, timelineUs, clip.id));
            if (!frame.isNull())
                return frame;
        }
    }
    return {};
}

// ---------------------------------------------------------------------------
// GPU scene building
//
// The pixels a clip contributes before the GPU takes over: decode, plus the
// time_echo trail (which needs several decoded frames). Effects and the mask are
// deliberately left to the GPU.
QImage gpuSourceForClip(const drift::Clip &clip, drift::TimeUs timelineUs, int maxWidth, int maxHeight,
                        int projectFps, int maxTimeEchoHistoryFrames, const drift::Effect *timeEcho)
{
    if (clip.path.isEmpty())
        return {};

    if (!timeEcho)
        return decodeClipMediaFrame(clip, timelineUs, maxWidth, maxHeight);

    const EffectPresetEntry *def = effectDefForId(timeEcho->catalogId);
    if (!def)
        return {};

    const drift::TimeUs clipTimeUs = timelineUs - clip.timelineStart;
    const QMap<QString, QVariant> params =
        resolvedEffectParameters(timeEcho->resolvedAt(clipTimeUs), *def);
    int frameCount = qBound(1, params.value(QStringLiteral("frames"), 4).toInt(), 10);
    if (maxTimeEchoHistoryFrames >= 0)
        frameCount = qMin(frameCount, maxTimeEchoHistoryFrames);
    const double decay = qBound(0.0, params.value(QStringLiteral("decay"), 0.55).toDouble(), 1.0);
    const auto blendMode =
        CompositorFrameHistory::parseEchoBlendMode(params.value(QStringLiteral("blendMode")).toString());

    const drift::TimeUs frameStepUs = drift::frameDurationUs(projectFps);
    QList<QImage> samples;
    samples.reserve(frameCount + 1);

    const QImage current = decodeClipMediaFrame(clip, timelineUs, maxWidth, maxHeight);
    if (current.isNull())
        return {};
    samples.append(current);

    for (int i = 1; i <= frameCount; ++i) {
        const drift::TimeUs pastClipUs = clipTimeUs - static_cast<drift::TimeUs>(i) * frameStepUs;
        if (pastClipUs < 0)
            break;
        const QImage past =
            decodeClipMediaFrame(clip, clip.timelineStart + pastClipUs, maxWidth, maxHeight);
        if (!past.isNull())
            samples.append(past);
    }

    return CompositorFrameHistory::applyTimeEcho(samples, decay, blendMode);
}

// Prefer the preview AVFrame path for plain video; fall back to RGBA QImage
// when time_echo needs CPU blending or preview decode fails.
// `timeEcho` is the clip's own time_echo or the one a lane adjustment gives it; null for none.
void fillGpuLayerPixels(GpuLayer &layer, const drift::Clip &clip, drift::TimeUs timelineUs, int maxWidth,
                        int maxHeight, int projectFps, int maxTimeEchoHistoryFrames,
                        const drift::Effect *timeEcho)
{
    if (clip.path.isEmpty())
        return;

    if (!timeEcho && clip.type == drift::ClipType::Video) {
        const drift::VideoRead read = drift::resolveVideoRead(clip, timelineUs, t_allowProxies);
        // Same enlarged bound as collectVideoRequests and decodeClipMediaFrame, so a framed clip
        // hits the frame warmVideoFrames decoded and keeps its resolution once cropped.
        const PreviewVideoFrame video = ClipReaderPool::instance().readPreviewVideoFrame(
            read.path, streamIdFor(clip.id), read.sourceUs,
            qCeil(maxWidth / clip.sourceFrame.width()), qCeil(maxHeight / clip.sourceFrame.height()),
            clip.rotationCorrection);
        if (video.isValid()) {
            layer.video = video;
            layer.videoCrop = clip.sourceFrame;
            return;
        }
    }

    layer.source = gpuSourceForClip(clip, timelineUs, maxWidth, maxHeight, projectFps,
                                    maxTimeEchoHistoryFrames, timeEcho);
}

// The word the playhead sits on, for styles whose accent rule follows the speech. -1 for every
// other rule, which keeps their raster time-independent and therefore cached across the clip.
int karaokeWordIndex(const drift::Clip &clip, drift::TimeUs timelineUs)
{
    if (clip.textStyle.accent.rule != drift::WordAccentRule::Karaoke)
        return -1;
    const QString text = clip.textContent.isEmpty() ? clip.name : clip.textContent;
    return drift::activeWordIndexAt(text, clip.timelineStart,
                                    clip.timelineStart + clip.timelineDuration, timelineUs);
}

int karaokeWordIndex(const drift::Clip &clip, const drift::SubtitleCue &cue, drift::TimeUs localUs)
{
    if (clip.textStyle.accent.rule != drift::WordAccentRule::Karaoke)
        return -1;
    return drift::activeWordIndexAt(cue, localUs);
}

// CapCut-style body intro/outro/combo: opacity/offset/scale/rotation on top of fades and text
// anims. A preset may also turn the clip in depth (`turnX` / `turnY`, added to its 3D pose) and
// add a blur and catalog effects for this frame.
void applyClipBodyAnimation(GpuLayer &layer, const drift::Clip &clip, drift::TimeUs timelineUs, double layoutW,
                            double layoutH, QRectF *destRect, double *opacity, double *rotation, double *turnX,
                            double *turnY)
{
    if (!destRect || !opacity || !rotation)
        return;
    if (clip.type == drift::ClipType::Audio || clip.type == drift::ClipType::Subtitle)
        return;
    if (!drift::clipAnimationActive(clip.animIn) && !drift::clipAnimationActive(clip.animOut)
        && !drift::clipAnimationActive(clip.animCombo))
        return;

    const drift::ClipAnimSample body =
        drift::evaluateClipAnimation(clip.timelineStart, clip.timelineDuration, clip.animIn,
                                     clip.animOut, timelineUs, layoutW, layoutH, clip.animCombo);
    *opacity *= body.opacity;
    destRect->translate(body.dx, body.dy);
    const double sx = body.scale * body.scaleX;
    const double sy = body.scale * body.scaleY;
    if (!qFuzzyCompare(sx, 1.0) || !qFuzzyCompare(sy, 1.0)) {
        const QPointF centre = destRect->center();
        destRect->setSize(QSizeF(destRect->width() * sx, destRect->height() * sy));
        destRect->moveCenter(centre);
    }
    *rotation += body.rotationDeg;
    if (turnX)
        *turnX += body.rotationX;
    if (turnY)
        *turnY += body.rotationY;
    if (body.blurPx > 0.5) {
        drift::Effect blur;
        blur.catalogId = QStringLiteral("builtin.effects.gaussian_blur");
        blur.parameters.insert(QStringLiteral("u_blurRadius"), body.blurPx);
        layer.effects.append(blur);
    }
    for (const drift::ClipAnimSampleEffect &sampled : body.effects) {
        drift::Effect effect;
        effect.catalogId = sampled.effectId;
        for (auto it = sampled.params.constBegin(); it != sampled.params.constEnd(); ++it)
            effect.parameters.insert(it.key(), it.value());
        layer.effects.append(effect);
    }
}

// Layer styles (0.26): grows the layer's rect by the room its effects draw past the box, and
// records it as a fraction for the GPU side. Layers with masks keep their box (their masks are
// laid out on it).
void applyEffectPadding(GpuLayer &layer, double renderScale)
{
    layer.renderScale = renderScale;
    if (layer.effects.isEmpty() || !drift::masksAreInert(layer.masks) || layer.rect.width() < 1.0
        || layer.rect.height() < 1.0)
        return;
    double pad = 0.0;
    for (const drift::Effect &effect : layer.effects) {
        if (!effect.enabled)
            continue;
        const EffectPresetEntry *def = effectDefForId(effect.catalogId);
        if (!def
            || (def->paddingParams.isEmpty() && def->paddingPercentParams.isEmpty() && def->paddingExtra <= 0.0))
            continue;
        const QMap<QString, QVariant> params = resolvedEffectParameters(effect, *def);
        double room = def->paddingExtra;
        for (const QString &key : def->paddingParams)
            room += qAbs(params.value(key).toDouble());
        const double side = qMax(layer.rect.width(), layer.rect.height()) / qMax(1e-6, renderScale);
        // Never more than the layer's own length: a bend past 90° curls back inside that reach.
        double percentRoom = 0.0;
        for (const QString &key : def->paddingPercentParams)
            percentRoom += qAbs(params.value(key).toDouble()) / 100.0 * def->paddingPercentFactor * side;
        room += qMin(percentRoom, side);
        pad = qMax(pad, room);
    }
    if (pad <= 0.0)
        return;
    const double px = qMin(pad * renderScale, 2048.0);
    layer.padFractionX = px / layer.rect.width();
    layer.padFractionY = px / layer.rect.height();
    layer.rect.adjust(-px, -px, px, px);
}

// The box and turn a clip is laid out at `timelineUs`, its body animation included, before any
// parent: the geometry motion blur samples across the shutter.
void clipGeometryAt(const drift::Clip &clip, drift::TimeUs timelineUs, int projectWidth, int projectHeight,
                    double renderScale, QRectF *rect, double *rotation)
{
    timelineUs = clip.posterizedTimelineUs(timelineUs); // Posterize Time (0.32): held between its steps
    double x = 0.0, y = 0.0, w = 0.0, h = 0.0, rot = 0.0;
    layoutRectForClip(clip, timelineUs, projectWidth, projectHeight, renderScale, 1.0, &x, &y, &w, &h, &rot);
    QRectF box(x, y, w, h);
    double opacity = 1.0;
    GpuLayer scratch;
    applyClipBodyAnimation(scratch, clip, timelineUs, w, h, &box, &opacity, &rot, nullptr, nullptr);
    *rect = box;
    *rotation = rot;
}

// Motion blur (0.26): where `layer` (already built and parented for `timelineUs`) is at each
// sub-frame of the project's shutter, centred on the frame as After Effects' default phase.
// Nothing when the clip does not move over the shutter, so a still clip costs one draw.
void addMotionBlurSamples(GpuLayer &layer, const drift::Project &project, const drift::Clip &clip,
                          int trackIndex, drift::TimeUs timelineUs, double renderScale,
                          bool trackParentActive)
{
    // A corner pin warps through the parent too; such a clip is left sharp.
    if (!clip.motionBlur || layer.screenSpace || clip.cornerPinEnabled)
        return;
    const double shutterDeg = project.motionBlurShutterDeg();
    const int samples = project.motionBlurSamples();
    if (shutterDeg <= 0.0 || samples < 2)
        return;
    const drift::TimeUs frame = drift::frameDurationUs(project.fps());
    const double span = double(frame) * shutterDeg / 360.0;

    QRectF refRect;
    double refRotation = 0.0;
    clipGeometryAt(clip, timelineUs, project.width(), project.height(), renderScale, &refRect, &refRotation);
    if (refRect.width() < 0.5 || refRect.height() < 0.5)
        return;
    // The layer's own rect can differ from the layout box (a text's bleed margin): each sample
    // carries it the way the box moved, so the margin rides along.
    const QRectF base = layer.rect;
    const double kx = base.width() / refRect.width();
    const double ky = base.height() / refRect.height();
    const QPointF offset = base.center() - refRect.center();

    QList<GpuLayer::MotionSample> out;
    out.reserve(samples);
    bool moves = false;
    const QTransform ownParentNow = layer.parent;
    for (int k = 0; k < samples; ++k) {
        const drift::TimeUs t = timelineUs + drift::TimeUs(std::llround(-span / 2.0 + span * (k + 0.5) / samples));
        QRectF rect;
        double rotation = 0.0;
        clipGeometryAt(clip, t, project.width(), project.height(), renderScale, &rect, &rotation);
        GpuLayer::MotionSample sample;
        const QSizeF size(rect.width() * kx, rect.height() * ky);
        const QPointF scaledOffset(offset.x() * rect.width() / refRect.width(),
                                   offset.y() * rect.height() / refRect.height());
        sample.rect = QRectF(QPointF(0, 0), size);
        sample.rect.moveCenter(rect.center() + scaledOffset);
        sample.rotation = layer.rotation + (rotation - refRotation);

        // Parents at the sub-frame: the clip's own, then the transform layers over its track.
        QTransform parent;
        bool hasParent = false;
        bool clipActive = false;
        const QTransform clipParent = drift::clipParentMatrix(project, clip, t, renderScale, &clipActive);
        if (clipActive) {
            parent = clipParent;
            hasParent = true;
        }
        if (trackParentActive) {
            const QList<drift::TransformParent> parents = drift::transformParentsAt(project, t, renderScale);
            if (trackIndex >= 0 && trackIndex < parents.size() && parents.at(trackIndex).hasParent) {
                parent = hasParent ? parent * parents.at(trackIndex).matrix : parents.at(trackIndex).matrix;
                hasParent = true;
            }
        }
        sample.parent = parent;
        sample.hasParent = hasParent;
        moves = moves || qAbs(sample.rect.x() - base.x()) > 0.25 || qAbs(sample.rect.y() - base.y()) > 0.25
                || qAbs(sample.rect.width() - base.width()) > 0.25
                || qAbs(sample.rect.height() - base.height()) > 0.25
                || qAbs(sample.rotation - layer.rotation) > 0.05
                || (hasParent != layer.hasParent) || (hasParent && parent != ownParentNow);
        out.append(sample);
    }
    if (moves)
        layer.motionSamples = out;
}

// One media file's pixels at `mediaUs`. Video goes through the preview read, the same path
// collectVideoRequests warms: reading it as a QImage instead made the warm-up a second decode that
// moved the stream's cursor past the frame the image read then asked for, and every mask frame
// paid a CPU RGBA conversion plus a full RGBA upload.
MaskMediaFrame decodeMaskMedia(const QString &path, quint64 streamId, drift::TimeUs mediaUs,
                               int canvasWidth, int canvasHeight)
{
    MaskMediaFrame out;
    if (maskMediaIsStillImage(path))
        out.image = decodedStillImage(path, canvasWidth, canvasHeight);
    else
        out.video = ClipReaderPool::instance().readPreviewVideoFrame(path, streamId, mediaUs,
                                                                      canvasWidth, canvasHeight);
    return out;
}

// The stack, plus this frame's decoded coverage for each media entry. Media is decoded here
// because this is the only place that knows the frame time; the GPU fold consumes the pair.
void fillGpuLayerMasks(GpuLayer &layer, const drift::Clip &host,
                       const QList<drift::LaneMask> &laneMasks, drift::TimeUs timelineUs,
                       int canvasWidth, int canvasHeight)
{
    if (laneMasks.isEmpty())
        return;

    layer.masks.reserve(laneMasks.size());
    for (const drift::LaneMask &laneMask : laneMasks)
        layer.masks.append(laneMask.mask);

    layer.maskMedia.resize(layer.masks.size());
    for (int i = 0; i < laneMasks.size(); ++i) {
        const drift::Mask &mask = laneMasks.at(i).mask;
        if (!mask.isMedia())
            continue;

        const quint64 streamId = streamIdFor(laneMasks.at(i).adjustmentId);
        const drift::TimeUs mediaUs = maskMediaTimeUs(host, mask, timelineUs);
        // Media that failed to decode must not silently blank the clip — a null entry
        // contributes nothing rather than covering nothing.
        layer.maskMedia[i] =
            decodeMaskMedia(mask.mediaPath, streamId, mediaUs, canvasWidth, canvasHeight);

        // The decontaminated foreground, when the cutout produced one. Bound only for a lone
        // media mask, which is what a segmentation makes: with a stack there is no single entry
        // whose colours the layer should take. Skipped when inverted — inverting a cutout keeps
        // the background, and giving that the subject's colours would be plainly wrong.
        if (laneMasks.size() == 1 && !mask.mediaFgrPath.isEmpty() && !mask.invert) {
            layer.fgr = decodeMaskMedia(mask.mediaFgrPath, streamId, mediaUs, canvasWidth,
                                        canvasHeight);
        }
    }
}

// A text's masks are placed on its layout box, which is where the preview draws their handles,
// but its layer is that box grown by the bleed for strokes, shadows and motion. Re-expressed in
// the layer's frame they cut where they were drawn. The two frames are never turned relative to
// each other, so this is a per-axis scale and offset.
QList<drift::LaneMask> masksInLayerFrame(const QList<drift::LaneMask> &laneMasks, const QRectF &frame,
                                        const QRectF &layerRect)
{
    if (frame.isEmpty() || layerRect.isEmpty() || frame == layerRect)
        return laneMasks;
    const double sx = frame.width() / layerRect.width();
    const double sy = frame.height() / layerRect.height();
    const double ox = (frame.left() - layerRect.left()) / layerRect.width();
    const double oy = (frame.top() - layerRect.top()) / layerRect.height();
    const auto map = [&](const QPointF &p) { return QPointF(ox + p.x() * sx, oy + p.y() * sy); };
    QList<drift::LaneMask> out = laneMasks;
    for (drift::LaneMask &entry : out) {
        drift::Mask &mask = entry.mask;
        const QPointF centre = map(QPointF(mask.x, mask.y));
        mask.x = centre.x();
        mask.y = centre.y();
        mask.w *= sx;
        mask.h *= sy;
        // A fraction of the frame's shorter side.
        mask.expand *= std::min(frame.width(), frame.height()) / std::min(layerRect.width(), layerRect.height());
        for (QPointF &point : mask.points)
            point = map(point);
        for (auto it = mask.pathKeys.begin(); it != mask.pathKeys.end(); ++it) {
            for (QPointF &point : it.value())
                point = map(point);
        }
    }
    return out;
}

// `laneMasks` is the whole mask stack the clip's track contributes at this instant. Masks live on
// the track's lanes rather than on the clip, so one spanning a cut reaches both clips and each
// rasterizes it in its own frame space.
#ifdef DRIFT_WITH_SKIA
std::shared_ptr<const drift::text::FragmentSet> textFragments(const drift::TextStyle &style, const QString &text,
                                                              const QRectF &layoutRect, double renderScale,
                                                              int activeWordIndex)
{
    const drift::ResolvedTextAnimation anim = drift::resolveTextAnimation(style.animation);
    return drift::text::fragmentsFor(text, style, layoutRect.width(), layoutRect.height(), renderScale,
                                     activeWordIndex, drift::text::splitFor(anim.resolved, style));
}
#endif

// The pixels of a text block at this instant: the layout's fragments, the animator engine's
// frame for them and the Skia painter. Returns the destination rect (layout rect grown by the
// bleed) and the whole-block motion that rides on the layer; the layer is left without pixels
// when there is nothing to draw. `windowStart/Duration` is the clip, or the cue for subtitles.
QRectF fillTextLayer(GpuLayer &layer, const drift::TextStyle &plainStyle, const QString &text,
                     const QRectF &layoutRect, double renderScale, int activeWordIndex,
                     drift::TimeUs windowStartUs, drift::TimeUs windowDurationUs, drift::TimeUs timelineUs,
                     drift::textanim::BlockProps *block, bool atRest = false)
{
    *block = drift::textanim::BlockProps{};
    const drift::TextStyle style = drift::hasWordMarks(text) ? drift::withWordMarkDefaults(plainStyle) : plainStyle;
#ifdef DRIFT_WITH_SKIA
    const drift::ResolvedTextAnimation anim = drift::resolveTextAnimation(style.animation);
    drift::skia::TextPaintRequest request;
    request.style = style;
    // An animated counter shows its number at this instant of the clip (the text being edited
    // stays as typed). Preview and export draw through here, not through makeTextPainter(clip, …).
    QString shown = text;
    if (style.counter && !atRest && windowDurationUs > 0) {
        const double land = style.counterSeconds > 0.0
                                ? std::min(1.0, double(drift::secondsToUs(style.counterSeconds)) / double(windowDurationUs))
                                : 0.85;
        const double progress =
            double(qBound<drift::TimeUs>(0, timelineUs - windowStartUs, windowDurationUs)) / double(windowDurationUs);
        shown = drift::counterTextAt(text, style.counterFrom, progress, land,
                                      style.counterCurve == QLatin1String("linear"));
    }
    request.set = textFragments(style, shown, layoutRect, renderScale, activeWordIndex);
    if (!request.set || request.set->frags.isEmpty())
        return {};
    // The inline editor shows the text as it will rest: the default frame is the identity, with
    // nothing hidden, wiped or typed out. Keyframed style properties were resolved by the caller.
    if (!atRest) {
        const drift::textanim::EvalContext ctx = drift::text::evalContextFor(
            style, layoutRect, renderScale, windowStartUs, windowDurationUs, timelineUs, activeWordIndex);
        request.frame = drift::textanim::evaluateTextAnimation(anim.set, anim.resolved, request.set->infos,
                                                               request.set->domains, ctx);
        request.envelope = drift::textanim::animationBounds(anim.resolved, ctx, &anim.set.caret);
    }
    request.layoutRect = layoutRect;
    request.renderScale = renderScale;
    request.timeSec = drift::usToSeconds(qMax<drift::TimeUs>(0, timelineUs - windowStartUs));
    request.anchorGrouping = anim.set.anchorGrouping;
    request.anchorAlignment = anim.set.anchorAlignment;
    *block = request.frame.block;
    const drift::skia::TextPainterResult painted = drift::skia::makeTextPainter(request);
    layer.vector = painted.painter;
    return painted.rect;
#else
    Q_UNUSED(layer); Q_UNUSED(style); Q_UNUSED(text); Q_UNUSED(layoutRect); Q_UNUSED(renderScale);
    Q_UNUSED(activeWordIndex); Q_UNUSED(windowStartUs); Q_UNUSED(windowDurationUs); Q_UNUSED(timelineUs);
    static bool warned = false;
    if (!warned) {
        warned = true;
        qWarning("text clips need DRIFT_WITH_SKIA; nothing drawn");
    }
    return {};
#endif
}

// Corner pin: the placed (rotated) rect's corners moved by the clip's offsets, as a perspective
// map composed before any transform-layer parent. The compositor's parent path takes a projective
// QTransform (liftParent keeps its third row), so the warp is real perspective, not a shear.
void applyCornerPin(GpuLayer &layer, const drift::Clip &clip, double renderScale)
{
    if (!clip.cornerPinEnabled || clip.cornerPin.size() != 4 || layer.screenSpace || layer.rect.isEmpty())
        return;
    bool moved = false;
    for (const QPointF &corner : clip.cornerPin)
        moved = moved || !corner.isNull();
    if (!moved)
        return;
    QTransform turn;
    turn.translate(layer.rect.center().x(), layer.rect.center().y());
    turn.rotate(layer.rotation);
    turn.translate(-layer.rect.center().x(), -layer.rect.center().y());
    const QPolygonF from{turn.map(layer.rect.topLeft()), turn.map(layer.rect.topRight()),
                         turn.map(layer.rect.bottomRight()), turn.map(layer.rect.bottomLeft())};
    QPolygonF to = from;
    for (int i = 0; i < 4; ++i)
        to[i] += clip.cornerPin.at(i) * renderScale;
    QTransform warp;
    if (!QTransform::quadToQuad(from, to, warp))
        return;
    layer.parent = layer.hasParent ? warp * layer.parent : warp;
    layer.hasParent = true;
}

// Whole-block motion (opacity, offset, scale, rotation, blur) rides on the GPU layer, never on
// the pixels, so the painter's image stays the same size for every frame.
void applyTextBlockMotion(GpuLayer &layer, const drift::textanim::BlockProps &block, QRectF *destRect,
                          double *opacity, double *rotation)
{
    destRect->translate(block.dx, block.dy);
    if (!qFuzzyCompare(block.scaleX, 1.0) || !qFuzzyCompare(block.scaleY, 1.0)) {
        const QPointF centre = destRect->center();
        destRect->setSize(QSizeF(destRect->width() * block.scaleX, destRect->height() * block.scaleY));
        destRect->moveCenter(centre);
    }
    *opacity *= block.opacity;
    *rotation += block.rotation;
    if (block.blurPx > 0.5) {
        drift::Effect blur;
        blur.catalogId = QStringLiteral("builtin.effects.gaussian_blur");
        blur.parameters.insert(QStringLiteral("u_blurRadius"), block.blurPx);
        layer.effects.append(blur);
    }
}

// A layer that draws nothing, holding a place for the editor's decorations on empty text.
class BlankPainter final : public drift::skia::VectorPainter
{
public:
    explicit BlankPainter(QSize size) : m_size(size) {}
    QSize size() const override { return m_size; }
    quint64 cacheKey() const override { return 1; }
    void paint(SkCanvas &) const override {}

private:
    QSize m_size;
};

// Pass Through (0.32): whether a composite stands exactly as its own layers would — filling the canvas, unturned,
// unflipped, opaque, with no effects, masks, matte, blend, animation, 3D, parent, motion blur or posterize of its
// own. Only then can its layers join the parent's stack without changing the picture (save what an adjustment
// inside it now reaches). The caller checks what the track adds (lane effects and masks, a parent track, a camera).
bool passThroughInPlace(const drift::Clip &clip, drift::TimeUs timelineUs, int projectWidth, int projectHeight,
                        double renderScale, int width, int height)
{
    if (clip.blendMode != drift::BlendMode::Normal || clip.flipH || clip.flipV || clip.cornerPinEnabled
        || clip.layer3d || !clip.parentId.isEmpty() || clip.motionBlur || clip.posterizeFps > 0.0
        || clip.matteMode != drift::Clip::TrackMatte::None)
        return false;
    for (const drift::Effect &effect : clip.effects) {
        if (effect.enabled)
            return false;
    }
    for (const drift::Mask &mask : clip.maskStack()) {
        if (mask.contributes())
            return false;
    }
    if (drift::clipAnimationActive(clip.animIn) || drift::clipAnimationActive(clip.animOut)
        || drift::clipAnimationActive(clip.animCombo))
        return false;
    if (opacityForClip(clip, timelineUs) < 0.999)
        return false;
    double x = 0.0, y = 0.0, w = 0.0, h = 0.0, rotation = 0.0;
    layoutRectForClip(clip, timelineUs, projectWidth, projectHeight, renderScale, 1.0, &x, &y, &w, &h, &rotation);
    return std::abs(rotation) < 1e-3 && std::abs(x) < 0.5 && std::abs(y) < 0.5 && std::abs(w - width) < 0.5
           && std::abs(h - height) < 0.5;
}

GpuScene buildGpuScene(const drift::Project &project, drift::TimeUs timelineUs, int width, int height,
                       double renderScale, const FrameCompositor::RenderOptions &options,
                       bool nested = false);

GpuLayer buildGpuLayer(const drift::Project &project, const drift::Clip &clip,
                       drift::TimeUs timelineUs, int projectWidth,
                       int projectHeight, double renderScale, int canvasWidth, int canvasHeight,
                       int projectFps, int maxTimeEchoHistoryFrames,
                       const LaneChain &lane = {},
                       const QList<drift::LaneMask> &laneMasks = {},
                       bool editingText = false)
{
    GpuLayer layer;
    // Posterize Time (0.32): the whole clip — transform, keys, shape, effects, media — at its own lower rate.
    timelineUs = clip.posterizedTimelineUs(timelineUs);

    const drift::TimeUs clipTimeUs = timelineUs - clip.timelineStart;

    // A time_echo is a trail of decoded frames, not a shader pass, so a lane's one is taken out of
    // the chain and handed to the decode. The clip's own, if it has one, wins.
    const drift::Effect *timeEcho = findTimeEchoEffect(clip.effects);
    drift::Effect laneEcho;
    QList<drift::Effect> laneChain;
    QList<QList<drift::LaneMask>> laneChainMasks;
    laneChain.reserve(lane.effects.size());
    for (int i = 0; i < lane.effects.size(); ++i) {
        const drift::Effect &effect = lane.effects.at(i);
        if (effect.catalogId != QStringLiteral("time_echo")) {
            laneChain.append(effect);
            laneChainMasks.append(lane.masks.value(i));
        } else if (!timeEcho) {
            laneEcho = effect;
            timeEcho = &laneEcho;
        }
    }

    double x = 0.0;
    double y = 0.0;
    double w = 0.0;
    double h = 0.0;
    double rotation = 0.0;
    layoutRectForClip(clip, timelineUs, projectWidth, projectHeight, renderScale, 1.0, &x, &y, &w, &h,
                      &rotation);
    if (w <= 0.5 || h <= 0.5)
        return layer;

    const int layoutW = qMax(1, qRound(w));
    const int layoutH = qMax(1, qRound(h));

    const QRectF layoutRect(x, y, w, h);
    QRectF destRect = layoutRect;
    double opacity = opacityForClip(clip, timelineUs);
    // Turns in depth from the text's block motion and the clip's animation presets, added to the
    // clip's own 3D pose once it is set.
    double turnX = 0.0;
    double turnY = 0.0;

    // Keyframed style scalars are baked for this instant; the renderers only see numbers.
    drift::Clip resolvedText;
    const drift::Clip *textClip = &clip;
    if ((clip.type == drift::ClipType::Text || clip.type == drift::ClipType::Subtitle)
        && clip.textStyle.isAnimated()) {
        resolvedText = clip;
        resolvedText.textStyle = clip.textStyle.resolvedAt(clipTimeUs);
        textClip = &resolvedText;
    }

    // The rect a text's pixels cover before its block motion, when it differs from the layout box.
    QRectF maskLayerRect;
    if (clip.type == drift::ClipType::Text) {
        // The painter's image carries a bleed margin for the strokes, shadows, box and the
        // animation envelope, so its destination rect is wider than the layout rect.
        drift::textanim::BlockProps block;
        // Being edited, the text is what the editor holds, empty or not: the clip name is only
        // the stand-in for a clip that has never had text.
        // A size keyed about its anchor scales the letters with the box, as a layer (Clip::keyedTextScale).
        const double keyedScale = editingText ? 0.0 : clip.keyedTextScale(clipTimeUs);
        QRectF rasterRect =
            fillTextLayer(layer, textClip->textStyle,
                          editingText || !clip.textContent.isEmpty() ? clip.textContent : clip.name, layoutRect,
                          keyedScale > 0.0 ? renderScale * keyedScale : renderScale,
                          karaokeWordIndex(clip, timelineUs), clip.timelineStart,
                          clip.timelineDuration, timelineUs, &block, editingText);
        if (editingText && !layer.hasPixels()) {
            // Empty or blank text paints nothing, but the layer must exist for the caret's.
            layer.vector = std::make_shared<BlankPainter>(QSize(layoutW, layoutH));
            rasterRect = layoutRect;
        }
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
        destRect = rasterRect;
        maskLayerRect = rasterRect;
        applyTextBlockMotion(layer, block, &destRect, &opacity, &rotation);
        turnX += block.rotationX;
        turnY += block.rotationY;
    } else if (clip.type == drift::ClipType::Subtitle) {
        const drift::TimeUs localUs = timelineUs - clip.timelineStart;
        const drift::SubtitleCue *cue = activeSubtitleCueAt(clip.subtitleCues, localUs);
        if (!cue || cue->text.trimmed().isEmpty())
            return layer;

        // A caption with a look of its own (a preset) or a place of its own (top, middle) for just
        // that line; the rest of the clip keeps the clip's.
        std::optional<drift::TextStyle> ownStyle;
        if (!cue->styleId.isEmpty())
            ownStyle = drift::textStyleForPresetId(cue->styleId);
        // Each voice in its colour, when the speakers were told apart.
        if (cue->speaker >= 0 && cue->speaker < clip.subtitleSpeakers.size()
            && clip.subtitleSpeakers.at(cue->speaker).color.isValid()) {
            if (!ownStyle)
                ownStyle = textClip->textStyle;
            ownStyle->setPrimaryColor(clip.subtitleSpeakers.at(cue->speaker).color);
        }
        QRectF cueRect = layoutRect;
        const double canvasH = projectHeight * renderScale;
        if (cue->place == QLatin1String("top"))
            cueRect.moveTop(canvasH * 0.08);
        else if (cue->place == QLatin1String("middle"))
            cueRect.moveCenter(QPointF(cueRect.center().x(), canvasH * 0.5));

        // Each cue animates in and out on its own window, so cues play one after another.
        drift::textanim::BlockProps block;
        const QRectF rasterRect =
            fillTextLayer(layer, ownStyle ? *ownStyle : textClip->textStyle, cue->text, cueRect, renderScale,
                          karaokeWordIndex(clip, *cue, localUs), clip.timelineStart + cue->startUs,
                          cue->endUs - cue->startUs, timelineUs, &block);
        if (!layer.hasPixels())
            return layer;
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
        destRect = rasterRect;
        maskLayerRect = rasterRect;
        applyTextBlockMotion(layer, block, &destRect, &opacity, &rotation);
        turnX += block.rotationX;
        turnY += block.rotationY;
    } else if (clip.type == drift::ClipType::Shape) {
#ifdef DRIFT_WITH_SKIA
        // The painter's image carries a bleed margin for strokes, shadows and glows, so its
        // destination rect is wider than the layout rect.
        drift::skia::ShapePaintRequest request;
        request.style = clip.shapeStyle.isAnimated() ? clip.shapeStyle.resolvedAt(clipTimeUs) : clip.shapeStyle;
        request.layoutRect = layoutRect;
        request.renderScale = renderScale;
        request.timeSec = drift::usToSeconds(qMax<drift::TimeUs>(0, clipTimeUs));
        const drift::skia::ShapePainterResult painted = drift::skia::makeShapePainter(request);
        layer.vector = painted.painter;
        destRect = painted.rect;
        // A lane mask is drawn in the layout box, not in the stroke's or glow's bleed (0.30).
        maskLayerRect = painted.rect;
#else
        static bool warned = false;
        if (!warned) {
            warned = true;
            qWarning("shape clips need DRIFT_WITH_SKIA; nothing drawn");
        }
#endif
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
    } else if (clip.type == drift::ClipType::Vector) {
        drift::vec::RenderRequest request;
        // Keyframed SVG overrides are baked for this instant; the renderer only sees values.
        request.keyframed = clip.vector.isAnimated();
        request.source = request.keyframed ? clip.vector.resolvedAt(clipTimeUs) : clip.vector;
        request.size = QSize(layoutW, layoutH);
        // Speed, curves and reverse are the ordinary source remap; the renderer adds the
        // start offset and folds by the loop mode.
        request.animUs = clip.timelineToSourceUs(timelineUs) - clip.srcIn;
        layer.vector = drift::vec::makePainter(request);
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
    } else if (clip.type == drift::ClipType::Pdf) {
        layer.source = drift::renderPdfViewport(
            clip.pdf.resolvedAt(clip.timelineToSourceUs(timelineUs) - clip.srcIn),
            QSize(layoutW, layoutH));
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
    } else if (clip.type == drift::ClipType::Model3d) {
        drift::model3d::RenderRequest request;
        request.path = clip.path;
        request.source = clip.model3d.isAnimated() ? clip.model3d.resolvedAt(clipTimeUs) : clip.model3d;
        request.animUs = clip.timelineToSourceUs(timelineUs) - clip.srcIn;
        // The model sits in the world like any 3D layer, its bounding box fitted to the clip rect.
        request.rect = layoutRect;
        request.rotation = rotation;
        request.pose.rotationX = transformValue(clip.rotationX, clipTimeUs, 0.0);
        request.pose.rotationY = transformValue(clip.rotationY, clipTimeUs, 0.0);
        request.pose.positionZ = transformValue(clip.positionZ, clipTimeUs, 0.0) * renderScale;
        request.pose.perspective =
            transformValue(clip.perspective, clipTimeUs, drift::kDefaultClipPerspective) * renderScale;
        request.canvas = QSizeF(canvasWidth, canvasHeight);
        layer.model3d = drift::model3d::makeDrawRequest(request);
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
        // The model is drawn already in place, through the viewpoint, into a canvas-sized layer:
        // nothing can be clipped at a rect edge, and the layer itself is not moved again.
        destRect = QRectF(0, 0, canvasWidth, canvasHeight);
        rotation = 0.0;
        layer.screenSpace = true;
    } else if (clip.type == drift::ClipType::Composite) {
        drift::TimeUs innerUs = 0;
        if (const drift::Project *nested = nestedProjectAt(project, clip, timelineUs, &innerUs)) {
            const NestedScope scope(clip);
            FrameCompositor::RenderOptions nestedOptions;
            nestedOptions.maxTimeEchoHistoryFrames = maxTimeEchoHistoryFrames;
            auto scene = std::make_shared<GpuScene>(
                buildGpuScene(*nested, innerUs, canvasWidth, canvasHeight, renderScale, nestedOptions, true));
            if (!scene->items.isEmpty())
                layer.nested = std::move(scene);
        }
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
    } else {
        // Bounded by the canvas, not the layout rect — see decodeClipMediaFrame.
        fillGpuLayerPixels(layer, clip, timelineUs, canvasWidth, canvasHeight, projectFps,
                           maxTimeEchoHistoryFrames, timeEcho);
        layer.effects = resolvedClipEffects(clip, clipTimeUs);
    }

    if (!layer.hasPixels())
        return layer;

    if (!editingText)
        applyClipBodyAnimation(layer, clip, timelineUs, w, h, &destRect, &opacity, &rotation, &turnX, &turnY);

    fillGpuLayerMasks(layer, clip,
                      maskLayerRect.isEmpty() ? laneMasks : masksInLayerFrame(laneMasks, layoutRect, maskLayerRect),
                      timelineUs, canvasWidth, canvasHeight);
    layer.rect = destRect;
    layer.rotation = rotation;
    // Depth sorting needs a pose to sort by, and the dest-reading blend modes copy the canvas
    // aside before they draw, which a depth test cannot see through. Enforced here as well as in
    // the setter, so an imported or hand-edited project cannot ask for something undrawable.
    // Two or more 3D layers on screen at once are sorted by depth on their own (0.29: the faces of a turning prism
    // drew in track order, the back one over the front). Only opaque ones: the depth test drops pixels under half
    // alpha, so a fading layer keeps track order rather than vanishing.
    const auto active3d = [&project, timelineUs]() {
        int n = 0;
        for (const drift::Track &t : project.tracks()) {
            if (t.hidden || t.isAdjustmentLane())
                continue;
            for (const drift::Clip &c : t.clips)
                n += (c.layer3d && c.containsTime(timelineUs)) ? 1 : 0;
        }
        return n;
    };
    const bool autoDepth = clip.layer3d && opacity >= 0.999 && active3d() >= 2;
    layer.depthOcclude = (clip.depthOcclude || autoDepth) && clip.layer3d
                         && clip.blendMode == drift::BlendMode::Normal;
    if (clip.type != drift::ClipType::Model3d) {
        layer.pose3d.rotationX = transformValue(clip.rotationX, clipTimeUs, 0.0);
        layer.pose3d.rotationY = transformValue(clip.rotationY, clipTimeUs, 0.0);
        layer.pose3d.positionZ = transformValue(clip.positionZ, clipTimeUs, 0.0) * renderScale;
        layer.pose3d.perspective =
            transformValue(clip.perspective, clipTimeUs, drift::kDefaultClipPerspective)
            * renderScale;
        layer.pose3d.rotationX += turnX;
        layer.pose3d.rotationY += turnY;
        // The tilt pivots on the anchor point, as the spin does (0.29).
        if (!clip.anchorX.isEmpty() || !clip.anchorY.isEmpty())
            layer.pose3d.pivot = drift::clipPivot(transformValue(clip.anchorX, clipTimeUs, 0.5),
                                                  transformValue(clip.anchorY, clipTimeUs, 0.5),
                                                  destRect.width(), destRect.height(), rotation);
    }
    layer.flipH = clip.flipH;
    layer.flipV = clip.flipV;
    layer.opacity = opacity;
    layer.clipTimeUs = timelineUs - clip.timelineStart;
    layer.clipProgress = clip.timelineDuration > 0
                             ? qBound(0.0, double(layer.clipTimeUs) / double(clip.timelineDuration), 1.0)
                             : 0.0;
    // After the clip's own chain: a lane sits above the clip in the timeline, so it reads as the
    // later treatment. Derived face slots come after, so a lane's face effect binds too.
    // Each adjustment with masks of its own becomes one scope over its run of the chain.
    const int laneOffset = layer.effects.size();
    for (int i = 0; i < laneChain.size(); ++i) {
        const QList<drift::LaneMask> &masks = laneChainMasks.at(i);
        if (masks.isEmpty())
            continue;
        const QString owner = masks.first().adjustmentId;
        if (!layer.effectScopes.isEmpty()) {
            GpuLayer::ScopedEffects &last = layer.effectScopes.last();
            if (last.first + last.count == laneOffset + i
                && laneChainMasks.at(i - 1).value(0).adjustmentId == owner) {
                ++last.count;
                continue;
            }
        }
        GpuLayer::ScopedEffects scope;
        scope.first = laneOffset + i;
        scope.count = 1;
        GpuLayer coverage;
        fillGpuLayerMasks(coverage, clip, masks, timelineUs, canvasWidth, canvasHeight);
        scope.masks = coverage.masks;
        scope.maskMedia = coverage.maskMedia;
        layer.effectScopes.append(scope);
    }
    layer.effects.append(laneChain);
    // The clip's masks limit where its effects land, instead of cutting it.
    layer.masksLimitEffects = clip.masksLimitEffects && !layer.effects.isEmpty();
    layer.faceSlots = faceSlotsForClip(clip, layer.effects, timelineUs);
    layer.body = bodyPoseForClip(clip, layer.effects, timelineUs);
    layer.depth = depthFrameForClip(clip, layer.effects, timelineUs);
    layer.valid = true;
    return layer;
}

// The editor's caret, selection and preedit underline as a layer of their own, placed exactly
// where the text layer is but with none of its effects, masks or fades: a blurred or glowing clip
// still gets a crisp caret. It follows the text layer's transform, parent and camera by copying
// them; only the rect differs, because the decorations have their own bleed.
void appendTextEditDecor(GpuScene &scene, const GpuItem &textItem, const drift::Clip &clip,
                         const FrameCompositor::RenderOptions::TextEditDecor &edit, drift::TimeUs timelineUs,
                         int projectWidth, int projectHeight, double renderScale)
{
#ifdef DRIFT_WITH_SKIA
    const FrameCompositor::TextEditGeometry geometry = FrameCompositor::textEditGeometry(
        clip, clip.textContent, timelineUs, projectWidth, projectHeight, renderScale);
    drift::skia::TextEditPaintRequest request;
    request.set = geometry.set;
    request.layoutRect = geometry.layoutRect;
    request.renderScale = renderScale;
    request.cursor = edit.cursor;
    request.selStart = edit.selStart;
    request.selEnd = edit.selEnd;
    request.preeditStart = edit.preeditStart;
    request.preeditLength = edit.preeditLength;
    request.caretColor = edit.caretColor;
    request.selectionColor = edit.selectionColor;
    const drift::skia::TextPainterResult painted = drift::skia::makeTextEditPainter(request);
    if (!painted.painter)
        return;

    GpuItem item = textItem;
    GpuLayer &layer = item.layer;
    layer.vector = painted.painter;
    layer.source = QImage();
    layer.effects.clear();
    layer.effectScopes.clear();
    layer.masks.clear();
    layer.maskMedia.clear();
    layer.fgr = {};
    layer.faceSlots.clear();
    layer.body = {};
    layer.depth.reset();
    layer.depthOcclude = false;
    layer.emitDepthCanvas = false;
    layer.occluderItem = -1;
    layer.opacity = 1.0;
    item.blend = drift::BlendMode::Normal;
    QRectF rect = painted.rect;
    rect.moveCenter(textItem.layer.rect.center());
    layer.rect = rect;
    scene.items.append(item);
#else
    Q_UNUSED(scene); Q_UNUSED(textItem); Q_UNUSED(clip); Q_UNUSED(edit); Q_UNUSED(timelineUs);
    Q_UNUSED(projectWidth); Q_UNUSED(projectHeight); Q_UNUSED(renderScale);
#endif
}

// `nested` builds a composite's timeline: its layer sits on the parent's canvas, so the project
// background belongs to the outermost scene alone.
GpuScene buildGpuScene(const drift::Project &project, drift::TimeUs timelineUs, int width, int height,
                       double renderScale, const FrameCompositor::RenderOptions &options, bool nested)
{
    GpuScene scene;
    scene.canvasSize = QSize(width, height);
    scene.cacheVideoSources = options.cacheVideoSources;    // Expressions (0.26) that read another layer read it from this timeline, at this frame.
    const drift::ExpressionScope expressionScope(&project, timelineUs);

    const int projectWidth = project.width();
    const int projectHeight = project.height();
    const int fps = project.fps();

    const drift::Background &bg = project.background();
    if (nested || options.transparentBackground) {
        scene.backgroundColor = QColor(0, 0, 0, 0);
    } else if (options.editor.active) {
        // The 3D view looks at the world, not the camera's frame: the project background is what
        // the camera sees behind everything, so it has no place here.
        scene.backgroundColor = QColor(0x30, 0x30, 0x33);
    } else if (bg.kind == drift::BackgroundKind::Blur) {
        scene.backgroundColor = Qt::black;
        scene.backgroundBlur = true;
        // In project pixels: the preview canvas is smaller than the export, and both must show
        // the same blur.
        scene.blurStrengthPx = bg.blurStrength * renderScale;
        // The bottommost visual frame, decoded once — the CPU path decoded it a
        // second time here, effects and all.
        scene.blurSource = bottommostVisualFrame(project, timelineUs, width, height);
    } else if (bg.kind == drift::BackgroundKind::Transparent) {
        scene.backgroundColor = QColor(0, 0, 0, 0);
    } else {
        scene.backgroundColor = bg.color.isValid() ? bg.color : QColor(Qt::black);
    }

    DepthOccluder nearestOccluder;
    QHash<QString, DepthOccluder> occluders;

    // Transform layers parent the clips they cover; standalone adjustments stay canvas-wide.
    const QList<drift::TransformParent> parents =
        drift::transformParentsAt(project, timelineUs, renderScale);
    const auto applyParent = [&parents](GpuLayer &layer, int trackIndex) {
        if (parents.isEmpty())
            return;
        const drift::TransformParent &parent = parents.at(trackIndex);
        layer.opacity *= parent.opacity;
        layer.parent = parent.matrix;
        layer.hasParent = parent.hasParent;
    };
    // A clip's own parent (After Effects' Parent, 0.26) moves it first; the transform layers over
    // its track then carry the result.
    const auto applyClipParent = [&project, timelineUs, renderScale, width, height](GpuLayer &layer, const drift::Clip &clip) {
        if (clip.parentId.isEmpty())
            return;
        // A tilted parent (3D) carries the child in the world, so it turns and goes in depth with it; a transform
        // layer over the track then moves the result, when it is flat.
        QMatrix4x4 world;
        // A posterized child (0.32) follows its parent at its own steps too.
        const drift::TimeUs at = clip.posterizedTimelineUs(timelineUs);
        if (drift::clipParentWorld3d(project, clip, at, renderScale, &world)) {
            if (layer.hasParent && !layer.parent.isAffine())
                return;
            if (layer.hasParent)
                world = drift::worldParentFromAffine(layer.parent, QSizeF(width, height)) * world;
            layer.parentWorld = world;
            layer.parentIs3d = true;
            layer.hasParent = false;
            layer.parent = QTransform();
            return;
        }
        bool active = false;
        const QTransform delta = drift::clipParentMatrix(project, clip, at, renderScale, &active);
        if (!active)
            return;
        layer.parent = layer.hasParent ? delta * layer.parent : delta;
        layer.hasParent = true;
    };

    // The scene camera: one viewpoint for every clip on this timeline at this instant. Resolved
    // once per frame, then stamped onto each layer the way a transform parent is. With no camera
    // clip `cameraActive` stays false everywhere and every layer takes the per-clip path it always
    // has, which is what makes a project without a camera render identically.
    drift::SceneCamera3d sceneCamera;
    bool sceneCameraActive = false;
    if (const drift::Clip *cameraClip = drift::cameraClipAt(project.tracks(), timelineUs)) {
        sceneCamera = drift::sceneCameraFromClip(*cameraClip, timelineUs, renderScale);
        sceneCameraActive = true;
    }
    // After Effects' lights (0.26): every light clip at this time, in world space. With none, 3D
    // layers stay fully lit, as in After Effects.
    QList<GpuLight> sceneLights;
    for (const drift::Track &track : project.tracks()) {
        if (track.hidden)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (clip.light.kind == 0 || clip.disabled || !clip.containsTime(timelineUs) || sceneLights.size() >= 8)
                continue;
            const drift::TimeUs rel = timelineUs - clip.timelineStart;
            double lx = 0.0, ly = 0.0, lw = 0.0, lh = 0.0;
            layoutRectForClip(clip, timelineUs, project.width(), project.height(), renderScale, 1.0, &lx, &ly, &lw,
                              &lh);
            GpuLight light;
            light.kind = clip.light.kind;
            light.position = QVector3D(float(lx + lw / 2.0 - width / 2.0), float(ly + lh / 2.0 - height / 2.0),
                                       float(transformValue(clip.positionZ, rel, 0.0) * renderScale));
            const QVector3D aim =
                light.position.lengthSquared() > 1e-6f ? (-light.position).normalized() : QVector3D(0.f, 0.f, -1.f);
            QMatrix4x4 turn;
            turn.rotate(float(transformValue(clip.rotationX, rel, 0.0)), 1.f, 0.f, 0.f);
            turn.rotate(float(transformValue(clip.rotationY, rel, 0.0)), 0.f, 1.f, 0.f);
            light.direction = turn.mapVector(aim).normalized();
            const double strength =
                qMax(0.0, clip.light.intensity) / 100.0 * qBound(0.0, transformValue(clip.opacity, rel, 1.0), 1.0);
            light.color = QVector3D(float(clip.light.color.redF()), float(clip.light.color.greenF()),
                                    float(clip.light.color.blueF()))
                          * float(strength);
            const double half = qDegreesToRadians(qBound(1.0, clip.light.coneAngle, 179.0) / 2.0);
            light.cosOuter = float(std::cos(half));
            light.cosInner = float(std::cos(half * (1.0 - qBound(0.0, clip.light.coneFeather, 100.0) / 100.0)));
            light.radius = float(qMax(0.0, clip.light.falloffRadius) * renderScale);
            light.falloff = float(qMax(0.0, clip.light.falloffDistance) * renderScale);
            sceneLights.append(light);
        }
    }
    QMatrix4x4 sceneView = drift::cameraViewProjection(sceneCamera, QSizeF(width, height));
    bool sceneViewActive = sceneCameraActive;
    const bool editorView = options.editor.active && !nested;
    if (editorView) {
        // The editor's view is kept in project px; the render may be scaled down, so the world is
        // read at project scale and the result scaled back onto this canvas.
        //
        // It also renders its own frame, the panel's: the project's frame centred in it.
        const QSizeF projectCanvas(projectWidth, projectHeight);
        const QSize target = options.editor.target.isEmpty() ? QSize(width, height) : options.editor.target;
        const drift::EditorFrame frame = drift::editorFrame(projectCanvas, QSizeF(target));
        drift::SceneCamera3d projectCamera;
        if (const drift::Clip *cameraClip = drift::cameraClipAt(project.tracks(), timelineUs))
            projectCamera = drift::sceneCameraFromClip(*cameraClip, timelineUs, 1.0);
        QMatrix4x4 toTarget;
        toTarget.scale(float(target.width() / frame.size.width()), float(target.height() / frame.size.height()),
                       1.f);
        QMatrix4x4 fromRender;
        fromRender.scale(1.f / float(renderScale));
        sceneView = toTarget * drift::editorViewProjection(options.editor.view, frame.size, projectCamera)
                    * fromRender;
        scene.canvasSize = target;
        sceneViewActive = true;
        scene.editorView = true;
        scene.editorViewProj = sceneView;
    }
    drift::EditorOverlayInput guides;
    guides.canvas = QSizeF(width, height);
    guides.cameraActive = sceneCameraActive;
    guides.camera = sceneCamera;
    if (editorView && !options.editor.selectedClipId.isEmpty()) {
        const drift::Clip *cameraClip = drift::cameraClipAt(project.tracks(), timelineUs);
        guides.cameraSelected = cameraClip && cameraClip->id == options.editor.selectedClipId;
    }
    // The selected clip's placement in the world, for its box and the camera's frame on its plane.
    const auto noteSelection = [&](const drift::Clip &clip, const GpuLayer &layer) {
        if (!editorView || clip.id != options.editor.selectedClipId)
            return;
        if (layer.hasParent && !layer.parent.isAffine())
            return;
        const QSizeF canvas(width, height);
        const QMatrix4x4 parent = layer.parentIs3d ? layer.parentWorld
                                  : layer.hasParent ? drift::worldParentFromAffine(layer.parent, canvas)
                                                    : QMatrix4x4();
        if (layer.model3d) {
            const drift::model3d::ModelDrawRequest &model = *layer.model3d;
            guides.hasSelectedQuad = true;
            guides.selectedQuad = parent * drift::clipQuadToWorld(model.rect, model.rotation, false, false,
                                                                  model.pose3d, canvas);
            if (model.asset) {
                guides.hasSelectedModel = true;
                guides.selectedModelMin = model.asset->aabbMin;
                guides.selectedModelMax = model.asset->aabbMax;
                guides.selectedModel = parent * drift::modelClipWorld(model.rect, model.rotation, model.pose3d,
                                                                      model.asset->aabbMin,
                                                                      model.asset->aabbMax, canvas);
            }
            return;
        }
        guides.hasSelectedQuad = true;
        guides.selectedQuad = parent * drift::clipQuadToWorld(layer.rect, layer.rotation, false, false,
                                                              layer.pose3d, canvas);
    };
    const QSizeF layoutCanvas = editorView ? QSizeF(width, height) : QSizeF();
    const auto applyCamera = [&sceneView, sceneViewActive, layoutCanvas](GpuLayer &layer) {
        layer.viewProj = sceneView;
        layer.viewActive = sceneViewActive;
        layer.layoutCanvas = layoutCanvas;
    };

    // Track 0 is topmost and composites in front, so emit back-to-front.
    const QList<drift::Track> &tracks = project.tracks();

    // Track mattes (0.26): the clips another visible clip uses as its matte right now are drawn
    // only into that matte, as After Effects switches a matte layer's video off.
    // Who uses whom as a matte now. A pair that uses each other (A by B and B by A) is ignored on
    // both sides: each would hide as the other's matte and the two vanished.
    QHash<QString, QString> matteOf;
    QSet<QString> keptShown; // mattes a host keeps on screen (matteKeepsSource)
    for (const drift::Track &track : tracks) {
        if (track.hidden)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (clip.matteMode != drift::Clip::TrackMatte::None && !clip.matteClipId.isEmpty()
                && clip.matteClipId != clip.id && clip.containsTime(timelineUs) && !clip.disabled) {
                matteOf.insert(clip.id, clip.matteClipId);
                if (clip.matteKeepsSource)
                    keptShown.insert(clip.matteClipId);
            }
        }
    }
    const auto matteIsMutual = [&matteOf](const drift::Clip &host) {
        return matteOf.value(host.matteClipId) == host.id;
    };
    QSet<QString> matteSources;
    for (auto it = matteOf.cbegin(); it != matteOf.cend(); ++it) {
        if (matteOf.value(it.value()) != it.key() && !keptShown.contains(it.value()))
            matteSources.insert(it.value());
    }
    // The matte clip as it would draw on the canvas; null when it is not on screen now.
    const auto matteLayerFor = [&](const drift::Clip &host) -> std::shared_ptr<const GpuLayer> {
        for (int mt = 0; mt < tracks.size(); ++mt) {
            const drift::Track &track = tracks.at(mt);
            // A hidden track still lends its clip as a matte (After Effects hides the matte layer
            // as a matter of course); skipping it here made an alpha-matte host disappear.
            if (track.type == drift::TrackType::Audio)
                continue;
            for (const drift::Clip &candidate : track.clips) {
                if (candidate.id != host.matteClipId)
                    continue;
                if (!candidate.containsTime(timelineUs) || candidate.disabled
                    || candidate.type == drift::ClipType::Adjustment)
                    return nullptr;
                auto layer = std::make_shared<GpuLayer>(buildGpuLayer(
                    project, candidate, timelineUs, projectWidth, projectHeight, renderScale, width, height, fps,
                    options.maxTimeEchoHistoryFrames, laneAdjustmentChain(project, mt, timelineUs, candidate.id),
                    drift::laneMasksAt(project, mt, timelineUs, candidate.id)));
                if (!layer->valid)
                    return nullptr;
                applyParent(*layer, mt);
                applyClipParent(*layer, candidate);
                applyCornerPin(*layer, candidate, renderScale);
                applyCamera(*layer);
                return layer;
            }
        }
        return nullptr;
    };

    for (int ti = tracks.size() - 1; ti >= 0; --ti) {
        const drift::Track &track = tracks.at(ti);
        if (track.hidden || track.type == drift::TrackType::Audio)
            continue;
        // A transform layer draws nothing itself; transformParentsAt carries it to its tracks.
        if (track.isTransformLayer())
            continue;
        // Nor does the camera track: it contributes the viewpoint above and no pixels.
        if (track.isCameraLayer())
            continue;
        // A nested lane has no z-position of its own — it is drawn inside its parent's clips,
        // gathered below as laneEffects. Emitting it here would apply it to the whole canvas.
        if (track.isAdjustmentLane())
            continue;


        QSet<QString> transitionClipIds;
        drift::TimeUs transitionStart = 0;
        drift::TimeUs transitionEnd = 0;
        const drift::Transition *activeTransition =
            drift::activeTransitionAt(track, timelineUs, transitionStart, transitionEnd);
        if (activeTransition) {
            const drift::Clip *fromClip = drift::clipById(track, activeTransition->fromClipId);
            const drift::Clip *toClip = drift::clipById(track, activeTransition->toClipId);
            // One side switched off: no mix to make, the other one is drawn plain below.
            if (fromClip && toClip && !fromClip->disabled && !toClip->disabled) {
                GpuItem item;
                item.isTransition = true;
                item.from = buildGpuLayer(project, *fromClip, timelineUs, projectWidth, projectHeight, renderScale,
                                          width, height, fps, options.maxTimeEchoHistoryFrames,
                                          laneAdjustmentChain(project, ti, timelineUs, fromClip->id),
                                          drift::laneMasksAt(project, ti, timelineUs, fromClip->id));
                item.to = buildGpuLayer(project, *toClip, timelineUs, projectWidth, projectHeight, renderScale,
                                        width, height, fps, options.maxTimeEchoHistoryFrames,
                                        laneAdjustmentChain(project, ti, timelineUs, toClip->id),
                                        drift::laneMasksAt(project, ti, timelineUs, toClip->id));
                applyParent(item.from, ti);
                applyParent(item.to, ti);
                applyClipParent(item.from, *fromClip);
                applyClipParent(item.to, *toClip);
                // Both sides of a transition are placed before the shader mixes them, so each one
                // is framed by the camera just as a plain layer would be.
                applyCamera(item.from);
                applyCamera(item.to);
                item.progress =
                    drift::transitionProgress(*activeTransition, timelineUs, transitionStart, transitionEnd);
                // Time is measured from the start of the transition window so a
                // shader's u_time is a pure function of window position, like
                // u_progress.
                item.transitionTimeUs = timelineUs - transitionStart;
                if (const TransitionPresetEntry *def = transitionDefForId(activeTransition->kindId);
                    def && def->gpu.valid) {
                    item.transitionKey = QLatin1String(kTransitionCacheKeyPrefix) + activeTransition->kindId;
                    item.transitionGpu = &def->gpu;
                    item.transitionParams = resolvedTransitionParameters(*activeTransition, *def);
                }
                scene.items.append(item);

                transitionClipIds.insert(fromClip->id);
                transitionClipIds.insert(toClip->id);
            }
        }

        for (const drift::Clip &clip : track.clips) {
            if (transitionClipIds.contains(clip.id) || !clip.containsTime(timelineUs))
                continue;
            // Switched off: kept on the timeline with all its settings, left out of the picture.
            if (clip.disabled)
                continue;
            // A null object is only a handle for its children: it never paints.
            if (clip.nullObject)
                continue;
            if (matteSources.contains(clip.id))
                continue;

            if (clip.type == drift::ClipType::Adjustment) {
                // An audio adjustment shares the timeline with the visual ones but belongs to the
                // mixer; rendering it here would blit the canvas for an empty effect chain.
                if (clip.adjustmentKind != drift::AdjustmentKind::VideoEffects
                    && clip.adjustmentKind != drift::AdjustmentKind::Mask) {
                    continue;
                }
                // A canvas-wide adjustment grades the camera's picture, which the 3D view is not.
                if (editorView)
                    continue;

                GpuItem item;
                item.isAdjustment = true;
                item.blend = clip.blendMode;
                item.layer.valid = true;
                item.layer.effects = resolvedClipEffects(clip, timelineUs - clip.timelineStart);
                // Standalone, so it masks the canvas composited so far and is its own host for the
                // media time base — there is no clip underneath it that the coverage belongs to.
                //
                // Not gated on the kind: a video-effects adjustment carries a mask to scope where
                // its chain lands, which is independent of a Mask adjustment carrying one as its
                // whole payload.
                // The whole stack: `mask`, then extraMasks, each folded into the ones before it.
                QList<drift::LaneMask> stack;
                const drift::TimeUs maskTimeUs = timelineUs - clip.timelineStart;
                for (const drift::Mask &mask : clip.maskStack()) {
                    if (mask.contributes())
                        stack.append(drift::LaneMask{mask.isAnimated() ? mask.resolvedAt(maskTimeUs) : mask, clip.id});
                }
                if (!stack.isEmpty())
                    fillGpuLayerMasks(item.layer, clip, stack, timelineUs, width, height);
                item.layer.rect = QRectF(0, 0, width, height);
                item.layer.opacity = opacityForClip(clip, timelineUs);
                item.layer.clipTimeUs = timelineUs - clip.timelineStart;
                item.layer.clipProgress = clip.timelineDuration > 0
                                              ? qBound(0.0, double(item.layer.clipTimeUs) / double(clip.timelineDuration), 1.0)
                                              : 0.0;
                item.layer.faceSlots = faceSlotsForClip(clip, item.layer.effects, timelineUs);
                scene.items.append(item);
                continue;
            }

            // Region of interest (0.26): a plain layer whose box lies wholly outside it is skipped
            // before anything is decoded. Layers that can draw past their box (effects, text, motion
            // blur) or that something else places (parents, 3D) are always drawn.
            if (!nested && !options.regionOfInterest.isEmpty() && clip.effects.isEmpty() && !clip.motionBlur
                && !clip.layer3d && clip.parentId.isEmpty() && (parents.isEmpty() || !parents.at(ti).hasParent)
                && clip.type != drift::ClipType::Text && clip.type != drift::ClipType::Subtitle) {
                double bx = 0.0, by = 0.0, bw = 0.0, bh = 0.0, turn = 0.0;
                layoutRectForClip(clip, timelineUs, projectWidth, projectHeight, renderScale, 1.0, &bx, &by, &bw, &bh,
                                  &turn);
                const QPointF centre(bx + bw / 2.0, by + bh / 2.0);
                QTransform spin;
                spin.translate(centre.x(), centre.y());
                spin.rotate(turn);
                spin.translate(-centre.x(), -centre.y());
                const QRectF bounds = spin.mapRect(QRectF(bx, by, bw, bh));
                const QRectF &f = options.regionOfInterest;
                const QRectF roi(f.x() * width, f.y() * height, f.width() * width, f.height() * height);
                if (!bounds.intersects(roi))
                    continue;
            }
            // Pass Through (0.32, Photoshop's group mode): a composite that sits as it is hands its layers to this
            // stack one by one, so an adjustment inside it (the frosted blur under a glass lower third) reaches what
            // is under the composite. Anything that would have to move or tint the composite as a whole keeps it a
            // plain composite.
            if (clip.type == drift::ClipType::Composite && clip.passThrough && !editorView && !sceneCameraActive
                && (parents.isEmpty() || !parents.at(ti).hasParent)
                && laneAdjustmentChain(project, ti, timelineUs, clip.id).effects.isEmpty()
                && drift::laneMasksAt(project, ti, timelineUs, clip.id).isEmpty()
                && passThroughInPlace(clip, timelineUs, projectWidth, projectHeight, renderScale, width, height)) {
                drift::TimeUs innerUs = 0;
                if (const drift::Project *inner = nestedProjectAt(project, clip, timelineUs, &innerUs)) {
                    const NestedScope scope(clip);
                    FrameCompositor::RenderOptions innerOptions;
                    innerOptions.maxTimeEchoHistoryFrames = options.maxTimeEchoHistoryFrames;
                    const GpuScene innerScene =
                        buildGpuScene(*inner, innerUs, width, height, renderScale, innerOptions, true);
                    for (const GpuItem &innerItem : innerScene.items)
                        scene.items.append(innerItem);
                }
                continue;
            }
            const bool editingText = !nested && clip.type == drift::ClipType::Text && options.textEdit.active()
                                     && options.textEdit.clipId == clip.id;
            GpuItem item;
            item.blend = clip.blendMode;
            item.layer = buildGpuLayer(project, clip, timelineUs, projectWidth, projectHeight, renderScale, width,
                                       height, fps, options.maxTimeEchoHistoryFrames,
                                       laneAdjustmentChain(project, ti, timelineUs, clip.id),
                                       drift::laneMasksAt(project, ti, timelineUs, clip.id), editingText);
            if (!item.layer.valid)
                continue;
            applyEffectPadding(item.layer, renderScale);
            applyParent(item.layer, ti);
            applyClipParent(item.layer, clip);
            if (clip.motionBlur && !editingText)
                addMotionBlurSamples(item.layer, project, clip, ti, timelineUs, renderScale,
                                     !parents.isEmpty() && parents.at(ti).hasParent);
            applyCornerPin(item.layer, clip, renderScale);
            applyCamera(item.layer);
            // Lights (0.26): a 3D layer that accepts them is lit where it stands in the world.
            if (!sceneLights.isEmpty() && clip.layer3d && clip.acceptsLights && !item.layer.screenSpace
                && !item.layer.model3d && (!item.layer.hasParent || item.layer.parent.isAffine())) {
                const QSizeF canvas(width, height);
                const QMatrix4x4 parentWorld =
                    item.layer.parentIs3d ? item.layer.parentWorld
                    : item.layer.hasParent ? drift::worldParentFromAffine(item.layer.parent, canvas) : QMatrix4x4();
                item.layer.worldQuad = parentWorld
                                       * drift::clipQuadToWorld(item.layer.rect, item.layer.rotation, item.layer.flipH,
                                                                item.layer.flipV, item.layer.pose3d, canvas);
                item.layer.eye = sceneCameraActive ? drift::sceneCameraEye(sceneCamera)
                                                   : QVector3D(0.f, 0.f, float(item.layer.pose3d.perspective));
                item.layer.lights = sceneLights;
                item.layer.lit = true;
            }
            if (clip.matteMode != drift::Clip::TrackMatte::None && !clip.matteClipId.isEmpty()
                && clip.matteClipId != clip.id && !matteIsMutual(clip)) {
                item.matteMode = int(clip.matteMode);
                item.matte = matteLayerFor(clip);
            }
            noteSelection(clip, item.layer);
            applyDepthOcclusion(project, scene, item.layer, nearestOccluder, occluders);
            scene.items.append(item);
            if (editingText)
                appendTextEditDecor(scene, item, clip, options.textEdit, timelineUs, projectWidth, projectHeight,
                                    renderScale);
            if (clip.type == drift::ClipType::Video || clip.type == drift::ClipType::Image) {
                nearestOccluder = {int(scene.items.size()) - 1,
                                   drift::loadDepthSidecarCached(clip.depthPath),
                                   clip.timelineToSourceUs(timelineUs)};
                occluders.insert(clip.id, nearestOccluder);
            }
        }
    }

    if (editorView)
        scene.editorLines = drift::buildEditorOverlay(guides);
    return scene;
}

} // namespace

FrameCompositor::TextEditGeometry FrameCompositor::textEditGeometry(const drift::Clip &clip,
                                                                    const QString &renderedText,
                                                                    drift::TimeUs timelineUs, int projectWidth,
                                                                    int projectHeight, double renderScale)
{
    TextEditGeometry out;
    double x = 0.0, y = 0.0, w = 0.0, h = 0.0;
    layoutRectForClip(clip, timelineUs, projectWidth, projectHeight, renderScale, 1.0, &x, &y, &w, &h,
                      &out.rotation);
    out.layoutRect = QRectF(x, y, w, h);
#ifdef DRIFT_WITH_SKIA
    if (w <= 0.5 || h <= 0.5)
        return out;
    const drift::TextStyle style = clip.textStyle.isAnimated()
                                       ? clip.textStyle.resolvedAt(timelineUs - clip.timelineStart)
                                       : clip.textStyle;
    out.set = textFragments(style, renderedText, out.layoutRect, renderScale, karaokeWordIndex(clip, timelineUs));
#else
    Q_UNUSED(renderedText);
#endif
    return out;
}

void FrameCompositor::clearStillImageCache()
{
    QMutexLocker lock(&g_stillMutex);
    g_stillCache.clear();
    g_stillLru.clear();
    g_stillBytes = 0;
}

QImage FrameCompositor::compositeAt(drift::TimeUs timelineUs) const
{
    return compositeAt(timelineUs, RenderOptions{});
}

bool FrameCompositor::prepare(drift::TimeUs timelineUs, const RenderOptions &options, GpuScene *sceneOut,
                              int *widthOut, int *heightOut, double *renderScaleOut) const
{
    if (!m_project)
        return false;

    const int projectWidth = m_project->width();
    const int projectHeight = m_project->height();
    const double renderScale = qBound(kMinPreviewScale, options.previewScale, kMaxExportScale);
    const int width = qMax(1, static_cast<int>(std::lround(projectWidth * renderScale)));
    const int height = qMax(1, static_cast<int>(std::lround(projectHeight * renderScale)));
    if (width <= 0 || height <= 0)
        return false;

    const AllowProxiesScope proxies(options.allowProxies);
    // Covers the warm below and every read buildGpuScene makes, nested timelines included.
    const ClipReaderPool::ApproximateSeekScope approximate(options.approximateSeek);
    const NestedViewsScope nestedViews(m_nestedViews);
    QSet<QString> videoPaths;
    QSet<QString> audioPaths;
    collectActivePaths(m_project, timelineUs, videoPaths, audioPaths);
    ClipReaderPool::instance().retainActivePaths(videoPaths, audioPaths);
    ClipReaderPool::instance().setReadAheadUs(options.readAheadUs);

    // Start every clip's decode before compositing anything, so they run in
    // parallel across the per-path worker threads rather than serially below.
    // Only while frames have a deadline: playback and export set read-ahead, a paused seek does not.
    const drift::TimeUs lookaheadUs = options.readAheadUs > 0 ? kClipLookaheadUs : 0;
    const auto videoRequests = collectVideoRequests(m_project, timelineUs, width, height, lookaheadUs);
    ClipReader::setActiveVideoStreams(int(videoRequests.size()));
    ClipReaderPool::instance().warmVideoFrames(videoRequests);

    *widthOut = width;
    *heightOut = height;
    *renderScaleOut = renderScale;
    if (sceneOut)
        *sceneOut = buildGpuScene(*m_project, timelineUs, width, height, renderScale, options);
    return true;
}

QImage FrameCompositor::compositeAt(drift::TimeUs timelineUs, const RenderOptions &options) const
{
    GpuScene scene;
    int width = 0;
    int height = 0;
    double renderScale = 1.0;
    if (!prepare(timelineUs, options, &scene, &width, &height, &renderScale))
        return {};

    return GpuCompositor::render(scene);
}

GpuFrameTexture FrameCompositor::compositeToTextureAt(drift::TimeUs timelineUs,
                                                      const RenderOptions &options) const
{
    if (!GpuCompositor::isAvailable())
        return {};

    GpuScene scene;
    int width = 0;
    int height = 0;
    double renderScale = 1.0;
    if (!prepare(timelineUs, options, &scene, &width, &height, &renderScale))
        return {};

    return GpuCompositor::renderToTexture(scene);
}

bool FrameCompositor::buildSceneAt(drift::TimeUs timelineUs, const RenderOptions &options,
                                   GpuScene *sceneOut) const
{
    int width = 0;
    int height = 0;
    double renderScale = 1.0;
    return prepare(timelineUs, options, sceneOut, &width, &height, &renderScale);
}

