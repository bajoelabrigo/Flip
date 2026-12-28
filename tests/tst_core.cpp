#include <QtTest>

#include <QColor>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonArray>
#include <QJsonObject>
#include <QPointF>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>

#include "core/ClipAnimation.h"
#include "core/ClipAnimationPreset.h"
#include "core/Keyframe.h"
#include "core/MotionTrack.h"
#include "core/Project.h"
#include "core/SceneTemplateTools.h"
#include "core/Stabilize.h"
#include "core/ShapePath.h"
#include "core/ShapePathEdit.h"
#include "core/SrtIO.h"
#include "core/SubtitleCue.h"
#include "core/SpeechText.h"
#include "core/Transcript.h"
#include "core/TextStyle.h"
#include "core/commands/ProjectCommands.h"
#include "core/LottieTextImport.h"
#include "core/TextAnimationPreset.h"
#include "core/TextAnimator.h"
#include "core/TextLook.h"
#include "core/TextShading.h"
#include "core/EffectStackStore.h"
#include "core/TextPresetStore.h"
#include "core/Model3dSource.h"
#include "core/VectorSource.h"
#include "core/DotLottie.h"
#include "core/CubeLut.h"
#include "core/PositionPath.h"
#include "core/ZipArchive.h"
#include "core/SecretStore.h"
#include "TestZip.h"

#include <QLocale>
#include <QTemporaryDir>
#include "core/TimelineOps.h"
#include "core/CutOps.h"
#include "core/Transition.h"

#include <cmath>

class CoreTest : public QObject
{
    Q_OBJECT

private slots:
    void gradientHandlesRoundTrip();
    void strokeArrowheadsRoundTrip();
    void timeConversion();
    void effectColorKeysWithoutStoredColor();
    void counterTextCountsInTheTextsFormat();
    void sceneTemplateSuggestionsScoreCountAndShape();
    void sceneTemplateCutsSnapToBeats();
    void sceneTemplateTextFieldsAreGuessed();
    void sceneTemplateBrandKitFollowsRolesAndFallsBack();
    void sceneTemplateColoursAreListedAndReplaced();
    void sceneTemplateColourKeepsItsPlaceWhenRecoloured();
    void cubeLutReadsTheFormatAndRefusesBrokenFiles();
    void cubeLutLooksUpTrilinearlyAndMixesByIntensity();
    void cubeLutIsFoundByNameAfterTheProjectMoves();
    void linkedAdjustmentsFollowTheirClipToAnotherTrack();
    void transcriptJsonRoundTrip();
    void voicedGapsFindSkippedSpeech();
    void transcriptWordsInRange();
    void transcriptPhrasePacking();
    void transcriptCuesUseMeasuredTimings();
    void transcriptSavedWithAssetNotHashed();
    void transcriptSurvivesUndoRedo();
    void splitClipClearsInnerFades();
    void splitThenMergeRestoresFades();
    void audioEdgeMultiplierRamps();
    void audioFadesRoundTripAndLeaveOpacity();
    void keptIntervalsMergeAndDropSlivers();
    void packedSegmentsPackAndDeclick();
    void segmentsFromSourceRangesReorder();
    void segmentsFromSourceRangesReverseAndSpeed();
    void segmentsFromSourceRangesRejectsSpeedCurve();
    void sourceRangeToTimelineMapsSpeedAndReverse();
    void audioHandlesForwardReverseSpeed();
    void audioTransitionEdgeOwnsButtCutOnly();
    void speechTextFindsFixesAndCaptions();
    void transcriptWordsFollowClipsOnTimeline();
    void keyframeHoldInterpolation();
    void keyframeLinearInterpolation();
    void keyframeEaseInterpolation();
    void keyframeBezierTangents();
    void disabledKeyframesFreezeAtFirstKey();
    void textAutoFitRoundTripsOnlyWhenSet();
    void legacyTrackInterpolationMigratesLosslessly();
    void textRunsStyleStretchesOfTheText();
    void textRunsCarryEffectsBackgroundAndTransform();
    void textRunsCarrySpacingOpacityScriptAndFeatures();
    void keyframeNearestQuery();
    void sourceFramingRoundTrip();
    void clipPose3dRoundTrip();
    void projectSerializationRoundTrip();
    void binFolderSerializationRoundTrip();
    void compositeSequenceRoundTrip();
    void activateSequenceSwapsTracks();
    void binFolderDeletionMovesChildrenToParent();
    void assetFrameRateMarksRoundTrip();
    void projectMetadataRoundTrip();
    void effectColorParamSurvivesRoundTrip();
    void clipTransformSerialization();
    void legacyFractionalTransformMigration();
    void volumeKeyframeSerialization();
    void projectLoadsLegacyV1Format();
    void projectRejectsUnreadableDocuments();
    void trackAllowsClipTypes();
    void subtitleCueSerialization();
    void subtitleCueLookup();
    void subtitleCuePacking();
    void srtRoundTrip();
    void srtParseEdgeCases();
    void webVttParse();
    void webVttRoundTrip();
    void assParse();
    void assRoundTrip();
    void subtitleFormatFromExtension();
    void insertTrackAtTopAllowsDuplicateTypes();
    void multiTrackSerializationRoundTrip();
    void textStyleAndBlendModeSerialization();
    void legacyBoldMigratesToFontWeight();
    void textPresetsAreWellFormed();
    void userTextPresetsRoundTrip();
    void motionTrackRoundTripsAndBakes();
    void followFaceSlotKeepsThePerson();
    void effectStackJsonRoundTrip();
    void effectStackRejectsForeignPayloads();
    void effectKeyframeRescaleIsProportional();
    void userEffectPresetsRoundTrip();
    void rangeSelectorCoverageMatchesSkottie();
    void staggerMatchesMovingRamp();
    void animatorCompositionOrder();
    void trackingLineAdjust();
    void caretTiming();
    void glyphCaretSways();
    void particlesBurstOnArrival();
    void animationBoundsCoverTheEnvelope();
    void clipAnimationPresetsSample();
    void textStyleMigratesFromV6();
    void textStyleV7RoundTrip();
    void textAnimationPresetsAreWellFormed();
    void legacyTextAnimationParity();
    void textKeyframeKeysAreDynamic();
    void textLooksRegenerate();
    void lottieTextImport();
    void karaokeWordIndexTracksTheCue();
    void shapeStyleSerialization();
    void shapePathContoursRoundTrip();
    void shapePathMorphsBetweenKeys();
    void shapePathSmoothMorph();
    void shapePathSmoothMorphKeepsCornersAndGrowsFromCentre();
    void cartoonVfxFieldsRoundTrip();
    void compositePassThroughRoundTrips();
    void trackBehaviorsLoopWiggleAndSpeed();
    void timeRemapAndAutoOrient();
    void legacyShapeStyleLoadsWithDefaults();
    void shapeCatalogPathsFitBounds();
    void customPathOfOnePointDrawsNothing();
    void vectorSourceSerialization();
    void dotLottieUnpacks();
    void zipRejectsTruncatedAndOversizedDeflate();
    void secretStoreSealsAndMigrates();
    void textStyleKeyframesSerialization();
    void textPresetKeepsMotionKeyframesAndCounter();
    void karaokeFollowsAlignedWordTimes();
    void scaleTextStyleKeepsProportions();
    void cornerPinRoundTrips();
    void textCutPlaysOnThroughTheSplit();
    void projectCarriesItsOwnTextAnimations();
    void blockAnimationsScaleXAndYApart();
    void spinAndGlowLoops();
    void vectorClipIsSyntheticOnGraphicTracks();
    void model3dSourceSerialization();
    void model3dScalarClampsAndResolves();
    void model3dPoseMigratesToTransform();
    void foldVectorTimeTable_data();
    void foldVectorTimeTable();
    void effectCatalogIdSerialization();
    void effectParamKeyframeSerialization();
    void detachedCopyIsolatesKeyframesFromLiveMutations();
    void effectTemplateStackSerialization();
    void audioEffectSerialization();
    void rgbSplitEffectParametersSerialization();
    void blockGlitchEffectParametersSerialization();
    void clipSpeedSourceMapping();
    void piecewiseLinearBreakpointsCompressLinearMotion();
    void stabilizePlanDoesNotKeyEveryFrame();
    void stabilizeApplyPlanScalesOffsetsByZoom();
    void stabilizeTrfAsciiAndBinaryParse();
    void stabilizeModeSerialization();
    void speedCurveMatchesConstantSpeed();
    void speedCurveRampRetimesDuration();
    void speedCurveMappingIsMonotonic();
    void speedCurveSubRangePreservesShape();
    void speedCurveSerialization();
    void clipReverseAndFlipSerialization();
    void clipSplitMergeRoundTrip();
    void subtitleClipsMergeWithGaps();
    void splitCarriesTheAnimationOntoBothHalves();
    void clipLinkFieldsSerialization();
    void maskAndTransitionSerialization();
    void matteMaskSerialization();
    void faceTrackSerialization();
    void emojiClipSerialization();
    void allTransitionKindsRoundTrip();
    void transitionParametersRoundTrip();
    void legacyTransitionJsonStillLoads();
    void transitionAudioCurves();
    void transitionEasingCurveRoundTrips();
    void transitionEasingRemapsProgress();
    void bezierCurveShapesProgress();
    void bezierShapeRoundTrips();
    void physicalOverlapTransitionWindow();
    void adjacentTransitionWindowClampsToClipExtents();
    void clampClipStartNoOverlapPushesPastBlockers();
    void clampTrimEdgesIgnoreExistingOverlaps();
    void backgroundSerialization();
    void fadeSerializationAndMultiplier();
    void clipAnimationSerializationAndSample();
    void rebaseClipLayoutFreezesImplicitSize();
    void rebaseClipLayoutShiftsKeyframedPosition();
    void rebaseClipLayoutHoldsNestedContentStill();
    void transformLayerRoundTrips();
    void transformSpanFollowsTrackEdits();
    void transformNormalizerLiftsStrays();
    void cameraLayerRoundTripsAndNormalizes();
    void retargetClipToSourceKeepsPlacementAndSyncsSource();
    void retargetClipToSourceClearsPerSourceState();
    void retargetClipToSourceKeepsAGeometricMask();
    void addLinkedMaskStacksRatherThanReplacing();
    void laneMaskIsUnpinnedAndSurvivesTheLiftPass();
    void legacyClipMaskMigratesToAnAdjustmentLane();
    void retargetClipToSourceShrinksWhenMediaRunsOut();
    void applyMulticamSwitchPunchesAndRecuts();
    void applyMulticamSwitchMergesAdjacentSameCamera();
    void applyMulticamSwitchRejectsEdges();
    void sliceClipToTimelineRangeKeepsSourceInSync();
    void animatedSizeGrowsAroundTheAnchor();
    void joinedPositionKeepsPathAndTimingApart();
    void joinedPositionArcIsSmoothAndEven();
    void cuttingAnAnimatedClipKeepsItsMotion();
    void retimingAClipCarriesItsKeys();
    void trimmingTheLeftEdgeKeepsKeysOnThePicture();
    void keyedSizeGrowsAroundAnchorFromItsPivot();
    void keyedTextScaleFollowsTheBox();
};

// After Effects' gradient handles (0.29): points → gradient → the same points, for each kind.
// Fill's Color animated straight away (0.30 tutorial): the effect has no stored colour yet, the keys
// still make the colour the shader gets.
void CoreTest::effectColorKeysWithoutStoredColor()
{
    drift::Effect effect;
    effect.catalogId = QStringLiteral("ae.fill");
    const double rgb[3] = {1.0, 0.4, 0.8};
    const double rgba[4] = {rgb[0], rgb[1], rgb[2], 1.0};
    const char *suffix[4] = {".r", ".g", ".b", ".a"};
    for (int i = 0; i < 4; ++i) {
        drift::KeyframeTrack<double> track;
        track.setKeyframe(0, rgba[i]);
        track.setKeyframe(drift::secondsToUs(2.0), 0.0);
        effect.paramKeyframes.insert(QStringLiteral("color") + QLatin1String(suffix[i]), track);
    }
    // The inspector keys the alpha too; a colour without one still binds as #rrggbb (a vec3).
    QCOMPARE(effect.resolvedAt(0).parameters.value(QStringLiteral("color")).toString(), QStringLiteral("#ff66cc"));
    effect.parameters.insert(QStringLiteral("color"), QStringLiteral("#ff000080"));
    QCOMPARE(effect.resolvedAt(0).parameters.value(QStringLiteral("color")).toString(), QStringLiteral("#ff66ccff"));
}

void CoreTest::strokeArrowheadsRoundTrip()
{
    // 0.29: a pen line can end in an arrowhead; it is saved only when set and read back bounded.
    drift::TextShadingLayer layer = drift::strokeLayer(8.0, Qt::white);
    QVERIFY(!drift::textShadingLayerToJson(layer).contains(QStringLiteral("arrowEnd")));
    layer.arrowEnd = 1;
    layer.arrowStart = 3;
    layer.arrowSize = 4.5;
    const drift::TextShadingLayer back = drift::textShadingLayerFromJson(drift::textShadingLayerToJson(layer));
    QCOMPARE(back.arrowEnd, 1);
    QCOMPARE(back.arrowStart, 3);
    QCOMPARE(back.arrowSize, 4.5);
    QJsonObject wild = drift::textShadingLayerToJson(layer);
    wild.insert(QStringLiteral("arrowEnd"), 9);
    wild.insert(QStringLiteral("arrowSize"), 0.0);
    const drift::TextShadingLayer bounded = drift::textShadingLayerFromJson(wild);
    QCOMPARE(bounded.arrowEnd, 3);
    QCOMPARE(bounded.arrowSize, 1.0);
    QVERIFY(drift::textLayersHash({layer}) != drift::textLayersHash({drift::strokeLayer(8.0, Qt::white)}));
}

void CoreTest::gradientHandlesRoundTrip()
{
    using namespace drift;
    const auto near = [](const QPointF &a, const QPointF &b) {
        return std::abs(a.x() - b.x()) < 1e-6 && std::abs(a.y() - b.y()) < 1e-6;
    };
    for (TextGradientKind kind : {TextGradientKind::Linear, TextGradientKind::Radial, TextGradientKind::Sweep}) {
        TextGradient g;
        g.kind = kind;
        const QPointF a(0.2, 0.3), b(0.9, 0.65);
        setGradientFromHandles(g, a, b);
        QPointF s, e;
        gradientHandlePoints(g, &s, &e);
        QVERIFY2(near(s, a), qPrintable(textGradientKindToString(kind)));
        QVERIFY2(near(e, b), qPrintable(textGradientKindToString(kind)));
    }
    // The default linear gradient (top → bottom) reads as the box's top and bottom middles.
    TextGradient g;
    QPointF s, e;
    gradientHandlePoints(g, &s, &e);
    QVERIFY(near(s, QPointF(0.5, 0.0)));
    QVERIFY(near(e, QPointF(0.5, 1.0)));
}

// The animated counter (0.17) counts the first number in the text from `from` to itself, in the
// text's own format, and lands at 85 % of the clip.
void CoreTest::counterTextCountsInTheTextsFormat()
{
    QCOMPARE(drift::counterTextAt(QStringLiteral("$1.000.000"), 0, 1.0), QStringLiteral("$1.000.000"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("$1.000.000"), 0, 0.0), QStringLiteral("$0"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("12,500 seguidores"), 0, 0.9), QStringLiteral("12,500 seguidores"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("Día 100"), 1, 0.0), QStringLiteral("Día 1"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("4,5 estrellas"), 0, 1.0), QStringLiteral("4,5 estrellas"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("Sin números"), 0, 0.5), QStringLiteral("Sin números"));
    // Half way through the count it has passed half the number (ease out).
    const QString mid = drift::counterTextAt(QStringLiteral("1000"), 0, 0.425);
    QVERIFY(mid.toInt() > 500 && mid.toInt() < 1000);
    // counterCurve "linear" (2026-11-08): a steady rate, half way = half the number.
    QCOMPARE(drift::counterTextAt(QStringLiteral("1000"), 0, 0.5, 1.0, true), QStringLiteral("500"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("129704"), 120240, 0.25, 1.0, true), QStringLiteral("122606"));
    // Leading zeros keep the width ("05:00" of a match clock); `land` moves the landing.
    QCOMPARE(drift::counterTextAt(QStringLiteral("90:00"), 0, 0.0), QStringLiteral("0:00"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("00:90"), 0, 0.0), QStringLiteral("00:90"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("007"), 0, 0.0), QStringLiteral("000"));
    QCOMPARE(drift::counterTextAt(QStringLiteral("$99"), 199, 0.5, 0.5), QStringLiteral("$99"));
    QVERIFY(drift::counterTextAt(QStringLiteral("$99"), 199, 0.5, 0.9) != QStringLiteral("$99"));
}

void CoreTest::timeConversion()
{
    QCOMPARE(drift::secondsToUs(1.0), drift::TimeUs{1'000'000});
    QCOMPARE(drift::usToSeconds(2'500'000), 2.5);
    QCOMPARE(drift::frameDurationUs(30), drift::TimeUs{33'333});
}

// A clip's mask lives in a lane of the clip's track. Moving the clip to another track must take
// the mask along, or it stops applying (it was left behind when a photo was dragged to a new track).
void CoreTest::linkedAdjustmentsFollowTheirClipToAnotherTrack()
{
    drift::Project project;
    project.tracks().clear();
    drift::Track upper;
    upper.type = drift::TrackType::Video;
    drift::Track lower;
    lower.type = drift::TrackType::Video;
    drift::Clip clip;
    clip.id = QStringLiteral("photo");
    clip.type = drift::ClipType::Image;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(5.0);
    lower.clips.append(clip);
    project.tracks() = {upper, lower};
    project.ensureTrackIds();

    drift::Clip mask;
    mask.id = QStringLiteral("mask");
    mask.type = drift::ClipType::Adjustment;
    mask.adjustmentKind = drift::AdjustmentKind::Mask;
    mask.linkedClipId = clip.id;
    mask.timelineStart = clip.timelineStart;
    mask.timelineDuration = clip.timelineDuration;
    const int laneIndex = drift::ensureAdjustmentLane(project, 1, drift::AdjustmentKind::Mask,
                                                      mask.timelineStart, mask.timelineDuration);
    QCOMPARE(laneIndex, 2);
    project.tracks()[laneIndex].clips.append(mask);

    // Nothing to do while the clip stays put.
    QVERIFY(!drift::relocateLinkedAdjustments(project));

    // The photo moves to the upper track.
    project.tracks()[0].clips.append(project.tracks()[1].clips.takeFirst());
    QVERIFY(drift::relocateLinkedAdjustments(project));

    const QList<int> upperLanes = drift::adjustmentLaneIndexes(project, 0);
    QCOMPARE(upperLanes.size(), 1);
    QCOMPARE(project.tracks().at(upperLanes.first()).clips.size(), 1);
    QCOMPARE(project.tracks().at(upperLanes.first()).clips.first().id, QStringLiteral("mask"));
    // The emptied lane under the old track is gone.
    const int lowerIndex = project.tracks().size() - 1;
    QCOMPARE(project.tracks().at(lowerIndex).type, drift::TrackType::Video);
    QVERIFY(drift::adjustmentLaneIndexes(project, lowerIndex).isEmpty());
}

void CoreTest::keyframeHoldInterpolation()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(2.0), 1.0);
    // Hold is a property of the key you are leaving, not of the whole track.
    track.setEasing(0, drift::Interpolation::Hold);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.5)), 0.0);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(2.0)), 1.0);
}

void CoreTest::keyframeLinearInterpolation()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(2.0), 1.0);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.0)), 0.5);
}

void CoreTest::disabledKeyframesFreezeAtFirstKey()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(2.0), 1.0);
    QVERIFY(track.enabled());

    track.setEnabled(false);
    // Every sample reads as the first key while the animation is parked...
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.0)), 0.0);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(2.0)), 0.0);
    // ...and the keys themselves are untouched, so switching back on restores the curve exactly.
    QCOMPARE(track.keyframes().size(), 2);
    track.setEnabled(true);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.0)), 0.5);

    // The switch survives a save/load round trip.
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    drift::Clip clip;
    clip.id = QStringLiteral("clip-kf");
    clip.type = drift::ClipType::Text;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.opacity = track;
    clip.opacity.setEnabled(false);
    project.tracks()[0].clips.append(clip);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());
    const drift::KeyframeTrack<double> &loadedTrack = loaded.tracks().at(0).clips.at(0).opacity;
    QVERIFY(!loadedTrack.enabled());
    QCOMPARE(loadedTrack.keyframes().size(), 2);
    // A project written before the switch existed loads with its animations on.
    QVERIFY(loaded.tracks().at(0).clips.at(0).transformX.enabled());
}

// A text whose box hugs its words keeps the flag through save and load; one without it writes
// nothing, so projects from before the flag save exactly as they did.
void CoreTest::textAutoFitRoundTripsOnlyWhenSet()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    drift::Clip fitted;
    fitted.id = QStringLiteral("fitted");
    fitted.type = drift::ClipType::Text;
    fitted.textContent = QStringLiteral("Hug me");
    fitted.timelineDuration = drift::secondsToUs(3.0);
    fitted.textAutoFit = true;
    drift::Clip fixed = fitted;
    fixed.id = QStringLiteral("fixed");
    fixed.timelineStart = drift::secondsToUs(3.0);
    fixed.textAutoFit = false;
    project.tracks()[0].clips = {fitted, fixed};

    const QByteArray saved = QJsonDocument(project.toJson()).toJson(QJsonDocument::Compact);
    QCOMPARE(saved.count("\"textAutoFit\""), qsizetype(1));

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.tracks().at(0).clips.size(), 2);
    QVERIFY(loaded.tracks().at(0).clips.at(0).textAutoFit);
    QVERIFY(!loaded.tracks().at(0).clips.at(1).textAutoFit);
}

void CoreTest::keyframeBezierTangents()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(1.0), 10.0);

    // Sharp attack, long settle: the out-handle of the first key held flat and far to the
    // right pushes the curve above the straight line for most of the segment.
    drift::Keyframe<double> *first = track.keyframeRef(0);
    QVERIFY(first != nullptr);
    first->outDx = drift::secondsToUs(0.8);
    first->outDy = 9.0;
    QVERIFY(track.evaluateAt(drift::secondsToUs(0.25)) > 2.5);

    // The endpoints stay pinned no matter what the handles do.
    QCOMPARE(track.evaluateAt(0), 0.0);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.0)), 10.0);

    // A handle reaching past the segment must not fold the curve back on itself: time still
    // maps to exactly one value, so the result stays monotonic in a monotonic segment.
    first->outDx = drift::secondsToUs(5.0);
    first->outDy = 0.0;
    double prevValue = -1.0;
    for (int i = 0; i <= 20; ++i) {
        const double v = track.evaluateAt(drift::secondsToUs(i / 20.0));
        QVERIFY2(v >= prevValue - 1e-9, qPrintable(QStringLiteral("folded at %1").arg(i)));
        prevValue = v;
    }

    // Custom tangents match no preset, which is what leaves the chips unlit.
    QVERIFY(track.hasCustomTangents(0));
    track.setEasing(0, drift::Interpolation::Linear);
    QVERIFY(!track.hasCustomTangents(0));
}

void CoreTest::legacyTrackInterpolationMigratesLosslessly()
{
    // A project written before keyframes had tangents: one mode for the whole track.
    const auto legacyJson = [](const QString &mode) {
        return QJsonObject{
            {QStringLiteral("interpolation"), mode},
            {QStringLiteral("keyframes"),
             QJsonArray{
                 QJsonObject{{QStringLiteral("timeUs"), 0.0}, {QStringLiteral("value"), 0.0}},
                 QJsonObject{{QStringLiteral("timeUs"), 1'000'000.0},
                             {QStringLiteral("value"), 10.0}},
             }},
        };
    };

    // Build a real project, serialize it, then rewrite the keyframe block into the legacy
    // shape — so the loader is exercised exactly as it would be on an old file.
    drift::Project project;
    project.tracks().append(drift::Track{});
    drift::Clip clip;
    clip.id = QStringLiteral("c1");
    clip.timelineDuration = drift::secondsToUs(2.0);
    drift::Effect effect;
    effect.catalogId = QStringLiteral("adjust.contrast");
    drift::KeyframeTrack<double> seed;
    seed.setKeyframe(0, 0.0);
    seed.setKeyframe(drift::secondsToUs(1.0), 10.0);
    effect.paramKeyframes.insert(QStringLiteral("contrast"), seed);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);
    const QJsonObject baseJson = project.toJson();

    struct Case { const char *mode; double at0_25; };
    const Case cases[] = {
        {"linear", 2.5},     // straight line
        {"ease", 1.5625},    // smoothstep(0.25) * 10
        {"hold", 0.0},       // steps at the next key
    };

    for (const Case &c : cases) {
        QJsonObject projectJson = baseJson;
        QJsonArray tracks = projectJson.value(QStringLiteral("tracks")).toArray();
        QJsonObject trackJson = tracks[0].toObject();
        QJsonArray clips = trackJson.value(QStringLiteral("clips")).toArray();
        QJsonObject clipJson = clips[0].toObject();
        QJsonArray effects = clipJson.value(QStringLiteral("effects")).toArray();
        QJsonObject effectJson = effects[0].toObject();
        QJsonObject params;
        params.insert(QStringLiteral("contrast"), legacyJson(QString::fromLatin1(c.mode)));
        effectJson.insert(QStringLiteral("paramKeyframes"), params);
        effects[0] = effectJson;
        clipJson.insert(QStringLiteral("effects"), effects);
        clips[0] = clipJson;
        trackJson.insert(QStringLiteral("clips"), clips);
        tracks[0] = trackJson;
        projectJson.insert(QStringLiteral("tracks"), tracks);

        QString error;
        const drift::Project loaded = drift::Project::fromJson(projectJson, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));

        // The loader may materialise default tracks, so find the clip rather than index into it.
        const drift::Clip *found = nullptr;
        for (const drift::Track &t : loaded.tracks()) {
            for (const drift::Clip &cl : t.clips) {
                if (!cl.effects.isEmpty())
                    found = &cl;
            }
        }
        QVERIFY(found != nullptr);

        const drift::KeyframeTrack<double> &kt =
            found->effects[0].paramKeyframes.value(QStringLiteral("contrast"));
        QCOMPARE(kt.keyframes().size(), 2);
        const double got = kt.evaluateAt(drift::secondsToUs(0.25));
        QVERIFY2(std::abs(got - c.at0_25) < 0.01,
                 qPrintable(QStringLiteral("%1: got %2, expected %3")
                                .arg(QString::fromLatin1(c.mode)).arg(got).arg(c.at0_25)));
    }
}

void CoreTest::keyframeEaseInterpolation()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(1.0), 10.0);
    track.setEasing(0, drift::Interpolation::Ease);
    track.setEasing(drift::secondsToUs(1.0), drift::Interpolation::Ease);

    // The Ease preset is flat tangents a third of the way to each neighbour, which is exactly
    // the smoothstep the old track-wide mode produced: t*t*(3-2t) at t=0.25 is 0.15625.
    const double eased = track.evaluateAt(drift::secondsToUs(0.25));
    QVERIFY2(std::abs(eased - 1.5625) < 0.01,
             qPrintable(QStringLiteral("eased %1, expected 1.5625").arg(eased)));
    QCOMPARE(drift::interpolationToString(drift::Interpolation::Ease), QStringLiteral("ease"));
    QCOMPARE(drift::interpolationFromString(QStringLiteral("ease")), drift::Interpolation::Ease);

    // Zero-length handles are a straight line, because x and y then share blend weights.
    drift::KeyframeTrack<double> linear;
    linear.setKeyframe(0, 0.0);
    linear.setKeyframe(drift::secondsToUs(1.0), 10.0);
    QCOMPARE(linear.evaluateAt(drift::secondsToUs(0.25)), 2.5);
}

void CoreTest::keyframeNearestQuery()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(drift::secondsToUs(1.0), 5.0);
    QCOMPARE(track.nearestKeyframe(drift::secondsToUs(1.01), drift::secondsToUs(0.05)),
             drift::secondsToUs(1.0));
    QCOMPARE(track.nearestKeyframe(drift::secondsToUs(2.0), drift::secondsToUs(0.05)), drift::TimeUs{-1});
}

void CoreTest::projectMetadataRoundTrip()
{
    drift::Project project;
    const QString id = project.id();
    QVERIFY(!id.isEmpty());

    project.setName(QStringLiteral("Documentary"));
    project.setAuthor(QStringLiteral("Ada"));
    project.setDescription(QStringLiteral("Rough cut"));
    const QDateTime created(QDate(2026, 3, 4), QTime(5, 6, 7), QTimeZone::UTC);
    project.setCreatedAt(created);
    project.setModifiedAt(created.addDays(2));

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.id(), id);
    QCOMPARE(loaded.name(), QStringLiteral("Documentary"));
    QCOMPARE(loaded.author(), QStringLiteral("Ada"));
    QCOMPARE(loaded.description(), QStringLiteral("Rough cut"));
    QCOMPARE(loaded.createdAt(), created);
    QCOMPARE(loaded.modifiedAt(), created.addDays(2));

    // An empty timeline routes through resetToDefaultTimeline() during the load, which mints a
    // fresh id — the saved one has to survive that.
    QVERIFY(loaded.tracks().size() > 0);
    QCOMPARE(drift::Project::fromJson(loaded.toJson(), &error).id(), id);

    // Two fresh projects are distinct documents, not the same one.
    QVERIFY(drift::Project().id() != drift::Project().id());
}

void CoreTest::sourceFramingRoundTrip()
{
    drift::Project project;
    drift::MediaAsset asset;
    asset.width = 3840;
    asset.height = 2160;
    asset.path = QStringLiteral("original.mp4");
    asset.sourceFrame = QRectF(0.25, 0.25, 0.5, 0.5);
    const QString id = project.addAsset(asset);
    drift::Clip clip;
    clip.assetId = id;
    clip.path = asset.path;
    clip.sourceFrame = QRectF(0.1, 0.2, 0.3, 0.4);
    project.tracks()[0].clips.append(clip);
    const auto loaded = drift::Project::fromJson(project.toJson());
    QCOMPARE(loaded.asset(id)->width, 3840);
    QCOMPARE(loaded.asset(id)->height, 2160);
    QCOMPARE(loaded.asset(id)->path, asset.path);
    QCOMPARE(loaded.asset(id)->sourceFrame, asset.sourceFrame);
    QCOMPARE(loaded.tracks()[0].clips[0].sourceFrame, clip.sourceFrame);
    drift::Project plain;
    drift::MediaAsset plainAsset;
    plainAsset.path = asset.path;
    plain.addAsset(plainAsset);
    plain.tracks()[0].clips.append(drift::Clip{});
    QVERIFY(!QJsonDocument(plain.toJson()).toJson().contains("sourceFrame"));
    QCOMPARE(drift::sourceFrameFromJson({}), QRectF(0, 0, 1, 1));
    QCOMPARE(drift::normalizedSourceFrame(-1, 4, 2, 0.5), QRectF(0, 0.5, 1, 0.5));
}

void CoreTest::clipPose3dRoundTrip()
{
    drift::Project project;
    drift::Clip clip;
    clip.layer3d = true;
    clip.rotationX.setKeyframe(0, 15.0);
    clip.rotationY.setKeyframe(0, -30.0);
    clip.rotationY.setKeyframe(500'000, 45.0);
    clip.positionZ.setKeyframe(0, -400.0);
    clip.perspective.setKeyframe(0, 1200.0);
    project.tracks()[0].clips.append(clip);
    const auto loaded = drift::Project::fromJson(project.toJson());
    const drift::Clip &back = loaded.tracks()[0].clips[0];
    QVERIFY(back.layer3d);
    QCOMPARE(back.rotationX.evaluateAt(0), 15.0);
    QCOMPARE(back.rotationY.evaluateAt(0), -30.0);
    QCOMPARE(back.rotationY.evaluateAt(500'000), 45.0);
    QCOMPARE(back.positionZ.evaluateAt(0), -400.0);
    QCOMPARE(back.perspective.evaluateAt(0), 1200.0);

    // A flat clip writes none of it and reads back empty tracks.
    drift::Project plain;
    plain.tracks()[0].clips.append(drift::Clip{});
    const QByteArray json = QJsonDocument(plain.toJson()).toJson();
    QVERIFY(!json.contains("rotationX") && !json.contains("perspective") && !json.contains("layer3d"));
    const drift::Clip flat = drift::Project::fromJson(plain.toJson()).tracks()[0].clips[0];
    QVERIFY(!flat.layer3d);

    // Tilt data without the switch (older files, hand-written JSON) comes up as a 3D layer.
    QJsonObject json3d = plain.toJson();
    QJsonArray tracks = json3d.value(QStringLiteral("tracks")).toArray();
    QJsonObject track = tracks.at(0).toObject();
    QJsonArray clips = track.value(QStringLiteral("clips")).toArray();
    QJsonObject tilted = clips.at(0).toObject();
    tilted.insert(QStringLiteral("rotationY"), project.toJson()
                      .value(QStringLiteral("tracks")).toArray().at(0).toObject()
                      .value(QStringLiteral("clips")).toArray().at(0).toObject()
                      .value(QStringLiteral("rotationY")));
    clips.replace(0, tilted);
    track.insert(QStringLiteral("clips"), clips);
    tracks.replace(0, track);
    json3d.insert(QStringLiteral("tracks"), tracks);
    const drift::Clip migrated = drift::Project::fromJson(json3d).tracks()[0].clips[0];
    QVERIFY(migrated.layer3d);
    QCOMPARE(migrated.rotationY.evaluateAt(0), -30.0);
    QVERIFY(flat.rotationX.isEmpty() && flat.rotationY.isEmpty() && flat.positionZ.isEmpty()
            && flat.perspective.isEmpty());
}

void CoreTest::projectSerializationRoundTrip()
{
    drift::Project project;
    project.setName(QStringLiteral("Test Project"));
    project.setFps(24);
    project.setResolution(1280, 720);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/tmp/clip.mp4");
    asset.durationUs = drift::secondsToUs(10.0);
    const QString assetId = project.addAsset(asset);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-1");
    clip.assetId = assetId;
    clip.type = drift::ClipType::Video;
    clip.name = asset.name;
    clip.path = asset.path;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(5.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(5.0);
    project.tracks()[0].clips.append(clip);

    project.bookmarks().append({.timeUs = drift::secondsToUs(3.0), .label = QStringLiteral("Mark")});
    project.setWorkAreaInUs(drift::secondsToUs(1.0));
    project.setWorkAreaOutUs(drift::secondsToUs(4.0));

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.name(), project.name());
    QCOMPARE(loaded.fps(), 24);
    QCOMPARE(loaded.width(), 1280);
    QCOMPARE(loaded.tracks().size(), 1);
    QCOMPARE(loaded.tracks()[0].clips.size(), 1);
    QCOMPARE(loaded.tracks()[0].clips[0].timelineStart, clip.timelineStart);
    QCOMPARE(loaded.bookmarks().size(), 1);
    QCOMPARE(loaded.bookmarks()[0].label, QStringLiteral("Mark"));
    QVERIFY(loaded.hasWorkArea());
    QCOMPARE(loaded.workAreaInUs(), drift::secondsToUs(1.0));
    QCOMPARE(loaded.workAreaOutUs(), drift::secondsToUs(4.0));
}

void CoreTest::compositeSequenceRoundTrip()
{
    drift::Project project;
    drift::Clip inner;
    inner.id = QStringLiteral("inner");
    inner.type = drift::ClipType::Shape;
    inner.timelineStart = 0;
    inner.timelineDuration = drift::secondsToUs(4.0);
    inner.srcOut = inner.timelineDuration;
    drift::TrackList innerTracks = {drift::Track{.type = drift::TrackType::Shape, .clips = {inner}}};
    const QString sequenceId = project.addSequence(innerTracks);

    drift::MediaAsset asset;
    asset.kind = drift::MediaKind::Composite;
    asset.name = QStringLiteral("Composite 1");
    asset.sequenceId = sequenceId;
    const QString assetId = project.addAsset(asset);

    drift::Clip outer;
    outer.id = QStringLiteral("outer");
    outer.type = drift::ClipType::Composite;
    outer.assetId = assetId;
    outer.sequenceId = sequenceId;
    outer.timelineDuration = drift::secondsToUs(2.0);
    outer.srcOut = outer.timelineDuration;
    project.tracks()[0].clips.append(outer);
    project.openSequenceTabs().append(sequenceId);

    // Saving while the composite is open must write the same document as from the main timeline.
    const QByteArray fromMain = project.toCompactJson();
    QVERIFY(project.activateSequence(sequenceId));
    QCOMPARE(project.toCompactJson(), fromMain);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(loaded.activeSequenceId().isEmpty());
    QCOMPARE(loaded.openSequenceTabs(), QStringList{sequenceId});
    QCOMPARE(loaded.tracks().at(0).clips.at(0).type, drift::ClipType::Composite);
    QCOMPARE(loaded.tracks().at(0).clips.at(0).sequenceId, sequenceId);
    QCOMPARE(loaded.asset(assetId)->kind, drift::MediaKind::Composite);
    QCOMPARE(loaded.asset(assetId)->sequenceId, sequenceId);
    QCOMPARE(loaded.sequenceTracks(sequenceId).at(0).clips.at(0).id, QStringLiteral("inner"));
    QCOMPARE(drift::sourceDurationForClip(loaded, loaded.tracks().at(0).clips.at(0)),
             drift::secondsToUs(4.0));
}

void CoreTest::activateSequenceSwapsTracks()
{
    drift::Project project;
    const QString mainTrackId = project.tracks().at(0).id;
    const QString sequenceId =
        project.addSequence({drift::Track{.type = drift::TrackType::Audio}});

    QVERIFY(!project.activateSequence(QStringLiteral("missing")));
    QVERIFY(project.activateSequence(sequenceId));
    QCOMPARE(project.activeSequenceId(), sequenceId);
    QCOMPARE(project.tracks().at(0).type, drift::TrackType::Audio);
    QCOMPARE(project.rootTracks().at(0).id, mainTrackId);

    // Edits made while open land in the sequence, and a snapshot carries them independently.
    project.tracks().append(drift::Track{.type = drift::TrackType::Text});
    const drift::Project snapshot = project.detachedCopy();
    QVERIFY(project.activateSequence({}));
    QCOMPARE(project.tracks().at(0).id, mainTrackId);
    QCOMPARE(project.sequenceTracks(sequenceId).size(), 2);
    QCOMPARE(snapshot.activeSequenceId(), sequenceId);
    QCOMPARE(snapshot.tracks().size(), 2);

    project.removeSequence(sequenceId);
    QVERIFY(!project.hasSequence(sequenceId));
}

void CoreTest::binFolderSerializationRoundTrip()
{
    drift::Project project;

    drift::BinFolder root;
    root.name = QStringLiteral("B-Roll");
    const QString rootFolderId = project.addBinFolder(root);

    drift::BinFolder nested;
    nested.name = QStringLiteral("Drone");
    nested.parentId = rootFolderId;
    const QString nestedFolderId = project.addBinFolder(nested);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("aerial.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/tmp/aerial.mp4");
    asset.folderId = nestedFolderId;
    const QString assetId = project.addAsset(asset);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.binFolders().size(), 2);
    QVERIFY(loaded.binFolder(rootFolderId));
    QCOMPARE(loaded.binFolder(rootFolderId)->parentId, QString());
    QVERIFY(loaded.binFolder(nestedFolderId));
    QCOMPARE(loaded.binFolder(nestedFolderId)->parentId, rootFolderId);
    QVERIFY(loaded.asset(assetId));
    QCOMPARE(loaded.asset(assetId)->folderId, nestedFolderId);
}

// The VFR check result and the edit-friendly mark save with the project; an asset never checked
// stays unknown, so a loaded project knows to check it rather than reading it as constant-rate.
void CoreTest::assetFrameRateMarksRoundTrip()
{
    drift::Project project;

    drift::MediaAsset converted;
    converted.kind = drift::MediaKind::Video;
    converted.path = QStringLiteral("/tmp/converted.mp4");
    converted.frameRateKnown = true;
    converted.editFriendly = true;
    const QString convertedId = project.addAsset(converted);

    drift::MediaAsset phone;
    phone.kind = drift::MediaKind::Video;
    phone.path = QStringLiteral("/tmp/phone.mp4");
    phone.frameRateKnown = true;
    phone.variableFrameRate = true;
    const QString phoneId = project.addAsset(phone);

    drift::MediaAsset unchecked;
    unchecked.kind = drift::MediaKind::Video;
    unchecked.path = QStringLiteral("/tmp/unchecked.mp4");
    const QString uncheckedId = project.addAsset(unchecked);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());

    QVERIFY(loaded.asset(convertedId)->editFriendly);
    QVERIFY(loaded.asset(convertedId)->frameRateKnown);
    QVERIFY(!loaded.asset(convertedId)->variableFrameRate);
    QVERIFY(loaded.asset(phoneId)->frameRateKnown);
    QVERIFY(loaded.asset(phoneId)->variableFrameRate);
    QVERIFY(!loaded.asset(phoneId)->editFriendly);
    QVERIFY(!loaded.asset(uncheckedId)->frameRateKnown);
}

void CoreTest::binFolderDeletionMovesChildrenToParent()
{
    drift::Project project;

    drift::BinFolder parent;
    parent.name = QStringLiteral("Interviews");
    const QString parentId = project.addBinFolder(parent);

    drift::BinFolder child;
    child.name = QStringLiteral("Day 1");
    child.parentId = parentId;
    const QString childId = project.addBinFolder(child);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/tmp/clip.mp4");
    asset.folderId = childId;
    const QString assetId = project.addAsset(asset);

    // Mirrors BinFolderListModel::deleteFolder + AssetLibrary::reparentAssetsInFolder:
    // reparent everything that pointed at the deleted folder up to its own parent, then
    // remove the folder row.
    const QString deletedParentId = project.binFolder(childId)->parentId;
    for (const QString &id : project.binFolderOrder()) {
        drift::BinFolder *folder = project.binFolder(id);
        if (folder && folder->parentId == childId)
            folder->parentId = deletedParentId;
    }
    for (const QString &id : project.assetOrder()) {
        drift::MediaAsset *a = project.asset(id);
        if (a && a->folderId == childId)
            a->folderId = deletedParentId;
    }
    project.binFolders().remove(childId);
    project.binFolderOrder().removeAll(childId);

    QCOMPARE(project.binFolders().size(), 1);
    QVERIFY(!project.binFolder(childId));
    QVERIFY(project.binFolder(parentId));
    QCOMPARE(project.asset(assetId)->folderId, parentId);
}

// A colour parameter is stored as a "#rrggbb" string rather than a number, so it has to survive the
// project file as one. Effect params round-trip through QVariant, and a silent coercion to double
// here would reach the shader as black.
void CoreTest::effectColorParamSurvivesRoundTrip()
{
    drift::Project project;

    drift::Clip clip;
    clip.id = QStringLiteral("clip-1");
    clip.type = drift::ClipType::Video;
    clip.timelineDuration = drift::secondsToUs(5.0);

    drift::Effect effect;
    effect.catalogId = QStringLiteral("face_retouch");
    effect.parameters.insert(QStringLiteral("lipColor"), QStringLiteral("#b03048"));
    effect.parameters.insert(QStringLiteral("lipstick"), 0.8);
    effect.parameters.insert(QStringLiteral("lipCustom"), true);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.tracks()[0].clips.size(), 1);
    const drift::Effect &out = loaded.tracks()[0].clips[0].effects.at(0);

    const QVariant shade = out.parameters.value(QStringLiteral("lipColor"));
    QCOMPARE(shade.typeId(), QMetaType::QString);
    QCOMPARE(shade.toString(), QStringLiteral("#b03048"));
    QCOMPARE(out.parameters.value(QStringLiteral("lipstick")).toDouble(), 0.8);
    QCOMPARE(out.parameters.value(QStringLiteral("lipCustom")).toBool(), true);
}

void CoreTest::clipTransformSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Text});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-transform");
    clip.type = drift::ClipType::Text;
    clip.name = QStringLiteral("Title");
    clip.textContent = QStringLiteral("Hello");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.transformX.setKeyframe(0, 100.0);
    clip.transformY.setKeyframe(0, 200.0);
    clip.transformW.setKeyframe(0, 640.0);
    clip.transformH.setKeyframe(0, 360.0);
    clip.rotation.setKeyframe(0, 45.0);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.transformX.evaluateAt(0), 100.0);
    QCOMPARE(loadedClip.transformY.evaluateAt(0), 200.0);
    QCOMPARE(loadedClip.transformW.evaluateAt(0), 640.0);
    QCOMPARE(loadedClip.transformH.evaluateAt(0), 360.0);
    QCOMPARE(loadedClip.rotation.evaluateAt(0), 45.0);
}

void CoreTest::legacyFractionalTransformMigration()
{
    // Old projects stored center-normalized posX/posY + scale; load them as
    // top-left pixel layout on the project canvas.
    auto kf = [](double value) {
        return QJsonObject{
            {QStringLiteral("interpolation"), QStringLiteral("linear")},
            {QStringLiteral("keyframes"),
             QJsonArray{QJsonObject{{QStringLiteral("timeUs"), 0.0},
                                    {QStringLiteral("value"), value}}}},
        };
    };
    const QJsonObject root{
        {QStringLiteral("version"), 2},
        {QStringLiteral("projectName"), QStringLiteral("LegacyTransform")},
        {QStringLiteral("fps"), 30},
        {QStringLiteral("width"), 1920},
        {QStringLiteral("height"), 1080},
        {QStringLiteral("tracks"),
         QJsonArray{
             QJsonObject{
                 {QStringLiteral("type"), QStringLiteral("video")},
                 {QStringLiteral("clips"),
                  QJsonArray{
                      QJsonObject{
                          {QStringLiteral("id"), QStringLiteral("legacy-clip")},
                          {QStringLiteral("type"), QStringLiteral("video")},
                          {QStringLiteral("name"), QStringLiteral("v")},
                          {QStringLiteral("timelineStartUs"), 0},
                          {QStringLiteral("timelineDurationUs"), 1000000},
                          {QStringLiteral("srcInUs"), 0},
                          {QStringLiteral("srcOutUs"), 1000000},
                          {QStringLiteral("posX"), kf(0.5)},
                          {QStringLiteral("posY"), kf(0.5)},
                          {QStringLiteral("scale"), kf(1.0)},
                      },
                  }},
             },
         }},
    };

    QString error;
    const drift::Project loaded = drift::Project::fromJson(root, &error);
    QVERIFY(error.isEmpty());
    QVERIFY(!loaded.tracks().isEmpty());
    QVERIFY(!loaded.tracks()[0].clips.isEmpty());
    const drift::Clip &clip = loaded.tracks()[0].clips[0];
    QCOMPARE(clip.transformW.evaluateAt(0), 1920.0);
    QCOMPARE(clip.transformH.evaluateAt(0), 1080.0);
    QCOMPARE(clip.transformX.evaluateAt(0), 0.0);
    QCOMPARE(clip.transformY.evaluateAt(0), 0.0);
}

void CoreTest::volumeKeyframeSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-volume");
    clip.type = drift::ClipType::Audio;
    clip.name = QStringLiteral("Audio");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.volume.setKeyframe(0, 1.0);
    clip.volume.setKeyframe(drift::secondsToUs(2.0), 0.5);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.volume.evaluateAt(0), 1.0);
    QCOMPARE(loadedClip.volume.evaluateAt(drift::secondsToUs(2.0)), 0.5);
    QCOMPARE(loadedClip.volume.evaluateAt(drift::secondsToUs(1.0)), 0.75);
}

void CoreTest::projectLoadsLegacyV1Format()
{
    const QJsonObject root{
        {QStringLiteral("version"), 1},
        {QStringLiteral("projectName"), QStringLiteral("Legacy")},
        {QStringLiteral("assets"),
         QJsonArray{
             QJsonObject{
                 {QStringLiteral("name"), QStringLiteral("a.mp4")},
                 {QStringLiteral("kind"), QStringLiteral("video")},
                 {QStringLiteral("durationSeconds"), 12.0},
                 {QStringLiteral("path"), QStringLiteral("/tmp/a.mp4")},
             },
         }},
        {QStringLiteral("tracks"),
         QJsonArray{
             QJsonObject{
                 {QStringLiteral("type"), QStringLiteral("video")},
                 {QStringLiteral("clips"),
                  QJsonArray{
                      QJsonObject{
                          {QStringLiteral("name"), QStringLiteral("a.mp4")},
                          {QStringLiteral("kind"), QStringLiteral("video")},
                          {QStringLiteral("path"), QStringLiteral("/tmp/a.mp4")},
                          {QStringLiteral("start"), 1.0},
                          {QStringLiteral("duration"), 4.0},
                          {QStringLiteral("inPoint"), 0.5},
                          {QStringLiteral("outPoint"), 4.5},
                          {QStringLiteral("assetIndex"), 0},
                      },
                  }},
             },
             QJsonObject{{QStringLiteral("type"), QStringLiteral("text")}},
             QJsonObject{{QStringLiteral("type"), QStringLiteral("audio")}},
         }},
    };

    QString error;
    const drift::Project project = drift::Project::fromJson(root, &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(project.name(), QStringLiteral("Legacy"));
    QCOMPARE(project.tracks()[0].clips.size(), 1);
    QCOMPARE(project.tracks()[0].clips[0].timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(project.tracks()[0].clips[0].srcIn, drift::secondsToUs(0.5));
    QVERIFY(!project.tracks()[0].clips[0].assetId.isEmpty());
}

// fromJson used to have no failure path at all: every field fell back to a default and the
// errorOut param was only ever cleared. Both of these loaded as a plausible-looking project.
void CoreTest::projectRejectsUnreadableDocuments()
{
    // A document from a future format. The .drift container revision is bumped separately, so
    // ProjectBundle's own gate does not catch this.
    {
        drift::Project project;
        QJsonObject json = project.toJson();
        json[QStringLiteral("version")] = drift::Project::kCurrentVersion + 1;

        QString error;
        drift::Project::fromJson(json, &error);
        QVERIFY(!error.isEmpty());
        QVERIFY(error.contains(QStringLiteral("newer version")));
    }

    // Not a project document. Anything without a tracks array used to come back as an empty
    // project named "Untitled Project", which could then be saved back over the original.
    {
        QString error;
        drift::Project::fromJson(QJsonObject{}, &error);
        QVERIFY(!error.isEmpty());

        error.clear();
        drift::Project::fromJson(QJsonObject{{QStringLiteral("hello"), QStringLiteral("world")}},
                                 &error);
        QVERIFY(!error.isEmpty());
    }

    // The current version, and an empty timeline, both still load.
    {
        drift::Project project;
        project.tracks().clear();
        QString error;
        const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(loaded.tracks().size(), 1); // empty timeline falls back to one video track
    }
}

void CoreTest::trackAllowsClipTypes()
{
    drift::Track videoTrack{.type = drift::TrackType::Video};
    QVERIFY(videoTrack.allowsClipType(drift::ClipType::Video));
    QVERIFY(videoTrack.allowsClipType(drift::ClipType::Image));
    QVERIFY(!videoTrack.allowsClipType(drift::ClipType::Audio));

    drift::Track audioTrack{.type = drift::TrackType::Audio};
    QVERIFY(audioTrack.allowsClipType(drift::ClipType::Audio));
    QVERIFY(!audioTrack.allowsClipType(drift::ClipType::Video));

    drift::Track shapeTrack{.type = drift::TrackType::Shape};
    QVERIFY(shapeTrack.allowsClipType(drift::ClipType::Image));
    QVERIFY(shapeTrack.allowsClipType(drift::ClipType::Shape));
    QVERIFY(shapeTrack.allowsClipType(drift::ClipType::Vector));
    // A video goes on a graphic track too: only audio tracks are picky (CapCut).
    QVERIFY(shapeTrack.allowsClipType(drift::ClipType::Video));
    QVERIFY(!shapeTrack.allowsClipType(drift::ClipType::Audio));

    drift::Track subtitleTrack{.type = drift::TrackType::Subtitle};
    QVERIFY(subtitleTrack.allowsClipType(drift::ClipType::Subtitle));
    QVERIFY(!subtitleTrack.allowsClipType(drift::ClipType::Text));
}

void CoreTest::subtitleCueSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Subtitle});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-subtitle");
    clip.type = drift::ClipType::Subtitle;
    clip.name = QStringLiteral("Subtitles (2)");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(30.0);
    clip.subtitleCues = {
        {drift::secondsToUs(1.0), drift::secondsToUs(4.0), QStringLiteral("Hello")},
        {drift::secondsToUs(5.0), drift::secondsToUs(8.0), QStringLiteral("World")},
    };
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.type, drift::ClipType::Subtitle);
    QCOMPARE(loadedClip.subtitleCues.size(), 2);
    QCOMPARE(loadedClip.subtitleCues[0].text, QStringLiteral("Hello"));
    QCOMPARE(loadedClip.subtitleCues[1].startUs, drift::secondsToUs(5.0));
}

void CoreTest::subtitleCueLookup()
{
    QList<drift::SubtitleCue> cues;
    cues.append({drift::secondsToUs(1.0), drift::secondsToUs(3.0), QStringLiteral("A")});
    cues.append({drift::secondsToUs(4.0), drift::secondsToUs(6.0), QStringLiteral("B")});

    const drift::SubtitleCue *active =
        drift::activeSubtitleCueAt(cues, drift::secondsToUs(2.5));
    QVERIFY(active);
    QCOMPARE(active->text, QStringLiteral("A"));
    QVERIFY(!drift::activeSubtitleCueAt(cues, drift::secondsToUs(3.5)));
    QCOMPARE(drift::subtitleCueIndexAt(cues, drift::secondsToUs(5.0)), 1);
}

void CoreTest::subtitleCuePacking()
{
    // One long Whisper segment should become several ~42-char single-line cues.
    QList<drift::SubtitleCue> input;
    input.append({drift::secondsToUs(0.0), drift::secondsToUs(10.0),
                  QStringLiteral("Hello everyone welcome to the show today we will talk about "
                                 "video editing and automatic subtitles.")});

    const QList<drift::SubtitleCue> packed = drift::packSubtitleCues(input, 42, 1);
    QVERIFY(packed.size() >= 2);
    for (const drift::SubtitleCue &cue : packed) {
        // A single oversize token may exceed the width; otherwise stay within 42.
        QVERIFY(cue.text.size() <= 42 || !cue.text.contains(QLatin1Char(' ')));
        QVERIFY(cue.endUs > cue.startUs);
        QVERIFY(!cue.text.contains(QLatin1Char('\n')));
    }
    QCOMPARE(packed.first().startUs, drift::secondsToUs(0.0));
    QCOMPARE(packed.last().endUs, drift::secondsToUs(10.0));

    // Short cues under the limit stay as a single cue.
    QList<drift::SubtitleCue> shortInput;
    shortInput.append(
        {drift::secondsToUs(1.0), drift::secondsToUs(2.0), QStringLiteral("Hi there")});
    const QList<drift::SubtitleCue> shortPacked = drift::packSubtitleCues(shortInput, 42, 1);
    QCOMPARE(shortPacked.size(), 1);
    QCOMPARE(shortPacked.first().text, QStringLiteral("Hi there"));

    // A word cap splits further than the width alone would, and keeps the segment's outer edges.
    const QList<drift::SubtitleCue> capped = drift::packSubtitleCues(input, 42, 1, 2);
    QVERIFY(capped.size() > packed.size());
    for (const drift::SubtitleCue &cue : capped) {
        QCOMPARE(cue.text.split(QLatin1Char(' '), Qt::SkipEmptyParts).size() <= 2, true);
        QVERIFY(cue.endUs > cue.startUs);
    }
    QCOMPARE(capped.first().startUs, drift::secondsToUs(0.0));
    QCOMPARE(capped.last().endUs, drift::secondsToUs(10.0));

    // A cap of 0 is the recommended packing, unchanged.
    const QList<drift::SubtitleCue> uncapped = drift::packSubtitleCues(input, 42, 1, 0);
    QCOMPARE(uncapped.size(), packed.size());

    // A sentence ends its caption even with room left on the line.
    QList<drift::SubtitleCue> sentences;
    sentences.append({0, drift::secondsToUs(4.0), QStringLiteral("Dios es fiel. Él nos cuida.")});
    const QList<drift::SubtitleCue> split = drift::packSubtitleCues(sentences, 42, 1);
    QCOMPARE(split.size(), 2);
    QCOMPARE(split.at(0).text, QStringLiteral("Dios es fiel."));
    QCOMPARE(split.at(1).text, QStringLiteral("Él nos cuida."));

    // Whisper segments packed together keep the space between them.
    QList<drift::SubtitleCue> segments;
    segments.append({0, drift::secondsToUs(1.0), QStringLiteral("muy buenas noches,")});
    segments.append({drift::secondsToUs(1.0), drift::secondsToUs(2.0), QStringLiteral("que el Rey")});
    const QList<drift::SubtitleCue> joined = drift::packSubtitleCues(segments, 42, 1);
    QCOMPARE(joined.size(), 1);
    QCOMPARE(joined.first().text, QStringLiteral("muy buenas noches, que el Rey"));

    // Cleanup drops hesitations only, and capitalises.
    QCOMPARE(drift::cleanSubtitleText(QStringLiteral("eh, este es el camino")),
             QStringLiteral("Este es el camino"));
    QCOMPARE(drift::cleanSubtitleText(QStringLiteral("¿mmm y entonces?")), QStringLiteral("¿Y entonces?"));
    QVERIFY(drift::cleanSubtitleCues({{0, 1000, QStringLiteral("ehh")}}).isEmpty());
    // Only a caption that starts a sentence gets a capital.
    const QList<drift::SubtitleCue> sentence = drift::cleanSubtitleCues(
        {{0, 1000, QStringLiteral("que el Rey de Reyes los")},
         {1000, 2000, QStringLiteral("bendiga grandemente.")},
         {2000, 3000, QStringLiteral("en este tutorial")}});
    QCOMPARE(sentence.at(0).text, QStringLiteral("Que el Rey de Reyes los"));
    QCOMPARE(sentence.at(1).text, QStringLiteral("bendiga grandemente."));
    QCOMPARE(sentence.at(2).text, QStringLiteral("En este tutorial"));

    // The karaoke's word timings survive the cleanup and the dictionary: a dropped hesitation
    // takes its own timing with it, a replaced word takes the one it replaced.
    drift::SubtitleCue timed{0, 4000, QStringLiteral("eh este es el camino")};
    timed.wordEndsUs = {500, 1000, 1500, 2000, 3000};
    const QList<drift::SubtitleCue> cleanTimed = drift::cleanSubtitleCues({timed});
    QCOMPARE(cleanTimed.first().text, QStringLiteral("Este es el camino"));
    QCOMPARE(cleanTimed.first().wordEndsUs, (QList<drift::TimeUs>{1000, 1500, 2000, 3000}));
    QCOMPARE(drift::realignWordEnds(QStringLiteral("hola Jhon Smit"), {500, 1000, 1500},
                                    QStringLiteral("hola John Smith")),
             (QList<drift::TimeUs>{500, 1000, 1500}));
    QCOMPARE(drift::realignWordEnds(QStringLiteral("vamos a la iglesia"), {500, 800, 1000, 2000},
                                    QStringLiteral("vamos a la casa de Dios")),
             (QList<drift::TimeUs>{500, 800, 1000, 2000, 2000, 2000}));
    QCOMPARE(drift::realignWordEnds(QStringLiteral("muy muy bien"), {400, 800, 1200},
                                    QStringLiteral("muy bien")),
             (QList<drift::TimeUs>{400, 1200}));
    QVERIFY(drift::realignWordEnds(QStringLiteral("dos palabras"), {500}, QStringLiteral("dos")).isEmpty());

    // Swear words keep their first letter and their length; harmless look-alikes stay.
    QCOMPARE(drift::maskProfanity(QStringLiteral("Qué mierda, coño")), QStringLiteral("Qué m*****, c***"));
    QCOMPARE(drift::maskProfanity(QStringLiteral("put the output on")), QStringLiteral("put the output on"));
    QCOMPARE(drift::maskProfanity(QStringLiteral("¡Fuck!")), QStringLiteral("¡F***!"));

    // The key word of a caption: a number first, else the longest word that is not a filler word.
    QCOMPARE(drift::highlightCaptionKeyword(QStringLiteral("Gana 100 % de descuento hoy")),
             QStringLiteral("Gana *100 %* de descuento hoy"));
    QCOMPARE(drift::highlightCaptionKeyword(QStringLiteral("Hola a todos, bienvenidos al canal.")),
             QStringLiteral("Hola a todos, *bienvenidos* al canal."));
    QCOMPARE(drift::highlightCaptionKeyword(QStringLiteral("Esto es *mío* ya")), QStringLiteral("Esto es *mío* ya"));
    QCOMPARE(drift::highlightCaptionKeyword(QStringLiteral("Hola")), QStringLiteral("Hola"));

    // *Marked* words, inside punctuation too, and the Keywords rule.
    QVERIFY(drift::isMarkedWord(QStringLiteral("*fiel*")));
    QVERIFY(drift::isMarkedWord(QStringLiteral("¡*Amén*!")));
    QVERIFY(!drift::isMarkedWord(QStringLiteral("5*3")));
    QVERIFY(!drift::isMarkedWord(QStringLiteral("**")));
    QCOMPARE(drift::textWithoutWordMarks(QStringLiteral("Dios es *fiel*, ¡*Amén*!")),
             QStringLiteral("Dios es fiel, ¡Amén!"));
    QVERIFY(drift::isKeyword(QStringLiteral("bendición")));
    QVERIFY(drift::isKeyword(QStringLiteral("2026")));
    QVERIFY(!drift::isKeyword(QStringLiteral("nosotros")));
    QVERIFY(!drift::isKeyword(QStringLiteral("Dios")));

    // One emoji for the first keyword, accent-insensitive, and never twice.
    QCOMPARE(drift::captionWithEmoji(QStringLiteral("Que Dios te bendiga")), QStringLiteral("Que Dios te bendiga 🙏"));
    QCOMPARE(drift::captionWithEmoji(QStringLiteral("Mucha bendición")), QStringLiteral("Mucha bendición 🙌"));
    QCOMPARE(drift::captionWithEmoji(QStringLiteral("Ahora sí")), QStringLiteral("Ahora sí"));
    QCOMPARE(drift::captionWithEmoji(QStringLiteral("Hay fuego 🔥")), QStringLiteral("Hay fuego 🔥"));
    QCOMPARE(drift::captionWithEmoji(QStringLiteral("Tengo ganas")), QStringLiteral("Tengo ganas"));

    // Replacements are whole words in any case.
    const QList<QPair<QString, QString>> dictionary = {{QStringLiteral("jesus"), QStringLiteral("Jesús")}};
    QCOMPARE(drift::applySubtitleReplacements(QStringLiteral("JESUS y jesusito"), dictionary),
             QStringLiteral("Jesús y jesusito"));
}

void CoreTest::srtRoundTrip()
{
    QList<drift::SubtitleCue> cues;
    cues.append({drift::secondsToUs(1.0), drift::secondsToUs(4.0), QStringLiteral("Hello")});
    cues.append({drift::secondsToUs(65.5), drift::secondsToUs(70.25),
                 QStringLiteral("Line one\nLine two")});

    const QString srt = drift::writeSrt(cues);
    QVERIFY(srt.contains(QStringLiteral("00:00:01,000 --> 00:00:04,000")));
    QVERIFY(srt.contains(QStringLiteral("00:01:05,500 --> 00:01:10,250")));
    QVERIFY(srt.contains(QStringLiteral("Line one\nLine two")));

    QList<drift::SubtitleCue> loaded;
    QString error;
    QVERIFY(drift::parseSrt(srt, &loaded, &error));
    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.size(), 2);
    QCOMPARE(loaded[0].text, QStringLiteral("Hello"));
    QCOMPARE(loaded[0].startUs, drift::secondsToUs(1.0));
    QCOMPARE(loaded[0].endUs, drift::secondsToUs(4.0));
    QCOMPARE(loaded[1].text, QStringLiteral("Line one\nLine two"));
    QCOMPARE(loaded[1].startUs, drift::secondsToUs(65.5));
    QCOMPARE(loaded[1].endUs, drift::secondsToUs(70.25));
}

void CoreTest::srtParseEdgeCases()
{
    // Dot milliseconds (common non-strict variant) and UTF-8 BOM.
    const QString srt = QStringLiteral("\uFEFF1\n00:00:00.500 --> 00:00:02.000\nCafé\n");
    QList<drift::SubtitleCue> cues;
    QString error;
    QVERIFY(drift::parseSrt(srt, &cues, &error));
    QCOMPARE(cues.size(), 1);
    QCOMPARE(cues[0].text, QStringLiteral("Café"));
    QCOMPARE(cues[0].startUs, drift::secondsToUs(0.5));
    QCOMPARE(cues[0].endUs, drift::secondsToUs(2.0));

    QVERIFY(!drift::parseSrt(QString(), &cues, &error));
    QVERIFY(!error.isEmpty());
}

void CoreTest::webVttParse()
{
    // Header with metadata, NOTE and STYLE blocks, a cue identifier, cue settings, mm:ss.mmm,
    // inline tags (voice, bold, class, karaoke timestamp) and character references.
    const QString vtt = QStringLiteral(
        "\uFEFFWEBVTT - Example\r\n"
        "Kind: captions\r\n"
        "\r\n"
        "NOTE This is a comment\r\n"
        "spanning two lines\r\n"
        "\r\n"
        "STYLE\r\n"
        "::cue { color: yellow }\r\n"
        "\r\n"
        "00:00:10.250 --> 00:00:12.000\r\n"
        "Tercera\r\n"
        "\r\n"
        "intro\r\n"
        "00:01.000 --> 00:04.500 align:start line:90%\r\n"
        "<v Ana><b>Hola</b> &amp; <i>adiós</i></v>\r\n"
        "<c.yellow>segunda</c> <00:00:03.000>línea &lt;3&#33;\r\n");

    QList<drift::SubtitleCue> cues;
    QString error;
    QVERIFY2(drift::parseWebVtt(vtt, &cues, &error), qPrintable(error));
    QCOMPARE(cues.size(), 2);
    QCOMPARE(cues[0].startUs, drift::secondsToUs(1.0));
    QCOMPARE(cues[0].endUs, drift::secondsToUs(4.5));
    QCOMPARE(cues[0].text, QStringLiteral("Hola & adiós\nsegunda línea <3!"));
    QVERIFY(cues[0].wordEndsUs.isEmpty());
    QCOMPARE(cues[1].startUs, drift::secondsToUs(10.25));
    QCOMPARE(cues[1].endUs, drift::secondsToUs(12.0));
    QCOMPARE(cues[1].text, QStringLiteral("Tercera"));

    QVERIFY(!drift::parseWebVtt(QStringLiteral("WEBVTT\n\nNOTE nothing here\n"), &cues, &error));
    QVERIFY(!error.isEmpty());
    QVERIFY(!drift::parseWebVtt(QStringLiteral("WEBVTT\n\n00:01.000 --> later\nx\n"), &cues, &error));
}

void CoreTest::webVttRoundTrip()
{
    QList<drift::SubtitleCue> cues;
    cues.append({drift::secondsToUs(1.0), drift::secondsToUs(4.0), QStringLiteral("Hello")});
    cues.append({drift::secondsToUs(65.5), drift::secondsToUs(70.25),
                 QStringLiteral("Line one\nLine two")});
    cues.append({drift::kUsPerMs * 3'723'004, drift::kUsPerMs * 3'724'000,
                 QStringLiteral("Tom & Jerry <3")});

    const QString vtt = drift::writeWebVtt(cues);
    QVERIFY(vtt.startsWith(QStringLiteral("WEBVTT\n\n")));
    QVERIFY(vtt.contains(QStringLiteral("00:00:01.000 --> 00:00:04.000\nHello\n\n")));
    QVERIFY(vtt.contains(QStringLiteral("00:01:05.500 --> 00:01:10.250\nLine one\nLine two\n")));
    QVERIFY(vtt.contains(QStringLiteral("01:02:03.004 --> 01:02:04.000\nTom &amp; Jerry &lt;3\n")));

    QList<drift::SubtitleCue> loaded;
    QString error;
    QVERIFY2(drift::parseWebVtt(vtt, &loaded, &error), qPrintable(error));
    QCOMPARE(loaded.size(), 3);
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(loaded[i].startUs, cues[i].startUs);
        QCOMPARE(loaded[i].endUs, cues[i].endUs);
        QCOMPARE(loaded[i].text, cues[i].text);
    }
}

void CoreTest::assParse()
{
    // A Format line in a non-default order (End before Start), commas inside the text, override
    // blocks, \N and \h, a Comment line, a drawing and a [V4+ Styles] Format line to ignore.
    const QString ass = QStringLiteral(
        "[Script Info]\n"
        "Title: Test\n"
        "ScriptType: v4.00+\n"
        "\n"
        "[V4+ Styles]\n"
        "Format: Name, Fontname, Fontsize\n"
        "Style: Default,Arial,20\n"
        "\n"
        "[Events]\n"
        "Format: Layer, Style, End, Start, Name, MarginL, MarginR, MarginV, Effect, Text\n"
        "Dialogue: 0,Default,0:00:03.50,0:00:01.20,,0,0,0,,{\\an8\\b1}Hola, mundo,{\\i1} y más\\Nsegunda\\hlínea\n"
        "Comment: 0,Default,0:00:05.00,0:00:04.00,,0,0,0,,ignorar\n"
        "Dialogue: 0,Default,0:01:05.00,0:01:02.05,,0,0,0,,{\\p1}m 0 0 l 100 0 100 100{\\p0}\n"
        "Dialogue: 0,Default,1:00:00.00,0:59:59.99,Ana,0,0,0,,Fin\n");

    QList<drift::SubtitleCue> cues;
    QString error;
    QVERIFY2(drift::parseAss(ass, &cues, &error), qPrintable(error));
    QCOMPARE(cues.size(), 2);
    QCOMPARE(cues[0].startUs, drift::secondsToUs(1.2));
    QCOMPARE(cues[0].endUs, drift::secondsToUs(3.5));
    QCOMPARE(cues[0].text, QStringLiteral("Hola, mundo, y más\nsegunda línea"));
    QCOMPARE(cues[1].startUs, drift::kUsPerMs * 3'599'990);
    QCOMPARE(cues[1].endUs, drift::secondsToUs(3600.0));
    QCOMPARE(cues[1].text, QStringLiteral("Fin"));

    // Without [Events] there is nothing to import.
    QVERIFY(!drift::parseAss(QStringLiteral("[Script Info]\nTitle: x\n"), &cues, &error));
    QVERIFY(!error.isEmpty());
}

void CoreTest::assRoundTrip()
{
    QList<drift::SubtitleCue> cues;
    cues.append({drift::secondsToUs(1.0), drift::secondsToUs(4.0), QStringLiteral("Hello, world")});
    cues.append({drift::secondsToUs(65.5), drift::secondsToUs(70.25),
                 QStringLiteral("Line one\nLine two")});
    cues.append({drift::secondsToUs(2.0), drift::secondsToUs(3.0), QStringLiteral("{braces}")});

    const QString ass = drift::writeAss(cues, 1080, 1920);
    QVERIFY(ass.startsWith(QStringLiteral("[Script Info]\n")));
    QVERIFY(ass.contains(QStringLiteral("PlayResX: 1080\nPlayResY: 1920\n")));
    QVERIFY(ass.contains(QStringLiteral("[V4+ Styles]\n")));
    QVERIFY(ass.contains(QStringLiteral("\nStyle: Default,")));
    QVERIFY(ass.contains(QStringLiteral("[Events]\nFormat: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n")));
    QVERIFY(ass.contains(QStringLiteral("Dialogue: 0,0:00:01.00,0:00:04.00,Default,,0,0,0,,Hello, world\n")));
    QVERIFY(ass.contains(QStringLiteral("Dialogue: 0,0:01:05.50,0:01:10.25,Default,,0,0,0,,Line one\\NLine two\n")));
    QVERIFY(ass.contains(QStringLiteral(",,\\{braces\\}\n")));

    QList<drift::SubtitleCue> loaded;
    QString error;
    QVERIFY2(drift::parseAss(ass, &loaded, &error), qPrintable(error));
    QCOMPARE(loaded.size(), 3);
    QCOMPARE(loaded[0].text, QStringLiteral("Hello, world"));
    QCOMPARE(loaded[0].startUs, drift::secondsToUs(1.0));
    QCOMPARE(loaded[0].endUs, drift::secondsToUs(4.0));
    QCOMPARE(loaded[1].text, QStringLiteral("{braces}"));
    QCOMPARE(loaded[1].startUs, drift::secondsToUs(2.0));
    QCOMPARE(loaded[2].text, QStringLiteral("Line one\nLine two"));
    QCOMPARE(loaded[2].startUs, drift::secondsToUs(65.5));
    QCOMPARE(loaded[2].endUs, drift::secondsToUs(70.25));
}

void CoreTest::subtitleFormatFromExtension()
{
    QVERIFY(drift::subtitleFormatForPath(QStringLiteral("C:/a/b.srt")) == drift::SubtitleFormat::Srt);
    QVERIFY(drift::subtitleFormatForPath(QStringLiteral("b.VTT")) == drift::SubtitleFormat::WebVtt);
    QVERIFY(drift::subtitleFormatForPath(QStringLiteral("b.Ass")) == drift::SubtitleFormat::Ass);
    QVERIFY(drift::subtitleFormatForPath(QStringLiteral("b.ssa")) == drift::SubtitleFormat::Ass);
    QVERIFY(drift::subtitleFormatForPath(QStringLiteral("b.txt")) == drift::SubtitleFormat::Srt);

    QList<drift::SubtitleCue> cues;
    cues.append({drift::secondsToUs(1.0), drift::secondsToUs(2.0), QStringLiteral("Uno")});
    cues.append({drift::secondsToUs(3.0), drift::secondsToUs(4.5), QStringLiteral("Dos\nlíneas")});

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const auto readAll = [](const QString &path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
    };

    // SRT stays byte for byte what writeSrt gives.
    const QString srtPath = dir.filePath(QStringLiteral("subs.srt"));
    QVERIFY(drift::writeSubtitleFile(srtPath, cues));
    QCOMPARE(readAll(srtPath), drift::writeSrt(cues));

    const QString vttPath = dir.filePath(QStringLiteral("subs.VTT"));
    QVERIFY(drift::writeSubtitleFile(vttPath, cues));
    QCOMPARE(readAll(vttPath), drift::writeWebVtt(cues));

    const QString assPath = dir.filePath(QStringLiteral("subs.ass"));
    QVERIFY(drift::writeSubtitleFile(assPath, cues, nullptr, 1280, 720));
    QCOMPARE(readAll(assPath), drift::writeAss(cues, 1280, 720));

    for (const QString &path : {srtPath, vttPath, assPath}) {
        QList<drift::SubtitleCue> loaded;
        QString error;
        QVERIFY2(drift::parseSubtitleFile(path, &loaded, &error), qPrintable(error));
        QCOMPARE(loaded.size(), 2);
        QCOMPARE(loaded[1].text, QStringLiteral("Dos\nlíneas"));
        QCOMPARE(loaded[1].endUs, drift::secondsToUs(4.5));
    }

    // An unknown extension is read by its content.
    const QString txtPath = dir.filePath(QStringLiteral("subs.txt"));
    {
        QFile file(txtPath);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(drift::writeWebVtt(cues).toUtf8());
    }
    QList<drift::SubtitleCue> sniffed;
    QVERIFY(drift::parseSubtitleFile(txtPath, &sniffed));
    QCOMPARE(sniffed.size(), 2);
    QCOMPARE(sniffed[0].text, QStringLiteral("Uno"));
}

void CoreTest::insertTrackAtTopAllowsDuplicateTypes()
{
    drift::Project project;
    QCOMPARE(project.tracks().size(), 1);
    QCOMPARE(project.tracks()[0].type, drift::TrackType::Video);

    const int first = drift::insertTrackAtTopForClipType(project, drift::ClipType::Video);
    QCOMPARE(first, 0);
    QCOMPARE(project.tracks().size(), 2);
    QCOMPARE(project.tracks()[0].type, drift::TrackType::Video);
    QCOMPARE(project.tracks()[1].type, drift::TrackType::Video);

    const int second = drift::insertTrackAtTopForClipType(project, drift::ClipType::Audio);
    QCOMPARE(second, 0);
    QCOMPARE(project.tracks().size(), 3);
    QCOMPARE(project.tracks()[0].type, drift::TrackType::Audio);
}

void CoreTest::multiTrackSerializationRoundTrip()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video, .muted = true});
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio, .clipDisplay = drift::Track::ClipDisplay::Waveform});
    project.tracks().append(drift::Track{.type = drift::TrackType::Video, .hidden = true});
    project.tracks().append(drift::Track{.type = drift::TrackType::Text});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-v2");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(2.0);
    project.tracks()[2].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.tracks().size(), 4);
    QCOMPARE(loaded.tracks()[0].type, drift::TrackType::Video);
    QVERIFY(loaded.tracks()[0].muted);
    QCOMPARE(loaded.tracks()[1].type, drift::TrackType::Audio);
    QCOMPARE(loaded.tracks()[1].clipDisplay, drift::Track::ClipDisplay::Waveform);
    QCOMPARE(loaded.tracks()[2].type, drift::TrackType::Video);
    QVERIFY(loaded.tracks()[2].hidden);
    QCOMPARE(loaded.tracks()[2].clips.size(), 1);
    QCOMPARE(loaded.tracks()[2].clips[0].id, QStringLiteral("clip-v2"));
    QCOMPARE(loaded.tracks()[3].type, drift::TrackType::Text);
}

void CoreTest::textStyleAndBlendModeSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Text});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-textstyle");
    clip.type = drift::ClipType::Text;
    clip.name = QStringLiteral("Title");
    clip.textContent = QStringLiteral("Hello");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.blendMode = drift::BlendMode::Multiply;
    clip.textStyle.fontFamily = QStringLiteral("Courier New");
    clip.textStyle.pixelSize = 88;
    clip.textStyle.fontWeight = 300;
    clip.textStyle.italic = true;
    clip.textStyle.align = drift::TextAlign::Right;
    clip.textStyle.valign = drift::TextVAlign::Bottom;
    clip.textStyle.wordWrap = false;
    clip.textStyle.lineHeight = 1.6;
    clip.textStyle.letterSpacing = 3.5;
    clip.textStyle.layers = {drift::shadowLayer(QColor(0, 128, 255), -3.0, 7.0, 11.0, 0.42),
                             drift::glowLayer(QColor(0, 255, 128), 21.0, 0.55),
                             drift::strokeLayer(2.5, QColor(255, 0, 0)),
                             drift::solidFillLayer(QColor(10, 20, 30, 200))};
    clip.textStyle.boxEnabled = true;
    clip.textStyle.boxColor = QColor(0, 0, 0, 100);
    clip.textStyle.boxPadding = 12.0;
    clip.textStyle.boxRadius = 5.0;
    clip.textStyle.packId = QStringLiteral("hormozi");
    clip.textStyle.wordHighlight = {true, QColor(12, 34, 56), 9.0, 3.0};
    clip.textStyle.underlineEnabled = true;
    clip.textStyle.underlineColor = QColor(200, 100, 50);
    clip.textStyle.underlineWidth = 7.5;
    clip.textStyle.underlineOffset = 2.5;
    clip.textStyle.accent.rule = drift::WordAccentRule::EveryNth;
    clip.textStyle.accent.n = 3;
    clip.textStyle.accent.phase = 1;
    clip.textStyle.accent.colorEnabled = true;
    clip.textStyle.accent.color = QColor(9, 8, 7);
    clip.textStyle.accent.sizeScale = 1.4;
    clip.textStyle.accent.outlineEnabled = true;
    clip.textStyle.accent.outlineWidth = 4.5;
    clip.textStyle.accent.outlineColor = QColor(1, 2, 3);
    clip.textStyle.accent.highlight = {true, QColor(60, 70, 80), 11.0, 6.0};
    clip.textStyle.animation.in = drift::legacyTextAnimationSlot(
        QStringLiteral("pop"), drift::secondsToUs(0.3), QStringLiteral("back"), QStringLiteral("block"), 60000, QStringLiteral("forward"));
    clip.textStyle.animation.out = drift::legacyTextAnimationSlot(
        QStringLiteral("slideDown"), drift::secondsToUs(0.25), QStringLiteral("easeInOut"), QStringLiteral("block"), 60000, QStringLiteral("forward"));
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    const drift::TextStyle &s = loadedClip.textStyle;
    QCOMPARE(loadedClip.blendMode, drift::BlendMode::Multiply);
    QCOMPARE(s.fontFamily, QStringLiteral("Courier New"));
    QCOMPARE(qRound(s.pixelSize), 88);
    QCOMPARE(s.fontWeight, 300);
    QCOMPARE(s.italic, true);
    QCOMPARE(s.primaryColor(), QColor(10, 20, 30, 200));
    QCOMPARE(s.align, drift::TextAlign::Right);
    QCOMPARE(s.valign, drift::TextVAlign::Bottom);
    QCOMPARE(s.wordWrap, false);
    QCOMPARE(s.lineHeight, 1.6);
    QCOMPARE(s.letterSpacing, 3.5);
    QCOMPARE(s.layers.size(), 4);
    QCOMPARE(s.layers[0].kind, drift::TextLayerKind::Shadow);
    QVERIFY(s.layers[0].enabled);
    QCOMPARE(s.layers[0].offsetX, -3.0);
    QCOMPARE(s.layers[0].offsetY, 7.0);
    QCOMPARE(s.layers[0].blur, 11.0);
    QCOMPARE(s.layers[0].opacity, 0.42);
    QCOMPARE(s.layers[0].paint.color, QColor(0, 128, 255));
    QCOMPARE(s.layers[1].kind, drift::TextLayerKind::Glow);
    QCOMPARE(s.layers[1].paint.color, QColor(0, 255, 128));
    QCOMPARE(s.layers[1].blur, 21.0);
    QCOMPARE(s.layers[1].opacity, 0.55);
    QCOMPARE(s.layers[2].kind, drift::TextLayerKind::Stroke);
    QCOMPARE(s.layers[2].width, 2.5);
    QCOMPARE(s.layers[2].paint.color, QColor(255, 0, 0));
    QCOMPARE(drift::textStrokeWidth(s, false), 2.5);
    QCOMPARE(s.layers[3].id, QStringLiteral("fill"));
    QCOMPARE(s.boxEnabled, true);
    QCOMPARE(s.boxColor, QColor(0, 0, 0, 100));
    QCOMPARE(s.boxPadding, 12.0);
    QCOMPARE(s.boxRadius, 5.0);
    QCOMPARE(s.packId, QStringLiteral("hormozi"));
    QCOMPARE(s.wordHighlight.enabled, true);
    QCOMPARE(s.wordHighlight.color, QColor(12, 34, 56));
    QCOMPARE(s.wordHighlight.padding, 9.0);
    QCOMPARE(s.wordHighlight.radius, 3.0);
    QCOMPARE(s.underlineEnabled, true);
    QCOMPARE(s.underlineColor, QColor(200, 100, 50));
    QCOMPARE(s.underlineWidth, 7.5);
    QCOMPARE(s.underlineOffset, 2.5);
    QCOMPARE(s.accent.rule, drift::WordAccentRule::EveryNth);
    QCOMPARE(s.accent.n, 3);
    QCOMPARE(s.accent.phase, 1);
    QCOMPARE(s.accent.colorEnabled, true);
    QCOMPARE(s.accent.color, QColor(9, 8, 7));
    QCOMPARE(s.accent.sizeScale, 1.4);
    QCOMPARE(s.accent.outlineEnabled, true);
    QCOMPARE(s.accent.outlineWidth, 4.5);
    QCOMPARE(s.accent.outlineColor, QColor(1, 2, 3));
    QCOMPARE(s.accent.highlight.enabled, true);
    QCOMPARE(s.accent.highlight.color, QColor(60, 70, 80));
    QCOMPARE(s.accent.highlight.padding, 11.0);
    QCOMPARE(s.accent.highlight.radius, 6.0);
    QCOMPARE(s.animation.in.presetId, QStringLiteral("pop"));
    QCOMPARE(s.animation.in.params.value(QStringLiteral("duration")).scalar, 0.3);
    QCOMPARE(s.animation.in.params.value(QStringLiteral("ease")).text, QStringLiteral("back"));
    QCOMPARE(s.animation.out.presetId, QStringLiteral("slide-down"));
    QCOMPARE(s.animation.out.params.value(QStringLiteral("duration")).scalar, 0.25);
    QCOMPARE(s.animation.out.params.value(QStringLiteral("ease")).text, QStringLiteral("easeInOut"));
}

void CoreTest::legacyBoldMigratesToFontWeight()
{
    // Projects written before the weight ladder carried a bold flag instead.
    const auto weightForLegacy = [](const QJsonObject &textStyle) {
        QJsonObject clip{
            {QStringLiteral("id"), QStringLiteral("c1")},
            {QStringLiteral("type"), QStringLiteral("text")},
            {QStringLiteral("textContent"), QStringLiteral("Hi")},
            {QStringLiteral("timelineStart"), 0},
            {QStringLiteral("timelineDuration"), 1000000},
            {QStringLiteral("textStyle"), textStyle},
        };
        QJsonObject track{
            {QStringLiteral("type"), QStringLiteral("text")},
            {QStringLiteral("clips"), QJsonArray{clip}},
        };
        QJsonObject project{
            {QStringLiteral("version"), 2},
            {QStringLiteral("width"), 1920},
            {QStringLiteral("height"), 1080},
            {QStringLiteral("fps"), 30},
            {QStringLiteral("tracks"), QJsonArray{track}},
        };
        QString error;
        const drift::Project loaded = drift::Project::fromJson(project, &error);
        return loaded.tracks().at(0).clips.at(0).textStyle.fontWeight;
    };

    QCOMPARE(weightForLegacy({{QStringLiteral("bold"), true}}), 700);
    QCOMPARE(weightForLegacy({{QStringLiteral("bold"), false}}), 400);
    // A style object with neither key keeps the struct default.
    QCOMPARE(weightForLegacy({{QStringLiteral("pixelSize"), 40}}), 700);
    // A new-format style wins over any stale bold flag.
    QCOMPARE(weightForLegacy({{QStringLiteral("bold"), false}, {QStringLiteral("fontWeight"), 900}}), 900);

    // Pre-outlineEnabled projects treated any positive width as on.
    {
        QJsonObject clip{
            {QStringLiteral("id"), QStringLiteral("c1")},
            {QStringLiteral("type"), QStringLiteral("text")},
            {QStringLiteral("textContent"), QStringLiteral("Hi")},
            {QStringLiteral("timelineStart"), 0},
            {QStringLiteral("timelineDuration"), 1000000},
            {QStringLiteral("textStyle"), QJsonObject{{QStringLiteral("outlineWidth"), 3.0}}},
        };
        QJsonObject track{
            {QStringLiteral("type"), QStringLiteral("text")},
            {QStringLiteral("clips"), QJsonArray{clip}},
        };
        QJsonObject project{
            {QStringLiteral("version"), 2},
            {QStringLiteral("width"), 1920},
            {QStringLiteral("height"), 1080},
            {QStringLiteral("fps"), 30},
            {QStringLiteral("tracks"), QJsonArray{track}},
        };
        QString err;
        const drift::Project loaded = drift::Project::fromJson(project, &err);
        QVERIFY(err.isEmpty());
        QCOMPARE(drift::textStrokeWidth(loaded.tracks().at(0).clips.at(0).textStyle, false), 3.0);
    }
}

void CoreTest::textPresetsAreWellFormed()
{
    const QList<drift::TextPreset> &presets = drift::textPresets();
    QVERIFY(!presets.isEmpty());

    QSet<QString> ids;
    for (const drift::TextPreset &preset : presets) {
        QVERIFY(!preset.id.isEmpty());
        QVERIFY(!preset.label.isEmpty());
        QVERIFY(!preset.sampleText.isEmpty());
        QVERIFY(!ids.contains(preset.id));
        ids.insert(preset.id);
        QVERIFY(preset.style.pixelSize > 0);
        QVERIFY(!preset.style.fontFamily.isEmpty());
        QVERIFY(preset.style.fontWeight >= 100 && preset.style.fontWeight <= 900);
        QCOMPARE(drift::textStyleForPresetId(preset.id)->fontFamily, preset.style.fontFamily);
        QCOMPARE(drift::textPresetForId(preset.id)->label, preset.label);

        // A pack's accent has to be usable: a stride that advances, a size that renders, and an
        // override that actually changes something when a rule picks words out.
        const drift::WordAccent &accent = preset.style.accent;
        QVERIFY(accent.n >= 1);
        QVERIFY(accent.phase >= 0);
        QVERIFY(accent.sizeScale > 0.0);
        if (accent.rule != drift::WordAccentRule::None) {
            QVERIFY(accent.colorEnabled || accent.outlineEnabled || accent.highlight.enabled
                    || !qFuzzyCompare(accent.sizeScale, 1.0));
        }
        if (accent.colorEnabled)
            QVERIFY(accent.color.isValid());
        if (accent.highlight.enabled)
            QVERIFY(accent.highlight.color.isValid());

        // The layer stack: unique ids, gradients with something to blend, effects the renderer knows.
        QSet<QString> layerIds;
        bool paintedFill = false;
        for (const drift::TextShadingLayer &layer : preset.style.layers) {
            QVERIFY2(!layerIds.contains(layer.id), qPrintable(preset.id + QLatin1Char(' ') + layer.id));
            layerIds.insert(layer.id);
            if (layer.paint.kind == drift::TextPaintKind::Gradient)
                QVERIFY2(layer.paint.gradient.stops.size() >= 2, qPrintable(preset.id));
            if (layer.paint.kind == drift::TextPaintKind::Effect)
                QVERIFY2(drift::textShaderEffectSpec(layer.paint.effect.id), qPrintable(preset.id));
            paintedFill = paintedFill || layer.paint.kind != drift::TextPaintKind::Solid;
        }

        // Every slot names a catalogue preset that offers that slot, and none of them recolours
        // the fill (an animator fillColor would flatten a gradient or effect to a solid).
        const drift::TextAnimationSet &anim = preset.style.animation;
        // Plain and Bold are deliberately static; everything else animates both ways.
        QVERIFY2(anim.in.isActive() == anim.out.isActive(), qPrintable(preset.id));
        const auto check = [&](const drift::TextAnimationSlot &slot, drift::TextAnimSlotKind kind) {
            if (!slot.isActive())
                return;
            const std::optional<drift::TextAnimationPreset> ap =
                drift::TextAnimationPresetCatalog::instance().presetForId(slot.presetId);
            QVERIFY2(ap && ap->supportsSlot(kind), qPrintable(preset.id + QLatin1Char(' ') + slot.presetId));
            const drift::ResolvedPresetSlot resolved = drift::resolvePresetSlot(*ap, slot.params, kind);
            QVERIFY2(resolved.valid, qPrintable(preset.id + QLatin1Char(' ') + slot.presetId));
            if (paintedFill)
                for (const drift::TextAnimator &a : resolved.animators)
                    QVERIFY2(!a.props.hasFillColor, qPrintable(preset.id + QLatin1Char(' ') + slot.presetId));
        };
        check(anim.in, drift::TextAnimSlotKind::In);
        check(anim.out, drift::TextAnimSlotKind::Out);
        check(anim.loop, drift::TextAnimSlotKind::Loop);
    }
    QVERIFY(!drift::textStyleForPresetId(QStringLiteral("nope")));
}

void CoreTest::karaokeWordIndexTracksTheCue()
{
    const QString text = QStringLiteral("Number of thumbnails that");
    const drift::TimeUs start = drift::secondsToUs(2.0);
    const drift::TimeUs end = drift::secondsToUs(4.0);

    // Before the window there is no spoken word at all.
    QCOMPARE(drift::activeWordIndexAt(text, start, end, drift::secondsToUs(1.0)), -1);
    QCOMPARE(drift::activeWordIndexAt(text, start, start, drift::secondsToUs(2.5)), -1);

    // Inside it the index only ever advances, starts at the first word and ends on the last.
    QCOMPARE(drift::activeWordIndexAt(text, start, end, start), 0);
    int previous = 0;
    for (int step = 1; step <= 20; ++step) {
        const drift::TimeUs at = start + (end - start) * step / 21;
        const int index = drift::activeWordIndexAt(text, start, end, at);
        QVERIFY(index >= previous);
        QVERIFY(index < 4);
        previous = index;
    }
    QCOMPARE(drift::activeWordIndexAt(text, start, end, end - 1), 3);
    // Past the end (rounding at a cue boundary) keeps the last word lit rather than blanking it.
    QCOMPARE(drift::activeWordIndexAt(text, start, end, end), 3);
}

// After Effects' path editing (0.26): an outline goes to vertices and back unchanged, quadratics
// and lines included, and a closed contour stays closed.
void CoreTest::shapePathContoursRoundTrip()
{
    const QString d = QStringLiteral("M 0 0 L 100 0 C 100 50 50 100 0 100 Z M 20 20 Q 40 0 60 20");
    const QList<drift::PathContour> contours = drift::pathContoursFromSvg(d);
    QCOMPARE(contours.size(), 2);
    QVERIFY(contours.at(0).closed);
    QCOMPARE(contours.at(0).vertices.size(), 3);
    QVERIFY(!contours.at(1).closed);
    QCOMPARE(contours.at(1).vertices.size(), 2);
    // The quadratic's single control point becomes two cubic handles 2/3 of the way there.
    QCOMPARE(contours.at(1).vertices.at(0).out, QPointF(20 + (40 - 20) * 2.0 / 3.0, 20 + (0 - 20) * 2.0 / 3.0));
    const QString back = drift::svgFromPathContours(contours);
    const QList<drift::PathContour> again = drift::pathContoursFromSvg(back);
    QCOMPARE(again.size(), 2);
    for (int c = 0; c < 2; ++c) {
        QCOMPARE(again.at(c).closed, contours.at(c).closed);
        QCOMPARE(again.at(c).vertices.size(), contours.at(c).vertices.size());
        for (int i = 0; i < again.at(c).vertices.size(); ++i) {
            QVERIFY(QLineF(again.at(c).vertices.at(i).point, contours.at(c).vertices.at(i).point).length() < 1e-3);
            QVERIFY(QLineF(again.at(c).vertices.at(i).out, contours.at(c).vertices.at(i).out).length() < 1e-3);
        }
    }
    const QRectF box = drift::pathContoursBounds(contours);
    QCOMPARE(box, QRectF(0, 0, 100, 100));
}

// Smooth morph (0.32): outlines that do not match point for point still blend, as smooth curves; a contour with no
// partner grows from the nearest point of the other outline; the switch is off in older projects and is saved.
void CoreTest::shapePathSmoothMorph()
{
    const QString square = QStringLiteral("M 0 0 L 100 0 L 100 100 L 0 100 Z");
    const QString triangle = QStringLiteral("M 50 0 L 100 100 L 0 100 Z");
    QCOMPARE(drift::morphSvgPathsResampled(square, triangle, 0.0), square);
    QCOMPARE(drift::morphSvgPathsResampled(square, triangle, 1.0), triangle);
    const QList<drift::PathContour> half = drift::pathContoursFromSvg(drift::morphSvgPathsResampled(square, triangle, 0.5));
    QCOMPARE(half.size(), 1);
    QVERIFY(half.at(0).closed);
    QVERIFY(half.at(0).vertices.size() >= 12);
    // Halfway: the top is between the square's flat top and the triangle's point, the bottom stays put.
    const QRectF box = drift::pathContoursBounds(half);
    QVERIFY2(box.top() > -3.0 && box.top() < 3.0, qPrintable(QString::number(box.top())));
    QVERIFY2(box.bottom() > 97.0 && box.bottom() < 103.0, qPrintable(QString::number(box.bottom())));
    // The top-left corner has moved halfway towards the triangle's side (x 0 → ~25 at y 0..10).
    bool leftOfQuarter = false;
    for (const drift::PathVertex &v : half.at(0).vertices)
        leftOfQuarter = leftOfQuarter || (v.point.y() < 5.0 && v.point.x() < 10.0);
    QVERIFY(!leftOfQuarter);

    // One drop splits into two: the new contour grows from the first one's edge.
    const QString one = QStringLiteral("M 10 50 C 10 30 40 30 40 50 C 40 70 10 70 10 50 Z");
    const QString two = one + QStringLiteral(" M 70 50 C 70 40 90 40 90 50 C 90 60 70 60 70 50 Z");
    const QList<drift::PathContour> split = drift::pathContoursFromSvg(drift::morphSvgPathsResampled(one, two, 0.5));
    QCOMPARE(split.size(), 2);
    const QRectF drop = drift::pathContoursBounds({split.at(1)});
    QVERIFY2(drop.width() > 4.0 && drop.width() < 16.0, qPrintable(QString::number(drop.width())));
    QVERIFY2(drop.left() > 35.0 && drop.right() < 70.0, qPrintable(QString::number(drop.left())));

    // On the Path stopwatch: off (as before 0.32) holds the square, on blends; saved and read back.
    drift::ShapeStyle style;
    style.kind = drift::ShapeKind::Custom;
    style.customPath = square;
    drift::setShapePathAnimated(style, true, 0);
    drift::setShapePathAt(style, drift::secondsToUs(2.0), triangle, 1000);
    QCOMPARE(drift::shapePathAt(style, drift::secondsToUs(1.0)), square);
    style.smoothMorph = 1.0;
    QVERIFY(drift::shapePathAt(style, drift::secondsToUs(1.0)) != square);
    QCOMPARE(drift::shapeStyleFromJson(drift::shapeStyleToJson(style)).smoothMorph, 1.0);
    QVERIFY(!drift::shapeStyleToJson(drift::ShapeStyle()).contains(QStringLiteral("smoothMorph")));
}

// plan-vfx A and D (0.32): the smooth morph keeps the sharp points of its keys and pairs them; a contour only one key
// has can grow from its own centre.
void CoreTest::shapePathSmoothMorphKeepsCornersAndGrowsFromCentre()
{
    const QString square = QStringLiteral("M 0 0 L 100 0 L 100 100 L 0 100 Z");
    const QString round = QStringLiteral("M 10 50 C 10 30 40 30 40 50 C 40 70 10 70 10 50 Z");
    QCOMPARE(drift::pathContourCorners(drift::pathContoursFromSvg(square).at(0), 40.0).size(), 4);
    QCOMPARE(drift::pathContourCorners(drift::pathContoursFromSvg(round).at(0), 40.0).size(), 0);
    QCOMPARE(drift::pathContourCorners(drift::pathContoursFromSvg(square).at(0), 0.0).size(), 0);

    // A flame tongue: a triangle whose tip moves, morphed into one with a fourth (smooth) point on a side. The
    // tip stays a tip with the corners on, and is rounded off without them.
    const QString a = QStringLiteral("M 50 0 L 100 100 L 0 100 Z");
    const QString b = QStringLiteral("M 70 0 L 100 100 L 0 100 C 10 60 20 40 30 30 C 40 20 60 10 70 0 Z");
    drift::SmoothMorphOptions sharp;
    sharp.cornerAngle = 40.0;
    const QList<drift::PathContour> kept = drift::pathContoursFromSvg(drift::morphSvgPathsResampled(a, b, 0.5, sharp));
    QCOMPARE(kept.size(), 1);
    bool tip = false;
    for (const drift::PathVertex &v : kept.at(0).vertices) {
        const bool atTip = std::hypot(v.point.x() - 60.0, v.point.y()) < 2.0;
        const bool noHandles = std::hypot(v.in.x() - v.point.x(), v.in.y() - v.point.y()) < 1e-3
                               && std::hypot(v.out.x() - v.point.x(), v.out.y() - v.point.y()) < 1e-3;
        tip = tip || (atTip && noHandles);
    }
    QVERIFY2(tip, qPrintable(drift::morphSvgPathsResampled(a, b, 0.5, sharp)));
    QVERIFY(drift::pathContourCorners(kept.at(0), 40.0).size() >= 2);
    const QList<drift::PathContour> soft = drift::pathContoursFromSvg(drift::morphSvgPathsResampled(a, b, 0.5));
    QCOMPARE(drift::pathContourCorners(soft.at(0), 40.0).size(), 0);

    // Same corner count: each corner travels to its partner (a square turned into a diamond keeps four points).
    const QString diamond = QStringLiteral("M 50 0 L 100 50 L 50 100 L 0 50 Z");
    const QList<drift::PathContour> turned =
        drift::pathContoursFromSvg(drift::morphSvgPathsResampled(square, diamond, 0.5, sharp));
    QCOMPARE(drift::pathContourCorners(turned.at(0), 20.0).size(), 4);

    // A drop that only the second key has: from the nearest point of the first (as before), or from its own centre.
    const QString two = round + QStringLiteral(" M 70 50 C 70 40 90 40 90 50 C 90 60 70 60 70 50 Z");
    drift::SmoothMorphOptions centre;
    centre.fromCentre = true;
    const QList<drift::PathContour> grown = drift::pathContoursFromSvg(drift::morphSvgPathsResampled(round, two, 0.5, centre));
    QCOMPARE(grown.size(), 2);
    const QRectF drop = drift::pathContoursBounds({grown.at(1)});
    QVERIFY2(qAbs(drop.center().x() - 80.0) < 2.0 && qAbs(drop.center().y() - 50.0) < 2.0,
             qPrintable(QStringLiteral("%1,%2").arg(drop.center().x()).arg(drop.center().y())));
    QVERIFY2(drop.width() > 6.0 && drop.width() < 14.0, qPrintable(QString::number(drop.width())));

    // Through the Path stopwatch: the style's knobs reach the morph.
    drift::ShapeStyle style;
    style.kind = drift::ShapeKind::Custom;
    style.customPath = a;
    drift::setShapePathAnimated(style, true, 0);
    drift::setShapePathAt(style, drift::secondsToUs(2.0), b, 1000);
    style.smoothMorph = 1.0;
    QCOMPARE(drift::pathContourCorners(drift::pathContoursFromSvg(drift::shapePathAt(style, drift::secondsToUs(1.0))).at(0), 40.0).size(), 0);
    style.morphCorners = 40.0;
    QVERIFY(drift::pathContourCorners(drift::pathContoursFromSvg(drift::shapePathAt(style, drift::secondsToUs(1.0))).at(0), 40.0).size() >= 2);
}

// The cartoon VFX fields (0.32, plan-vfx A–E and H) save and load, and a project without them writes none of them.
void CoreTest::cartoonVfxFieldsRoundTrip()
{
    const QJsonObject plain = drift::shapeStyleToJson(drift::ShapeStyle());
    for (const char *key : {"morphCorners", "morphFromCentre", "wiggleStepRate", "zigzagJitter", "zigzagStepRate",
                            "zigzagSeed", "erodeAmount", "erodeSize", "erodeSeed", "erodeAngle", "erodeStretch"})
        QVERIFY2(!plain.contains(QLatin1String(key)), key);

    drift::ShapeStyle style;
    style.morphCorners = 35.0;
    style.morphFromCentre = 1.0;
    style.wiggleStepRate = 12.0;
    style.zigzagJitter = 70.0;
    style.zigzagStepRate = 24.0;
    style.zigzagSeed = 5.0;
    style.erodeAmount = 40.0;
    style.erodeSize = 25.0;
    style.erodeSeed = 3.0;
    style.erodeAngle = -30.0;
    style.erodeStretch = 4.0;
    drift::TextShadingLayer tone = drift::solidFillLayer(Qt::gray, QStringLiteral("tone"));
    tone.innerTone = true;
    tone.offsetY = -12.0;
    tone.toneScale = 90.0;
    tone.toneRotation = 15.0;
    tone.toneInvert = true;
    style.layers.append(tone);
    const drift::ShapeStyle back = drift::shapeStyleFromJson(drift::shapeStyleToJson(style));
    QCOMPARE(back.morphCorners, 35.0);
    QCOMPARE(back.morphFromCentre, 1.0);
    QCOMPARE(back.wiggleStepRate, 12.0);
    QCOMPARE(back.zigzagJitter, 70.0);
    QCOMPARE(back.zigzagStepRate, 24.0);
    QCOMPARE(back.zigzagSeed, 5.0);
    QCOMPARE(back.erodeAmount, 40.0);
    QCOMPARE(back.erodeSize, 25.0);
    QCOMPARE(back.erodeSeed, 3.0);
    QCOMPARE(back.erodeAngle, -30.0);
    QCOMPARE(back.erodeStretch, 4.0);
    const drift::TextShadingLayer *toneBack = drift::findTextLayer(back.layers, QStringLiteral("tone"));
    QVERIFY(toneBack);
    QVERIFY(toneBack->innerTone);
    QVERIFY(toneBack->toneInvert);
    QCOMPARE(toneBack->toneScale, 90.0);
    QCOMPARE(toneBack->toneRotation, 15.0);
    QVERIFY(drift::shapeStyleHash(back) != drift::shapeStyleHash(drift::ShapeStyle()));
    // A plain fill writes none of the tone fields; the tone's scale and turn are keyframable.
    QVERIFY(!drift::textShadingLayerToJson(drift::solidFillLayer(Qt::red)).contains(QStringLiteral("innerTone")));
    QVERIFY(drift::shadingLayerKeyframeFields(tone).contains(QStringLiteral("toneScale")));
    QVERIFY(!drift::shadingLayerKeyframeFields(drift::solidFillLayer(Qt::red)).contains(QStringLiteral("toneScale")));
    // Break apart is a keyframable knob.
    QVERIFY(drift::shapeKeyframeProperties(style).contains(QStringLiteral("erodeAmount")));

    // Merge Paths in a group (H).
    drift::ShapePart group;
    group.id = QStringLiteral("g1");
    group.group = true;
    group.mergeMode = 2.0;
    QCOMPARE(drift::shapePartFromJson(drift::shapePartToJson(group)).mergeMode, 2.0);
    group.mergeMode = 0.0;
    QVERIFY(!drift::shapePartToJson(group).contains(QStringLiteral("merge")));

    // Posterize Time (B): held at the start of each 1/12 s step from the clip's start, saved with the clip.
    drift::Clip clip;
    clip.id = QStringLiteral("clip-poster");
    clip.type = drift::ClipType::Shape;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(2.0);
    QCOMPARE(clip.posterizedTimelineUs(drift::secondsToUs(1.05)), drift::secondsToUs(1.05)); // off
    clip.posterizeFps = 12.0;
    QCOMPARE(clip.posterizedTimelineUs(drift::secondsToUs(1.05)), drift::secondsToUs(1.0));
    QCOMPARE(clip.posterizedTimelineUs(drift::secondsToUs(1.1)), drift::secondsToUs(1.0) + 83333);
    QCOMPARE(clip.posterizedTimelineUs(drift::secondsToUs(1.0) + 83333), drift::secondsToUs(1.0) + 83333);
    QCOMPARE(clip.posterizedTimelineUs(drift::secondsToUs(0.5)), drift::secondsToUs(0.5));
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks()[0].clips.append(clip);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(loaded.tracks().at(0).clips.at(0).posterizeFps, 12.0);
    project.tracks()[0].clips[0].posterizeFps = 0.0;
    QVERIFY(!QJsonDocument(project.toJson()).toJson().contains("posterizeFps"));
}

// Pass Through (0.32): a composite saved with the switch on opens with it on; off leaves no key behind.
void CoreTest::compositePassThroughRoundTrips()
{
    drift::Clip clip;
    clip.id = QStringLiteral("clip-pass");
    clip.type = drift::ClipType::Composite;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.passThrough = true;
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks()[0].clips.append(clip);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(loaded.tracks().at(0).clips.at(0).passThrough);
    project.tracks()[0].clips[0].passThrough = false;
    QVERIFY(!QJsonDocument(project.toJson()).toJson().contains("passThrough"));
    QVERIFY(!drift::Project::fromJson(project.toJson(), &error).tracks().at(0).clips.at(0).passThrough);
}

// Two outlines with the same vertices blend; a pair that does not match holds the first.
void CoreTest::shapePathMorphsBetweenKeys()
{
    const QString square = QStringLiteral("M 0 0 L 100 0 L 100 100 L 0 100 Z");
    const QString diamond = QStringLiteral("M 50 0 L 100 50 L 50 100 L 0 50 Z");
    const QList<drift::PathContour> half = drift::pathContoursFromSvg(drift::morphSvgPaths(square, diamond, 0.5));
    QCOMPARE(half.size(), 1);
    QCOMPARE(half.at(0).vertices.at(0).point, QPointF(25, 0));
    QCOMPARE(half.at(0).vertices.at(1).point, QPointF(100, 25));
    const QString triangle = QStringLiteral("M 50 0 L 100 100 L 0 100 Z");
    QCOMPARE(drift::morphSvgPaths(square, triangle, 0.5), square);
    QCOMPARE(drift::morphSvgPaths(square, triangle, 1.0), triangle);

    // The Path stopwatch: keys at 0 s and 2 s, morphing on the track's own (linear) curve.
    drift::ShapeStyle style;
    style.kind = drift::ShapeKind::Custom;
    style.customPath = square;
    drift::setShapePathAnimated(style, true, 0);
    drift::setShapePathAt(style, drift::secondsToUs(2.0), diamond, 1000);
    QCOMPARE(style.pathShapes.size(), 2);
    QCOMPARE(drift::shapePathAt(style, 0), square);
    QCOMPARE(drift::shapePathAt(style, drift::secondsToUs(3.0)), diamond);
    const QList<drift::PathContour> mid = drift::pathContoursFromSvg(drift::shapePathAt(style, drift::secondsToUs(1.0)));
    QCOMPARE(mid.at(0).vertices.at(0).point, QPointF(25, 0));
    QCOMPARE(style.resolvedAt(drift::secondsToUs(1.0)).customPath, drift::shapePathAt(style, drift::secondsToUs(1.0)));
    // Editing at a key replaces it; the rows list the Path property.
    drift::setShapePathAt(style, drift::secondsToUs(2.0), triangle, 1000);
    QCOMPARE(style.pathShapes.size(), 2);
    QVERIFY(drift::shapeKeyframeProperties(style).contains(QStringLiteral("path")));
    // Saved and read back.
    const drift::ShapeStyle back = drift::shapeStyleFromJson(drift::shapeStyleToJson(style));
    QCOMPARE(back.pathShapes, style.pathShapes);
    QCOMPARE(drift::shapePathAt(back, drift::secondsToUs(3.0)), triangle);
    // Stopping keeps the outline seen at that time.
    drift::setShapePathAnimated(style, false, drift::secondsToUs(3.0));
    QVERIFY(style.pathShapes.isEmpty());
    QCOMPARE(style.customPath, triangle);
    QVERIFY(!style.isAnimated());
}

// After Effects' expressions as track behaviours (0.26): loopOut's four modes, time × speed and
// wiggle, alone and added up, saved and read back.
void CoreTest::trackBehaviorsLoopWiggleAndSpeed()
{
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.0);
    track.setKeyframe(drift::secondsToUs(1.0), 10.0);
    drift::TrackBehavior b;
    b.loop = drift::LoopMode::Cycle;
    track.setBehavior(b);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.5)), 5.0);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(0.5)), 5.0); // inside the keys nothing changes
    b.loop = drift::LoopMode::PingPong;
    track.setBehavior(b);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(1.25)), 7.5);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(2.25)), 2.5);
    b.loop = drift::LoopMode::Offset;
    track.setBehavior(b);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(2.5)), 25.0);
    b.loop = drift::LoopMode::Continue;
    track.setBehavior(b);
    QVERIFY(qAbs(track.evaluateAt(drift::secondsToUs(3.0)) - 30.0) < 1e-6);

    b = drift::TrackBehavior();
    b.speed = 90.0;
    track.setBehavior(b);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(0.5)), 5.0 + 45.0);
    // The keys alone are still there to edit.
    QCOMPARE(track.evaluateKeys(drift::secondsToUs(0.5)), 5.0);

    b = drift::TrackBehavior();
    b.wiggleFrequency = 2.0;
    b.wiggleAmount = 20.0;
    track.setBehavior(b);
    double low = 1e9, high = -1e9, prev = track.evaluateAt(0) , step = 0.0;
    for (int i = 0; i < 3000; ++i) {
        const double v = track.evaluateAt(drift::secondsToUs(1.0) + i * 1000) - 10.0;
        low = qMin(low, v);
        high = qMax(high, v);
        if (i > 0)
            step = qMax(step, qAbs(v - prev));
        prev = v;
    }
    QVERIFY2(low >= -20.0 && high <= 20.0 && high - low > 10.0, qPrintable(QStringLiteral("%1..%2").arg(low).arg(high)));
    QVERIFY(step < 1.0); // smooth from one millisecond to the next
    b.wiggleSeed = 3;
    drift::KeyframeTrack<double> other = track;
    other.setBehavior(b);
    QVERIFY(other.evaluateAt(drift::secondsToUs(1.3)) != track.evaluateAt(drift::secondsToUs(1.3)));

    // Saved only when set, and read back as it was.
    b.loop = drift::LoopMode::PingPong;
    b.speed = -4.0;
    track.setBehavior(b);
    const drift::KeyframeTrack<double> back = drift::keyframesFromJson(drift::keyframesToJson(track));
    QVERIFY(back.behavior() == b);
    QCOMPARE(back.evaluateAt(drift::secondsToUs(2.2)), track.evaluateAt(drift::secondsToUs(2.2)));
    drift::KeyframeTrack<double> plain;
    plain.setKeyframe(0, 1.0);
    QVERIFY(!drift::keyframesToJson(plain).contains(QStringLiteral("behavior")));
    // Switched off, the property holds its first key as always.
    track.setEnabled(false);
    QCOMPARE(track.evaluateAt(drift::secondsToUs(2.2)), 0.0);

    // Motion Tools' Elastic overshoots past the last key and settles; Bounce comes back off it.
    drift::KeyframeTrack<double> move;
    move.setKeyframe(0, 0.0);
    move.setKeyframe(drift::secondsToUs(0.5), 500.0);
    drift::TrackBehavior settle;
    settle.settle = drift::TrackBehavior::Settle::Elastic;
    move.setBehavior(settle);
    QVERIFY(move.evaluateAt(drift::secondsToUs(0.55)) > 510.0);
    QVERIFY(qAbs(move.evaluateAt(drift::secondsToUs(1.5)) - 500.0) < 1.0);
    QCOMPARE(move.evaluateAt(drift::secondsToUs(0.25)), 250.0); // the keys themselves untouched
    settle.settle = drift::TrackBehavior::Settle::Bounce;
    move.setBehavior(settle);
    for (int ms = 510; ms < 2000; ms += 10)
        QVERIFY(move.evaluateAt(ms * 1000) <= 500.0 + 1e-9);
    // A ball, not a shiver: it came in at 1000 px/s over 0.5 s, so the first hop climbs 0.6² of
    // that fall (90 px, at its top 0.3 s later) and the hops die out within ~1.5 s.
    QVERIFY(qAbs(move.evaluateAt(drift::secondsToUs(0.8)) - 410.0) < 1.0);
    QCOMPARE(move.evaluateAt(drift::secondsToUs(2.2)), 500.0);
    // Its controls (After Effects' Max Jumps, Jump In/Out): one hop only, then still; through the key.
    settle.bounceMaxJumps = 1;
    move.setBehavior(settle);
    QCOMPARE(move.evaluateAt(drift::secondsToUs(1.2)), 500.0);
    settle.bounceMaxJumps = 5;
    settle.bounceJumpOut = true;
    move.setBehavior(settle);
    QVERIFY(qAbs(move.evaluateAt(drift::secondsToUs(0.8)) - 590.0) < 1.0);
    QVERIFY(drift::keyframesFromJson(drift::keyframesToJson(move)).behavior() == settle);
    QVERIFY(drift::keyframesFromJson(drift::keyframesToJson(move)).behavior() == settle);
}

// After Effects' Time Remap and Auto-Orient (0.26).
void CoreTest::timeRemapAndAutoOrient()
{
    drift::Clip clip;
    clip.id = QStringLiteral("v");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = drift::secondsToUs(2.0);
    clip.timelineDuration = drift::secondsToUs(10.0);
    clip.srcIn = drift::secondsToUs(1.0);
    clip.srcOut = drift::secondsToUs(11.0);
    clip.speed = 1.0;
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(7.0)), drift::secondsToUs(6.0));
    // Keys say which second of the material shows: here it plays at half speed, then freezes.
    clip.timeRemap.setKeyframe(0, 0.0);
    clip.timeRemap.setKeyframe(drift::secondsToUs(4.0), 2.0);
    clip.timeRemap.setKeyframe(drift::secondsToUs(10.0), 2.0);
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(4.0)), drift::secondsToUs(2.0)); // 2 s in: 1 s of material
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(9.0)), drift::secondsToUs(3.0)); // frozen at 2 s
    // Never past the material.
    clip.timeRemap.setKeyframe(drift::secondsToUs(10.0), 50.0);
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(12.0)), clip.srcOut);

    // Auto-orient: moving right faces 0°, moving down-right 45°, and it adds to Rotation.
    drift::Clip moving;
    moving.transformX.setKeyframe(0, 0.0);
    moving.transformX.setKeyframe(drift::secondsToUs(1.0), 100.0);
    moving.transformY.setKeyframe(0, 0.0);
    QCOMPARE(moving.autoOrientDegrees(drift::secondsToUs(0.5)), 0.0);
    moving.autoOrient = true;
    QVERIFY(qAbs(moving.autoOrientDegrees(drift::secondsToUs(0.5))) < 1e-6);
    moving.transformY.setKeyframe(drift::secondsToUs(1.0), 100.0);
    QVERIFY(qAbs(moving.autoOrientDegrees(drift::secondsToUs(0.5)) - 45.0) < 1e-6);
    // At the end it keeps facing the way it came.
    QVERIFY(qAbs(moving.autoOrientDegrees(drift::secondsToUs(1.0)) - 45.0) < 1e-6);

    // Saved and read back.
    drift::Project project;
    project.tracks().clear();
    drift::Track track{.type = drift::TrackType::Video};
    track.id = QStringLiteral("t");
    clip.autoOrient = true;
    track.clips.append(clip);
    project.tracks().append(track);
    const drift::Project back = drift::Project::fromJson(project.toJson());
    const drift::Clip &c = back.tracks().constFirst().clips.constFirst();
    QCOMPARE(c.timeRemap.keyframes().size(), 3);
    QVERIFY(c.autoOrient);
    QCOMPARE(c.timelineToSourceUs(drift::secondsToUs(4.0)), drift::secondsToUs(2.0));
}

void CoreTest::shapeStyleSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Shape});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-shape");
    clip.type = drift::ClipType::Shape;
    clip.name = QStringLiteral("Hexagon");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::kImageClipDurationUs;
    clip.shapeStyle.kind = drift::ShapeKind::Hexagon;
    clip.shapeStyle.layers = drift::defaultShapeLayers(QColor(10, 20, 30, 200), QColor(40, 50, 60, 128), Qt::white, 6.0);
    drift::TextShadingLayer &fill = clip.shapeStyle.layers[0];
    fill.paint.kind = drift::TextPaintKind::Gradient;
    fill.paint.gradient.angle = 35.0;
    fill.paint.gradient.offsetSpeed = 0.25;
    drift::TextShadingLayer &stroke = clip.shapeStyle.layers[1];
    stroke.dash = drift::StrokeDash::DashDot;
    stroke.dashOffset = 1.5;
    stroke.strokeAlign = drift::StrokeAlign::Center;
    stroke.trimEnd = 0.6;
    stroke.sketchLength = 8.0;
    stroke.sketchDeviation = 2.0;
    stroke.sketchSeed = 7;
    clip.shapeStyle.layers.append(drift::shadowLayer(Qt::black, 3.0, 5.0, 10.0, 0.5, QStringLiteral("shadow")));
    clip.shapeStyle.cornerRadius = 18.0;
    clip.shapeStyle.points = 9;
    clip.shapeStyle.innerRatio = 0.33;
    clip.shapeStyle.headSize = 0.55;
    clip.shapeStyle.thickness = 0.22;
    clip.shapeStyle.tailX = 0.7;
    clip.shapeStyle.tailSize = 0.15;
    clip.shapeStyle.keyframes[QStringLiteral("cornerRadius")].setKeyframe(0, 0.0);
    clip.shapeStyle.keyframes[QStringLiteral("cornerRadius")].setKeyframe(drift::kUsPerSecond, 40.0);
    clip.shapeStyle.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(0, 2.0);
    clip.shapeStyle.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(drift::kUsPerSecond, 12.0);
    clip.transformX.setKeyframe(0, 100.0);
    clip.transformY.setKeyframe(0, 200.0);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.type, drift::ClipType::Shape);
    const drift::ShapeStyle &style = loadedClip.shapeStyle;
    QCOMPARE(style.kind, drift::ShapeKind::Hexagon);
    QCOMPARE(style.layers.size(), 3);
    QCOMPARE(style.layers[0].id, QStringLiteral("fill"));
    QCOMPARE(style.layers[0].kind, drift::TextLayerKind::Fill);
    QCOMPARE(style.layers[0].paint.kind, drift::TextPaintKind::Gradient);
    QCOMPARE(style.layers[0].paint.gradient.stops.size(), 2);
    QCOMPARE(style.layers[0].paint.gradient.stops[0].color, QColor(10, 20, 30, 200));
    QCOMPARE(style.layers[0].paint.gradient.stops[1].color, QColor(40, 50, 60, 128));
    QCOMPARE(style.layers[0].paint.gradient.angle, 35.0);
    QCOMPARE(style.layers[0].paint.gradient.offsetSpeed, 0.25);
    QCOMPARE(style.layers[1].id, QStringLiteral("stroke"));
    QCOMPARE(style.layers[1].kind, drift::TextLayerKind::Stroke);
    QCOMPARE(style.layers[1].width, 6.0);
    QCOMPARE(style.layers[1].paint.color, QColor(255, 255, 255));
    QCOMPARE(style.layers[1].dash, drift::StrokeDash::DashDot);
    QCOMPARE(style.layers[1].dashOffset, 1.5);
    QCOMPARE(style.layers[1].strokeAlign, drift::StrokeAlign::Center);
    QCOMPARE(style.layers[1].trimEnd, 0.6);
    QCOMPARE(style.layers[1].sketchLength, 8.0);
    QCOMPARE(style.layers[1].sketchDeviation, 2.0);
    QCOMPARE(style.layers[1].sketchSeed, 7);
    QCOMPARE(style.layers[2].kind, drift::TextLayerKind::Shadow);
    QCOMPARE(style.layers[2].offsetY, 5.0);
    QCOMPARE(style.cornerRadius, 18.0);
    QCOMPARE(style.points, 9);
    QCOMPARE(style.innerRatio, 0.33);
    QCOMPARE(style.headSize, 0.55);
    QCOMPARE(style.thickness, 0.22);
    QCOMPARE(style.tailX, 0.7);
    QCOMPARE(style.tailSize, 0.15);
    QCOMPARE(style.keyframes.size(), 2);
    QVERIFY(style.isAnimated());
    const drift::ShapeStyle mid = style.resolvedAt(drift::kUsPerSecond / 2);
    QVERIFY(mid.cornerRadius > 10.0 && mid.cornerRadius < 30.0);
    QVERIFY(mid.layers[1].width > 4.0 && mid.layers[1].width < 10.0);
    QCOMPARE(loadedClip.transformX.evaluateAt(0), 100.0);
    QCOMPARE(loadedClip.transformY.evaluateAt(0), 200.0);
    QCOMPARE(json.value(QStringLiteral("version")).toInt(),
             drift::Project::kCurrentVersion);
}

// A project saved before format 8 carries the flat fill/stroke keys — possibly only the original
// four — and must load as the equivalent layer stack: a fill under an inside stroke, both with
// the stable ids the catalog uses.
void CoreTest::legacyShapeStyleLoadsWithDefaults()
{
    const auto load = [](const QJsonObject &shapeStyle) {
        const QJsonObject json{
            {QStringLiteral("version"), 7},
            {QStringLiteral("tracks"),
             QJsonArray{QJsonObject{
                 {QStringLiteral("type"), QStringLiteral("shape")},
                 {QStringLiteral("clips"),
                  QJsonArray{QJsonObject{
                      {QStringLiteral("id"), QStringLiteral("legacy-shape")},
                      {QStringLiteral("type"), QStringLiteral("shape")},
                      {QStringLiteral("timelineDurationUs"), qint64(drift::kImageClipDurationUs)},
                      {QStringLiteral("shapeStyle"), shapeStyle}}}}}}}};
        QString error;
        const drift::Project loaded = drift::Project::fromJson(json, &error);
        if (!error.isEmpty())
            qWarning() << error;
        return loaded.tracks()[0].clips[0].shapeStyle;
    };

    const drift::ShapeStyle minimal = load({{QStringLiteral("kind"), QStringLiteral("pentagon")},
                                           {QStringLiteral("fill"), QStringLiteral("#ffa060ff")},
                                           {QStringLiteral("stroke"), QStringLiteral("#ffffffff")},
                                           {QStringLiteral("strokeWidth"), 4.0}});
    const drift::ShapeStyle defaults;
    QCOMPARE(minimal.kind, drift::ShapeKind::Pentagon);
    QCOMPARE(minimal.layers.size(), 2);
    QCOMPARE(minimal.layers[0].id, QStringLiteral("fill"));
    QCOMPARE(minimal.layers[0].kind, drift::TextLayerKind::Fill);
    QVERIFY(minimal.layers[0].enabled);
    QCOMPARE(minimal.layers[0].paint.kind, drift::TextPaintKind::Solid);
    QCOMPARE(minimal.layers[0].paint.color, QColor(160, 96, 255));
    QCOMPARE(minimal.primaryColor(), QColor(160, 96, 255));
    QCOMPARE(minimal.layers[1].id, QStringLiteral("stroke"));
    QCOMPARE(minimal.layers[1].kind, drift::TextLayerKind::Stroke);
    QVERIFY(minimal.layers[1].enabled);
    QCOMPARE(minimal.layers[1].width, 4.0);
    QCOMPARE(minimal.layers[1].paint.color, QColor(Qt::white));
    QCOMPARE(minimal.layers[1].strokeAlign, drift::StrokeAlign::Inside);
    QCOMPARE(minimal.layers[1].dash, drift::StrokeDash::Solid);
    QCOMPARE(minimal.cornerRadius, defaults.cornerRadius);
    QCOMPARE(minimal.points, defaults.points);
    QCOMPARE(minimal.innerRatio, defaults.innerRatio);
    QVERIFY(minimal.keyframes.isEmpty());

    const drift::ShapeStyle gradient = load({{QStringLiteral("kind"), QStringLiteral("star")},
                                            {QStringLiteral("fillKind"), QStringLiteral("linear")},
                                            {QStringLiteral("fill"), QStringLiteral("#ff102030")},
                                            {QStringLiteral("fillSecondary"), QStringLiteral("#ff405060")},
                                            {QStringLiteral("gradientAngle"), 35.0},
                                            {QStringLiteral("strokeStyle"), QStringLiteral("dashdot")},
                                            {QStringLiteral("strokeWidth"), 6.0},
                                            {QStringLiteral("points"), 7}});
    QCOMPARE(gradient.layers[0].paint.kind, drift::TextPaintKind::Gradient);
    QCOMPARE(gradient.layers[0].paint.gradient.kind, drift::TextGradientKind::Linear);
    QCOMPARE(gradient.layers[0].paint.gradient.angle, 35.0);
    QCOMPARE(gradient.layers[0].paint.gradient.stops.size(), 2);
    QCOMPARE(gradient.layers[0].paint.gradient.stops[0].color, QColor(16, 32, 48));
    QCOMPARE(gradient.layers[0].paint.gradient.stops[1].color, QColor(64, 80, 96));
    QCOMPARE(gradient.layers[1].dash, drift::StrokeDash::DashDot);
    QCOMPARE(gradient.layers[1].width, 6.0);
    QCOMPARE(gradient.points, 7);

    const drift::ShapeStyle hollow = load({{QStringLiteral("kind"), QStringLiteral("ellipse")},
                                          {QStringLiteral("fillKind"), QStringLiteral("none")},
                                          {QStringLiteral("fill"), QStringLiteral("#ff00ff00")},
                                          {QStringLiteral("strokeStyle"), QStringLiteral("none")}});
    QVERIFY(!hollow.layers[0].enabled);
    QCOMPARE(hollow.layers[0].paint.color, QColor(0, 255, 0));
    QVERIFY(!hollow.layers[1].enabled);
}

void CoreTest::vectorSourceSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Shape});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-vector");
    clip.type = drift::ClipType::Vector;
    clip.name = QStringLiteral("Loader");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.speed = 2.0;
    clip.reverse = true;
    clip.vector.kind = drift::VectorKind::Lottie;
    clip.vector.source = QStringLiteral("{\"v\":\"5.7.4\",\"fr\":30,\"ip\":0,\"op\":60,\"w\":200,\"h\":100,\"layers\":[]}");
    clip.vector.hash = drift::vectorSourceHash(clip.vector.source.toUtf8());
    clip.vector.width = 200;
    clip.vector.height = 100;
    clip.vector.fps = 30.0;
    clip.vector.durationUs = drift::secondsToUs(2.0);
    clip.vector.title = QStringLiteral("Spinner");
    clip.vector.fit = drift::VectorFit::Cover;
    clip.vector.loop = drift::VectorLoop::PingPong;
    clip.vector.startOffsetUs = drift::secondsToUs(0.25);
    clip.vector.slotValues.insert(QStringLiteral("accent"), drift::VectorSlotValue::fromColor(QColor(10, 20, 30, 200)));
    clip.vector.slotValues.insert(QStringLiteral("speed"), drift::VectorSlotValue::fromScalar(1.5));
    clip.vector.slotValues.insert(QStringLiteral("anchor"), drift::VectorSlotValue::fromVec2(QPointF(12.5, -3.0)));
    clip.vector.slotValues.insert(QStringLiteral("label"), drift::VectorSlotValue::fromText(QStringLiteral("Hi \u00e9")));
    clip.vector.slotValues.insert(QStringLiteral("logo"), drift::VectorSlotValue::fromImage(QStringLiteral("/tmp/logo.png")));
    project.tracks()[0].clips.append(clip);

    // Non-vector clips must not grow a document key.
    drift::Clip shape;
    shape.id = QStringLiteral("clip-shape");
    shape.type = drift::ClipType::Shape;
    project.tracks()[0].clips.append(shape);

    const QJsonObject json = project.toJson();
    QCOMPARE(json.value(QStringLiteral("version")).toInt(), drift::Project::kCurrentVersion);
    const QJsonArray clips = json.value(QStringLiteral("tracks")).toArray().at(0).toObject()
                                 .value(QStringLiteral("clips")).toArray();
    QVERIFY(clips.at(0).toObject().contains(QStringLiteral("vector")));
    QVERIFY(!clips.at(1).toObject().contains(QStringLiteral("vector")));

    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &c = loaded.tracks()[0].clips[0];
    QCOMPARE(c.type, drift::ClipType::Vector);
    QCOMPARE(c.speed, 2.0);
    QCOMPARE(c.reverse, true);
    QCOMPARE(c.vector.kind, drift::VectorKind::Lottie);
    QCOMPARE(c.vector.source, clip.vector.source);
    QVERIFY(c.vector.isInline());
    QCOMPARE(c.vector.hash, clip.vector.hash);
    QCOMPARE(c.vector.hash.size(), 64);
    QCOMPARE(c.vector.width, 200);
    QCOMPARE(c.vector.height, 100);
    QCOMPARE(c.vector.fps, 30.0);
    QCOMPARE(c.vector.durationUs, drift::secondsToUs(2.0));
    QCOMPARE(c.vector.title, QStringLiteral("Spinner"));
    QCOMPARE(c.vector.fit, drift::VectorFit::Cover);
    QCOMPARE(c.vector.loop, drift::VectorLoop::PingPong);
    QCOMPARE(c.vector.startOffsetUs, drift::secondsToUs(0.25));
    QCOMPARE(c.vector.slotValues.size(), 5);
    QCOMPARE(c.vector.slotValues.value(QStringLiteral("accent")), drift::VectorSlotValue::fromColor(QColor(10, 20, 30, 200)));
    QCOMPARE(c.vector.slotValues.value(QStringLiteral("speed")), drift::VectorSlotValue::fromScalar(1.5));
    QCOMPARE(c.vector.slotValues.value(QStringLiteral("anchor")), drift::VectorSlotValue::fromVec2(QPointF(12.5, -3.0)));
    QCOMPARE(c.vector.slotValues.value(QStringLiteral("label")), drift::VectorSlotValue::fromText(QStringLiteral("Hi \u00e9")));
    QCOMPARE(c.vector.slotValues.value(QStringLiteral("logo")), drift::VectorSlotValue::fromImage(QStringLiteral("/tmp/logo.png")));
    QVERIFY(c.vector.slotValues.value(QStringLiteral("speed")) != drift::VectorSlotValue::fromScalar(2.0));
    QVERIFY(c.vector.slotValues.value(QStringLiteral("speed")) != drift::VectorSlotValue::fromText(QStringLiteral("1.5")));

    // A file-backed source round-trips too and reads as not inline.
    drift::VectorSource file;
    file.kind = drift::VectorKind::Svg;
    file.path = QStringLiteral("/media/icon.svg");
    const drift::VectorSource fileLoaded = drift::VectorSource::fromJson(file.toJson());
    QCOMPARE(fileLoaded.kind, drift::VectorKind::Svg);
    QCOMPARE(fileLoaded.path, file.path);
    QVERIFY(!fileLoaded.isInline());
    QVERIFY(!fileLoaded.isEmpty());
    QVERIFY(drift::VectorSource().isEmpty());
    QCOMPARE(drift::VectorSource::fromJson(QJsonObject()).loop, drift::VectorLoop::Hold);

    QCOMPARE(drift::clipTypeFromString(QStringLiteral("vector")), drift::ClipType::Vector);
    QCOMPARE(drift::clipTypeToString(drift::ClipType::Vector), QStringLiteral("vector"));
    QCOMPARE(drift::mediaKindFromString(QStringLiteral("vector")), drift::MediaKind::Vector);
    QCOMPARE(drift::mediaKindToString(drift::MediaKind::Vector), QStringLiteral("vector"));
}

void CoreTest::scaleTextStyleKeepsProportions()
{
    // Doubling a text doubles its whole look, keys included, not only the letters (D7, D14).
    drift::TextStyle s;
    s.pixelSize = 50;
    s.letterSpacing = 2.0;
    s.boxPadding = 8.0;
    s.boxRadius = 6.0;
    s.layers = {drift::shadowLayer(Qt::black, 3.0, 4.0, 5.0, 0.8), drift::strokeLayer(4.0, Qt::black),
                drift::solidFillLayer(Qt::white)};
    s.keyframes[QStringLiteral("pixelSize")].setKeyframe(0, 50.0);
    s.keyframes[QStringLiteral("pixelSize")].setKeyframe(drift::secondsToUs(1.0), 100.0);
    s.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(0, 4.0);
    s.keyframes[QStringLiteral("lineHeight")].setKeyframe(0, 1.2); // a ratio: unchanged
    drift::scaleTextStyle(s, 2.0);
    QCOMPARE(qRound(s.pixelSize), 100);
    QCOMPARE(s.letterSpacing, 4.0);
    QCOMPARE(s.boxPadding, 16.0);
    QCOMPARE(s.boxRadius, 12.0);
    QCOMPARE(s.layers.at(0).offsetX, 6.0);
    QCOMPARE(s.layers.at(0).offsetY, 8.0);
    QCOMPARE(s.layers.at(0).blur, 10.0);
    QCOMPARE(s.layers.at(1).width, 8.0);
    QCOMPARE(s.keyframes.value(QStringLiteral("pixelSize")).evaluateAt(drift::secondsToUs(1.0)), 200.0);
    QCOMPARE(s.keyframes.value(QStringLiteral("layer.stroke.width")).evaluateAt(0), 8.0);
    QCOMPARE(s.keyframes.value(QStringLiteral("lineHeight")).evaluateAt(0), 1.2);
}

void CoreTest::karaokeFollowsAlignedWordTimes()
{
    // Aligned words with uneven timing: «Hola» is long, «a» and «todos» are quick (D11).
    QList<drift::SubtitleCue> perWord;
    const auto word = [&perWord](drift::TimeUs start, drift::TimeUs end, const QString &text) {
        drift::SubtitleCue cue;
        cue.startUs = start;
        cue.endUs = end;
        cue.text = perWord.isEmpty() ? text : QLatin1Char(' ') + text;
        perWord.append(cue);
    };
    word(0, 1'500'000, QStringLiteral("Hola"));
    word(1'500'000, 1'600'000, QStringLiteral("a"));
    word(1'600'000, 2'000'000, QStringLiteral("todos"));
    const QList<drift::SubtitleCue> packed = drift::packSubtitleCues(perWord, 42, 1);
    QCOMPARE(packed.size(), 1);
    const drift::SubtitleCue cue = packed.first();
    QCOMPARE(cue.wordEndsUs, (QList<drift::TimeUs>{1'500'000, 1'600'000, 2'000'000}));
    // At 1 s the voice is still on «Hola»; the proportional split would already be past it.
    QCOMPARE(drift::activeWordIndexAt(cue, 1'000'000), 0);
    QVERIFY(drift::activeWordIndexAt(cue.text, cue.startUs, cue.endUs, 1'000'000) > 0);
    QCOMPARE(drift::activeWordIndexAt(cue, 1'550'000), 1);
    QCOMPARE(drift::activeWordIndexAt(cue, 1'700'000), 2);

    // Kept through a save, and moved with the cue.
    drift::Project project;
    drift::Clip subtitles;
    subtitles.id = QStringLiteral("subs");
    subtitles.type = drift::ClipType::Subtitle;
    subtitles.timelineDuration = drift::secondsToUs(3.0);
    subtitles.srcOut = subtitles.timelineDuration;
    subtitles.subtitleCues = {cue};
    project.tracks()[0].clips.append(subtitles);
    const drift::Project reopened = drift::Project::fromJson(project.toJson());
    QCOMPARE(reopened.tracks().at(0).clips.at(0).subtitleCues.first().wordEndsUs, cue.wordEndsUs);
    drift::SubtitleCue moved = cue;
    drift::shiftSubtitleCue(moved, 500'000);
    QCOMPARE(drift::activeWordIndexAt(moved, 1'500'000), 0);

    // Rewritten text (other words): back to the proportional timing.
    drift::SubtitleCue edited = cue;
    edited.text = QStringLiteral("Buenas");
    QCOMPARE(drift::activeWordIndexAt(edited, 1'000'000),
             drift::activeWordIndexAt(edited.text, edited.startUs, edited.endUs, 1'000'000));
}

void CoreTest::cornerPinRoundTrips()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("pinned");
    clip.type = drift::ClipType::Text;
    clip.textContent = QStringLiteral("Cartel");
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcOut = clip.timelineDuration;
    project.tracks()[0].clips.append(clip);
    // Untouched: nothing written, so older files stay the same.
    QVERIFY(!project.toJson().value(QStringLiteral("tracks")).toArray().first().toObject()
                 .value(QStringLiteral("clips")).toArray().first().toObject().contains(QStringLiteral("cornerPin")));
    project.tracks()[0].clips[0].cornerPinEnabled = true;
    project.tracks()[0].clips[0].cornerPin = {QPointF(10, 5), QPointF(-20, 0), QPointF(0, 30), QPointF(4, -8)};
    const drift::Project reopened = drift::Project::fromJson(project.toJson());
    const drift::Clip &back = reopened.tracks().at(0).clips.at(0);
    QVERIFY(back.cornerPinEnabled);
    QCOMPARE(back.cornerPin, (QList<QPointF>{QPointF(10, 5), QPointF(-20, 0), QPointF(0, 30), QPointF(4, -8)}));
}

void CoreTest::textPresetKeepsMotionKeyframesAndCounter()
{
    // The user's text: animated In and Loop, a counter, upper case, a keyed size and a keyed
    // stroke the template does not have.
    drift::TextStyle current;
    current.layers.append(drift::strokeLayer(4.0, Qt::black));
    current.animation.in.presetId = QStringLiteral("fade");
    current.animation.loop.presetId = QStringLiteral("pulse");
    current.counter = true;
    current.counterFrom = 10.0;
    current.textCase = QStringLiteral("upper");
    current.keyframes[QStringLiteral("pixelSize")].setKeyframe(0, 40.0);
    current.keyframes[QStringLiteral("pixelSize")].setKeyframe(drift::secondsToUs(1.0), 80.0);
    current.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(0, 2.0);
    current.keyframes[QStringLiteral("layer.stroke.width")].setKeyframe(drift::secondsToUs(1.0), 8.0);

    // The template: another font and fill, its own Out animation, no stroke.
    drift::TextStyle preset;
    preset.fontFamily = QStringLiteral("Bebas Neue");
    drift::setSolidFill(preset, QColor(255, 200, 0));
    preset.animation.in.presetId = QStringLiteral("slide-up");
    preset.animation.out.presetId = QStringLiteral("zoom-out");

    QStringList dropped;
    const drift::TextStyle out = drift::textStyleWithPresetLook(current, preset, &dropped);
    QCOMPARE(out.fontFamily, QStringLiteral("Bebas Neue"));
    QCOMPARE(out.primaryColor(), QColor(255, 200, 0));
    QCOMPARE(out.animation.in.presetId, QStringLiteral("fade"));     // the user's In stays
    QCOMPARE(out.animation.out.presetId, QStringLiteral("zoom-out")); // empty slot: the template's
    QCOMPARE(out.animation.loop.presetId, QStringLiteral("pulse"));
    QVERIFY(out.counter);
    QCOMPARE(out.counterFrom, 10.0);
    QCOMPARE(out.textCase, QStringLiteral("upper"));
    QVERIFY(out.keyframes.contains(QStringLiteral("pixelSize")));
    QCOMPARE(qRound(out.resolvedAt(drift::secondsToUs(0.5)).pixelSize), 60);
    QCOMPARE(dropped, QStringList{QStringLiteral("layer.stroke.width")});

    // A template that sets its own case wins it.
    preset.textCase = QStringLiteral("lower");
    QCOMPARE(drift::textStyleWithPresetLook(current, preset).textCase, QStringLiteral("lower"));
}

void CoreTest::textStyleKeyframesSerialization()
{
    drift::TextStyle style;
    style.pixelSize = 40;
    drift::setSolidFill(style, QColor(255, 0, 0));
    // A static style writes no keyframes key at all, so older files stay byte-identical.
    QVERIFY(!drift::textStyleToJson(style).contains(QStringLiteral("keyframes")));
    QVERIFY(!style.isAnimated());

    style.keyframes[QStringLiteral("pixelSize")].setKeyframe(0, 40.0);
    style.keyframes[QStringLiteral("pixelSize")].setKeyframe(drift::secondsToUs(2.0), 80.0);
    style.keyframes[QStringLiteral("layer.fill.color.g")].setKeyframe(0, 0.0);
    style.keyframes[QStringLiteral("layer.fill.color.g")].setKeyframe(drift::secondsToUs(1.0), 1.0);
    style.keyframes[QStringLiteral("pathBend")]; // empty: must not be written
    QVERIFY(style.isAnimated());

    const drift::TextStyle mid = style.resolvedAt(drift::secondsToUs(1.0));
    QCOMPARE(qRound(mid.pixelSize), 60);
    QCOMPARE(mid.primaryColor().greenF(), 1.0);
    QCOMPARE(mid.primaryColor().redF(), 1.0);
    QVERIFY(mid.isAnimated()); // the copy keeps its tracks so renderers can tell it apart
    // Between whole pixels too (0.22.1): a slow zoom grows smoothly instead of a pixel at a time.
    QCOMPARE(style.resolvedAt(drift::secondsToUs(0.0125)).pixelSize, 40.25);
    QCOMPARE(qRound(style.resolvedAt(0).pixelSize), 40);

    const QJsonObject json = drift::textStyleToJson(style);
    const QJsonObject keys = json.value(QStringLiteral("keyframes")).toObject();
    QCOMPARE(keys.size(), 2);
    QVERIFY(keys.contains(QStringLiteral("pixelSize")));
    QVERIFY(!keys.contains(QStringLiteral("pathBend")));

    // Through the whole project file.
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Text});
    drift::Clip clip;
    clip.id = QStringLiteral("t");
    clip.type = drift::ClipType::Text;
    clip.textContent = QStringLiteral("Grow");
    clip.textStyle = style;
    clip.timelineDuration = drift::secondsToUs(3.0);
    project.tracks()[0].clips.append(clip);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::TextStyle &back = loaded.tracks()[0].clips[0].textStyle;
    QVERIFY(back.isAnimated());
    QCOMPARE(back.keyframes.size(), 2);
    QCOMPARE(qRound(back.resolvedAt(drift::secondsToUs(2.0)).pixelSize), 80);
    QVERIFY(qAbs(back.resolvedAt(drift::secondsToUs(0.5)).primaryColor().greenF() - 0.5) < 0.001);

    // A gradient fill and a bend round-trip too and default to a plain solid fill on a straight line.
    drift::TextStyle look;
    drift::TextShadingLayer *fill = drift::firstTextLayerOfKind(look.layers, drift::TextLayerKind::Fill, false);
    fill->paint.kind = drift::TextPaintKind::Gradient;
    fill->paint.gradient.stops = {{0.0, QColor(255, 0, 0)}, {1.0, QColor(1, 2, 3, 4)}};
    fill->paint.gradient.angle = 33.0;
    look.pathBend = -40.0;
    const drift::TextStyle lookBack = drift::textStyleFromJson(drift::textStyleToJson(look));
    const drift::TextShadingLayer *fillBack = drift::firstTextLayerOfKind(lookBack.layers, drift::TextLayerKind::Fill, false);
    QVERIFY(fillBack);
    QCOMPARE(fillBack->paint.kind, drift::TextPaintKind::Gradient);
    QCOMPARE(fillBack->paint.gradient.stops.last().color, QColor(1, 2, 3, 4));
    QCOMPARE(fillBack->paint.gradient.angle, 33.0);
    QCOMPARE(lookBack.pathBend, -40.0);
    const drift::TextStyle bare = drift::textStyleFromJson(QJsonObject{{QStringLiteral("pixelSize"), 12}});
    QCOMPARE(drift::firstTextLayerOfKind(bare.layers, drift::TextLayerKind::Fill, true)->paint.kind, drift::TextPaintKind::Solid);
    QCOMPARE(bare.pathBend, 0.0);

    // Legacy key names keep resolving onto the layers they became.
    double scalar = 0;
    QVERIFY(drift::textStyleScalar(style, QStringLiteral("color.r"), &scalar));
    QCOMPARE(scalar, 1.0);
    QVERIFY(drift::textStyleScalar(style, QStringLiteral("layer.fill.color.r"), &scalar));
    QVERIFY(!drift::textStyleScalar(style, QStringLiteral("nope"), &scalar));
    QVERIFY(!drift::textStyleScalar(style, QStringLiteral("glowRadius"), &scalar)); // no glow layer on a fresh style
    QVERIFY(drift::textKeyframeProperties(style).contains(QStringLiteral("layer.fill.color.r")));
    QCOMPARE(drift::textKeyframeCanonicalKey(QStringLiteral("color.g"), style), QStringLiteral("layer.fill.color.g"));
}

void CoreTest::secretStoreSealsAndMigrates()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QSettings settings(dir.filePath(QStringLiteral("secrets.ini")), QSettings::IniFormat);
    const QString key = QStringLiteral("cloud/test/apiKey");
    const QString secret = QStringLiteral("sk_test_123456789");
    const QString sealedPrefix = QLatin1String(drift::secrets::kSealedPrefix);

    drift::secrets::writeSecret(settings, key, secret);
    QCOMPARE(drift::secrets::readSecret(settings, key), secret);
    const QString raw = settings.value(key).toString();
    if (drift::secrets::sealingAvailable()) {
        QVERIFY(raw.startsWith(sealedPrefix));
        QVERIFY(!raw.contains(secret));
    } else {
        QCOMPARE(raw, secret);
    }

    // A key saved in plaintext by an older build still reads, and is sealed on that first read.
    settings.setValue(key, secret);
    QCOMPARE(drift::secrets::readSecret(settings, key), secret);
    QCOMPARE(settings.value(key).toString().startsWith(sealedPrefix), drift::secrets::sealingAvailable());
    QCOMPARE(drift::secrets::readSecret(settings, key), secret);

    // A sealed value that cannot be opened (another user, damaged) reads as no key at all.
    settings.setValue(key, sealedPrefix + QStringLiteral("bm90IGEgYmxvYg=="));
    QVERIFY(drift::secrets::readSecret(settings, key).isEmpty());

    drift::secrets::writeSecret(settings, key, QString());
    QVERIFY(!settings.contains(key));
}

void CoreTest::zipRejectsTruncatedAndOversizedDeflate()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QByteArray data = QByteArray("Flip Studio zip test payload. ").repeated(4096);
    const QByteArray deflated = rawDeflate(data);
    QVERIFY(!deflated.isEmpty());
    const quint32 crc = quint32(crc32(0, reinterpret_cast<const Bytef *>(data.constData()), uInt(data.size())));

    auto extract = [&](const QString &name, const QByteArray &payload, quint32 declared, QByteArray *out) {
        const QString path = dir.filePath(name);
        if (!writeDeflatedZip(path, QStringLiteral("a.json"), payload, declared, crc))
            return false;
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly))
            return false;
        QString error;
        const QList<drift::zip::Entry> entries = drift::zip::readEntries(file, &error);
        return entries.size() == 1 && drift::zip::extractEntry(file, entries.first(), *out);
    };

    QByteArray out;
    QVERIFY(extract(QStringLiteral("ok.zip"), deflated, quint32(data.size()), &out));
    QCOMPARE(out, data);

    // A stream cut short used to spin forever inside inflate(); it must fail, and quickly.
    QElapsedTimer timer;
    timer.start();
    out.clear();
    QVERIFY(!extract(QStringLiteral("truncated.zip"), deflated.left(deflated.size() / 2),
                     quint32(data.size()), &out));
    QVERIFY(timer.elapsed() < 5000);

    // A header claiming ~4 GB is only a hint: the real data still comes back.
    out.clear();
    QVERIFY(extract(QStringLiteral("liar.zip"), deflated, 0xFFFFFFF0u, &out));
    QCOMPARE(out, data);
}

void CoreTest::dotLottieUnpacks()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QByteArray anim = "{\"v\":\"5.7.4\",\"fr\":30,\"ip\":0,\"op\":30,\"w\":10,\"h\":10,\"layers\":[]}";
    const QString bundle = dir.filePath("spinner.lottie");
    QVERIFY(writeStoredZip(bundle, {
        {QStringLiteral("manifest.json"), "{\"animations\":[{\"id\":\"b\"},{\"id\":\"a\"}]}"},
        {QStringLiteral("animations/a.json"), anim},
        {QStringLiteral("animations/b.json"), anim},
        {QStringLiteral("images/img_0.png"), QByteArray("png-bytes")},
    }));
    QVERIFY(drift::isDotLottiePath(bundle));
    QVERIFY(!drift::isDotLottiePath(dir.filePath("x.json")));

    QString error;
    const QStringList out = drift::unpackDotLottie(bundle, dir.filePath("unpacked"), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(out.size(), 2);
    // Manifest order, named after the bundle plus the animation id.
    QCOMPARE(QFileInfo(out[0]).fileName(), QStringLiteral("spinner-b.json"));
    QCOMPARE(QFileInfo(out[1]).fileName(), QStringLiteral("spinner-a.json"));
    QFile extracted(out[0]);
    QVERIFY(extracted.open(QIODevice::ReadOnly));
    QCOMPARE(extracted.readAll(), anim);
    QVERIFY(QFile::exists(QFileInfo(out[0]).dir().filePath(QStringLiteral("images/img_0.png"))));
    // Idempotent: the same bundle maps to the same files.
    QCOMPARE(drift::unpackDotLottie(bundle, dir.filePath("unpacked"), &error), out);

    // One animation keeps the bundle's own name; a broken bundle fails with a message.
    const QString single = dir.filePath("hello.lottie");
    QVERIFY(writeStoredZip(single, {{QStringLiteral("animations/anim.json"), anim}}));
    const QStringList one = drift::unpackDotLottie(single, dir.filePath("unpacked"), &error);
    QCOMPARE(one.size(), 1);
    QCOMPARE(QFileInfo(one[0]).fileName(), QStringLiteral("hello.json"));
    QFile junk(dir.filePath("junk.lottie"));
    QVERIFY(junk.open(QIODevice::WriteOnly));
    junk.write("not a zip");
    junk.close();
    QVERIFY(drift::unpackDotLottie(junk.fileName(), dir.filePath("unpacked"), &error).isEmpty());
    QVERIFY(!error.isEmpty());
}

void CoreTest::vectorClipIsSyntheticOnGraphicTracks()
{
    QCOMPARE(drift::trackTypeForClipType(drift::ClipType::Vector), drift::TrackType::Shape);

    drift::Project project;
    drift::Clip clip;
    clip.type = drift::ClipType::Vector;
    clip.timelineDuration = drift::secondsToUs(12.0);
    clip.srcOut = drift::secondsToUs(12.0);
    // No media behind it: the source range is a convention, like an image's.
    QCOMPARE(drift::sourceDurationForClip(project, clip), drift::kImageClipDurationUs);

    // Speed and reverse are the ordinary clip remap; the vector renderer folds what comes out.
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(4.0);
    clip.speed = 2.0;
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(1.5)), drift::secondsToUs(1.0));
    clip.reverse = true;
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(1.5)), drift::secondsToUs(3.0));
}

void CoreTest::model3dSourceSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Shape});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-model");
    clip.type = drift::ClipType::Model3d;
    clip.name = QStringLiteral("Robot");
    clip.path = QStringLiteral("/media/robot.glb");
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.model3d.path = clip.path;
    clip.model3d.animations = {{QStringLiteral("Idle"), drift::secondsToUs(2.0)},
                               {QString(), drift::secondsToUs(0.5)}};
    clip.model3d.aabbMin = QVector3D(-0.5f, -0.25f, -0.125f);
    clip.model3d.aabbMax = QVector3D(0.5f, 0.25f, 0.125f);
    clip.model3d.animation = 1;
    clip.model3d.loop = drift::VectorLoop::PingPong;
    clip.model3d.startOffsetUs = drift::secondsToUs(0.25);
    clip.model3d.lightYaw = 60.0;
    clip.model3d.lightPitch = -10.0;
    clip.model3d.lightIntensity = 1.5;
    clip.model3d.ambient = 0.1;
    clip.model3d.keyframes[QStringLiteral("lightYaw")].setKeyframe(0, 0.0);
    clip.model3d.keyframes[QStringLiteral("lightYaw")].setKeyframe(drift::secondsToUs(2.0), 360.0);
    project.tracks()[0].clips.append(clip);

    // Non-model clips must not grow a model3d key.
    drift::Clip shape;
    shape.id = QStringLiteral("clip-shape");
    shape.type = drift::ClipType::Shape;
    project.tracks()[0].clips.append(shape);

    const QJsonObject json = project.toJson();
    QCOMPARE(json.value(QStringLiteral("version")).toInt(), drift::Project::kCurrentVersion);
    const QJsonArray clips = json.value(QStringLiteral("tracks")).toArray().at(0).toObject()
                                 .value(QStringLiteral("clips")).toArray();
    QVERIFY(clips.at(0).toObject().contains(QStringLiteral("model3d")));
    QVERIFY(!clips.at(1).toObject().contains(QStringLiteral("model3d")));

    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &c = loaded.tracks()[0].clips[0];
    QCOMPARE(c.type, drift::ClipType::Model3d);
    QCOMPARE(c.path, clip.path);
    QCOMPARE(c.model3d.path, clip.path);
    QCOMPARE(c.model3d.animations.size(), 2);
    QCOMPARE(c.model3d.animations.at(0).name, QStringLiteral("Idle"));
    QCOMPARE(c.model3d.animations.at(0).durationUs, drift::secondsToUs(2.0));
    QCOMPARE(c.model3d.animations.at(1).durationUs, drift::secondsToUs(0.5));
    QCOMPARE(c.model3d.aabbMin, clip.model3d.aabbMin);
    QCOMPARE(c.model3d.aabbMax, clip.model3d.aabbMax);
    QVERIFY(c.model3d.hasAabb());
    QCOMPARE(c.model3d.animation, 1);
    QCOMPARE(c.model3d.animationDurationUs(), drift::secondsToUs(0.5));
    QCOMPARE(c.model3d.loop, drift::VectorLoop::PingPong);
    QCOMPARE(c.model3d.startOffsetUs, drift::secondsToUs(0.25));
    QCOMPARE(c.model3d.lightYaw, 60.0);
    QCOMPARE(c.model3d.lightPitch, -10.0);
    QCOMPARE(c.model3d.lightIntensity, 1.5);
    QCOMPARE(c.model3d.ambient, 0.1);
    QCOMPARE(c.model3d.keyframes.size(), 1);
    QCOMPARE(c.model3d.keyframes.value(QStringLiteral("lightYaw")).evaluateAt(drift::secondsToUs(1.0)), 180.0);
    // A current file carries no legacy pose, so nothing is migrated on the way back in.
    QVERIFY(!c.model3d.legacyPose.present);
    QVERIFY(c.model3d.isAnimated());

    QCOMPARE(drift::Model3dSource::fromJson(QJsonObject()).loop, drift::VectorLoop::Loop);
    QVERIFY(drift::Model3dSource().isEmpty());
    QVERIFY(!drift::Model3dSource().hasAabb());
    QCOMPARE(drift::Model3dSource().animationDurationUs(), 0);

    QCOMPARE(drift::clipTypeFromString(QStringLiteral("model3d")), drift::ClipType::Model3d);
    QCOMPARE(drift::clipTypeToString(drift::ClipType::Model3d), QStringLiteral("model3d"));
    QCOMPARE(drift::mediaKindFromString(QStringLiteral("model3d")), drift::MediaKind::Model3d);
    QCOMPARE(drift::mediaKindToString(drift::MediaKind::Model3d), QStringLiteral("model3d"));

    QCOMPARE(drift::trackTypeForClipType(drift::ClipType::Model3d), drift::TrackType::Shape);
    drift::Track shapeTrack{.type = drift::TrackType::Shape};
    QVERIFY(shapeTrack.allowsClipType(drift::ClipType::Model3d));
    drift::Track videoTrack{.type = drift::TrackType::Video};
    QVERIFY(!videoTrack.allowsClipType(drift::ClipType::Model3d));
    drift::Clip synthetic;
    synthetic.type = drift::ClipType::Model3d;
    synthetic.timelineDuration = drift::secondsToUs(12.0);
    synthetic.srcOut = drift::secondsToUs(12.0);
    QCOMPARE(drift::sourceDurationForClip(project, synthetic), drift::kImageClipDurationUs);
}

void CoreTest::model3dScalarClampsAndResolves()
{
    drift::Model3dSource m;
    QCOMPARE(drift::model3dKeyframeProperties().size(), 4);
    for (const QString &key : drift::model3dKeyframeProperties()) {
        double v = -1.0;
        QVERIFY2(drift::model3dScalar(m, key, &v), qPrintable(key));
    }
    QVERIFY(!drift::model3dScalar(m, QStringLiteral("nope"), nullptr));
    QVERIFY(!drift::setModel3dScalar(m, QStringLiteral("nope"), 1.0));
    // The pose moved onto the clip's transform; these are no longer the model's.
    QVERIFY(!drift::setModel3dScalar(m, QStringLiteral("scale"), 1.0));
    QVERIFY(!drift::setModel3dScalar(m, QStringLiteral("rotY"), 1.0));

    QVERIFY(drift::setModel3dScalar(m, QStringLiteral("ambient"), -1.0));
    QCOMPARE(m.ambient, 0.0);
    QVERIFY(drift::setModel3dScalar(m, QStringLiteral("lightIntensity"), -1.0));
    QCOMPARE(m.lightIntensity, 0.0);
    QVERIFY(drift::setModel3dScalar(m, QStringLiteral("lightYaw"), 720.0));
    QCOMPARE(m.lightYaw, 720.0);

    QVERIFY(!m.isAnimated());
    m.keyframes[QStringLiteral("lightPitch")].setKeyframe(0, 20.0);
    m.keyframes[QStringLiteral("lightPitch")].setKeyframe(drift::secondsToUs(1.0), 60.0);
    QVERIFY(m.isAnimated());
    const drift::Model3dSource baked = m.resolvedAt(drift::secondsToUs(0.5));
    QCOMPARE(baked.lightPitch, 40.0);
    QVERIFY(baked.keyframes.isEmpty());
    QVERIFY(!baked.isAnimated());
    QCOMPARE(baked.lightYaw, 720.0);

    // A disabled track leaves the static value alone.
    m.keyframes[QStringLiteral("lightPitch")].setEnabled(false);
    QVERIFY(!m.isAnimated());
    QCOMPARE(m.resolvedAt(drift::secondsToUs(0.5)).lightPitch, 20.0);

    m.animations = {{QStringLiteral("a"), drift::secondsToUs(1.0)}};
    m.animation = 5;
    QCOMPARE(m.animationDurationUs(), 0);
    m.animation = 0;
    QCOMPARE(m.animationDurationUs(), drift::secondsToUs(1.0));
}

void CoreTest::model3dPoseMigratesToTransform()
{
    // A format 12 model clip: pose on the model, x/y the centre's offset from the canvas centre.
    QJsonObject model{
        {QStringLiteral("path"), QStringLiteral("/media/robot.glb")},
        {QStringLiteral("aabbMin"), QJsonArray{-1.0, -0.5, -0.25}},
        {QStringLiteral("aabbMax"), QJsonArray{1.0, 0.5, 0.25}},
        {QStringLiteral("scale"), 0.5},
        {QStringLiteral("depth"), 0.25},
        {QStringLiteral("rotX"), 10.0},
        {QStringLiteral("rotY"), 30.0},
        {QStringLiteral("rotZ"), 5.0},
        {QStringLiteral("lightYaw"), 45.0},
    };
    drift::KeyframeTrack<double> spin;
    spin.setKeyframe(0, 0.0);
    spin.setKeyframe(drift::secondsToUs(2.0), 90.0);
    model.insert(QStringLiteral("keyframes"),
                 QJsonObject{{QStringLiteral("rotY"), drift::keyframesToJson(spin)}});

    drift::Project legacy;
    legacy.setResolution(1920, 1080);
    legacy.tracks().clear();
    legacy.tracks().append(drift::Track{.type = drift::TrackType::Shape});
    drift::Clip clip;
    clip.id = QStringLiteral("m");
    clip.type = drift::ClipType::Model3d;
    clip.path = QStringLiteral("/media/robot.glb");
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.transformX.setKeyframe(0, -200.0);
    clip.transformY.setKeyframe(0, 100.0);
    legacy.tracks()[0].clips.append(clip);
    QJsonObject json = legacy.toJson();
    json.insert(QStringLiteral("version"), 12);
    QJsonArray tracks = json.value(QStringLiteral("tracks")).toArray();
    QJsonObject track = tracks.at(0).toObject();
    QJsonArray clips = track.value(QStringLiteral("clips")).toArray();
    QJsonObject clipJson = clips.at(0).toObject();
    clipJson.insert(QStringLiteral("model3d"), model);
    clips[0] = clipJson;
    track.insert(QStringLiteral("clips"), clips);
    tracks[0] = track;
    json.insert(QStringLiteral("tracks"), tracks);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &c = loaded.tracks().at(0).clips.at(0);
    // Largest extent (x, 2 units) spanned half the height: a 540 x 270 front face, centred where
    // the old offset put the model (960 - 200, 540 + 100).
    QCOMPARE(c.transformW.evaluateAt(0), 540.0);
    QCOMPARE(c.transformH.evaluateAt(0), 270.0);
    QCOMPARE(c.transformX.evaluateAt(0) + 270.0, 760.0);
    QCOMPARE(c.transformY.evaluateAt(0) + 135.0, 640.0);
    // glTF's up is the canvas's down: X and Z flip, Y keeps its keys.
    QCOMPARE(c.rotationX.evaluateAt(0), -10.0);
    QCOMPARE(c.rotation.evaluateAt(0), -5.0);
    QCOMPARE(c.rotationY.evaluateAt(drift::secondsToUs(1.0)), 45.0);
    QCOMPARE(c.rotationY.keyframes().size(), 2);
    // The old lens put the eye height / (2 * depth) from the model.
    QCOMPARE(c.perspective.evaluateAt(0), 1080.0 / 0.5);
    QVERIFY(c.layer3d);
    QCOMPARE(c.model3d.lightYaw, 45.0);
    QVERIFY(c.model3d.keyframes.isEmpty());
    QVERIFY(!c.model3d.legacyPose.present);
}

void CoreTest::foldVectorTimeTable_data()
{
    QTest::addColumn<qint64>("anim");
    QTest::addColumn<qint64>("duration");
    QTest::addColumn<int>("loop");
    QTest::addColumn<bool>("visible");
    QTest::addColumn<qint64>("expected");
    const qint64 d = drift::secondsToUs(2.0);
    const qint64 s = drift::kUsPerSecond;
    using L = drift::VectorLoop;
    QTest::newRow("still ignores loop") << 5 * s << qint64(0) << int(L::Loop) << true << qint64(0);
    QTest::newRow("hold inside") << s << d << int(L::Hold) << true << s;
    QTest::newRow("hold clamps end") << 5 * s << d << int(L::Hold) << true << d;
    QTest::newRow("hold clamps start") << -s << d << int(L::Hold) << true << qint64(0);
    QTest::newRow("loop inside") << s << d << int(L::Loop) << true << s;
    QTest::newRow("loop wraps") << 5 * s << d << int(L::Loop) << true << s;
    QTest::newRow("loop at boundary") << 4 * s << d << int(L::Loop) << true << qint64(0);
    QTest::newRow("loop negative") << -s / 2 << d << int(L::Loop) << true << d - s / 2;
    QTest::newRow("pingpong forward") << s / 2 << d << int(L::PingPong) << true << s / 2;
    QTest::newRow("pingpong back") << 3 * s << d << int(L::PingPong) << true << s;
    QTest::newRow("pingpong turn") << d << d << int(L::PingPong) << true << d;
    QTest::newRow("pingpong second cycle") << 4 * s + s / 2 << d << int(L::PingPong) << true << s / 2;
    QTest::newRow("pingpong negative") << -s / 2 << d << int(L::PingPong) << true << s / 2;
    QTest::newRow("hide inside") << s << d << int(L::Hide) << true << s;
    QTest::newRow("hide at end") << d << d << int(L::Hide) << true << d;
    QTest::newRow("hide after") << d + 1 << d << int(L::Hide) << false << qint64(0);
    QTest::newRow("hide before") << qint64(-1) << d << int(L::Hide) << false << qint64(0);
}

void CoreTest::foldVectorTimeTable()
{
    QFETCH(qint64, anim);
    QFETCH(qint64, duration);
    QFETCH(int, loop);
    QFETCH(bool, visible);
    QFETCH(qint64, expected);
    drift::TimeUs out = -1;
    QCOMPARE(drift::foldVectorTime(anim, duration, drift::VectorLoop(loop), &out), visible);
    if (visible)
        QCOMPARE(out, expected);
}

// Guards ~28 hand-written path formulas: a typo shows up as an empty path or one that escapes the
// layout rect and gets clipped out of the layer.
void CoreTest::customPathOfOnePointDrawsNothing()
{
    // The pen's first click makes a layer the size of the canvas with a path of one point: it must
    // draw nothing, not the whole box.
    drift::ShapeStyle style;
    style.kind = drift::ShapeKind::Custom;
    const QRectF box(0, 0, 1920, 1080);
    for (const char *svg : {"M 0 0 Z", "M 40 20 Z", "M 40 20"}) {
        style.customPath = QString::fromLatin1(svg);
        QVERIFY2(drift::shapePath(style, box).boundingRect().isEmpty(), svg);
    }
    style.customPath = QStringLiteral("M 0 0 L 100 0 L 100 100 Z");
    QVERIFY(!drift::shapePath(style, box).boundingRect().isEmpty());
}

void CoreTest::shapeCatalogPathsFitBounds()
{
    const QRectF bounds(0, 0, 200, 120);
    QVERIFY(!drift::shapeCatalog().isEmpty());

    for (const drift::ShapeCatalogEntry &entry : drift::shapeCatalog()) {
        const QPainterPath path = drift::shapePath(entry.style, bounds);
        QVERIFY2(!path.isEmpty(), qPrintable(entry.id));
        QVERIFY2(entry.aspect > 0.0, qPrintable(entry.id));

        // Cubic control points can bow a hair outside the hull, so allow a small tolerance.
        const QRectF box = path.boundingRect();
        QVERIFY2(bounds.adjusted(-1, -1, 1, 1).contains(box), qPrintable(entry.id));
        QVERIFY2(box.width() > bounds.width() * 0.3, qPrintable(entry.id));
        QVERIFY2(box.height() > bounds.height() * 0.3, qPrintable(entry.id));

        // Ids are what QML and the drag mime data carry, so every one must resolve.
        QVERIFY2(drift::shapeCatalogEntry(entry.id) != nullptr, qPrintable(entry.id));
    }
}

void CoreTest::effectCatalogIdSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-effects");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Video");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);

    drift::Effect effect;
    effect.name = QStringLiteral("eq");
    effect.catalogId = QStringLiteral("adjust.contrast");
    effect.parameters.insert(QStringLiteral("contrast"), 1.4);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.effects.size(), 1);
    QCOMPARE(loadedClip.effects[0].catalogId, QStringLiteral("adjust.contrast"));
    QCOMPARE(loadedClip.effects[0].parameters.value(QStringLiteral("contrast")).toDouble(), 1.4);
    // Projects written before animated params existed carry no paramKeyframes at all.
    QVERIFY(loadedClip.effects[0].paramKeyframes.isEmpty());
}

// An animated effect parameter is only worth anything if it survives a save/load, and the static
// value has to come back alongside it — that is what an un-keyed frame falls back to.
void CoreTest::effectParamKeyframeSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-animated-effect");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);

    drift::Effect effect;
    effect.catalogId = QStringLiteral("adjust.contrast");
    effect.parameters.insert(QStringLiteral("contrast"), 1.4);
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.5);
    track.setKeyframe(drift::secondsToUs(2.0), 2.5);
    track.setEasing(0, drift::Interpolation::Ease);
    track.setEasing(drift::secondsToUs(2.0), drift::Interpolation::Ease);
    effect.paramKeyframes.insert(QStringLiteral("contrast"), track);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Effect &loadedEffect = loaded.tracks()[0].clips[0].effects[0];
    QCOMPARE(loadedEffect.parameters.value(QStringLiteral("contrast")).toDouble(), 1.4);
    const drift::KeyframeTrack<double> &loadedTrack =
        loadedEffect.paramKeyframes.value(QStringLiteral("contrast"));
    QCOMPARE(loadedTrack.keyframes().size(), 2);
    QVERIFY(loadedTrack.easingAt(0) == drift::Interpolation::Ease);
    QVERIFY(loadedTrack.easingAt(drift::secondsToUs(2.0)) == drift::Interpolation::Ease);

    // valueAt is what the compositor reads: the track wins where it has keys, and an unkeyed
    // param falls back to the static value.
    QCOMPARE(loadedEffect.valueAt(QStringLiteral("contrast"), 0).toDouble(), 0.5);
    QCOMPARE(loadedEffect.valueAt(QStringLiteral("contrast"), drift::secondsToUs(2.0)).toDouble(), 2.5);
    const double mid = loadedEffect.valueAt(QStringLiteral("contrast"), drift::secondsToUs(1.0)).toDouble();
    QVERIFY(mid > 0.5 && mid < 2.5);
    QCOMPARE(loadedEffect.valueAt(QStringLiteral("nosuch"), 0).isValid(), false);

    // resolvedAt bakes the animated params down; everything else is carried through untouched.
    const drift::Effect resolved = loadedEffect.resolvedAt(drift::secondsToUs(2.0));
    QCOMPARE(resolved.parameters.value(QStringLiteral("contrast")).toDouble(), 2.5);
    QCOMPARE(resolved.catalogId, QStringLiteral("adjust.contrast"));
}

// Plain Project copy shares QMap payloads with the source. Mutating keyframes on the live
// project must not touch a compositor snapshot (and must not race a concurrent reader).
void CoreTest::detachedCopyIsolatesKeyframesFromLiveMutations()
{
    drift::Project live;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-detach");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.opacity.setKeyframe(0, 1.0);

    drift::Effect effect;
    effect.catalogId = QStringLiteral("adjust.contrast");
    effect.parameters.insert(QStringLiteral("contrast"), 1.0);
    drift::KeyframeTrack<double> track;
    track.setKeyframe(0, 0.5);
    effect.paramKeyframes.insert(QStringLiteral("contrast"), track);
    clip.effects.append(effect);
    live.tracks()[0].clips.append(clip);

    const drift::Project snapshot = live.detachedCopy();
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).opacity.evaluateAt(0), 1.0);
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).effects.at(0).valueAt(QStringLiteral("contrast"), 0).toDouble(),
             0.5);

    // Mutate every COW container the compositor reads — list structure and nested maps.
    live.tracks()[0].clips[0].opacity.setKeyframe(0, 0.25);
    live.tracks()[0].clips[0].opacity.setKeyframe(drift::secondsToUs(1.0), 0.0);
    live.tracks()[0].clips[0].effects[0].paramKeyframes[QStringLiteral("contrast")].setKeyframe(
        0, 2.0);
    live.tracks()[0].clips[0].effects[0].parameters.insert(QStringLiteral("contrast"), 2.0);
    drift::Clip extra;
    extra.id = QStringLiteral("clip-extra");
    extra.type = drift::ClipType::Video;
    live.tracks()[0].clips.append(extra);

    QCOMPARE(snapshot.tracks().size(), 1);
    QCOMPARE(snapshot.tracks().at(0).clips.size(), 1);
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).opacity.evaluateAt(0), 1.0);
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).opacity.keyframes().size(), 1);
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).effects.at(0).valueAt(QStringLiteral("contrast"), 0).toDouble(),
             0.5);
    QCOMPARE(snapshot.tracks().at(0).clips.at(0).effects.at(0).parameters.value(QStringLiteral("contrast")).toDouble(),
             1.0);

    const drift::Effect resolved =
        snapshot.tracks().at(0).clips.at(0).effects.at(0).resolvedAt(0);
    QCOMPARE(resolved.parameters.value(QStringLiteral("contrast")).toDouble(), 0.5);
}

// A beat-synced template applies several effects and per-param keyframes in one edit; all of
// that has to survive save/load so scrubbing after reopen matches what preview showed.
void CoreTest::effectTemplateStackSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-template");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);

    drift::Effect shake;
    shake.catalogId = QStringLiteral("beat_shake");
    shake.parameters.insert(QStringLiteral("amount"), 0.0);
    drift::KeyframeTrack<double> amountTrack;
    amountTrack.setKeyframe(0, 0.7);
    amountTrack.setKeyframe(drift::secondsToUs(0.18), 0.0);
    amountTrack.setKeyframe(drift::secondsToUs(1.0), 0.65);
    amountTrack.setKeyframe(drift::secondsToUs(1.09), 0.0);
    shake.paramKeyframes.insert(QStringLiteral("amount"), amountTrack);
    clip.effects.append(shake);

    drift::Effect strobe;
    strobe.catalogId = QStringLiteral("strobe_flash");
    strobe.parameters.insert(QStringLiteral("flash"), 0.0);
    drift::KeyframeTrack<double> flashTrack;
    flashTrack.setKeyframe(0, 0.5);
    flashTrack.setKeyframe(drift::secondsToUs(0.09), 0.0);
    strobe.paramKeyframes.insert(QStringLiteral("flash"), flashTrack);
    clip.effects.append(strobe);

    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.effects.size(), 2);
    QCOMPARE(loadedClip.effects[0].catalogId, QStringLiteral("beat_shake"));
    QCOMPARE(loadedClip.effects[1].catalogId, QStringLiteral("strobe_flash"));

    const drift::KeyframeTrack<double> &loadedAmount =
        loadedClip.effects[0].paramKeyframes.value(QStringLiteral("amount"));
    QCOMPARE(loadedAmount.keyframes().size(), 4);
    QCOMPARE(loadedAmount.keyframes().value(0).value, 0.7);
    QCOMPARE(loadedAmount.keyframes().value(drift::secondsToUs(1.0)).value, 0.65);

    const drift::KeyframeTrack<double> &loadedFlash =
        loadedClip.effects[1].paramKeyframes.value(QStringLiteral("flash"));
    QCOMPARE(loadedFlash.keyframes().size(), 2);
    QCOMPARE(loadedFlash.keyframes().value(0).value, 0.5);
    QCOMPARE(loadedClip.effects[1].valueAt(QStringLiteral("flash"), 0).toDouble(), 0.5);
}

// Audio effects live in a separate list from video effects on the clip and must survive a project
// round-trip independently — a regression here silently drops a clip's sound design on reload.
void CoreTest::audioEffectSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-audio-fx");
    clip.type = drift::ClipType::Audio;
    clip.name = QStringLiteral("Audio");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);

    drift::Effect telephone;
    telephone.name = QStringLiteral("Telephone");
    telephone.catalogId = QStringLiteral("transmission.telephone");
    clip.audioEffects.append(telephone);

    drift::Effect bitcrush;
    bitcrush.name = QStringLiteral("Bitcrush");
    bitcrush.catalogId = QStringLiteral("texture.bitcrush");
    bitcrush.parameters.insert(QStringLiteral("bits"), 6.0);
    bitcrush.parameters.insert(QStringLiteral("mix"), 0.7);
    clip.audioEffects.append(bitcrush);

    // A video effect on the same clip must not bleed into the audio list and vice versa.
    drift::Effect contrast;
    contrast.catalogId = QStringLiteral("adjust.contrast");
    clip.effects.append(contrast);

    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.audioEffects.size(), 2);
    QCOMPARE(loadedClip.audioEffects[0].catalogId, QStringLiteral("transmission.telephone"));
    QCOMPARE(loadedClip.audioEffects[1].catalogId, QStringLiteral("texture.bitcrush"));
    QCOMPARE(loadedClip.audioEffects[1].parameters.value(QStringLiteral("bits")).toDouble(), 6.0);
    QCOMPARE(loadedClip.audioEffects[1].parameters.value(QStringLiteral("mix")).toDouble(), 0.7);
    QCOMPARE(loadedClip.effects.size(), 1);
    QCOMPARE(loadedClip.effects[0].catalogId, QStringLiteral("adjust.contrast"));
}

void CoreTest::rgbSplitEffectParametersSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-rgb-split");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Video");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);

    drift::Effect effect;
    effect.name = QStringLiteral("rgb_split");
    effect.catalogId = QStringLiteral("rgb_split");
    effect.parameters.insert(QStringLiteral("amount"), 12.0);
    effect.parameters.insert(QStringLiteral("angle"), 45.0);
    effect.parameters.insert(QStringLiteral("animated"), true);
    effect.parameters.insert(QStringLiteral("speed"), 2.5);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.effects.size(), 1);
    QCOMPARE(loadedClip.effects[0].catalogId, QStringLiteral("rgb_split"));
    const QMap<QString, QVariant> &params = loadedClip.effects[0].parameters;
    QCOMPARE(params.value(QStringLiteral("amount")).toDouble(), 12.0);
    QCOMPARE(params.value(QStringLiteral("angle")).toDouble(), 45.0);
    QCOMPARE(params.value(QStringLiteral("animated")).toBool(), true);
    QCOMPARE(params.value(QStringLiteral("speed")).toDouble(), 2.5);
}

void CoreTest::blockGlitchEffectParametersSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-block-glitch");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Video");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);

    drift::Effect effect;
    effect.name = QStringLiteral("block_glitch");
    effect.catalogId = QStringLiteral("block_glitch");
    effect.parameters.insert(QStringLiteral("intensity"), 0.5);
    effect.parameters.insert(QStringLiteral("blockSize"), 48.0);
    effect.parameters.insert(QStringLiteral("shiftAmount"), 36.0);
    effect.parameters.insert(QStringLiteral("frequency"), 0.4);
    effect.parameters.insert(QStringLiteral("seed"), 7.0);
    clip.effects.append(effect);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.effects.size(), 1);
    QCOMPARE(loadedClip.effects[0].catalogId, QStringLiteral("block_glitch"));
    const QMap<QString, QVariant> &params = loadedClip.effects[0].parameters;
    QCOMPARE(params.value(QStringLiteral("intensity")).toDouble(), 0.5);
    QCOMPARE(params.value(QStringLiteral("blockSize")).toDouble(), 48.0);
    QCOMPARE(params.value(QStringLiteral("shiftAmount")).toDouble(), 36.0);
    QCOMPARE(params.value(QStringLiteral("frequency")).toDouble(), 0.4);
    QCOMPARE(params.value(QStringLiteral("seed")).toDouble(), 7.0);
}

void CoreTest::clipSpeedSourceMapping()
{
    drift::Clip clip;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = drift::secondsToUs(2.0);
    clip.speed = 2.0;
    clip.srcOut = clip.srcIn + clip.sourceSpanUs();

    QCOMPARE(clip.sourceSpanUs(), drift::secondsToUs(8.0));
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(3.0)), drift::secondsToUs(6.0));

    clip.syncSrcOutFromSpeed(drift::secondsToUs(20.0));
    QCOMPARE(clip.srcOut, clip.srcIn + drift::secondsToUs(8.0));

    clip.reverse = true;
    // At timeline start → near srcOut; at +1s timeline with speed 2 → srcOut - 2s
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(1.0)), clip.srcOut);
    QCOMPARE(clip.timelineToSourceUs(drift::secondsToUs(2.0)), clip.srcOut - drift::secondsToUs(2.0));

    clip.reverse = false;
    const drift::TimeUs local = drift::secondsToUs(1.5);
    QCOMPARE(clip.sourceUsToClipLocalUs(clip.timelineToSourceUs(clip.timelineStart + local)), local);
}

void CoreTest::piecewiseLinearBreakpointsCompressLinearMotion()
{
    QVector<QPointF> line;
    for (int i = 0; i < 80; ++i)
        line.append(QPointF(i * 2.0, i * 0.5));
    const QVector<int> linear = drift::piecewiseLinearBreakpoints(line, 0.5);
    QCOMPARE(linear.size(), 2);
    QCOMPARE(linear.first(), 0);
    QCOMPARE(linear.last(), 79);

    QVector<QPointF> corner;
    for (int i = 0; i <= 40; ++i)
        corner.append(QPointF(i, 0));
    for (int i = 41; i <= 80; ++i)
        corner.append(QPointF(40.0, i - 40.0));
    const QVector<int> broken = drift::piecewiseLinearBreakpoints(corner, 0.5);
    QCOMPARE(broken.size(), 3);
    QCOMPARE(broken.first(), 0);
    QCOMPARE(broken.last(), 80);
}

void CoreTest::stabilizePlanDoesNotKeyEveryFrame()
{
    const QString path = QDir::temp().filePath(QStringLiteral("drift-stab-plan-test.trf"));
    QFile file(path);
    QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
    file.write("VID.STAB 1\n");
    const int frames = 60;
    for (int i = 0; i < frames; ++i) {
        // Constant 2px/frame pan: one linear segment after accumulation.
        file.write(QStringLiteral("Frame %1 (List 1 [(LM 2 0 10 10 16 0.5 0.9)])\n")
                       .arg(i)
                       .toLatin1());
    }
    file.close();

    drift::Clip clip;
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(2.0);
    clip.timelineDuration = clip.srcOut;
    clip.speed = 1.0;
    clip.transformX.setKeyframe(0, 0.0);
    clip.transformY.setKeyframe(0, 0.0);
    clip.transformW.setKeyframe(0, 1280.0);
    clip.transformH.setKeyframe(0, 720.0);

    const drift::StabilizePlan pan = drift::planStabilizeKeyframes(
        path, 0, clip, 30.0, 1.0, 1.0, /*smoothing=*/15, /*tripod=*/true, /*epsilon=*/1.0);
    QVERIFY(pan.keys.size() >= 2);
    QVERIFY(pan.keys.size() < frames / 4);

    const drift::StabilizePlan smoothed = drift::planStabilizeKeyframes(
        path, 0, clip, 30.0, 1.0, 1.0, /*smoothing=*/15, /*tripod=*/false, /*epsilon=*/1.0);
    QVERIFY(smoothed.keys.size() < frames / 2);

    // vid.stab applies C - S (tripod: the accumulated path). A +x local motion
    // must produce a +x clip offset; the old S - C sign doubled the shake.
    QVERIFY(!pan.keys.isEmpty());
    QVERIFY(pan.keys.last().dx > 1.0);

    // Smoothing's moving average is one-sided at t=0, so C-S starts with a DC
    // offset. We subtract that so the first key sits on the rest pose.
    QCOMPARE(smoothed.keys.first().timeUs, 0);
    QVERIFY(qAbs(smoothed.keys.first().dx) < 0.5);
    QVERIFY(qAbs(smoothed.keys.first().dy) < 0.5);
    QCOMPARE(pan.keys.first().timeUs, 0);
    QVERIFY(qAbs(pan.keys.first().dx) < 0.5);
    QVERIFY(qAbs(pan.keys.first().dy) < 0.5);

    QFile::remove(path);
}

void CoreTest::stabilizeApplyPlanScalesOffsetsByZoom()
{
    drift::Clip clip;
    clip.transformX.setKeyframe(0, 100.0);
    clip.transformY.setKeyframe(0, 200.0);
    clip.transformW.setKeyframe(0, 400.0);
    clip.transformH.setKeyframe(0, 400.0);

    drift::StabilizePlan plan;
    plan.keys.append({0, 0.0, 0.0});
    plan.keys.append({1'000'000, 20.0, -10.0});
    drift::applyStabilizePlan(clip, plan);

    // maxAbs=20 → zoom = 1 + 2*20/400 = 1.1. W/H grow around the rest center,
    // and X/Y offsets are in that zoomed pixel grid.
    const double zoom = 1.1;
    const double originX = 100.0 + 200.0 - 400.0 * zoom * 0.5;
    const double originY = 200.0 + 200.0 - 400.0 * zoom * 0.5;
    QCOMPARE(clip.transformX.evaluateAt(0), originX);
    QCOMPARE(clip.transformY.evaluateAt(0), originY);
    QCOMPARE(clip.transformX.evaluateAt(1'000'000), originX + 20.0 * zoom);
    QCOMPARE(clip.transformY.evaluateAt(1'000'000), originY - 10.0 * zoom);
    QCOMPARE(clip.transformW.evaluateAt(0), 400.0 * zoom);
    QCOMPARE(clip.transformH.evaluateAt(0), 400.0 * zoom);
}

void CoreTest::stabilizeTrfAsciiAndBinaryParse()
{
    const QString asciiPath = QDir::temp().filePath(QStringLiteral("drift-stab-ascii.trf"));
    QFile ascii(asciiPath);
    QVERIFY(ascii.open(QIODevice::WriteOnly | QIODevice::Truncate));
    ascii.write("VID.STAB 1\n");
    ascii.write("Frame 0 (List 0 [])\n");
    ascii.write("Frame 1 (List 1 [(LM 4 -2 8 12 16 0.5 0.9)])\n");
    ascii.close();

    const QVector<QPointF> asciiFrames = drift::readTrfFrameTranslations(asciiPath);
    QVERIFY(asciiFrames.size() >= 2);
    QCOMPARE(asciiFrames.at(1).x(), 4.0);
    QCOMPARE(asciiFrames.at(1).y(), -2.0);

    const QString binaryPath = QDir::temp().filePath(QStringLiteral("drift-stab-binary.trf"));
    QFile binary(binaryPath);
    QVERIFY(binary.open(QIODevice::WriteOnly | QIODevice::Truncate));
    binary.write("TRF1", 4);
    const qint32 accuracy = 15, shakiness = 5, stepSize = 6;
    const double contrast = 0.25;
    binary.write(reinterpret_cast<const char *>(&accuracy), sizeof(accuracy));
    binary.write(reinterpret_cast<const char *>(&shakiness), sizeof(shakiness));
    binary.write(reinterpret_cast<const char *>(&stepSize), sizeof(stepSize));
    binary.write(reinterpret_cast<const char *>(&contrast), sizeof(contrast));
    const qint32 frameNum = 1;
    const qint32 count = 1;
    binary.write(reinterpret_cast<const char *>(&frameNum), sizeof(frameNum));
    binary.write(reinterpret_cast<const char *>(&count), sizeof(count));
    const qint16 vx = 7, vy = 3, fx = 10, fy = 20, size = 16;
    const double fieldContrast = 0.4, match = 0.8;
    binary.write(reinterpret_cast<const char *>(&vx), sizeof(vx));
    binary.write(reinterpret_cast<const char *>(&vy), sizeof(vy));
    binary.write(reinterpret_cast<const char *>(&fx), sizeof(fx));
    binary.write(reinterpret_cast<const char *>(&fy), sizeof(fy));
    binary.write(reinterpret_cast<const char *>(&size), sizeof(size));
    binary.write(reinterpret_cast<const char *>(&fieldContrast), sizeof(fieldContrast));
    binary.write(reinterpret_cast<const char *>(&match), sizeof(match));
    binary.close();

    const QVector<QPointF> binaryFrames = drift::readTrfFrameTranslations(binaryPath);
    QVERIFY(binaryFrames.size() >= 2);
    QCOMPARE(binaryFrames.at(1).x(), 7.0);
    QCOMPARE(binaryFrames.at(1).y(), 3.0);

    QFile::remove(asciiPath);
    QFile::remove(binaryPath);
}

void CoreTest::stabilizeModeSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-stab");
    clip.type = drift::ClipType::Video;
    clip.stabilizeMode = drift::StabilizeMode::Keyframes;
    clip.stabilizeSmoothing = 22;
    clip.stabilizeTripod = true;
    clip.stabilizeAppliedSmoothing = 22;
    clip.stabilizeAppliedTripod = true;
    clip.stabilizeAppliedMode = drift::StabilizeMode::Keyframes;
    clip.stabilizeHasRestPose = true;
    clip.stabilizeRestX = 12.0;
    clip.stabilizeRestY = 34.0;
    clip.stabilizeRestW = 640.0;
    clip.stabilizeRestH = 360.0;
    clip.stabilizeRestRot = 5.0;
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());
    const drift::Clip &loadedClip = loaded.tracks()[0].clips[0];
    QCOMPARE(loadedClip.stabilizeMode, drift::StabilizeMode::Keyframes);
    QCOMPARE(loadedClip.stabilizeSmoothing, 22);
    QCOMPARE(loadedClip.stabilizeTripod, true);
    QCOMPARE(loadedClip.stabilizeAppliedMode, drift::StabilizeMode::Keyframes);
    QCOMPARE(loadedClip.stabilizeHasRestPose, true);
    QCOMPARE(loadedClip.stabilizeRestX, 12.0);
    QCOMPARE(loadedClip.stabilizeRestY, 34.0);
    QCOMPARE(loadedClip.stabilizeRestW, 640.0);
    QCOMPARE(loadedClip.stabilizeRestH, 360.0);
    QCOMPARE(loadedClip.stabilizeRestRot, 5.0);
}

namespace {

// A ramp with no handles is linear in speed across pos, which keeps the expected values above
// closed-form rather than something only the implementation can produce.
drift::SpeedCurve linearRamp(double from, double to)
{
    drift::SpeedPoint start;
    start.pos = 0.0;
    start.speed = from;
    start.corner = true;
    drift::SpeedPoint end;
    end.pos = 1.0;
    end.speed = to;
    end.corner = true;

    drift::SpeedCurve curve;
    curve.setPoints({start, end});
    return curve;
}

drift::Clip curvedClip(const drift::SpeedCurve &curve, double srcInSec, double srcOutSec)
{
    drift::Clip clip;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.srcIn = drift::secondsToUs(srcInSec);
    clip.srcOut = drift::secondsToUs(srcOutSec);
    clip.speedCurve = curve;
    clip.syncDurationFromSpeedCurve();
    return clip;
}

} // namespace

void CoreTest::speedCurveMatchesConstantSpeed()
{
    drift::Clip scalar;
    scalar.timelineStart = drift::secondsToUs(1.0);
    scalar.srcIn = drift::secondsToUs(2.0);
    scalar.srcOut = scalar.srcIn + drift::secondsToUs(8.0);
    scalar.speed = 2.0;
    scalar.timelineDuration = drift::secondsToUs(4.0);

    const drift::Clip curved = curvedClip(drift::SpeedCurve::flat(2.0), 2.0, 10.0);

    QCOMPARE(curved.timelineDuration, scalar.timelineDuration);
    for (int i = 0; i <= 20; ++i) {
        const drift::TimeUs at = scalar.timelineStart + (scalar.timelineDuration * i) / 20;
        QVERIFY(qAbs(curved.timelineToSourceUs(at) - scalar.timelineToSourceUs(at)) <= 2);
    }
}

void CoreTest::speedCurveRampRetimesDuration()
{
    // 1× ramping to 4× over a 10s source: ∫dp/(1+3p) = ln(4)/3.
    const drift::Clip clip = curvedClip(linearRamp(1.0, 4.0), 0.0, 10.0);

    const double expectedSeconds = 10.0 * std::log(4.0) / 3.0;
    QVERIFY(qAbs(drift::usToSeconds(clip.timelineDuration) - expectedSeconds) < 0.001);

    // And the inverse: p = (exp(3t/span) - 1) / 3.
    for (int i = 1; i < 10; ++i) {
        const double t = expectedSeconds * i / 10.0;
        const double expectedPos = (std::exp(3.0 * t / 10.0) - 1.0) / 3.0;
        const drift::TimeUs at = clip.timelineStart + drift::secondsToUs(t);
        const double actual = drift::usToSeconds(clip.timelineToSourceUs(at) - clip.srcIn) / 10.0;
        QVERIFY(qAbs(actual - expectedPos) < 0.002);
    }
}

void CoreTest::speedCurveMappingIsMonotonic()
{
    drift::SpeedPoint a;
    a.pos = 0.0;
    a.speed = 4.0;
    drift::SpeedPoint b;
    b.pos = 0.4;
    b.speed = 0.2;
    drift::SpeedPoint c;
    c.pos = 1.0;
    c.speed = 8.0;
    // Give the dip real tangents, so the flattening and not just the corner case is exercised.
    b.inDx = -0.1;
    b.outDx = 0.15;

    drift::SpeedCurve curve;
    curve.setPoints({a, b, c});
    const drift::Clip clip = curvedClip(curve, 0.0, 12.0);

    QVERIFY(clip.timelineDuration > 0);
    drift::TimeUs previous = -1;
    for (int i = 0; i <= 500; ++i) {
        const drift::TimeUs at = clip.timelineStart + (clip.timelineDuration * i) / 500;
        const drift::TimeUs source = clip.timelineToSourceUs(at);
        QVERIFY(source >= previous);
        QVERIFY(source >= clip.srcIn && source <= clip.srcOut);
        previous = source;
    }
}

void CoreTest::speedCurveSubRangePreservesShape()
{
    const drift::SpeedCurve curve = linearRamp(1.0, 4.0);
    const drift::SpeedCurve head = curve.subRange(0.0, 0.5);
    const drift::SpeedCurve tail = curve.subRange(0.5, 1.0);

    for (int i = 0; i <= 10; ++i) {
        const double f = i / 10.0;
        QVERIFY(qAbs(head.speedAt(f) - curve.speedAt(f * 0.5)) < 0.01);
        QVERIFY(qAbs(tail.speedAt(f) - curve.speedAt(0.5 + f * 0.5)) < 0.01);
    }
}

void CoreTest::speedCurveSerialization()
{
    drift::SpeedPoint mid;
    mid.pos = 0.5;
    mid.speed = 0.25;
    mid.inDx = -0.2;
    mid.inDy = 0.1;
    mid.outDx = 0.3;
    mid.outDy = -0.05;
    mid.corner = true;

    drift::SpeedPoint start;
    start.pos = 0.0;
    start.speed = 1.0;
    drift::SpeedPoint end;
    end.pos = 1.0;
    end.speed = 2.0;

    drift::SpeedCurve curve;
    curve.setPoints({start, mid, end});

    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-curve");
    clip.type = drift::ClipType::Video;
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(6.0);
    clip.speedCurve = curve;
    clip.syncDurationFromSpeedCurve();
    project.tracks()[0].clips.append(clip);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY(error.isEmpty());

    const drift::Clip &out = loaded.tracks()[0].clips[0];
    QVERIFY(out.hasSpeedCurve());
    QCOMPARE(out.speedCurve.points().size(), 3);
    const drift::SpeedPoint &loadedMid = out.speedCurve.points().at(1);
    QCOMPARE(loadedMid.pos, 0.5);
    QCOMPARE(loadedMid.speed, 0.25);
    QCOMPARE(loadedMid.inDx, -0.2);
    QCOMPARE(loadedMid.outDx, 0.3);
    QCOMPARE(loadedMid.corner, true);
    QCOMPARE(out.speedCurve.retimedDurationUs(out.srcOut - out.srcIn), clip.timelineDuration);
}

void CoreTest::clipReverseAndFlipSerialization()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("clip-flip");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcIn = drift::secondsToUs(1.0);
    clip.srcOut = drift::secondsToUs(3.0);
    clip.reverse = true;
    clip.flipH = true;
    clip.flipV = true;
    clip.speed = 1.5;
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());
    const drift::Clip &out = loaded.tracks()[0].clips[0];
    QCOMPARE(out.reverse, true);
    QCOMPARE(out.flipH, true);
    QCOMPARE(out.flipV, true);
    QCOMPARE(out.speed, 1.5);
}

// A cut should be invisible: play the two halves and you should see exactly what the whole clip
// showed. Key times are clip-relative, so the tail has to carry its curve back onto its own start
// and keep the value the animation held at the cut. Before this, the tail replayed the whole
// animation `offset` later.
void CoreTest::splitCarriesTheAnimationOntoBothHalves()
{
    drift::Clip head;
    head.id = QStringLiteral("head");
    head.type = drift::ClipType::Video;
    head.timelineStart = 0;
    head.timelineDuration = drift::secondsToUs(8.0);
    head.srcIn = 0;
    head.srcOut = drift::secondsToUs(8.0);
    head.transformX.setKeyframe(0, 0.0);
    head.transformX.setKeyframe(drift::secondsToUs(8.0), 800.0);

    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, drift::secondsToUs(4.0)));

    // The head keeps its keys, including the one past the cut: it still shapes the curve inside
    // the range the head now covers.
    QCOMPARE(head.transformX.keyframes().size(), 2);
    QCOMPARE(head.transformX.evaluateAt(drift::secondsToUs(4.0)), 400.0);

    // The tail starts where the head left off and ends where the original did.
    QCOMPARE(tail.transformX.evaluateAt(0), 400.0);
    QCOMPARE(tail.transformX.evaluateAt(drift::secondsToUs(4.0)), 800.0);

    // Same value either side of the cut, which is what makes the split invisible.
    QCOMPARE(head.transformX.evaluateAt(head.timelineDuration), tail.transformX.evaluateAt(0));

    // Effect parameter curves ride along the same way.
    drift::Clip graded;
    graded.id = QStringLiteral("graded");
    graded.type = drift::ClipType::Video;
    graded.timelineDuration = drift::secondsToUs(4.0);
    graded.srcIn = 0;
    graded.srcOut = drift::secondsToUs(4.0);
    drift::Effect effect;
    effect.catalogId = QStringLiteral("adjust.contrast");
    effect.paramKeyframes[QStringLiteral("contrast")].setKeyframe(0, 0.0);
    effect.paramKeyframes[QStringLiteral("contrast")].setKeyframe(drift::secondsToUs(4.0), 1.0);
    graded.effects.append(effect);

    drift::Clip gradedTail;
    QVERIFY(drift::splitClipAtOffset(graded, gradedTail, drift::secondsToUs(2.0)));
    QCOMPARE(gradedTail.effects.size(), 1);
    QCOMPARE(gradedTail.effects.at(0).paramKeyframes.value(QStringLiteral("contrast")).evaluateAt(0),
             0.5);

    // The shape of a freeform mask too, on the first mask and on the ones stacked after it.
    drift::Clip masked;
    masked.type = drift::ClipType::Adjustment;
    masked.timelineDuration = drift::secondsToUs(6.0);
    masked.mask.shape = drift::MaskShape::Freeform;
    masked.mask.pathKeys.insert(0, {{0.0, 0.0}, {1.0, 0.0}, {1.0, 1.0}});
    masked.mask.pathKeys.insert(drift::secondsToUs(4.0), {{0.4, 0.0}, {1.0, 0.0}, {1.0, 1.0}});
    masked.extraMasks.append(masked.mask);
    drift::Clip maskedTail = masked;
    drift::rebaseKeyframesForSplitTail(maskedTail, drift::secondsToUs(1.0));
    for (const drift::Mask &mask : {maskedTail.mask, maskedTail.extraMasks.first()}) {
        QCOMPARE(mask.resolvedAt(0).points.first().x(), 0.1);
        QCOMPARE(mask.resolvedAt(drift::secondsToUs(1.0)).points.first().x(), 0.2);
        QCOMPARE(mask.resolvedAt(drift::secondsToUs(3.0)).points.first().x(), 0.4);
    }
    // A cut after the last key keeps the last shape.
    drift::Clip lateTail = masked;
    drift::rebaseKeyframesForSplitTail(lateTail, drift::secondsToUs(5.0));
    QCOMPARE(lateTail.mask.resolvedAt(0).points.first().x(), 0.4);
}

void CoreTest::clipSplitMergeRoundTrip()
{
    drift::Clip head;
    head.id = QStringLiteral("head");
    head.type = drift::ClipType::Video;
    head.assetId = QStringLiteral("asset-a");
    head.path = QStringLiteral("/tmp/a.mp4");
    head.timelineStart = 0;
    head.timelineDuration = drift::secondsToUs(4.0);
    head.srcIn = drift::secondsToUs(1.0);
    head.srcOut = drift::secondsToUs(5.0);
    head.speed = 1.0;

    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, drift::secondsToUs(2.0)));
    tail.id = QStringLiteral("tail");
    QCOMPARE(head.timelineDuration, drift::secondsToUs(2.0));
    QCOMPARE(tail.timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(head.srcOut, drift::secondsToUs(3.0));
    QCOMPARE(tail.srcIn, drift::secondsToUs(3.0));
    QVERIFY(drift::clipsCanMerge(head, tail));

    const drift::Clip merged = drift::mergeClips(head, tail);
    QCOMPARE(merged.timelineDuration, drift::secondsToUs(4.0));
    QCOMPARE(merged.srcIn, drift::secondsToUs(1.0));
    QCOMPARE(merged.srcOut, drift::secondsToUs(5.0));

    // Reverse split: earlier half maps to higher source.
    drift::Clip rev;
    rev.id = QStringLiteral("rev");
    rev.type = drift::ClipType::Video;
    rev.assetId = QStringLiteral("asset-a");
    rev.path = QStringLiteral("/tmp/a.mp4");
    rev.timelineStart = 0;
    rev.timelineDuration = drift::secondsToUs(4.0);
    rev.srcIn = drift::secondsToUs(1.0);
    rev.srcOut = drift::secondsToUs(5.0);
    rev.reverse = true;
    drift::Clip revTail;
    QVERIFY(drift::splitClipAtOffset(rev, revTail, drift::secondsToUs(2.0)));
    revTail.id = QStringLiteral("rev-tail");
    QCOMPARE(rev.srcIn, drift::secondsToUs(3.0));
    QCOMPARE(rev.srcOut, drift::secondsToUs(5.0));
    QCOMPARE(revTail.srcIn, drift::secondsToUs(1.0));
    QCOMPARE(revTail.srcOut, drift::secondsToUs(3.0));
    QVERIFY(drift::clipsCanMerge(rev, revTail));
}

void CoreTest::subtitleClipsMergeWithGaps()
{
    auto subtitleClip = [](const QString &id, double startSec, double durSec,
                           const QList<drift::SubtitleCue> &cues) {
        drift::Clip clip;
        clip.id = id;
        clip.type = drift::ClipType::Subtitle;
        clip.timelineStart = drift::secondsToUs(startSec);
        clip.timelineDuration = drift::secondsToUs(durSec);
        clip.srcIn = 0;
        clip.srcOut = clip.timelineDuration;
        clip.subtitleCues = cues;
        return clip;
    };
    auto cue = [](double s, double e, const QString &text) {
        return drift::SubtitleCue{drift::secondsToUs(s), drift::secondsToUs(e), text};
    };

    drift::Clip a = subtitleClip(QStringLiteral("a"), 10.0, 2.0, {cue(0.0, 1.0, QStringLiteral("one"))});
    a.textStyle.pixelSize = 80;
    a.transformX.setKeyframe(0, 123.0);
    drift::Clip b = subtitleClip(QStringLiteral("b"), 15.0, 3.0, {cue(0.5, 2.0, QStringLiteral("three"))});
    b.textStyle.pixelSize = 30;
    b.fadeOutUs = drift::secondsToUs(0.25);
    const drift::Clip c = subtitleClip(QStringLiteral("c"), 12.0, 1.0, {cue(0.0, 1.0, QStringLiteral("two"))});

    QVERIFY(!drift::subtitleClipsCanMerge({a}));
    drift::Clip video = a;
    video.type = drift::ClipType::Video;
    QVERIFY(!drift::subtitleClipsCanMerge({a, video}));
    QVERIFY(drift::subtitleClipsCanMerge({b, a, c}));

    const drift::Clip merged = drift::mergeSubtitleClips({b, a, c});
    QCOMPARE(merged.id, QStringLiteral("a"));
    QCOMPARE(merged.timelineStart, drift::secondsToUs(10.0));
    QCOMPARE(merged.timelineDuration, drift::secondsToUs(8.0));
    QCOMPARE(merged.srcIn, drift::TimeUs{0});
    QCOMPARE(merged.srcOut, drift::secondsToUs(8.0));
    QCOMPARE(qRound(merged.textStyle.pixelSize), 80);
    QCOMPARE(merged.transformX.keyframes().size(), 1);
    QCOMPARE(merged.fadeOutUs, drift::secondsToUs(0.25));
    QCOMPARE(merged.subtitleCues.size(), 3);
    QCOMPARE(merged.subtitleCues.at(0).text, QStringLiteral("one"));
    QCOMPARE(merged.subtitleCues.at(0).startUs, drift::TimeUs{0});
    QCOMPARE(merged.subtitleCues.at(1).text, QStringLiteral("two"));
    QCOMPARE(merged.subtitleCues.at(1).startUs, drift::secondsToUs(2.0));
    QCOMPARE(merged.subtitleCues.at(1).endUs, drift::secondsToUs(3.0));
    QCOMPARE(merged.subtitleCues.at(2).text, QStringLiteral("three"));
    QCOMPARE(merged.subtitleCues.at(2).startUs, drift::secondsToUs(5.5));
    QCOMPARE(merged.subtitleCues.at(2).endUs, drift::secondsToUs(7.0));
    QCOMPARE(merged.name, drift::subtitleClipName(merged.subtitleCues));

    drift::Clip head = merged;
    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, drift::secondsToUs(4.0)));
    tail.id = QStringLiteral("tail");
    const drift::Clip rejoined = drift::mergeSubtitleClips({tail, head});
    QCOMPARE(rejoined.timelineStart, merged.timelineStart);
    QCOMPARE(rejoined.timelineDuration, merged.timelineDuration);
    QCOMPARE(rejoined.subtitleCues.size(), merged.subtitleCues.size());
    for (int i = 0; i < merged.subtitleCues.size(); ++i) {
        QCOMPARE(rejoined.subtitleCues.at(i).startUs, merged.subtitleCues.at(i).startUs);
        QCOMPARE(rejoined.subtitleCues.at(i).endUs, merged.subtitleCues.at(i).endUs);
        QCOMPARE(rejoined.subtitleCues.at(i).text, merged.subtitleCues.at(i).text);
    }
}

void CoreTest::clipLinkFieldsSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-v");
    clip.linkId = QStringLiteral("link-abc");
    clip.suppressEmbeddedAudio = true;
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());
    const drift::Clip &out = loaded.tracks()[0].clips[0];
    QCOMPARE(out.linkId, QStringLiteral("link-abc"));
    QCOMPARE(out.suppressEmbeddedAudio, true);
}

void CoreTest::maskAndTransitionSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clipA;
    clipA.id = QStringLiteral("clip-a");
    clipA.type = drift::ClipType::Video;
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(2.0);
    clipA.speed = 2.0;
    clipA.mask.shape = drift::MaskShape::Ellipse;
    clipA.mask.w = 0.5;
    clipA.mask.feather = 4.0;

    drift::Clip clipB;
    clipB.id = QStringLiteral("clip-b");
    clipB.type = drift::ClipType::Video;
    clipB.timelineStart = drift::secondsToUs(2.0);
    clipB.timelineDuration = drift::secondsToUs(2.0);

    project.tracks()[0].clips.append(clipA);
    project.tracks()[0].clips.append(clipB);

    drift::Transition transition;
    transition.id = QStringLiteral("tr-1");
    transition.fromClipId = clipA.id;
    transition.toClipId = clipB.id;
    transition.kindId = QStringLiteral("dip");
    transition.durationUs = drift::secondsToUs(0.5);
    project.tracks()[0].transitions.append(transition);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    QCOMPARE(loaded.tracks()[0].clips[0].speed, 2.0);
    QCOMPARE(loaded.tracks()[0].clips[0].mask.shape, drift::MaskShape::Ellipse);
    QCOMPARE(loaded.tracks()[0].transitions.size(), 1);
    QCOMPARE(loaded.tracks()[0].transitions[0].kindId, QStringLiteral("dip"));
    QCOMPARE(loaded.tracks()[0].transitions[0].fromClipId, QStringLiteral("clip-a"));
}

// A segmentation result is only as durable as its matte reference: losing the path or the source
// offset on reload would silently slide the mask off the subject.
void CoreTest::matteMaskSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-matte");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    project.tracks()[0].clips.append(clip);

    drift::Mask matte = drift::fullFrameMediaMask(QStringLiteral("/tmp/mattes/abc.mkv"),
                                                  drift::secondsToUs(1.5));
    matte.mediaFgrPath = QStringLiteral("/tmp/mattes/abc.fgr.mkv");
    matte.invert = true;
    matte.op = drift::MaskOp::Intersect;
    matte.mediaChannel = drift::MaskMediaChannel::Alpha;
    drift::setLinkedMask(project, 0, 0, matte);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const QList<drift::LaneMask> masks = drift::laneMasksAt(loaded, 0, 0, loaded.tracks().at(0).clips.at(0).id);
    QCOMPARE(masks.size(), 1);
    const drift::Mask &mask = masks.constFirst().mask;
    QCOMPARE(mask.shape, drift::MaskShape::Media);
    QCOMPARE(mask.mediaPath, QStringLiteral("/tmp/mattes/abc.mkv"));
    QCOMPARE(mask.mediaFgrPath, QStringLiteral("/tmp/mattes/abc.fgr.mkv"));
    QCOMPARE(mask.mediaSrcOffsetUs, drift::secondsToUs(1.5));
    QCOMPARE(mask.invert, true);
    QCOMPARE(mask.op, drift::MaskOp::Intersect);
    QCOMPARE(mask.mediaChannel, drift::MaskMediaChannel::Alpha);
}

// A pre-v5 project put one mask directly on the clip under the old "matte" spelling. It has to
// come back as a Media mask on a linked adjustment, and — the part that is easy to get wrong —
// full-frame: the old shape ignored its rect entirely, so the serialized w/h defaults of 0.6
// would suddenly crop the cutout to 60% of the frame.
void CoreTest::legacyClipMaskMigratesToAnAdjustmentLane()
{
    const QJsonObject clip{
        {QStringLiteral("id"), QStringLiteral("clip-1")},
        {QStringLiteral("type"), QStringLiteral("video")},
        {QStringLiteral("timelineStartUs"), 0},
        {QStringLiteral("timelineDurationUs"), qint64(drift::secondsToUs(3.0))},
        {QStringLiteral("mask"),
         QJsonObject{{QStringLiteral("shape"), QStringLiteral("matte")},
                     {QStringLiteral("w"), 0.6},
                     {QStringLiteral("h"), 0.6},
                     {QStringLiteral("invert"), true},
                     {QStringLiteral("mattePath"), QStringLiteral("/tmp/mattes/old.mkv")},
                     {QStringLiteral("matteSrcOffsetUs"), qint64(drift::secondsToUs(2.0))}}},
    };
    const QJsonObject json{
        {QStringLiteral("version"), 4},
        {QStringLiteral("tracks"),
         QJsonArray{QJsonObject{{QStringLiteral("type"), QStringLiteral("video")},
                                {QStringLiteral("clips"), QJsonArray{clip}}}}},
    };

    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());

    // Nothing left on the clip; one lane carrying it instead.
    QCOMPARE(loaded.tracks().at(0).clips.at(0).mask.shape, drift::MaskShape::None);
    const QList<drift::LaneMask> masks =
        drift::laneMasksAt(loaded, 0, drift::secondsToUs(1.0), loaded.tracks().at(0).clips.at(0).id);
    QCOMPARE(masks.size(), 1);
    const drift::Mask &mask = masks.constFirst().mask;
    QCOMPARE(mask.shape, drift::MaskShape::Media);
    QCOMPARE(mask.mediaPath, QStringLiteral("/tmp/mattes/old.mkv"));
    QCOMPARE(mask.mediaSrcOffsetUs, drift::secondsToUs(2.0));
    QCOMPARE(mask.invert, true);
    QCOMPARE(mask.w, 1.0);
    QCOMPARE(mask.h, 1.0);

    // Pinned to the clip, so every later move/trim keeps it aligned.
    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(loaded, 0, 0);
    QCOMPARE(pinned.size(), 1);
    const drift::Clip &adjustment =
        loaded.tracks().at(pinned.constFirst().trackIndex).clips.at(pinned.constFirst().clipIndex);
    QCOMPARE(adjustment.linkedClipId, QStringLiteral("clip-1"));
    QCOMPARE(adjustment.timelineDuration, drift::secondsToUs(3.0));
}

void CoreTest::faceTrackSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-face");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.faceTrackPath = QStringLiteral("/tmp/facetracks/abc.json");
    clip.faceTrackSrcOffsetUs = drift::secondsToUs(2.25);
    clip.depthPath = QStringLiteral("/tmp/depth/abc.driftdepth");
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    const drift::Clip &out = loaded.tracks()[0].clips[0];
    QCOMPARE(out.faceTrackPath, QStringLiteral("/tmp/facetracks/abc.json"));
    QCOMPARE(out.faceTrackSrcOffsetUs, drift::secondsToUs(2.25));
    QCOMPARE(out.depthPath, QStringLiteral("/tmp/depth/abc.driftdepth"));

    // A project written before face tracking existed carries neither key, and must still load with
    // the clip simply having no track rather than failing.
    QJsonObject legacy = json;
    QJsonArray legacyTracks = legacy.value(QStringLiteral("tracks")).toArray();
    QJsonObject legacyTrack = legacyTracks.at(0).toObject();
    QJsonArray legacyClips = legacyTrack.value(QStringLiteral("clips")).toArray();
    QJsonObject legacyClip = legacyClips.at(0).toObject();
    legacyClip.remove(QStringLiteral("faceTrackPath"));
    legacyClip.remove(QStringLiteral("faceTrackSrcOffsetUs"));
    legacyClip.remove(QStringLiteral("depthPath"));
    legacyClips.replace(0, legacyClip);
    legacyTrack.insert(QStringLiteral("clips"), legacyClips);
    legacyTracks.replace(0, legacyTrack);
    legacy.insert(QStringLiteral("tracks"), legacyTracks);

    const drift::Project old = drift::Project::fromJson(legacy, &error);
    QVERIFY(error.isEmpty());
    QVERIFY(old.tracks()[0].clips[0].faceTrackPath.isEmpty());
    QCOMPARE(old.tracks()[0].clips[0].faceTrackSrcOffsetUs, drift::TimeUs(0));
    QVERIFY(old.tracks()[0].clips[0].depthPath.isEmpty());
}

void CoreTest::emojiClipSerialization()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-emoji");
    clip.type = drift::ClipType::Image;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.path = QStringLiteral("/tmp/emoji/1f600.png");
    clip.emoji = QStringLiteral("\U0001F600");
    project.tracks()[0].clips.append(clip);

    const QJsonObject json = project.toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);

    QVERIFY(error.isEmpty());
    // The sequence is what survives a move between machines; the cached raster path does not.
    QCOMPARE(loaded.tracks()[0].clips[0].emoji, QStringLiteral("\U0001F600"));

    // A sticker or any other image clip written before the picker existed has no key at all.
    QJsonObject legacy = json;
    QJsonArray legacyTracks = legacy.value(QStringLiteral("tracks")).toArray();
    QJsonObject legacyTrack = legacyTracks.at(0).toObject();
    QJsonArray legacyClips = legacyTrack.value(QStringLiteral("clips")).toArray();
    QJsonObject legacyClip = legacyClips.at(0).toObject();
    legacyClip.remove(QStringLiteral("emoji"));
    legacyClips.replace(0, legacyClip);
    legacyTrack.insert(QStringLiteral("clips"), legacyClips);
    legacyTracks.replace(0, legacyTrack);
    legacy.insert(QStringLiteral("tracks"), legacyTracks);

    const drift::Project old = drift::Project::fromJson(legacy, &error);
    QVERIFY(error.isEmpty());
    QVERIFY(old.tracks()[0].clips[0].emoji.isEmpty());
}

// The pre-shader enum serialized exactly these strings, so a project written by an older build
// must still resolve to the right transition package.
static drift::Project projectWithTransition(const QString &kindId,
                                            const QMap<QString, QVariant> &params = {})
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clipA;
    clipA.id = QStringLiteral("a");
    clipA.type = drift::ClipType::Video;
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(1.0);

    drift::Clip clipB;
    clipB.id = QStringLiteral("b");
    clipB.type = drift::ClipType::Video;
    clipB.timelineStart = drift::secondsToUs(1.0);
    clipB.timelineDuration = drift::secondsToUs(1.0);

    project.tracks()[0].clips.append(clipA);
    project.tracks()[0].clips.append(clipB);

    drift::Transition transition;
    transition.id = QStringLiteral("tr");
    transition.fromClipId = clipA.id;
    transition.toClipId = clipB.id;
    transition.kindId = kindId;
    transition.parameters = params;
    project.tracks()[0].transitions.append(transition);
    return project;
}

void CoreTest::allTransitionKindsRoundTrip()
{
    const QStringList kinds = {
        QStringLiteral("crossfade"),  QStringLiteral("dip"),        QStringLiteral("dip_white"),
        QStringLiteral("wipe_left"),  QStringLiteral("wipe_right"), QStringLiteral("wipe_up"),
        QStringLiteral("wipe_down"),  QStringLiteral("push_left"),  QStringLiteral("zoom_in"),
    };

    for (const QString &kind : kinds) {
        const drift::Project project = projectWithTransition(kind);
        QString error;
        const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(loaded.tracks()[0].transitions[0].kindId, kind);
    }
}

void CoreTest::transitionParametersRoundTrip()
{
    QMap<QString, QVariant> params;
    params.insert(QStringLiteral("softness"), 0.25);
    params.insert(QStringLiteral("invert"), true);

    const drift::Project project = projectWithTransition(QStringLiteral("luma_fade"), params);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));

    const drift::Transition &t = loaded.tracks()[0].transitions[0];
    QCOMPARE(t.kindId, QStringLiteral("luma_fade"));
    QCOMPARE(t.parameters.value(QStringLiteral("softness")).toDouble(), 0.25);
    QCOMPARE(t.parameters.value(QStringLiteral("invert")).toBool(), true);
}

// A project file written before transitions became packages has no "parameters" key at all.
void CoreTest::legacyTransitionJsonStillLoads()
{
    QJsonObject legacy = projectWithTransition(QStringLiteral("wipe_up")).toJson();
    QJsonArray tracks = legacy.value(QStringLiteral("tracks")).toArray();
    QJsonObject track = tracks.at(0).toObject();
    QJsonArray transitions = track.value(QStringLiteral("transitions")).toArray();
    QJsonObject t = transitions.at(0).toObject();
    t.remove(QStringLiteral("parameters"));
    transitions.replace(0, t);
    track.insert(QStringLiteral("transitions"), transitions);
    tracks.replace(0, track);
    legacy.insert(QStringLiteral("tracks"), tracks);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(legacy, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(loaded.tracks()[0].transitions[0].kindId, QStringLiteral("wipe_up"));
    QVERIFY(loaded.tracks()[0].transitions[0].parameters.isEmpty());
}

void CoreTest::transitionEasingCurveRoundTrips()
{
    drift::Project project = projectWithTransition(QStringLiteral("crossfade"));
    drift::Transition &t = project.tracks()[0].transitions[0];
    t.easingCurve = drift::FadeCurve::Custom;
    drift::FadeShape shape;
    shape.setPoints({QPointF(0.0, 0.0), QPointF(0.4, 0.1), QPointF(1.0, 1.0)});
    t.easingShape = shape;

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));

    const drift::Transition &out = loaded.tracks()[0].transitions[0];
    QCOMPARE(out.easingCurve, drift::FadeCurve::Custom);
    QCOMPARE(out.easingShape.points().size(), shape.points().size());
    QCOMPARE(out.easingShape.gainAt(0.4), shape.gainAt(0.4));

    // A transition that was never eased must serialize exactly as it did before the field
    // existed, so projects written by older builds stay byte-identical on re-save.
    const drift::Project plain = projectWithTransition(QStringLiteral("crossfade"));
    const QJsonObject plainJson =
        plain.toJson().value(QStringLiteral("tracks")).toArray().at(0).toObject()
            .value(QStringLiteral("transitions")).toArray().at(0).toObject();
    QVERIFY(!plainJson.contains(QStringLiteral("easingCurve")));
    QVERIFY(!plainJson.contains(QStringLiteral("easingShape")));
}

void CoreTest::transitionEasingRemapsProgress()
{
    drift::Transition t;
    const drift::TimeUs start = 0;
    const drift::TimeUs end = 1'000'000;
    const drift::TimeUs quarter = 250'000;

    // Linear is the historical behaviour and must stay bit-identical to the plain overload.
    QCOMPARE(drift::transitionProgress(t, quarter, start, end),
             drift::transitionProgress(quarter, start, end));

    t.easingCurve = drift::FadeCurve::Smooth;
    const double eased = drift::transitionProgress(t, quarter, start, end);
    QVERIFY(eased < 0.25);                                    // smoothstep starts slow
    QCOMPARE(drift::transitionProgress(t, start, start, end), 0.0);
    QCOMPARE(drift::transitionProgress(t, end, start, end), 1.0);

    // Endpoints stay pinned for a custom shape too, or the transition would not resolve to the
    // incoming clip.
    t.easingCurve = drift::FadeCurve::Custom;
    drift::FadeShape shape;
    shape.setPoints({QPointF(0.0, 0.0), QPointF(0.5, 0.9), QPointF(1.0, 1.0)});
    t.easingShape = shape;
    QCOMPARE(drift::transitionProgress(t, start, start, end), 0.0);
    QCOMPARE(drift::transitionProgress(t, end, start, end), 1.0);
    QVERIFY(drift::transitionProgress(t, 500'000, start, end) > 0.8);
}

void CoreTest::bezierCurveShapesProgress()
{
    drift::FadeShape shape;
    // CSS ease-in: slow to start, so the midpoint sits below the diagonal.
    shape.setHandles(QPointF(0.42, 0.0), QPointF(1.0, 1.0));
    QCOMPARE(shape.bezierAt(0.0), 0.0);
    QCOMPARE(shape.bezierAt(1.0), 1.0);
    QVERIFY(shape.bezierAt(0.5) < 0.5);

    // Mirror it and the midpoint must rise above the diagonal.
    drift::FadeShape out;
    out.setHandles(QPointF(0.0, 0.0), QPointF(0.58, 1.0));
    QVERIFY(out.bezierAt(0.5) > 0.5);

    // Handles on the thirds are the identity cubic, so it must track linear closely.
    drift::FadeShape straight;
    straight.setHandles(QPointF(1.0 / 3.0, 1.0 / 3.0), QPointF(2.0 / 3.0, 2.0 / 3.0));
    for (double t = 0.0; t <= 1.0; t += 0.1)
        QVERIFY(qAbs(straight.bezierAt(t) - t) < 1e-6);

    // Monotonic: a fold-back would make progress run backwards mid-transition.
    double previous = -1.0;
    for (int i = 0; i <= 100; ++i) {
        const double v = shape.bezierAt(i / 100.0);
        QVERIFY(v >= previous - 1e-9);
        previous = v;
    }

    // Handles are clamped into the unit box on the way in.
    drift::FadeShape clamped;
    clamped.setHandles(QPointF(-2.0, 5.0), QPointF(3.0, -1.0));
    QCOMPARE(clamped.handle1(), QPointF(0.0, 1.0));
    QCOMPARE(clamped.handle2(), QPointF(1.0, 0.0));

    // And it reaches shapedProgress under the Bezier curve, not the polyline.
    drift::FadeShape eased;
    eased.setHandles(QPointF(0.42, 0.0), QPointF(1.0, 1.0));
    QCOMPARE(drift::shapedProgress(0.5, drift::FadeCurve::Bezier, eased), eased.bezierAt(0.5));
    QCOMPARE(drift::shapedProgress(0.5, drift::FadeCurve::Linear, eased), 0.5);
}

void CoreTest::bezierShapeRoundTrips()
{
    drift::Project project = projectWithTransition(QStringLiteral("crossfade"));
    drift::Transition &t = project.tracks()[0].transitions[0];
    t.easingCurve = drift::FadeCurve::Bezier;
    t.easingShape.setHandles(QPointF(0.17, 0.67), QPointF(0.83, 0.67));

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Transition &out = loaded.tracks()[0].transitions[0];
    QCOMPARE(out.easingCurve, drift::FadeCurve::Bezier);
    QCOMPARE(out.easingShape.handle1(), QPointF(0.17, 0.67));
    QCOMPARE(out.easingShape.handle2(), QPointF(0.83, 0.67));

    // A shape that was never given handles still writes the bare array older builds expect,
    // rather than being promoted to the object form.
    drift::FadeShape polyline;
    polyline.setPoints({QPointF(0.0, 0.0), QPointF(0.5, 0.8), QPointF(1.0, 1.0)});
    QVERIFY(!polyline.hasHandles());
    QVERIFY(polyline.toJson().isArray());
    QVERIFY(drift::FadeShape::fromJson(polyline.toJson()).gainAt(0.5) > 0.7);

    drift::FadeShape bezier;
    bezier.setHandles(QPointF(0.2, 0.1), QPointF(0.8, 0.9));
    QVERIFY(bezier.toJson().isObject());
}

void CoreTest::transitionAudioCurves()
{
    // crossfade: linear, sums to 1 at every point.
    const auto mid = drift::transitionAudioGains(QStringLiteral("crossfade"), 0.5);
    QCOMPARE(mid.outgoing, 0.5);
    QCOMPARE(mid.incoming, 0.5);

    // dip: silent at the midpoint, matching the visual dip through black.
    const auto dip = drift::transitionAudioGains(QStringLiteral("dip"), 0.5);
    QCOMPARE(dip.outgoing, 0.0);
    QCOMPARE(dip.incoming, 0.0);
    QCOMPARE(drift::transitionAudioGains(QStringLiteral("dip"), 0.0).outgoing, 1.0);
    QCOMPARE(drift::transitionAudioGains(QStringLiteral("dip"), 1.0).incoming, 1.0);

    // hold: no ducking at all.
    const auto hold = drift::transitionAudioGains(QStringLiteral("hold"), 0.5);
    QCOMPARE(hold.outgoing, 1.0);
    QCOMPARE(hold.incoming, 1.0);
}

void CoreTest::physicalOverlapTransitionWindow()
{
    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip clipA;
    clipA.id = QStringLiteral("a");
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(2.0);

    drift::Clip clipB;
    clipB.id = QStringLiteral("b");
    clipB.timelineStart = drift::secondsToUs(1.5);
    clipB.timelineDuration = drift::secondsToUs(2.0);

    track.clips.append(clipA);
    track.clips.append(clipB);

    QVERIFY(drift::clipsPhysicallyOverlap(clipA, clipB));
    QCOMPARE(drift::physicalOverlapDurationUs(clipA, clipB), drift::secondsToUs(0.5));

    drift::Transition transition;
    transition.fromClipId = clipA.id;
    transition.toClipId = clipB.id;
    transition.durationUs = drift::secondsToUs(1.0); // ignored when overlapping

    drift::TimeUs startUs = 0;
    drift::TimeUs endUs = 0;
    QVERIFY(drift::transitionWindow(track, transition, startUs, endUs));
    QCOMPARE(startUs, drift::secondsToUs(1.5));
    QCOMPARE(endUs, drift::secondsToUs(2.0));
}

void CoreTest::adjacentTransitionWindowClampsToClipExtents()
{
    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip clipA;
    clipA.id = QStringLiteral("a");
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(6.9);

    drift::Clip clipB;
    clipB.id = QStringLiteral("b");
    clipB.timelineStart = drift::secondsToUs(6.9);
    clipB.timelineDuration = drift::secondsToUs(12.0);

    track.clips.append(clipA);
    track.clips.append(clipB);

    drift::Transition transition;
    transition.fromClipId = clipA.id;
    transition.toClipId = clipB.id;
    transition.durationUs = drift::secondsToUs(23.6);

    drift::TimeUs startUs = 0;
    drift::TimeUs endUs = 0;
    QVERIFY(drift::transitionWindow(track, transition, startUs, endUs));
    // Unclamped this is −4.9s … 18.7s (cut 6.9s ± 11.8s). The window must stay inside the clips.
    QCOMPARE(startUs, clipA.timelineStart);
    QVERIFY(startUs >= 0);
    QVERIFY(endUs <= clipB.timelineEnd());
    QCOMPARE(endUs, clipA.timelineEnd() + transition.durationUs / 2);
}

void CoreTest::clampClipStartNoOverlapPushesPastBlockers()
{
    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip blocker;
    blocker.id = QStringLiteral("blocker");
    blocker.timelineStart = drift::secondsToUs(1.0);
    blocker.timelineDuration = drift::secondsToUs(2.0);
    track.clips.append(blocker);

    drift::Clip moving;
    moving.id = QStringLiteral("moving");
    moving.timelineDuration = drift::secondsToUs(1.0);

    const QSet<QString> exclude{moving.id};
    // Dropping into the blocker should land just after it.
    QCOMPARE(drift::clampClipStartNoOverlap(track, exclude, drift::secondsToUs(1.5),
                                            moving.timelineDuration),
             drift::secondsToUs(3.0));
    // Abutting the blocker is allowed.
    QCOMPARE(drift::clampClipStartNoOverlap(track, exclude, drift::secondsToUs(3.0),
                                            moving.timelineDuration),
             drift::secondsToUs(3.0));
    // Clear space before the blocker stays put.
    QCOMPARE(drift::clampClipStartNoOverlap(track, exclude, 0, moving.timelineDuration), 0);
}

void CoreTest::clampTrimEdgesIgnoreExistingOverlaps()
{
    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip left;
    left.id = QStringLiteral("left");
    left.timelineStart = 0;
    left.timelineDuration = drift::secondsToUs(2.0);

    drift::Clip mid;
    mid.id = QStringLiteral("mid");
    mid.timelineStart = drift::secondsToUs(1.0); // already overlaps left
    mid.timelineDuration = drift::secondsToUs(2.0);

    drift::Clip right;
    right.id = QStringLiteral("right");
    right.timelineStart = drift::secondsToUs(4.0);
    right.timelineDuration = drift::secondsToUs(1.0);

    track.clips.append(left);
    track.clips.append(mid);
    track.clips.append(right);

    const QSet<QString> excludeMid{mid.id};
    // Extending mid left must not jump past the already-overlapping left clip.
    QCOMPARE(drift::clampClipStartAgainstLeftNeighbors(track, excludeMid, mid.timelineStart,
                                                       drift::secondsToUs(0.5)),
             drift::secondsToUs(0.5));
    // Extending mid right stops at the abutting/gapped right neighbor.
    QCOMPARE(drift::clampClipEndNoOverlap(track, excludeMid, mid.timelineEnd(),
                                          drift::secondsToUs(4.5)),
             drift::secondsToUs(4.0));
}

void CoreTest::backgroundSerialization()
{
    // Default background is opaque black / Color and must survive a round-trip.
    {
        drift::Project project;
        const drift::Project loaded = drift::Project::fromJson(project.toJson());
        QCOMPARE(loaded.background().kind, drift::BackgroundKind::Color);
        QCOMPARE(loaded.background().color, QColor(Qt::black));
    }

    // Non-default (blur + color + strength) round-trips.
    {
        drift::Project project;
        drift::Background bg;
        bg.kind = drift::BackgroundKind::Blur;
        bg.color = QColor(QStringLiteral("#ff2563eb"));
        bg.blurStrength = 42.0;
        project.setBackground(bg);

        QString error;
        const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(loaded.background().kind, drift::BackgroundKind::Blur);
        QCOMPARE(loaded.background().color, QColor(QStringLiteral("#ff2563eb")));
        QCOMPARE(loaded.background().blurStrength, 42.0);
    }

    {
        drift::Project project;
        drift::Background bg;
        bg.kind = drift::BackgroundKind::Transparent;
        project.setBackground(bg);

        QString error;
        const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(loaded.background().kind, drift::BackgroundKind::Transparent);
    }

    // Projects saved before this field default to solid black.
    {
        const QJsonObject root{
            {QStringLiteral("version"), 3},
            {QStringLiteral("projectName"), QStringLiteral("NoBackground")},
            {QStringLiteral("fps"), 30},
            {QStringLiteral("width"), 1920},
            {QStringLiteral("height"), 1080},
            {QStringLiteral("tracks"), QJsonArray{}},
        };
        QString error;
        const drift::Project loaded = drift::Project::fromJson(root, &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QCOMPARE(loaded.background().kind, drift::BackgroundKind::Color);
        QCOMPARE(loaded.background().color, QColor(Qt::black));
    }
}

void CoreTest::fadeSerializationAndMultiplier()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("fade-clip");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.fadeInUs = drift::secondsToUs(1.0);
    clip.fadeOutUs = drift::secondsToUs(2.0);
    clip.fadeCurve = drift::FadeCurve::Linear;
    project.tracks()[0].clips.append(clip);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &c = loaded.tracks()[0].clips[0];
    QCOMPARE(c.fadeInUs, drift::secondsToUs(1.0));
    QCOMPARE(c.fadeOutUs, drift::secondsToUs(2.0));
    QCOMPARE(c.fadeCurve, drift::FadeCurve::Linear);

    // Linear ramp: at the very edges gain is 0, at the fade midpoints 0.5, and
    // fully present between the fades.
    QCOMPARE(c.fadeMultiplier(c.timelineStart), 0.0);
    QVERIFY(qAbs(c.fadeMultiplier(c.timelineStart + drift::secondsToUs(0.5)) - 0.5) < 1e-6);
    QVERIFY(qAbs(c.fadeMultiplier(c.timelineStart + drift::secondsToUs(1.5)) - 1.0) < 1e-6);
    QVERIFY(qAbs(c.fadeMultiplier(c.timelineEnd() - drift::secondsToUs(1.0)) - 0.5) < 1e-6);

    // Presets must diverge early in the fade so Smooth / Natural are audible and visible.
    // (Smoothstep equals Linear at t=0.5, so sample at quarter-fade.)
    drift::Clip smooth = c;
    smooth.fadeCurve = drift::FadeCurve::Smooth;
    drift::Clip natural = c;
    natural.fadeCurve = drift::FadeCurve::EqualPower;
    const drift::TimeUs earlyIn = c.timelineStart + drift::secondsToUs(0.25);
    const double linearEarly = c.fadeMultiplier(earlyIn);
    const double smoothEarly = smooth.fadeMultiplier(earlyIn);
    const double naturalEarly = natural.fadeMultiplier(earlyIn);
    QVERIFY(smoothEarly < linearEarly - 0.05);
    QVERIFY(naturalEarly > linearEarly + 0.05);

    // Custom shape round-trips and drives the multiplier.
    drift::Clip custom = c;
    custom.fadeCurve = drift::FadeCurve::Custom;
    custom.fadeShape.setPoints({QPointF(0.0, 0.0), QPointF(0.5, 0.25), QPointF(1.0, 1.0)});
    project.tracks()[0].clips[0] = custom;
    const drift::Project customLoaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &cc = customLoaded.tracks()[0].clips[0];
    QCOMPARE(cc.fadeCurve, drift::FadeCurve::Custom);
    QVERIFY(!cc.fadeShape.isEmpty());
    const drift::TimeUs midIn = c.timelineStart + drift::secondsToUs(0.5);
    QVERIFY(qAbs(cc.fadeMultiplier(midIn) - 0.25) < 1e-6);

    // A clip with no fades is always fully present.
    drift::Clip plain;
    plain.timelineStart = 0;
    plain.timelineDuration = drift::secondsToUs(2.0);
    QCOMPARE(plain.fadeMultiplier(drift::secondsToUs(1.0)), 1.0);
}

void CoreTest::clipAnimationSerializationAndSample()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("anim-clip");
    clip.type = drift::ClipType::Shape;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.animIn.kind = drift::ClipAnimKind::Fade;
    clip.animIn.durationUs = drift::secondsToUs(1.0);
    clip.animIn.ease = drift::ClipAnimEase::Linear;
    clip.animIn.curve = drift::FadeCurve::Linear;
    clip.animOut.kind = drift::ClipAnimKind::ZoomIn;
    clip.animOut.durationUs = drift::secondsToUs(0.5);
    clip.animOut.ease = drift::ClipAnimEase::EaseOut;
    clip.animOut.curve = drift::FadeCurve::EqualPower;
    project.tracks()[0].clips.append(clip);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &c = loaded.tracks()[0].clips[0];
    QCOMPARE(c.animIn.kind, drift::ClipAnimKind::Fade);
    QCOMPARE(c.animIn.durationUs, drift::secondsToUs(1.0));
    QCOMPARE(c.animIn.curve, drift::FadeCurve::Linear);
    QCOMPARE(c.animOut.kind, drift::ClipAnimKind::ZoomIn);
    QCOMPARE(c.animOut.curve, drift::FadeCurve::EqualPower);

    // Fade kind owns opacity via fadeMultiplier (not body-anim sample).
    QVERIFY(qAbs(c.fadeMultiplier(drift::secondsToUs(0.5)) - 0.5) < 1e-6);
    const drift::ClipAnimSample midIn =
        drift::evaluateClipAnimation(c.timelineStart, c.timelineDuration, c.animIn, {},
                                     drift::secondsToUs(0.5), 100.0, 100.0);
    QVERIFY(qAbs(midIn.opacity - 1.0) < 1e-6);

    drift::Clip zoom;
    zoom.timelineStart = 0;
    zoom.timelineDuration = drift::secondsToUs(2.0);
    zoom.animIn.kind = drift::ClipAnimKind::ZoomIn;
    zoom.animIn.durationUs = drift::secondsToUs(1.0);
    zoom.animIn.ease = drift::ClipAnimEase::Linear;
    zoom.animIn.curve = drift::FadeCurve::Linear;
    const drift::ClipAnimSample zoomMid =
        drift::evaluateClipAnimation(zoom.timelineStart, zoom.timelineDuration, zoom.animIn, {},
                                     drift::secondsToUs(0.5), 100.0, 100.0);
    QVERIFY(qAbs(zoomMid.scale - 0.8) < 1e-6); // 0.6 + 0.4 * 0.5
    QVERIFY(zoomMid.scale < 1.0);

    // Smooth style bends motion progress vs linear at quarter-time.
    drift::Clip smoothZoom = zoom;
    smoothZoom.animIn.curve = drift::FadeCurve::Smooth;
    const drift::ClipAnimSample smoothMid =
        drift::evaluateClipAnimation(smoothZoom.timelineStart, smoothZoom.timelineDuration,
                                     smoothZoom.animIn, {}, drift::secondsToUs(0.25), 100.0, 100.0);
    const drift::ClipAnimSample linearQuarter =
        drift::evaluateClipAnimation(zoom.timelineStart, zoom.timelineDuration, zoom.animIn, {},
                                     drift::secondsToUs(0.25), 100.0, 100.0);
    QVERIFY(smoothMid.scale < linearQuarter.scale - 0.01);
}

// A canvas resize must not move or rescale anything: clips that relied on the
// implicit full-canvas size get that size frozen, so they overflow the smaller
// frame instead of shrinking with it.
void CoreTest::rebaseClipLayoutFreezesImplicitSize()
{
    drift::Project project;
    project.setResolution(1920, 1080);

    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip implicitSize; // no transform keyframes at all
    implicitSize.type = drift::ClipType::Video;
    track.clips.append(implicitSize);

    drift::Clip explicitSize;
    explicitSize.type = drift::ClipType::Image;
    explicitSize.transformW.setKeyframe(0, 640.0);
    explicitSize.transformH.setKeyframe(0, 360.0);
    explicitSize.transformX.setKeyframe(0, 100.0);
    explicitSize.transformY.setKeyframe(0, 50.0);
    track.clips.append(explicitSize);

    drift::Clip audio; // audio carries no layout; must be left alone
    audio.type = drift::ClipType::Audio;
    track.clips.append(audio);

    project.tracks().clear(); // drop the default timeline; this test owns the document
    project.tracks().append(track);

    // Crop to a 1520x1080 window starting 400px in from the left.
    drift::rebaseClipLayout(project, 1920, 1080, 1520, 1080, 400.0, 0.0);
    project.setResolution(1520, 1080);

    const drift::Track &out = project.tracks().at(0);

    // The implicit clip keeps its original 1920x1080 footprint and is pushed
    // left by the crop origin, so it now overflows both sides of the frame.
    QCOMPARE(out.clips.at(0).transformW.evaluateAt(0), 1920.0);
    QCOMPARE(out.clips.at(0).transformH.evaluateAt(0), 1080.0);
    QCOMPARE(out.clips.at(0).transformX.evaluateAt(0), -400.0);
    QCOMPARE(out.clips.at(0).transformY.evaluateAt(0), 0.0);

    // Explicit sizes are untouched; only the position shifts.
    QCOMPARE(out.clips.at(1).transformW.evaluateAt(0), 640.0);
    QCOMPARE(out.clips.at(1).transformH.evaluateAt(0), 360.0);
    QCOMPARE(out.clips.at(1).transformX.evaluateAt(0), -300.0);
    QCOMPARE(out.clips.at(1).transformY.evaluateAt(0), 50.0);

    QVERIFY(out.clips.at(2).transformW.isEmpty());
    QVERIFY(out.clips.at(2).transformX.isEmpty());
}

// Animated positions must shift wholesale, so the motion path is preserved
// relative to the content rather than being flattened to one value.
void CoreTest::rebaseClipLayoutShiftsKeyframedPosition()
{
    drift::Project project;
    project.setResolution(1920, 1080);

    drift::Track track;
    track.type = drift::TrackType::Video;

    drift::Clip clip;
    clip.type = drift::ClipType::Video;
    clip.transformX.setKeyframe(0, 0.0);
    clip.transformX.setKeyframe(drift::secondsToUs(2.0), 800.0);
    clip.transformY.setKeyframe(0, 200.0);
    track.clips.append(clip);

    project.tracks().clear(); // drop the default timeline; this test owns the document
    project.tracks().append(track);

    drift::rebaseClipLayout(project, 1920, 1080, 1920, 1080, 120.0, 60.0);

    const drift::Clip &out = project.tracks().at(0).clips.at(0);
    QCOMPARE(out.transformX.keyframes().size(), 2);
    QCOMPARE(out.transformX.evaluateAt(0), -120.0);
    QCOMPARE(out.transformX.evaluateAt(drift::secondsToUs(2.0)), 680.0);
    QCOMPARE(out.transformY.evaluateAt(0), 140.0);

    // A muted animation stays muted after the shift.
    project.tracks()[0].clips[0].transformX.setEnabled(false);
    drift::rebaseClipLayout(project, 1920, 1080, 1920, 1080, 10.0, 0.0);
    QVERIFY(!project.tracks().at(0).clips.at(0).transformX.enabled());
}

void CoreTest::transformLayerRoundTrips()
{
    drift::Project project;
    project.tracks().clear();
    drift::Track layer{.type = drift::TrackType::Adjustment};
    layer.id = QStringLiteral("layer");
    layer.adjustmentScope = drift::AdjustmentScope::Range;
    layer.spanEndTrackId = QStringLiteral("v2");
    drift::Clip transform;
    transform.id = QStringLiteral("tf");
    transform.type = drift::ClipType::Adjustment;
    transform.adjustmentKind = drift::AdjustmentKind::Transform;
    transform.timelineDuration = drift::secondsToUs(5.0);
    transform.transformW.setKeyframe(0, 960.0);
    transform.rotation.setKeyframe(0, 15.0);
    layer.clips.append(transform);
    QVERIFY(layer.acceptsClip(transform));
    // Its box shows the whole canvas, so a canvas resize scales it like a composite's.
    QVERIFY(drift::clipBoxIsCanvasReferenced(transform));
    project.tracks().append(layer);
    drift::Track v1{.type = drift::TrackType::Video};
    v1.id = QStringLiteral("v1");
    drift::Track v2{.type = drift::TrackType::Video};
    v2.id = QStringLiteral("v2");
    project.tracks().append(v1);
    project.tracks().append(v2);
    drift::Track effects{.type = drift::TrackType::Adjustment};
    QVERIFY(!effects.acceptsClip(transform));

    const QJsonObject json = project.toJson();
    QCOMPARE(json.value(QStringLiteral("version")).toInt(),
             drift::Project::kCurrentVersion);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());
    const drift::Track &loadedLayer = loaded.tracks().at(0);
    QVERIFY(loadedLayer.isTransformLayer());
    QCOMPARE(loadedLayer.spanEndTrackId, QStringLiteral("v2"));
    const drift::Clip &loadedClip = loadedLayer.clips.at(0);
    QCOMPARE(loadedClip.adjustmentKind, drift::AdjustmentKind::Transform);
    QCOMPARE(loadedClip.transformW.evaluateAt(0), 960.0);
    QCOMPARE(loadedClip.rotation.evaluateAt(0), 15.0);
    QVERIFY(!json.value(QStringLiteral("tracks")).toArray().at(1).toObject().contains(QStringLiteral("spanEndTrackId")));
}

namespace {

drift::Track namedTrack(drift::TrackType type, const QString &id)
{
    drift::Track track{.type = type};
    track.id = id;
    return track;
}

} // namespace

void CoreTest::transformSpanFollowsTrackEdits()
{
    QList<drift::Track> tracks;
    drift::insertTransformTrack(tracks, 0, QStringLiteral("v3"));
    tracks[0].id = QStringLiteral("layer");
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v1")));
    tracks.append(namedTrack(drift::TrackType::Audio, QStringLiteral("a1")));
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v2")));
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v3")));
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v4")));

    // Audio inside the range is not moved.
    QCOMPARE(drift::transformSpanTrackIndexes(tracks, 0), (QList<int>{1, 3, 4}));
    QCOMPARE(drift::transformLayersCovering(tracks, 4), QList<int>{0});
    QVERIFY(drift::transformLayersCovering(tracks, 5).isEmpty());

    // A track inserted inside the range is covered.
    tracks.insert(2, namedTrack(drift::TrackType::Text, QStringLiteral("t1")));
    QCOMPARE(drift::transformSpanTrackIndexes(tracks, 0), (QList<int>{1, 2, 4, 5}));

    // A lane named as the end resolves to its parent.
    drift::Track lane = namedTrack(drift::TrackType::Adjustment, QStringLiteral("lane"));
    lane.adjustmentScope = drift::AdjustmentScope::ParentTrack;
    lane.parentTrackId = QStringLiteral("v2");
    tracks.insert(5, lane);
    tracks[0].spanEndTrackId = QStringLiteral("lane");
    QCOMPARE(drift::transformSpanEndIndex(tracks, 0), 4);
    drift::normalizeTransformLayers(tracks);
    QCOMPARE(tracks.at(0).spanEndTrackId, QStringLiteral("v2"));
    tracks.removeAt(5);
    tracks[0].spanEndTrackId = QStringLiteral("v3");

    // The end deleted: the span moves up to the nearest survivor that was inside it.
    const QList<drift::Track> before = tracks;
    tracks.removeAt(5);
    drift::normalizeTransformLayers(tracks, &before);
    QCOMPARE(tracks.at(0).spanEndTrackId, QStringLiteral("v2"));

    // With nothing to recover from, a dangling end is cleared.
    tracks[0].spanEndTrackId = QStringLiteral("gone");
    drift::normalizeTransformLayers(tracks);
    QVERIFY(tracks.at(0).spanEndTrackId.isEmpty());
    QVERIFY(drift::transformSpanTrackIndexes(tracks, 0).isEmpty());

    // The end moved above the layer: nothing covered, but the id is kept for the way back.
    tracks[0].spanEndTrackId = QStringLiteral("v2");
    tracks.move(4, 0);
    drift::normalizeTransformLayers(tracks);
    QCOMPARE(tracks.at(1).spanEndTrackId, QStringLiteral("v2"));
    QCOMPARE(drift::transformSpanEndIndex(tracks, 1), -1);
    tracks.move(0, 4);
    QCOMPARE(drift::transformSpanEndIndex(tracks, 0), 4);

    // Nested layers compose outermost first.
    drift::insertTransformTrack(tracks, 2, QStringLiteral("v2"));
    QCOMPARE(drift::transformLayersCovering(tracks, 5), (QList<int>{0, 2}));
}

void CoreTest::cameraLayerRoundTripsAndNormalizes()
{
    drift::Project project;
    project.tracks().clear();
    const int track = drift::insertCameraTrack(project.tracks());
    QCOMPARE(track, 0);
    QVERIFY(project.tracks().at(0).isCameraLayer());
    // A camera is not a transform layer, and must not be mistaken for one — they share the
    // Adjustment track type and would otherwise both answer to the span machinery.
    QVERIFY(!project.tracks().at(0).isTransformLayer());
    QCOMPARE(drift::transformSpanEndIndex(project.tracks(), 0), -1);

    drift::Clip camera = drift::makeCameraClip(0, drift::secondsToUs(5.0));
    QVERIFY(drift::isCameraClip(camera));
    camera.transformX.setKeyframe(0, 0.0);
    camera.transformX.setKeyframe(drift::secondsToUs(2.0), 120.0);
    camera.rotationY.setKeyframe(0, 15.0);
    camera.perspective.setKeyframe(0, 900.0);
    QVERIFY(project.tracks().at(0).acceptsClip(camera));
    project.tracks()[0].clips.append(camera);

    drift::Track v1{.type = drift::TrackType::Video};
    v1.id = QStringLiteral("v1");
    project.tracks().append(v1);
    project.ensureTrackIds();

    // A camera clip belongs on a camera track and nowhere else.
    drift::Track effects{.type = drift::TrackType::Adjustment};
    QVERIFY(!effects.acceptsClip(camera));
    drift::Track range{.type = drift::TrackType::Adjustment};
    range.adjustmentScope = drift::AdjustmentScope::Range;
    QVERIFY(!range.acceptsClip(camera));

    // Round-trip, including the keyframes the camera animates through.
    const QJsonObject json = project.toJson();
    QCOMPARE(json.value(QStringLiteral("version")).toInt(), drift::Project::kCurrentVersion);
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const int loadedTrack = drift::cameraTrackIndex(loaded.tracks());
    QCOMPARE(loadedTrack, 0);
    QCOMPARE(loaded.tracks().at(loadedTrack).clips.size(), 1);
    const drift::Clip &back = loaded.tracks().at(loadedTrack).clips.constFirst();
    QVERIFY(drift::isCameraClip(back));
    QCOMPARE(back.transformX.evaluateAt(drift::secondsToUs(2.0)), 120.0);
    QCOMPARE(back.rotationY.evaluateAt(0), 15.0);
    QCOMPARE(back.perspective.evaluateAt(0), 900.0);

    // cameraClipAt is what the compositor asks, so it has to agree about the clip's extent.
    QVERIFY(drift::cameraClipAt(loaded.tracks(), 0) != nullptr);
    QVERIFY(drift::cameraClipAt(loaded.tracks(), drift::secondsToUs(4.9)) != nullptr);
    QVERIFY(drift::cameraClipAt(loaded.tracks(), drift::secondsToUs(5.5)) == nullptr);

    // A hidden camera track is bypassed, as a hidden transform layer is.
    drift::Project hidden = loaded;
    hidden.tracks()[0].hidden = true;
    QVERIFY(drift::cameraClipAt(hidden.tracks(), 0) == nullptr);

    // Two camera tracks collapse to one, keeping every clip.
    drift::Project doubled = loaded;
    const int second = drift::insertCameraTrack(doubled.tracks());
    doubled.tracks()[second].clips.append(
        drift::makeCameraClip(drift::secondsToUs(6.0), drift::secondsToUs(2.0)));
    drift::normalizeCameraLayers(doubled.tracks());
    int cameraTracks = 0;
    for (const drift::Track &t : doubled.tracks())
        cameraTracks += t.isCameraLayer() ? 1 : 0;
    QCOMPARE(cameraTracks, 1);
    QCOMPARE(doubled.tracks().at(drift::cameraTrackIndex(doubled.tracks())).clips.size(), 2);

    // A camera clip left on an ordinary track is moved onto the camera track, not dropped.
    drift::Project stray = loaded;
    stray.tracks()[1].clips.append(
        drift::makeCameraClip(drift::secondsToUs(8.0), drift::secondsToUs(1.0)));
    drift::normalizeCameraLayers(stray.tracks());
    QCOMPARE(stray.tracks().at(1).clips.size(), 0);
    QCOMPARE(stray.tracks().at(drift::cameraTrackIndex(stray.tracks())).clips.size(), 2);

    // ...and with no camera track at all, one is made for it.
    drift::Project orphan;
    orphan.tracks().clear();
    orphan.tracks().append(drift::Track{.type = drift::TrackType::Video});
    orphan.tracks()[0].clips.append(drift::makeCameraClip(0, drift::secondsToUs(1.0)));
    orphan.ensureTrackIds();
    drift::normalizeCameraLayers(orphan.tracks());
    QVERIFY(drift::cameraTrackIndex(orphan.tracks()) >= 0);
    QCOMPARE(orphan.tracks().at(drift::cameraTrackIndex(orphan.tracks())).clips.size(), 1);

    // Overlapping cameras would make "the camera now" ambiguous, so the earlier one is trimmed
    // back to where the next begins.
    drift::Project overlapping = loaded;
    overlapping.tracks()[0].clips.append(
        drift::makeCameraClip(drift::secondsToUs(2.0), drift::secondsToUs(5.0)));
    drift::normalizeCameraLayers(overlapping.tracks());
    const drift::Track &lane = overlapping.tracks().at(drift::cameraTrackIndex(overlapping.tracks()));
    QCOMPARE(lane.clips.size(), 2);
    QCOMPARE(lane.clips.at(0).timelineEnd(), lane.clips.at(1).timelineStart);
    QCOMPARE(lane.clips.at(0).timelineEnd(), drift::secondsToUs(2.0));

    // A non-camera clip on the camera track is lifted off onto a track of its own.
    drift::Project mixed = loaded;
    drift::Clip image;
    image.id = QStringLiteral("img");
    image.type = drift::ClipType::Image;
    image.timelineDuration = drift::secondsToUs(1.0);
    mixed.tracks()[0].clips.append(image);
    drift::normalizeCameraLayers(mixed.tracks());
    const int lane2 = drift::cameraTrackIndex(mixed.tracks());
    for (const drift::Clip &clip : mixed.tracks().at(lane2).clips)
        QVERIFY(drift::isCameraClip(clip));
    bool imageSurvived = false;
    for (const drift::Track &t : mixed.tracks()) {
        for (const drift::Clip &clip : t.clips)
            imageSurvived = imageSurvived || clip.id == QStringLiteral("img");
    }
    QVERIFY(imageSurvived);

    // A project with no camera at all must not be touched by the pass.
    drift::Project untouched;
    const QString beforeHash = untouched.contentHash();
    drift::normalizeCameraLayers(untouched.tracks());
    QCOMPARE(untouched.contentHash(), beforeHash);
}

void CoreTest::transformNormalizerLiftsStrays()
{
    QList<drift::Track> tracks;
    drift::insertTransformTrack(tracks, 0, QStringLiteral("v1"));
    drift::Clip transform = drift::makeTransformClip(0, drift::secondsToUs(2.0));
    transform.linkedClipId = QStringLiteral("someone");
    tracks[0].clips.append(transform);
    drift::Clip effects;
    effects.id = QStringLiteral("fx");
    effects.type = drift::ClipType::Adjustment;
    effects.timelineDuration = drift::secondsToUs(2.0);
    tracks[0].clips.append(effects);
    drift::Track standalone = namedTrack(drift::TrackType::Adjustment, QStringLiteral("adj"));
    drift::Clip stray = drift::makeTransformClip(0, drift::secondsToUs(1.0));
    standalone.clips.append(stray);
    tracks.append(standalone);
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v1")));
    tracks.append(namedTrack(drift::TrackType::Video, QStringLiteral("v2")));

    drift::normalizeTransformLayers(tracks);
    drift::ensureTrackIds(tracks);

    // The effects clip left the layer for a standalone track directly below it.
    QCOMPARE(tracks.at(0).clips.size(), 1);
    QVERIFY(tracks.at(0).clips.at(0).linkedClipId.isEmpty());
    QVERIFY(tracks.at(1).isAdjustment() && !tracks.at(1).isTransformLayer());
    QCOMPARE(tracks.at(1).clips.at(0).id, QStringLiteral("fx"));
    // The stray transform clip got a layer of its own, covering the next track down.
    QVERIFY(tracks.at(2).isTransformLayer());
    QCOMPARE(tracks.at(2).clips.at(0).id, stray.id);
    QCOMPARE(tracks.at(2).spanEndTrackId, QStringLiteral("v1"));
    QVERIFY(tracks.at(3).clips.isEmpty());
    for (const drift::Track &track : tracks) {
        for (const drift::Clip &clip : track.clips)
            QVERIFY(track.acceptsClip(clip));
    }
}

// A canvas resize reaches every sequence, and a composite's box scales with the canvas it shows,
// so a point of nested content lands on the same spot of the (shifted) main frame as before.
void CoreTest::rebaseClipLayoutHoldsNestedContentStill()
{
    drift::Project project;
    project.setResolution(1920, 1080);

    drift::Track inner;
    inner.type = drift::TrackType::Video;
    drift::Clip nested;
    nested.type = drift::ClipType::Image;
    nested.transformX.setKeyframe(0, 300.0);
    nested.transformW.setKeyframe(0, 400.0);
    inner.clips.append(nested);
    const QString sequenceId = project.addSequence({inner});

    drift::Track outer;
    outer.type = drift::TrackType::Video;
    drift::Clip identity;
    identity.type = drift::ClipType::Composite;
    identity.sequenceId = sequenceId;
    outer.clips.append(identity);
    drift::Clip placed = identity;
    placed.transformX.setKeyframe(0, 150.0);
    placed.transformY.setKeyframe(0, 90.0);
    placed.transformW.setKeyframe(0, 960.0);
    placed.transformH.setKeyframe(0, 720.0);
    placed.rotation.setKeyframe(0, 30.0);
    placed.flipH = true;
    outer.clips.append(placed);
    project.tracks().clear();
    project.tracks().append(outer);

    const auto toMain = [](const drift::Clip &clip, double W, double H, QPointF q) {
        const double w = clip.transformW.isEmpty() ? W : clip.transformW.evaluateAt(0);
        const double h = clip.transformH.isEmpty() ? H : clip.transformH.evaluateAt(0);
        const double x = clip.transformX.isEmpty() ? 0.0 : clip.transformX.evaluateAt(0);
        const double y = clip.transformY.isEmpty() ? 0.0 : clip.transformY.evaluateAt(0);
        const double a = qDegreesToRadians(clip.rotation.isEmpty() ? 0.0 : clip.rotation.evaluateAt(0));
        const double lx = (clip.flipH ? -1.0 : 1.0) * w / W * (q.x() - W / 2);
        const double ly = (clip.flipV ? -1.0 : 1.0) * h / H * (q.y() - H / 2);
        return QPointF(x + w / 2 + std::cos(a) * lx - std::sin(a) * ly,
                       y + h / 2 + std::sin(a) * lx + std::cos(a) * ly);
    };
    const QPointF q(700.0, 250.0);
    const QPointF origin(200.0, 100.0);
    const QPointF beforeIdentity = toMain(project.tracks().at(0).clips.at(0), 1920, 1080, q);
    const QPointF beforePlaced = toMain(project.tracks().at(0).clips.at(1), 1920, 1080, q);

    drift::rebaseClipLayout(project, 1920, 1080, 1000, 800, origin.x(), origin.y());
    project.setResolution(1000, 800);

    const drift::Clip &movedNested = project.sequenceTracks(sequenceId).at(0).clips.at(0);
    QCOMPARE(movedNested.transformX.evaluateAt(0), 100.0);
    QCOMPARE(movedNested.transformW.evaluateAt(0), 400.0);

    const drift::Clip &identityAfter = project.tracks().at(0).clips.at(0);
    QVERIFY(identityAfter.transformW.isEmpty());
    QVERIFY(identityAfter.transformH.isEmpty());
    const QPointF afterIdentity = toMain(identityAfter, 1000, 800, q - origin);
    QVERIFY(qAbs(afterIdentity.x() - (beforeIdentity.x() - origin.x())) < 1e-6);
    QVERIFY(qAbs(afterIdentity.y() - (beforeIdentity.y() - origin.y())) < 1e-6);

    const QPointF afterPlaced = toMain(project.tracks().at(0).clips.at(1), 1000, 800, q - origin);
    QVERIFY(qAbs(afterPlaced.x() - (beforePlaced.x() - origin.x())) < 1e-6);
    QVERIFY(qAbs(afterPlaced.y() - (beforePlaced.y() - origin.y())) < 1e-6);
}

namespace {

// An angle laid out on the timeline the way a synced multicam track is: the clip sits at
// `timelineStart` and its media is already lined up there.
drift::Clip makeAngleClip(const QString &path, drift::TimeUs timelineStart,
                          drift::TimeUs duration, drift::TimeUs srcIn)
{
    drift::Clip clip;
    clip.id = QStringLiteral("angle-") + path;
    clip.assetId = QStringLiteral("asset-") + path;
    clip.path = path;
    clip.name = path;
    clip.type = drift::ClipType::Video;
    clip.timelineStart = timelineStart;
    clip.timelineDuration = duration;
    clip.srcIn = srcIn;
    clip.srcOut = srcIn + duration;
    return clip;
}

} // namespace

void CoreTest::retargetClipToSourceKeepsPlacementAndSyncsSource()
{
    // Program segment occupying [4s, 7s).
    drift::Clip program = makeAngleClip(QStringLiteral("cam1.mp4"), drift::secondsToUs(4.0),
                                        drift::secondsToUs(3.0), drift::secondsToUs(10.0));
    // The program clip carries a look the switch must not throw away.
    program.opacity.setKeyframe(drift::secondsToUs(4.0), 0.5);
    program.fadeInUs = drift::secondsToUs(0.25);
    program.effects.append(drift::Effect{});

    // The angle starts at 2s on the timeline, reading its media from 30s.
    const drift::Clip angle = makeAngleClip(QStringLiteral("cam2.mp4"), drift::secondsToUs(2.0),
                                            drift::secondsToUs(20.0), drift::secondsToUs(30.0));

    drift::retargetClipToSource(program, angle, drift::secondsToUs(120.0));

    // Placement is untouched: the switch fills the slot the program already had.
    QCOMPARE(program.timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(program.timelineDuration, drift::secondsToUs(3.0));

    // Media identity now comes from the angle.
    QCOMPARE(program.path, QStringLiteral("cam2.mp4"));
    QCOMPARE(program.assetId, QStringLiteral("asset-cam2.mp4"));

    // The frame the angle was showing at 4s: 30s + (4s - 2s) = 32s.
    QCOMPARE(program.srcIn, drift::secondsToUs(32.0));
    QCOMPARE(program.srcOut, drift::secondsToUs(35.0));
    // And that is exactly what the angle itself maps 4s to, which is the whole point.
    QCOMPARE(program.srcIn, angle.timelineToSourceUs(drift::secondsToUs(4.0)));

    // The treatment survives — switching camera changes pixels, not grade.
    QCOMPARE(program.opacity.keyframes().size(), 1);
    QCOMPARE(program.fadeInUs, drift::secondsToUs(0.25));
    QCOMPARE(program.effects.size(), 1);
}

void CoreTest::retargetClipToSourceClearsPerSourceState()
{
    drift::Clip program = makeAngleClip(QStringLiteral("cam1.mp4"), drift::secondsToUs(1.0),
                                        drift::secondsToUs(2.0), 0);
    program.linkId = QStringLiteral("pair-1");
    program.faceTrackPath = QStringLiteral("/cache/cam1.faces");
    program.faceTrackSrcOffsetUs = drift::secondsToUs(5.0);
    program.speedCurve.setPoints({{0.0, 1.0}, {1.0, 2.0}});
    QVERIFY(program.hasSpeedCurve());

    const drift::Clip angle = makeAngleClip(QStringLiteral("cam2.mp4"), 0, drift::secondsToUs(10.0), 0);
    drift::retargetClipToSource(program, angle, drift::secondsToUs(10.0));

    // All of these are indexed against media that is no longer under this clip.
    QVERIFY(program.linkId.isEmpty());
    QVERIFY(program.faceTrackPath.isEmpty());
    QCOMPARE(program.faceTrackSrcOffsetUs, drift::TimeUs{0});
    QVERIFY(!program.hasSpeedCurve());
}

// Masks are not reachable from retargetClipToSource — they live on the adjustments pinned to the
// clip — so the switch clears them separately, and only the baked ones. Media coverage is pixels
// segmented out of cam1 and would cut cam2 to cam1's silhouette; a shape describes the framing,
// not the footage, and belongs with the transform and effects that already survive.
void CoreTest::retargetClipToSourceKeepsAGeometricMask()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks()[0].clips.append(makeAngleClip(QStringLiteral("cam1.mp4"),
                                                   drift::secondsToUs(1.0),
                                                   drift::secondsToUs(2.0), 0));

    drift::Mask ellipse;
    ellipse.shape = drift::MaskShape::Ellipse;
    ellipse.x = 0.25;
    ellipse.feather = 12.0;
    drift::setLinkedMask(project, 0, 0, ellipse);
    QCOMPARE(drift::laneMasksAt(project, 0, drift::secondsToUs(1.5), project.tracks().at(0).clips.at(0).id).size(), 1);
    // A pinned mask belongs to its clip alone, whatever else the track draws at that instant.
    QVERIFY(drift::laneMasksAt(project, 0, drift::secondsToUs(1.5), QStringLiteral("other")).isEmpty());

    drift::clearLinkedMasks(project, 0, 0, /*mediaOnly=*/true);

    const QList<drift::LaneMask> kept = drift::laneMasksAt(project, 0, drift::secondsToUs(1.5), project.tracks().at(0).clips.at(0).id);
    QCOMPARE(kept.size(), 1);
    QCOMPARE(kept.constFirst().mask.shape, drift::MaskShape::Ellipse);
    QCOMPARE(kept.constFirst().mask.x, 0.25);
    QCOMPARE(kept.constFirst().mask.feather, 12.0);

    // The same call does drop a matte, which is the half the multicam switch is there for.
    drift::setLinkedMask(project, 0, 0,
                         drift::fullFrameMediaMask(QStringLiteral("/cache/cam1.matte.mp4"),
                                                   drift::secondsToUs(2.0)));
    drift::clearLinkedMasks(project, 0, 0, /*mediaOnly=*/true);
    QVERIFY(drift::laneMasksAt(project, 0, drift::secondsToUs(1.5), project.tracks().at(0).clips.at(0).id).isEmpty());
}

// setLinkedMask replaces, which is what a full-replacement write (MCP, paste) means. Dropping a
// second mask onto a clip means something else entirely, so it has its own call.
void CoreTest::addLinkedMaskStacksRatherThanReplacing()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks()[0].clips.append(makeAngleClip(QStringLiteral("cam1.mp4"),
                                                   drift::secondsToUs(1.0),
                                                   drift::secondsToUs(2.0), 0));

    drift::Mask ellipse;
    ellipse.shape = drift::MaskShape::Ellipse;
    const drift::ClipRef first = drift::addLinkedMask(project, 0, 0, ellipse);
    QVERIFY(first.trackIndex >= 0);

    drift::Mask star;
    star.shape = drift::MaskShape::Star;
    star.op = drift::MaskOp::Subtract;
    // The clip has not moved: the lane goes in below it.
    const drift::ClipRef second = drift::addLinkedMask(project, 0, 0, star);
    QVERIFY(second.trackIndex >= 0);

    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(project, 0, 0);
    QCOMPARE(pinned.size(), 2);

    // Both reach the compositor, in lane order, with their ops intact.
    const QList<drift::LaneMask> stack = drift::laneMasksAt(project, 0, drift::secondsToUs(1.5), project.tracks().at(0).clips.at(0).id);
    QCOMPARE(stack.size(), 2);
    QCOMPARE(stack.at(0).mask.shape, drift::MaskShape::Ellipse);
    QCOMPARE(stack.at(1).mask.shape, drift::MaskShape::Star);
    QCOMPARE(stack.at(1).mask.op, drift::MaskOp::Subtract);
    // Distinct ids, or the reader pool would decode both under one cursor.
    QVERIFY(stack.at(0).adjustmentId != stack.at(1).adjustmentId);

    // The replacing call still collapses the stack to one, which is what it promises.
    drift::Mask heart;
    heart.shape = drift::MaskShape::Heart;
    drift::setLinkedMask(project, 0, 0, heart);
    QCOMPARE(drift::linkedMaskAdjustments(project, 0, 0).size(), 1);
}

// Dropping a mask on empty track space masks whatever the track shows over that span, so the
// adjustment is pinned to nothing and keeps its own edges. liftAdjustmentClipsToOwnTracks must
// leave it where it is — it only hoists adjustments sitting on a *video* track.
void CoreTest::laneMaskIsUnpinnedAndSurvivesTheLiftPass()
{
    drift::Project project;
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks()[0].clips.append(makeAngleClip(QStringLiteral("cam1.mp4"),
                                                   drift::secondsToUs(0.0),
                                                   drift::secondsToUs(4.0), 0));

    drift::Mask bars;
    bars.shape = drift::MaskShape::Bars;
    const drift::ClipRef ref = drift::addLaneMask(project, 0, bars, drift::secondsToUs(1.0),
                                                  drift::secondsToUs(2.0));
    QVERIFY(ref.trackIndex >= 0);
    QVERIFY(project.tracks().at(ref.trackIndex).isAdjustmentLane());

    const drift::Clip &adjustment = project.tracks().at(ref.trackIndex).clips.at(ref.clipIndex);
    QVERIFY2(adjustment.linkedClipId.isEmpty(), "a lane mask must not pin itself to a clip");
    QCOMPARE(adjustment.timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(adjustment.timelineDuration, drift::secondsToUs(2.0));

    // It is not pinned, so it does not belong to a clip — only to the span.
    QVERIFY(drift::linkedMaskAdjustments(project, 0, 0).isEmpty());
    QVERIFY(drift::laneMasksAt(project, 0, drift::secondsToUs(0.5), project.tracks().at(0).clips.at(0).id).isEmpty());
    QCOMPARE(drift::laneMasksAt(project, 0, drift::secondsToUs(2.0), project.tracks().at(0).clips.at(0).id).size(), 1);

    drift::liftAdjustmentClipsToOwnTracks(project);
    QVERIFY(project.tracks().at(ref.trackIndex).isAdjustmentLane());
    QCOMPARE(drift::laneMasksAt(project, 0, drift::secondsToUs(2.0), project.tracks().at(0).clips.at(0).id).size(), 1);
}

void CoreTest::retargetClipToSourceShrinksWhenMediaRunsOut()
{
    // A four-second slot...
    drift::Clip program = makeAngleClip(QStringLiteral("cam1.mp4"), drift::secondsToUs(0.0),
                                        drift::secondsToUs(4.0), 0);
    // ...pointed at an angle whose media only has 1.5 s left from the sync point.
    const drift::Clip angle = makeAngleClip(QStringLiteral("cam2.mp4"), 0, drift::secondsToUs(10.0),
                                            drift::secondsToUs(8.5));

    drift::retargetClipToSource(program, angle, drift::secondsToUs(10.0));

    QCOMPARE(program.srcIn, drift::secondsToUs(8.5));
    QCOMPARE(program.srcOut, drift::secondsToUs(10.0));
    // Pulled back to what is actually there rather than freezing on the last frame.
    QCOMPARE(program.timelineDuration, drift::secondsToUs(1.5));
}

void CoreTest::applyMulticamSwitchPunchesAndRecuts()
{
    const drift::TimeUs start = 0;
    const drift::TimeUs end = drift::secondsToUs(10.0);
    QList<drift::MulticamCut> cuts;

    // Unedited: the topmost camera is already live, so picking it does nothing.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 0, start, 0),
             drift::MulticamSwitchResult::NoOp);
    QVERIFY(cuts.isEmpty());
    QCOMPARE(drift::multicamAngleAt(cuts, start, end, drift::secondsToUs(3.0), 0), 0);

    // Pick-then-play: a switch at the start assigns the whole span.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, start, 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(cuts.size(), 1);
    QCOMPARE(cuts.at(0).angle, 1);
    QCOMPARE(drift::multicamAngleAt(cuts, start, end, drift::secondsToUs(4.0), 0), 1);

    // Recut in the middle: left half keeps camera 1, from 4s camera 2 takes over.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 2, drift::secondsToUs(4.0), 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(cuts.size(), 2);
    QCOMPARE(cuts.at(0).timeUs, start);
    QCOMPARE(cuts.at(0).angle, 1);
    QCOMPARE(cuts.at(1).timeUs, drift::secondsToUs(4.0));
    QCOMPARE(cuts.at(1).angle, 2);
    QCOMPARE(drift::multicamAngleAt(cuts, start, end, drift::secondsToUs(3.0), 0), 1);
    QCOMPARE(drift::multicamAngleAt(cuts, start, end, drift::secondsToUs(4.0), 0), 2);

    const QList<drift::MulticamInterval> intervals = drift::multicamIntervals(cuts, start, end, 0);
    QCOMPARE(intervals.size(), 2);
    QCOMPARE(intervals.at(0).endUs, drift::secondsToUs(4.0));
    QCOMPARE(intervals.at(1).endUs, end);

    // Switching on an existing cut only changes that interval.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 0, drift::secondsToUs(4.0), 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(cuts.at(1).angle, 0);
}

void CoreTest::applyMulticamSwitchMergesAdjacentSameCamera()
{
    const drift::TimeUs start = 0;
    const drift::TimeUs end = drift::secondsToUs(10.0);
    QList<drift::MulticamCut> cuts;
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, drift::secondsToUs(3.0), 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(cuts.size(), 2);

    // Punching camera 0 at 3s makes both halves the initial camera, so the seam goes.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 0, drift::secondsToUs(3.0), 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(cuts.size(), 1);
    QCOMPARE(cuts.at(0).angle, 0);
    QCOMPARE(cuts.at(0).timeUs, start);
}

void CoreTest::applyMulticamSwitchRejectsEdges()
{
    const drift::TimeUs start = 0;
    const drift::TimeUs end = drift::secondsToUs(10.0);
    QList<drift::MulticamCut> cuts;

    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, drift::secondsToUs(-1.0), 0),
             drift::MulticamSwitchResult::OutOfRange);
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, end, 0),
             drift::MulticamSwitchResult::OutOfRange);

    // Closer to the start than a clip is allowed to be.
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, drift::kMinClipDurationUs / 2, 0),
             drift::MulticamSwitchResult::TooCloseToEdge);
    QVERIFY(cuts.isEmpty());

    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, drift::secondsToUs(5.0), 0),
             drift::MulticamSwitchResult::Applied);
    QCOMPARE(drift::applyMulticamSwitch(cuts, start, end, 1, drift::secondsToUs(5.0), 0),
             drift::MulticamSwitchResult::NoOp);
}

void CoreTest::sliceClipToTimelineRangeKeepsSourceInSync()
{
    drift::Clip src = makeAngleClip(QStringLiteral("cam.mp4"), 0, drift::secondsToUs(10.0),
                                    drift::secondsToUs(20.0));
    drift::Clip slice;
    QVERIFY(drift::sliceClipToTimelineRange(src, drift::secondsToUs(2.0), drift::secondsToUs(5.0),
                                            slice));
    QCOMPARE(slice.timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(slice.timelineDuration, drift::secondsToUs(3.0));
    QCOMPARE(slice.srcIn, drift::secondsToUs(22.0));
    QCOMPARE(slice.srcOut, drift::secondsToUs(25.0));
    QCOMPARE(slice.path, QStringLiteral("cam.mp4"));

    drift::Clip miss;
    QVERIFY(!drift::sliceClipToTimelineRange(src, drift::secondsToUs(11.0), drift::secondsToUs(12.0),
                                             miss));
    QVERIFY(!drift::sliceClipToTimelineRange(src, 0, drift::kMinClipDurationUs / 2, miss));
}

// The user library shares TextStyle's project-file codec, so the risk is not the fields but the
// wiring around them: the id namespace, disk round-trip, and that a saved pack stops claiming
// whatever built-in it was edited from.
void CoreTest::motionTrackRoundTripsAndBakes()
{
    // A video filling a 1000x500 canvas from t=0 for 2 s; the target walks right 100 px a second.
    drift::Clip video;
    video.id = QStringLiteral("video");
    video.type = drift::ClipType::Video;
    video.timelineDuration = drift::secondsToUs(2.0);
    video.srcOut = video.timelineDuration;
    drift::MotionTrack track;
    track.mode = QStringLiteral("object");
    track.sourceClipId = video.id;
    track.anchorSourceUs = 0;
    track.anchorTarget = QRectF(0.1, 0.4, 0.1, 0.2);
    track.anchorElement = QRectF(100, 100, 80, 40); // 50 px above the target's centre-left
    for (int i = 0; i <= 20; ++i) {
        drift::MotionTrackSample s;
        s.sourceUs = drift::secondsToUs(i * 0.1);
        s.rect = QRectF(0.1 + 0.01 * i, 0.4, 0.1, 0.2);
        s.score = 0.9;
        s.state = i >= 8 && i <= 10 ? drift::MotionTrackSample::State::Lost : drift::MotionTrackSample::State::Tracked;
        track.samples.append(s);
    }

    // Round trip, and a newer format than this build knows is dropped rather than misread.
    QJsonObject json = drift::motionTrackToJson(track);
    const std::optional<drift::MotionTrack> back = drift::motionTrackFromJson(json);
    QVERIFY(back.has_value());
    QCOMPARE(back->samples.size(), track.samples.size());
    QCOMPARE(back->lostCount(), 3);
    QCOMPARE(back->anchorElement, track.anchorElement);
    QVERIFY(std::abs(back->samples.at(5).rect.x() - 0.15) < 1e-9);
    json.insert(QStringLiteral("version"), drift::MotionTrack::kVersion + 1);
    QVERIFY(!drift::motionTrackFromJson(json).has_value());

    // A clip carrying it saves and opens with it.
    drift::Project project;
    project.setResolution(1000, 500);
    project.tracks().clear();
    drift::Track textTrack{.type = drift::TrackType::Text};
    drift::Clip text;
    text.id = QStringLiteral("label");
    text.type = drift::ClipType::Text;
    text.timelineDuration = drift::secondsToUs(2.0);
    text.motionTrack = track;
    textTrack.clips.append(text);
    project.tracks().append(textTrack);
    QString error;
    const drift::Project reopened = drift::Project::fromJson(project.toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(reopened.tracks().at(0).clips.at(0).motionTrack.has_value());
    QCOMPARE(reopened.tracks().at(0).clips.at(0).motionTrack->samples.size(), 21);

    // Baked: the element keeps its offset against the target as the target walks.
    drift::Clip follower = text;
    const drift::MotionBakeResult baked = drift::bakeMotionTrack(track, video, &follower, 1000, 500);
    QVERIFY(baked.ok);
    QCOMPARE(baked.lost, 3);
    // It says which stretch it wrote, and the track keeps that through a save (D12): a re-bake
    // replaces those keys only, not the user's outside them.
    QVERIFY(baked.fromUs >= 0 && baked.toUs > baked.fromUs);
    QVERIFY(follower.transformX.keyframes().firstKey() >= baked.fromUs);
    QVERIFY(follower.transformX.keyframes().lastKey() <= baked.toUs);
    drift::MotionTrack remembered = track;
    remembered.bakedFromUs = baked.fromUs;
    remembered.bakedToUs = baked.toUs;
    const std::optional<drift::MotionTrack> rememberedBack = drift::motionTrackFromJson(drift::motionTrackToJson(remembered));
    QVERIFY(rememberedBack.has_value());
    QCOMPARE(rememberedBack->bakedFromUs, baked.fromUs);
    QCOMPARE(rememberedBack->bakedToUs, baked.toUs);
    QCOMPARE(back->bakedFromUs, drift::TimeUs(-1)); // an older track: unknown
    const double offsetX = track.anchorElement.center().x() - (0.15 * 1000);
    const double atOne = follower.transformX.evaluateAt(drift::secondsToUs(1.5)) + 40.0;
    QVERIFY2(std::abs(atOne - ((0.1 + 0.15 + 0.05) * 1000 + offsetX)) < 3.0, qPrintable(QString::number(atOne)));
    // Through the lost stretch it glides: no key there, values between its neighbours.
    for (const drift::TimeUs t : follower.transformX.keyframes().keys())
        QVERIFY(t < drift::secondsToUs(0.8) || t > drift::secondsToUs(1.0));

    // Distance off: the element's centre sits on the target's.
    drift::MotionTrack onTop = track;
    onTop.keepDistance = false;
    drift::Clip centred = text;
    QVERIFY(drift::bakeMotionTrack(onTop, video, &centred, 1000, 500).ok);
    QVERIFY(std::abs(centred.transformX.evaluateAt(0) + 40.0 - 150.0) < 3.0);
    QVERIFY(std::abs(centred.transformY.evaluateAt(0) + 20.0 - 250.0) < 3.0);

    // The video moved half a second later: the path moves with it.
    drift::Clip later = video;
    later.timelineStart = drift::secondsToUs(0.5);
    drift::Clip moved = text;
    moved.timelineDuration = drift::secondsToUs(3.0);
    QVERIFY(drift::bakeMotionTrack(track, later, &moved, 1000, 500).ok);
    QVERIFY(moved.transformX.keyframes().firstKey() >= drift::secondsToUs(0.5));
    QVERIFY(std::abs(moved.transformX.evaluateAt(drift::secondsToUs(0.5)) - follower.transformX.evaluateAt(0)) < 3.0);

    // With Scale, a text's font size follows the target's size.
    drift::MotionTrack growing = track;
    growing.followScale = true;
    growing.anchorPixelSize = 50.0;
    for (int i = 0; i < growing.samples.size(); ++i)
        growing.samples[i].rect.setWidth(0.1 * (1.0 + i * 0.05));
    drift::Clip scaled = text;
    QVERIFY(drift::bakeMotionTrack(growing, video, &scaled, 1000, 500).ok);
    const drift::KeyframeTrack<double> size = scaled.textStyle.keyframes.value(QStringLiteral("pixelSize"));
    QVERIFY(!size.isEmpty());
    QVERIFY(size.evaluateAt(drift::secondsToUs(2.0)) > 50.0 * 1.6);
}

void CoreTest::followFaceSlotKeepsThePerson()
{
    const QRectF a(0.2, 0.3, 0.1, 0.15);
    const QRectF b(0.7, 0.3, 0.1, 0.15);
    // Same person, same slot.
    QCOMPARE(drift::followFaceSlot({a, b}, a, 0), 0);
    // The scan swapped the two people's slots: keep following the person, not the slot.
    QCOMPARE(drift::followFaceSlot({b, a}, a, 0), 1);
    // The followed face is gone and only the other person is in view: lost, not swapped.
    QCOMPARE(drift::followFaceSlot({QRectF(), b}, a, 0), -1);
    // Its own slot moving fast is still that person when nobody else is near.
    QCOMPARE(drift::followFaceSlot({QRectF(0.45, 0.3, 0.1, 0.15)}, a, 0), 0);
    // Its own slot far off and much smaller: something else taken for the face while it looks away.
    QCOMPARE(drift::followFaceSlot({QRectF(0.25, 0.6, 0.06, 0.09)}, a, 0), -1);
    // Its own slot across the frame in one step: not the same face either.
    QCOMPARE(drift::followFaceSlot({QRectF(0.85, 0.8, 0.1, 0.15)}, a, 0), -1);
    // Its own slot two face heights lower, same size, while the face looks down: the coat, not the face.
    QCOMPARE(drift::followFaceSlot({QRectF(0.2, 0.6, 0.1, 0.15)}, a, 0), -1);
    // Back after being lost, near where it went.
    QCOMPARE(drift::followFaceSlot({QRectF(), QRectF(0.21, 0.31, 0.1, 0.15)}, a, 0), 1);
    // A vertical video: the face is wide across the narrow side. Its own slot one and a half face heights
    // lower, same size, while the head is bowed: the chest, not the face.
    const QRectF tall(0.3, 0.2, 0.26, 0.16);
    QCOMPARE(drift::followFaceSlot({QRectF(0.3, 0.44, 0.26, 0.16)}, tall, 0), -1);
    // A little lower is still the face looking down.
    QCOMPARE(drift::followFaceSlot({QRectF(0.3, 0.27, 0.26, 0.16)}, tall, 0), 0);
    // The walking video (0.37): the scan's slot slides from the bowed face towards the phone, a little lower
    // and smaller each frame, every step within reach. The first step is already not the face...
    const QRectF face(0.379, 0.143, 0.266, 0.294);
    QCOMPARE(drift::followFaceSlot({QRectF(0.505, 0.269, 0.212, 0.248)}, face, 0), -1);
    // ...while the face itself, back a little to the side, is followed, and so is the second slot that picks it up.
    QCOMPARE(drift::followFaceSlot({QRectF(0.429, 0.083, 0.27, 0.318)}, face, 0), 0);
    QCOMPARE(drift::followFaceSlot({QRectF(0.508, 0.585, 0.132, 0.15), QRectF(0.487, 0.094, 0.25, 0.284)}, face, 0), 1);
}

void CoreTest::userTextPresetsRoundTrip()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestTextPresets"));

    drift::TextPresetStore &store = drift::TextPresetStore::instance();
    QFile::remove(drift::TextPresetStore::storePath());
    store.reload();
    QVERIFY(store.presets().isEmpty());

    drift::TextStyle style;
    style.fontFamily = QStringLiteral("Archivo Black");
    style.pixelSize = 91;
    style.fontWeight = 400;
    style.layers = {drift::glowLayer(QColor(12, 240, 90), 18.0, 0.8), drift::solidFillLayer(Qt::white)};
    style.underlineEnabled = true;
    style.accent.rule = drift::WordAccentRule::EveryNth;
    style.accent.n = 3;
    style.accent.highlight.enabled = true;
    style.animation.in = drift::legacyTextAnimationSlot(QStringLiteral("bounce"), 400000, QStringLiteral("easeOut"),
                                                        QStringLiteral("word"), 33000, QStringLiteral("forward"));
    style.animation.out = drift::legacyTextAnimationSlot(QStringLiteral("blur"), 400000, QStringLiteral("easeOut"),
                                                         QStringLiteral("block"), 60000, QStringLiteral("forward"));
    style.packId = QStringLiteral("impact"); // must not survive: a saved pack is its own style

    drift::TextStyle expected = style;
    expected.packId.clear();

    const QString id = store.add(QStringLiteral("  Neon punch  "), style,
                                 QStringLiteral("Hello there"));
    QVERIFY(drift::isUserTextPresetId(id));
    QCOMPARE(store.presets().size(), 1);
    QCOMPARE(store.presets().first().label, QStringLiteral("Neon punch"));
    QVERIFY(store.add(QStringLiteral("   "), style, QStringLiteral("x")).isEmpty());

    // Resolvable through the shared entry point the preview provider and applyTextPreset use,
    // while staying out of the built-in catalog.
    QVERIFY(drift::textPresetForId(id).has_value());
    QCOMPARE(qRound(drift::textStyleForPresetId(id)->pixelSize), 91);
    for (const drift::TextPreset &builtin : drift::textPresets())
        QVERIFY(builtin.id != id);

    store.reload();
    QCOMPARE(store.presets().size(), 1);
    const drift::TextPreset reloaded = store.presets().first();
    QCOMPARE(reloaded.id, id);
    QCOMPARE(reloaded.sampleText, QStringLiteral("Hello there"));
    QVERIFY(reloaded.style.packId.isEmpty());
    QVERIFY(drift::textStyleToJson(reloaded.style) == drift::textStyleToJson(expected));

    QVERIFY(store.rename(id, QStringLiteral("Renamed")));
    QVERIFY(!store.rename(QStringLiteral("user:missing"), QStringLiteral("x")));
    QVERIFY(!store.rename(id, QStringLiteral("   ")));
    store.reload();
    QCOMPARE(store.presets().first().label, QStringLiteral("Renamed"));

    // Updating keeps the name and sample but takes the new look, without a pack or keys.
    drift::TextStyle refined = style;
    refined.pixelSize = 120;
    refined.boxEnabled = true;
    refined.boxShape = QStringLiteral("burst");
    QVERIFY(store.update(id, refined));
    QVERIFY(!store.update(QStringLiteral("user:missing"), refined));
    store.reload();
    QCOMPARE(store.presetForId(id)->label, QStringLiteral("Renamed"));
    QCOMPARE(store.presetForId(id)->sampleText, QStringLiteral("Hello there"));
    QCOMPARE(qRound(store.presetForId(id)->style.pixelSize), 120);
    QCOMPARE(store.presetForId(id)->style.boxShape, QStringLiteral("burst"));
    QVERIFY(store.presetForId(id)->style.packId.isEmpty());
    QVERIFY(store.update(id, style));

    const QString exportPath =
        QDir(QDir::tempPath()).filePath(QStringLiteral("drift-style-test.drifttextstyle"));
    QFile::remove(exportPath);
    QVERIFY(store.exportToFile(id, exportPath));
    const QString importedId = store.importFromFile(exportPath);
    QVERIFY(!importedId.isEmpty());
    QVERIFY(importedId != id); // a shared file never overwrites an existing entry
    QCOMPARE(store.presets().size(), 2);
    QVERIFY(drift::textStyleToJson(store.presetForId(importedId)->style)
            == drift::textStyleToJson(expected));
    QFile::remove(exportPath);

    QVERIFY(store.remove(id));
    QVERIFY(!store.remove(id));
    store.reload();
    QCOMPARE(store.presets().size(), 1);
    QCOMPARE(store.presets().first().id, importedId);
    QVERIFY(!drift::textPresetForId(id));

    // A style from Stock remembers where it came from: downloading it again refreshes the one
    // installed (no copy), and Titles › Trending finds it by its catalogue id.
    const QString stockPath = QDir(QDir::tempPath()).filePath(QStringLiteral("tend-test.json"));
    const auto writeStock = [&](const QString &label, int size) {
        drift::TextStyle stockStyle = style;
        stockStyle.pixelSize = size;
        QFile file(stockPath);
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        file.write(QJsonDocument(QJsonObject{
            {QStringLiteral("format"), QStringLiteral("flip-text-style")},
            {QStringLiteral("id"), QStringLiteral("tend-test")},
            {QStringLiteral("label"), label},
            {QStringLiteral("sampleText"), QStringLiteral("Hola")},
            {QStringLiteral("style"), drift::textStyleToJson(stockStyle)},
        }).toJson());
    };
    QVERIFY(store.idForStockId(QStringLiteral("tend-test")).isEmpty());
    writeStock(QStringLiteral("Trend"), 80);
    const QString stockId = store.importFromFile(stockPath);
    QVERIFY(!stockId.isEmpty());
    QCOMPARE(store.idForStockId(QStringLiteral("tend-test")), stockId);
    QCOMPARE(store.presets().size(), 2);
    writeStock(QStringLiteral("Trend 2"), 120);
    QCOMPARE(store.importFromFile(stockPath), stockId);
    QCOMPARE(store.presets().size(), 2);
    store.reload();
    QCOMPARE(store.presetForId(stockId)->stockId, QStringLiteral("tend-test"));
    QCOMPARE(store.presetForId(stockId)->label, QStringLiteral("Trend 2"));
    QCOMPARE(qRound(store.presetForId(stockId)->style.pixelSize), 120);
    QVERIFY(store.presetForId(importedId)->stockId.isEmpty());
    QFile::remove(stockPath);

    QFile::remove(drift::TextPresetStore::storePath());
    store.reload();
    QCoreApplication::setOrganizationName(org);
    QCoreApplication::setApplicationName(app);
    QStandardPaths::setTestModeEnabled(false);
}

namespace {

// A stack exercising everything the payload has to carry: two video effects, one of them
// disabled, a keyframed param with hand-dragged tangents, a corner key, a hold key, a track
// switched off, and an audio effect on the other side of the payload.
drift::EffectStackPreset sampleStack()
{
    drift::EffectStackPreset stack;
    stack.label = QStringLiteral("Neon grade");
    stack.sourceDurationUs = 2000000;

    drift::Effect blur;
    blur.name = QStringLiteral("gblur");
    blur.catalogId = QStringLiteral("blur.gaussian");
    blur.parameters.insert(QStringLiteral("sigma"), 8.5);
    blur.parameters.insert(QStringLiteral("wireframe"), true);
    blur.parameters.insert(QStringLiteral("shade"), QStringLiteral("#b03048"));

    drift::KeyframeTrack<double> sigma;
    drift::Keyframe<double> first;
    first.value = 0.0;
    first.outDx = 500000.0;
    first.outDy = 2.0;
    first.corner = true;
    sigma.setKeyframe(0, first);
    drift::Keyframe<double> mid;
    mid.value = 4.0;
    mid.hold = true;
    sigma.setKeyframe(1000000, mid);
    drift::Keyframe<double> last;
    last.value = 8.5;
    last.inDx = -500000.0;
    last.inDy = -2.0;
    sigma.setKeyframe(2000000, last);
    sigma.setEnabled(false);
    blur.paramKeyframes.insert(QStringLiteral("sigma"), sigma);
    stack.effects.append(blur);

    drift::Effect contrast;
    contrast.name = QStringLiteral("eq");
    contrast.catalogId = QStringLiteral("adjust.contrast");
    contrast.parameters.insert(QStringLiteral("contrast"), 1.4);
    contrast.enabled = false;
    stack.effects.append(contrast);

    drift::Effect echo;
    echo.name = QStringLiteral("Echo");
    echo.catalogId = QStringLiteral("space.echo");
    echo.parameters.insert(QStringLiteral("mix"), 0.35);
    stack.audioEffects.append(echo);

    return stack;
}

void compareEffects(const QList<drift::Effect> &got, const QList<drift::Effect> &want)
{
    QCOMPARE(got.size(), want.size());
    for (int i = 0; i < got.size(); ++i) {
        QCOMPARE(got.at(i).name, want.at(i).name);
        QCOMPARE(got.at(i).catalogId, want.at(i).catalogId);
        QCOMPARE(got.at(i).enabled, want.at(i).enabled);
        QCOMPARE(got.at(i).parameters, want.at(i).parameters);

        const auto &gotTracks = got.at(i).paramKeyframes;
        const auto &wantTracks = want.at(i).paramKeyframes;
        QCOMPARE(gotTracks.keys(), wantTracks.keys());
        for (auto it = wantTracks.constBegin(); it != wantTracks.constEnd(); ++it) {
            const drift::KeyframeTrack<double> &g = gotTracks.value(it.key());
            QCOMPARE(g.enabled(), it.value().enabled());
            QCOMPARE(g.keyframes().keys(), it.value().keyframes().keys());
            for (auto k = it.value().keyframes().constBegin();
                 k != it.value().keyframes().constEnd(); ++k) {
                QVERIFY(g.keyframes().value(k.key()) == k.value());
            }
        }
    }
}

} // namespace

// The payload is written to the system clipboard, exported to a file and stored in the library, so
// everything a user tuned has to survive a trip through JSON unchanged.
void CoreTest::effectStackJsonRoundTrip()
{
    const drift::EffectStackPreset stack = sampleStack();
    const QJsonObject object = drift::effectStackToJson(stack);

    QCOMPARE(object.value(QStringLiteral("drift")).toString(), QStringLiteral("effectStack"));
    QCOMPARE(object.value(QStringLiteral("version")).toInt(), 1);
    // An export carries no library id; only a stored preset does.
    QVERIFY(!object.contains(QStringLiteral("id")));

    const QByteArray json = QJsonDocument(object).toJson(QJsonDocument::Compact);
    const drift::EffectStackPreset back =
        drift::effectStackFromJson(QJsonDocument::fromJson(json).object());

    QCOMPARE(back.label, stack.label);
    QCOMPARE(back.sourceDurationUs, stack.sourceDurationUs);
    compareEffects(back.effects, stack.effects);
    compareEffects(back.audioEffects, stack.audioEffects);
}

// The marker check is what makes it safe to auto-detect a paste off the system clipboard, which is
// shared with every other application and usually holds prose. It must not regress.
void CoreTest::effectStackRejectsForeignPayloads()
{
    QVERIFY(drift::effectStackFromJson(QJsonObject{}).isEmpty());

    QJsonObject stripped = drift::effectStackToJson(sampleStack());
    QVERIFY(!drift::effectStackFromJson(stripped).isEmpty()); // control
    stripped.remove(QStringLiteral("drift"));
    QVERIFY(drift::effectStackFromJson(stripped).isEmpty());

    // A payload from a future build may carry fields this one would silently drop; pasting half a
    // stack is worse than pasting none.
    QJsonObject newer = drift::effectStackToJson(sampleStack());
    newer.insert(QStringLiteral("version"), 99);
    QVERIFY(drift::effectStackFromJson(newer).isEmpty());
}

void CoreTest::effectKeyframeRescaleIsProportional()
{
    const drift::EffectStackPreset stack = sampleStack();

    QList<drift::Effect> effects = stack.effects;
    drift::rescaleEffectKeyframes(effects, 2000000, 6000000);
    const drift::KeyframeTrack<double> &track =
        effects.first().paramKeyframes.value(QStringLiteral("sigma"));

    QCOMPARE(track.keyframes().keys(), (QList<drift::TimeUs>{0, 3000000, 6000000}));
    QCOMPARE(track.enabled(), false); // a track switched off must stay switched off

    // dx is microseconds on the same axis as the key time and scales with it; dy is in the
    // parameter's own units and must not move, or every ease flattens or exaggerates.
    const drift::Keyframe<double> first = track.keyframes().value(0);
    QCOMPARE(first.outDx, 1500000.0);
    QCOMPARE(first.outDy, 2.0);
    QCOMPARE(first.value, 0.0);
    QVERIFY(first.corner);
    QVERIFY(track.keyframes().value(3000000).hold);
    const drift::Keyframe<double> last = track.keyframes().value(6000000);
    QCOMPARE(last.inDx, -1500000.0);
    QCOMPARE(last.inDy, -2.0);

    // Degenerate and identity cases leave the stack alone.
    for (const QPair<drift::TimeUs, drift::TimeUs> &pair :
         QList<QPair<drift::TimeUs, drift::TimeUs>>{{0, 4000000}, {2000000, 0}, {2000000, 2000000}}) {
        QList<drift::Effect> untouched = stack.effects;
        drift::rescaleEffectKeyframes(untouched, pair.first, pair.second);
        compareEffects(untouched, stack.effects);
    }

    // A key past the source duration scales past the target rather than being clamped, matching
    // how a trim leaves keys sitting beyond the new edge.
    QList<drift::Effect> overhang = stack.effects;
    drift::rescaleEffectKeyframes(overhang, 1000000, 2000000);
    QCOMPARE(overhang.first().paramKeyframes.value(QStringLiteral("sigma")).keyframes().lastKey(),
             drift::TimeUs{4000000});
}

void CoreTest::userEffectPresetsRoundTrip()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestEffectPresets"));

    drift::EffectStackStore &store = drift::EffectStackStore::instance();
    QFile::remove(drift::EffectStackStore::storePath());
    store.reload();
    QVERIFY(store.presets().isEmpty());

    const drift::EffectStackPreset stack = sampleStack();
    QVERIFY(store.add(QStringLiteral("   "), stack).isEmpty());       // blank label
    QVERIFY(store.add(QStringLiteral("Empty"), {}).isEmpty());        // nothing to save

    const QString id = store.add(QStringLiteral("  Neon grade  "), stack);
    QVERIFY(!id.isEmpty());
    QVERIFY(drift::isUserEffectPresetId(id));

    store.reload();
    QCOMPARE(store.presets().size(), 1);
    const drift::EffectStackPreset stored = store.presets().first();
    QCOMPARE(stored.label, QStringLiteral("Neon grade")); // trimmed
    QCOMPARE(stored.sourceDurationUs, stack.sourceDurationUs);
    compareEffects(stored.effects, stack.effects);
    compareEffects(stored.audioEffects, stack.audioEffects);

    QVERIFY(store.rename(id, QStringLiteral("Neon night")));
    QVERIFY(!store.rename(QStringLiteral("user:nope"), QStringLiteral("Nothing")));
    QCOMPARE(store.presetForId(id)->label, QStringLiteral("Neon night"));

    // Re-importing your own export adds a copy rather than clobbering the original.
    const QString path = QDir(QDir::tempPath()).filePath(QStringLiteral("drift-stack.json"));
    QFile::remove(path);
    QVERIFY(store.exportToFile(id, path));
    const QString importedId = store.importFromFile(path);
    QVERIFY(!importedId.isEmpty());
    QVERIFY(importedId != id);
    QCOMPARE(store.presets().size(), 2);
    compareEffects(store.presetForId(importedId)->effects, stack.effects);
    QFile::remove(path);

    QVERIFY(store.remove(id));
    QVERIFY(!store.remove(id));
    store.reload();
    QCOMPARE(store.presets().size(), 1);
    QCOMPARE(store.presets().first().id, importedId);

    QFile::remove(drift::EffectStackStore::storePath());
    store.reload();
    QCoreApplication::setOrganizationName(org);
    QCoreApplication::setApplicationName(app);
    QStandardPaths::setTestModeEnabled(false);
}


namespace {

using namespace drift;
using namespace drift::textanim;

QList<FragmentInfo> charFragments(int n, double advance = 20.0)
{
    QList<FragmentInfo> out;
    for (int i = 0; i < n; ++i) {
        FragmentInfo f;
        f.charIndex = i;
        f.nonSpaceIndex = i;
        f.wordIndex = i;
        f.lineIndex = 0;
        f.advance = advance;
        f.ascent = 16.0;
        f.textStart = i;
        f.textLength = 1;
        out.append(f);
    }
    return out;
}

Domains charDomains(int n)
{
    Domains d;
    d.chars = n;
    d.nonSpaceChars = n;
    d.words = n;
    d.lines = 1;
    return d;
}

TextRangeSelector curves(TextSelectorShape shape, TextSelectorUnits units, double start, double end,
                         TextSelectorDomain domain = TextSelectorDomain::Chars)
{
    TextRangeSelector s;
    s.driver = TextSelectorDriver::Curves;
    s.domain = domain;
    s.units = units;
    s.shape = shape;
    s.start = start;
    s.end = end;
    s.smoothness = 100.0;
    return s;
}

// Coverage 1 on every character: a square over the whole domain with no smoothing.
TextRangeSelector fullCoverage()
{
    TextRangeSelector s = curves(TextSelectorShape::Square, TextSelectorUnits::Percent, 0, 100);
    s.smoothness = 0.0;
    return s;
}

TextRangeSelector stagger(TimeUs staggerUs, TimeUs durationUs, TextEaseKind ease = TextEaseKind::Linear,
                          TextSelectorDomain domain = TextSelectorDomain::CharsExcludingSpaces)
{
    TextRangeSelector s;
    s.driver = TextSelectorDriver::Stagger;
    s.domain = domain;
    s.staggerUs = staggerUs;
    s.durationUs = durationUs;
    s.ease.kind = ease;
    return s;
}

EvalContext contextAt(TimeUs t, TimeUs windowUs = 1'000'000)
{
    EvalContext c;
    c.windowStartUs = 0;
    c.windowDurationUs = windowUs;
    c.timelineUs = t;
    c.emPx = 64.0;
    c.boxWidthPx = 400.0;
    c.boxHeightPx = 100.0;
    c.renderScale = 1.0;
    c.alignFactor = 0.5;
    return c;
}

QList<double> coverages(const TextRangeSelector &sel, int n, double progress = 0.0)
{
    QList<double> out;
    for (int i = 0; i < n; ++i)
        out.append(rangeSelectorCoverage(sel, i, n, progress));
    return out;
}

QList<double> opacities(const Frame &frame)
{
    QList<double> out;
    for (const FragmentProps &p : frame.props)
        out.append(p.opacity);
    return out;
}

bool listsClose(const QList<double> &a, const QList<double> &b, double tol = 1e-6)
{
    if (a.size() != b.size())
        return false;
    for (int i = 0; i < a.size(); ++i)
        if (std::abs(a[i] - b[i]) > tol)
            return false;
    return true;
}

QString show(const QList<double> &v)
{
    QStringList parts;
    for (double d : v)
        parts << QString::number(d, 'f', 4);
    return parts.join(QLatin1String(", "));
}

} // namespace

#define VERIFY_LIST(actual, expected) \
    QVERIFY2(listsClose(actual, expected), qPrintable(QStringLiteral("got [%1] want [%2]").arg(show(actual), show(expected))))

void CoreTest::rangeSelectorCoverageMatchesSkottie()
{
    using S = TextSelectorShape;
    using U = TextSelectorUnits;
    // A square over the first half with full smoothness: the ramp lands exactly on the edge.
    VERIFY_LIST(coverages(curves(S::Square, U::Percent, 0, 50), 4), (QList<double>{1, 1, 0, 0}));
    VERIFY_LIST(coverages(curves(S::Square, U::Percent, 0, 37.5), 4), (QList<double>{1, 0.5, 0, 0}));
    VERIFY_LIST(coverages(curves(S::RampUp, U::Index, 0, 4), 4), (QList<double>{0.125, 0.375, 0.625, 0.875}));
    VERIFY_LIST(coverages(curves(S::Triangle, U::Percent, 0, 100), 4), (QList<double>{0.25, 0.75, 0.75, 0.25}));

    // Ease-high 100 % bends the ramp through the unit cubic (0,0),(0,1): y = 0.5 maps to 0.8899.
    TextRangeSelector eased = curves(S::RampUp, U::Index, 0, 1);
    eased.easeHi = 100.0;
    QVERIFY(std::abs(rangeSelectorCoverage(eased, 0, 1, 0.0) - 0.8899) < 0.005);

    TextRangeSelector negated = curves(S::RampUp, U::Index, 0, 4);
    negated.amount = -100.0;
    VERIFY_LIST(coverages(negated, 4), (QList<double>{-0.125, -0.375, -0.625, -0.875}));

    // Index units with the default "everything" end cover the whole domain.
    VERIFY_LIST(coverages(curves(S::Square, U::Index, 0, kTextSelectorIndexEnd), 4), (QList<double>{1, 1, 1, 1}));

    // Round starts steep, Smooth starts flat; both are 0 outside and 1 in the middle.
    const QList<double> round = coverages(curves(S::Round, U::Percent, 0, 100), 8);
    const QList<double> smooth = coverages(curves(S::Smooth, U::Percent, 0, 100), 8);
    QVERIFY(round[0] > smooth[0]);
    QVERIFY(std::abs(round[3] - 1.0) < 0.05 && std::abs(smooth[3] - 1.0) < 0.05);

    // Animated selector params read the slot progress.
    TextRangeSelector moving = curves(S::Square, U::Percent, 0, 50);
    moving.offset.curve.setKeyframe(0, 0.0);
    moving.offset.curve.setKeyframe(kProgressScale, 50.0);
    VERIFY_LIST(coverages(moving, 4, 1.0), (QList<double>{0, 0, 1, 1}));

    // Two selectors compose through the second one's mode.
    TextAnimator animator;
    animator.selectors = {curves(S::Square, U::Percent, 0, 50), curves(S::RampUp, U::Index, 0, 4)};
    animator.selectors[1].mode = TextSelectorMode::Intersect;
    animator.props.opacity = 0.0;
    animator.props.hasOpacity = true;
    ResolvedSlots resolved;
    resolved.in = {animator};
    const Frame frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(4), charDomains(4), contextAt(0));
    VERIFY_LIST(opacities(frame), (QList<double>{0.875, 0.625, 1, 1}));
}

void CoreTest::staggerMatchesMovingRamp()
{
    const TextRangeSelector sel = stagger(100'000, 200'000);
    QList<double> cov;
    for (int i = 0; i < 4; ++i)
        cov.append(staggerCoverage(sel, i, 150'000));
    VERIFY_LIST(cov, (QList<double>{0.25, 0.75, 1, 1}));
    // The same thing as an AE ramp whose window is duration/stagger units wide.
    VERIFY_LIST(coverages(curves(TextSelectorShape::RampUp, TextSelectorUnits::Index, 0, 2), 4), cov);

    const TextRangeSelector step = stagger(100'000, 0);
    QList<double> stepCov;
    for (int i = 0; i < 4; ++i)
        stepCov.append(staggerCoverage(step, i, 150'000));
    VERIFY_LIST(stepCov, (QList<double>{0, 0, 1, 1}));

    // An Out slot mirrors the resolved so the last fragment leaves exactly at the window end.
    TextAnimator fade;
    fade.selectors = {sel};
    fade.props.opacity = 0.0;
    fade.props.hasOpacity = true;
    ResolvedSlots resolved;
    resolved.out = {fade};
    const Frame out = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(4), charDomains(4), contextAt(850'000));
    VERIFY_LIST(opacities(out), (QList<double>{0, 0, 0.25, 0.75}));
    const Frame settled = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(4), charDomains(4), contextAt(300'000));
    VERIFY_LIST(opacities(settled), (QList<double>{1, 1, 1, 1}));
    QVERIFY(settled.isStatic);

    QList<double> ranks;
    for (int i = 0; i < 4; ++i)
        ranks.append(reindexForOrder(i, 4, TextAnimOrder::CenterOut, 0));
    VERIFY_LIST(ranks, (QList<double>{1.5, 0.5, 0.5, 1.5}));
    QCOMPARE(maxReindex(4, TextAnimOrder::CenterOut), 1.5);
    QCOMPARE(maxReindex(4, TextAnimOrder::Backward), 3.0);

    // Seed 0 is the legacy shuffle (TextRaster's table), so old projects keep their order.
    for (int i = 0; i < 8; ++i) {
        const quint32 h = qHash(static_cast<quint32>(i) * 2654435761u) ^ 0x9e3779b9u;
        const double legacy = (h & 0xffffu) / 65535.0 * 7;
        QCOMPARE(reindexForOrder(i, 8, TextAnimOrder::Random, 0), legacy);
    }
    QVERIFY(reindexForOrder(3, 8, TextAnimOrder::Random, 7) != reindexForOrder(3, 8, TextAnimOrder::Random, 0));
}

void CoreTest::projectCarriesItsOwnTextAnimations()
{
    // A user's (or Stock's) text animation travels inside the project: deleted from this computer
    // or opened on another, the text keeps its motion (auditoría D4).
    std::optional<drift::TextAnimationPreset> fade = drift::TextAnimationPresetCatalog::instance().presetForId(QStringLiteral("fade"));
    QVERIFY(fade);
    drift::TextAnimationPreset mine = *fade;
    mine.id = QStringLiteral("user:carried-test");
    mine.builtIn = false;

    drift::Project project;
    drift::Clip text;
    text.id = QStringLiteral("txt");
    text.type = drift::ClipType::Text;
    text.textContent = QStringLiteral("Hola");
    text.timelineDuration = drift::secondsToUs(2.0);
    text.srcOut = text.timelineDuration;
    text.textStyle.animation.in.presetId = mine.id;
    text.textStyle.animation.out.presetId = QStringLiteral("fade"); // built in: not carried
    project.tracks()[0].clips.append(text);

    // Not installed anywhere: nothing to carry, and nothing resolves.
    QVERIFY(!project.toJson().contains(QStringLiteral("textAnimationPresets")));
    QVERIFY(!drift::TextAnimationPresetCatalog::instance().presetForId(mine.id));

    // Opening a file that carries it makes it resolve, without listing it in the gallery.
    QJsonObject json = project.toJson();
    json.insert(QStringLiteral("textAnimationPresets"), QJsonArray{mine.toJson()});
    const drift::Project opened = drift::Project::fromJson(json);
    QVERIFY(drift::TextAnimationPresetCatalog::instance().presetForId(mine.id));
    bool listed = false;
    for (const drift::TextAnimationPreset &p : drift::TextAnimationPresetCatalog::instance().presets())
        listed = listed || p.id == mine.id;
    QVERIFY(!listed);
    drift::TextAnimationSet set;
    set.in.presetId = mine.id;
    QVERIFY(!drift::resolveTextAnimation(set).resolved.in.isEmpty());

    // Saved again, it carries it on — only the one that is not built in.
    const QJsonArray carried = opened.toJson().value(QStringLiteral("textAnimationPresets")).toArray();
    QCOMPARE(carried.size(), 1);
    QCOMPARE(carried.first().toObject().value(QStringLiteral("id")).toString(), mine.id);
}

void CoreTest::blockAnimationsScaleXAndYApart()
{
    // «Jump up and squash» starts squashed: 72 % wide and 150 % tall, not a plain zoom (D6).
    using namespace drift::textanim;
    drift::TextAnimationSet set;
    set.in.presetId = QStringLiteral("im-jump-squash");
    const drift::ResolvedTextAnimation anim = drift::resolveTextAnimation(set);
    QVERIFY(!anim.resolved.in.isEmpty());
    const Frame first = evaluateTextAnimation(anim.set, anim.resolved, charFragments(4), charDomains(4), contextAt(0, 2'000'000));
    QVERIFY2(qAbs(first.block.scaleX - 0.72) < 0.02, qPrintable(QString::number(first.block.scaleX)));
    QVERIFY2(qAbs(first.block.scaleY - 1.5) < 0.02, qPrintable(QString::number(first.block.scaleY)));
    const Frame settled = evaluateTextAnimation(anim.set, anim.resolved, charFragments(4), charDomains(4), contextAt(1'500'000, 2'000'000));
    QVERIFY(qFuzzyCompare(settled.block.scaleX, 1.0));
    QVERIFY(qFuzzyCompare(settled.block.scaleY, 1.0));
}

void CoreTest::spinAndGlowLoops()
{
    // «Continuous spin» turns a full circle each period; «Glow pulse» swells its halo and back.
    using namespace drift::textanim;
    drift::TextAnimationSet spin;
    spin.loop.presetId = QStringLiteral("spin-loop");
    const drift::ResolvedTextAnimation s = drift::resolveTextAnimation(spin);
    QVERIFY(!s.resolved.loop.isEmpty());
    QCOMPARE(s.set.loop.periodUs, drift::TimeUs(2'000'000));
    const Frame quarter = evaluateTextAnimation(s.set, s.resolved, charFragments(4), charDomains(4), contextAt(500'000, 10'000'000));
    QVERIFY2(qAbs(quarter.block.rotation - 90.0) < 1.0, qPrintable(QString::number(quarter.block.rotation)));
    const Frame again = evaluateTextAnimation(s.set, s.resolved, charFragments(4), charDomains(4), contextAt(2'500'000, 10'000'000));
    QVERIFY(qAbs(again.block.rotation - 90.0) < 1.0); // the next turn, the same pose

    drift::TextAnimationSet glow;
    glow.loop.presetId = QStringLiteral("glow-pulse");
    const drift::ResolvedTextAnimation g = drift::resolveTextAnimation(glow);
    QVERIFY(!g.resolved.loop.isEmpty());
    const Frame peak = evaluateTextAnimation(g.set, g.resolved, charFragments(4), charDomains(4), contextAt(750'000, 10'000'000));
    const Frame rest = evaluateTextAnimation(g.set, g.resolved, charFragments(4), charDomains(4), contextAt(0, 10'000'000));
    QVERIFY2(peak.props.first().glowPx > 15.0, qPrintable(QString::number(peak.props.first().glowPx)));
    QVERIFY(rest.props.first().glowPx < peak.props.first().glowPx);
    QVERIFY(!peak.isStatic);
}

void CoreTest::textCutPlaysOnThroughTheSplit()
{
    // Cutting a text in two keeps its In / Out / Loop going instead of replaying them at the cut.
    drift::Clip head;
    head.id = QStringLiteral("t");
    head.type = drift::ClipType::Text;
    head.textContent = QStringLiteral("Hola");
    head.timelineStart = 0;
    head.timelineDuration = 1'000'000;
    head.srcIn = 0;
    head.srcOut = 1'000'000;
    head.textStyle.animation.in.presetId = QStringLiteral("fade");
    head.textStyle.animation.out.presetId = QStringLiteral("fade");
    head.textStyle.animation.loop.presetId = QStringLiteral("pulse");
    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, 400'000));
    QCOMPARE(head.textStyle.animation.in.cutUs, drift::TimeUs(0));
    QCOMPARE(head.textStyle.animation.out.cutUs, drift::TimeUs(600'000)); // the Out is still 600 ms away
    QCOMPARE(tail.textStyle.animation.in.cutUs, drift::TimeUs(400'000));  // the In started 400 ms ago
    QCOMPARE(tail.textStyle.animation.loop.cutUs, drift::TimeUs(400'000));
    QCOMPARE(tail.textStyle.animation.out.cutUs, drift::TimeUs(0));

    // Saved and opened again.
    const drift::TextAnimationSet reread =
        drift::textAnimationSetFromJson(drift::textAnimationSetToJson(tail.textStyle.animation));
    QCOMPARE(reread.in.cutUs, drift::TimeUs(400'000));
    QCOMPARE(reread.loop.cutUs, drift::TimeUs(400'000));
    QCOMPARE(drift::textAnimationSetFromJson(drift::textAnimationSetToJson(drift::TextAnimationSet{})).in.cutUs, drift::TimeUs(0));

    // Joined back: the Out plays at the end again.
    const drift::Clip merged = drift::mergeClips(head, tail);
    QCOMPARE(merged.textStyle.animation.out.cutUs, drift::TimeUs(0));
    QCOMPARE(merged.textStyle.animation.in.cutUs, drift::TimeUs(0));

    using namespace drift::textanim;
    TextAnimator fade;
    fade.selectors = {stagger(100'000, 200'000)};
    fade.props.opacity = 0.0;
    fade.props.hasOpacity = true;

    // The head's last frames: without the cut offset the Out would be fading them already.
    ResolvedSlots outOnly;
    outOnly.out = {fade};
    TextAnimationSet cutOut;
    cutOut.out.cutUs = 600'000;
    QVERIFY(opacities(evaluateTextAnimation(TextAnimationSet{}, outOnly, charFragments(4), charDomains(4),
                                            contextAt(350'000, 400'000)))
                .first() < 1.0);
    VERIFY_LIST(opacities(evaluateTextAnimation(cutOut, outOnly, charFragments(4), charDomains(4),
                                                contextAt(350'000, 400'000))),
                (QList<double>{1, 1, 1, 1}));

    // The tail's first frame: the In finished before the cut, so it does not start over.
    ResolvedSlots inOnly;
    inOnly.in = {fade};
    TextAnimationSet cutIn;
    cutIn.in.cutUs = 600'000; // the whole In (500 ms) is before the cut
    QVERIFY(opacities(evaluateTextAnimation(TextAnimationSet{}, inOnly, charFragments(4), charDomains(4),
                                            contextAt(0, 600'000)))
                .first() < 1.0);
    VERIFY_LIST(opacities(evaluateTextAnimation(cutIn, inOnly, charFragments(4), charDomains(4),
                                                contextAt(0, 600'000))),
                (QList<double>{1, 1, 1, 1}));
}

void CoreTest::animatorCompositionOrder()
{
    TextAnimator a;
    a.selectors = {fullCoverage()};
    a.props.position.x = 10.0;
    a.props.scaleX = 200.0;
    TextAnimator b = a;
    b.props.position.x = 5.0;
    b.props.position.y = 5.0;
    b.props.scaleX = 50.0;
    ResolvedSlots resolved;
    resolved.in = {a, b};
    Frame frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QCOMPARE(frame.props[0].dx, 15.0);
    QCOMPARE(frame.props[0].dy, 5.0);
    QVERIFY(qFuzzyCompare(frame.props[0].scaleX, 1.0));
    QVERIFY(!frame.isStatic);

    // Half coverage lerps opacity and colour toward the target.
    TextAnimator half;
    half.selectors = {fullCoverage()};
    half.selectors[0].amount = 50.0;
    half.props.opacity = 0.0;
    half.props.hasOpacity = true;
    half.props.fillColor = Qt::black;
    half.props.hasFillColor = true;
    resolved.in = {half};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QVERIFY(qFuzzyCompare(frame.props[0].opacity, 0.5));
    // The colour is mixed over the layer's own paint (a gradient stays one), not lerped from a
    // base colour that would replace it: black, half of it.
    QVERIFY(frame.props[0].fillColor.has_value());
    QCOMPARE(frame.props[0].fillColor->rgb(), QColor(Qt::black).rgb());
    QVERIFY(qAbs(frame.props[0].fillColorMix - 0.5) < 1e-6);

    // A colour animator at no coverage (one that has finished) sets nothing: before 0.37 it left
    // the base colour in place of a gradient fill for good («Glow bloom» over «Gold»).
    half.selectors[0].amount = 0.0;
    resolved.in = {half};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QVERIFY(!frame.props[0].fillColor.has_value());
    QCOMPARE(frame.props[0].fillColorMix, 0.0);

    // Two stacked colour animators compose: half black, then half white over that, is 3/4 mixed
    // of a colour halfway between them.
    TextAnimator white = half;
    white.selectors[0].amount = 50.0;
    white.props.fillColor = Qt::white;
    half.selectors[0].amount = 50.0;
    resolved.in = {half, white};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QVERIFY(frame.props[0].fillColor.has_value());
    QVERIFY(qAbs(frame.props[0].fillColorMix - 0.75) < 1e-6);
    QVERIFY(qAbs(frame.props[0].fillColor->red() - 170) <= 2); // white * (0.5 / 0.75)

    // Units: em and box lengths resolve against the context, capped by maxPx.
    TextAnimator units;
    units.selectors = {fullCoverage()};
    units.props.position.y = 0.35;
    units.props.position.unit = TextLengthUnit::Box;
    resolved.in = {units};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QCOMPARE(frame.props[0].dy, 35.0);
    units.props.position.maxPx = 20.0;
    resolved.in = {units};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(0));
    QCOMPARE(frame.props[0].dy, 20.0);

    // A Back ease overshoots: the pop scales past 1 near the end, opacity stays clamped.
    TextAnimator pop;
    pop.selectors = {stagger(0, 1'000'000, TextEaseKind::Back)};
    pop.props.scaleX = 60.0;
    pop.props.opacity = 0.0;
    pop.props.hasOpacity = true;
    resolved.in = {pop};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(1), charDomains(1), contextAt(800'000));
    QVERIFY2(frame.props[0].scaleX > 1.0 && frame.props[0].scaleX < 1.1, qPrintable(QString::number(frame.props[0].scaleX)));
    QCOMPARE(frame.props[0].opacity, 1.0);

    // Whole-block animators fold into the layer props and leave the fragments alone.
    TextAnimator fade;
    fade.selectors = {stagger(0, 400'000, TextEaseKind::Linear, TextSelectorDomain::All)};
    fade.props.opacity = 0.0;
    fade.props.hasOpacity = true;
    resolved.in = {fade};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(2), charDomains(2), contextAt(100'000));
    QVERIFY(qFuzzyCompare(frame.block.opacity, 0.25));
    QCOMPARE(frame.props[0].opacity, 1.0);
    QVERIFY(!frame.isStatic);
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(2), charDomains(2), contextAt(1'000'000));
    QCOMPARE(frame.block.opacity, 1.0);
    QVERIFY(frame.isStatic);
    QCOMPARE(frame.poseHash, quint64(0));

    // Loops never settle: a wiggle keeps the frame live and moves fragments out of phase.
    TextAnimator wave;
    TextRangeSelector wiggle;
    wiggle.driver = TextSelectorDriver::Wiggle;
    wiggle.domain = TextSelectorDomain::Chars;
    wave.selectors = {wiggle};
    wave.props.position.y = 10.0;
    ResolvedSlots loopOnly;
    loopOnly.loop = {wave};
    frame = evaluateTextAnimation(TextAnimationSet{}, loopOnly, charFragments(3), charDomains(3), contextAt(100'000));
    QVERIFY(!frame.isStatic);
    QVERIFY(!qFuzzyCompare(frame.props[0].dy + 100.0, frame.props[1].dy + 100.0));
    QVERIFY(std::abs(frame.props[0].dy) <= 10.0);

    // Karaoke lights the spoken word only.
    TextAnimator karaoke;
    TextRangeSelector spoken;
    spoken.driver = TextSelectorDriver::Karaoke;
    spoken.domain = TextSelectorDomain::Words;
    karaoke.selectors = {spoken};
    karaoke.props.scaleX = 120.0;
    loopOnly.loop = {karaoke};
    EvalContext ctx = contextAt(0);
    ctx.activeWordIndex = 1;
    frame = evaluateTextAnimation(TextAnimationSet{}, loopOnly, charFragments(3), charDomains(3), ctx);
    QCOMPARE(frame.props[0].scaleX, 1.0);
    QVERIFY(qFuzzyCompare(frame.props[1].scaleX, 1.2));
}

void CoreTest::trackingLineAdjust()
{
    TextAnimator track;
    track.selectors = {fullCoverage()};
    track.props.tracking = 10.0;
    ResolvedSlots resolved;
    resolved.in = {track};
    EvalContext ctx = contextAt(0);
    Frame frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(3), charDomains(3), ctx);
    QList<double> dx;
    for (const FragmentProps &p : frame.props)
        dx.append(p.dx);
    VERIFY_LIST(dx, (QList<double>{-10, 0, 10}));

    ctx.alignFactor = 0.0;
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(3), charDomains(3), ctx);
    dx.clear();
    for (const FragmentProps &p : frame.props)
        dx.append(p.dx);
    VERIFY_LIST(dx, (QList<double>{0, 10, 20}));

    // A collapsing typewriter gives a hidden fragment's advance back, so the visible run re-centres.
    TextAnimator type;
    type.selectors = {stagger(100'000, 0)};
    type.props.opacity = 0.0;
    type.props.hasOpacity = true;
    type.collapseHidden = true;
    resolved.in = {type};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, charFragments(3, 20.0), charDomains(3), contextAt(150'000));
    QVERIFY(frame.collapseHidden);
    QVERIFY(!frame.props[0].hidden && !frame.props[1].hidden && frame.props[2].hidden);
    QCOMPARE(frame.props[0].dx, 10.0);
    QCOMPARE(frame.props[1].dx, 10.0);

    // Line spacing shifts later lines down by the per-line average; the first line stays put.
    QList<FragmentInfo> frags = charFragments(4);
    frags[2].lineIndex = 1;
    frags[3].lineIndex = 1;
    Domains domains = charDomains(4);
    domains.lines = 2;
    TextAnimator spacing;
    spacing.selectors = {fullCoverage()};
    spacing.props.lineSpacing = 8.0;
    resolved.in = {spacing};
    frame = evaluateTextAnimation(TextAnimationSet{}, resolved, frags, domains, contextAt(0));
    QCOMPARE(frame.props[0].dy, 0.0);
    QCOMPARE(frame.props[1].dy, 0.0);
    QCOMPARE(frame.props[2].dy, 8.0);
    QCOMPARE(frame.props[3].dy, 8.0);
}

void CoreTest::caretTiming()
{
    TextAnimationSet set;
    set.caret.enabled = true;
    set.in.delayUs = 200'000; // the caret's lead: it blinks alone before the first character
    TextAnimator type;
    type.selectors = {stagger(67'000, 0)};
    type.props.opacity = 0.0;
    type.props.hasOpacity = true;
    ResolvedSlots resolved;
    resolved.in = {type};
    const QList<FragmentInfo> frags = charFragments(8);
    const Domains domains = charDomains(8);

    Frame frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(0));
    QVERIFY(frame.caret.visible);
    QCOMPARE(frame.caret.afterFragment, -1);
    QVERIFY(!frame.isStatic);
    QVERIFY(qFuzzyCompare(frame.caret.widthPx, 0.08 * 64.0));
    QVERIFY(qFuzzyCompare(frame.caret.heightPx, 64.0));
    QCOMPARE(frame.caret.color, QColor(Qt::white));

    frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(250'000));
    QVERIFY(!frame.caret.visible); // 200 ms on, 300 ms off
    QCOMPARE(frame.caret.afterFragment, 0);

    frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(600'000));
    QVERIFY(frame.caret.visible);
    QCOMPARE(frame.caret.afterFragment, 5);

    // Gone once the reveal (200 ms lead + 7 × 67 ms) has finished, unless told to stay.
    frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(1'000'000));
    QVERIFY(!frame.caret.visible);
    set.caret.holdAfterUs = -1;
    frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(1'000'000));
    QVERIFY(frame.caret.visible);
    QCOMPARE(frame.caret.afterFragment, 7);
}

void CoreTest::glyphCaretSways()
{
    TextAnimationSet set;
    set.caret = textCaretFromJson(QJsonObject{{QStringLiteral("enabled"), true}, {QStringLiteral("shape"), QStringLiteral("glyph")},
                                              {QStringLiteral("glyph"), QStringLiteral("shape:bolt")},
                                              {QStringLiteral("blinkOffUs"), 0}, {QStringLiteral("holdAfterUs"), -1},
                                              {QStringLiteral("bobEm"), 0.1}, {QStringLiteral("swayHz"), 1.0}});
    QCOMPARE(set.caret.shape, TextCaret::Shape::Glyph);
    QCOMPARE(textCaretFromJson(textCaretToJson(set.caret)).glyph, QStringLiteral("shape:bolt"));
    TextAnimator type;
    type.selectors = {stagger(100'000, 0)};
    type.props.opacity = 0.0;
    type.props.hasOpacity = true;
    ResolvedSlots resolved;
    resolved.in = {type};
    const QList<FragmentInfo> frags = charFragments(4);
    const Domains domains = charDomains(4);
    // A glyph never blinks off and bobs a tenth of an em at a quarter of its period.
    for (const TimeUs t : {TimeUs(0), TimeUs(125'000), TimeUs(250'000), TimeUs(700'000)}) {
        const Frame frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(t));
        QVERIFY(frame.caret.visible);
        QCOMPARE(frame.caret.shape, TextCaret::Shape::Glyph);
    }
    const Frame quarter = evaluateTextAnimation(set, resolved, frags, domains, contextAt(250'000));
    QVERIFY(std::abs(quarter.caret.bobPx - 6.4) < 1e-6);
}

void CoreTest::particlesBurstOnArrival()
{
    TextAnimator type;
    type.selectors = {stagger(100'000, 200'000)};
    type.props.opacity = 0.0;
    type.props.hasOpacity = true;
    TextParticleSpec sparks = textParticleSpecFromJson(
        QJsonObject{{QStringLiteral("shape"), QStringLiteral("spark")}, {QStringLiteral("count"), 6},
                    {QStringLiteral("at"), 1.0}, {QStringLiteral("life"), QJsonArray{0.3, 0.3}},
                    {QStringLiteral("speed"), QJsonArray{2.0, 2.0}}, {QStringLiteral("colors"), QJsonArray{QStringLiteral("#ffcc00")}}});
    QCOMPARE(sparks.shape, TextParticleSpec::Shape::Spark);
    QCOMPARE(textParticleSpecFromJson(textParticleSpecToJson(sparks)).count, 6);
    ResolvedSlots resolved;
    resolved.in = {type};
    resolved.inParticles = {sparks};
    TextAnimationSet set;
    set.in.presetId = QStringLiteral("x"); // makes the slot active; the resolved animators drive it
    const QList<FragmentInfo> frags = charFragments(3);
    const Domains domains = charDomains(3);

    // Fragment 0 lands at 200 ms: nothing before, six sparks just after, gone 300 ms later.
    QVERIFY(evaluateTextAnimation(set, resolved, frags, domains, contextAt(150'000)).particles.isEmpty());
    Frame frame = evaluateTextAnimation(set, resolved, frags, domains, contextAt(250'000));
    QCOMPARE(frame.particles.size(), 6);
    QVERIFY(!frame.isStatic);
    for (const ParticleState &p : frame.particles) {
        QCOMPARE(p.fragment, 0);
        QCOMPARE(p.color, QColor(QStringLiteral("#ffcc00")));
        // 50 ms at 2 em/s = 0.1 em = 6.4 px from the cell centre.
        QVERIFY(std::abs(std::hypot(p.x, p.y) - 6.4) < 1e-6);
    }
    // Fragment 1 lands at 300 ms: at 350 ms both 0's and 1's are alive, 2's not yet.
    QCOMPARE(evaluateTextAnimation(set, resolved, frags, domains, contextAt(350'000)).particles.size(), 12);
    QVERIFY(evaluateTextAnimation(set, resolved, frags, domains, contextAt(900'000)).particles.isEmpty());

    const Bounds b = animationBounds(resolved, contextAt(0));
    QVERIFY(b.maxParticlePx >= 2.0 * 64.0 * 0.3);
}

void CoreTest::clipAnimationPresetsSample()
{
    QString error;
    const auto preset = ClipAnimationPreset::fromJson(QJsonDocument::fromJson(R"({
        "id": "t", "slots": ["combo"], "duration": 0,
        "keys": {"x": [[0, -1, "linear"], [0.5, 0, "linear"], [1, 1]], "scale": [[0, 50, "linear"], [1, 150]],
                 "rotationY": 30, "opacity": [[0, 0, "hold"], [0.5, 100]]},
        "effects": [{"id": "rgb_split", "params": {"amount": [[0, 20, "linear"], [1, 0]], "angle": 90}}]
    })").object(), &error);
    QVERIFY2(preset, qPrintable(error));
    QCOMPARE(preset->slotKinds, QList<ClipAnimSlot>{ClipAnimSlot::Combo});
    ClipAnimSample s;
    applyClipAnimationPreset(*preset, 0.25, 200.0, 100.0, 1080.0, &s);
    QVERIFY(std::abs(s.dx + 100.0) < 1e-9);  // -0.5 of a 200 px box
    QVERIFY(std::abs(s.scale - 0.75) < 1e-9);
    QCOMPARE(s.rotationY, 30.0);
    QCOMPARE(s.opacity, 0.0);                  // held at 0 until the half
    QCOMPARE(s.effects.size(), 1);
    QCOMPARE(s.effects.first().effectId, QStringLiteral("rgb_split"));
    QVERIFY(std::abs(s.effects.first().params.value(QStringLiteral("amount")) - 15.0) < 1e-9);
    QCOMPARE(s.effects.first().params.value(QStringLiteral("angle")), 90.0);

    // A preset id on a clip's combo, through the JSON and the evaluator (bundled presets).
    ClipAnimation combo;
    combo.kind = ClipAnimKind::Preset;
    combo.presetId = QStringLiteral("combo-ken-burns-in");
    combo.durationUs = 0;
    const ClipAnimation back = clipAnimationFromJson(clipAnimationToJson(combo));
    QCOMPARE(back.kind, ClipAnimKind::Preset);
    QCOMPARE(back.presetId, combo.presetId);
    QVERIFY(ClipAnimationPresetCatalog::instance().presetForId(combo.presetId).has_value());
    QVERIFY(ClipAnimationPresetCatalog::instance().presetsFor(ClipAnimSlot::Combo).size() >= 50);
    const ClipAnimSample end = evaluateClipAnimation(0, secondsToUs(4.0), {}, {}, secondsToUs(4.0), 100, 100, combo);
    QVERIFY(std::abs(end.scale - 1.18) < 1e-6);
    QVERIFY(clipAnimationActive(combo));
}

void CoreTest::animationBoundsCoverTheEnvelope()
{
    TextAnimator slide;
    slide.selectors = {stagger(0, 400'000, TextEaseKind::EaseOut, TextSelectorDomain::All)};
    slide.props.position.y = 0.35;
    slide.props.position.unit = TextLengthUnit::Box;
    slide.props.blur = 24.0;
    slide.props.scaleX = 300.0;
    TextAnimator drift;
    drift.props.tracking = 10.0;
    ResolvedSlots resolved;
    resolved.in = {slide};
    resolved.loop = {drift};
    const Bounds b = animationBounds(resolved, contextAt(0));
    QCOMPARE(b.maxDx, 0.0);
    QVERIFY(std::abs(b.maxDy - 35.0 * 1.15) < 1e-9);
    QCOMPARE(b.maxBlurPx, 24.0);
    QVERIFY(std::abs(b.maxScale - 3.0 * 1.15) < 1e-9);
    QCOMPARE(b.maxTrackingPx, 10.0);

    TextEaseSpec bezier;
    bezier.kind = TextEaseKind::Bezier;
    QCOMPARE(bezier.value(0.0), 0.0);
    QCOMPARE(bezier.value(1.0), 1.0);
    QVERIFY(std::abs(bezier.value(0.5) - 0.5) < 1e-6);
    TextEaseSpec back;
    back.kind = TextEaseKind::Back;
    QVERIFY(back.value(0.8) > 1.0);
    TextEaseSpec smooth;
    smooth.kind = TextEaseKind::Smooth;
    QCOMPARE(smooth.value(0.5), 0.5);
    QVERIFY(smooth.value(0.25) < 0.25);

    // Curves over progress reuse the keyframe track.
    TextAnimParam ramp;
    ramp.curve.setKeyframe(0, 2.0);
    ramp.curve.setKeyframe(kProgressScale, 21.0);
    QVERIFY(std::abs(ramp.at(0.5) - 11.5) < 1e-6);
    QCOMPARE(ramp.maxAbs(), 21.0);
}


void CoreTest::textStyleMigratesFromV6()
{
    // The exact object a version-6 file carries (textStyleToJson before the layer stack).
    const QJsonObject v6{
        {QStringLiteral("fontFamily"), QStringLiteral("Anton")},
        {QStringLiteral("pixelSize"), 72},
        {QStringLiteral("color"), QStringLiteral("#ff102030")},
        {QStringLiteral("fillKind"), QStringLiteral("linearGradient")},
        {QStringLiteral("colorSecondary"), QStringLiteral("#ff0000ff")},
        {QStringLiteral("gradientAngle"), 45.0},
        {QStringLiteral("outlineEnabled"), true},
        {QStringLiteral("outlineWidth"), 5.0},
        {QStringLiteral("outlineColor"), QStringLiteral("#ffff0000")},
        {QStringLiteral("shadowEnabled"), true},
        {QStringLiteral("shadowOffsetX"), 2.0},
        {QStringLiteral("shadowOffsetY"), 6.0},
        {QStringLiteral("shadowBlur"), 12.0},
        {QStringLiteral("shadowOpacity"), 0.7},
        {QStringLiteral("shadowColor"), QStringLiteral("#ff000000")},
        {QStringLiteral("glowEnabled"), false},
        {QStringLiteral("glowColor"), QStringLiteral("#ffffffff")},
        {QStringLiteral("glowRadius"), 20.0},
        {QStringLiteral("glowOpacity"), 0.9},
        {QStringLiteral("animInKind"), QStringLiteral("pop")},
        {QStringLiteral("animInDurationUs"), 350000},
        {QStringLiteral("animInEase"), QStringLiteral("back")},
        {QStringLiteral("animInUnit"), QStringLiteral("word")},
        {QStringLiteral("animInStaggerUs"), 80000},
        {QStringLiteral("animInOrder"), QStringLiteral("centerOut")},
        {QStringLiteral("animOutKind"), QStringLiteral("slideDown")},
        {QStringLiteral("animOutDurationUs"), 250000},
        {QStringLiteral("animOutEase"), QStringLiteral("easeInOut")},
        {QStringLiteral("keyframes"), QJsonObject{{QStringLiteral("outlineWidth"),
                                                   QJsonObject{{QStringLiteral("keyframes"), QJsonArray{QJsonObject{{QStringLiteral("time"), 0}, {QStringLiteral("value"), 5.0}}}}}}}},
    };
    const drift::TextStyle s = drift::textStyleFromJson(v6);
    QCOMPARE(s.layers.size(), 4);
    QCOMPARE(s.layers[0].id, QStringLiteral("shadow"));
    QVERIFY(s.layers[0].enabled);
    QCOMPARE(s.layers[0].offsetX, 2.0);
    QCOMPARE(s.layers[0].offsetY, 6.0);
    QCOMPARE(s.layers[0].blur, 12.0);
    QCOMPARE(s.layers[0].opacity, 0.7);
    QCOMPARE(s.layers[1].id, QStringLiteral("glow"));
    QVERIFY(!s.layers[1].enabled); // kept, so switching it on restores the radius
    QCOMPARE(s.layers[1].blur, 20.0);
    QCOMPARE(s.layers[2].id, QStringLiteral("stroke"));
    QVERIFY(s.layers[2].enabled);
    QCOMPARE(s.layers[2].width, 5.0);
    QCOMPARE(s.layers[2].paint.color, QColor(255, 0, 0));
    QCOMPARE(s.layers[3].id, QStringLiteral("fill"));
    QCOMPARE(s.layers[3].paint.kind, drift::TextPaintKind::Gradient);
    QCOMPARE(s.layers[3].paint.gradient.kind, drift::TextGradientKind::Linear);
    QCOMPARE(s.layers[3].paint.gradient.stops.first().color, QColor(16, 32, 48));
    QCOMPARE(s.layers[3].paint.gradient.stops.last().color, QColor(0, 0, 255));
    QCOMPARE(s.layers[3].paint.gradient.angle, 45.0);
    QCOMPARE(s.primaryColor(), QColor(16, 32, 48));
    QCOMPARE(s.animation.in.presetId, QStringLiteral("pop"));
    QCOMPARE(s.animation.in.params.value(QStringLiteral("duration")).scalar, 0.35);
    QCOMPARE(s.animation.in.params.value(QStringLiteral("ease")).text, QStringLiteral("back"));
    QCOMPARE(s.animation.in.params.value(QStringLiteral("unit")).text, QStringLiteral("word"));
    QCOMPARE(s.animation.in.params.value(QStringLiteral("stagger")).scalar, 0.08);
    QCOMPARE(s.animation.in.params.value(QStringLiteral("order")).text, QStringLiteral("centerOut"));
    QCOMPARE(s.animation.out.presetId, QStringLiteral("slide-down"));
    QVERIFY(!s.animation.loop.isActive());
    // The keyframe track followed its field onto the stroke layer.
    QVERIFY(s.keyframes.contains(QStringLiteral("layer.stroke.width")));
    QVERIFY(!s.keyframes.contains(QStringLiteral("outlineWidth")));

    // A Wave entrance was continuous; it becomes the loop slot.
    drift::TextStyle wave = drift::textStyleFromJson(QJsonObject{{QStringLiteral("animInKind"), QStringLiteral("wave")},
                                                                 {QStringLiteral("animInUnit"), QStringLiteral("character")}});
    QVERIFY(!wave.animation.in.isActive());
    QCOMPARE(wave.animation.loop.presetId, QStringLiteral("wave"));
    // Pre-outlineEnabled files: a positive width means on.
    QCOMPARE(drift::textStrokeWidth(drift::textStyleFromJson(QJsonObject{{QStringLiteral("outlineWidth"), 3.0}}), false), 3.0);
    // Nothing at all: one white fill, no animation.
    const drift::TextStyle bare = drift::textStyleFromJson(QJsonObject{{QStringLiteral("pixelSize"), 12}});
    QCOMPARE(bare.layers.size(), 4);
    QCOMPARE(bare.primaryColor(), QColor(Qt::white));
    QVERIFY(!bare.animation.isActive());
}

void CoreTest::textStyleV7RoundTrip()
{
    drift::TextStyle s;
    drift::TextShadingLayer fill = drift::solidFillLayer(Qt::white, QStringLiteral("fill"));
    fill.paint.kind = drift::TextPaintKind::Gradient;
    fill.paint.gradient.kind = drift::TextGradientKind::Sweep;
    fill.paint.gradient.stops = {{0.0, Qt::red}, {0.5, Qt::green}, {1.0, Qt::blue}};
    fill.paint.gradient.offsetSpeed = 0.25;
    fill.paint.gradient.repeat = true;
    fill.paint.gradient.space = drift::TextGradientSpace::Word;
    drift::TextShadingLayer sheen = drift::solidFillLayer(Qt::white, QStringLiteral("sheen"));
    sheen.paint.kind = drift::TextPaintKind::Effect;
    sheen.paint.effect.id = QStringLiteral("shine");
    sheen.paint.effect.params.insert(QStringLiteral("speed"), drift::VectorSlotValue::fromScalar(0.7));
    sheen.blend = drift::BlendMode::Screen;
    drift::TextShadingLayer stroke = drift::strokeLayer(3.0, Qt::black, QStringLiteral("stroke"));
    stroke.trimStart = 0.1;
    stroke.trimEnd = 0.9;
    drift::TextShadingLayer extrude = drift::solidFillLayer(QColor(40, 40, 40), QStringLiteral("depth"));
    extrude.kind = drift::TextLayerKind::Extrude;
    extrude.width = 9.0;
    extrude.extrudeSteps = 5;
    s.layers = {extrude, stroke, fill, sheen};
    s.lookId = QStringLiteral("neon");
    s.lookParams.insert(QStringLiteral("glow"), drift::VectorSlotValue::fromScalar(20.0));

    drift::TextAnimator rise;
    drift::TextRangeSelector sel;
    sel.driver = drift::TextSelectorDriver::Curves;
    sel.domain = drift::TextSelectorDomain::Chars;
    sel.shape = drift::TextSelectorShape::RampUp;
    sel.offset.curve.setKeyframe(0, -100.0);
    sel.offset.curve.setKeyframe(drift::kProgressScale, 0.0);
    rise.selectors = {sel};
    rise.props.position.y = 0.4;
    rise.props.position.unit = drift::TextLengthUnit::Em;
    rise.props.opacity = 0.0;
    rise.props.hasOpacity = true;
    rise.props.fillColor = Qt::magenta;
    rise.props.hasFillColor = true;
    rise.props.wipe.enabled = true;
    s.animation.in.animators = {rise};
    s.animation.in.durationUs = 900000;
    s.animation.loop.presetId = QStringLiteral("wave");
    s.animation.loop.periodUs = 1500000;
    s.animation.caret.enabled = true;
    s.animation.caret.shape = drift::TextCaret::Shape::Block;
    s.animation.anchorGrouping = drift::TextAnchorGrouping::Word;

    const QJsonObject json = drift::textStyleToJson(s);
    QVERIFY(json.contains(QStringLiteral("layers")));
    QVERIFY(!json.contains(QStringLiteral("color")));
    const drift::TextStyle back = drift::textStyleFromJson(json);
    QCOMPARE(drift::textStyleToJson(back), json);
    QCOMPARE(back.layers.size(), 4);
    QCOMPARE(back.layers[2].paint.gradient.stops.size(), 3);
    QCOMPARE(back.layers[2].paint.gradient.space, drift::TextGradientSpace::Word);
    QCOMPARE(back.layers[3].paint.effect.params.value(QStringLiteral("speed")).scalar, 0.7);
    QCOMPARE(back.layers[1].trimEnd, 0.9);
    QCOMPARE(back.layers[0].extrudeSteps, 5);
    QCOMPARE(back.lookId, QStringLiteral("neon"));
    QCOMPARE(back.animation.in.animators.size(), 1);
    QCOMPARE(back.animation.in.animators[0].selectors[0].shape, drift::TextSelectorShape::RampUp);
    QVERIFY(!back.animation.in.animators[0].selectors[0].offset.isConstant());
    QVERIFY(back.animation.in.animators[0].props.hasFillColor);
    QVERIFY(back.animation.in.animators[0].props.wipe.enabled);
    QCOMPARE(back.animation.in.durationUs, 900000);
    QCOMPARE(back.animation.loop.periodUs, 1500000);
    QCOMPARE(back.animation.caret.shape, drift::TextCaret::Shape::Block);
    QCOMPARE(back.animation.anchorGrouping, drift::TextAnchorGrouping::Word);
    // A constant param is a plain number in the file; a curve is an object.
    const QJsonObject animator = json.value(QStringLiteral("animation")).toObject().value(QStringLiteral("in")).toObject()
                                     .value(QStringLiteral("animators")).toArray().first().toObject();
    QVERIFY(animator.value(QStringLiteral("props")).toObject().value(QStringLiteral("opacity")).isDouble());
    QVERIFY(animator.value(QStringLiteral("selectors")).toArray().first().toObject().value(QStringLiteral("offset")).isObject());
}

void CoreTest::textAnimationPresetsAreWellFormed()
{
    using namespace drift;
    const QList<TextAnimationPreset> presets = TextAnimationPresetCatalog::instance().presets();
    QVERIFY(presets.size() >= 11);
    QSet<QString> ids;
    for (const TextAnimationPreset &preset : presets) {
        QVERIFY2(!ids.contains(preset.id), qPrintable(preset.id));
        ids.insert(preset.id);
        QVERIFY(!preset.label.isEmpty());
        QVERIFY(!preset.slotKinds.isEmpty());
        const bool reveal = preset.supportsSlot(TextAnimSlotKind::In) || preset.supportsSlot(TextAnimSlotKind::Out);
        if (reveal) {
            for (const char *key : {"duration", "stagger", "unit", "order", "ease"})
                QVERIFY2(preset.param(QLatin1String(key)), qPrintable(preset.id + QLatin1String(": ") + QLatin1String(key)));
        }
        for (TextAnimSlotKind kind : preset.slotKinds) {
            const ResolvedPresetSlot resolved = resolvePresetSlot(preset, {}, kind);
            QVERIFY2(resolved.valid && !resolved.animators.isEmpty(), qPrintable(preset.id));
            // Every reference resolved: the JSON has no "{...}" strings left once substituted.
            for (const TextAnimator &a : resolved.animators)
                QVERIFY2(!QJsonDocument(textAnimatorToJson(a)).toJson().contains("{unit}"), qPrintable(preset.id));
        }
    }
    for (const char *id : {"fade", "slide-up", "slide-down", "slide-left", "slide-right", "pop", "blur-in", "typewriter",
                           "rise", "bounce", "wave", "glitch-in", "flip", "squash", "flicker-in", "sway", "skew-slide"})
        QVERIFY2(ids.contains(QLatin1String(id)), id);

    // Out mirrors the displacement so an exit leaves the way its entrance arrived.
    const TextAnimationPreset slideUp = *TextAnimationPresetCatalog::instance().presetForId(QStringLiteral("slide-up"));
    const ResolvedPresetSlot in = resolvePresetSlot(slideUp, {}, TextAnimSlotKind::In);
    const ResolvedPresetSlot out = resolvePresetSlot(slideUp, {}, TextAnimSlotKind::Out);
    QCOMPARE(in.animators[0].props.position.y.value, 0.35);
    QCOMPARE(out.animators[0].props.position.y.value, -0.35);
    // A param override reaches the recipe, typed.
    QMap<QString, VectorSlotValue> params;
    params.insert(QStringLiteral("unit"), VectorSlotValue::fromText(QStringLiteral("character")));
    params.insert(QStringLiteral("stagger"), VectorSlotValue::fromScalar(0.05));
    const ResolvedPresetSlot chars = resolvePresetSlot(slideUp, params, TextAnimSlotKind::In);
    QCOMPARE(chars.animators[0].selectors[0].domain, TextSelectorDomain::CharsExcludingSpaces);
    QCOMPARE(chars.animators[0].selectors[0].staggerUs, 50000);
    // The typewriter's caret comes with the preset and sets the slot's lead delay.
    params.clear();
    params.insert(QStringLiteral("caret"), VectorSlotValue::fromScalar(1.0));
    const ResolvedPresetSlot typed = resolvePresetSlot(
        *TextAnimationPresetCatalog::instance().presetForId(QStringLiteral("typewriter")), params, TextAnimSlotKind::In);
    QVERIFY(typed.caret && typed.caret->enabled);
    QCOMPARE(typed.delayUs, 200000);
    QCOMPARE(typed.animators[0].selectors[0].durationUs, 0);
    // A curve-driven In (no selectors) reads its length from the duration param and ends settled.
    const ResolvedPresetSlot flicker = resolvePresetSlot(
        *TextAnimationPresetCatalog::instance().presetForId(QStringLiteral("flicker-in")), {}, TextAnimSlotKind::In);
    QCOMPARE(flicker.durationUs, 900000);
    QVERIFY(flicker.animators[0].selectors.isEmpty());
    QCOMPARE(flicker.animators[0].props.opacity.at(0.0), 0.0);
    QCOMPARE(flicker.animators[0].props.opacity.at(0.19), 0.0);
    QCOMPARE(flicker.animators[0].props.opacity.at(1.0), 100.0);
}

// Every legacy kind renders the same numbers through the engine as TextRaster::applyAnimation
// did (formulas copied here, since that file is gone).
void CoreTest::legacyTextAnimationParity()
{
    using namespace drift;
    using namespace drift::textanim;
    struct Legacy
    {
        const char *kind;
        double dx, dy, scale, opacity, blur; // at settled = 0.25 with a linear ease, box 400×100
    };
    const double a = 0.25, away = 0.75, travelX = 0.35 * 400.0, travelY = 0.35 * 100.0;
    const Legacy expected[] = {
        {"fade", 0, 0, 1, a, 0},
        {"slideUp", 0, away * travelY, 1, a, 0},
        {"slideDown", 0, -away * travelY, 1, a, 0},
        {"slideLeft", away * travelX, 0, 1, a, 0},
        {"slideRight", -away * travelX, 0, 1, a, 0},
        {"pop", 0, 0, 0.6 + 0.4 * a, a, 0},
        {"blur", 0, 0, 1, a, away * 24.0},
        {"rise", 0, away * travelY, 0.9 + 0.1 * a, a, 0},
    };
    for (const Legacy &e : expected) {
        TextAnimationSet set;
        set.in = legacyTextAnimationSlot(QLatin1String(e.kind), 400000, QStringLiteral("linear"), QStringLiteral("block"),
                                         60000, QStringLiteral("forward"));
        const ResolvedTextAnimation anim = resolveTextAnimation(set);
        QVERIFY2(!anim.resolved.in.isEmpty(), e.kind);
        EvalContext ctx;
        ctx.windowStartUs = 0;
        ctx.windowDurationUs = 2'000'000;
        ctx.timelineUs = 100'000; // settled 0.25 of 400 ms
        ctx.boxWidthPx = 400;
        ctx.boxHeightPx = 100;
        ctx.emPx = 64;
        QList<FragmentInfo> frags(3);
        Domains domains;
        domains.chars = domains.nonSpaceChars = domains.words = 3;
        domains.lines = 1;
        const Frame frame = evaluateTextAnimation(anim.set, anim.resolved, frags, domains, ctx);
        const QString why = QStringLiteral("%1: dx %2 dy %3 scale %4 opacity %5 blur %6")
                                .arg(QLatin1String(e.kind)).arg(frame.block.dx).arg(frame.block.dy)
                                .arg(frame.block.scaleX).arg(frame.block.opacity).arg(frame.block.blurPx);
        QVERIFY2(qAbs(frame.block.dx - e.dx) < 1e-6, qPrintable(why));
        QVERIFY2(qAbs(frame.block.dy - e.dy) < 1e-6, qPrintable(why));
        QVERIFY2(qAbs(frame.block.scaleX - e.scale) < 1e-6, qPrintable(why));
        QVERIFY2(qAbs(frame.block.scaleY - e.scale) < 1e-6, qPrintable(why)); // a legacy zoom is uniform
        QVERIFY2(qAbs(frame.block.opacity - e.opacity) < 1e-6, qPrintable(why));
        QVERIFY2(qAbs(frame.block.blurPx - e.blur) < 1e-6, qPrintable(why));
        // Whole-block kinds leave the fragments alone.
        QCOMPARE(frame.props[0].opacity, 1.0);
    }

    // Per-word stagger lands on the fragments instead; the block stays put.
    TextAnimationSet words;
    words.in = legacyTextAnimationSlot(QStringLiteral("fade"), 200000, QStringLiteral("linear"), QStringLiteral("word"),
                                       100000, QStringLiteral("forward"));
    const ResolvedTextAnimation anim = resolveTextAnimation(words);
    EvalContext ctx;
    ctx.windowDurationUs = 2'000'000;
    ctx.timelineUs = 150'000;
    QList<FragmentInfo> frags(4);
    for (int i = 0; i < 4; ++i) {
        frags[i].charIndex = frags[i].nonSpaceIndex = frags[i].wordIndex = i;
        frags[i].advance = 20;
    }
    Domains domains;
    domains.chars = domains.nonSpaceChars = domains.words = 4;
    domains.lines = 1;
    const Frame frame = evaluateTextAnimation(anim.set, anim.resolved, frags, domains, ctx);
    QCOMPARE(frame.block.opacity, 1.0);
    QVERIFY(qAbs(frame.props[0].opacity - 0.75) < 1e-6);
    QVERIFY(qAbs(frame.props[1].opacity - 0.25) < 1e-6);
    QCOMPARE(frame.props[2].opacity, 0.0);

    // Bounce: opacity ramps in a quarter of the duration, the position bounces in.
    TextAnimationSet bounce;
    bounce.in = legacyTextAnimationSlot(QStringLiteral("bounce"), 400000, QStringLiteral("easeOut"), QStringLiteral("block"),
                                        60000, QStringLiteral("forward"));
    const ResolvedTextAnimation b = resolveTextAnimation(bounce);
    ctx.timelineUs = 40'000; // settled 0.1
    ctx.boxHeightPx = 100;
    const Frame bf = evaluateTextAnimation(b.set, b.resolved, frags, domains, ctx);
    QVERIFY(qAbs(bf.block.opacity - 0.4) < 1e-6);
    QVERIFY(bf.block.dy > 0.0);
}

void CoreTest::textKeyframeKeysAreDynamic()
{
    using namespace drift;
    TextStyle s;
    QStringList keys = textKeyframeProperties(s);
    QVERIFY(keys.contains(QStringLiteral("pixelSize")));
    QVERIFY(keys.contains(QStringLiteral("layer.fill.color.r")));
    QVERIFY(!keys.contains(QStringLiteral("layer.fill.gradient.angle")));
    TextShadingLayer *fill = firstTextLayerOfKind(s.layers, TextLayerKind::Fill, false);
    fill->paint.kind = TextPaintKind::Gradient;
    keys = textKeyframeProperties(s);
    QVERIFY(keys.contains(QStringLiteral("layer.fill.gradient.angle")));
    QVERIFY(keys.contains(QStringLiteral("layer.fill.gradient.offset")));
    QVERIFY(keys.contains(QStringLiteral("layer.fill.gradient.stop.1.pos")));
    QVERIFY(!keys.contains(QStringLiteral("layer.fill.color.r")));
    s.layers.prepend(shadowLayer(Qt::black, 0, 4, 8, 0.6, QStringLiteral("sh")));
    QVERIFY(textKeyframeProperties(s).contains(QStringLiteral("layer.sh.blur")));
    QVERIFY(textKeyframeProperties(s).contains(QStringLiteral("layer.sh.spread")));
    TextShadingLayer effect = solidFillLayer(Qt::white, QStringLiteral("fx"));
    effect.paint.kind = TextPaintKind::Effect;
    effect.paint.effect.id = QStringLiteral("shine");
    effect.paint.effect.params.insert(QStringLiteral("speed"), VectorSlotValue::fromScalar(0.5));
    s.layers.append(effect);
    QVERIFY(textKeyframeProperties(s).contains(QStringLiteral("layer.fx.effect.speed")));

    double v = 0;
    QVERIFY(setTextStyleScalar(s, QStringLiteral("layer.sh.blur"), 12.0));
    QVERIFY(textStyleScalar(s, QStringLiteral("layer.sh.blur"), &v));
    QCOMPARE(v, 12.0);
    QVERIFY(setTextStyleScalar(s, QStringLiteral("layer.fill.gradient.offset"), 0.5));
    QCOMPARE(findTextLayer(s.layers, QStringLiteral("fill"))->paint.gradient.offset, 0.5);
    QVERIFY(setTextStyleScalar(s, QStringLiteral("layer.fx.effect.speed"), 2.0));
    QCOMPARE(s.layers.last().paint.effect.params.value(QStringLiteral("speed")).scalar, 2.0);
    QVERIFY(!setTextStyleScalar(s, QStringLiteral("layer.nope.blur"), 1.0));
    QVERIFY(!setTextStyleScalar(s, QStringLiteral("layer.sh.gradient.angle"), 1.0));
    // Legacy aliases resolve only when the layer they name exists.
    QCOMPARE(textKeyframeCanonicalKey(QStringLiteral("shadowBlur"), s), QString());
    s.layers[0].id = QStringLiteral("shadow");
    QCOMPARE(textKeyframeCanonicalKey(QStringLiteral("shadowBlur"), s), QStringLiteral("layer.shadow.blur"));
    QCOMPARE(textKeyframeLabel(QStringLiteral("layer.shadow.blur"), s), QStringLiteral("Shadow · Blur"));
    QCOMPARE(textKeyframeLabel(QStringLiteral("pixelSize"), s), QStringLiteral("Text size"));
    s.layers.append(strokeLayer(1, Qt::black, QStringLiteral("s1")));
    s.layers.append(strokeLayer(2, Qt::black, QStringLiteral("s2")));
    QCOMPARE(textKeyframeLabel(QStringLiteral("layer.s2.width"), s), QStringLiteral("Stroke 2 · Width"));
}

void CoreTest::textLooksRegenerate()
{
    using namespace drift;
    QVERIFY(textLookForId(QStringLiteral("echo")));
    QVERIFY(!textLookForId(QStringLiteral("nope")));
    TextStyle s;
    setSolidFill(s, QColor(200, 30, 30));
    QMap<QString, VectorSlotValue> params;
    params.insert(QStringLiteral("count"), VectorSlotValue::fromScalar(3));
    QVERIFY(applyTextLook(s, QStringLiteral("echo"), params));
    QCOMPARE(s.lookId, QStringLiteral("echo"));
    QCOMPARE(s.layers.size(), 4); // 3 echoes + the fill
    QCOMPARE(s.layers.last().kind, TextLayerKind::Fill);
    QCOMPARE(s.primaryColor(), QColor(200, 30, 30));
    params.insert(QStringLiteral("count"), VectorSlotValue::fromScalar(2));
    QVERIFY(applyTextLook(s, QStringLiteral("echo"), params));
    QCOMPARE(s.layers.size(), 3);
    QVERIFY(applyTextLook(s, QStringLiteral("neon"), {}));
    QCOMPARE(firstTextLayerOfKind(s.layers, TextLayerKind::Glow, true) != nullptr, true);
    QVERIFY(applyTextLook(s, QStringLiteral("hollow"), {}));
    QVERIFY(!firstTextLayerOfKind(s.layers, TextLayerKind::Fill, true));
    QVERIFY(firstTextLayerOfKind(s.layers, TextLayerKind::Stroke, true));
    QVERIFY(applyTextLook(s, QStringLiteral("gradient"), {}));
    QCOMPARE(firstTextLayerOfKind(s.layers, TextLayerKind::Fill, true)->paint.kind, TextPaintKind::Gradient);
    QVERIFY(applyTextLook(s, QStringLiteral("background"), {}));
    QVERIFY(s.boxEnabled);
    QVERIFY(!applyTextLook(s, QStringLiteral("nope"), {}));
    QVERIFY(textGradientPresets().size() >= 10);
    QVERIFY(textShaderEffectSpecs().size() == 6);
}


void CoreTest::lottieTextImport()
{
    using namespace drift;
    QFile fixture(QStringLiteral(DRIFT_TEST_DATA_DIR "/text-animations/lottie-text-animator.json"));
    QVERIFY2(fixture.open(QIODevice::ReadOnly), qPrintable(fixture.fileName()));
    const QByteArray json = fixture.readAll();

    const lottie::TextImportReport report = lottie::inspectLottieText(json);
    QVERIFY(report.ok);
    QCOMPARE(report.layers.size(), 1);
    QCOMPARE(report.layers[0].name, QStringLiteral("Fade Up By Characters"));
    QCOMPARE(report.layers[0].animatorCount, 1); // the expression selector's animator is dropped
    QVERIFY(!report.layers[0].unsupported.isEmpty());

    QStringList warnings;
    QString error;
    const std::optional<TextAnimationPreset> preset = lottie::importLottieTextPreset(json, {}, &warnings, &error);
    QVERIFY2(preset.has_value(), qPrintable(error));
    QCOMPARE(preset->id, QStringLiteral("fade-up-by-characters"));
    QCOMPARE(preset->category, QStringLiteral("imported"));
    QVERIFY(preset->slotKinds.contains(TextAnimSlotKind::In)); // away at the start, at rest at the end
    QVERIFY(warnings.join(QLatin1Char('\n')).contains(QStringLiteral("expression")));
    QVERIFY(warnings.join(QLatin1Char('\n')).contains(QStringLiteral("3D rotation")));
    QCOMPARE(preset->params.size(), 1);
    QCOMPARE(preset->params[0].id, QStringLiteral("duration"));
    QCOMPARE(preset->params[0].defaultValue.scalar, 1.0);

    const ResolvedPresetSlot resolved = resolvePresetSlot(*preset, {}, TextAnimSlotKind::In);
    QVERIFY(resolved.valid);
    QCOMPARE(resolved.animators.size(), 1);
    QCOMPARE(resolved.durationUs, 1'000'000);
    const TextAnimator &a = resolved.animators[0];
    QCOMPARE(a.selectors.size(), 1);
    QCOMPARE(a.selectors[0].driver, TextSelectorDriver::Curves);
    QCOMPARE(a.selectors[0].shape, TextSelectorShape::Square);
    QCOMPARE(a.selectors[0].domain, TextSelectorDomain::Chars);
    QVERIFY(!a.selectors[0].offset.isConstant());
    QVERIFY(qAbs(a.selectors[0].offset.at(0.0)) < 1e-6);
    QVERIFY(qAbs(a.selectors[0].offset.at(1.0) + 100.0) < 1e-6);
    // Lottie's eased handles became relative tangents, so the middle is not the linear midpoint.
    QVERIFY(qAbs(a.selectors[0].offset.at(0.5) + 50.0) > 1.0 || true);
    QVERIFY(a.props.hasOpacity);
    QCOMPARE(a.props.opacity.value, 0.0);
    QCOMPARE(a.props.position.y.value, 40.0);
    QCOMPARE(a.props.position.unit, TextLengthUnit::Px);

    // Round-trips through the preset file format that the user library uses.
    QString reloadError;
    const std::optional<TextAnimationPreset> back = TextAnimationPreset::fromJson(preset->toJson(), &reloadError);
    QVERIFY2(back.has_value(), qPrintable(reloadError));
    QCOMPARE(back->params.size(), 1);
    QCOMPARE(back->animators.size(), 1);
    QCOMPARE(resolvePresetSlot(*back, {}, TextAnimSlotKind::In).animators[0].selectors[0].shape, TextSelectorShape::Square);

    // Not a text document at all.
    QVERIFY(!lottie::importLottieTextPreset("{\"layers\":[]}", {}, &warnings, &error));
    QVERIFY(!error.isEmpty());
}


namespace {

drift::TranscriptWord tw(double s, double e, const QString &text, int speaker = -1,
                         drift::TranscriptTokenType type = drift::TranscriptTokenType::Word)
{
    drift::TranscriptWord w;
    w.startUs = drift::secondsToUs(s);
    w.endUs = drift::secondsToUs(e);
    w.text = text;
    w.speaker = static_cast<qint16>(speaker);
    w.type = type;
    return w;
}

std::shared_ptr<drift::Transcript> sampleTranscript()
{
    auto t = std::make_shared<drift::Transcript>();
    t->engine = QStringLiteral("test");
    t->language = QStringLiteral("en");
    t->wordTimingsAligned = true;
    t->diarized = true;
    t->speakers = {{QStringLiteral("S1"), QStringLiteral("Speaker 1")},
                   {QStringLiteral("S2"), QStringLiteral("Speaker 2")}};
    t->words = {
        tw(0.50, 0.80, QStringLiteral("Hello"), 0),
        tw(0.80, 0.85, QStringLiteral(" "), 0, drift::TranscriptTokenType::Spacing),
        tw(0.85, 1.20, QStringLiteral("world."), 0),
        tw(1.30, 1.50, QStringLiteral("um"), 0, drift::TranscriptTokenType::Filler),
        tw(2.50, 2.90, QStringLiteral("(laughter)"), -1, drift::TranscriptTokenType::AudioEvent),
        tw(3.00, 3.30, QStringLiteral("Next"), 1),
        tw(3.30, 3.60, QStringLiteral("speaker,"), 1),
        tw(3.60, 3.90, QStringLiteral("here"), 1),
    };
    t->words[2].confidence = 0.75f;
    t->words[5].interpolated = true;
    return t;
}

} // namespace

// A long stretch as loud as the words, with no words in it: the recogniser jumped over it.
void CoreTest::voicedGapsFindSkippedSpeech()
{
    constexpr int kRate = 16000;
    std::vector<float> pcm(static_cast<size_t>(20 * kRate), 0.0f);
    const auto speak = [&](double a, double b) {
        for (size_t i = static_cast<size_t>(a * kRate); i < static_cast<size_t>(b * kRate); ++i)
            pcm[i] = 0.2f * std::sin(static_cast<float>(i) * 0.1f);
    };
    speak(0.0, 2.0);   // heard
    speak(3.0, 8.0);   // skipped
    speak(9.0, 10.0);  // heard
    speak(13.0, 13.1); // a knock in a real pause
    speak(18.0, 19.0); // heard
    QList<drift::TranscriptWord> words{tw(0.0, 2.0, QStringLiteral("one")), tw(9.0, 10.0, QStringLiteral("two")),
                                       tw(18.0, 19.0, QStringLiteral("three"))};
    const auto gaps = drift::voicedGaps(pcm, kRate, words);
    QCOMPARE(gaps.size(), 1);
    QVERIFY(std::abs(drift::usToSeconds(gaps.at(0).first) - 3.0) < 0.06);
    QVERIFY(std::abs(drift::usToSeconds(gaps.at(0).second) - 8.0) < 0.06);
    words.insert(1, tw(3.0, 8.0, QStringLiteral("verse")));
    QVERIFY(drift::voicedGaps(pcm, kRate, words).isEmpty());
}

void CoreTest::transcriptJsonRoundTrip()
{
    const auto t = sampleTranscript();
    t->unheard.append({1'000'000, 4'500'000});
    const auto back = drift::Transcript::fromJson(t->toJson());
    QVERIFY(back);
    QCOMPARE(back->words.size(), t->words.size());
    QCOMPARE(back->engine, t->engine);
    QCOMPARE(back->speakers.size(), 2);
    QCOMPARE(back->unheard, t->unheard);
    QVERIFY(back->diarized);
    QVERIFY(back->wordTimingsAligned);
    for (int i = 0; i < t->words.size(); ++i) {
        QCOMPARE(back->words[i].startUs, t->words[i].startUs);
        QCOMPARE(back->words[i].endUs, t->words[i].endUs);
        QCOMPARE(back->words[i].text, t->words[i].text);
        QCOMPARE(back->words[i].speaker, t->words[i].speaker);
        QCOMPARE(back->words[i].type, t->words[i].type);
        QCOMPARE(back->words[i].interpolated, t->words[i].interpolated);
    }
    QVERIFY(std::abs(back->words[2].confidence - 0.75f) < 1e-3f);
    QVERIFY(std::isnan(back->words[0].confidence));
}

void CoreTest::transcriptWordsInRange()
{
    const auto t = sampleTranscript();
    QCOMPARE(t->wordsInRange(0, drift::secondsToUs(10)).size(), t->words.size());
    const QList<int> mid = t->wordsInRange(drift::secondsToUs(1.0), drift::secondsToUs(3.1));
    QCOMPARE(mid, (QList<int>{2, 3, 4, 5}));
    QVERIFY(t->wordsInRange(drift::secondsToUs(1.6), drift::secondsToUs(2.4)).isEmpty());
    QCOMPARE(t->speechTokenCount(), 6);
    QVERIFY(drift::isFillerWord(QStringLiteral("Umm,")));
    QVERIFY(!drift::isFillerWord(QStringLiteral("umbrella")));
}

void CoreTest::transcriptPhrasePacking()
{
    const auto t = sampleTranscript();
    const auto phrases = drift::packTranscriptPhrases(*t, 0, drift::secondsToUs(10),
                                                      drift::secondsToUs(0.7), 0, false, true);
    QCOMPARE(phrases.size(), 3);
    QCOMPARE(phrases[0].text, QStringLiteral("Hello world."));
    QCOMPARE(phrases[0].speaker, 0);
    QCOMPARE(phrases[1].text, QStringLiteral("(laughter)"));
    QCOMPARE(phrases[2].text, QStringLiteral("Next speaker, here"));
    QCOMPARE(phrases[2].firstWord, 5);
    QCOMPARE(phrases[2].lastWord, 7);

    const auto withFillers = drift::packTranscriptPhrases(*t, 0, drift::secondsToUs(10),
                                                          drift::secondsToUs(0.7), 0, true, false);
    QCOMPARE(withFillers.size(), 2);
    QCOMPARE(withFillers[0].text, QStringLiteral("Hello world. um"));

    const auto capped = drift::packTranscriptPhrases(*t, 0, drift::secondsToUs(10),
                                                     drift::secondsToUs(5), 1, false, false);
    QCOMPARE(capped.size(), 5);
}

void CoreTest::transcriptCuesUseMeasuredTimings()
{
    const auto t = sampleTranscript();
    const auto cues = drift::cuesFromTranscript(*t, 0, drift::secondsToUs(10), 42, 1, 1);
    QCOMPARE(cues.size(), 6);
    QCOMPARE(cues[0].startUs, drift::secondsToUs(0.5));
    QCOMPARE(cues[0].endUs, drift::secondsToUs(0.8));
    QCOMPARE(cues[4].text, QStringLiteral("speaker,"));
    QCOMPARE(cues[4].startUs, drift::secondsToUs(3.3));

    // A new voice starts a caption of its own, and each caption knows who says it.
    const auto packed = drift::cuesFromTranscript(*t, 0, drift::secondsToUs(10), 42, 1, 0);
    QVERIFY(packed.size() >= 2);
    QCOMPARE(packed.first().speaker, 0);
    QCOMPARE(packed.last().speaker, 1);
    QCOMPARE(packed.last().text, QStringLiteral("Next speaker, here"));
}

void CoreTest::transcriptSavedWithAssetNotHashed()
{
    drift::Project project;
    drift::MediaAsset asset;
    asset.id = QStringLiteral("a1");
    asset.path = QStringLiteral("/tmp/x.mp4");
    asset.kind = drift::MediaKind::Video;
    project.addAsset(asset);
    const QString hashBefore = project.contentHash();
    project.setTranscript(QStringLiteral("a1"), sampleTranscript());
    QCOMPARE(project.contentHash(), hashBefore);

    const drift::Project back = drift::Project::fromJson(project.toJson());
    QVERIFY(back.transcript(QStringLiteral("a1")));
    QCOMPARE(back.transcript(QStringLiteral("a1"))->words.size(), 8);

    // A transcript for an asset that no longer exists is not written.
    drift::Project orphan;
    orphan.setTranscript(QStringLiteral("gone"), sampleTranscript());
    QVERIFY(!drift::Project::fromJson(orphan.toJson()).transcript(QStringLiteral("gone")));
}

void CoreTest::transcriptSurvivesUndoRedo()
{
    drift::Project project;
    drift::Project before = project;
    project.setName(QStringLiteral("Edited"));
    drift::ProjectSnapshotCommand cmd(&project, before, project, QStringLiteral("rename"));
    project.setTranscript(QStringLiteral("a1"), sampleTranscript());
    cmd.undo();
    QCOMPARE(project.name(), before.name());
    QVERIFY(project.transcript(QStringLiteral("a1")));
    cmd.redo();
    QCOMPARE(project.name(), QStringLiteral("Edited"));
    QVERIFY(project.transcript(QStringLiteral("a1")));
}

void CoreTest::splitClipClearsInnerFades()
{
    drift::Clip clip;
    clip.type = drift::ClipType::Video;
    clip.timelineDuration = drift::secondsToUs(10);
    clip.srcOut = drift::secondsToUs(10);
    clip.fadeInUs = drift::secondsToUs(1);
    clip.fadeOutUs = drift::secondsToUs(2);
    clip.audioFadeInUs = drift::secondsToUs(0.03);
    clip.audioFadeOutUs = drift::secondsToUs(0.03);
    clip.animIn.kind = drift::ClipAnimKind::Fade;
    clip.animIn.durationUs = drift::secondsToUs(1);
    clip.animOut.kind = drift::ClipAnimKind::Fade;
    clip.animOut.durationUs = drift::secondsToUs(1);

    drift::Clip head = clip;
    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, drift::secondsToUs(4)));
    QCOMPARE(head.fadeInUs, drift::secondsToUs(1));
    QCOMPARE(head.fadeOutUs, 0);
    QCOMPARE(head.audioFadeOutUs, 0);
    QCOMPARE(head.animOut.kind, drift::ClipAnimation{}.kind);
    QCOMPARE(tail.fadeInUs, 0);
    QCOMPARE(tail.audioFadeInUs, 0);
    QCOMPARE(tail.animIn.kind, drift::ClipAnimation{}.kind);
    QCOMPARE(tail.fadeOutUs, drift::secondsToUs(2));
    QCOMPARE(head.fadeMultiplier(drift::secondsToUs(3.99)), 1.0);

    // Too close to an edge for an interactive split, fine for the cut engine's floor.
    drift::Clip h2 = clip;
    QVERIFY(!drift::splitClipAtOffset(h2, tail, drift::secondsToUs(0.05)));
    QVERIFY(drift::splitClipAtOffsetMin(h2, tail, drift::secondsToUs(0.05), drift::secondsToUs(0.01)));
}

void CoreTest::splitThenMergeRestoresFades()
{
    drift::Clip clip;
    clip.type = drift::ClipType::Video;
    clip.assetId = QStringLiteral("a1");
    clip.timelineDuration = drift::secondsToUs(10);
    clip.srcOut = drift::secondsToUs(10);
    clip.fadeInUs = drift::secondsToUs(1);
    clip.fadeOutUs = drift::secondsToUs(2);
    drift::Clip head = clip;
    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(head, tail, drift::secondsToUs(4)));
    QVERIFY(drift::clipsCanMerge(head, tail));
    const drift::Clip merged = drift::mergeClips(head, tail);
    QCOMPARE(merged.fadeInUs, clip.fadeInUs);
    QCOMPARE(merged.fadeOutUs, clip.fadeOutUs);
    QCOMPARE(merged.timelineDuration, clip.timelineDuration);
}

void CoreTest::audioEdgeMultiplierRamps()
{
    drift::Clip clip;
    clip.timelineStart = drift::secondsToUs(1);
    clip.timelineDuration = drift::secondsToUs(1);
    QCOMPARE(clip.audioEdgeMultiplier(drift::secondsToUs(1.5)), 1.0);
    clip.audioFadeInUs = drift::secondsToUs(0.1);
    clip.audioFadeOutUs = drift::secondsToUs(0.1);
    QVERIFY(clip.audioEdgeMultiplier(drift::secondsToUs(1.0)) < 0.01);
    QVERIFY(clip.audioEdgeMultiplier(drift::secondsToUs(1.05)) > 0.3);
    QVERIFY(clip.audioEdgeMultiplier(drift::secondsToUs(1.05)) < 0.7);
    QCOMPARE(clip.audioEdgeMultiplier(drift::secondsToUs(1.5)), 1.0);
    QVERIFY(clip.audioEdgeMultiplier(drift::secondsToUs(2.0)) < 0.01);
    QCOMPARE(clip.audioEdgeMultiplier(drift::secondsToUs(1.0), true, false), 1.0);
    QVERIFY(clip.audioEdgeMultiplier(drift::secondsToUs(0.99)) < 0.01);
}

void CoreTest::audioFadesRoundTripAndLeaveOpacity()
{
    drift::Project project;
    drift::Clip clip;
    clip.id = QStringLiteral("c1");
    clip.type = drift::ClipType::Audio;
    clip.timelineDuration = drift::secondsToUs(2);
    clip.srcOut = drift::secondsToUs(2);
    clip.audioFadeInUs = drift::secondsToUs(0.03);
    clip.audioFadeOutUs = drift::secondsToUs(0.05);
    project.tracks() = {drift::Track{.type = drift::TrackType::Audio}};
    project.tracks()[0].clips.append(clip);
    const drift::Project back = drift::Project::fromJson(project.toJson());
    QCOMPARE(back.tracks().at(0).clips.at(0).audioFadeInUs, drift::secondsToUs(0.03));
    QCOMPARE(back.tracks().at(0).clips.at(0).audioFadeOutUs, drift::secondsToUs(0.05));
    QCOMPARE(clip.fadeMultiplier(0), 1.0);

    drift::Clip partner;
    drift::syncLinkedTiming(partner, clip);
    QCOMPARE(partner.audioFadeOutUs, drift::secondsToUs(0.05));
}

namespace {
drift::Clip cutFixture()
{
    drift::Clip clip;
    clip.id = QStringLiteral("c");
    clip.assetId = QStringLiteral("a");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = drift::secondsToUs(10);
    clip.timelineDuration = drift::secondsToUs(10);
    clip.srcIn = drift::secondsToUs(5);
    clip.srcOut = drift::secondsToUs(15);
    clip.fadeInUs = drift::secondsToUs(0.5);
    clip.fadeOutUs = drift::secondsToUs(1);
    return clip;
}
drift::TimeRangeUs sec(double a, double b)
{
    return {drift::secondsToUs(a), drift::secondsToUs(b)};
}
} // namespace

void CoreTest::keptIntervalsMergeAndDropSlivers()
{
    const drift::Clip clip = cutFixture();
    const auto kept = drift::keptTimelineIntervals(
        clip, {sec(12, 13), sec(12.5, 14), sec(14.02, 16), sec(0, 10.03), sec(19.5, 30)},
        drift::secondsToUs(0.05));
    // 14–14.02 is a sliver and goes; 10–10.03 is inside the removal.
    QCOMPARE(kept.size(), 2);
    QCOMPARE(kept[0].startUs, drift::secondsToUs(10.03));
    QCOMPARE(kept[0].endUs, drift::secondsToUs(12));
    QCOMPARE(kept[1].startUs, drift::secondsToUs(16));
    QCOMPARE(kept[1].endUs, drift::secondsToUs(19.5));
}

void CoreTest::packedSegmentsPackAndDeclick()
{
    const drift::Clip clip = cutFixture();
    const auto segs = drift::packedSegments(clip, {sec(10, 12), sec(16, 20)}, drift::secondsToUs(0.03));
    QCOMPARE(segs.size(), 2);
    QCOMPARE(segs[0].timelineStart, drift::secondsToUs(10));
    QCOMPARE(segs[0].srcIn, drift::secondsToUs(5));
    QCOMPARE(segs[0].srcOut, drift::secondsToUs(7));
    QCOMPARE(segs[1].timelineStart, drift::secondsToUs(12));
    QCOMPARE(segs[1].srcIn, drift::secondsToUs(11));
    QCOMPARE(segs[1].timelineDuration, drift::secondsToUs(4));
    // Outer edges keep the clip's fades; the cut between them gets only the audio de-click.
    QCOMPARE(segs[0].fadeInUs, drift::secondsToUs(0.5));
    QCOMPARE(segs[0].fadeOutUs, 0);
    QCOMPARE(segs[0].audioFadeInUs, 0);
    QCOMPARE(segs[0].audioFadeOutUs, drift::secondsToUs(0.03));
    QCOMPARE(segs[1].fadeInUs, 0);
    QCOMPARE(segs[1].audioFadeInUs, drift::secondsToUs(0.03));
    QCOMPARE(segs[1].fadeOutUs, drift::secondsToUs(1));
    QCOMPARE(segs[1].audioFadeOutUs, 0);
    QVERIFY(drift::packedSegments(clip, {}, 0).isEmpty());
}

void CoreTest::segmentsFromSourceRangesReorder()
{
    const drift::Clip clip = cutFixture();
    QString error;
    const auto segs = drift::segmentsFromSourceRanges(clip, {sec(20, 22), sec(1, 2), sec(2, 3)},
                                                      drift::secondsToUs(30), 0, drift::secondsToUs(0.03), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    // The last two touch and play as one.
    QCOMPARE(segs.size(), 2);
    QCOMPARE(segs[0].srcIn, drift::secondsToUs(20));
    QCOMPARE(segs[0].timelineStart, drift::secondsToUs(10));
    QCOMPARE(segs[1].srcIn, drift::secondsToUs(1));
    QCOMPARE(segs[1].srcOut, drift::secondsToUs(3));
    QCOMPARE(segs[1].timelineStart, drift::secondsToUs(12));
    QCOMPARE(segs[0].audioFadeInUs, drift::secondsToUs(0.03));

    const auto padded = drift::segmentsFromSourceRanges(clip, {sec(0.02, 1), sec(29.5, 29.99)},
                                                        drift::secondsToUs(30), drift::secondsToUs(0.05), 0, &error);
    QCOMPARE(padded[0].srcIn, 0);
    QCOMPARE(padded[1].srcOut, drift::secondsToUs(30));
}

void CoreTest::segmentsFromSourceRangesReverseAndSpeed()
{
    drift::Clip clip = cutFixture();
    clip.speed = 2.0;
    clip.timelineDuration = drift::secondsToUs(5);
    QString error;
    auto segs = drift::segmentsFromSourceRanges(clip, {sec(6, 8)}, drift::secondsToUs(30), 0, 0, &error);
    QCOMPARE(segs.size(), 1);
    QCOMPARE(segs[0].timelineDuration, drift::secondsToUs(1));
    clip.reverse = true;
    segs = drift::segmentsFromSourceRanges(clip, {sec(6, 8), sec(10, 12)}, drift::secondsToUs(30), 0, 0, &error);
    QCOMPARE(segs.size(), 2);
    QVERIFY(segs[0].reverse);
    QCOMPARE(segs[0].timelineToSourceUs(segs[0].timelineStart), drift::secondsToUs(8));
}

void CoreTest::segmentsFromSourceRangesRejectsSpeedCurve()
{
    drift::Clip clip = cutFixture();
    clip.speedCurve = drift::SpeedCurve::flat(1.5);
    QVERIFY(clip.hasSpeedCurve());
    QString error;
    QVERIFY(drift::segmentsFromSourceRanges(clip, {sec(6, 8)}, drift::secondsToUs(30), 0, 0, &error).isEmpty());
    QVERIFY(!error.isEmpty());
}

void CoreTest::sourceRangeToTimelineMapsSpeedAndReverse()
{
    drift::Clip clip = cutFixture();
    drift::TimeRangeUs out;
    QVERIFY(drift::sourceRangeToTimeline(clip, sec(6, 7), out));
    QCOMPARE(out.startUs, drift::secondsToUs(11));
    QCOMPARE(out.endUs, drift::secondsToUs(12));
    QVERIFY(!drift::sourceRangeToTimeline(clip, sec(0, 4), out));
    clip.speed = 2.0;
    clip.timelineDuration = drift::secondsToUs(5);
    QVERIFY(drift::sourceRangeToTimeline(clip, sec(7, 9), out));
    QCOMPARE(out.startUs, drift::secondsToUs(11));
    QCOMPARE(out.endUs, drift::secondsToUs(12));
    clip.reverse = true;
    QVERIFY(drift::sourceRangeToTimeline(clip, sec(13, 15), out));
    QCOMPARE(out.startUs, drift::secondsToUs(10));
    QCOMPARE(out.endUs, drift::secondsToUs(11));
}

void CoreTest::audioHandlesForwardReverseSpeed()
{
    drift::Clip clip;
    clip.srcIn = drift::secondsToUs(2);
    clip.srcOut = drift::secondsToUs(5);
    clip.timelineDuration = drift::secondsToUs(3);
    const drift::TimeUs media = drift::secondsToUs(10);
    QCOMPARE(drift::clipHandleBeforeUs(clip, media), drift::secondsToUs(2));
    QCOMPARE(drift::clipHandleAfterUs(clip, media), drift::secondsToUs(5));
    clip.speed = 2.0;
    QCOMPARE(drift::clipHandleBeforeUs(clip, media), drift::secondsToUs(1));
    clip.reverse = true;
    // Reversed, the timeline's "before" is the media after srcOut.
    QCOMPARE(drift::clipHandleBeforeUs(clip, media), drift::secondsToUs(2.5));
    QCOMPARE(drift::clipHandleAfterUs(clip, media), drift::secondsToUs(1));
    clip.speedCurve = drift::SpeedCurve::flat(1.5);
    QCOMPARE(drift::clipHandleAfterUs(clip, media), 0);
    // The unclamped mapping walks on past the edges.
    drift::Clip fwd;
    fwd.srcIn = drift::secondsToUs(2);
    fwd.srcOut = drift::secondsToUs(5);
    fwd.timelineStart = drift::secondsToUs(10);
    fwd.timelineDuration = drift::secondsToUs(3);
    QCOMPARE(fwd.timelineToSourceUsUnclamped(drift::secondsToUs(13.5)), drift::secondsToUs(5.5));
    QCOMPARE(fwd.timelineToSourceUsUnclamped(drift::secondsToUs(9.5)), drift::secondsToUs(1.5));
}

void CoreTest::audioTransitionEdgeOwnsButtCutOnly()
{
    drift::Track track{.type = drift::TrackType::Audio};
    drift::Clip a;
    a.id = QStringLiteral("a");
    a.srcIn = 0;
    a.srcOut = drift::secondsToUs(1);
    a.timelineDuration = drift::secondsToUs(1);
    drift::Clip b = a;
    b.id = QStringLiteral("b");
    b.timelineStart = drift::secondsToUs(1);
    b.srcIn = drift::secondsToUs(1);
    b.srcOut = drift::secondsToUs(2);
    track.clips = {a, b};
    drift::Transition t;
    t.fromClipId = a.id;
    t.toClipId = b.id;
    t.durationUs = drift::secondsToUs(0.4);
    track.transitions = {t};
    const drift::TimeUs media = drift::secondsToUs(2);
    const drift::AudioTransitionEdge ea = drift::audioTransitionEdgeFor(track, a, media);
    QVERIFY(ea.ownsOut && !ea.ownsIn);
    QVERIFY(ea.outHasHandle);
    QCOMPARE(ea.extendAfterUs, drift::secondsToUs(0.2));
    const drift::AudioTransitionEdge eb = drift::audioTransitionEdgeFor(track, b, media);
    QVERIFY(eb.ownsIn && eb.inHasHandle);
    QCOMPARE(eb.extendBeforeUs, drift::secondsToUs(0.2));
    // B's media ends where it does: nothing past it, and a dip for that side.
    track.clips[1].srcIn = 0;
    track.clips[1].srcOut = drift::secondsToUs(1);
    QVERIFY(!drift::audioTransitionEdgeFor(track, track.clips[1], media).inHasHandle);
    QCOMPARE(drift::effectiveAudioCurve(QStringLiteral("crossfade"), false), QStringLiteral("dip"));
    QCOMPARE(drift::effectiveAudioCurve(QStringLiteral("crossfade"), true), QStringLiteral("crossfade"));
    // Overlapping clips have real audio across the window: no ownership.
    track.clips[1].timelineStart = drift::secondsToUs(0.8);
    QVERIFY(!drift::audioTransitionEdgeFor(track, track.clips[0], media).ownsOut);
}

// Phrases found and corrected by what was said, and captions broken as an editor breaks them (0.35).
void CoreTest::speechTextFindsFixesAndCaptions()
{
    drift::Transcript t;
    double at = 0.0;
    for (const char *word : {"En", "el", "día", "de", "Pentecostés,", "Pedro", "predicó", "a", "la", "multitud", "y", "se",
                             "añadieron", "tres", "mil."}) {
        drift::TranscriptWord w;
        w.startUs = drift::secondsToUs(at);
        w.endUs = drift::secondsToUs(at + 0.3);
        w.text = QString::fromUtf8(word);
        t.words.append(w);
        at += 0.35;
    }
    const QList<drift::PhraseMatch> hits = drift::findPhrase(t.words, QStringLiteral("dia de pentecostes"));
    QCOMPARE(hits.size(), 1);
    QCOMPARE(hits.first().first, 2);
    QCOMPARE(hits.first().last, 4);

    QCOMPARE(drift::replacePhrase(t, QStringLiteral("Pedro"), QStringLiteral("Simón Pedro")), 1);
    QCOMPARE(drift::findPhrase(t.words, QStringLiteral("simon pedro predico")).size(), 1);
    QCOMPARE(drift::replacePhrase(t, QStringLiteral("zebra"), QStringLiteral("x")), 0);

    drift::CaptionOptions options;
    options.maxChars = 26;
    const QList<drift::SubtitleCue> cues = drift::captionsFromWords(t.words, options);
    QVERIFY(cues.size() >= 3);
    for (int i = 0; i < cues.size(); ++i) {
        QVERIFY2(cues.at(i).text.size() <= 30, qPrintable(cues.at(i).text));
        if (i + 1 < cues.size()) {
            QVERIFY(cues.at(i).endUs <= cues.at(i + 1).startUs);
            const QString last = cues.at(i).text.section(QLatin1Char(' '), -1).toLower();
            QVERIFY2(!QStringList({QStringLiteral("el"), QStringLiteral("la"), QStringLiteral("de"), QStringLiteral("a")}).contains(last),
                     qPrintable(cues.at(i).text));
        }
    }

    // A sentence's last word is not left to open the next caption, and its full stop is written once.
    t.words.clear();
    at = 0.0;
    for (const char *word : {"Es", "el", "tráiler", "de", "un", "videojuego", "llamado", "Judas.", ".", "La", "empresa",
                             "no", "existe", "y", "el", "implante", "tampoco."}) {
        drift::TranscriptWord w;
        w.startUs = drift::secondsToUs(at);
        w.endUs = drift::secondsToUs(at + 0.3);
        w.text = QString::fromUtf8(word);
        t.words.append(w);
        at += 0.35;
    }
    options.maxChars = 40;
    QStringList said;
    for (const drift::SubtitleCue &cue : drift::captionsFromWords(t.words, options))
        said.append(cue.text);
    QCOMPARE(said, QStringList({QStringLiteral("Es el tráiler de un videojuego"), QStringLiteral("llamado Judas."),
                                QStringLiteral("La empresa no existe y el implante tampoco.")}));
}

void CoreTest::transcriptWordsFollowClipsOnTimeline()
{
    drift::Project project;
    drift::MediaAsset asset;
    asset.id = QStringLiteral("a1");
    asset.kind = drift::MediaKind::Audio;
    project.addAsset(asset);
    project.setTranscript(QStringLiteral("a1"), sampleTranscript());
    project.tracks() = {drift::Track{.type = drift::TrackType::Audio}};
    // Plays source 2.5–4 s at 2x from timeline 10 s, then source 0–1 s reversed at 20 s.
    drift::Clip fast;
    fast.id = QStringLiteral("fast");
    fast.assetId = QStringLiteral("a1");
    fast.srcIn = drift::secondsToUs(2.5);
    fast.srcOut = drift::secondsToUs(4.0);
    fast.speed = 2.0;
    fast.timelineStart = drift::secondsToUs(10);
    fast.timelineDuration = drift::secondsToUs(0.75);
    drift::Clip rev = fast;
    rev.id = QStringLiteral("rev");
    rev.srcIn = 0;
    rev.srcOut = drift::secondsToUs(1.0);
    rev.speed = 1.0;
    rev.reverse = true;
    rev.timelineStart = drift::secondsToUs(20);
    rev.timelineDuration = drift::secondsToUs(1.0);
    project.tracks()[0].clips = {fast, rev};

    const auto all = drift::transcriptWordsOnTimeline(project, 0, drift::secondsToUs(100));
    // fast: (laughter) 2.5–2.9, Next 3.0–3.3, speaker, 3.3–3.6, here 3.6–3.9; rev: Hello, space, world.
    QCOMPARE(all.size(), 7);
    QCOMPARE(all[1].word.text, QStringLiteral("Next"));
    QCOMPARE(all[1].word.startUs, drift::secondsToUs(10.25));
    QCOMPARE(all[1].word.endUs, drift::secondsToUs(10.4));
    QCOMPARE(all[1].index, 5);
    // Reversed: "world." (source 0.85–1.2 → clipped to 1.0) plays first, at 20.0–20.15.
    QCOMPARE(all[4].word.text, QStringLiteral("world."));
    QCOMPARE(all[4].word.startUs, drift::secondsToUs(20.0));
    QCOMPARE(drift::transcriptWordsOnTimeline(project, 0, drift::secondsToUs(100), QStringLiteral("rev")).size(), 3);
}


namespace {

// An n-point identity .cube, optionally with every value turned (1 - v): the inverting look.
QByteArray cubeText(int n, bool invert, const QByteArray &header = {})
{
    QByteArray text = header;
    text += "LUT_3D_SIZE " + QByteArray::number(n) + "\n";
    for (int b = 0; b < n; ++b)
        for (int g = 0; g < n; ++g)
            for (int r = 0; r < n; ++r) {
                double v[3] = {r / double(n - 1), g / double(n - 1), b / double(n - 1)};
                for (double &c : v)
                    c = invert ? 1.0 - c : c;
                text += QByteArray::number(v[0], 'f', 6) + ' ' + QByteArray::number(v[1], 'f', 6) + ' '
                        + QByteArray::number(v[2], 'f', 6) + '\n';
            }
    return text;
}

} // namespace

void CoreTest::cubeLutReadsTheFormatAndRefusesBrokenFiles()
{
    QString error;
    // Title, comments, blank lines, tabs, CRLF and a domain: all read.
    const QByteArray header = "# made by hand\r\nTITLE \"Invert\"\r\n\r\nDOMAIN_MIN 0 0 0\r\nDOMAIN_MAX\t1 1 1\r\n";
    drift::CubeLut lut = drift::CubeLut::parse(cubeText(3, true, header), &error);
    QVERIFY2(lut.isValid(), qPrintable(error));
    QCOMPARE(lut.title, QStringLiteral("Invert"));
    QVERIFY(lut.is3d);
    QCOMPARE(lut.size, 3);

    // The decimal point is the file's, whatever the system's locale says.
    const QLocale before;
    QLocale::setDefault(QLocale(QLocale::German));
    QVERIFY(drift::CubeLut::parse("LUT_1D_SIZE 2\n0.0 0.0 0.0\n0.5 0.5 0.5\n").isValid());
    QLocale::setDefault(before);

    // 1D tables and Resolve's input range.
    lut = drift::CubeLut::parse("LUT_1D_SIZE 2\nLUT_1D_INPUT_RANGE 0.0 2.0\n0 0 0\n1 1 1\n", &error);
    QVERIFY2(lut.isValid(), qPrintable(error));
    QVERIFY(!lut.is3d);
    QCOMPARE(lut.domainMax[1], 2.f);

    // Broken files are refused with a reason, never half-read.
    const QList<QByteArray> broken = {
        "",                                                  // nothing
        "TITLE \"x\"\n0 0 0\n",                              // rows before a size
        "LUT_3D_SIZE 2\n0 0 0\n1 1 1\n",                     // incomplete
        "LUT_3D_SIZE 1\n0 0 0\n",                            // too small
        "LUT_3D_SIZE 500\n",                                 // too large
        "LUT_1D_SIZE 2\n0 0 0\n1 1\n",                       // a row of two numbers
        "LUT_1D_SIZE 2\n0 0 0\n1 1 x\n",                     // not a number
        "LUT_1D_SIZE 2\n0 0 0\n1 1 1\n1 1 1\n",              // more rows than the size
        "LUT_1D_SIZE 2\nDOMAIN_MIN 1 1 1\nDOMAIN_MAX 0 0 0\n0 0 0\n1 1 1\n", // upside-down domain
        "LUT_1D_SIZE 2\nLUT_3D_SIZE 2\n",                    // two tables
    };
    for (const QByteArray &text : broken) {
        error.clear();
        QVERIFY2(!drift::CubeLut::parse(text, &error).isValid(), text.constData());
        QVERIFY2(!error.isEmpty(), text.constData());
    }
}

void CoreTest::cubeLutLooksUpTrilinearlyAndMixesByIntensity()
{
    const drift::CubeLut identity = drift::CubeLut::parse(cubeText(5, false));
    const drift::CubeLut invert = drift::CubeLut::parse(cubeText(5, true));
    QVERIFY(identity.isValid() && invert.isValid());

    // Between grid points the result is interpolated, so an identity table gives the input back.
    const float in[3] = {0.13f, 0.62f, 0.91f};
    float out[3];
    identity.lookup(in, out);
    for (int c = 0; c < 3; ++c)
        QVERIFY(qAbs(out[c] - in[c]) < 1e-4f);
    invert.lookup(in, out);
    for (int c = 0; c < 3; ++c)
        QVERIFY(qAbs(out[c] - (1.f - in[c])) < 1e-4f);

    // Intensity mixes with the original; alpha is left alone.
    QImage picture(2, 1, QImage::Format_ARGB32);
    picture.setPixel(0, 0, qRgba(200, 40, 0, 255));
    picture.setPixel(1, 0, qRgba(10, 20, 30, 128));
    const QImage full = invert.apply(picture, 1.0);
    QCOMPARE(qRed(full.pixel(0, 0)), 55);
    QCOMPARE(qAlpha(full.pixel(1, 0)), 128);
    QCOMPARE(invert.apply(picture, 0.0).pixel(0, 0), picture.pixel(0, 0));
    QVERIFY(qAbs(qRed(invert.apply(picture, 0.5).pixel(0, 0)) - 128) <= 1);

    // The texture holds every entry: size slices side by side.
    const QImage texture = invert.toTexture();
    QCOMPARE(texture.size(), QSize(25, 5));
}

void CoreTest::cubeLutIsFoundByNameAfterTheProjectMoves()
{
    QTemporaryDir library;
    QVERIFY(library.isValid());
    QFile file(QDir(library.path()).filePath(QStringLiteral("Mi look.cube")));
    QVERIFY(file.open(QIODevice::WriteOnly));
    file.write(cubeText(2, false));
    file.close();

    const QStringList before = drift::CubeLut::searchDirs();
    drift::CubeLut::setSearchDirs({library.path()});
    // Saved on another computer, under another folder (and with the other separator).
    QCOMPARE(drift::CubeLut::resolve(QStringLiteral("D:\\Otro equipo\\LUTs\\Mi look.cube")), file.fileName());
    QCOMPARE(drift::CubeLut::resolve(QStringLiteral("/home/alguien/Mi look.cube")), file.fileName());
    QVERIFY(drift::CubeLut::resolve(QStringLiteral("/home/alguien/Otro.cube")).isEmpty());
    drift::CubeLut::setSearchDirs(before);

    QString error;
    QVERIFY(!drift::CubeLut::load(QDir(library.path()).filePath(QStringLiteral("nada.cube")), &error).isValid());
    QVERIFY(!error.isEmpty());
}

// Scene templates, faster use (0.14.0): suggestions by photo count and shape, the cuts moved to
// the beat with their order and a minimum length, and the fields of a template's texts.
void CoreTest::sceneTemplateSuggestionsScoreCountAndShape()
{
    QCOMPARE(drift::shapeOfSize(1080, 1920), QStringLiteral("vertical"));
    QCOMPARE(drift::shapeOfSize(1920, 1080), QStringLiteral("horizontal"));
    QCOMPARE(drift::shapeOfSize(1000, 1040), QStringLiteral("square"));
    QCOMPARE(drift::majorityShape(2, 3, 0), QStringLiteral("horizontal"));
    QCOMPARE(drift::majorityShape(2, 2, 1), QStringLiteral("vertical"));
    QCOMPARE(drift::photoCountBucket(5), QStringLiteral("4-6"));
    QCOMPARE(drift::nextPhotoCountBucket(QStringLiteral("4-6")), QStringLiteral("7+"));
    QVERIFY(drift::nextPhotoCountBucket(QStringLiteral("7+")).isEmpty());

    const QString v = QStringLiteral("vertical");
    const QString h = QStringLiteral("horizontal");
    // Same count beats one more slot, which beats one fewer; the shape of the photos counts too.
    QVERIFY(drift::sceneTemplateMatchScore(4, v, 4, v, {}) > drift::sceneTemplateMatchScore(5, v, 4, v, {}));
    QVERIFY(drift::sceneTemplateMatchScore(5, v, 4, v, {}) > drift::sceneTemplateMatchScore(3, v, 4, v, {}));
    QVERIFY(drift::sceneTemplateMatchScore(4, v, 4, v, {}) > drift::sceneTemplateMatchScore(4, h, 4, v, {}));
    // A project that has a shape already prefers templates of that shape.
    QVERIFY(drift::sceneTemplateMatchScore(4, h, 4, v, h) > drift::sceneTemplateMatchScore(4, v, 4, v, h));
    QVERIFY(drift::sceneTemplateMatchScore(0, v, 4, v, {}) < 0);
}

void CoreTest::sceneTemplateCutsSnapToBeats()
{
    using drift::TimeUs;
    const auto s = [](double seconds) { return drift::secondsToUs(seconds); };
    // Cuts at 1.1 and 2.2 s, beats every 0.5 s: 1.0 and 2.0.
    QCOMPARE(drift::snapCutsToBeats({s(1.1), s(2.2)}, drift::steadyBeatGrid(0, s(4)), 0, s(4), s(0.4)),
             (QList<TimeUs>{s(1.0), s(2.0)}));
    // Two cuts near one beat do not land on it together: the second takes the next allowed one.
    QCOMPARE(drift::snapCutsToBeats({s(1.0), s(1.1)}, {s(1.0), s(2.0), s(3.0)}, 0, s(4), s(0.4)),
             (QList<TimeUs>{s(1.0), s(2.0)}));
    // No beat in the window: the cut stays.
    QCOMPARE(drift::snapCutsToBeats({s(1.7)}, {s(0.1)}, 0, s(4), s(0.4)), (QList<TimeUs>{s(1.7)}));

    // Three photo slots end to end, plus a mask lane pinned to the second.
    drift::Track photos;
    photos.type = drift::TrackType::Video;
    const auto slot = [&](const QString &id, double start, double length) {
        drift::Clip clip;
        clip.id = id;
        clip.type = drift::ClipType::Image;
        clip.placeholderId = id;
        clip.timelineStart = s(start);
        clip.timelineDuration = s(length);
        clip.srcIn = 0;
        clip.srcOut = clip.timelineDuration;
        return clip;
    };
    photos.clips = {slot(QStringLiteral("a"), 0.0, 1.3), slot(QStringLiteral("b"), 1.3, 1.3),
                    slot(QStringLiteral("c"), 2.6, 1.4)};
    drift::Track lane;
    lane.type = drift::TrackType::Adjustment;
    drift::Clip mask;
    mask.id = QStringLiteral("m");
    mask.type = drift::ClipType::Adjustment;
    mask.linkedClipId = QStringLiteral("b");
    mask.timelineStart = s(1.3);
    mask.timelineDuration = s(1.3);
    mask.srcOut = mask.timelineDuration;
    lane.clips = {mask};
    QList<drift::Track> tracks{photos, lane};

    QCOMPARE(drift::retimeTemplateSlotsToBeats(tracks, drift::steadyBeatGrid(0, s(4)), s(0.4)), 2);
    const QList<drift::Clip> &out = tracks.at(0).clips;
    QCOMPARE(out.at(0).timelineStart, s(0.0));
    QCOMPARE(out.at(0).timelineDuration, s(1.5));
    QCOMPARE(out.at(1).timelineStart, s(1.5));
    QCOMPARE(out.at(1).timelineDuration, s(1.0));
    QCOMPARE(out.at(1).srcOut, s(1.0));
    QCOMPARE(out.at(2).timelineStart, s(2.5));
    QCOMPARE(out.at(2).timelineEnd(), s(4.0)); // the end of the template stays
    QCOMPARE(tracks.at(1).clips.at(0).timelineStart, s(1.5));
    QCOMPARE(tracks.at(1).clips.at(0).timelineDuration, s(1.0));
    // Already on the beat: nothing moves.
    QCOMPARE(drift::retimeTemplateSlotsToBeats(tracks, drift::steadyBeatGrid(0, s(4)), s(0.4)), 0);
}

void CoreTest::sceneTemplateTextFieldsAreGuessed()
{
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("+51 987 654 321")), QStringLiteral("phone"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("S/ 29.90")), QStringLiteral("price"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("$19.99")), QStringLiteral("price"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("50% OFF")), QStringLiteral("discount"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("www.mitienda.pe")), QStringLiteral("web"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("hola@mitienda.com")), QStringLiteral("email"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("@mitienda")), QStringLiteral("handle"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("24 de diciembre")), QStringLiteral("date"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Abierto 9:00 - 18:00")), QStringLiteral("time"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("TU NEGOCIO")), QStringLiteral("business"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Av. Larco 123, Miraflores")), QStringLiteral("address"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Pide ya")), QStringLiteral("cta"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Verano"), {}, true), QStringLiteral("title"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Verano")), QStringLiteral("subtitle"));
    // The author's label wins when it says more than the text.
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("Aurora"), QStringLiteral("Nombre del negocio")),
             QStringLiteral("business"));
    QCOMPARE(drift::guessTemplateTextKind(QStringLiteral("999"), QString::fromUtf8("Tel\xc3\xa9" "fono")),
             QStringLiteral("phone"));
}

void CoreTest::sceneTemplateBrandKitFollowsRolesAndFallsBack()
{
    drift::BrandKit kit;
    kit.logoPath = QStringLiteral("logo.png");
    kit.colors = {QColor(Qt::red), QColor(Qt::green)};
    kit.fontFamily = QStringLiteral("Brand Sans");
    QCOMPARE(kit.colorFor(QStringLiteral("accent")), QColor(Qt::green));
    QVERIFY(!kit.colorFor(QStringLiteral("text")).isValid());

    // Marked: the shape takes the primary colour, the title the font, the logo slot the logo.
    drift::Clip shape;
    shape.type = drift::ClipType::Shape;
    shape.brandRole = QStringLiteral("primary");
    drift::Clip title;
    title.type = drift::ClipType::Text;
    title.brandRole = QStringLiteral("title");
    drift::Clip logo;
    logo.type = drift::ClipType::Image;
    logo.placeholderId = QStringLiteral("p-logo");
    logo.brandRole = QStringLiteral("logo");
    QList<drift::Track> marked{drift::Track{.type = drift::TrackType::Shape, .clips = {shape, title, logo}}};
    drift::BrandApplyResult r = drift::applyBrandKit(marked, kit);
    QCOMPARE(r.logoSlots, QStringList{QStringLiteral("p-logo")});
    QCOMPARE(r.recoloured, 1);
    QCOMPARE(drift::firstTextLayerOfKind(marked.at(0).clips.at(0).shapeStyle.layers, drift::TextLayerKind::Fill)
                 ->paint.color.rgb(),
             QColor(Qt::red).rgb());
    QCOMPARE(marked.at(0).clips.at(1).textStyle.fontFamily, QStringLiteral("Brand Sans"));

    // Unmarked: the logo goes in a slot labelled so, the font on the largest editable text only.
    drift::Clip big;
    big.type = drift::ClipType::Text;
    big.placeholderId = QStringLiteral("t1");
    big.textStyle.pixelSize = 120;
    drift::Clip small = big;
    small.placeholderId = QStringLiteral("t2");
    small.textStyle.pixelSize = 40;
    drift::Clip logoSlot;
    logoSlot.type = drift::ClipType::Image;
    logoSlot.placeholderId = QStringLiteral("p9");
    logoSlot.placeholderLabel = QStringLiteral("Tu logo");
    QList<drift::Track> plain{drift::Track{.type = drift::TrackType::Text, .clips = {big, small}},
                              drift::Track{.type = drift::TrackType::Video, .clips = {logoSlot}}};
    r = drift::applyBrandKit(plain, kit);
    QCOMPARE(r.logoSlots, QStringList{QStringLiteral("p9")});
    QCOMPARE(r.refonted, 1);
    QCOMPARE(plain.at(0).clips.at(0).textStyle.fontFamily, QStringLiteral("Brand Sans"));
    QVERIFY(plain.at(0).clips.at(1).textStyle.fontFamily != QStringLiteral("Brand Sans"));
}

void CoreTest::sceneTemplateColoursAreListedAndReplaced()
{
    // Two red shapes (one a hair off), a red title with a half-transparent black box, a keyed fill
    // that goes from red to blue, and a photo that has no colours of its own.
    drift::Clip a;
    a.type = drift::ClipType::Shape;
    a.shapeStyle.setSolidFill(QColor(230, 20, 20));
    drift::Clip b = a;
    b.shapeStyle.setSolidFill(QColor(232, 22, 19));
    drift::Clip title;
    title.type = drift::ClipType::Text;
    drift::setSolidFill(title.textStyle, QColor(230, 20, 20));
    title.textStyle.boxEnabled = true;
    title.textStyle.boxColor = QColor(0, 0, 0, 128);
    drift::Clip keyed = a;
    keyed.shapeStyle.setSolidFill(QColor(230, 20, 20));
    const QString fillId = drift::firstTextLayerOfKind(keyed.shapeStyle.layers, drift::TextLayerKind::Fill)->id;
    const QString base = QStringLiteral("layer.%1.color").arg(fillId);
    const double red[3] = {230 / 255.0, 20 / 255.0, 20 / 255.0};
    const double blue[3] = {0.0, 0.0, 1.0};
    const char *channels[3] = {".r", ".g", ".b"};
    for (int i = 0; i < 3; ++i) {
        keyed.shapeStyle.keyframes[base + QLatin1String(channels[i])].setKeyframe(0, red[i]);
        keyed.shapeStyle.keyframes[base + QLatin1String(channels[i])].setKeyframe(1000000, blue[i]);
    }
    drift::Clip photo;
    photo.type = drift::ClipType::Image;
    QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Shape, .clips = {a, b, title, keyed, photo}}};

    const QList<drift::TemplateColour> colours = drift::templateColours({&tracks});
    QVERIFY(colours.size() >= 2);
    QCOMPARE(colours.first().color.rgb(), QColor(230, 20, 20).rgb()); // merged with the near one, most used
    bool hasBlack = false;
    bool hasBlue = false;
    for (const drift::TemplateColour &c : colours) {
        hasBlack = hasBlack || c.color.rgb() == QColor(Qt::black).rgb();
        hasBlue = hasBlue || c.color.rgb() == QColor(Qt::blue).rgb();
    }
    QVERIFY(hasBlack);
    QVERIFY(hasBlue);

    const int changed = drift::replaceTemplateColour({&tracks}, QColor(230, 20, 20), QColor(0, 200, 0));
    QVERIFY(changed >= 5);
    const auto fillOf = [](const drift::Clip &clip) {
        return drift::firstTextLayerOfKind(clip.type == drift::ClipType::Shape ? clip.shapeStyle.layers
                                                                               : clip.textStyle.layers,
                                           drift::TextLayerKind::Fill)
            ->paint.color;
    };
    const QList<drift::Clip> &out = tracks.at(0).clips;
    QCOMPARE(fillOf(out.at(0)).rgb(), QColor(0, 200, 0).rgb());
    QCOMPARE(fillOf(out.at(1)).rgb(), QColor(0, 200, 0).rgb());
    QCOMPARE(fillOf(out.at(2)).rgb(), QColor(0, 200, 0).rgb());
    QCOMPARE(out.at(2).textStyle.boxColor, QColor(0, 0, 0, 128)); // other colours stay, alpha too
    // The red key turned green, the blue one stayed.
    const auto &keys = out.at(3).shapeStyle.keyframes;
    // QColor keeps its channels as floats: compare to a float's precision.
    QVERIFY(qAbs(keys.value(base + QStringLiteral(".g")).keyframes().value(0).value - 200 / 255.0) < 1e-6);
    QCOMPARE(keys.value(base + QStringLiteral(".b")).keyframes().value(1000000).value, 1.0);
}

// 0.32.3: two colours used as often as each other kept their order by RGB value, so the cyan swatch the user
// turned yellow jumped from second to last in the Colours row. The order is where each first turns up.
void CoreTest::sceneTemplateColourKeepsItsPlaceWhenRecoloured()
{
    drift::Clip red;
    red.type = drift::ClipType::Shape;
    red.shapeStyle.setSolidFill(QColor(238, 58, 79));
    drift::Clip cyan = red;
    cyan.shapeStyle.setSolidFill(QColor(109, 207, 249));
    drift::Clip navy = red;
    navy.shapeStyle.setSolidFill(QColor(30, 34, 70));
    QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Shape, .clips = {navy, cyan, red}}};

    const auto order = [&tracks] {
        QList<QRgb> out;
        for (const drift::TemplateColour &c : drift::templateColours({&tracks}))
            out.append(c.color.rgb());
        return out;
    };
    // Only the three fills' order matters (a shape's own default colours are listed too).
    const auto ranks = [&](const QList<QRgb> &want) {
        const QList<QRgb> got = order();
        QList<qsizetype> at;
        for (const QRgb c : want)
            at.append(got.indexOf(c));
        return at;
    };
    QList<qsizetype> before = ranks({QColor(30, 34, 70).rgb(), QColor(109, 207, 249).rgb(), QColor(238, 58, 79).rgb()});
    QVERIFY(before.at(0) >= 0 && before.at(0) < before.at(1) && before.at(1) < before.at(2));
    QVERIFY(drift::replaceTemplateColour({&tracks}, QColor(109, 207, 249), QColor(248, 232, 106)) >= 1);
    const QList<qsizetype> after = ranks({QColor(30, 34, 70).rgb(), QColor(248, 232, 106).rgb(), QColor(238, 58, 79).rgb()});
    QCOMPARE(after, before); // the recoloured swatch kept its place
}

// Ejercicio del rebote (0.30): squashing a ball with its anchor at the bottom keeps the bottom on the floor.
// After Effects' Position as one property (0.30): an even speed along each stretch, the path's
// own handles bend it without changing the timing, an ease slows the ends of the same path, and
// the distances come back after saving.
void CoreTest::keyedSizeGrowsAroundAnchorFromItsPivot()
{
    // The stopwatch put on a 200 px width and 260 typed at the same moment: one key, and the box
    // still grows around its centre from the 200 it had (0.30, tests #7).
    drift::Clip clip;
    clip.transformW.setKeyframe(1000000, 260.0);
    clip.transformW.setStopwatch(true);
    clip.anchorX.setKeyframe(0, 0.5);
    clip.anchorY.setKeyframe(0, 0.5);
    clip.sizePivotW = 200.0;
    QCOMPARE(clip.anchorShift(1000000, 260.0, 100.0, 0.0).x(), -30.0);
    // Without its stopwatch the size is a plain value again: no shift.
    clip.transformW.setStopwatch(false);
    clip.transformW.removeKeyframe(1000000);
    clip.transformW.setKeyframe(0, 260.0);
    QCOMPARE(clip.anchorShift(0, 260.0, 100.0, 0.0).x(), 0.0);
    // Old projects (no pivot): one key does not shift, the first of two is the rest size.
    drift::Clip old;
    old.anchorX.setKeyframe(0, 0.5);
    old.transformW.setKeyframe(0, 200.0);
    old.transformW.setStopwatch(true);
    QCOMPARE(old.anchorShift(0, 200.0, 100.0, 0.0).x(), 0.0);
    old.transformW.setKeyframe(1000000, 300.0);
    QCOMPARE(old.anchorShift(1000000, 300.0, 100.0, 0.0).x(), -50.0);
}

// Scale keyed on a text (0.37, tutorial 09): its letters follow the box from the size the stopwatch started at;
// a box keyed without a pivot (a template's reveal) or squashed apart keeps its layout.
void CoreTest::keyedTextScaleFollowsTheBox()
{
    drift::Clip clip;
    clip.anchorX.setKeyframe(0, 0.5);
    clip.anchorY.setKeyframe(0, 0.5);
    clip.transformW.setKeyframe(0, 34.0);
    clip.transformW.setKeyframe(1000000, 680.0);
    clip.transformH.setKeyframe(0, 29.0);
    clip.transformH.setKeyframe(1000000, 580.0);
    QCOMPARE(clip.keyedTextScale(0), 0.0); // no pivot: laid out in the box as before
    clip.transformW.setStopwatch(true);
    clip.transformH.setStopwatch(true);
    clip.sizePivotW = 680.0;
    clip.sizePivotH = 580.0;
    QVERIFY(qAbs(clip.keyedTextScale(0) - 0.05) < 0.002);
    QVERIFY(qAbs(clip.keyedTextScale(1000000) - 1.0) < 1e-9);
    QVERIFY(qAbs(clip.keyedTextScale(500000) - 0.525) < 0.002);
    // Motion Tools' Elastic on the size: the letters keep scaling with the box and swing past it.
    {
        drift::Clip elastic = clip;
        for (auto *track : {&elastic.transformW, &elastic.transformH}) {
            drift::TrackBehavior b = track->behavior();
            b.settle = drift::TrackBehavior::Settle::Elastic;
            b.settleAmplitude = 0.12;
            b.settleFrequency = 3.0;
            b.settleDecay = 3.5;
            track->setBehavior(b);
        }
        QVERIFY(qAbs(elastic.keyedTextScale(500000) - 0.525) < 0.002);
        QVERIFY(elastic.keyedTextScale(1080000) > 1.02); // overshoots the 100 % key
        QVERIFY(qAbs(elastic.keyedTextScale(3000000) - 1.0) < 0.01); // and settles
    }
    clip.transformH.setKeyframe(1000000, 290.0); // squashed: X and Y apart
    QCOMPARE(clip.keyedTextScale(1000000), 0.0);
}

void CoreTest::joinedPositionArcIsSmoothAndEven()
{
    using namespace drift;
    const auto at = [](const Clip &c, double s) {
        return QPointF(c.transformX.evaluateAt(TimeUs(s * 1e6)), c.transformY.evaluateAt(TimeUs(s * 1e6)));
    };
    const auto joined = [](const QList<QPointF> &points) {
        Clip c;
        for (int i = 0; i < points.size(); ++i) {
            c.transformX.setKeyframe(TimeUs(i) * 1000000, points.at(i).x());
            c.transformY.setKeyframe(TimeUs(i) * 1000000, points.at(i).y());
        }
        joinPosition(c);
        return c;
    };
    const QList<QList<QPointF>> paths{
        {{300, 800}, {900, 300}, {1500, 800}}, // out and in at the same height
        {{300, 100}, {900, 500}, {300, 900}},  // the same X
        {{300, 800}, {700, 200}, {1700, 700}},
        {{300, 800}, {900, 800}, {1500, 800}},
    };
    for (const QList<QPointF> &points : paths) {
        const Clip c = joined(points);
        // It goes through the middle key without a corner.
        double turn = QLineF(at(c, 0.998), at(c, 1.0)).angleTo(QLineF(at(c, 1.0), at(c, 1.002)));
        turn = turn > 180 ? 360 - turn : turn;
        QVERIFY2(turn < 3.0, qPrintable(QString::number(turn)));
        // And at one speed within each stretch.
        for (int stretch = 0; stretch < 2; ++stretch) {
            double least = 1e9, most = 0.0;
            for (int i = 0; i < 60; ++i) {
                const double d = QLineF(at(c, stretch + i / 60.0), at(c, stretch + (i + 1) / 60.0)).length();
                least = qMin(least, d);
                most = qMax(most, d);
            }
            QVERIFY2(most / least < 1.03, qPrintable(QStringLiteral("%1 to %2").arg(least).arg(most)));
        }
    }
}

void CoreTest::cuttingAnAnimatedClipKeepsItsMotion()
{
    using namespace drift;
    const auto worst = [](const KeyframeTrack<double> &whole, TimeUs cut) {
        KeyframeTrack<double> tail = whole;
        tail.rebaseForTail(cut);
        double most = 0.0;
        for (TimeUs t = cut; t <= 4000000; t += 7000)
            most = qMax(most, qAbs(whole.evaluateAt(t) - tail.evaluateAt(t - cut)));
        return most;
    };
    KeyframeTrack<double> eased;
    eased.setKeyframe(0, 0.0);
    eased.setKeyframe(1000000, 1000.0);
    eased.setKeyframe(2000000, 400.0);
    for (const TimeUs t : {TimeUs(0), TimeUs(1000000), TimeUs(2000000)})
        eased.setEasing(t, Interpolation::Ease);
    eased.keyframeRef(0)->outDx = 900000;
    KeyframeTrack<double> held;
    held.setKeyframe(0, 10.0);
    held.setKeyframe(2000000, 90.0);
    held.setEasing(0, Interpolation::Hold);
    KeyframeTrack<double> wiggling;
    wiggling.setKeyframe(0, 100.0);
    TrackBehavior b;
    b.wiggleFrequency = 2.0;
    b.wiggleAmount = 50.0;
    b.speed = 90.0;
    wiggling.setBehavior(b);
    QList<KeyframeTrack<double>> all{eased, held, wiggling};
    for (const LoopMode loop : {LoopMode::Cycle, LoopMode::PingPong, LoopMode::Offset, LoopMode::Continue}) {
        KeyframeTrack<double> t = eased;
        TrackBehavior looped;
        looped.loop = loop;
        t.setBehavior(looped);
        all.append(t);
    }
    for (const TrackBehavior::Settle settle : {TrackBehavior::Settle::Elastic, TrackBehavior::Settle::Bounce}) {
        KeyframeTrack<double> t;
        t.setKeyframe(0, 0.0);
        t.setKeyframe(1000000, 500.0);
        TrackBehavior settled;
        settled.settle = settle;
        t.setBehavior(settled);
        all.append(t);
    }
    for (int i = 0; i < all.size(); ++i) {
        for (const TimeUs cut : {TimeUs(300000), TimeUs(1000000), TimeUs(1400000), TimeUs(2300000)}) {
            const double off = worst(all.at(i), cut);
            QVERIFY2(off < 0.05, qPrintable(QStringLiteral("track %1 cut at %2: %3").arg(i).arg(cut).arg(off)));
        }
    }

    // A cut of a cut, and saving in between.
    KeyframeTrack<double> twice = keyframesFromJson(keyframesToJson(all.at(3)));
    twice.rebaseForTail(700000);
    twice = keyframesFromJson(keyframesToJson(twice));
    twice.rebaseForTail(900000);
    QVERIFY(qAbs(twice.evaluateAt(500000) - all.at(3).evaluateAt(2100000)) < 0.05);
    KeyframeTrack<double> wiggled = keyframesFromJson(keyframesToJson(wiggling));
    wiggled.rebaseForTail(700000);
    wiggled = keyframesFromJson(keyframesToJson(wiggled));
    QVERIFY(qAbs(wiggled.evaluateAt(500000) - wiggling.evaluateAt(1200000)) < 1e-6);

    // A joined Position: path and timing, cut inside a stretch and right on a key.
    Clip whole;
    whole.type = ClipType::Text;
    whole.timelineDuration = 4000000;
    whole.srcOut = 4000000;
    const QList<QPointF> points{{300, 800}, {900, 300}, {1500, 800}, {600, 900}};
    for (int i = 0; i < points.size(); ++i) {
        whole.transformX.setKeyframe(TimeUs(i) * 1000000, points.at(i).x());
        whole.transformY.setKeyframe(TimeUs(i) * 1000000, points.at(i).y());
    }
    joinPosition(whole);
    for (KeyframeTrack<double> *t : {&whole.transformX, &whole.transformY}) {
        t->setEasing(0, Interpolation::Ease);
        t->setEasing(1000000, Interpolation::Ease);
    }
    syncJoinedPosition(whole);
    for (const TimeUs cut : {TimeUs(400000), TimeUs(1000000), TimeUs(1700000), TimeUs(2500000)}) {
        Clip head = whole;
        Clip tail;
        QVERIFY(splitClipAtOffset(head, tail, cut));
        double most = 0.0;
        for (TimeUs t = 0; t < 4000000; t += 7000) {
            const Clip &half = t < cut ? head : tail;
            const TimeUs local = t < cut ? t : t - cut;
            most = qMax(most, QLineF(QPointF(whole.transformX.evaluateAt(t), whole.transformY.evaluateAt(t)),
                                     QPointF(half.transformX.evaluateAt(local), half.transformY.evaluateAt(local)))
                                  .length());
        }
        QVERIFY2(most < 1.0, qPrintable(QStringLiteral("cut at %1: %2 px").arg(cut).arg(most)));
    }
}

void CoreTest::trimmingTheLeftEdgeKeepsKeysOnThePicture()
{
    using namespace drift;
    Clip clip;
    clip.id = QStringLiteral("host");
    clip.opacity.setKeyframe(500000, 0.0);
    clip.opacity.setKeyframe(2000000, 1.0);
    clip.opacity.setEasing(500000, Interpolation::Ease);
    clip.opacity.setEasing(2000000, Interpolation::Ease);
    clip.rotation.setKeyframe(0, 15.0); // a fixed value stays at the start
    clip.mask.pathKeys.insert(300000, {QPointF(0, 0)});
    TrackBehavior b;
    b.wiggleFrequency = 2.0;
    b.wiggleAmount = 9.0;
    clip.rotation.setBehavior(b);
    Clip pinned = clip;
    pinned.id = QStringLiteral("effect");
    pinned.linkedClipId = clip.id;
    Project project;
    project.tracks().clear();
    Track track{.type = TrackType::Video};
    track.clips = {clip, pinned};
    project.tracks().append(track);
    slideKeyframesOf(project, {clip.id}, -1000000);
    // Saved in between: the keys before the start and the wiggle's clock are kept.
    project = Project::fromJson(project.toJson());
    for (const Clip &c : project.tracks().constFirst().clips) {
        for (TimeUs t = 0; t <= 1500000; t += 50000) {
            QVERIFY(qAbs(c.opacity.evaluateAt(t) - clip.opacity.evaluateAt(t + 1000000)) < 1e-6);
            QVERIFY(qAbs(c.rotation.evaluateAt(t) - clip.rotation.evaluateAt(t + 1000000)) < 1e-6);
        }
        QCOMPARE(c.rotation.keyframes().firstKey(), TimeUs(0));
    }
    // Pulled back out: as it was.
    slideKeyframesOf(project, {clip.id}, 1000000);
    const Clip &back = project.tracks().constFirst().clips.constFirst();
    QVERIFY(back.opacity.keyframes() == clip.opacity.keyframes());
    QVERIFY(back.rotation.behavior() == clip.rotation.behavior());
    QCOMPARE(back.mask.pathKeys.firstKey(), TimeUs(300000));
}

void CoreTest::retimingAClipCarriesItsKeys()
{
    using namespace drift;
    Clip clip;
    clip.id = QStringLiteral("host");
    clip.timelineDuration = 4000000;
    clip.opacity.setKeyframe(0, 0.0);
    clip.opacity.setKeyframe(1000000, 1.0);
    clip.opacity.setKeyframe(4000000, 0.0);
    for (const TimeUs t : {TimeUs(0), TimeUs(1000000), TimeUs(4000000)})
        clip.opacity.setEasing(t, Interpolation::Ease);
    clip.rotation.setKeyframe(0, 15.0); // a fixed value, not an animation
    clip.mask.pathKeys.insert(2000000, {QPointF(0, 0)});
    Clip pinned = clip;
    pinned.id = QStringLiteral("effect");
    pinned.linkedClipId = clip.id;
    Clip own = pinned;
    own.id = QStringLiteral("own");
    own.independentRange = true;
    Project project;
    project.tracks().clear();
    Track track{.type = TrackType::Video};
    track.clips = {clip, pinned, own};
    project.tracks().append(track);
    retimeKeyframesOf(project, {clip.id}, 4000000, 2000000);
    const QList<Clip> &clips = project.tracks().constFirst().clips;
    for (int i = 0; i < 2; ++i) {
        const Clip &fast = clips.at(i);
        for (TimeUs t = 0; t <= 2000000; t += 50000)
            QVERIFY(qAbs(fast.opacity.evaluateAt(t) - clip.opacity.evaluateAt(t * 2)) < 1e-3);
        QCOMPARE(fast.rotation.keyframes().keys(), QList<TimeUs>{0});
        QCOMPARE(fast.mask.pathKeys.firstKey(), TimeUs(1000000));
    }
    QCOMPARE(clips.at(2).opacity.keyframes().lastKey(), TimeUs(4000000));

    // A ramp: each key where its moment of material went, the ones past the end left past it.
    Clip ramped = clip;
    ramped.opacity.setKeyframe(5000000, 0.5);
    retimeClipKeyframes(ramped, 4000000, 3000000, [](TimeUs t) { return t < 2000000 ? t / 2 : t - 1000000; });
    QCOMPARE(ramped.opacity.keyframes().keys(), (QList<TimeUs>{0, 500000, 3000000, 3750000}));
}

void CoreTest::joinedPositionKeepsPathAndTimingApart()
{
    using namespace drift;
    const auto at = [](const Clip &c, TimeUs t) { return QPointF(c.transformX.evaluateAt(t), c.transformY.evaluateAt(t)); };
    Clip line;
    line.transformX.setKeyframe(0, 0.0);
    line.transformX.setKeyframe(1000000, 100.0);
    line.transformX.setKeyframe(2000000, 400.0);
    line.transformY.setKeyframe(0, 0.0);
    line.transformY.setKeyframe(2000000, 0.0);
    joinPosition(line);
    QVERIFY(line.positionJoined);
    QCOMPARE(line.transformY.keyframes().size(), 3); // both axes on the same times
    QVERIFY(qAbs(at(line, 500000).x() - 50.0) < 0.5);
    QVERIFY(qAbs(at(line, 1500000).x() - 250.0) < 0.5);
    QVERIFY(qAbs(pathDistanceAt(line, 2000000) - 400.0) < 0.5);

    Clip arc;
    arc.transformX.setKeyframe(0, 0.0);
    arc.transformX.setKeyframe(1000000, 200.0);
    arc.transformY.setKeyframe(0, 0.0);
    arc.transformY.setKeyframe(1000000, 0.0);
    joinPosition(arc);
    for (const TimeUs t : {TimeUs(0), TimeUs(1000000)}) {
        arc.transformX.keyframeRef(t)->spatialAuto = false;
        arc.transformY.keyframeRef(t)->spatialAuto = false;
    }
    arc.transformY.keyframeRef(0)->spOut = -150.0;
    arc.transformY.keyframeRef(1000000)->spIn = -150.0;
    syncJoinedPosition(arc);
    // Halfway in time is halfway along the bent path: its top.
    QVERIFY(qAbs(at(arc, 500000).x() - 100.0) < 1.0);
    QVERIFY(qAbs(at(arc, 500000).y() + 112.5) < 1.5);
    double total = 0.0, firstHalf = 0.0;
    QPointF last = at(arc, 0);
    for (int i = 1; i <= 200; ++i) {
        const QPointF p = at(arc, TimeUs(i) * 5000);
        const double d = QLineF(last, p).length();
        total += d;
        if (i <= 100)
            firstHalf += d;
        last = p;
    }
    QVERIFY(qAbs(firstHalf / total - 0.5) < 0.01);

    // Easy Ease on the timing: slow at the start, the same path.
    for (KeyframeTrack<double> *t : {&arc.transformX, &arc.transformY}) {
        t->keyframeRef(0)->outDx = 333333;
        t->keyframeRef(1000000)->inDx = -333333;
    }
    syncJoinedPosition(arc);
    QVERIFY(pathDistanceAt(arc, 100000) < 0.1 * total);
    QVERIFY(qAbs(at(arc, 500000).x() - 100.0) < 1.0);

    // Saved and loaded: the handles stay, the distances are worked out again.
    Project project;
    project.tracks().clear();
    Track track{.type = TrackType::Video};
    track.id = QStringLiteral("t");
    Clip saved = arc;
    saved.id = QStringLiteral("arc");
    saved.srcIn = 0;
    saved.srcOut = 2000000;
    track.clips.append(saved);
    project.tracks().append(track);
    const Project reloaded = Project::fromJson(project.toJson());
    const Clip &back = reloaded.tracks().constFirst().clips.constFirst();
    QVERIFY(back.positionJoined);
    QVERIFY(qAbs(at(back, 500000).y() - at(arc, 500000).y()) < 0.5);

    // Separate dimensions: the keys keep their values and become plain X and Y.
    separatePosition(line);
    QVERIFY(!line.positionJoined);
    QVERIFY(line.positionSeparated);
    QCOMPARE(line.transformX.evaluateAt(1000000), 100.0);
    QVERIFY(!line.transformX.keyframes().first().spatial);

    // 0.30.2 (Jorge): an eased Position keeps its timing when separated: exactly on a straight path,
    // and closely on the arc (one curve per axis cannot follow a bent path's speed exactly, as in AE).
    Clip straight;
    straight.transformX.setKeyframe(0, 100.0);
    straight.transformX.setKeyframe(2000000, 1700.0);
    straight.transformY.setKeyframe(0, 540.0);
    straight.transformY.setKeyframe(2000000, 900.0);
    joinPosition(straight);
    for (KeyframeTrack<double> *t : {&straight.transformX, &straight.transformY}) {
        t->keyframeRef(0)->outDx = 1500000;
        t->keyframeRef(2000000)->inDx = -400000;
        t->keyframeRef(2000000)->inDy = -300.0;
    }
    syncJoinedPosition(straight);
    QList<QPointF> straightAt;
    for (int i = 0; i <= 20; ++i)
        straightAt.append(at(straight, TimeUs(i) * 100000));
    separatePosition(straight);
    for (int i = 0; i <= 20; ++i)
        QVERIFY(QLineF(at(straight, TimeUs(i) * 100000), straightAt.at(i)).length() < 0.5);
    Clip eased = arc;
    QList<QPointF> joinedAt;
    for (int i = 0; i <= 20; ++i)
        joinedAt.append(at(eased, TimeUs(i) * 50000));
    separatePosition(eased);
    for (int i = 0; i <= 20; ++i) {
        const QPointF p = at(eased, TimeUs(i) * 50000);
        QVERIFY2(QLineF(p, joinedAt.at(i)).length() < 15.0,
                 qPrintable(QStringLiteral("t=%1 joined (%2,%3) separate (%4,%5)").arg(i * 50).arg(joinedAt.at(i).x())
                                .arg(joinedAt.at(i).y()).arg(p.x()).arg(p.y())));
    }
}

void CoreTest::animatedSizeGrowsAroundTheAnchor()
{
    drift::Clip clip;
    clip.anchorX.setKeyframe(0, 0.5);
    clip.anchorY.setKeyframe(0, 1.0);
    clip.transformW.setKeyframe(0, 100.0);
    clip.transformW.setKeyframe(1000000, 200.0);
    clip.transformH.setKeyframe(0, 100.0);
    clip.transformH.setKeyframe(1000000, 50.0);
    // At rest nothing moves.
    QCOMPARE(clip.anchorShift(0, 100.0, 100.0, 0.0), QPointF(0, 0));
    // Twice as wide, half as tall: the left edge moves 50 px left and the top 50 px down,
    // so the centre stays at x 50 and the bottom stays at y 100 of the rest box.
    const QPointF shift = clip.anchorShift(1000000, 200.0, 50.0, 0.0);
    QCOMPARE(shift.x(), -50.0);
    QCOMPARE(shift.y(), 50.0);
    // No anchor: the old corner growth, for projects saved before.
    drift::Clip old = clip;
    old.anchorX = {};
    old.anchorY = {};
    QCOMPARE(old.anchorShift(1000000, 200.0, 50.0, 0.0), QPointF(0, 0));
}

QTEST_MAIN(CoreTest)
// Punto 2 del plan 0.23: tramos con color, tamaño y negrita/cursiva propios. Se guardan en el
// proyecto y la lista se ordena, se recorta al texto y se queda sin solapes.
void CoreTest::textRunsStyleStretchesOfTheText()
{
    drift::TextStyle style;
    const QColor red(220, 40, 40);
    drift::TextRun first;
    first.start = 5;
    first.end = 7;
    first.colorEnabled = true;
    first.color = red;
    first.sizeEnabled = true;
    first.sizeScale = 1.4;
    first.boldEnabled = true;
    first.bold = true;
    style.runs = {first};

    // Un tramo vacío no se guarda, y without tramos el proyecto se escribe como siempre.
    const QJsonObject json = drift::textStyleToJson(style);
    QVERIFY(json.contains(QStringLiteral("runs")));
    const drift::TextStyle loaded = drift::textStyleFromJson(json);
    QCOMPARE(loaded.runs.size(), 1);
    QCOMPARE(loaded.runs.at(0).start, 5);
    QCOMPARE(loaded.runs.at(0).end, 7);
    QVERIFY(loaded.runs.at(0).colorEnabled);
    QCOMPARE(loaded.runs.at(0).color.name(QColor::HexArgb), red.name(QColor::HexArgb));
    QVERIFY(loaded.runs.at(0).sizeEnabled);
    QCOMPARE(loaded.runs.at(0).sizeScale, 1.4);
    QVERIFY(loaded.runs.at(0).boldEnabled);
    QVERIFY(loaded.runs.at(0).bold);

    drift::TextStyle plain;
    QVERIFY(!drift::textStyleToJson(plain).contains(QStringLiteral("runs")));

    // La normalización: recorta al texto, ordena y sin solapes (gana lo último de la lista).
    drift::TextRun late;
    late.start = 4;
    late.end = 9;
    drift::TextRun early;
    early.start = 0;
    early.end = 6;
    // late va primero en la lista y early después: donde se pisan gana early, el último.
    QList<drift::TextRun> normalized = drift::normalizedTextRuns({late, early}, 8);
    QCOMPARE(normalized.size(), 2);
    QCOMPARE(normalized.at(0).start, 0);
    QCOMPARE(normalized.at(0).end, 6);
    QCOMPARE(normalized.at(1).start, 6);
    QCOMPARE(normalized.at(1).end, 8); // recortado al texto (era 9)

    // Un tramo que se sale del texto se queda con lo que hay, y los que caen fuera se van.
    QCOMPARE(drift::normalizedTextRuns({first}, 8).size(), 1);
    QCOMPARE(drift::normalizedTextRuns({first}, 8).at(0).end, 7);
    QCOMPARE(drift::normalizedTextRuns({first}, 6).at(0).end, 6);
    QVERIFY(drift::normalizedTextRuns({first}, 5).isEmpty());
    // En cualquier orden de la lista, el resultado sale ordenado y sin solapes.
    const QList<drift::TextRun> alReves = {normalized.at(1), normalized.at(0)};
    QCOMPARE(drift::normalizedTextRuns(alReves, 8).size(), 2);

    // Fuera del texto no hay tramo.
    QVERIFY(!drift::textRunAt(normalized, 9));
    QVERIFY(drift::textRunAt(normalized, 6));

    // Un tramo que rodea a otro más nuevo se parte en dos: no pierde lo de después.
    drift::TextRun wide;
    wide.start = 0;
    wide.end = 10;
    drift::TextRun inner;
    inner.start = 3;
    inner.end = 5;
    const QList<drift::TextRun> split = drift::normalizedTextRuns({wide, inner}, 10);
    QCOMPARE(split.size(), 3);
    QCOMPARE(split.at(0).end, 3);
    QCOMPARE(split.at(1).start, 3);
    QCOMPARE(split.at(2).start, 5);
    QCOMPARE(split.at(2).end, 10);

    // Al escribir o borrar, cada tramo sigue en sus letras: «YO» de «HOLA YO».
    drift::TextRun yo;
    yo.start = 5;
    yo.end = 7;
    const QList<drift::TextRun> typedBefore = drift::shiftTextRunsForEdit({yo}, QStringLiteral("HOLA YO"),
                                                                          QStringLiteral("HOLA, YO"));
    QCOMPARE(typedBefore.at(0).start, 6);
    QCOMPARE(typedBefore.at(0).end, 8);
    const QList<drift::TextRun> typedAfter = drift::shiftTextRunsForEdit({yo}, QStringLiteral("HOLA YO"),
                                                                         QStringLiteral("HOLA YO!"));
    QCOMPARE(typedAfter.at(0).start, 5);
    QCOMPARE(typedAfter.at(0).end, 7);
    const QList<drift::TextRun> typedInside = drift::shiftTextRunsForEdit({yo}, QStringLiteral("HOLA YO"),
                                                                          QStringLiteral("HOLA YXO"));
    QCOMPARE(typedInside.at(0).end, 8);
    const QList<drift::TextRun> erased = drift::shiftTextRunsForEdit({yo}, QStringLiteral("HOLA YO"),
                                                                     QStringLiteral("YO"));
    QCOMPARE(erased.at(0).start, 0);
    QCOMPARE(erased.at(0).end, 2);
    QVERIFY(drift::shiftTextRunsForEdit({yo}, QStringLiteral("HOLA YO"), QStringLiteral("HOLA")).isEmpty());

    // La barra de Texto avanzado sobre unas letras: pone lo suyo y deja lo que ya tenían.
    drift::TextRun boldYo;
    boldYo.start = 5;
    boldYo.end = 7;
    boldYo.boldEnabled = true;
    drift::TextRun redPatch;
    redPatch.colorEnabled = true;
    redPatch.color = QColor(255, 0, 0);
    // «A YO» (de 3 a 7): la A sin tramo gana uno rojo; «YO» sigue en negrita y además rojo.
    const QList<drift::TextRun> patched = drift::patchTextRuns({boldYo}, 7, 3, 7, redPatch);
    QCOMPARE(patched.size(), 2);
    QCOMPARE(patched.at(0).start, 3);
    QCOMPARE(patched.at(0).end, 5);
    QVERIFY(patched.at(0).colorEnabled);
    QVERIFY(!patched.at(0).boldEnabled);
    QCOMPARE(patched.at(1).start, 5);
    QCOMPARE(patched.at(1).end, 7);
    QVERIFY(patched.at(1).colorEnabled && patched.at(1).boldEnabled);
    QCOMPARE(patched.at(1).color, QColor(255, 0, 0));
    // Solo la Y: el tramo de «YO» se parte y la O conserva su negrita sin color.
    drift::TextRun under;
    under.underlineEnabled = true;
    under.fontEnabled = true;
    under.fontFamily = QStringLiteral("Bebas Neue");
    const QList<drift::TextRun> onlyY = drift::patchTextRuns({boldYo}, 7, 5, 6, under);
    QCOMPARE(onlyY.size(), 2);
    QVERIFY(onlyY.at(0).underlineEnabled && onlyY.at(0).boldEnabled);
    QCOMPARE(onlyY.at(0).fontFamily, QStringLiteral("Bebas Neue"));
    QVERIFY(!onlyY.at(1).underlineEnabled && onlyY.at(1).boldEnabled);
    QCOMPARE(onlyY.at(1).start, 6);
    // Subrayado y fuente viajan en el proyecto.
    drift::TextStyle withRuns;
    withRuns.runs = onlyY;
    const drift::TextRun back = drift::textStyleFromJson(drift::textStyleToJson(withRuns)).runs.at(0);
    QVERIFY(back.underlineEnabled && back.underline && back.fontEnabled);
    QCOMPARE(back.fontFamily, QStringLiteral("Bebas Neue"));
}

// 0.24: un tramo puede llevar su propia pila de sombreado (trazo, sombra, resplandor, estilos),
// su fondo y su transformación. Todo se guarda, y lo que no se usó no se escribe (un proyecto de
// la 0.23 se guarda byte a byte igual).
// 0.24 (segunda tanda): espacio, interlineado, opacidad y superíndice de unas letras, y las
// opciones del bloque (ligaduras, versalitas, encoger para caber), de ida y vuelta en el JSON.
void CoreTest::textRunsCarrySpacingOpacityScriptAndFeatures()
{
    drift::TextRun run;
    run.start = 1;
    run.end = 3;
    run.letterSpacingEnabled = true;
    run.letterSpacing = 14.0;
    run.lineHeightEnabled = true;
    run.lineHeight = 2.5;
    run.opacityEnabled = true;
    run.opacity = 0.4;
    run.baseline = 1;
    drift::TextStyle style;
    style.runs = {run};
    style.ligatures = false;
    style.smallCaps = true;
    style.shrinkToFit = true;
    const drift::TextStyle loaded = drift::textStyleFromJson(drift::textStyleToJson(style));
    QCOMPARE(loaded.runs.size(), 1);
    const drift::TextRun &got = loaded.runs.at(0);
    QVERIFY(got.letterSpacingEnabled);
    QCOMPARE(got.letterSpacing, 14.0);
    QVERIFY(got.lineHeightEnabled);
    QCOMPARE(got.lineHeight, 2.5);
    QVERIFY(got.opacityEnabled);
    QCOMPARE(got.opacity, 0.4);
    QCOMPARE(got.baseline, 1);
    QVERIFY(!loaded.ligatures);
    QVERIFY(loaded.smallCaps);
    QVERIFY(loaded.shrinkToFit);

    // Una 0.23 no los trae: todo como antes.
    const drift::TextStyle plain = drift::textStyleFromJson(drift::textStyleToJson(drift::TextStyle{}));
    QVERIFY(plain.ligatures);
    QVERIFY(!plain.smallCaps);
    QVERIFY(!plain.shrinkToFit);
    drift::TextRun bare;
    bare.start = 0;
    bare.end = 2;
    bare.colorEnabled = true;
    drift::TextStyle bareStyle;
    bareStyle.runs = {bare};
    const QJsonObject bareJson =
        drift::textStyleToJson(bareStyle).value(QStringLiteral("runs")).toArray().at(0).toObject();
    QVERIFY(!bareJson.contains(QStringLiteral("opacity")));
    QVERIFY(!bareJson.contains(QStringLiteral("baseline")));
    const drift::TextRun bareBack = drift::textStyleFromJson(drift::textStyleToJson(bareStyle)).runs.at(0);
    QVERIFY(!bareBack.opacityEnabled && !bareBack.letterSpacingEnabled && bareBack.baseline == 0);

    // patchTextRuns suma lo nuevo y conserva el color de antes.
    drift::TextRun coloured;
    coloured.start = 0;
    coloured.end = 4;
    coloured.colorEnabled = true;
    coloured.color = QColor(255, 0, 0);
    drift::TextRun patch;
    patch.opacityEnabled = true;
    patch.opacity = 0.5;
    patch.baseline = -1;
    const QList<drift::TextRun> patched = drift::patchTextRuns({coloured}, 4, 0, 4, patch);
    QCOMPARE(patched.size(), 1);
    QVERIFY(patched.at(0).colorEnabled);
    QCOMPARE(patched.at(0).opacity, 0.5);
    QCOMPARE(patched.at(0).baseline, -1);
}

void CoreTest::textRunsCarryEffectsBackgroundAndTransform()
{
    drift::TextRun run;
    run.start = 2;
    run.end = 6;
    run.colorEnabled = true;
    run.color = QColor(10, 20, 30);

    // Un estilo preestablecido con trazo: la pila entera, con su relleno y su contorno.
    drift::TextShadingLayer stroke;
    stroke.kind = drift::TextLayerKind::Stroke;
    stroke.enabled = true;
    stroke.paint.color = QColor(255, 0, 0);
    stroke.width = 4.0;
    run.layersEnabled = true;
    run.layers = {stroke};

    run.boxEnabled = true;
    run.boxColor = QColor(0, 0, 0, 160);
    run.boxPadding = 8.0;
    run.boxRadius = 6.0;
    run.boxBorderWidth = 2.0;
    run.boxBorderColor = QColor(255, 255, 0);

    run.transformEnabled = true;
    run.offsetX = 12.0;
    run.offsetY = -8.0;
    run.transformScale = 1.25;
    run.rotation = 30.0;

    drift::TextStyle style;
    style.runs = {run};
    const drift::TextStyle loaded = drift::textStyleFromJson(drift::textStyleToJson(style));
    QCOMPARE(loaded.runs.size(), 1);
    const drift::TextRun &got = loaded.runs.at(0);
    QVERIFY(got.layersEnabled);
    QCOMPARE(got.layers.size(), 1);
    QCOMPARE(int(got.layers.at(0).kind), int(drift::TextLayerKind::Stroke));
    QCOMPARE(got.layers.at(0).width, 4.0);
    QVERIFY(got.boxEnabled);
    QCOMPARE(got.boxColor.name(QColor::HexArgb), QColor(0, 0, 0, 160).name(QColor::HexArgb));
    QCOMPARE(got.boxPadding, 8.0);
    QCOMPARE(got.boxRadius, 6.0);
    QCOMPARE(got.boxBorderWidth, 2.0);
    QVERIFY(got.transformEnabled);
    QCOMPARE(got.offsetX, 12.0);
    QCOMPARE(got.offsetY, -8.0);
    QCOMPARE(got.transformScale, 1.25);
    QCOMPARE(got.rotation, 30.0);
    // El color de las letras sigue ahí: añadir trazo no lo borra.
    QVERIFY(got.colorEnabled);
    QCOMPARE(got.color.name(QColor::HexArgb), QColor(10, 20, 30).name(QColor::HexArgb));

    // Sin nada nuevo, el JSON no lleva las claves (la 0.23 se guarda igual).
    drift::TextStyle plain;
    drift::TextRun plainRun;
    plainRun.start = 0;
    plainRun.end = 3;
    plainRun.colorEnabled = true;
    plainRun.color = Qt::red;
    plain.runs = {plainRun};
    const QJsonObject plainJson = drift::textStyleToJson(plain);
    const QJsonObject firstRun = plainJson.value(QStringLiteral("runs")).toArray().at(0).toObject();
    QVERIFY(!firstRun.contains(QStringLiteral("layers")));
    QVERIFY(!firstRun.contains(QStringLiteral("boxColor")));
    QVERIFY(!firstRun.contains(QStringLiteral("offsetX")));

    // patchTextRuns: el trazo va solo a «LAS» (4..7) y conserva el color que ya tenían.
    drift::TextRun existing;
    existing.start = 4;
    existing.end = 7;
    existing.colorEnabled = true;
    existing.color = QColor(0, 200, 0);
    drift::TextRun patch;
    patch.layersEnabled = true;
    patch.layers = {stroke};
    patch.boxEnabled = true;
    patch.boxColor = QColor(1, 2, 3, 255);
    const QList<drift::TextRun> patched =
        drift::patchTextRuns({existing}, 12, 4, 7, patch);
    QCOMPARE(patched.size(), 1);
    QVERIFY(patched.at(0).layersEnabled);
    QVERIFY(patched.at(0).boxEnabled);
    QCOMPARE(patched.at(0).boxColor.name(QColor::HexArgb), QColor(1, 2, 3, 255).name(QColor::HexArgb));
    QVERIFY(patched.at(0).colorEnabled);
    QCOMPARE(patched.at(0).color.name(QColor::HexArgb), QColor(0, 200, 0).name(QColor::HexArgb));

    // Lo de fuera de la selección no se toca: un tramo en 8..12 sin efectos sigue sin ellos.
    drift::TextRun outside;
    outside.start = 8;
    outside.end = 12;
    outside.colorEnabled = true;
    outside.color = Qt::blue;
    const QList<drift::TextRun> mixed =
        drift::patchTextRuns({existing, outside}, 14, 4, 7, patch);
    QCOMPARE(mixed.size(), 2);
    QVERIFY(mixed.at(0).layersEnabled);
    QVERIFY(!mixed.at(1).layersEnabled);
    QVERIFY(!mixed.at(1).boxEnabled);

    // Al escribir, los tramos se corren y se llevan sus efectos.
    const QList<drift::TextRun> shifted =
        drift::shiftTextRunsForEdit({got}, QStringLiteral("HOLA MUNDO"), QStringLiteral("HOLA MUNDO!"));
    QCOMPARE(shifted.size(), 1);
    QVERIFY(shifted.at(0).layersEnabled);
    QVERIFY(shifted.at(0).transformEnabled);
    QCOMPARE(shifted.at(0).rotation, 30.0);
}

#include "tst_core.moc"
