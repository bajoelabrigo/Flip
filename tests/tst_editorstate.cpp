#include "core/TextAnimationPreset.h"
#include <cmath>

#include <QtTest>

#include <QAccessible>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QProcess>
#include <QSet>
#include <QSettings>
#include <QSignalSpy>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QUrl>
#include <QByteArray>
#include <QCryptographicHash>
#include <QBuffer>

#include <QScopeGuard>
#include <QClipboard>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QAbstractItemModel>
#include <zlib.h>

#include <functional>

#include "playback/CompositorService.h"
#include "engine/HwAccel.h"
#include "engine/MediaEditor.h"
#include "engine/MediaProbe.h"
#include "engine/FrameCompositor.h"
#include "engine/GpuCompositor.h"
#include "engine/TextLayout.h"
#include "engine/TransformLayer.h"
#include "engine/ClipReaderPool.h"
#include "models/AppController.h"
#include "models/TtsController.h"
#include "preview/PreviewController.h"
#include "engine/EffectTemplateCatalog.h"
#include "engine/SceneTemplateCatalog.h"
#include "core/SceneTemplateLayout.h"
#include "core/SceneTemplateTools.h"
#include "models/TimelineClipsModel.h"
#include "timeline/TimelineLayout.h"
#include "timeline/TimelineTrackItem.h"
#include "timeline/TimelineViewState.h"
#include "models/AssetLibrary.h"
#include "models/DriftAssetStore.h"
#include "MulticamImageProvider.h"
#include "MulticamImageStore.h"

#include "core/Clip.h"
#include "core/EffectStackStore.h"
#include "core/MogrtReader.h"
#include "core/KdenliveReader.h"
#include "core/ResolveReader.h"
#include "core/EdlReader.h"
#include "core/OtioReader.h"
#include "core/Project.h"
#include "core/TimelineOps.h"
#include "core/Track.h"

namespace {

// notifyTracksChanged() is protected — every public edit path calls it, but a test that seeds a
// project by mutating drift::Project directly has to announce the result itself.
class TestController : public AppController
{
public:
    using AppController::AppController;
    using AppController::notifyTracksChanged;
};

QByteArray readFile(const QString &path)
{
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}
} // namespace

class EditorStateTest : public QObject
{
    Q_OBJECT

private slots:
    void driftAssetStoreInstallsVerified();
    void driftAssetStoreInstallsOneVariantSeparately();
    void snapTimeEnabled();
    void compositeFromSelectionUndoRedo();
    void compositeKeepsTheSelectionsPlaceInTheStack();
    void compositeClipGetsAPreviewBox();
    void cameraMovesThePreviewOverlayWithThePicture();
    void cameraGizmoMovesAndTurnsTheEye();
    void compositeClipSpeedRetimesToFit();
    void importedMediaIsCentredAndResetsToItsFit();
    void transformTogetherWrapsTheSelection();
    void lockedTrackRefusesSelectionSplitAndDrops();
    void splitCutsOnlyThePickedClips();
    void splitWithTheEffectRowPickedCutsItsClip();
    void selectToTheRightAndLeftTakeEveryTrack();
    void videoFitsAGraphicTrack();
    void masksAreEditedInPlaceOnTheClip();
    void draggingAnEdgeOverANeighbourMakesADissolve();
    void missingMediaIsFoundWithItsNeighbours();
    void importedLutGoesToTheLibraryAndBrokenOnesAreRefused();
    void adjustmentLayerMaskStackIsEditedByFocus();
    void transformLayerParentsPreviewBoxes();
    void transformSpanOptionsAndValidation();
    void transformLayerEntryPoints();
    void pasteSelectsWhatItPastedWhenATrackIsAdded();
    void compositeTabEditUndoesFromMain();
    void compositeSeparateAudioAndRemoval();
    void retimeKeepsDisabledKeyframeTrackDisabled();
    void retimeKeepsEffectsPinnedAndTheirKeysInStep();
    void trimLeftKeepsKeysOnThePicture();
    void effectStackCopyPasteAppendsAndRescales();
    void chromaKeyHueIsFlaggedForTheColourSwatch();
    void pastedEffectsKeepTheKeyframeGraphSelection();
    void copiedSingleEffectRoutesToTheRightList();
    void pastedAudioEffectsAreDroppedOnClipsWithNoAudio();
    void audioEffectParamsKeyframeThroughTheGenericApi();
    void pastedUnknownEffectIsKeptAndReported();
    void clipboardHasEffectsIgnoresOrdinaryText();
    void savedEffectPresetAppliesToAnotherClip();
    void multiTrackAudioSelectionAndExtraction();
    void panAndChannelWaveformsPersistAndUndo();
    void undoRevertsClipPropertyEdits();
    void volumeIsAnAnimatedPropertyOnAudioClips();
    void channelCountIsKnownBeforeAnythingDecodes();
    void separateAudioCarriesAudioEffectsAndSpeedCurve();
    void addTextClip();
    void rotationSnapKeysWhileAnimating();
    void firstShapeTakesTheEmptyStartingTrack();
    void shapeLayerCombineSeparateAndFrames();
    void shapePartDuplicateAndSplitKeepIdsAndKeys();
    void shadedLettersTakeLayersLooksAndBoxAlone();
    void findAndReplaceInTexts();
    void findAndReplaceInSubtitleCues();
    void shapeAsFixedOrStuckMask();
    void squashAnimationWritesKeysAndDeformer();
    void squashDropInAtPlayheadWaitsAboveTheFrame();
    void morphAndLiquidTools();
    void penDrawsTheShapeLayerLive();
    void curvesPanelAppliesAndReadsCurves();
    void motionToolsReverseMirrorsPickedKeys();
    void gradientHandlesAndToolPaintOptions();
    void motionToolsTrimBendAndCaps();
    void nullObjectHasNoShapeTab();
    void textClipTakesMasks();
    void motionTrackingKeysTheElementOverItsVideo();
    void motionTrackingHidesAnObjectAndDrivesAMask();
    void textAnimationSavesAsOwnPreset();
    void textAnimationEditorRoundTripsAnimators();
    void inlineTextEditCommitsOneUndoStepAndCancelRestores();
    void audioAdjustmentTrackArrivesWithAClip();
    void dropShapeOnNewTrackIsOneUndo();
    void dropShapeOnTrackUsesThatTrack();
    void stickerLandsOnRequestedTrack();
    void dropEffectOnGapAddsAdjustmentLayer();
    void dropRejectsClipKindOverEmptyNonVideoTrack();
    void transitionJunctionFindsTheCut();
    void previewDropCentresOverlayInOneUndo();
    void previewClipAtCanvasPointPicksTopmost();
    void previewClipAtCanvasPointSkipsMaskedOutParts();
    void compositorRequestDedupKeepsEveryOption();
    void addTextClipEmptyUsesPlaceholder();
    void addTextClipWithTextDoesNotRequestEdit();
    void addTextClipWithPresetAppliesStyle();
    void newTextBoxHugsItsWordsAndGrowsWithThem();
    void textBoxGrowsLiveWhileTyping();
    void oldProjectTextBoxNeverMoves();
    void sideResizeOfTextBoxStopsHugging();
    void narrowingAWrappingTextGrowsItsBox();
    void growingTheFontWidensABoxInsteadOfSplittingAWord();
    void relayingOutATextKeepsItsScaleAtOneHundred();
    void textAroundACircleGetsABoxAroundTheRing();
    void undoRedoClipAdd();
    void sourceFramingPreservesOriginalAndUndoes();
    void undoLibraryClipDropOntoExistingTrack();
    void libraryDropIntoShortGapPushesTheRest();
    void movingAClipOntoOthersOpensRoom();
    void undoTrackMute();
    void packagedProjectCarriesDerivedArtifacts();
    void undoBookmarkAdd();
    void bookmarkNavigationAndToggle();
    void editPointNavigationWalksEveryClipEdge();
    void arrowKeysJogAndJumpThePlayhead();
    void storedArrowShortcutsMigrateOntoTheNewJogLayout();
    void splitLeftRightUndoRestoresTheDiscardedHalf();
    void splitLeftKeepsLinkedAudioInSync();
    void splitRightKeepsLinkedAudioInSync();
    void edgeTrimRipplesFollowers();
    void deleteRipplesFollowers();
    void rippleKeepsTitlesOnTheirPhrase();
    void moveWithRippleClosesTheTrack();
    void snapRadiusFollowsZoom();
    void splitLeftRightKeepOuterFades();
    void audioTrackTakesTransitions();
    void videoTransitionMirrorsToLinkedAudio();
    void deleteLeftRightActionsCutAtThePlayhead();
    void playbackRateStepsThroughTheOfferedRates();
    void displayRefreshRateIgnoresDriverPlaceholders();
    void workAreaMarkClearAndUndo();
    void bookmarkSnapTarget();
    void renameClipAndAsset();
    void cancelledSessionKeepsWorkOfALeftOpenOne();
    void createRenameAndDeleteBinFolder();
    void undoingBinFolderRenameEmitsDataChanged();
    void importIntoDeletedFolderFallsBackToRoot();
    void importUnreadableUrlReportsFailed();
    void importFolderMirrorsDirectoryTree();
    void importFolderMovesAlreadyImportedMediaIntoMirroredFolder();
    void importFolderSkipsSymlinkCycles();
    void importFolderStopsAtFileLimit();
    void moveAssetToFolderAndUndo();
    void moveBinFolderReparentsAndUndo();
    void moveBinFolderRefusesCycle();
    void moveBinFolderRefusesNonexistentParent();
    void deleteBinFolderMovesChildrenAndUndo();
    void removeAssetsIsOneUndoStep();
    void removeAssetsRefusesBatchWithInUseAsset();
    void removeAssetsAndClipsRemovesReferencesAndUndoesAtomically();
    void moveAssetsToFolderIsOneUndoStep();
    void addClipsFromAssetsPlacesThemSequentially();
    void addClipsFromAssetsPutsPhotosOnTheVideoTrack();
    void slowingAClipKeepsItsMaterial();
    void typedValueOnAnAnimatedPropertyAddsAKey();
    void fitClipToVideoLengthTrimsTheMusic();
    void splitTextIntoLettersMakesOneLayerEach();
    void shapesFromTextLandOnAShapeTrack();
    void removeClipKeysInRangeClearsEveryRow();
    void frameSolidCoversTheWholeWork();
    void colourWipeTakesUpToThreeAccents();
    void scaledSizeKeepsTheAnchorInPlace();
    void moveTrackReordersAndRemapsSelection();
    void addTrackInsertsEmptyTrackByType();
    void renameTrackAndUndo();
    void projectPersistenceRoundTrip();
    void flipAndDriftProjectsBothOpen();
    void saveProjectAsDuplicatesProject();
    void projectJsonExportImportRoundTrip();
    void guidesTravelWithProject();
    void guideLibraryEditing();
    void projectJsonImportRejectsGarbageAndLeavesTimeline();
    void legacyStabilizedRenderBecomesBinAsset();
    void stabilizeRendersRangeIntoBinAndSwapsClip();
    void mogrtImportIntoExistingProject();
    void newProjectClearsEverything();
    void projectSetupOnPristineProjectStaysClean();
    void projectSetupKeepsCentredLayersCentred();
    void projectFpsCanChangeAfterSetup();
    void darkModePreferencePersistsAcrossSessions();
    void uiScalePersistsAcrossSessions();
    void uiLanguagePersistsAcrossSessions();
    void invertTimelineScrollPersistsAcrossSessions();
    void decodeModePickerListsOnlyWorkingBackends();
    void decodeModePickerMarksOffGpuBackends();
    void exportFrameRatePersistsAcrossSessions();
    void lastExportSettingsNormalisesStringTypedValues();
    void textStyleBlendModeKeyframesAndEffects();
    void previewSetTextRectScalesPixelSize();
    void previewDragUndoEdges();
    void fontCatalogIsExposedToQml();
    void effectBrowserCategoriesAndApply();
    void multiSelectClipboardGuidesAndShortcuts();
    void addTransitionBetweenAdjacentClips();
    void addTransitionBetweenAdjacentTextClips();
    void clipAnimationUndoRestoresKind();
    void setTransitionKindAndDurationPersist();
    void replaceTransitionOnDrop();
    void overlapDoesNotAutoApplyCrossfade();
    void trimmingOverlapClampsStaleTransitionDuration();
    void trimPushesOneUndoStepAndMarksDirty();
    void commitTrimSendsOneTimelineNotification();
    void commitTrimWithoutMovementLeavesNoUndoStep();
    void trimmingCarriesTheLinkedAudioPartner();
    void previewTrimMatchesTheCommittedTrim();
    void movedClipDoesNotSnapToItsOwnEdges();
    void snapTargetsStillIncludeOtherClips();
    void trimClickWithoutMovementLeavesNoUndoStep();
    void trimClipRightRejectsANoOpMove();
    void tracksCacheIsInvalidatedByEveryMutation();
    void removeTransitionDoesNotMoveOverlappingClips();
    void separateAudioFromCombinedClip();
    void mergeSelectedSubtitleClips();
    void mergeAllSubtitlesOnTrackIgnoresSelection();
    void mergeTwoMediaClipsUnchanged();
    void exportSubtitleFileTimelineTimes();
    void generateSubtitlesRefusesOverlappingSources();
    void separatedAudioTracksMirrorVideoHierarchy();
    void linkedAudioUnlinkAndMove();
    void linkUnrelatedClipsMoveTogetherKeepTiming();
    void pastedAndDuplicatedClipsAreNotLinkedToTheOriginal();
    void deleteLinkedPairTogetherAndUnlinkedClipAlone();
    void linkedFadeCurveSyncsPartner();
    void customFadeCurveSessionApplyAndCancel();
    void bezierFadeCurveSessionKeepsItsMode();
    void transitionCurveSessionApplyAndCancel();
    void keyframeGraphPropertySelection();
    void keyframesCanBeDisabledPerProperty();
    void linkedPositionKeyframesAndTangents();
    void effectParamKeyframes();
    void depthEffectEditorStateResolvesHandles();
    void behindSubjectTargetsAChosenClip();
    void effectRemovalRemapsGraphSelection();
    void denoiseAddsCleanedClipOnTrackAbove();
    void audioRecordingVoiceoverWorkflow();
    void audioMixerTrackControlsAndMetering();
    void speedCurveOnAudioClipRetimesAndReplaces();
    void playOnEmptyTimelineDoesNothing();
    void speedCurveApplyMovesUpWhenItRunsIntoTheNextClip();
    void waveformPeaksForSourceRangeSlicesToTheTrimmedWindow();
    void speedCurveSessionExposesTrimmedSourceWindow();
    void shapeStylePartialUpdateAndUndo();
    void shapeLayersAndKeyframes();
    void replaceSourceRebindsClipsAndClampsTrim();
    void replaceSourceRefusesADifferentKind();
    void exportImageWritesPngAndJpeg();
    void startupProjectUrlFromArguments();
    void multicamSessionDoesNotMutateTheProject();
    void multicamRecutSplitsAnInterval();
    void multicamCancelIsIdentity();
    void multicamSaveSeparateWritesGappedClips();
    void multicamSaveCombinedFlattensOntoTopmost();
    void multicamSessionEndsWithTheProject();
    void multicamSessionPublishesADecodedTilePerAngle();
    void multicamProviderServesTilesByAngleIdWithRevisionQuery();
    void multicamSetUpBuildsAWorkingRigFromTheBin();
    void adjustmentLayerCreationAndCompositing();
    void clipEffectsLiveOnALinkedAdjustmentLane();
    void effectTemplateStaysEditable();
    void removingATemplatePutsTheClipBack();
    void trackKeyframeRowsUnfoldAndEdit();
    void solidsAndCompositionsInMedia();
    void pasteOntoItsOwnKeysCarriesOn();
    void autoBezierKeyRunsThroughWithoutStopping();
    void removingTheLastTransformKeyKeepsTheValue();
    void scaleMovedByAnExpressionGrowsAroundTheAnchor();
    void rovingKeysSpreadAgainAfterAnEase();
    void cutoutTemplateLandsInAComposition();
    void beatTemplateOnSilentClipStillApplies();
    void splittingAGradedClipKeepsEffectsOnBothHalves();
    void transitionPartnerIsTheNearestClipNotTheEarliest();
    void linkedAdjustmentFollowsItsClip();
    void deletingAClipUnlinksRatherThanStrandsItsAdjustment();
    void cutoutLandsAsAMaskLayerOnTheClipsOwnLane();
    void peopleCutoutDoneAgainReplacesItself();
    void hairColorPinsItsOwnMaskedAdjustment();
    void poseTrackTravelsWithTheClip();
    void maskRoundTripsThroughTheInspectorMap();
    void maskScalarsKeyframeThroughTheGenericApi();
    void freeformMaskPointsAreEditable();
    void maskEditorStateResolvesTheHostFrame();
    void selectingAMaskClipTurnsOnThePreviewHandles();
    void droppingAMaskOnAClipStacksAndSelectsIt();
    void droppingAMaskOnEmptyTrackSpaceMakesALaneClip();
    void addingAnEffectSelectsTheAdjustmentCarryingIt();
    void effectAdjustmentReportsItsSourceClipsFaceState();
    void standaloneMaskAdjustmentGetsAnEditorFrame();
    void freeformPointsCrossToQmlAsNamedFields();
    void freeformMaskShapeKeyframes();
    void trackMovesAndDeletesCarryTheirAdjustmentLanes();
    void projectV3MigratesEffectsOntoAdjustmentLanes();
    void adjustmentMovesBetweenStandaloneAndNested();
    void adjustmentTargetClipsToOneClipLikePhotoshop();
    void adjustmentTargetKeepsTheMaskInPlace();
    void ungroupPutsTheClipsBack();
    void trackHeadersPickGroupAndDelete();
    void sceneTemplateInsertsAndFillsSlots();
    void sceneTemplateLayoutScalesAndCovers();
    void sceneTemplateLayoutMovesLooseAdjustmentMasks();
    void sceneTemplateSwapKeepsTheFill();
    void sceneTemplateTransitionGoesOnTheCut();
    void sceneTemplateVfxFitsAShort();
    void sceneTemplateColourChangesFirstTime();
    void sceneTemplateSwapWithoutPhotosKeepsTheTiming();
    void sceneTemplateLetterTitleIsOneField();
    void sceneTemplateLetterTitlesWithTheSameWordStayTwo();
    void sceneTemplateTextsComeInTheUiLanguage();
    void sceneTemplateYourVideoComesFromTheTimeline();
    void sceneTemplateRepeatsWhenStretched();
    void sceneTemplateStaysBeforeItsExit();
    void sceneTemplateSoundComesOutLoose();
    void sceneTemplateSlotTurnsOff();
    void brandLogoFitsInsideItsCircle();
    void sceneTemplatesShareARow();
    void autoKeyframesNeedThePlayheadOnTheClip();
    void templateFieldWithAnotherFieldsTextStaysListed();
    void templateTitleDoesNotGrowUnderASlot();
    void sceneTemplatesDeleteOnlyInstalledOnes();
    void transitionPanelPicksTheBestCut();
    void userTemplateSavesFromComposition();
    void trackRowHeightsForAdjustmentsAndLanes();
    void overlappingAdjustmentsGetASecondLane();
    void multiClipMoveLeftPreservesSelectionAndRelativeSpacing();
    void multiClipMoveCrossTracks();
    void multiClipMoveCrossTracksWithLinkedPartners();
    void pasteAttributesToMultipleClips();
    void clipsModelFeedsDelegateRequiredProperties();
    void clipsModelReportsShownInsideTheLayerBelow();
    void textConvertedToSubtitleLeavesNoEmptyTrack();
    void clipsModelNotifiesOnlyTheClipThatChanged();
    void clipsModelInsertsAndRemovesWithoutReset();
    void clipsModelDerivesGapsAndOverlaps();
    void timelineLayoutCullsTilesAndHits();
    void trackItemOverlaysFollowSelection();
    void trackItemExposesDrawnClipsToAccessibility();
    void tracksCarriesLayoutOnlyWhileClipAtStaysFull();
    void trackFitAnswersForAKindMatchTheAssetForms();
    void provisionalKindReadsTheExtensionAlone();
    void importFileNameStaysStorable();
    void positionPathAndRovingKeys();
    void joinedPositionAndKeysOfSeveralTracks();
    void speechScriptSplitsIntoSentencesAndPauses();
};

// A file dragged in from the file manager has no bin row yet, so the timeline's drop preview
// has to ask about a bare media kind. Those answers must agree with the asset-index forms,
// because one drop uses the kind form to promise a landing spot and the asset form to place
// the clip once the import has actually produced a row.
void EditorStateTest::trackFitAnswersForAKindMatchTheAssetForms()
{
    AssetLibrary library;
    AppController state(&library);

    QCOMPARE(state.trackTypeForKind(QStringLiteral("video")), QStringLiteral("video"));
    QCOMPARE(state.trackTypeForKind(QStringLiteral("audio")), QStringLiteral("audio"));
    // Stills are not video: they live on a shape track, same as vectors and models.
    QCOMPARE(state.trackTypeForKind(QStringLiteral("image")), QStringLiteral("shape"));
    QCOMPARE(state.trackTypeForKind(QStringLiteral("vector")), QStringLiteral("shape"));
    // An unknown spelling falls back to video rather than to nothing, so a drag of something
    // the probe has not classified yet still gets offered a track.
    QCOMPARE(state.trackTypeForKind(QStringLiteral("mystery")), QStringLiteral("video"));

    // Out of range answers false rather than reaching into the track list.
    QVERIFY(!state.trackAcceptsKind(-1, QStringLiteral("video")));
    QVERIFY(!state.trackAcceptsKind(9999, QStringLiteral("video")));

    const QVariantList tracks = state.tracks();
    QVERIFY(!tracks.isEmpty());
    for (int i = 0; i < tracks.size(); ++i) {
        const QString type = tracks.at(i).toMap().value(QStringLiteral("type")).toString();
        // A video fits a graphic track too, as on CapCut.
        QCOMPARE(state.trackAcceptsKind(i, QStringLiteral("video")),
                 type == QStringLiteral("video") || type == QStringLiteral("shape"));
        QCOMPARE(state.trackAcceptsKind(i, QStringLiteral("audio")),
                 type == QStringLiteral("audio"));
        // A photo also fits a video track, next to the videos (CapCut's main track).
        QCOMPARE(state.trackAcceptsKind(i, QStringLiteral("image")),
                 type == QStringLiteral("shape") || type == QStringLiteral("video"));
    }
}

// The guess the drag preview runs on: extension only, on files that need not exist and are
// certainly not open yet. Anything that is not media at all answers empty, so a dragged
// document promises no landing spot rather than a wrong one.
void EditorStateTest::provisionalKindReadsTheExtensionAlone()
{
    AssetLibrary library;
    QCOMPARE(library.provisionalKindForUrl(QUrl::fromLocalFile(QStringLiteral("/nowhere/a.mp4"))),
             QStringLiteral("video"));
    QCOMPARE(library.provisionalKindForUrl(QUrl::fromLocalFile(QStringLiteral("/nowhere/a.WAV"))),
             QStringLiteral("audio"));
    QCOMPARE(library.provisionalKindForUrl(QUrl::fromLocalFile(QStringLiteral("/nowhere/a.png"))),
             QStringLiteral("image"));
    QVERIFY(library.provisionalKindForUrl(QUrl::fromLocalFile(QStringLiteral("/nowhere/n.txt")))
                .isEmpty());
    QVERIFY(library.provisionalKindForUrl(QUrl()).isEmpty());
}

// The name an Android import copy is written under comes from the document provider, not from a
// filesystem, so it has to be made storable before anything opens a file with it. What survives
// matters as much as what does not: the extension is what every kind guess downstream reads.
void EditorStateTest::importFileNameStaysStorable()
{
    // Ordinary names, punctuation included, are left exactly as they are.
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("test(1).mp3")),
             QStringLiteral("test(1).mp3"));
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("a b & c [take 2]#1.mp4")),
             QStringLiteral("a b & c [take 2]#1.mp4"));

    // Separators would write the copy outside its own import directory.
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("../../etc/passwd.mp4")),
             QStringLiteral(".._.._etc_passwd.mp4"));

    // Reserved on the volumes app data can land on, and rejected there rather than stored.
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("12:30 <clip>?*|\"x\".mov")),
             QStringLiteral("12_30 _clip_____x_.mov"));
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("bell\a\ttab.wav")),
             QStringLiteral("bell__tab.wav"));

    // Trailing dots and spaces are dropped by those volumes rather than stored, so the name that
    // comes back would not be the name the copy was written under.
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("clip.mp4.  ")),
             QStringLiteral("clip.mp4"));

    // Nothing usable left at all still has to name a file.
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("   ")),
             QStringLiteral("import.bin"));
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QStringLiteral("..")),
             QStringLiteral("import.bin"));
    QCOMPARE(AssetLibrary::sanitizedImportFileName(QString()), QStringLiteral("import.bin"));

    // Long names are cut to fit an encrypted volume's real budget, and the extension survives —
    // with room to spare for the ".part" the copy is staged under.
    const QString longName = QString(400, QLatin1Char('x')) + QStringLiteral(".mp4");
    const QString cut = AssetLibrary::sanitizedImportFileName(longName);
    QVERIFY(cut.toUtf8().size() <= 120);
    QVERIFY(cut.endsWith(QStringLiteral(".mp4")));
    QVERIFY(cut.size() > 4);

    // Multi-byte characters are counted as bytes, and a cut never strands half a surrogate pair.
    const QString emoji = QStringLiteral("🎬").repeated(200) + QStringLiteral(".mov");
    const QString cutEmoji = AssetLibrary::sanitizedImportFileName(emoji);
    QVERIFY(cutEmoji.toUtf8().size() <= 120);
    QVERIFY(cutEmoji.endsWith(QStringLiteral(".mov")));
    QCOMPARE(cutEmoji, QString::fromUtf8(cutEmoji.toUtf8()));
}

void EditorStateTest::snapTimeEnabled()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(true);
    QCOMPARE(state.snapTime(0.0), 0.0);
    QVERIFY(state.snapTime(1.234) >= 0.0);
}

// Files come from file:// URLs here; the store only cares that each one matches its sha256.
void EditorStateTest::driftAssetStoreInstallsVerified()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });
    QDir(DriftAssetStore::installRoot()).removeRecursively();

    QTemporaryDir src;
    QVERIFY(src.isValid());
    const QByteArray lottie = R"({"v":"5.7.0","fr":30,"ip":0,"op":30,"w":100,"h":100,"layers":[]})";
    auto fileEntry = [&](const QString &role, const QString &name, const QByteArray &data,
                         const QByteArray &claimed) {
        QFile f(src.filePath(name));
        if (!f.open(QIODevice::WriteOnly))
            qFatal("cannot write %s", qPrintable(f.fileName()));
        f.write(data);
        return QJsonObject{
            {QStringLiteral("role"), role},
            {QStringLiteral("name"), name},
            {QStringLiteral("size"), qint64(claimed.size())},
            {QStringLiteral("sha256"),
             QString::fromLatin1(QCryptographicHash::hash(claimed, QCryptographicHash::Sha256).toHex())},
            {QStringLiteral("url"), QUrl::fromLocalFile(src.filePath(name)).toString()},
        };
    };
    auto asset = [&](const QString &id, const QString &name, const QByteArray &served) {
        return QJsonObject{
            {QStringLiteral("id"), id},
            {QStringLiteral("name"), name},
            {QStringLiteral("kind"), QStringLiteral("lottie")},
            {QStringLiteral("category"), QStringLiteral("reactions")},
            {QStringLiteral("tags"), QJsonArray{QStringLiteral("party")}},
            {QStringLiteral("files"),
             QJsonArray{fileEntry(QStringLiteral("meta"), id + QStringLiteral("-asset.json"), "{}", "{}"),
                        fileEntry(QStringLiteral("main"), id + QStringLiteral(".json"), served, lottie)}},
        };
    };

    AssetLibrary library;
    AppController state(&library);
    DriftAssetStore store(nullptr, &library, &state);
    store.applyPack(QJsonObject{
        {QStringLiteral("categories"),
         QJsonArray{QJsonObject{{QStringLiteral("id"), QStringLiteral("reactions")}}}},
        {QStringLiteral("assets"),
         QJsonArray{asset(QStringLiteral("confetti-burst"), QStringLiteral("Confetti Burst"), lottie),
                    asset(QStringLiteral("tampered"), QStringLiteral("Tampered"), "{}")}},
    });

    QCOMPARE(store.search(QStringLiteral("confetti")).size(), 1);
    QCOMPARE(store.search(QStringLiteral("party burst")).size(), 1);
    QCOMPARE(store.search(QStringLiteral("party")).size(), 2);
    QCOMPARE(store.state(QStringLiteral("confetti-burst")), QStringLiteral("none"));

    QSignalSpy ready(&store, &DriftAssetStore::ready);
    QSignalSpy failed(&store, &DriftAssetStore::failed);
    store.install(QStringLiteral("confetti-burst"));
    QTRY_COMPARE(ready.size(), 1);
    QCOMPARE(store.state(QStringLiteral("confetti-burst")), QStringLiteral("installed"));
    const QString binId = ready.first().at(1).toString();
    QVERIFY(!binId.isEmpty());
    QCOMPARE(library.assetIdForPath(store.localPath(QStringLiteral("confetti-burst"))), binId);

    // A second install reuses the files and the bin entry.
    store.install(QStringLiteral("confetti-burst"));
    QTRY_COMPARE(ready.size(), 2);
    QCOMPARE(ready.last().at(1).toString(), binId);

    store.install(QStringLiteral("tampered"));
    QTRY_COMPARE(failed.size(), 1);
    QCOMPARE(store.state(QStringLiteral("tampered")), QStringLiteral("failed"));
    QVERIFY(store.localPath(QStringLiteral("tampered")).isEmpty());
}

void EditorStateTest::driftAssetStoreInstallsOneVariantSeparately()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });
    QDir(DriftAssetStore::installRoot()).removeRecursively();

    QTemporaryDir src;
    QVERIFY(src.isValid());
    const QByteArray classic = R"({"v":"5.7.0","fr":30,"ip":0,"op":30,"w":100,"h":100,"layers":[]})";
    const QByteArray outline = R"({"v":"5.7.0","fr":30,"ip":0,"op":45,"w":100,"h":100,"layers":[]})";
    auto fileEntry = [&](const QString &role, const QString &name, const QByteArray &bytes) {
        QFile f(src.filePath(name));
        if (!f.open(QIODevice::WriteOnly))
            return QJsonObject();
        f.write(bytes);
        return QJsonObject{
            {QStringLiteral("role"), role},
            {QStringLiteral("name"), name},
            {QStringLiteral("size"), qint64(bytes.size())},
            {QStringLiteral("sha256"),
             QString::fromLatin1(QCryptographicHash::hash(bytes, QCryptographicHash::Sha256).toHex())},
            {QStringLiteral("url"), QUrl::fromLocalFile(src.filePath(name)).toString()},
        };
    };
    const QJsonArray classicFiles{
        fileEntry(QStringLiteral("meta"), QStringLiteral("asset.json"), QByteArray("{}")),
        fileEntry(QStringLiteral("main"), QStringLiteral("lower-third.json"), classic),
    };
    const QJsonArray outlineFiles{
        fileEntry(QStringLiteral("meta"), QStringLiteral("asset.json"), QByteArray("{}")),
        fileEntry(QStringLiteral("main"), QStringLiteral("lower-third--outline.json"), outline),
    };

    AssetLibrary library;
    AppController state(&library);
    DriftAssetStore store(nullptr, &library, &state);
    store.applyPack(QJsonObject{
        {QStringLiteral("categories"),
         QJsonArray{QJsonObject{{QStringLiteral("id"), QStringLiteral("reactions")}}}},
        {QStringLiteral("assets"),
         QJsonArray{QJsonObject{
             {QStringLiteral("id"), QStringLiteral("lower-third")},
             {QStringLiteral("name"), QStringLiteral("Lower Third")},
             {QStringLiteral("kind"), QStringLiteral("lottie")},
             {QStringLiteral("category"), QStringLiteral("reactions")},
             {QStringLiteral("description"), QStringLiteral("A bar for a name")},
             {QStringLiteral("files"), classicFiles},
             {QStringLiteral("variants"),
              QJsonArray{
                  QJsonObject{{QStringLiteral("id"), QStringLiteral("classic")},
                              {QStringLiteral("name"), QStringLiteral("Classic")},
                              {QStringLiteral("files"), classicFiles}},
                  QJsonObject{{QStringLiteral("id"), QStringLiteral("outline")},
                              {QStringLiteral("name"), QStringLiteral("Outline")},
                              {QStringLiteral("description"), QStringLiteral("outlined edges")},
                              {QStringLiteral("tags"), QJsonArray{QStringLiteral("line")}},
                              {QStringLiteral("files"), outlineFiles}},
              }},
         }}},
    });

    QCOMPARE(store.search(QStringLiteral("outlined")).size(), 1);
    QCOMPARE(store.search(QStringLiteral("line")).size(), 1);
    QCOMPARE(store.installKey(QStringLiteral("lower-third"), QStringLiteral("classic")),
             QStringLiteral("lower-third"));
    QCOMPARE(store.installKey(QStringLiteral("lower-third"), QStringLiteral("outline")),
             QStringLiteral("lower-third--outline"));
    QCOMPARE(store.variantState(QStringLiteral("lower-third"), QStringLiteral("outline")),
             QStringLiteral("none"));

    QSignalSpy ready(&store, &DriftAssetStore::ready);
    store.install(QStringLiteral("lower-third"));
    QTRY_COMPARE(ready.size(), 1);
    QCOMPARE(ready.first().at(0).toString(), QStringLiteral("lower-third"));
    QCOMPARE(readFile(store.localPath(QStringLiteral("lower-third"))), classic);

    store.installVariant(QStringLiteral("lower-third"), QStringLiteral("outline"));
    QTRY_COMPARE(ready.size(), 2);
    QCOMPARE(ready.last().at(0).toString(), QStringLiteral("lower-third--outline"));
    QCOMPARE(ready.last().at(1).toString() == ready.first().at(1).toString(), false);
    QCOMPARE(readFile(store.localPath(QStringLiteral("lower-third--outline"))), outline);
    QCOMPARE(store.state(QStringLiteral("lower-third")), QStringLiteral("installed"));
    QCOMPARE(store.variantState(QStringLiteral("lower-third"), QStringLiteral("outline")),
             QStringLiteral("installed"));

    const QString root = DriftAssetStore::installRoot() + QStringLiteral("/lottie");
    QVERIFY(QFileInfo::exists(root + QStringLiteral("/lower-third/lower-third.json")));
    QVERIFY(!QFileInfo::exists(root + QStringLiteral("/lower-third/lower-third--outline.json")));
    QVERIFY(QFileInfo::exists(root + QStringLiteral("/lower-third--outline/lower-third--outline.json")));
    QVERIFY(!QDir(root).exists(QStringLiteral("lower-third--classic")));
}

void EditorStateTest::audioAdjustmentTrackArrivesWithAClip()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    state.setPlayheadSeconds(2.0);
    state.addAdjustmentTrack(QStringLiteral("audioEffects"));

    const drift::Track &track = state.project()->tracks().at(state.selectedTrack());
    QVERIFY(track.isAdjustment());
    const drift::Clip &clip = track.clips.at(state.selectedClip());
    QCOMPARE(clip.type, drift::ClipType::Adjustment);
    QCOMPARE(clip.adjustmentKind, drift::AdjustmentKind::AudioEffects);
    QCOMPARE(clip.timelineStart, drift::secondsToUs(2.0));

    state.undo();
    for (const drift::Track &t : state.project()->tracks())
        QVERIFY(!t.isAdjustment());
}

// CapCut's text masks: a selected text shows the Masks tab, and a mask added to it is listed as
// its own, like a photo's.
// An After Effects null is not drawn (0.30): no Shape tab, fill or stroke; it says it is a null.
void EditorStateTest::nullObjectHasNoShapeTab()
{
    AssetLibrary library;
    AppController state(&library);
    state.addNullObject();
    const QStringList caps = state.selectedClipData().value(QStringLiteral("caps")).toStringList();
    QVERIFY(caps.contains(QStringLiteral("nullObject")));
    QVERIFY(caps.contains(QStringLiteral("transformable")));
    QVERIFY(!caps.contains(QStringLiteral("shape")));
}

void EditorStateTest::textClipTakesMasks()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(state.selectedClipData().value(QStringLiteral("caps")).toStringList().contains(QStringLiteral("maskable")));

    const QString added = state.addMaskToClipInPlace(track, clip, QStringLiteral("ellipse"));
    QVERIFY(!added.isEmpty());
    int textTrack = -1, textClip = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        const drift::Track &tr = state.project()->tracks().at(t);
        for (int c = 0; c < tr.clips.size(); ++c) {
            if (tr.clips.at(c).type == drift::ClipType::Text) {
                textTrack = t;
                textClip = c;
            }
        }
    }
    QVERIFY(textTrack >= 0);
    const QVariantList masks = state.linkedMaskClips(textTrack, textClip);
    QCOMPARE(masks.size(), 1);
    QCOMPARE(masks.first().toMap().value(QStringLiteral("id")).toString(), added);
}

// "Save as my animation": the slot's preset with the clip's settings as its defaults, listed
// under Mine, and removable again.
void EditorStateTest::textAnimationSavesAsOwnPreset()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });
    QDir(drift::TextAnimationPresetCatalog::userDir()).removeRecursively();
    drift::TextAnimationPresetCatalog::instance().reload();

    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(state.saveTextAnimationAsPreset(track, clip, QStringLiteral("in"), QStringLiteral("Mine")).isEmpty());

    state.setTextAnimationSlot(track, clip, QStringLiteral("in"),
                               {{QStringLiteral("preset"), QStringLiteral("fade")},
                                {QStringLiteral("params"), QVariantMap{{QStringLiteral("duration"), 1.25}}}});
    const QString id = state.saveTextAnimationAsPreset(track, clip, QStringLiteral("in"), QStringLiteral("  Slow fade "));
    QVERIFY(drift::isUserTextAnimationPresetId(id));
    const std::optional<drift::TextAnimationPreset> saved = drift::TextAnimationPresetCatalog::instance().presetForId(id);
    QVERIFY(saved.has_value());
    QCOMPARE(saved->label, QStringLiteral("Slow fade"));
    QCOMPARE(saved->category, QStringLiteral("mine"));
    QCOMPARE(saved->param(QStringLiteral("duration"))->defaultValue.scalar, 1.25);

    QVERIFY(state.deleteUserTextAnimationPreset(id));
    // Gone from the galleries, but the texts that use it keep playing it (auditoría D4): the
    // catalog keeps a copy, and the project carries it on save.
    bool listed = false;
    for (const drift::TextAnimationPreset &p : drift::TextAnimationPresetCatalog::instance().presets())
        listed = listed || p.id == id;
    QVERIFY(!listed);
    QVERIFY(drift::TextAnimationPresetCatalog::instance().presetForId(id).has_value());
    QDir(drift::TextAnimationPresetCatalog::userDir()).removeRecursively();
    drift::TextAnimationPresetCatalog::instance().reload();
}

// The animation editor (Personalizar): a preset slot comes back as the animators it plays, an
// edited list sent through setTextAnimationSlot becomes the slot's own and moves the text
// differently, undo returns to the preset, and the edited slot saved as my animation plays the same.
void EditorStateTest::textAnimationEditorRoundTripsAnimators()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });
    QDir(drift::TextAnimationPresetCatalog::userDir()).removeRecursively();
    drift::TextAnimationPresetCatalog::instance().reload();
    const auto cleanup = qScopeGuard([] {
        QDir(drift::TextAnimationPresetCatalog::userDir()).removeRecursively();
        drift::TextAnimationPresetCatalog::instance().reload();
    });

    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const QString in = QStringLiteral("in");

    // Five letters on one line; the window is the clip's own (it starts at 0).
    const auto frameAt = [&](drift::TimeUs t) {
        const drift::Clip &c = state.project()->tracks().at(track).clips.at(clip);
        const drift::ResolvedTextAnimation r = drift::resolveTextAnimation(c.textStyle.animation);
        QList<drift::textanim::FragmentInfo> frags;
        for (int i = 0; i < 5; ++i) {
            drift::textanim::FragmentInfo f;
            f.charIndex = i;
            f.nonSpaceIndex = i;
            f.advance = 20.0;
            f.ascent = 40.0;
            f.textStart = i;
            f.textLength = 1;
            frags.append(f);
        }
        drift::textanim::Domains domains;
        domains.chars = 5;
        domains.nonSpaceChars = 5;
        domains.words = 1;
        domains.lines = 1;
        drift::textanim::EvalContext ctx;
        ctx.windowStartUs = 0;
        ctx.windowDurationUs = 3'000'000;
        ctx.timelineUs = t;
        ctx.boxWidthPx = 100.0;
        ctx.boxHeightPx = 64.0;
        return drift::textanim::evaluateTextAnimation(r.set, r.resolved, frags, domains, ctx);
    };

    // An empty slot starts the editor with one part.
    const QVariantMap fresh = state.textAnimationSlotForEditing(track, clip, in);
    QCOMPARE(fresh.value(QStringLiteral("source")).toString(), QStringLiteral("new"));
    QCOMPARE(fresh.value(QStringLiteral("animators")).toList().size(), 1);

    // A preset slot: the editor gets exactly what the catalogue expands for In.
    state.setTextAnimationSlot(track, clip, in, {{QStringLiteral("preset"), QStringLiteral("fade")}});
    const QVariantMap fromPreset = state.textAnimationSlotForEditing(track, clip, in);
    QCOMPARE(fromPreset.value(QStringLiteral("source")).toString(), QStringLiteral("preset"));
    const std::optional<drift::TextAnimationPreset> fade =
        drift::TextAnimationPresetCatalog::instance().presetForId(QStringLiteral("fade"));
    QVERIFY(fade.has_value());
    const drift::ResolvedPresetSlot expanded = drift::resolvePresetSlot(*fade, {}, drift::TextAnimSlotKind::In);
    const QVariantList presetAnimators = fromPreset.value(QStringLiteral("animators")).toList();
    QCOMPARE(presetAnimators.size(), expanded.animators.size());
    QCOMPARE(QJsonObject::fromVariantMap(presetAnimators.first().toMap()),
             drift::textAnimatorToJson(expanded.animators.first()));
    QVERIFY(frameAt(0).block.opacity < 0.01); // the fade (whole block) starts invisible

    // Edited in the editor: letters drop in from 80 px one after another, no fade.
    const QVariantMap edited{
        {QStringLiteral("selectors"),
         QVariantList{QVariantMap{{QStringLiteral("driver"), QStringLiteral("stagger")},
                                  {QStringLiteral("domain"), QStringLiteral("character")},
                                  {QStringLiteral("staggerUs"), 100000},
                                  {QStringLiteral("durationUs"), 300000},
                                  {QStringLiteral("ease"), QStringLiteral("linear")},
                                  {QStringLiteral("order"), QStringLiteral("forward")}}}},
        {QStringLiteral("props"),
         QVariantMap{{QStringLiteral("position"), QVariantMap{{QStringLiteral("x"), 0.0},
                                                              {QStringLiteral("y"), 80.0},
                                                              {QStringLiteral("unit"), QStringLiteral("px")}}}}},
    };
    QVariantMap patch = fromPreset;
    patch.remove(QStringLiteral("source"));
    patch.remove(QStringLiteral("label"));
    patch.insert(QStringLiteral("animators"), QVariantList{edited});
    state.setTextAnimationSlot(track, clip, in, patch);

    const drift::TextAnimationSlot &slot = state.project()->tracks().at(track).clips.at(clip).textStyle.animation.in;
    QVERIFY(slot.presetId.isEmpty());
    QCOMPARE(slot.animators.size(), 1);
    const QVariantMap inlineSlot = state.textAnimationSlotForEditing(track, clip, in);
    QCOMPARE(inlineSlot.value(QStringLiteral("source")).toString(), QStringLiteral("inline"));
    QCOMPARE(inlineSlot.value(QStringLiteral("animators")).toList(), state.normalizeTextAnimators(QVariantList{edited}));

    const drift::textanim::Frame start = frameAt(0);
    QCOMPARE(start.props.first().opacity, 1.0);
    QCOMPARE(start.props.first().dy, 80.0);
    const drift::textanim::Frame mid = frameAt(250'000);
    QVERIFY(mid.props.at(0).dy < mid.props.at(1).dy); // the first letter is further along
    QVERIFY(qAbs(mid.props.at(1).dy - 40.0) < 0.5);   // halfway: (250 − 100) / 300
    QCOMPARE(frameAt(1'000'000).props.last().dy, 0.0); // all settled

    // One undo step back to the preset.
    state.undo();
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).textStyle.animation.in.presetId, QStringLiteral("fade"));
    QCOMPARE(state.textAnimationSlotForEditing(track, clip, in).value(QStringLiteral("source")).toString(),
             QStringLiteral("preset"));

    // Saved as my animation, it plays the edited motion when picked again.
    state.setTextAnimationSlot(track, clip, in, patch);
    const QString id = state.saveTextAnimationAsPreset(track, clip, in, QStringLiteral("Drop"));
    QVERIFY(drift::isUserTextAnimationPresetId(id));
    const std::optional<drift::TextAnimationPreset> mine = drift::TextAnimationPresetCatalog::instance().presetForId(id);
    QVERIFY(mine.has_value());
    QCOMPARE(mine->category, QStringLiteral("mine"));
    QVERIFY(mine->supportsSlot(drift::TextAnimSlotKind::In));
    state.setTextAnimationSlot(track, clip, in, {{QStringLiteral("preset"), id}});
    const drift::textanim::Frame replayed = frameAt(250'000);
    QCOMPARE(replayed.props.at(0).dy, mid.props.at(0).dy);
    QCOMPARE(replayed.props.at(1).dy, mid.props.at(1).dy);
}

// Motion tracking end to end, on a photo so no video decoder is needed: a text over it follows
// "what it covers", which never moves, so the baked keys keep the text where it was. A text on
// its own reports there is nothing to follow, and Remove tracking leaves one still position.
void EditorStateTest::motionTrackingKeysTheElementOverItsVideo()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString photoPath = dir.filePath(QStringLiteral("texture.png"));
    QImage texture(320, 180, QImage::Format_RGB32);
    for (int y = 0; y < texture.height(); ++y) {
        for (int x = 0; x < texture.width(); ++x) {
            const int v = ((x / 10) * 7 + (y / 10) * 13) % 5 * 50;
            texture.setPixel(x, y, qRgb(v, 255 - v, (v * 3) % 256));
        }
    }
    QVERIFY(texture.save(photoPath));

    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.setResolution(640, 360);
    project.setFps(10);
    project.tracks().clear();

    drift::Track textTrack{.type = drift::TrackType::Text};
    textTrack.id = QStringLiteral("t1");
    drift::Clip text;
    text.id = QStringLiteral("label");
    text.type = drift::ClipType::Text;
    text.textContent = QStringLiteral("Hi");
    text.timelineDuration = drift::secondsToUs(2.0);
    text.transformX.setKeyframe(0, 200.0);
    text.transformY.setKeyframe(0, 120.0);
    text.transformW.setKeyframe(0, 120.0);
    text.transformH.setKeyframe(0, 80.0);
    textTrack.clips.append(text);
    project.tracks().append(textTrack);

    MotionTrackController *tracking = state.motionTrack();
    QVERIFY(!tracking->sourceFor(0, 0).value(QStringLiteral("ok")).toBool());

    drift::Track videoTrack{.type = drift::TrackType::Video};
    videoTrack.id = QStringLiteral("v1");
    drift::Clip photo;
    photo.id = QStringLiteral("photo");
    photo.type = drift::ClipType::Image;
    photo.path = photoPath;
    photo.timelineDuration = drift::secondsToUs(2.0);
    photo.srcOut = photo.timelineDuration;
    videoTrack.clips.append(photo);
    project.tracks().append(videoTrack);

    const QVariantMap source = tracking->sourceFor(0, 0);
    QVERIFY(source.value(QStringLiteral("ok")).toBool());
    QVERIFY(source.value(QStringLiteral("canScale")).toBool()); // a text scales its letters too
    QVERIFY(!tracking->info(0, 0).value(QStringLiteral("has")).toBool());

    state.setPlayheadSeconds(1.0);
    QSignalSpy finished(tracking, &MotionTrackController::finished);
    tracking->track(0, 0, QStringLiteral("object"), true);
    QVERIFY(finished.wait(60000));
    QVERIFY(finished.first().at(0).toBool());

    const drift::Clip &tracked = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(tracked.transformX.keyframes().size() >= 5);
    for (const drift::TimeUs t : tracked.transformX.keyframes().keys()) {
        QVERIFY(std::abs(tracked.transformX.evaluateAt(t) - 200.0) < 1.5);
        QVERIFY(std::abs(tracked.transformY.evaluateAt(t) - 120.0) < 1.5);
    }
    // With Scale, the box and the font size are keyed too (a still photo: the scale stays 1).
    QVERIFY(tracked.transformW.keyframes().size() >= 5);
    QVERIFY(std::abs(tracked.transformW.evaluateAt(drift::secondsToUs(0.5)) - 120.0) < 6.0);
    QVERIFY(tracked.textStyle.keyframes.value(QStringLiteral("pixelSize")).keyframes().size() >= 5);

    // What was found is kept on the element and travels with the project.
    QVERIFY(tracked.motionTrack.has_value());
    QCOMPARE(tracked.motionTrack->mode, QStringLiteral("object"));
    QCOMPARE(tracked.motionTrack->sourceClipId, QStringLiteral("photo"));
    QVERIFY(tracked.motionTrack->samples.size() >= 15);
    const QVariantMap info = tracking->info(0, 0);
    QVERIFY(info.value(QStringLiteral("has")).toBool());
    QVERIFY(!info.value(QStringLiteral("sourceMissing")).toBool());
    QVERIFY(tracking->targetAt(0, 0).value(QStringLiteral("ok")).toBool());

    // Scale off: re-baked without analysing, back to the size it had.
    QVERIFY(tracking->setOption(0, 0, QStringLiteral("followScale"), false));
    const drift::Clip &unscaled = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(unscaled.transformW.keyframes().size(), 1);
    QVERIFY(!unscaled.textStyle.keyframes.contains(QStringLiteral("pixelSize")));
    QVERIFY(unscaled.transformX.keyframes().size() >= 5);
    QVERIFY(!unscaled.motionTrack->followScale);

    // The video moved half a second later after tracking: realigned, the path moves with it.
    state.project()->tracks()[1].clips[0].timelineStart = drift::secondsToUs(0.5);
    state.project()->tracks()[0].clips[0].timelineDuration = drift::secondsToUs(2.5);
    QVERIFY(tracking->realign(0, 0));
    const drift::Clip &moved = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(moved.transformX.keyframes().firstKey() >= drift::secondsToUs(0.5) - 1);

    state.undo();
    state.undo();
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).transformX.keyframes().size(), 1);
    state.redo();
    tracking->clear(0, 0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).transformX.keyframes().size(), 1);
    QVERIFY(!state.project()->tracks().at(0).clips.at(0).motionTrack.has_value());
}

void EditorStateTest::motionTrackingHidesAnObjectAndDrivesAMask()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString photoPath = dir.filePath(QStringLiteral("texture.png"));
    QImage texture(320, 180, QImage::Format_RGB32);
    for (int y = 0; y < texture.height(); ++y) {
        for (int x = 0; x < texture.width(); ++x) {
            const int v = ((x / 10) * 7 + (y / 10) * 13) % 5 * 50;
            texture.setPixel(x, y, qRgb(v, 255 - v, (v * 3) % 256));
        }
    }
    QVERIFY(texture.save(photoPath));

    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.setResolution(640, 360);
    project.setFps(10);
    project.tracks().clear();

    // A standalone mask layer over a photo: a canvas-space mask.
    drift::Clip mask;
    mask.id = QStringLiteral("mask");
    mask.type = drift::ClipType::Adjustment;
    mask.adjustmentKind = drift::AdjustmentKind::Mask;
    mask.timelineDuration = drift::secondsToUs(2.0);
    mask.srcOut = mask.timelineDuration;
    mask.mask.shape = drift::MaskShape::Ellipse;
    mask.mask.x = 0.4;
    mask.mask.y = 0.5;
    mask.mask.w = 0.2;
    mask.mask.h = 0.3;
    project.tracks().append(drift::Track{.type = drift::TrackType::Adjustment, .clips = {mask}});
    drift::Track videoTrack{.type = drift::TrackType::Video};
    videoTrack.id = QStringLiteral("v1");
    drift::Clip photo;
    photo.id = QStringLiteral("photo");
    photo.type = drift::ClipType::Image;
    photo.path = photoPath;
    photo.timelineDuration = drift::secondsToUs(2.0);
    photo.srcOut = photo.timelineDuration;
    videoTrack.clips.append(photo);
    project.tracks().append(videoTrack);

    MotionTrackController *tracking = state.motionTrack();
    QVERIFY(tracking->maskFollowSource(0, 0).value(QStringLiteral("ok")).toBool());
    QVERIFY(!tracking->maskFollowSource(1, 0).value(QStringLiteral("ok")).toBool()); // the photo is no mask

    // The mask follows what it covers: a still photo, so it stays where it is, keyed.
    state.setPlayheadSeconds(1.0);
    QSignalSpy finished(tracking, &MotionTrackController::finished);
    tracking->maskFollow(0, 0, false);
    QVERIFY(finished.wait(60000));
    QVERIFY(finished.last().at(0).toBool());
    const drift::Mask &followed = state.project()->tracks().at(0).clips.at(0).mask;
    QVERIFY(followed.keyframes.value(QStringLiteral("x")).keyframes().size() >= 5);
    for (const drift::TimeUs t : followed.keyframes.value(QStringLiteral("x")).keyframes().keys()) {
        QVERIFY(std::abs(followed.keyframes.value(QStringLiteral("x")).evaluateAt(t) - 0.4) < 0.01);
        QVERIFY(std::abs(followed.keyframes.value(QStringLiteral("y")).evaluateAt(t) - 0.5) < 0.01);
    }
    QVERIFY(!followed.keyframes.contains(QStringLiteral("w"))); // its size is left alone
    state.undo();
    QVERIFY(!state.project()->tracks().at(0).clips.at(0).mask.keyframes.contains(QStringLiteral("x")));

    // Hide an object of the photo: a pixelate layer right above it, its oval on the object.
    const int tracksBefore = state.project()->tracks().size();
    tracking->hideObject(1, 0, QStringLiteral("pixelate"),
                         QVariantMap{{QStringLiteral("x"), 0.3}, {QStringLiteral("y"), 0.4},
                                     {QStringLiteral("w"), 0.2}, {QStringLiteral("h"), 0.2}});
    QVERIFY(finished.wait(60000));
    QVERIFY(finished.last().at(0).toBool());
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);
    const drift::Track &layerTrack = state.project()->tracks().at(1);
    QCOMPARE(layerTrack.type, drift::TrackType::Adjustment);
    const drift::Clip &layer = layerTrack.clips.at(0);
    QCOMPARE(layer.adjustmentKind, drift::AdjustmentKind::VideoEffects);
    QVERIFY(layer.masksLimitEffects);
    QCOMPARE(layer.effects.size(), 1);
    QCOMPARE(layer.mask.shape, drift::MaskShape::Ellipse);
    const drift::KeyframeTrack<double> x = layer.mask.keyframes.value(QStringLiteral("x"));
    QVERIFY(x.keyframes().size() >= 5);
    QVERIFY(std::abs(x.evaluateAt(drift::secondsToUs(0.5)) - 0.4) < 0.02); // the box's centre
    // The oval is the box a little larger (0.2 x 1.2). The tracker follows scale here, and on this
    // repeating texture it may take a step or two, so the size is checked loosely.
    const double ovalW = layer.mask.keyframes.value(QStringLiteral("w")).evaluateAt(0);
    QVERIFY2(ovalW > 0.19 && ovalW < 0.30, qPrintable(QString::number(ovalW)));
    // The photo is still where it was, under its new layer.
    QCOMPARE(state.project()->tracks().at(2).clips.at(0).id, QStringLiteral("photo"));
    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);

    // Nothing picked: refused with a message, nothing added.
    tracking->hideObject(1, 0, QStringLiteral("blur"), QVariantMap{});
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
}

// Jorge, 2026-10-30: a first shape in a new project used to leave the empty «Video 1» it starts with under its
// own track. Now it takes that track over; once the project has clips, a shape gets a track of its own again.
void EditorStateTest::firstShapeTakesTheEmptyStartingTrack()
{
    AssetLibrary library;
    AppController state(&library);
    QCOMPARE(state.project()->tracks().size(), 1);
    state.addShapeClip(QStringLiteral("circle"), 0.0);
    QCOMPARE(state.project()->tracks().size(), 1);
    QCOMPARE(state.project()->tracks().at(0).type, drift::TrackType::Shape);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    // Undo gives the new project back as it was.
    state.undo();
    QCOMPARE(state.project()->tracks().size(), 1);
    QCOMPARE(state.project()->tracks().at(0).type, drift::TrackType::Video);
    QVERIFY(state.project()->tracks().at(0).clips.isEmpty());
    // A text keeps the starting video track beside it, as before.
    state.addTextClip(QStringLiteral("Hola"), 0.0);
    QCOMPARE(state.project()->tracks().size(), 2);
}

// 0.28 stage 4: two still shapes combine into one layer of parts (each where it was, one undo step), the preview
// frames place the parts on the layer's box, and separating gives two layers back.
void EditorStateTest::shapeLayerCombineSeparateAndFrames()
{
    AssetLibrary library;
    AppController state(&library);
    state.addShapeClip(QStringLiteral("rectangle"), 0.0);
    const int firstTrack = state.selectedTrack();
    const int c1 = state.selectedClip();
    state.addShapeClip(QStringLiteral("circle"), 0.0);
    const int t2 = state.selectedTrack();
    const int c2 = state.selectedClip();
    // The circle overlaps it in time, so it got a track of its own above (the rectangle's moved down one).
    const int t1 = t2 <= firstTrack ? firstTrack + 1 : firstTrack;
    QVERIFY(t1 != t2);
    QVERIFY(state.project()->tracks().at(t1).clips.at(c1).shapeStyle.kind != drift::ShapeKind::Ellipse);
    state.setSelection({QVariantMap{{QStringLiteral("track"), t1}, {QStringLiteral("clip"), c1}},
                        QVariantMap{{QStringLiteral("track"), t2}, {QStringLiteral("clip"), c2}}});
    const auto clipAt = [&](int t, int c) -> const drift::Clip & { return state.project()->tracks().at(t).clips.at(c); };
    const QRectF boxA(clipAt(t1, c1).transformX.evaluateAt(0), clipAt(t1, c1).transformY.evaluateAt(0),
                      clipAt(t1, c1).transformW.evaluateAt(0), clipAt(t1, c1).transformH.evaluateAt(0));
    const int tracksBefore = state.project()->tracks().size();
    QVERIFY(state.combineSelectedShapes());
    QCOMPARE(state.project()->tracks().size(), tracksBefore - 1);
    const drift::Clip &layer = clipAt(state.selectedTrack(), state.selectedClip());
    QCOMPARE(int(layer.shapeStyle.parts.size()), 2);
    // The top one (the circle, on the upper track) first.
    QCOMPARE(layer.shapeStyle.parts.at(0).shape.kind, drift::ShapeKind::Ellipse);
    // The rectangle's part sits where the rectangle was: its frame's corners on the layer's box.
    const QVariantList frames = state.shapePartFrames(state.selectedTrack(), state.selectedClip());
    QCOMPARE(frames.size(), 2);
    const QVariantMap rect = frames.at(1).toMap();
    const QVariantList pts = rect.value(QStringLiteral("pts")).toList();
    const double lx = layer.transformX.evaluateAt(0), ly = layer.transformY.evaluateAt(0);
    const double lw = layer.transformW.evaluateAt(0), lh = layer.transformH.evaluateAt(0);
    QVERIFY(qAbs(lx + pts.at(0).toDouble() * lw - boxA.left()) < 0.5);
    QVERIFY(qAbs(ly + pts.at(1).toDouble() * lh - boxA.top()) < 0.5);
    QVERIFY(qAbs(lx + pts.at(4).toDouble() * lw - boxA.right()) < 0.5);
    QVERIFY(qAbs(ly + pts.at(5).toDouble() * lh - boxA.bottom()) < 0.5);
    // Undo brings the two shapes back.
    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
    state.redo();
    // Separate: two layers again, each holding one part.
    const int before = state.project()->tracks().size();
    QVERIFY(state.separateShapeParts(state.selectedTrack(), state.selectedClip()));
    QCOMPARE(state.project()->tracks().size(), before + 1);
    QCOMPARE(int(clipAt(state.selectedTrack(), state.selectedClip()).shapeStyle.parts.size()), 1);
}

// Audit of the 0.28 parts: a duplicated group gives every part inside its own id (two children used to share
// one), and splitting a layer of parts carries each part's keys to the tail from the cut, not from the start.
void EditorStateTest::shapePartDuplicateAndSplitKeepIdsAndKeys()
{
    AssetLibrary library;
    AppController state(&library);
    state.addShapeClip(QStringLiteral("rectangle"), 0.0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const auto clip = [&]() -> const drift::Clip & { return state.project()->tracks().at(t).clips.at(c); };
    const QString ellipse = state.addShapePart(t, c, QStringLiteral("ellipse"));
    QVERIFY(!ellipse.isEmpty());
    const QString group = state.groupShapePart(t, c, ellipse);
    QVERIFY(!group.isEmpty());
    state.selectShapePart(t, c, group);
    QVERIFY(!state.addShapePart(t, c, QStringLiteral("star")).isEmpty()); // into the picked group: two children
    QVERIFY(!state.duplicateShapePart(t, c, group).isEmpty());
    QStringList ids;
    std::vector<const drift::ShapePart *> stack;
    for (const drift::ShapePart &part : clip().shapeStyle.parts)
        stack.push_back(&part);
    while (!stack.empty()) {
        const drift::ShapePart *part = stack.back();
        stack.pop_back();
        ids.append(part->id);
        for (const drift::ShapePart &child : part->children)
            stack.push_back(&child);
    }
    QCOMPARE(ids.size(), 7); // the first part, the group and its two, the copy and its two
    QCOMPARE(QSet<QString>(ids.begin(), ids.end()).size(), ids.size());

    // A Position X key at 0 s and at 4 s on the ellipse; split at 2 s: the tail starts from the middle value.
    state.selectShapePart(t, c, QString());
    const QString prop = QStringLiteral("part.%1.x").arg(ellipse);
    state.setClipKeyframe(t, c, prop, 0.0, 0.0);
    state.setClipKeyframe(t, c, prop, 4.0, 100.0);
    const drift::ShapePart *before = drift::findShapePart(clip().shapeStyle.parts, ellipse);
    QVERIFY(before && before->keyframes.contains(QStringLiteral("x")));
    const double mid = before->keyframes.value(QStringLiteral("x")).evaluateAt(2000000);
    state.splitClipAt(t, c, 2.0);
    QCOMPARE(state.project()->tracks().at(t).clips.size(), 2);
    const drift::Clip &tail = state.project()->tracks().at(t).clips.at(1);
    const drift::ShapePart *after = drift::findShapePart(tail.shapeStyle.parts, ellipse);
    QVERIFY(after && after->keyframes.contains(QStringLiteral("x")));
    QVERIFY(qAbs(after->keyframes.value(QStringLiteral("x")).evaluateAt(0) - mid) < 0.5);
}

// The Rotate 90° chips on an animated angle set a key at the playhead, as After Effects does, instead of
// throwing the animation away (tutorial 22: 90° at 0 s, then «0°» at 1 s).
void EditorStateTest::rotationSnapKeysWhileAnimating()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    state.setClipKeyframe(t, c, QStringLiteral("rotation"), 0.0, 90.0);
    state.setClipKeyframe(t, c, QStringLiteral("rotation"), 0.5, 45.0);
    state.setPlayheadSeconds(1.0);
    state.setClipRotationSnap(t, c, 0.0);
    const drift::Clip &clip = state.project()->tracks().at(t).clips.at(c);
    QCOMPARE(clip.rotation.keyframes().size(), 3);
    QCOMPARE(clip.rotation.evaluateAt(0), 90.0);
    QCOMPARE(clip.rotation.evaluateAt(drift::secondsToUs(1.0)), 0.0);
}

void EditorStateTest::addTextClip()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    QVERIFY(state.durationSeconds() > 0.0);
    QCOMPARE(state.selectedClip(), 0);
}

// 0.24: with letters shaded (setTextStyleRange), the layer calls the inspector makes edit the
// stack of those letters only, in one undo step each, and the block keeps its own.
void EditorStateTest::shadedLettersTakeLayersLooksAndBoxAlone()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("HOLA MUNDO"), 0.0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const auto clip = [&]() -> const drift::Clip & { return state.project()->tracks().at(t).clips.at(c); };
    const QList<drift::TextShadingLayer> blockLayers = clip().textStyle.layers;
    const auto runAt = [&](int at) { return drift::textRunAt(clip().textStyle.runs, at); };

    state.setTextStyleRange(t, c, 5, 10);
    const QString shadow = state.addTextLayer(t, c, QStringLiteral("shadow"));
    QVERIFY(!shadow.isEmpty());
    QCOMPARE(clip().textStyle.layers.size(), blockLayers.size());
    QVERIFY(runAt(5) && runAt(5)->layersEnabled);
    QCOMPARE(runAt(5)->layers.size(), blockLayers.size() + 1);
    QVERIFY(!runAt(2));

    // The layer's own controls reach it by id, in the letters' stack.
    state.setStyleLayer(t, c, shadow, QVariantMap{{QStringLiteral("offsetX"), 21.0}});
    const auto shadowOf = [&]() -> const drift::TextShadingLayer * {
        for (const drift::TextShadingLayer &l : runAt(5)->layers)
            if (l.id == shadow)
                return &l;
        return nullptr;
    };
    QVERIFY(shadowOf());
    QCOMPARE(shadowOf()->offsetX, 21.0);
    QCOMPARE(clip().textStyle.layers.size(), blockLayers.size());

    // One undo per call: back to the shadow as added, then to no stretch at all.
    state.undo();
    QVERIFY(shadowOf());
    QVERIFY(shadowOf()->offsetX != 21.0);
    state.undo();
    QVERIFY(!runAt(5) || !runAt(5)->layersEnabled);
    state.redo();
    QVERIFY(shadowOf());

    // Its id is its own, never one of the block's: a keyframe on it animates only these letters.
    QVERIFY(!drift::findTextLayer(clip().textStyle.layers, shadow));
    const QString prop = QStringLiteral("text.layer.%1.offsetX").arg(shadow);
    state.setClipKeyframe(t, c, prop, 0.0, 2.0);
    state.setClipKeyframe(t, c, prop, 1.0, 30.0);
    const drift::TextStyle halfway = clip().textStyle.resolvedAt(drift::secondsToUs(0.5));
    const drift::TextRun *halfRun = drift::textRunAt(halfway.runs, 5);
    QVERIFY(halfRun);
    const drift::TextShadingLayer *moving = drift::findTextLayer(halfRun->layers, shadow);
    QVERIFY(moving);
    QVERIFY2(moving->offsetX > 2.5 && moving->offsetX < 29.5, qPrintable(QString::number(moving->offsetX)));
    QCOMPARE(halfway.layers.size(), blockLayers.size());

    // Removing it there leaves the block alone too.
    QVERIFY(state.removeStyleLayer(t, c, shadow));
    QVERIFY(!shadowOf());
    QCOMPARE(clip().textStyle.layers.size(), blockLayers.size());

    // The box: a padding slider keeps the colour, and boxEnabled:false takes it away.
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("boxEnabled"), true},
                                                  {QStringLiteral("boxColor"), QStringLiteral("#ff0000ff")}});
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("boxPadding"), 12.0}});
    QVERIFY(runAt(6)->boxEnabled);
    QCOMPARE(runAt(6)->boxColor, QColor(0, 0, 255));
    QCOMPARE(runAt(6)->boxPadding, 12.0);
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("boxEnabled"), false}});
    QVERIFY(!runAt(6)->boxEnabled);

    // The transform: X then Y, and the first one stays.
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("offsetX"), 8.0}});
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("offsetY"), -4.0}});
    QVERIFY(runAt(7)->transformEnabled);
    QCOMPARE(runAt(7)->offsetX, 8.0);
    QCOMPARE(runAt(7)->offsetY, -4.0);

    // A look goes to the letters only; with nothing shaded it goes to the whole block again.
    const QVariantList looks = state.textLooks();
    QVERIFY(!looks.isEmpty());
    const QString lookId = looks.first().toMap().value(QStringLiteral("id")).toString();
    state.applyTextLook(t, c, lookId);
    QVERIFY(clip().textStyle.lookId.isEmpty());
    QVERIFY(runAt(5)->layersEnabled);
    state.setTextStyleRange(t, c, -1, -1);
    state.applyTextLook(t, c, lookId);
    QCOMPARE(clip().textStyle.lookId, lookId);

    // Spacing, opacity and superscript of the letters; a null value gives back the block's.
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("letterSpacing"), 12.0},
                                                  {QStringLiteral("opacity"), 0.5},
                                                  {QStringLiteral("baseline"), QStringLiteral("super")}});
    QVERIFY(runAt(6)->letterSpacingEnabled);
    QCOMPARE(runAt(6)->letterSpacing, 12.0);
    QCOMPARE(runAt(6)->opacity, 0.5);
    QCOMPARE(runAt(6)->baseline, 1);
    state.patchTextRuns(t, c, 5, 10, QVariantMap{{QStringLiteral("letterSpacing"), QVariant()},
                                                  {QStringLiteral("baseline"), QStringLiteral("none")}});
    QVERIFY(!runAt(6)->letterSpacingEnabled);
    QCOMPARE(runAt(6)->baseline, 0);
    QVERIFY(runAt(6)->opacityEnabled);

    // «Remove style» on «UN» of «MUNDO»: those letters lose theirs, the rest keep it.
    state.clearTextRunsIn(t, c, 6, 8);
    QVERIFY(!runAt(6) && !runAt(7));
    QVERIFY(runAt(5) && runAt(8));

    // Shrink to fit keeps the box; turned off, the box follows the text again.
    state.setTextStyle(t, c, QVariantMap{{QStringLiteral("shrinkToFit"), true}});
    QVERIFY(clip().textStyle.shrinkToFit);
    QVERIFY(!clip().textAutoFit);
    state.setTextStyle(t, c, QVariantMap{{QStringLiteral("shrinkToFit"), false}});
    QVERIFY(clip().textAutoFit);
}

// The inline editor: live text with the preedit rendered but never stored, geometry in canvas
// px, one undo step on commit and none on cancel.
void EditorStateTest::inlineTextEditCommitsOneUndoStepAndCancelRestores()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto textOf = [&] { return state.clipAt(track, clip).value(QStringLiteral("textContent")).toString(); };
    QSignalSpy geometry(&state, &AppController::inlineEditGeometryChanged);

    QVERIFY(state.inlineCaretQuad().isEmpty());
    state.beginInlineTextEdit(track, clip);
    QVERIFY(state.inlineTextEditing());
    QVERIFY(state.previewDragActive());

    // Typing with a preedit: the clip renders it, the model text does not hold it.
    state.updateInlineTextEdit(track, clip, QStringLiteral("Hello w"), 7, -1, -1, QStringLiteral("or"));
    QCOMPARE(textOf(), QStringLiteral("Hello wor"));
    QVERIFY(geometry.count() >= 2);
    QCOMPARE(state.inlineCaretQuad().size(), 4);
    QVERIFY(state.inlineSelectionQuads().isEmpty());

    state.updateInlineTextEdit(track, clip, QStringLiteral("Hello world"), 11, 6, 11, QString());
    QCOMPARE(textOf(), QStringLiteral("Hello world"));
    QCOMPARE(state.inlineSelectionQuads().size(), 1);
    QCOMPARE(state.inlineSelectionQuads().first().toList().size(), 4);

    // The caret's quad maps back to its own offset.
    const QVariantList quad = state.inlineCaretQuad();
    const QPointF centre = (quad.at(0).toPointF() + quad.at(2).toPointF()) / 2.0;
    QCOMPARE(state.inlineHitTest(centre), 11);
    QCOMPARE(state.inlineLineEdge(3, false), 0);
    QCOMPARE(state.inlineLineEdge(3, true), 11);
    QCOMPARE(state.inlineWordAt(8).value(QStringLiteral("start")).toInt(), 6);

    state.endInlineTextEdit(true);
    QVERIFY(!state.inlineTextEditing());
    QVERIFY(!state.previewDragActive());
    QCOMPARE(textOf(), QStringLiteral("Hello world"));
    state.undo();
    QCOMPARE(textOf(), QStringLiteral("Hello"));

    // Cancelled, the original comes back and nothing is left to undo to.
    state.beginInlineTextEdit(track, clip);
    state.updateInlineTextEdit(track, clip, QStringLiteral("Gone"), 4, -1, -1, QString());
    QCOMPARE(textOf(), QStringLiteral("Gone"));
    state.endInlineTextEdit(false);
    QCOMPARE(textOf(), QStringLiteral("Hello"));
    state.undo();
    QVERIFY(state.clipAt(track, clip).isEmpty());
}

// Adding with no text drops in a placeholder clip and asks the preview to open
// its inline editor, instead of the click doing nothing at all.
void EditorStateTest::addTextClipEmptyUsesPlaceholder()
{
    AssetLibrary library;
    AppController state(&library);
    QSignalSpy spy(&state, &AppController::inlineTextEditRequested);

    state.addTextClip(QString(), 0.0);

    QCOMPARE(spy.count(), 1);
    const int trackIndex = spy.at(0).at(0).toInt();
    const int clipIndex = spy.at(0).at(1).toInt();
    QCOMPARE(clipIndex, state.selectedClip());

    const QVariantMap clip = state.clipAt(trackIndex, clipIndex);
    QCOMPARE(clip.value(QStringLiteral("kind")).toString(), QStringLiteral("text"));
    QVERIFY(!clip.value(QStringLiteral("textContent")).toString().isEmpty());

    // The playhead must sit inside the clip, or the preview cannot show it.
    const double start = clip.value(QStringLiteral("start")).toDouble();
    const double duration = clip.value(QStringLiteral("duration")).toDouble();
    QVERIFY(state.playheadSeconds() >= start);
    QVERIFY(state.playheadSeconds() < start + duration);
}

// Passing real text keeps the old behaviour: no placeholder, no editor request.
void EditorStateTest::addTextClipWithTextDoesNotRequestEdit()
{
    AssetLibrary library;
    AppController state(&library);
    QSignalSpy spy(&state, &AppController::inlineTextEditRequested);

    state.addTextClip(QStringLiteral("Hello"), 0.0);

    QCOMPARE(spy.count(), 0);
    QCOMPARE(state.clipAt(state.selectedTrack(), state.selectedClip())
                 .value(QStringLiteral("textContent"))
                 .toString(),
             QStringLiteral("Hello"));
}

void EditorStateTest::addTextClipWithPresetAppliesStyle()
{
    AssetLibrary library;
    AppController state(&library);
    QSignalSpy spy(&state, &AppController::inlineTextEditRequested);

    state.addTextClip(QString(), 0.0, QStringLiteral("neon"));

    QCOMPARE(spy.count(), 1);
    const QVariantMap clip = state.clipAt(state.selectedTrack(), state.selectedClip());
    const QVariantMap style = clip.value(QStringLiteral("textStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("packId")).toString(), QStringLiteral("neon"));
    QCOMPARE(style.value(QStringLiteral("fontFamily")).toString(), QStringLiteral("Bebas Neue"));
}

namespace {

struct TextBox
{
    double x = 0, y = 0, w = 0, h = 0;
    double cx() const { return x + w / 2.0; }
    double cy() const { return y + h / 2.0; }
};

TextBox textBoxOf(const drift::Clip &clip)
{
    return {clip.transformX.evaluateAt(0), clip.transformY.evaluateAt(0), clip.transformW.evaluateAt(0),
            clip.transformH.evaluateAt(0)};
}

} // namespace

// Like CapCut: a new text's box is the size of its words, centred on the canvas, and it grows
// about its centre as the text gets longer or larger, in the same undo step as the edit.
void EditorStateTest::newTextBoxHugsItsWordsAndGrowsWithThem()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(1280, 720);
    state.addTextClip(QStringLiteral("Hi"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };

    QVERIFY(clipNow().textAutoFit);
    const TextBox first = textBoxOf(clipNow());
    const QSizeF words = drift::text::naturalTextSize(QStringLiteral("Hi"), clipNow().textStyle, 1280 * 0.9);
    QVERIFY(words.width() > 0.0);
    // Holds the words with a little air, nowhere near the old full-width band.
    QVERIFY(first.w >= words.width());
    QVERIFY(first.h >= words.height());
    QVERIFY(first.w < words.width() + clipNow().textStyle.pixelSize * 1.5);
    QVERIFY(first.w < 1280 * 0.5);
    QVERIFY(qAbs(first.cx() - 640.0) < 0.5);
    QVERIFY(qAbs(first.cy() - 360.0) < 0.5);

    // Longer words: wider, same centre.
    state.setClipTextContent(track, clip, QStringLiteral("Hi there, this is longer"));
    const TextBox longer = textBoxOf(clipNow());
    QVERIFY(longer.w > first.w * 2.0);
    QVERIFY(qAbs(longer.cx() - first.cx()) < 0.5);
    QVERIFY(qAbs(longer.cy() - first.cy()) < 0.5);

    // Past 90 % of the canvas the words wrap instead: a second line, never wider than the canvas.
    state.setClipTextContent(track, clip,
                             QStringLiteral("A sentence long enough that it can never fit on one line of a "
                                            "1280 pixel wide canvas at the default size"));
    const TextBox wrapped = textBoxOf(clipNow());
    QVERIFY(wrapped.w <= 1280.0);
    QVERIFY(wrapped.h > longer.h * 1.5);
    QVERIFY(qAbs(wrapped.cx() - first.cx()) < 0.5);

    // One undo step brings the text and its box back together.
    state.undo();
    QCOMPARE(clipNow().textContent, QStringLiteral("Hi there, this is longer"));
    QVERIFY(qAbs(textBoxOf(clipNow()).w - longer.w) < 0.01);

    // A bigger font grows the box too.
    state.setTextStyle(track, clip, {{QStringLiteral("pixelSize"), clipNow().textStyle.pixelSize * 2}});
    const TextBox bigger = textBoxOf(clipNow());
    QVERIFY(bigger.h > longer.h * 1.5);
    // Twice the size no longer fits on one line of this canvas: it wraps, so it is wider but
    // capped by the 90 % wrap width rather than twice as wide.
    QVERIFY(bigger.w > longer.w);
    QVERIFY(bigger.w <= 1280.0);
    QVERIFY(qAbs(bigger.cx() - first.cx()) < 0.5);
    QVERIFY(clipNow().textAutoFit);

    // Some letters twice as big make their line taller, so the box grows in height too (0.24: it
    // kept the block's line height and cut the big letters' tops off).
    state.setClipTextContent(track, clip, QStringLiteral("Hi there"));
    const TextBox plain = textBoxOf(clipNow());
    state.patchTextRuns(track, clip, 3, 8, {{QStringLiteral("sizeScale"), 2.0}});
    const TextBox tall = textBoxOf(clipNow());
    QVERIFY2(tall.h > plain.h * 1.5, qPrintable(QStringLiteral("%1 -> %2").arg(plain.h).arg(tall.h)));
#endif
}

void EditorStateTest::textBoxGrowsLiveWhileTyping()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const TextBox first = textBoxOf(clipNow());

    state.beginInlineTextEdit(track, clip);
    state.updateInlineTextEdit(track, clip, QStringLiteral("Hello wonderful world"), 21, -1, -1, QString());
    const TextBox typed = textBoxOf(clipNow());
    QVERIFY(typed.w > first.w * 2.0);
    QVERIFY(qAbs(typed.cx() - first.cx()) < 0.5);
    state.endInlineTextEdit(true);
    QVERIFY(qAbs(textBoxOf(clipNow()).w - typed.w) < 0.01);

    // The text and its box are one undo step.
    state.undo();
    QCOMPARE(clipNow().textContent, QStringLiteral("Hello"));
    QVERIFY(qAbs(textBoxOf(clipNow()).w - first.w) < 0.01);
#endif
}

// A text from a project made before boxes hugged their words has no flag: editing it never
// moves or resizes its box.
void EditorStateTest::oldProjectTextBoxNeverMoves()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.setResolution(1280, 720);
    project.tracks().clear();
    drift::Track textTrack{.type = drift::TrackType::Text};
    textTrack.id = QStringLiteral("t1");
    drift::Clip text;
    text.id = QStringLiteral("old");
    text.type = drift::ClipType::Text;
    text.textContent = QStringLiteral("Old");
    text.timelineDuration = drift::secondsToUs(3.0);
    text.srcOut = text.timelineDuration;
    text.transformX.setKeyframe(0, 0.0);
    text.transformY.setKeyframe(0, 252.0);
    text.transformW.setKeyframe(0, 1280.0);
    text.transformH.setKeyframe(0, 216.0);
    textTrack.clips.append(text);
    project.tracks().append(textTrack);

    state.setClipTextContent(0, 0, QStringLiteral("Old, and now a good deal longer"));
    state.setTextStyle(0, 0, {{QStringLiteral("pixelSize"), 120}});
    const drift::Clip &after = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(!after.textAutoFit);
    QCOMPARE(after.transformX.evaluateAt(0), 0.0);
    QCOMPARE(after.transformY.evaluateAt(0), 252.0);
    QCOMPARE(after.transformW.evaluateAt(0), 1280.0);
    QCOMPARE(after.transformH.evaluateAt(0), 216.0);
}

// Dragging a side of the box sets a wrap width on purpose: the text stops hugging and keeps that
// width as it is edited. A corner scales the whole text and keeps it hugging.
void EditorStateTest::sideResizeOfTextBoxStopsHugging()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hug"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const TextBox first = textBoxOf(clipNow());

    // A corner: font and box scale together, and it still hugs.
    state.beginPreviewDrag(QStringLiteral("Resize text"));
    state.previewSetTextRect(track, clip, first.x - first.w / 2.0, first.y - first.h / 2.0, first.w * 2.0,
                             first.h * 2.0, clipNow().textStyle.pixelSize * 2);
    state.commitPreviewDrag();
    QVERIFY(clipNow().textAutoFit);
    QVERIFY(qAbs(textBoxOf(clipNow()).w - first.w * 2.0) < 0.01);

    // A side: a width of its own, kept from now on.
    const TextBox scaled = textBoxOf(clipNow());
    state.beginPreviewDrag(QStringLiteral("Transform clip"));
    state.previewSetClipRect(track, clip, scaled.x, scaled.y, 900.0, scaled.h);
    state.commitPreviewDrag();
    QVERIFY(!clipNow().textAutoFit);
    state.setClipTextContent(track, clip, QStringLiteral("Hug, now with many more words in it"));
    QCOMPARE(textBoxOf(clipNow()).w, 900.0);
    QCOMPARE(textBoxOf(clipNow()).x, scaled.x);

    // Undoing the side drag brings the hugging back with the box.
    state.undo();
    state.undo();
    QVERIFY(clipNow().textAutoFit);
#endif
}

void EditorStateTest::textAroundACircleGetsABoxAroundTheRing()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    // 0.30 Academy: Around a circle drew a ring but the box stayed the flat line's, so the ring's letters
    // stood outside it. The hugging box takes the ring's size, centred where it was.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("VUELTA COMPLETA AL LAGO"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const TextBox flat = textBoxOf(clipNow());
    state.setTextStyle(track, clip, QVariantMap{{QStringLiteral("pathBend"), 40.0}, {QStringLiteral("pathCircle"), 100.0}});
    const TextBox ring = textBoxOf(clipNow());
    QVERIFY2(ring.h > flat.h * 3.0, qPrintable(QStringLiteral("ring %1x%2, flat %3x%4").arg(ring.w).arg(ring.h)
                                                    .arg(flat.w).arg(flat.h)));
    QVERIFY(ring.w >= flat.w - 1.0); // one line still fits: a narrower box wraps it and the ring goes flat
    QVERIFY(qAbs(ring.cx() - flat.cx()) < 1.0 && qAbs(ring.cy() - flat.cy()) < 1.0);
#endif
}

void EditorStateTest::relayingOutATextKeepsItsScaleAtOneHundred()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    // 0.30 Academy: a font size of 90 for 64 read Scale 141 %, a narrowed box 280 %. Changing the words, the
    // font or the box lays the text out again; only a real scale moves Scale off 100 %.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("RUTA DEL LAGO"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const auto scaleNow = [&]() {
        const QVariantMap n = state.clipNaturalSize(track, clip);
        return QPointF(textBoxOf(clipNow()).w / n.value(QStringLiteral("w")).toDouble(),
                       textBoxOf(clipNow()).h / n.value(QStringLiteral("h")).toDouble());
    };
    QVERIFY(QLineF(scaleNow(), QPointF(1.0, 1.0)).length() < 0.01);
    state.setTextStyle(track, clip, QVariantMap{{QStringLiteral("pixelSize"), clipNow().textStyle.pixelSize * 1.4}});
    QVERIFY2(QLineF(scaleNow(), QPointF(1.0, 1.0)).length() < 0.01,
             qPrintable(QStringLiteral("after the font: %1, %2").arg(scaleNow().x()).arg(scaleNow().y())));
    const TextBox box = textBoxOf(clipNow());
    state.beginPreviewDrag(QStringLiteral("Transform clip"));
    state.previewSetClipRect(track, clip, box.x, box.y, box.w * 0.4, box.h);
    state.commitPreviewDrag();
    QVERIFY2(QLineF(scaleNow(), QPointF(1.0, 1.0)).length() < 0.01,
             qPrintable(QStringLiteral("after the side: %1, %2").arg(scaleNow().x()).arg(scaleNow().y())));
#endif
}

void EditorStateTest::narrowingAWrappingTextGrowsItsBox()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    // 0.30 Academy: a side of the box dragged in wrapped the words onto three lines but kept one line's
    // height, so only the middle one showed. The box grows down to fit them, as in CapCut.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("RUTA DEL LAGO"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const TextBox first = textBoxOf(clipNow());
    QVERIFY(clipNow().textStyle.wordWrap);
    state.beginPreviewDrag(QStringLiteral("Transform clip"));
    state.previewSetClipRect(track, clip, first.x, first.y, first.w * 0.4, first.h);
    state.commitPreviewDrag();
    const TextBox narrow = textBoxOf(clipNow());
    QVERIFY(qAbs(narrow.w - first.w * 0.4) < 0.5);
    QVERIFY2(narrow.h > first.h * 1.5, qPrintable(QStringLiteral("height %1 from %2").arg(narrow.h).arg(first.h)));
    // A second drag, once the box no longer hugs, grows it too.
    state.beginPreviewDrag(QStringLiteral("Transform clip"));
    state.previewSetClipRect(track, clip, narrow.x, narrow.y, first.w * 0.3, narrow.h);
    state.commitPreviewDrag();
    QVERIFY(textBoxOf(clipNow()).h >= narrow.h);
#endif
}

void EditorStateTest::growingTheFontWidensABoxInsteadOfSplittingAWord()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    // 0.37 virals: the size slider on a title with a fixed box broke «MODA» into «MOD / A». As in CapCut, the
    // box widens about its centre to hold the word.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("MODA"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const auto clipNow = [&]() -> const drift::Clip & { return state.project()->tracks().at(track).clips.at(clip); };
    const TextBox first = textBoxOf(clipNow());
    // A box set by hand: it no longer hugs the words.
    state.beginPreviewDrag(QStringLiteral("Transform clip"));
    state.previewSetClipRect(track, clip, first.x, first.y, first.w * 1.2, first.h);
    state.commitPreviewDrag();
    QVERIFY(!clipNow().textAutoFit);
    const TextBox fixed = textBoxOf(clipNow());
    const double centre = fixed.x + fixed.w / 2.0;
    state.setTextStyle(track, clip, QVariantMap{{QStringLiteral("pixelSize"), clipNow().textStyle.pixelSize * 3}});
    const TextBox big = textBoxOf(clipNow());
    drift::TextStyle oneLine = clipNow().textStyle;
    oneLine.wordWrap = false;
    const QSizeF word = drift::text::naturalTextSize(QStringLiteral("MODA"), oneLine, 1.0e6);
    QVERIFY2(big.w >= word.width(), qPrintable(QStringLiteral("box %1 for a word of %2").arg(big.w).arg(word.width())));
    QVERIFY(qAbs(big.x + big.w / 2.0 - centre) < 0.5);
    // A smaller size leaves the box as it is.
    state.setTextStyle(track, clip, QVariantMap{{QStringLiteral("pixelSize"), clipNow().textStyle.pixelSize / 2}});
    QVERIFY(qAbs(textBoxOf(clipNow()).w - big.w) < 0.5);
#endif
}

void EditorStateTest::undoRedoClipAdd()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Undo me"), 0.0);
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.durationSeconds(), 0.0);
    QVERIFY(state.redoAvailable());
    state.redo();
    QVERIFY(state.durationSeconds() > 0.0);
}

// Library drop onto an existing track uses addClipFromAssetAt. Taking a Track&
// before the undo snapshot used to share the track list with `before`, so the
// append mutated both sides and Ctrl+Z left the clip in place.
namespace {

// Two 5 s clips of one video asset on the first track, at 1 s and 10 s, both selected.
void setUpTwoClipSelection(AssetLibrary &library, AppController &state)
{
    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/nonexistent/clip.mp4");
    asset.durationUs = drift::secondsToUs(5.0);
    state.project()->addAsset(asset);
    library.syncToProject();
    state.setSnapEnabled(false);
    state.addClipFromAssetAt(0, 0, 1.0);
    state.addClipFromAssetAt(0, 0, 10.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    state.setSelection({QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}},
                        QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 1}}});
}

} // namespace

void EditorStateTest::compositeFromSelectionUndoRedo()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);

    QVERIFY(state.canMakeCompositeFromSelection());
    state.makeCompositeFromSelection();

    const drift::Project &project = *state.project();
    QCOMPARE(project.tracks().at(0).clips.size(), 1);
    const drift::Clip composite = project.tracks().at(0).clips.at(0);
    QCOMPARE(composite.type, drift::ClipType::Composite);
    QCOMPARE(composite.timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(composite.timelineDuration, drift::secondsToUs(14.0));
    QCOMPARE(library.count(), 2);
    const QList<drift::Track> &inner = project.sequenceTracks(composite.sequenceId);
    QCOMPARE(inner.size(), 1);
    QCOMPARE(inner.at(0).clips.size(), 2);
    QCOMPARE(inner.at(0).clips.at(0).timelineStart, 0);
    QCOMPARE(inner.at(0).clips.at(1).timelineStart, drift::secondsToUs(9.0));
    // No nesting: a composite cannot go into another one.
    state.selectClip(0, 0);
    QVERIFY(!state.canMakeCompositeFromSelection());

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(library.count(), 1);
    QVERIFY(state.project()->sequenceIds().isEmpty());

    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).type, drift::ClipType::Composite);
    QCOMPARE(library.count(), 2);
}

// Ungroup puts the clips back where they played, as Photoshop's: no render, one undo step.
void EditorStateTest::ungroupPutsTheClipsBack()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    const QList<drift::Clip> original = state.project()->tracks().at(0).clips;
    state.makeCompositeFromSelection();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).type, drift::ClipType::Composite);

    QVERIFY(state.ungroupComposite(0, 0));
    QVERIFY(!state.exportInProgress());
    QList<drift::Clip> back;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            QVERIFY(clip.type != drift::ClipType::Composite);
            back.append(clip);
        }
    }
    QCOMPARE(back.size(), original.size());
    for (int i = 0; i < original.size(); ++i) {
        QCOMPARE(back.at(i).timelineStart, original.at(i).timelineStart);
        QCOMPARE(back.at(i).timelineDuration, original.at(i).timelineDuration);
        QCOMPARE(back.at(i).srcIn, original.at(i).srcIn);
        QCOMPARE(back.at(i).assetId, original.at(i).assetId);
    }

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).type, drift::ClipType::Composite);

    // A group moved on its own would lose that move, so it is left alone.
    state.project()->tracks()[0].clips[0].transformX.setKeyframe(0, 300.0);
    QVERIFY(!state.ungroupComposite(0, 0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).type, drift::ClipType::Composite);
}

// Premiere-style track picking: Shift for a range, Ctrl for one more; the picked tracks group
// into one composition or go away with their clips, each in one undo step.
void EditorStateTest::trackHeadersPickGroupAndDelete()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    state.project()->ensureTrackIds();
    const QString clipsId = state.project()->tracks().at(0).id;
    state.addTrack(QStringLiteral("video")); // goes on top
    const int trackCount = state.project()->tracks().size();
    const int clips = state.project()->trackIndexById(clipsId);
    QCOMPARE(clips, 1);

    state.selectTrackHeader(clips, false, false);
    QCOMPARE(state.selectedTrackIds(), QStringList{clipsId});
    QVERIFY(state.isTrackSelected(clips));
    QCOMPARE(state.selectedTracksClipCount(), 2);

    // Ctrl adds and takes off one track; Shift takes the whole run from the last click.
    state.selectTrackHeader(0, false, true);
    QCOMPARE(state.selectedTrackIds().size(), 2);
    state.selectTrackHeader(0, false, true);
    QCOMPARE(state.selectedTrackIds(), QStringList{clipsId});
    state.selectTrackHeader(0, false, false);
    state.selectTrackHeader(trackCount - 1, true, false);
    QCOMPARE(state.selectedTrackIds().size(), trackCount);

    // Picking a clip drops the picked tracks.
    state.selectClip(clips, 0);
    QVERIFY(state.selectedTrackIds().isEmpty());

    state.selectTrackHeader(clips, false, false);
    QVERIFY(state.groupSelectedTracks());
    const int grouped = state.project()->trackIndexById(clipsId);
    QVERIFY(grouped >= 0);
    QCOMPARE(state.project()->tracks().at(grouped).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(grouped).clips.at(0).type, drift::ClipType::Composite);
    state.undo();
    QCOMPARE(state.project()->tracks().at(state.project()->trackIndexById(clipsId)).clips.size(), 2);

    state.selectTrackHeader(state.project()->trackIndexById(clipsId), false, false);
    QVERIFY(state.removeSelectedTracks());
    QCOMPARE(state.project()->tracks().size(), trackCount - 1);
    QVERIFY(state.project()->trackIndexById(clipsId) < 0);
    QVERIFY(state.selectedTrackIds().isEmpty());
    state.undo();
    QCOMPARE(state.project()->tracks().size(), trackCount);
    QCOMPARE(state.project()->tracks().at(state.project()->trackIndexById(clipsId)).clips.size(), 2);
}

// A scene template package goes in as one composition: the empty project takes its 9:16 shape, the
// photo slot shows a stand-in, and filling it cuts the photo to the slot's box (cover), keeps the
// slot's timing, drops the stand-in from the bin, and undoes in one step.
void EditorStateTest::sceneTemplateInsertsAndFillsSlots()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const QString packageDir = QDir(root.path()).filePath(QStringLiteral("demo"));
    QVERIFY(QDir().mkpath(packageDir));

    drift::Project content;
    content.setResolution(1080, 1920);
    content.tracks().clear();
    drift::Clip slot;
    slot.id = QStringLiteral("slot-a");
    slot.type = drift::ClipType::Image;
    slot.placeholderId = QStringLiteral("p1");
    slot.placeholderLabel = QStringLiteral("Foto 1");
    slot.timelineStart = drift::secondsToUs(0.5);
    slot.timelineDuration = drift::secondsToUs(2.0);
    slot.transformX.setKeyframe(0, 140.0);
    slot.transformY.setKeyframe(0, 360.0);
    slot.transformW.setKeyframe(0, 800.0); // a 800x1000 box: 4:5
    slot.transformH.setKeyframe(0, 1000.0);
    drift::Clip title;
    title.id = QStringLiteral("title-a");
    title.type = drift::ClipType::Text;
    title.placeholderId = QStringLiteral("t1");
    title.placeholderLabel = QStringLiteral("Title");
    title.textContent = QStringLiteral("Hola");
    title.timelineDuration = drift::secondsToUs(3.0);
    content.tracks().append(drift::Track{.type = drift::TrackType::Text, .clips = {title}});
    content.tracks().append(drift::Track{.type = drift::TrackType::Video, .clips = {slot}});
    content.ensureTrackIds();
    {
        QFile project(QDir(packageDir).filePath(QStringLiteral("project.json")));
        QVERIFY(project.open(QIODevice::WriteOnly));
        project.write(QJsonDocument(content.toJson(false)).toJson());
        QFile manifest(QDir(packageDir).filePath(QStringLiteral("template.json")));
        QVERIFY(manifest.open(QIODevice::WriteOnly));
        manifest.write(QJsonDocument(QJsonObject{
                                         {QStringLiteral("id"), QStringLiteral("demo")},
                                         {QStringLiteral("displayName"), QStringLiteral("Demo")},
                                         {QStringLiteral("category"), QStringLiteral("reels")},
                                         {QStringLiteral("width"), 1080},
                                         {QStringLiteral("height"), 1920},
                                         {QStringLiteral("durationSec"), 3.0},
                                         {QStringLiteral("slots"), 1},
                                         {QStringLiteral("texts"), 1},
                                     })
                           .toJson());
    }
    reloadSceneTemplateCatalog({root.path()});
    QVERIFY(sceneTemplateForId(QStringLiteral("demo")));

    AssetLibrary library;
    AppController state(&library);
    QCOMPARE(state.sceneTemplates().size(), 1);
    const QString compositeId = state.insertSceneTemplate(QStringLiteral("demo"));
    QVERIFY(!compositeId.isEmpty());
    QCOMPARE(state.project()->width(), 1080);
    QCOMPARE(state.project()->height(), 1920);

    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const QString sequenceId = state.project()->asset(assetId)->sequenceId;
    const auto clipIn = [&](const QString &clipId) -> const drift::Clip * {
        for (const drift::Track &track : state.project()->sequenceTracks(sequenceId)) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.id == clipId)
                    return &clip;
            }
        }
        return nullptr;
    };

    const QVariantMap info = state.sceneTemplateInfo(assetId);
    QCOMPARE(info.value(QStringLiteral("emptySlots")).toInt(), 1);
    const QVariantList slotList = info.value(QStringLiteral("slots")).toList();
    const QVariantList texts = info.value(QStringLiteral("texts")).toList();
    QCOMPARE(slotList.size(), 1);
    QCOMPARE(texts.size(), 1);
    QCOMPARE(texts.first().toMap().value(QStringLiteral("text")).toString(), QStringLiteral("Hola"));
    const QString slotClipId = slotList.first().toMap().value(QStringLiteral("clipId")).toString();
    QVERIFY(clipIn(slotClipId));
    const QString standIn = clipIn(slotClipId)->assetId;
    QVERIFY(state.project()->asset(standIn));
    QCOMPARE(clipIn(slotClipId)->timelineDuration, drift::secondsToUs(2.0));

    // A 16:9 photo into the 4:5 slot keeps the middle of its width.
    const QString photoPath = QDir(root.path()).filePath(QStringLiteral("wide.png"));
    QImage wide(1600, 900, QImage::Format_RGB32);
    wide.fill(Qt::red);
    QVERIFY(wide.save(photoPath));
    drift::MediaAsset photo;
    photo.kind = drift::MediaKind::Image;
    photo.name = QStringLiteral("wide.png");
    photo.path = photoPath;
    photo.width = 1600;
    photo.height = 900;
    const QString photoId = state.project()->addAsset(photo);
    library.syncToProject();

    QVERIFY(state.fillTemplateSlot(slotClipId, photoId));
    const drift::Clip *filled = clipIn(slotClipId);
    QVERIFY(filled);
    QCOMPARE(filled->assetId, photoId);
    QVERIFY(!filled->placeholderEmpty);
    QCOMPARE(filled->timelineDuration, drift::secondsToUs(2.0));
    QVERIFY(qAbs(filled->sourceFrame.width() - (0.8 / (16.0 / 9.0))) < 1e-6);
    QVERIFY(qAbs(filled->sourceFrame.x() - (1.0 - filled->sourceFrame.width()) / 2.0) < 1e-6);
    QVERIFY(!state.project()->asset(standIn));
    QCOMPARE(state.sceneTemplateInfo(assetId).value(QStringLiteral("emptySlots")).toInt(), 0);

    state.undo();
    QCOMPARE(state.sceneTemplateInfo(assetId).value(QStringLiteral("emptySlots")).toInt(), 1);
    QVERIFY(state.project()->asset(standIn));

    const QString titleClipId = texts.first().toMap().value(QStringLiteral("clipId")).toString();
    QVERIFY(!clipIn(titleClipId)->textStyle.shrinkToFit);
    // A box far wider than its text (the drawn effects' texts span the frame): the edit narrows it to the design
    // text's width, kept centred, so a long text shrinks instead of spilling out of the design (window QA).
    {
        auto *wide = const_cast<drift::Clip *>(clipIn(titleClipId));
        wide->transformX.setKeyframe(0, 0.0);
        wide->transformW.setKeyframe(0, 1800.0);
        wide->textStyle.pixelSize = 60.0;
        // An AE reveal: the words rise into a window, a mask linked to the text in the box's own 0..1 space.
        auto &tracks = const_cast<QList<drift::Track> &>(state.project()->sequenceTracks(sequenceId));
        drift::Clip reveal;
        reveal.id = QStringLiteral("reveal-mask");
        reveal.type = drift::ClipType::Adjustment;
        reveal.adjustmentKind = drift::AdjustmentKind::Mask;
        reveal.linkedClipId = titleClipId;
        reveal.timelineDuration = drift::secondsToUs(2.0);
        reveal.mask.shape = drift::MaskShape::Rectangle;
        reveal.mask.x = 0.5;
        reveal.mask.w = 0.5;
        reveal.mask.keyframes[QStringLiteral("w")].setKeyframe(0, 0.5);
        tracks.first().clips.append(reveal);
    }
    drift::TextStyle oneLine = clipIn(titleClipId)->textStyle;
    oneLine.wordWrap = false;
    const bool measurable = drift::text::naturalTextSize(QStringLiteral("Hola"), oneLine, 1800.0).isValid();
    QVERIFY(state.setTemplateText(titleClipId, QStringLiteral("Feliz dia")));
    if (measurable) {
        const double w = clipIn(titleClipId)->transformW.evaluateAt(0);
        const double x = clipIn(titleClipId)->transformX.evaluateAt(0);
        QVERIFY(w < 900.0);
        QVERIFY(qAbs(x + w / 2.0 - 900.0) < 1.0);
        // The reveal window keeps its place on the design (it shrank with the box and cut a longer text, 0.32.4).
        const drift::Clip *mask = clipIn(QStringLiteral("reveal-mask"));
        QVERIFY(mask);
        QVERIFY(qAbs(x + mask->mask.x * w - 900.0) < 1.0);
        QVERIFY(qAbs(mask->mask.w * w - 900.0) < 1.0);
        QVERIFY(qAbs(mask->mask.keyframes.value(QStringLiteral("w")).evaluateAt(0) * w - 900.0) < 1.0);
    }
    QCOMPARE(clipIn(titleClipId)->textContent, QStringLiteral("Feliz dia"));
    // An edited text shrinks into the template's box instead of spilling over the design (0.32.3).
    QVERIFY(clipIn(titleClipId)->textStyle.shrinkToFit);
    QVERIFY(!clipIn(titleClipId)->textAutoFit);
    // A short name typed on the way to a long one leaves the box as the first edit measured it (0.32.6).
    const double settled = clipIn(titleClipId)->transformW.evaluateAt(0);
    QVERIFY(state.setTemplateText(titleClipId, QStringLiteral("Yo")));
    QCOMPARE(clipIn(titleClipId)->transformW.evaluateAt(0), settled);
    // A styled word is still a whole word in the new text, and letters that come in one by one take as long as before.
    {
        auto *title = const_cast<drift::Clip *>(clipIn(titleClipId));
        title->textContent = QStringLiteral("Bevan Peterson");
        drift::TextRun bold;
        bold.start = 6;
        bold.end = 14;
        title->textStyle.runs = {bold};
        title->textStyle.animation.in.presetId = QStringLiteral("fade");
        title->textStyle.animation.in.params.insert(QStringLiteral("stagger"), drift::VectorSlotValue::fromScalar(0.1));
    }
    const QString longName = QStringLiteral("Jose Antonio Fernandez Garcia");
    QVERIFY(state.setTemplateText(titleClipId, longName));
    QCOMPARE(clipIn(titleClipId)->textStyle.runs.size(), 1);
    QCOMPARE(clipIn(titleClipId)->textStyle.runs.first().start, 13);
    QCOMPARE(clipIn(titleClipId)->textStyle.runs.first().end, int(longName.size()));
    const double stagger = clipIn(titleClipId)->textStyle.animation.in.params.value(QStringLiteral("stagger")).scalar;
    QVERIFY(qAbs(stagger - 0.1 * 13.0 / double(longName.size() - 1)) < 1e-6);
    // On a plate, a longer name stays on it (the template's first edit of that text).
    {
        auto *title = const_cast<drift::Clip *>(clipIn(titleClipId));
        title->textContent = QStringLiteral("Emily");
        title->textStyle.runs.clear();
        title->textStyle.shrinkToFit = false;
        title->textStyle.wordWrap = false;
        title->textStyle.pixelSize = 60.0;
        title->textStyle.align = drift::TextAlign::Left;
        title->textStyle.valign = drift::TextVAlign::Middle;
        title->transformX = {};
        title->transformY = {};
        title->transformW = {};
        title->transformH = {};
        title->transformX.setKeyframe(0, 120.0);
        title->transformY.setKeyframe(0, 100.0);
        title->transformW.setKeyframe(0, 900.0);
        title->transformH.setKeyframe(0, 90.0);
        auto &tracks = const_cast<QList<drift::Track> &>(state.project()->sequenceTracks(sequenceId));
        for (drift::Track &track : tracks)
            track.clips.removeIf([](const drift::Clip &c) { return c.id == QLatin1String("reveal-mask"); });
        drift::Clip plate;
        plate.id = QStringLiteral("plate");
        plate.type = drift::ClipType::Shape;
        plate.timelineStart = clipIn(titleClipId)->timelineStart;
        plate.timelineDuration = clipIn(titleClipId)->timelineDuration;
        plate.transformX.setKeyframe(0, 100.0);
        plate.transformY.setKeyframe(0, 100.0);
        plate.transformW.setKeyframe(0, 500.0);
        plate.transformH.setKeyframe(0, 90.0);
        tracks.last().clips.append(plate);
    }
    QVERIFY(state.setTemplateText(titleClipId, longName));
    if (measurable) {
        const double w = clipIn(titleClipId)->transformW.evaluateAt(0);
        QVERIFY2(w > 440.0 && w < 480.0, qPrintable(QString::number(w)));
        QCOMPARE(clipIn(titleClipId)->transformX.evaluateAt(0), 120.0);
    }
    // Its size: the letters and the box together, held by the side the text starts from.
    {
        const drift::Clip was = *clipIn(titleClipId);
        QVERIFY(state.setTemplateTextSize(titleClipId, was.textStyle.pixelSize * 1.5));
        const drift::Clip *now = clipIn(titleClipId);
        QVERIFY(qAbs(now->textStyle.pixelSize - was.textStyle.pixelSize * 1.5) < 0.01);
        const double w0 = was.transformW.evaluateAt(0);
        const double w1 = now->transformW.evaluateAt(0);
        QVERIFY(qAbs(w1 - w0 * 1.5) < 0.01);
        const double part = was.textStyle.align == drift::TextAlign::Right ? 1.0
                            : was.textStyle.align == drift::TextAlign::Center ? 0.5 : 0.0;
        QVERIFY(qAbs((now->transformX.evaluateAt(0) + part * w1) - (was.transformX.evaluateAt(0) + part * w0)) < 0.01);
        QVERIFY(!state.setTemplateTextSize(titleClipId, now->textStyle.pixelSize));
    }
}

// Change template: the pictures go into the new template's slots in order, the text the user
// changed lands on the text that is for the same thing (the title), the old composition leaves
// Media, and one undo brings it all back. The text form changes several texts in one step.
void EditorStateTest::sceneTemplateSwapKeepsTheFill()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const auto writePackage = [&](const QString &id, int slotCount, const QList<QPair<QString, int>> &texts) {
        const QString dir = QDir(root.path()).filePath(id);
        QVERIFY(QDir().mkpath(dir));
        drift::Project content;
        content.setResolution(1080, 1920);
        content.tracks().clear();
        drift::Track photos{.type = drift::TrackType::Video};
        for (int i = 0; i < slotCount; ++i) {
            drift::Clip slot;
            slot.id = QStringLiteral("s%1").arg(i);
            slot.type = drift::ClipType::Image;
            slot.placeholderId = QStringLiteral("p%1").arg(i);
            slot.timelineStart = drift::secondsToUs(1.0 * i);
            slot.timelineDuration = drift::secondsToUs(1.0);
            slot.srcOut = slot.timelineDuration;
            photos.clips.append(slot);
        }
        drift::Track words{.type = drift::TrackType::Text};
        for (int i = 0; i < texts.size(); ++i) {
            drift::Clip text;
            text.id = QStringLiteral("t%1").arg(i);
            text.type = drift::ClipType::Text;
            text.placeholderId = QStringLiteral("t%1").arg(i);
            text.textContent = texts.at(i).first;
            text.textStyle.pixelSize = texts.at(i).second;
            text.timelineStart = drift::secondsToUs(0.1 * i);
            text.timelineDuration = drift::secondsToUs(1.0 * slotCount);
            words.clips.append(text);
        }
        content.tracks() = {words, photos};
        content.ensureTrackIds();
        QFile project(QDir(dir).filePath(QStringLiteral("project.json")));
        QVERIFY(project.open(QIODevice::WriteOnly));
        project.write(QJsonDocument(content.toJson(false)).toJson());
        QFile manifest(QDir(dir).filePath(QStringLiteral("template.json")));
        QVERIFY(manifest.open(QIODevice::WriteOnly));
        manifest.write(QJsonDocument(QJsonObject{{QStringLiteral("id"), id},
                                                 {QStringLiteral("displayName"), id},
                                                 {QStringLiteral("category"), QStringLiteral("reels")},
                                                 {QStringLiteral("width"), 1080},
                                                 {QStringLiteral("height"), 1920},
                                                 {QStringLiteral("durationSec"), 1.0 * slotCount},
                                                 {QStringLiteral("slots"), slotCount},
                                                 {QStringLiteral("texts"), int(texts.size())}})
                           .toJson());
    };
    writePackage(QStringLiteral("two"), 2, {{QStringLiteral("Hola"), 90}});
    writePackage(QStringLiteral("three"), 3,
                 {{QStringLiteral("+51 999 888 777"), 40}, {QStringLiteral("Verano"), 120}});
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("two")).isEmpty());
    const QString oldAsset = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!oldAsset.isEmpty());

    QStringList photoIds;
    for (int i = 0; i < 2; ++i) {
        const QString path = QDir(root.path()).filePath(QStringLiteral("photo%1.png").arg(i));
        QImage image(600, 1000, QImage::Format_RGB32);
        image.fill(i == 0 ? Qt::red : Qt::blue);
        QVERIFY(image.save(path));
        drift::MediaAsset photo;
        photo.kind = drift::MediaKind::Image;
        photo.name = QFileInfo(path).fileName();
        photo.path = path;
        photo.width = 600;
        photo.height = 1000;
        photoIds.append(state.project()->addAsset(photo));
    }
    library.syncToProject();
    QVariantMap info = state.sceneTemplateInfo(oldAsset);
    const QVariantList oldSlots = info.value(QStringLiteral("slots")).toList();
    QCOMPARE(oldSlots.size(), 2);
    QVERIFY(state.fillTemplateSlot(oldSlots.at(0).toMap().value(QStringLiteral("clipId")).toString(), photoIds.at(0)));
    QVERIFY(state.fillTemplateSlot(oldSlots.at(1).toMap().value(QStringLiteral("clipId")).toString(), photoIds.at(1)));
    const QVariantList oldTexts = info.value(QStringLiteral("texts")).toList();
    QCOMPARE(oldTexts.first().toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("title"));
    QCOMPARE(state.setTemplateTexts({{oldTexts.first().toMap().value(QStringLiteral("clipId")).toString(),
                                      QStringLiteral("Mi viaje")}}),
             1);
    QVERIFY(state.sceneTemplateInfo(oldAsset).value(QStringLiteral("texts")).toList().first().toMap()
                .value(QStringLiteral("edited")).toBool());

    // The suggestions for a swap leave the current template out.
    const QVariantList swapChoices =
        state.suggestSceneTemplatesForSwap(oldAsset).value(QStringLiteral("installed")).toList();
    QCOMPARE(swapChoices.size(), 1);
    QCOMPARE(swapChoices.first().toMap().value(QStringLiteral("id")).toString(), QStringLiteral("three"));

    const QString newClip = state.swapSceneTemplate(oldAsset, QStringLiteral("three"));
    QVERIFY(!newClip.isEmpty());
    QVERIFY(!state.project()->asset(oldAsset));
    const QString newAsset = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!newAsset.isEmpty());
    info = state.sceneTemplateInfo(newAsset);
    const QVariantList slotList = info.value(QStringLiteral("slots")).toList();
    QCOMPARE(slotList.size(), 3);
    QCOMPARE(slotList.at(0).toMap().value(QStringLiteral("assetId")).toString(), photoIds.at(0));
    QCOMPARE(slotList.at(1).toMap().value(QStringLiteral("assetId")).toString(), photoIds.at(1));
    QVERIFY(slotList.at(2).toMap().value(QStringLiteral("empty")).toBool());
    // The phone keeps its sample; the title takes "Mi viaje" and shrinks into its box like any edited text.
    const QString newSequence = state.project()->asset(newAsset)->sequenceId;
    const auto shrinks = [&](const QString &clipId) {
        for (const drift::Track &track : state.project()->sequenceTracks(newSequence)) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.id == clipId)
                    return clip.textStyle.shrinkToFit;
            }
        }
        return false;
    };
    for (const QVariant &value : info.value(QStringLiteral("texts")).toList()) {
        const QVariantMap text = value.toMap();
        const QString clipId = text.value(QStringLiteral("clipId")).toString();
        if (text.value(QStringLiteral("kind")).toString() == QLatin1String("phone")) {
            QCOMPARE(text.value(QStringLiteral("text")).toString(), QStringLiteral("+51 999 888 777"));
            QVERIFY(!shrinks(clipId));
        } else {
            QCOMPARE(text.value(QStringLiteral("text")).toString(), QStringLiteral("Mi viaje"));
            QVERIFY(shrinks(clipId));
        }
    }
    // Only the one template on the main timeline.
    int composites = 0;
    for (const drift::Track &track : state.project()->tracks())
        composites += int(track.clips.size());
    QCOMPARE(composites, 1);

    state.undo();
    QVERIFY(state.project()->asset(oldAsset));
    QVERIFY(!state.project()->asset(newAsset));
    QCOMPARE(state.sceneTemplateInfo(oldAsset).value(QStringLiteral("emptySlots")).toInt(), 0);
}

void EditorStateTest::sceneTemplateLayoutScalesAndCovers()
{
    drift::Clip box;
    box.type = drift::ClipType::Image;
    box.transformX.setKeyframe(0, 120.0);
    box.transformY.setKeyframe(0, 210.0);
    box.transformW.setKeyframe(0, 540.0);
    box.transformH.setKeyframe(0, 960.0);
    drift::Clip text;
    text.type = drift::ClipType::Text;
    text.textStyle.pixelSize = 81;
    QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Video, .clips = {box, text}}};

    // 1080x1920 into 720x1280: two thirds, nothing to centre.
    drift::scaleTemplateLayout(tracks, 1080, 1920, 720, 1280);
    QVERIFY(qFuzzyCompare(tracks.at(0).clips.at(0).transformX.evaluateAt(0), 80.0));
    QVERIFY(qFuzzyCompare(tracks.at(0).clips.at(0).transformW.evaluateAt(0), 360.0));
    QCOMPARE(qRound(tracks.at(0).clips.at(1).textStyle.pixelSize), 54);
    // An unset box was the whole canvas: it becomes the whole scaled canvas.
    QVERIFY(qFuzzyCompare(tracks.at(0).clips.at(1).transformW.evaluateAt(0), 720.0));

    // Into 16:9 the template is fitted by height and centred.
    QList<drift::Track> wide{drift::Track{.type = drift::TrackType::Video, .clips = {box}}};
    drift::scaleTemplateLayout(wide, 1080, 1920, 1920, 1080);
    const double s = 1080.0 / 1920.0;
    QVERIFY(qFuzzyCompare(wide.at(0).clips.at(0).transformX.evaluateAt(0), 120.0 * s + (1920 - 1080 * s) / 2.0));

    // A shape's stroke (and its keyed width) and wiggle grow with the art (0.32: brush strokes stayed full width in
    // a Short while the drawing shrank).
    drift::Clip brush;
    brush.type = drift::ClipType::Shape;
    brush.shapeStyle.kind = drift::ShapeKind::Custom;
    brush.shapeStyle.customPath = QStringLiteral("M 0 50 L 100 50");
    brush.shapeStyle.layers.clear();
    brush.shapeStyle.setStroke(60.0, Qt::white);
    brush.shapeStyle.wiggleSize = 10.0;
    const QString strokeId = brush.shapeStyle.layers.last().id;
    drift::KeyframeTrack<double> widthKeys;
    widthKeys.setKeyframe(0, 30.0);
    brush.shapeStyle.keyframes.insert(QStringLiteral("layer.%1.width").arg(strokeId), widthKeys);
    QList<drift::Track> drawn{drift::Track{.type = drift::TrackType::Video, .clips = {brush}}};
    drift::scaleTemplateLayout(drawn, 1080, 1920, 540, 960);
    const drift::ShapeStyle &halved = drawn.at(0).clips.at(0).shapeStyle;
    QVERIFY(qFuzzyCompare(halved.layers.last().width, 30.0));
    QVERIFY(qFuzzyCompare(halved.wiggleSize, 5.0));
    QVERIFY(qFuzzyCompare(halved.keyframes.value(QStringLiteral("layer.%1.width").arg(strokeId)).evaluateAt(0), 15.0));

    // Cover: a square picture in a tall slot keeps its middle, full height.
    QCOMPARE(drift::coverSourceFrame(QSizeF(1000, 1000), QSizeF(500, 1000)), QRectF(0.25, 0, 0.5, 1));

    // A 16:9 lower third in a Short (0.30, Jorge: it came out tiny in the middle): fitted by what it draws, a bar
    // 1040 px wide becomes 92 % of the 1080 px width, centred, its bottom at 74 % of the height.
    drift::Clip bar;
    bar.type = drift::ClipType::Shape;
    bar.transformX.setKeyframe(0, 306.0);
    bar.transformY.setKeyframe(0, 700.0);
    bar.transformW.setKeyframe(0, 1040.0);
    bar.transformH.setKeyframe(0, 248.0);
    QList<drift::Track> third{drift::Track{.type = drift::TrackType::Video, .clips = {bar}}};
    drift::fitLowerThirdLayout(third, 1920, 1080, 1080, 1920);
    const drift::Clip &fitted = third.at(0).clips.at(0);
    QVERIFY(qAbs(fitted.transformW.evaluateAt(0) - 1080 * 0.92) < 0.5);
    QVERIFY(qAbs(fitted.transformX.evaluateAt(0) - 1080 * 0.04) < 0.5);
    QVERIFY(qAbs(fitted.transformY.evaluateAt(0) + fitted.transformH.evaluateAt(0) - 1920 * 0.74) < 0.5);

    // Any other kit overlay keeps its size against the short side and its corner: a 300×120 button at the
    // bottom right of a 16:9 frame stays 300×120, at the right edge of a Short's free part (92 % across, 80 %
    // down). A shade over the whole canvas goes on covering the whole Short.
    drift::Clip button;
    button.type = drift::ClipType::Shape;
    button.transformX.setKeyframe(0, 1560.0);
    button.transformY.setKeyframe(0, 900.0);
    button.transformW.setKeyframe(0, 300.0);
    button.transformH.setKeyframe(0, 120.0);
    drift::Clip shade;
    shade.type = drift::ClipType::Shape;
    QList<drift::Track> corner{drift::Track{.type = drift::TrackType::Video, .clips = {shade, button}}};
    drift::fitOverlayLayout(corner, 1920, 1080, 1080, 1920, drift::OverlayFit::Keep);
    const drift::Clip &kept = corner.at(0).clips.at(1);
    QVERIFY(qAbs(kept.transformW.evaluateAt(0) - 300.0) < 0.5);
    QVERIFY(qAbs(kept.transformX.evaluateAt(0) + 300.0 - 1080 * 0.96) < 0.5);
    QVERIFY(qAbs(kept.transformY.evaluateAt(0) + 120.0 - 1920 * 0.80) < 0.5);
    const drift::Clip &covering = corner.at(0).clips.at(0);
    QVERIFY(qAbs(covering.transformW.evaluateAt(0) - 1080.0) < 0.5);
    QVERIFY(qAbs(covering.transformH.evaluateAt(0) - 1920.0) < 0.5);

    // A title slide in a Short (2026-11-08, Jorge: every title has to work in a Short): a band marked "backdrop"
    // (a transition sweeping across, wider than the frame) is stretched with the frame instead of shrinking the
    // design; a giant word behind marked "backdrop" keeps its size and follows its centre; the title is fitted.
    drift::Clip sweep;
    sweep.type = drift::ClipType::Shape;
    sweep.layoutRole = QStringLiteral("backdrop");
    sweep.transformX.setKeyframe(0, -2000.0);
    sweep.transformY.setKeyframe(0, 400.0);
    sweep.transformW.setKeyframe(0, 6000.0);
    sweep.transformH.setKeyframe(0, 280.0);
    drift::Clip ghost;
    ghost.type = drift::ClipType::Text;
    ghost.layoutRole = QStringLiteral("backdrop");
    ghost.textStyle.pixelSize = 900;
    ghost.transformX.setKeyframe(0, -1000.0);
    ghost.transformY.setKeyframe(0, 40.0);
    ghost.transformW.setKeyframe(0, 4000.0);
    ghost.transformH.setKeyframe(0, 1000.0);
    drift::Clip title;
    title.type = drift::ClipType::Text;
    title.textStyle.pixelSize = 200;
    title.transformX.setKeyframe(0, 360.0);
    title.transformY.setKeyframe(0, 440.0);
    title.transformW.setKeyframe(0, 1200.0);
    title.transformH.setKeyframe(0, 200.0);
    QList<drift::Track> slide{drift::Track{.type = drift::TrackType::Video, .clips = {sweep, ghost, title}}};
    drift::fitOverlayLayout(slide, 1920, 1080, 1080, 1920, drift::OverlayFit::Keep);
    const drift::Clip &band = slide.at(0).clips.at(0);
    QVERIFY(qAbs(band.transformW.evaluateAt(0) - 6000.0 * 1080 / 1920) < 0.5);
    QVERIFY(qAbs(band.transformH.evaluateAt(0) - 280.0 * 1920 / 1080) < 0.5);
    const drift::Clip &behind = slide.at(0).clips.at(1);
    QVERIFY(qAbs(behind.transformW.evaluateAt(0) - 4000.0) < 0.5);
    QCOMPARE(qRound(behind.textStyle.pixelSize), 900);
    // Its centre (x 1000) goes where the frame takes it (1000 x 1080 / 1920); the box keeps its 4000 px.
    QVERIFY(qAbs(behind.transformX.evaluateAt(0) + 2000.0 - 1000.0 * 1080 / 1920) < 0.5);
    const drift::Clip &fittedTitle = slide.at(0).clips.at(2);
    // The title alone is the art: 1200 px across becomes the free width of the Short (92 %).
    QVERIFY(qAbs(fittedTitle.transformW.evaluateAt(0) - 1080 * 0.92) < 0.5);

    // A template that is all background (2026-11-09, the spiral of the YouTube pack came apart in a Short): its
    // "cover" pieces grow together, evenly about the middle, until the drawing covers the Short; a 200 px dash
    // at the centre stays a dash 200 × 1920/1080 px long, still at the centre.
    drift::Clip wall;
    wall.type = drift::ClipType::Shape;
    wall.layoutRole = QStringLiteral("cover");
    drift::Clip dash;
    dash.type = drift::ClipType::Shape;
    dash.layoutRole = QStringLiteral("cover");
    dash.transformX.setKeyframe(0, 860.0);
    dash.transformY.setKeyframe(0, 530.0);
    dash.transformW.setKeyframe(0, 200.0);
    dash.transformH.setKeyframe(0, 20.0);
    QList<drift::Track> pattern{drift::Track{.type = drift::TrackType::Video, .clips = {wall, dash}}};
    drift::fitOverlayLayout(pattern, 1920, 1080, 1080, 1920, drift::OverlayFit::Keep);
    const double grow = 1920.0 / 1080.0;
    const drift::Clip &grown = pattern.at(0).clips.at(1);
    QVERIFY(qAbs(grown.transformW.evaluateAt(0) - 200.0 * grow) < 0.5);
    QVERIFY(qAbs(grown.transformH.evaluateAt(0) - 20.0 * grow) < 0.5);
    QVERIFY(qAbs(grown.transformX.evaluateAt(0) + grown.transformW.evaluateAt(0) / 2.0 - 540.0) < 0.5);
    QVERIFY(qAbs(grown.transformY.evaluateAt(0) + grown.transformH.evaluateAt(0) / 2.0 - 960.0) < 0.5);
    QVERIFY(qAbs(pattern.at(0).clips.at(0).transformH.evaluateAt(0) - 1920.0) < 0.5);
}

// The glass lower thirds (0.32): a blur adjustment layer over everything below, limited by a freeform mask that
// follows the glass, has to land on the glass when a 16:9 template is fitted into a Short: its points (and their
// keys), centre, size and feather move with the art, measured on the new canvas.
void EditorStateTest::sceneTemplateLayoutMovesLooseAdjustmentMasks()
{
    const QRectF glass(100.0, 800.0, 600.0, 200.0);
    drift::Clip panel;
    panel.type = drift::ClipType::Shape;
    panel.transformX.setKeyframe(0, glass.x());
    panel.transformY.setKeyframe(0, glass.y());
    panel.transformW.setKeyframe(0, glass.width());
    panel.transformH.setKeyframe(0, glass.height());
    const auto norm = [](QPointF p) { return QPointF(p.x() / 1920.0, p.y() / 1080.0); };
    drift::Clip blur;
    blur.type = drift::ClipType::Adjustment;
    blur.adjustmentKind = drift::AdjustmentKind::VideoEffects;
    blur.mask.shape = drift::MaskShape::Freeform;
    blur.mask.points = {norm(glass.topLeft()), norm(glass.topRight()), norm(glass.bottomRight()), norm(glass.bottomLeft())};
    blur.mask.pathKeys.insert(0, blur.mask.points);
    blur.mask.pathKeys.insert(500000, {norm(glass.center()), norm(glass.topRight()), norm(glass.bottomRight())});
    blur.mask.x = norm(glass.center()).x();
    blur.mask.y = norm(glass.center()).y();
    blur.mask.w = glass.width() / 1920.0;
    blur.mask.h = glass.height() / 1080.0;
    blur.mask.feather = 10.0;
    blur.mask.keyframes[QStringLiteral("x")].setKeyframe(0, blur.mask.x);
    QList<drift::Track> tracks{
        drift::Track{.type = drift::TrackType::Adjustment, .clips = {blur}},
        drift::Track{.type = drift::TrackType::Shape, .clips = {panel}},
    };
    drift::fitLowerThirdLayout(tracks, 1920, 1080, 1080, 1920);

    const drift::Clip &fitted = tracks.at(1).clips.at(0);
    const QRectF moved(fitted.transformX.evaluateAt(0), fitted.transformY.evaluateAt(0),
                       fitted.transformW.evaluateAt(0), fitted.transformH.evaluateAt(0));
    const double scale = moved.width() / glass.width();
    QVERIFY(scale > 1.0);
    const auto onCanvas = [](QPointF p) { return QPointF(p.x() * 1080.0, p.y() * 1920.0); };
    const auto near = [](QPointF a, QPointF b) { return qAbs(a.x() - b.x()) < 0.5 && qAbs(a.y() - b.y()) < 0.5; };
    const drift::Mask &m = tracks.at(0).clips.at(0).mask;
    QVERIFY(near(onCanvas(m.points.at(0)), moved.topLeft()));
    QVERIFY(near(onCanvas(m.points.at(2)), moved.bottomRight()));
    QVERIFY(near(onCanvas(m.pathKeys.value(0).at(1)), moved.topRight()));
    QVERIFY(near(onCanvas(m.pathKeys.value(500000).at(0)), moved.center()));
    QVERIFY(near(onCanvas(QPointF(m.x, m.y)), moved.center()));
    QVERIFY(qAbs(m.w * 1080.0 - moved.width()) < 0.5);
    QVERIFY(qAbs(m.h * 1920.0 - moved.height()) < 0.5);
    QVERIFY(qAbs(m.keyframes.value(QStringLiteral("x")).evaluateAt(0) * 1080.0 - moved.center().x()) < 0.5);
    QVERIFY(qAbs(m.feather - 10.0 * scale) < 1e-6);
}

// A template of one's own: inside a composition a photo becomes a slot and a text an editable text;
// saved, the composition becomes a package under AppData/scene-templates with the other media
// copied in and the slot left empty; another project inserts it with that one slot; it can be deleted.
// A liquid / VFX transition template (category "transition", cutSec 0.8) dropped on a cut as a transition kind
// "scene:<id>" (0.32.2): no Drift transition, the template goes right above the cut's track (under a title above it,
// 0.32.3) with its cutSec on the cut (5 s), in one undo
// step; Templates' insert with the first clip selected puts it on the same cut.
void EditorStateTest::sceneTemplateTransitionGoesOnTheCut()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const QString packageDir = QDir(root.path()).filePath(QStringLiteral("liq"));
    QVERIFY(QDir().mkpath(packageDir));
    {
        drift::Project content;
        content.setResolution(1920, 1080);
        content.tracks().clear();
        drift::Clip wipe;
        wipe.id = QStringLiteral("wipe");
        wipe.type = drift::ClipType::Text;
        wipe.textContent = QStringLiteral("~");
        wipe.timelineDuration = drift::secondsToUs(2.0);
        content.tracks().append(drift::Track{.type = drift::TrackType::Text, .clips = {wipe}});
        content.ensureTrackIds();
        QFile project(QDir(packageDir).filePath(QStringLiteral("project.json")));
        QVERIFY(project.open(QIODevice::WriteOnly));
        project.write(QJsonDocument(content.toJson(false)).toJson());
        QFile manifest(QDir(packageDir).filePath(QStringLiteral("template.json")));
        QVERIFY(manifest.open(QIODevice::WriteOnly));
        manifest.write(QJsonDocument(QJsonObject{
                                         {QStringLiteral("id"), QStringLiteral("liq")},
                                         {QStringLiteral("displayName"), QStringLiteral("Liquid")},
                                         {QStringLiteral("category"), QStringLiteral("transition")},
                                         {QStringLiteral("width"), 1920},
                                         {QStringLiteral("height"), 1080},
                                         {QStringLiteral("durationSec"), 2.0},
                                         {QStringLiteral("cutSec"), 0.8},
                                         {QStringLiteral("tags"), QJsonArray{QStringLiteral("vfx:transiciones")}},
                                     })
                           .toJson());
    }
    reloadSceneTemplateCatalog({root.path()});
    const SceneTemplateEntry *entry = sceneTemplateForId(QStringLiteral("liq"));
    QVERIFY(entry);
    QVERIFY(sceneTemplateIsTransition(*entry));
    QCOMPARE(sceneTemplateCutUs(*entry), drift::secondsToUs(0.8));

    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(1920, 1080);
    drift::Track footage{.type = drift::TrackType::Video};
    for (int i = 0; i < 2; ++i) {
        drift::Clip clip;
        clip.id = QStringLiteral("shot%1").arg(i);
        clip.type = drift::ClipType::Image;
        clip.timelineStart = drift::secondsToUs(5.0 * i);
        clip.timelineDuration = drift::secondsToUs(5.0);
        clip.srcOut = clip.timelineDuration;
        footage.clips.append(clip);
    }
    state.project()->tracks().append(footage);
    // A title over the whole video, right above the footage: the transition goes under it (0.32.3).
    drift::Clip caption;
    caption.id = QStringLiteral("caption");
    caption.type = drift::ClipType::Text;
    caption.textContent = QStringLiteral("Title");
    caption.timelineDuration = drift::secondsToUs(10.0);
    state.project()->tracks().insert(state.project()->tracks().size() - 1,
                                     drift::Track{.type = drift::TrackType::Text, .clips = {caption}});
    state.project()->ensureTrackIds();
    const QString footageId = state.project()->tracks().last().id;
    const QString captionTrackId = state.project()->tracks().at(state.project()->tracks().size() - 2).id;
    const int trackCount = int(state.project()->tracks().size());

    const auto checkPlaced = [&](const QString &compositeId) {
        QVERIFY(!compositeId.isEmpty());
        const int cutTrack = state.project()->trackIndexById(footageId);
        QVERIFY(cutTrack >= 0);
        QVERIFY(state.project()->tracks().at(cutTrack).transitions.isEmpty());
        int placedTrack = -1;
        drift::TimeUs placedStart = -1;
        for (int t = 0; t < state.project()->tracks().size(); ++t) {
            for (const drift::Clip &clip : state.project()->tracks().at(t).clips) {
                if (clip.id == compositeId) {
                    placedTrack = t;
                    placedStart = clip.timelineStart;
                }
            }
        }
        QVERIFY(placedTrack >= 0);
        // Right above the footage, so it covers both clips, and under the title above them.
        QCOMPARE(placedTrack, cutTrack - 1);
        QVERIFY(state.project()->trackIndexById(captionTrackId) < placedTrack);
        QCOMPARE(placedStart, drift::secondsToUs(5.0 - 0.8));
        QCOMPARE(state.selectedTrack(), placedTrack);
    };

    state.setPlayheadSeconds(0.0);
    state.addTransition(state.project()->trackIndexById(footageId), 0, QStringLiteral("scene:liq"), 0.5);
    QVERIFY(state.selectedTrack() >= 0 && state.selectedClip() >= 0);
    checkPlaced(state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id);

    state.undo();
    QCOMPARE(int(state.project()->tracks().size()), trackCount);

    // Templates › insert with the first clip selected: the same cut, not the playhead.
    state.selectClip(state.project()->trackIndexById(footageId), 0);
    checkPlaced(state.insertSceneTemplate(QStringLiteral("liq")));
}

// Stock VFX in a Short (0.32.3): each is one shape clip as big as its 1920×1080 canvas. A transition grows until it
// covers the frame; a lower third with an artBox sits on the lower part; another VFX keeps its size against the short
// side; the same shape is fitted as before; and «Use» puts a transition on the nearest cut, however far.
void EditorStateTest::sceneTemplateVfxFitsAShort()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const auto writePackage = [&](const QString &id, const QString &category, const QStringList &tags,
                                  const QJsonArray &artBox, const QRectF &titleBox = QRectF(150, 820, 400, 100)) {
        const QString dir = QDir(root.path()).filePath(id);
        QVERIFY(QDir().mkpath(dir));
        drift::Project content;
        content.setResolution(1920, 1080);
        content.tracks().clear();
        drift::Clip drawing;
        drawing.id = QStringLiteral("drawing");
        drawing.type = drift::ClipType::Shape;
        drawing.timelineDuration = drift::secondsToUs(2.0);
        drawing.transformX.setKeyframe(0, 0.0);
        drawing.transformY.setKeyframe(0, 0.0);
        drawing.transformW.setKeyframe(0, 1920.0);
        drawing.transformH.setKeyframe(0, 1080.0);
        drift::Clip title;
        title.id = QStringLiteral("title");
        title.type = drift::ClipType::Text;
        title.textContent = QStringLiteral("Hola");
        title.timelineDuration = drift::secondsToUs(2.0);
        title.transformX.setKeyframe(0, titleBox.x());
        title.transformY.setKeyframe(0, titleBox.y());
        title.transformW.setKeyframe(0, titleBox.width());
        title.transformH.setKeyframe(0, titleBox.height());
        content.tracks().append(drift::Track{.type = drift::TrackType::Text, .clips = {title}});
        content.tracks().append(drift::Track{.type = drift::TrackType::Video, .clips = {drawing}});
        content.ensureTrackIds();
        QFile project(QDir(dir).filePath(QStringLiteral("project.json")));
        QVERIFY(project.open(QIODevice::WriteOnly));
        project.write(QJsonDocument(content.toJson(false)).toJson());
        QJsonArray tagList;
        for (const QString &tag : tags)
            tagList.append(tag);
        QJsonObject manifest{
            {QStringLiteral("id"), id},
            {QStringLiteral("displayName"), id},
            {QStringLiteral("category"), category},
            {QStringLiteral("width"), 1920},
            {QStringLiteral("height"), 1080},
            {QStringLiteral("durationSec"), 2.0},
            {QStringLiteral("cutSec"), 0.8},
            {QStringLiteral("tags"), tagList},
        };
        if (!artBox.isEmpty())
            manifest.insert(QStringLiteral("artBox"), artBox);
        QFile file(QDir(dir).filePath(QStringLiteral("template.json")));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(manifest).toJson());
    };
    writePackage(QStringLiteral("fx-wipe"), QStringLiteral("transition"), {QStringLiteral("vfx")}, {});
    writePackage(QStringLiteral("fx-tercio"), QStringLiteral("lowerthird"),
                 {QStringLiteral("vfx"), QStringLiteral("tercio")}, QJsonArray{100, 800, 800, 200});
    writePackage(QStringLiteral("fx-smoke"), QStringLiteral("vfx"), {QStringLiteral("vfx")},
                 QJsonArray{760, 340, 400, 400});
    writePackage(QStringLiteral("fx-blast"), QStringLiteral("vfx"), {QStringLiteral("vfx")},
                 QJsonArray{0, 0, 1920, 1080});
    writePackage(QStringLiteral("fx-titled-wipe"), QStringLiteral("transition"), {QStringLiteral("vfx")}, {},
                 QRectF(160, 440, 1600, 200));
    reloadSceneTemplateCatalog({root.path()});
    const SceneTemplateEntry *tercio = sceneTemplateForId(QStringLiteral("fx-tercio"));
    QVERIFY(tercio);
    QCOMPARE(tercio->artBox, QRectF(100, 800, 800, 200));
    QVERIFY(sceneTemplateForId(QStringLiteral("fx-wipe")));
    QVERIFY(sceneTemplateForId(QStringLiteral("fx-wipe"))->artBox.isEmpty());

    struct Placed
    {
        QRectF drawing;
        QRectF title;
        drift::TimeUs start = -1;
    };
    // Into a w×h project that already holds footage (so it keeps its shape): the drawing's and the title's boxes.
    const auto place = [&](const QString &id, int w, int h, int shots, double playhead) {
        Placed placed;
        AssetLibrary library;
        AppController state(&library);
        state.project()->setResolution(w, h);
        drift::Track footage{.type = drift::TrackType::Video};
        for (int i = 0; i < shots; ++i) {
            drift::Clip clip;
            clip.id = QStringLiteral("shot%1").arg(i);
            clip.type = drift::ClipType::Image;
            clip.timelineStart = drift::secondsToUs(4.0 * i);
            clip.timelineDuration = drift::secondsToUs(4.0);
            clip.srcOut = clip.timelineDuration;
            footage.clips.append(clip);
        }
        state.project()->tracks().append(footage);
        state.project()->ensureTrackIds();
        state.setPlayheadSeconds(playhead);
        const QString compositeId = state.insertSceneTemplate(id);
        if (compositeId.isEmpty())
            return placed;
        QString sequenceId;
        for (const drift::Track &track : state.project()->tracks()) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.id == compositeId) {
                    sequenceId = clip.sequenceId;
                    placed.start = clip.timelineStart;
                }
            }
        }
        const auto box = [](const drift::Clip &clip) {
            return QRectF(clip.transformX.evaluateAt(0), clip.transformY.evaluateAt(0), clip.transformW.evaluateAt(0),
                          clip.transformH.evaluateAt(0));
        };
        for (const drift::Track &track : state.project()->sequenceTracks(sequenceId)) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.type == drift::ClipType::Shape)
                    placed.drawing = box(clip);
                else if (clip.type == drift::ClipType::Text)
                    placed.title = box(clip);
            }
        }
        return placed;
    };
    const auto about = [](double a, double b) { return qAbs(a - b) < 1.0; };

    // (a) A transition covers the whole Short, centred.
    {
        const Placed p = place(QStringLiteral("fx-wipe"), 1080, 1920, 1, 0.0);
        QVERIFY(!p.drawing.isNull());
        QVERIFY(p.drawing.width() >= 1080.0 - 0.5 && p.drawing.height() >= 1920.0 - 0.5);
        QVERIFY(about(p.drawing.center().x(), 540.0));
        QVERIFY(about(p.drawing.center().y(), 960.0));
    }
    // (b) A lower third: its art (the artBox inside the big shape) on the lower part, inside the width; the title
    // moves with it.
    {
        const Placed p = place(QStringLiteral("fx-tercio"), 1080, 1920, 1, 0.0);
        QVERIFY(!p.drawing.isNull());
        const double s = p.drawing.width() / 1920.0;
        QVERIFY(about(p.drawing.height(), 1080.0 * s));
        const QRectF art(p.drawing.x() + 100.0 * s, p.drawing.y() + 800.0 * s, 800.0 * s, 200.0 * s);
        QVERIFY2(about(art.bottom(), 0.74 * 1920.0), qPrintable(QString::number(art.bottom())));
        QVERIFY(art.left() >= -0.5 && art.right() <= 1080.5);
        QVERIFY(art.width() > 1080.0 * 0.8);
        QVERIFY(about(p.title.x(), p.drawing.x() + 150.0 * s));
        QVERIFY(about(p.title.y(), p.drawing.y() + 820.0 * s));
        QVERIFY(about(p.title.width(), 400.0 * s));
    }
    // (c) Another VFX: the same size against the short side (1080 → 1080: unscaled), still in the middle.
    {
        const Placed p = place(QStringLiteral("fx-smoke"), 1080, 1920, 1, 0.0);
        QVERIFY(!p.drawing.isNull());
        QVERIFY(about(p.drawing.width(), 1920.0));
        const QRectF art(p.drawing.x() + 760.0, p.drawing.y() + 340.0, 400.0, 400.0);
        QVERIFY(about(art.center().x(), 540.0));
        QVERIFY(about(art.center().y(), 960.0));
    }
    // (d) The same shape: fitted whole, as before.
    {
        const Placed p = place(QStringLiteral("fx-tercio"), 1280, 720, 1, 0.0);
        QCOMPARE(p.drawing, QRectF(0, 0, 1280, 720));
        const Placed wipe = place(QStringLiteral("fx-wipe"), 1280, 720, 1, 0.0);
        QCOMPARE(wipe.drawing, QRectF(0, 0, 1280, 720));
    }
    // (f) A VFX outside the transition category whose artBox is its whole canvas (an explosion wipe): it covers the
    // Short like a transition.
    {
        const Placed p = place(QStringLiteral("fx-blast"), 1080, 1920, 1, 0.0);
        QVERIFY(!p.drawing.isNull());
        QVERIFY(p.drawing.width() >= 1080.0 - 0.5 && p.drawing.height() >= 1920.0 - 0.5);
        QVERIFY(about(p.drawing.center().x(), 540.0));
        QVERIFY(about(p.drawing.center().y(), 960.0));
    }
    // (g) A transition's centred title 1600 px wide: the wipe covers, the title is not cut, stays centred.
    {
        const Placed p = place(QStringLiteral("fx-titled-wipe"), 1080, 1920, 1, 0.0);
        QVERIFY(p.drawing.height() >= 1920.0 - 0.5);
        QVERIFY(!p.title.isNull());
        QVERIFY2(p.title.left() >= -0.5 && p.title.right() <= 1080.5,
                 qPrintable(QStringLiteral("%1..%2").arg(p.title.left()).arg(p.title.right())));
        QVERIFY(about(p.title.center().x(), 540.0));
        QVERIFY(about(p.title.center().y(), 960.0));
    }
    // (e) «Use» a transition with the playhead at 0 and the cut at 4 s: its fullest moment on the cut. With no cut at
    // all: at the playhead.
    {
        const Placed p = place(QStringLiteral("fx-wipe"), 1920, 1080, 2, 0.0);
        QCOMPARE(p.start, drift::secondsToUs(4.0 - 0.8));
        const Placed alone = place(QStringLiteral("fx-wipe"), 1920, 1080, 1, 1.0);
        QCOMPARE(alone.start, drift::secondsToUs(1.0));
    }
}

namespace {

// A scene template package in `root`: project.json with `tracks` on a 1920×1080 canvas and its template.json.
bool writeTestSceneTemplate(const QString &root, const QString &id, const QString &category,
                            const QList<drift::Track> &tracks, double durationSec, QJsonObject manifest = {})
{
    const QString dir = QDir(root).filePath(id);
    if (!QDir().mkpath(dir))
        return false;
    drift::Project content;
    content.setResolution(1920, 1080);
    content.tracks().clear();
    for (const drift::Track &track : tracks)
        content.tracks().append(track);
    content.ensureTrackIds();
    QFile project(QDir(dir).filePath(QStringLiteral("project.json")));
    if (!project.open(QIODevice::WriteOnly))
        return false;
    project.write(QJsonDocument(content.toJson(false)).toJson());
    manifest.insert(QStringLiteral("id"), id);
    manifest.insert(QStringLiteral("displayName"), id);
    manifest.insert(QStringLiteral("category"), category);
    manifest.insert(QStringLiteral("width"), 1920);
    manifest.insert(QStringLiteral("height"), 1080);
    manifest.insert(QStringLiteral("durationSec"), durationSec);
    QFile file(QDir(dir).filePath(QStringLiteral("template.json")));
    if (!file.open(QIODevice::WriteOnly))
        return false;
    file.write(QJsonDocument(manifest).toJson());
    return true;
}

} // namespace

// Template › Colours (0.32.3): the first pick changes the colour, also when the project's timelines are shared with a
// copy (an undo step, a save in the background): the writable lookup used to compare addresses across a detach and
// find nothing, so the first pick did nothing.
void EditorStateTest::sceneTemplateColourChangesFirstTime()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip bar;
    bar.id = QStringLiteral("bar");
    bar.type = drift::ClipType::Shape;
    bar.shapeStyle.setSolidFill(QColor(230, 20, 20));
    bar.timelineDuration = drift::secondsToUs(2.0);
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("red"), QStringLiteral("lowerthird"),
                                   {drift::Track{.type = drift::TrackType::Shape, .clips = {bar}}}, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("red")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const auto hasColour = [&](const QString &hex) {
        for (const QVariant &value : state.templateColours(assetId)) {
            if (value.toMap().value(QStringLiteral("hex")).toString() == hex)
                return true;
        }
        return false;
    };
    QVERIFY(hasColour(QStringLiteral("#e61414")));
    QVERIFY(state.replaceTemplateColour(assetId, QStringLiteral("#e61414"), QStringLiteral("#00c800")));
    QVERIFY(hasColour(QStringLiteral("#00c800")));
    QVERIFY(!hasColour(QStringLiteral("#e61414")));

    // With the timelines shared by a copy of the project.
    const drift::Project shared = *state.project();
    QVERIFY(state.replaceTemplateColour(assetId, QStringLiteral("#00c800"), QStringLiteral("#1428e6")));
    QVERIFY(hasColour(QStringLiteral("#1428e6")));
    // The copy keeps what it had.
    const drift::MediaAsset *copied = shared.asset(assetId);
    QVERIFY(copied);
    const QList<drift::TemplateColour> kept = drift::templateColours({&shared.sequenceTracks(copied->sequenceId)});
    QVERIFY(!kept.isEmpty());
    QCOMPARE(kept.first().color.rgb(), QColor(0, 200, 0).rgb());
    state.undo();
    QVERIFY(hasColour(QStringLiteral("#00c800")));
}

// Change template on a title with no photo slots (0.32.3, window QA): the choices are templates like it (same category,
// no photo ones), the message says nothing about 0 photos, and the new one keeps the old one's start, its trimmed
// length (2 s, not the new template's 6 s), its flip and its position keys.
// 0.32.3 (Jorge): a title drawn one text clip per letter (in two layers, a letter and its shadow) is one field in the
// form, written as a word; a new word is laid out along the old letters, each in both layers, and undo brings it back.
void EditorStateTest::sceneTemplateLetterTitleIsOneField()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QList<drift::Track> tracks;
    const QString word = QStringLiteral("HOLA");
    for (int layer = 0; layer < 2; ++layer) {
        for (int i = 0; i < word.size(); ++i) {
            drift::Clip letter;
            letter.id = QStringLiteral("l%1-%2").arg(layer).arg(i);
            letter.type = drift::ClipType::Text;
            letter.textContent = word.mid(i, 1);
            letter.placeholderId = QStringLiteral("t%1").arg(layer * 10 + i + 1);
            letter.placeholderLabel = letter.textContent;
            letter.textStyle.pixelSize = 100.0;
            letter.textStyle.keyframes[QStringLiteral("pixelSize")].setKeyframe(0, 100.0);
            letter.timelineDuration = drift::secondsToUs(3.0);
            letter.srcOut = letter.timelineDuration;
            const double cx = 800.0 + i * 70.0 + layer * 4.0;
            letter.transformX.setKeyframe(0, cx - 50.0);
            letter.transformY.setKeyframe(0, 490.0 + layer * 4.0);
            letter.transformW.setKeyframe(0, 100.0);
            letter.transformH.setKeyframe(0, 100.0);
            letter.opacity.setKeyframe(0, 0.0);
            letter.opacity.setKeyframe(drift::secondsToUs(0.2 + i * 0.1), 1.0);
            tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {letter}});
        }
    }
    // A lone digit (a counter) is not a title.
    drift::Clip digit;
    digit.id = QStringLiteral("d");
    digit.type = drift::ClipType::Text;
    digit.textContent = QStringLiteral("5");
    digit.placeholderId = QStringLiteral("t40");
    digit.textStyle.pixelSize = 40.0;
    digit.timelineDuration = drift::secondsToUs(3.0);
    digit.srcOut = digit.timelineDuration;
    tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {digit}});
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("letras"), QStringLiteral("intro"), tracks, 3.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("letras")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const auto letterFields = [&] {
        QVariantList out;
        for (const QVariant &v : state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList())
            if (v.toMap().value(QStringLiteral("letters")).toBool())
                out.append(v);
        return out;
    };
    QVariantList fields = letterFields();
    QCOMPARE(fields.size(), 1);
    QCOMPARE(fields.first().toMap().value(QStringLiteral("text")).toString(), word);
    // ...but a text of one character on its own is still a field of its own (a word «A», a counter's digit): only
    // the letters of a lettered title are folded into it (0.37 reels: «NO VAS A CREER» left an «A» nobody could edit).
    bool digitListed = false;
    int letterLike = 0;
    for (const QVariant &v : state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList()) {
        const QVariantMap m = v.toMap();
        digitListed = digitListed || m.value(QStringLiteral("text")).toString() == QStringLiteral("5");
        letterLike += !m.value(QStringLiteral("letters")).toBool() && m.value(QStringLiteral("text")).toString().size() == 1;
    }
    QVERIFY(digitListed);
    QCOMPARE(letterLike, 1);
    const QString key = fields.first().toMap().value(QStringLiteral("clipId")).toString();
    QVERIFY(key.startsWith(QLatin1String("letters:")));

    QCOMPARE(state.setTemplateTexts(QVariantMap{{key, QStringLiteral("ADIOS")}}), 1);
    fields = letterFields();
    QCOMPARE(fields.size(), 1);
    QCOMPARE(fields.first().toMap().value(QStringLiteral("text")).toString(), QStringLiteral("ADIOS"));
    const QString sequenceId = state.project()->asset(assetId)->sequenceId;
    int letters = 0;
    bool revealKept = true;
    for (const drift::Track &track : state.project()->sequenceTracks(sequenceId)) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Text && clip.textContent.size() == 1 && clip.textContent != QStringLiteral("5")) {
                ++letters;
                revealKept = revealKept && clip.opacity.keyframes().size() == 2;
            }
        }
    }
    QCOMPARE(letters, 10); // five letters, two layers each
    QVERIFY(revealKept);

    // A long title typed over the short one (fx-y92 window QA): the letters do not pile up in the short word's
    // room, an animated size shrinks with the plain one, and the line stays inside the frame.
    const QString longKey = letterFields().first().toMap().value(QStringLiteral("clipId")).toString();
    QCOMPARE(state.setTemplateTexts(QVariantMap{{longKey, QStringLiteral("SONRISA BONITA PARA TODOS SIEMPRE")}}), 1);
    QMap<int, const drift::Clip *> front; // layer 0, by letter
    for (const drift::Track &track : state.project()->sequenceTracks(sequenceId))
        for (const drift::Clip &clip : track.clips) {
            const int num = clip.placeholderId.mid(1).toInt();
            if (clip.type == drift::ClipType::Text && clip.textContent.size() == 1 && num >= 1000 && num % 8 == 0)
                front.insert((num % 1000) / 8, &clip);
        }
    QCOMPARE(front.size(), 29);
    double prev = -1.0;
    for (const drift::Clip *clip : std::as_const(front)) {
        const double cx = clip->transformX.keyframes().first().value + clip->transformW.keyframes().first().value / 2.0;
        QVERIFY2(cx > 0.0 && cx < 1920.0, qPrintable(QString::number(cx)));
        if (prev >= 0.0)
            QVERIFY2(cx - prev > 0.25 * clip->textStyle.pixelSize, qPrintable(QStringLiteral("%1 %2").arg(prev).arg(cx)));
        prev = cx;
        const auto sized = clip->textStyle.keyframes.value(QStringLiteral("pixelSize"));
        QVERIFY(!sized.isEmpty());
        QVERIFY(qAbs(sized.keyframes().first().value - clip->textStyle.pixelSize) < 0.01);
    }
    state.undo();

    // 0.36 (viral reels by MCP): writing what it already says is not a failure, the size grows the word as one
    // (every letter and the gaps between them), and a two-word title reads back with its space.
    QVERIFY(state.setTemplateText(letterFields().first().toMap().value(QStringLiteral("clipId")).toString(),
                                  QStringLiteral("ADIOS")));
    const auto frontLetters = [&] {
        QList<const drift::Clip *> out;
        for (const drift::Track &track : state.project()->sequenceTracks(sequenceId))
            for (const drift::Clip &clip : track.clips) {
                const int num = clip.placeholderId.mid(1).toInt();
                if (clip.type == drift::ClipType::Text && clip.textContent.size() == 1 && num >= 1000 && num % 8 == 0)
                    out.append(&clip);
            }
        std::sort(out.begin(), out.end(), [](const drift::Clip *a, const drift::Clip *b) {
            return a->transformX.keyframes().first().value < b->transformX.keyframes().first().value;
        });
        return out;
    };
    const auto centreX = [](const drift::Clip *clip) {
        return clip->transformX.keyframes().first().value + clip->transformW.keyframes().first().value / 2.0;
    };
    QList<const drift::Clip *> before = frontLetters();
    QCOMPARE(before.size(), 5);
    const double oldPx = before.first()->textStyle.pixelSize;
    const double oldSpan = centreX(before.last()) - centreX(before.first());
    const QString adiosKey = letterFields().first().toMap().value(QStringLiteral("clipId")).toString();
    QVERIFY(state.setTemplateTextSize(adiosKey, oldPx * 1.5));
    QList<const drift::Clip *> after = frontLetters();
    QCOMPARE(after.size(), 5);
    QVERIFY(qAbs(after.first()->textStyle.pixelSize - oldPx * 1.5) < 0.5);
    QVERIFY2(qAbs((centreX(after.last()) - centreX(after.first())) - oldSpan * 1.5) < 2.0,
             qPrintable(QString::number(centreX(after.last()) - centreX(after.first()))));
    QCOMPARE(letterFields().size(), 1);
    state.undo();
    QCOMPARE(state.setTemplateTexts(QVariantMap{{adiosKey, QStringLiteral("QUITA EL")}}), 1);
    QCOMPARE(letterFields().first().toMap().value(QStringLiteral("text")).toString(), QStringLiteral("QUITA EL"));
    state.undo();

    state.undo();
    fields = letterFields();
    QCOMPARE(fields.size(), 1);
    QCOMPARE(fields.first().toMap().value(QStringLiteral("text")).toString(), word);
}

// 0.32.3 (Jorge: «que cada usuario lo vea en su idioma»): template.json "sampleTexts" gives each sample text in every
// language; placed in a Spanish UI, a plain text and a title drawn letter by letter come in Spanish.
// 0.37.1 (horizontal tutorials, fx-y34-e04): «SMOOOOTH» over «ANIMATION», both drawn letter by letter. Writing
// «ANIMATION» in the first joined it to the second as if they were layers of one title: the form lost a field and the
// next edit, meant for the second, wrote «CURVES» in both.
void EditorStateTest::sceneTemplateLetterTitlesWithTheSameWordStayTwo()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QList<drift::Track> tracks;
    const QStringList words{QStringLiteral("SUAVE"), QStringLiteral("CURVA")};
    int number = 0;
    for (int w = 0; w < words.size(); ++w) {
        for (int i = 0; i < words.at(w).size(); ++i) {
            drift::Clip letter;
            letter.id = QStringLiteral("w%1-%2").arg(w).arg(i);
            letter.type = drift::ClipType::Text;
            letter.textContent = words.at(w).mid(i, 1);
            letter.placeholderId = QStringLiteral("t%1").arg(++number);
            letter.placeholderLabel = letter.textContent;
            letter.textStyle.pixelSize = 100.0;
            letter.timelineDuration = drift::secondsToUs(3.0);
            letter.srcOut = letter.timelineDuration;
            letter.transformX.setKeyframe(0, 750.0 + i * 70.0);
            letter.transformY.setKeyframe(0, 400.0 + w * 160.0);
            letter.transformW.setKeyframe(0, 100.0);
            letter.transformH.setKeyframe(0, 100.0);
            tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {letter}});
        }
    }
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("dos-titulos"), QStringLiteral("intro"), tracks, 3.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("dos-titulos")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const auto letterFields = [&] {
        QStringList keys, texts;
        for (const QVariant &v : state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList()) {
            const QVariantMap m = v.toMap();
            if (m.value(QStringLiteral("letters")).toBool()) {
                keys.append(m.value(QStringLiteral("clipId")).toString());
                texts.append(m.value(QStringLiteral("text")).toString());
            }
        }
        return std::pair{keys, texts};
    };
    auto [keys, texts] = letterFields();
    QCOMPARE(texts.size(), 2);
    const QString suave = keys.at(texts.indexOf(QStringLiteral("SUAVE")));
    const QString curva = keys.at(texts.indexOf(QStringLiteral("CURVA")));
    QCOMPARE(state.setTemplateTexts(QVariantMap{{suave, QStringLiteral("CURVA")}}), 1);
    std::tie(keys, texts) = letterFields();
    QCOMPARE(texts, (QStringList{QStringLiteral("CURVA"), QStringLiteral("CURVA")}));
    QVERIFY(keys.contains(curva)); // the untouched title keeps its field
    QCOMPARE(state.setTemplateTexts(QVariantMap{{curva, QStringLiteral("ANIMADA")}}), 1);
    std::tie(keys, texts) = letterFields();
    texts.sort();
    QCOMPARE(texts, (QStringList{QStringLiteral("ANIMADA"), QStringLiteral("CURVA")}));
}

void EditorStateTest::sceneTemplateTextsComeInTheUiLanguage()
{
    QStandardPaths::setTestModeEnabled(true);
    const QLocale previous;
    QLocale::setDefault(QLocale(QStringLiteral("es_CO")));
    const auto restore = qScopeGuard([previous] {
        QLocale::setDefault(previous);
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QList<drift::Track> tracks;
    drift::Clip hello;
    hello.id = QStringLiteral("h");
    hello.type = drift::ClipType::Text;
    hello.textContent = QStringLiteral("HELLO");
    hello.placeholderId = QStringLiteral("t1");
    hello.textStyle.pixelSize = 80.0;
    hello.timelineDuration = drift::secondsToUs(3.0);
    hello.srcOut = hello.timelineDuration;
    tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {hello}});
    // Its echo behind it, not editable (0.32.5): it follows the title.
    drift::Clip echo = hello;
    echo.id = QStringLiteral("e");
    echo.placeholderId.clear();
    tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {echo}});
    const QString word = QStringLiteral("LIQUID");
    for (int i = 0; i < word.size(); ++i) {
        drift::Clip letter;
        letter.id = QStringLiteral("l%1").arg(i);
        letter.type = drift::ClipType::Text;
        letter.textContent = word.mid(i, 1);
        letter.placeholderId = QStringLiteral("t%1").arg(10 + i);
        letter.textStyle.pixelSize = 100.0;
        letter.timelineDuration = drift::secondsToUs(3.0);
        letter.srcOut = letter.timelineDuration;
        letter.transformX.setKeyframe(0, 700.0 + i * 70.0);
        letter.transformY.setKeyframe(0, 600.0);
        letter.transformW.setKeyframe(0, 100.0);
        letter.transformH.setKeyframe(0, 100.0);
        tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {letter}});
    }
    const QJsonObject texts{
        {QStringLiteral("HELLO"), QJsonObject{{QStringLiteral("es"), QStringLiteral("HOLA")},
                                              {QStringLiteral("pt"), QStringLiteral("OLÁ")}}},
        {QStringLiteral("LIQUID"), QJsonObject{{QStringLiteral("es"), QStringLiteral("LÍQUIDO")}}},
    };
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("idiomas"), QStringLiteral("intro"), tracks, 3.0,
                                   QJsonObject{{QStringLiteral("sampleTexts"), texts}}));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("idiomas")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const auto saying = [&state, &assetId](const QString &text) {
        int n = 0;
        for (const drift::Track &track : state.project()->sequenceTracks(state.project()->asset(assetId)->sequenceId)) {
            for (const drift::Clip &clip : track.clips)
                n += clip.textContent == text ? 1 : 0;
        }
        return n;
    };
    QCOMPARE(saying(QStringLiteral("HOLA")), 2);
    bool plain = false;
    QString helloId;
    QString title;
    for (const QVariant &v : state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList()) {
        const QVariantMap m = v.toMap();
        if (m.value(QStringLiteral("letters")).toBool())
            title = m.value(QStringLiteral("text")).toString();
        else if (m.value(QStringLiteral("text")).toString() == QStringLiteral("HOLA"))
            plain = !m.value(QStringLiteral("edited")).toBool(); // the translation is the template's own text
        if (m.value(QStringLiteral("text")).toString() == QStringLiteral("HOLA"))
            helloId = m.value(QStringLiteral("clipId")).toString();
    }
    QVERIFY(plain);
    QVERIFY(state.setTemplateText(helloId, QStringLiteral("BUENAS")));
    QCOMPARE(saying(QStringLiteral("BUENAS")), 2);
    QCOMPARE(title, QStringLiteral("LÍQUIDO"));
}

// 0.32.9 (window QA, ad-v-evento): typing into a field the text of another field on its spot hid it from the panel, as
// if it were that field's copy. Only fields the template made alike are copies.
void EditorStateTest::templateFieldWithAnotherFieldsTextStaysListed()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    QList<drift::Track> tracks;
    const QStringList words{QStringLiteral("Compra tu entrada"), QStringLiteral("Concierto")};
    for (int i = 0; i < words.size(); ++i) {
        drift::Clip text;
        text.id = QStringLiteral("x%1").arg(i);
        text.type = drift::ClipType::Text;
        text.textContent = words.at(i);
        text.placeholderId = QStringLiteral("t%1").arg(i + 1);
        text.textStyle.pixelSize = 80.0;
        text.timelineDuration = drift::secondsToUs(3.0);
        text.srcOut = text.timelineDuration;
        text.transformX.setKeyframe(0, 100.0);
        text.transformY.setKeyframe(0, 400.0 + i * 60.0); // overlapping boxes
        text.transformW.setKeyframe(0, 900.0);
        text.transformH.setKeyframe(0, 200.0);
        tracks.append(drift::Track{.type = drift::TrackType::Text, .clips = {text}});
    }
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("campos"), QStringLiteral("ad"), tracks, 3.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("campos")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    QVariantList texts = state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList();
    QCOMPARE(texts.size(), 2);
    for (const QVariant &v : texts)
        QVERIFY(state.setTemplateText(v.toMap().value(QStringLiteral("clipId")).toString(), QStringLiteral("Lo mismo")));
    texts = state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList();
    QCOMPARE(texts.size(), 2);
}

// 0.32.9 window QA (r-unboxing): a long title went to two lines and its box grew down under the photo slot below it.
// Beside a slot it stays in its own box; with nothing under it, it still grows.
void EditorStateTest::templateTitleDoesNotGrowUnderASlot()
{
#ifndef DRIFT_WITH_SKIA
    QSKIP("measuring text needs DRIFT_WITH_SKIA");
#else
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const auto write = [&](const QString &id, bool withSlot) {
        drift::Clip title;
        title.id = QStringLiteral("title");
        title.type = drift::ClipType::Text;
        title.textContent = QStringLiteral("UNBOXING");
        title.placeholderId = QStringLiteral("t1");
        title.textStyle.pixelSize = 110.0;
        title.textStyle.wordWrap = false;
        title.timelineDuration = drift::secondsToUs(3.0);
        title.srcOut = title.timelineDuration;
        title.transformX.setKeyframe(0, 60.0);
        title.transformY.setKeyframe(0, 120.0);
        title.transformW.setKeyframe(0, 960.0);
        title.transformH.setKeyframe(0, 150.0);
        QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Text, .clips = {title}}};
        if (withSlot) {
            drift::Clip slot;
            slot.id = QStringLiteral("photo");
            slot.type = drift::ClipType::Image;
            slot.placeholderId = QStringLiteral("p1");
            slot.timelineDuration = title.timelineDuration;
            slot.srcOut = slot.timelineDuration;
            slot.transformX.setKeyframe(0, 80.0);
            slot.transformY.setKeyframe(0, 300.0);
            slot.transformW.setKeyframe(0, 920.0);
            slot.transformH.setKeyframe(0, 1200.0);
            tracks.append(drift::Track{.type = drift::TrackType::Video, .clips = {slot}});
        }
        return writeTestSceneTemplate(root.path(), id, QStringLiteral("product"), tracks, 3.0);
    };
    QVERIFY(write(QStringLiteral("con-foto"), true));
    QVERIFY(write(QStringLiteral("sin-foto"), false));
    reloadSceneTemplateCatalog({root.path()});

    const auto titleAfterEdit = [&](const QString &id) {
        AssetLibrary library;
        AppController state(&library);
        if (state.insertSceneTemplate(id).isEmpty())
            return QRectF();
        const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
        const QVariantList texts = state.sceneTemplateInfo(assetId).value(QStringLiteral("texts")).toList();
        if (texts.isEmpty())
            return QRectF();
        const QString clipId = texts.first().toMap().value(QStringLiteral("clipId")).toString();
        if (!state.setTemplateText(clipId, QStringLiteral("PRUEBA DE EDICION EN FLIP STUDIO")))
            return QRectF();
        QRectF box;
        for (const QString &seq : state.project()->sequenceIds())
            for (const drift::Track &track : state.project()->sequenceTracks(seq))
                for (const drift::Clip &clip : track.clips)
                    if (clip.id == clipId)
                        box = QRectF(clip.transformX.evaluateAt(0), clip.transformY.evaluateAt(0),
                                     clip.transformW.evaluateAt(0), clip.transformH.evaluateAt(0));
        return box;
    };
    const QRectF free = titleAfterEdit(QStringLiteral("sin-foto"));
    QVERIFY2(free.height() > 160.0, qPrintable(QStringLiteral("no slot: %1").arg(free.height())));
    const QRectF beside = titleAfterEdit(QStringLiteral("con-foto"));
    QVERIFY(!beside.isNull());
    QVERIFY2(beside.bottom() <= 300.5, qPrintable(QStringLiteral("with a slot: bottom %1").arg(beside.bottom())));
#endif
}

// 0.32.5 (Jorge: «al estirar una plantilla de fuego esta se repita una y otra vez»): pulled past its end, a template
// plays again from its start; pulled back, it is a plain clip again.
void EditorStateTest::sceneTemplateRepeatsWhenStretched()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip fire;
    fire.id = QStringLiteral("f");
    fire.type = drift::ClipType::Text;
    fire.textContent = QStringLiteral("fire");
    fire.timelineDuration = drift::secondsToUs(2.0);
    fire.srcOut = fire.timelineDuration;
    const QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Text, .clips = {fire}}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("fuego"), QStringLiteral("intro"), tracks, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("fuego")).isEmpty());
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const auto clip = [&state, t, c] { return state.project()->tracks().at(t).clips.at(c); };
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(2.0));
    QVERIFY(!clip().repeat);

    state.trimClipRight(t, c, 7.0);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(7.0));
    QVERIFY(clip().repeat);
    QCOMPARE(drift::nestedTimeUs(*state.project(), clip(), clip().timelineToSourceUs(drift::secondsToUs(4.5))),
             drift::secondsToUs(0.5));

    state.trimClipRight(t, c, 1.5);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(1.5));
    QVERIFY(!clip().repeat);

    state.setClipDuration(t, c, 5.0);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(5.0));
    QVERIFY(clip().repeat);
}

// 0.34 (Jorge: «ponerle un tiempo de duración antes del ease out»): a title that fades in, rests and fades out stays
// on screen at its rest for as long as asked, and its exit is still the last thing it does.
void EditorStateTest::sceneTemplateStaysBeforeItsExit()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip title;
    title.id = QStringLiteral("t");
    title.type = drift::ClipType::Text;
    title.textContent = QStringLiteral("title");
    title.timelineDuration = drift::secondsToUs(4.0);
    title.srcOut = title.timelineDuration;
    title.opacity.setKeyframe(0, 0.0);
    title.opacity.setKeyframe(drift::secondsToUs(0.5), 1.0);
    title.opacity.setKeyframe(drift::secondsToUs(3.0), 1.0);
    title.opacity.setKeyframe(drift::secondsToUs(4.0), 0.0);
    const QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Text, .clips = {title}}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("titulo"), QStringLiteral("intro"), tracks, 4.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("titulo")).isEmpty());
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const auto clip = [&state, t, c] { return state.project()->tracks().at(t).clips.at(c); };
    const auto inside = [&state, &clip](double seconds) {
        return drift::nestedTimeUs(*state.project(), clip(), clip().timelineToSourceUs(drift::secondsToUs(seconds)));
    };
    QCOMPARE(state.templateStretch(t, c).value(QStringLiteral("mode")).toString(), QStringLiteral("repeat"));

    state.setTemplateStretchMode(t, c, QStringLiteral("hold"));
    QCOMPARE(clip().holdAtUs, drift::secondsToUs(3.0));
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(4.0));
    state.setTemplateHoldSeconds(t, c, 6.0);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(10.0));
    QCOMPARE(clip().holdUs, drift::secondsToUs(6.0));
    QVERIFY(!clip().repeat);
    QCOMPARE(inside(2.0), drift::secondsToUs(2.0));
    QCOMPARE(inside(7.0), drift::secondsToUs(3.0) - 1); // at rest
    QCOMPARE(inside(9.5), drift::secondsToUs(3.5));     // leaving

    // The edge on the timeline moves the same wait, both ways, and the exit stays at the end.
    state.trimClipRight(t, c, 14.0);
    QCOMPARE(clip().holdUs, drift::secondsToUs(10.0));
    QCOMPARE(inside(13.5), drift::secondsToUs(3.5));
    state.trimClipRight(t, c, 6.0);
    QCOMPARE(clip().holdUs, drift::secondsToUs(2.0));
    QCOMPARE(inside(5.5), drift::secondsToUs(3.5));

    // Cut in two, each half plays what it played.
    state.splitClipAt(t, c, 4.0);
    const drift::Clip tail = state.project()->tracks().at(t).clips.at(c + 1);
    QCOMPARE(inside(3.5), drift::secondsToUs(3.0) - 1);
    QCOMPARE(drift::nestedTimeUs(*state.project(), tail, tail.timelineToSourceUs(drift::secondsToUs(5.5))),
             drift::secondsToUs(3.5));
    state.undo();

    // Saved and opened again.
    QString error;
    const drift::Project again = drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(again.tracks().at(t).clips.at(c).holdAtUs, drift::secondsToUs(3.0));
    QCOMPARE(again.tracks().at(t).clips.at(c).holdUs, drift::secondsToUs(2.0));

    state.setTemplateStretchMode(t, c, QStringLiteral("repeat"));
    QVERIFY(clip().repeat);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(6.0));
}

// 0.34 (Jorge: «hay plantillas que tienen audio, debería poderse desconectar»): it comes out on a track of its own,
// and deleting it leaves the title. A template without sound does not offer it.
void EditorStateTest::sceneTemplateSoundComesOutLoose()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip title;
    title.id = QStringLiteral("t");
    title.type = drift::ClipType::Text;
    title.textContent = QStringLiteral("title");
    title.timelineDuration = drift::secondsToUs(2.0);
    title.srcOut = title.timelineDuration;
    const drift::Track text{.type = drift::TrackType::Text, .clips = {title}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("muda"), QStringLiteral("intro"), {text}, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("muda")).isEmpty());
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const QString compositeId = state.project()->tracks().at(t).clips.at(c).id;
    const QString sequenceId = state.project()->tracks().at(t).clips.at(c).sequenceId;
    QVERIFY(!state.canSeparateAudioSelection());

    drift::Clip whoosh;
    whoosh.id = QStringLiteral("w");
    whoosh.type = drift::ClipType::Audio;
    whoosh.timelineDuration = drift::secondsToUs(1.0);
    whoosh.srcOut = whoosh.timelineDuration;
    state.project()->mutableSequenceTracks(sequenceId)->append(
        drift::Track{.type = drift::TrackType::Audio, .clips = {whoosh}});
    QVERIFY(state.canSeparateAudioSelection());
    QVERIFY(state.templateStretch(t, c).value(QStringLiteral("hasSound")).toBool());

    state.separateAudioFromSelection();
    QVERIFY(!state.canSeparateAudioSelection());
    int audioTrack = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        const drift::Track &track = state.project()->tracks().at(i);
        if (!track.clips.isEmpty() && track.clips.first().type == drift::ClipType::Audio)
            audioTrack = i;
    }
    QVERIFY(audioTrack >= 0);
    state.selectClip(audioTrack, 0);
    state.deleteSelectedClip();
    bool titleLeft = false;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &left : track.clips) {
            QVERIFY(left.type != drift::ClipType::Audio);
            titleLeft = titleLeft || left.id == compositeId;
        }
    }
    QVERIFY(titleLeft);
}

// A slot off (0.34, Jorge: «los que piden agregar un video, que se pueda activar/desactivar»): every clip of it goes,
// it is not one left to fill, and undo brings it back.
void EditorStateTest::sceneTemplateSlotTurnsOff()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip photo;
    photo.id = QStringLiteral("a");
    photo.type = drift::ClipType::Image;
    photo.placeholderId = QStringLiteral("p1");
    photo.timelineDuration = drift::secondsToUs(1.0);
    photo.srcOut = photo.timelineDuration;
    drift::Clip again = photo;
    again.id = QStringLiteral("b");
    again.timelineStart = drift::secondsToUs(1.0);
    const drift::Track pictures{.type = drift::TrackType::Video, .clips = {photo, again}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("hueco"), QStringLiteral("intro"), {pictures}, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("hueco")).isEmpty());
    const drift::Clip composite = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    const auto offClips = [&] {
        int n = 0;
        for (const drift::Track &track : state.project()->sequenceTracks(composite.sequenceId)) {
            for (const drift::Clip &clip : track.clips)
                n += clip.disabled ? 1 : 0;
        }
        return n;
    };
    QCOMPARE(state.sceneTemplateInfo(composite.assetId).value(QStringLiteral("emptySlots")).toInt(), 1);
    state.setTemplateSlotShown(composite.assetId, QStringLiteral("p1"), false);
    QCOMPARE(offClips(), 2);
    const QVariantMap off = state.sceneTemplateInfo(composite.assetId);
    QCOMPARE(off.value(QStringLiteral("emptySlots")).toInt(), 0);
    QCOMPARE(off.value(QStringLiteral("offSlots")).toInt(), 1);
    state.undo();
    QCOMPARE(offClips(), 0);
    state.setTemplateSlotShown(composite.assetId, QString(), false);
    QCOMPARE(offClips(), 2);
    state.setTemplateSlotShown(composite.assetId, QString(), true);
    QCOMPARE(offClips(), 0);
}

// A slot cut to a circle (0.34, Jorge: the photo stuck out of it): a photo fills the circle, the brand's logo goes
// in whole, its corners inside, and keeps following a box that moves.
void EditorStateTest::brandLogoFitsInsideItsCircle()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest")); // the brand lives in the settings
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestBrand"));
    const auto restore = qScopeGuard([org, app] {
        QSettings().remove(QStringLiteral("brandKit"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip photo;
    photo.id = QStringLiteral("a");
    photo.type = drift::ClipType::Image;
    photo.placeholderId = QStringLiteral("p1");
    photo.placeholderLabel = QStringLiteral("Tu logo");
    photo.timelineDuration = drift::secondsToUs(2.0);
    photo.srcOut = photo.timelineDuration;
    photo.transformX.setKeyframe(0, 100.0);
    photo.transformX.setKeyframe(drift::secondsToUs(1.0), 300.0);
    photo.transformY.setKeyframe(0, 200.0);
    photo.transformW.setKeyframe(0, 400.0);
    photo.transformH.setKeyframe(0, 400.0);
    drift::Track pictures{.type = drift::TrackType::Video, .clips = {photo}};
    pictures.id = QStringLiteral("host");
    drift::Clip cut;
    cut.id = QStringLiteral("cut");
    cut.type = drift::ClipType::Adjustment;
    cut.adjustmentKind = drift::AdjustmentKind::Mask;
    cut.linkedClipId = photo.id;
    cut.timelineDuration = photo.timelineDuration;
    cut.srcOut = photo.timelineDuration;
    cut.mask.shape = drift::MaskShape::Ellipse;
    cut.mask.w = 1.0;
    cut.mask.h = 1.0;
    drift::Track lane{.type = drift::TrackType::Adjustment, .clips = {cut}};
    lane.adjustmentScope = drift::AdjustmentScope::ParentTrack;
    lane.parentTrackId = pictures.id;
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("circulo"), QStringLiteral("intro"), {pictures, lane}, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    QImage wide(800, 400, QImage::Format_RGB32);
    wide.fill(Qt::red);
    const QString logoPath = QDir(root.path()).filePath(QStringLiteral("logo.png"));
    QVERIFY(wide.save(logoPath));

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(state.setBrandKit({{QStringLiteral("logo"), QString()}, {QStringLiteral("autoApply"), false}}));
    const QString compositeId = state.insertSceneTemplate(QStringLiteral("circulo"));
    QVERIFY(!compositeId.isEmpty());
    const drift::Clip composite = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    const auto find = [&](bool mask) -> const drift::Clip * {
        for (const drift::Track &track : state.project()->sequenceTracks(composite.sequenceId)) {
            for (const drift::Clip &clip : track.clips) {
                if ((clip.adjustmentKind == drift::AdjustmentKind::Mask) == mask)
                    return &clip;
            }
        }
        return nullptr;
    };
    QVERIFY(find(true) && find(false));
    QVERIFY(find(true)->mask.enabled);

    QVERIFY(state.setBrandKit({{QStringLiteral("logo"), logoPath}, {QStringLiteral("autoApply"), false}}));
    QVERIFY(state.applyBrandKitToTemplate(composite.assetId));
    QVERIFY(!find(true)->mask.enabled);
    const drift::Clip logo = *find(false);
    const double w = logo.transformW.evaluateAt(0);
    const double h = logo.transformH.evaluateAt(0);
    QVERIFY2(qAbs(w - 2.0 * h) < 0.01, qPrintable(QStringLiteral("%1x%2").arg(w).arg(h)));
    QVERIFY(qAbs(std::hypot(w, h) - 400.0) < 0.01);
    QVERIFY(qAbs(logo.transformX.evaluateAt(0) + w / 2.0 - 300.0) < 0.01);
    QVERIFY(qAbs(logo.transformX.evaluateAt(drift::secondsToUs(1.0)) + w / 2.0 - 500.0) < 0.01);
    QVERIFY(qAbs(logo.transformY.evaluateAt(0) + h / 2.0 - 400.0) < 0.01);
}

// Titles one after another over a long video share a row (0.34: ten titles made ten rows); two at the same moment do
// not, and neither goes into the video's own row.
void EditorStateTest::sceneTemplatesShareARow()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip photo;
    photo.id = QStringLiteral("a");
    photo.type = drift::ClipType::Image;
    photo.placeholderId = QStringLiteral("p1");
    photo.timelineDuration = drift::secondsToUs(2.0);
    photo.srcOut = photo.timelineDuration;
    const drift::Track pictures{.type = drift::TrackType::Video, .clips = {photo}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("fila"), QStringLiteral("intro"), {pictures}, 2.0));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    drift::Clip video;
    video.id = QStringLiteral("video");
    video.type = drift::ClipType::Video;
    video.timelineDuration = drift::secondsToUs(60.0);
    video.srcOut = video.timelineDuration;
    state.project()->tracks() = {drift::Track{.type = drift::TrackType::Video, .clips = {video}}};
    state.project()->ensureTrackIds();
    for (const double at : {20.0, 5.0, 40.0}) {
        state.setPlayheadSeconds(at);
        QVERIFY(!state.insertSceneTemplate(QStringLiteral("fila")).isEmpty());
        QCOMPARE(state.project()->tracks().size(), 2);
    }
    const QList<drift::Clip> row = state.project()->tracks().at(0).clips;
    QCOMPARE(row.size(), 3);
    QCOMPARE(row.at(0).timelineStart, drift::secondsToUs(5.0));
    QCOMPARE(row.at(2).timelineStart, drift::secondsToUs(40.0));
    state.setPlayheadSeconds(21.0);
    QVERIFY(!state.insertSceneTemplate(QStringLiteral("fila")).isEmpty());
    QCOMPARE(state.project()->tracks().size(), 3);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1); // the newest stays on top
}

// The YouTube page templates (0.32.4, Jorge: filling them meant cutting the right piece of the video by hand): put
// over a video on the timeline, the "your video" slot takes that video from the playhead on, silent.
void EditorStateTest::sceneTemplateYourVideoComesFromTheTimeline()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    drift::Clip slot;
    slot.id = QStringLiteral("v");
    slot.type = drift::ClipType::Image;
    slot.placeholderId = QStringLiteral("p1");
    slot.placeholderLabel = QStringLiteral("Your video");
    slot.timelineDuration = drift::secondsToUs(4.0);
    slot.srcOut = slot.timelineDuration;
    const QList<drift::Track> tracks{drift::Track{.type = drift::TrackType::Video, .clips = {slot}}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("pagina"), QStringLiteral("ytkit"), tracks, 4.0,
                                   QJsonObject{{QStringLiteral("slotFromTimeline"), QStringLiteral("p1")}}));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    drift::MediaAsset video;
    video.name = QStringLiteral("mine.mp4");
    video.kind = drift::MediaKind::Video;
    video.path = QStringLiteral("/nonexistent/mine.mp4");
    video.durationUs = drift::secondsToUs(30.0);
    video.width = 1920;
    video.height = 1080;
    const QString videoId = state.project()->addAsset(video);
    library.syncToProject();
    state.setSnapEnabled(false);
    state.addClipFromAssetAt(0, 0, 0.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    state.setPlayheadSeconds(5.0);

    QVERIFY(!state.insertSceneTemplate(QStringLiteral("pagina")).isEmpty());
    const QString assetId = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!assetId.isEmpty());
    const QString sequenceId = state.project()->asset(assetId)->sequenceId;
    const drift::Clip *filled = nullptr;
    for (const drift::Track &track : state.project()->sequenceTracks(sequenceId)) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.placeholderId == QStringLiteral("p1"))
                filled = &clip;
        }
    }
    QVERIFY(filled);
    QCOMPARE(filled->assetId, videoId);
    QCOMPARE(filled->type, drift::ClipType::Video);
    QVERIFY(!filled->placeholderEmpty);
    QCOMPARE(filled->srcIn, drift::secondsToUs(5.0));
    QCOMPARE(filled->srcOut, drift::secondsToUs(9.0));
    QVERIFY(filled->suppressEmbeddedAudio);
    QCOMPARE(state.sceneTemplateInfo(assetId).value(QStringLiteral("emptySlots")).toInt(), 0);

    // One undo takes the template away with its fill.
    state.undo();
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips)
            QVERIFY(clip.type != drift::ClipType::Composite);
    }
}

void EditorStateTest::sceneTemplateSwapWithoutPhotosKeepsTheTiming()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QTemporaryDir root;
    QVERIFY(root.isValid());
    const auto title = [](const QString &words, double seconds) {
        drift::Clip text;
        text.id = QStringLiteral("t");
        text.type = drift::ClipType::Text;
        text.textContent = words;
        text.timelineDuration = drift::secondsToUs(seconds);
        return QList<drift::Track>{drift::Track{.type = drift::TrackType::Text, .clips = {text}}};
    };
    // "vfx" and "videos-base" are on every drawn effect: a fireball sharing only those is not "like" a title.
    const QJsonObject liquid{{QStringLiteral("tags"), QJsonArray{QStringLiteral("liquid"), QStringLiteral("vfx"),
                                                     QStringLiteral("videos-base")}}};
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("fireball"), QStringLiteral("vfx"),
                                   title(QStringLiteral("F"), 2.0), 2.0,
                                   QJsonObject{{QStringLiteral("tags"), QJsonArray{QStringLiteral("vfx"),
                                                                               QStringLiteral("videos-base")}}}));
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("liq-a"), QStringLiteral("titles"),
                                   title(QStringLiteral("A"), 4.0), 4.0, liquid));
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("liq-b"), QStringLiteral("titles"),
                                   title(QStringLiteral("B"), 6.0), 6.0, liquid));
    drift::Clip slot;
    slot.id = QStringLiteral("s");
    slot.type = drift::ClipType::Image;
    slot.placeholderId = QStringLiteral("p");
    slot.timelineDuration = drift::secondsToUs(3.0);
    slot.srcOut = slot.timelineDuration;
    QVERIFY(writeTestSceneTemplate(root.path(), QStringLiteral("photo"), QStringLiteral("reels"),
                                   {drift::Track{.type = drift::TrackType::Video, .clips = {slot}}}, 3.0,
                                   QJsonObject{{QStringLiteral("slots"), 1}}));
    reloadSceneTemplateCatalog({root.path()});

    AssetLibrary library;
    AppController state(&library);
    state.setPlayheadSeconds(1.0);
    const QString placed = state.insertSceneTemplate(QStringLiteral("liq-a"));
    QVERIFY(!placed.isEmpty());
    const QString oldAsset = state.sceneTemplateAssetAt(state.selectedTrack(), state.selectedClip());
    QVERIFY(!oldAsset.isEmpty());
    {
        drift::Clip &clip = state.project()->tracks()[state.selectedTrack()].clips[state.selectedClip()];
        QCOMPARE(clip.id, placed);
        // The playhead is clamped to an empty timeline, so the template starts at 0: move it to 1 s by hand.
        clip.timelineStart = drift::secondsToUs(1.0);
        clip.timelineDuration = drift::secondsToUs(2.0);
        clip.srcOut = clip.srcIn + clip.timelineDuration;
        clip.flipH = true;
        clip.transformX.setKeyframe(0, 120.0);
        clip.transformX.setKeyframe(drift::secondsToUs(1.0), 300.0);
    }

    const QVariantMap suggestion = state.suggestSceneTemplatesForSwap(oldAsset);
    QVERIFY(suggestion.value(QStringLiteral("similar")).toBool());
    QCOMPARE(suggestion.value(QStringLiteral("count")).toInt(), 0);
    const QVariantList choices = suggestion.value(QStringLiteral("installed")).toList();
    QCOMPARE(choices.size(), 1);
    QCOMPARE(choices.first().toMap().value(QStringLiteral("id")).toString(), QStringLiteral("liq-b"));

    const QString swapped = state.swapSceneTemplate(oldAsset, QStringLiteral("liq-b"));
    QVERIFY(!swapped.isEmpty());
    QVERIFY(!state.lastMessage().contains(QLatin1Char('0')));
    const drift::Clip *fresh = nullptr;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.id == swapped)
                fresh = &clip;
        }
    }
    QVERIFY(fresh);
    QCOMPARE(fresh->timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(fresh->timelineDuration, drift::secondsToUs(2.0));
    QCOMPARE(fresh->srcOut - fresh->srcIn, drift::secondsToUs(2.0));
    QVERIFY(fresh->flipH);
    QCOMPARE(fresh->transformX.evaluateAt(drift::secondsToUs(1.0)), 300.0);
}

// Templates › Delete (0.32.2): one from Stock (inside the user install folder) goes, a bundled one (anywhere else)
// stays on disk and in the count, and an unknown id is skipped.
void EditorStateTest::sceneTemplatesDeleteOnlyInstalledOnes()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    const QString userRoot = userSceneTemplatesDir();
    QVERIFY(!userRoot.isEmpty());
    QTemporaryDir bundledRoot;
    QVERIFY(bundledRoot.isValid());
    const auto writePackage = [](const QString &dir, const QString &id) {
        QVERIFY(QDir().mkpath(dir));
        drift::Project content;
        content.tracks().clear();
        drift::Clip text;
        text.id = QStringLiteral("t");
        text.type = drift::ClipType::Text;
        text.textContent = id;
        text.timelineDuration = drift::secondsToUs(1.0);
        content.tracks().append(drift::Track{.type = drift::TrackType::Text, .clips = {text}});
        content.ensureTrackIds();
        QFile project(QDir(dir).filePath(QStringLiteral("project.json")));
        QVERIFY(project.open(QIODevice::WriteOnly));
        project.write(QJsonDocument(content.toJson(false)).toJson());
        QFile manifest(QDir(dir).filePath(QStringLiteral("template.json")));
        QVERIFY(manifest.open(QIODevice::WriteOnly));
        manifest.write(QJsonDocument(QJsonObject{{QStringLiteral("id"), id},
                                                 {QStringLiteral("category"), QStringLiteral("reels")},
                                                 {QStringLiteral("durationSec"), 1.0}})
                           .toJson());
    };
    const QString stockDir = QDir(userRoot).filePath(QStringLiteral("del-stocky"));
    const QString bundledDir = QDir(bundledRoot.path()).filePath(QStringLiteral("del-bundled"));
    writePackage(stockDir, QStringLiteral("del-stocky"));
    writePackage(bundledDir, QStringLiteral("del-bundled"));
    const auto cleanup = qScopeGuard([stockDir] { QDir(stockDir).removeRecursively(); });
    reloadSceneTemplateCatalog({userRoot, bundledRoot.path()});

    AssetLibrary library;
    AppController state(&library);
    QHash<QString, bool> deletable;
    for (const QVariant &row : state.sceneTemplates())
        deletable.insert(row.toMap().value(QStringLiteral("id")).toString(),
                         row.toMap().value(QStringLiteral("deletable")).toBool());
    QVERIFY(deletable.value(QStringLiteral("del-stocky")));
    QVERIFY(deletable.contains(QStringLiteral("del-bundled")));
    QVERIFY(!deletable.value(QStringLiteral("del-bundled")));

    QCOMPARE(state.deleteSceneTemplates({QStringLiteral("del-stocky"), QStringLiteral("del-bundled"),
                                         QStringLiteral("nope")}),
             1);
    QVERIFY(!QFileInfo::exists(stockDir));
    QVERIFY(QFileInfo::exists(QDir(bundledDir).filePath(QStringLiteral("template.json"))));
    QVERIFY(!sceneTemplateForId(QStringLiteral("del-stocky")));
    QCOMPARE(state.deleteSceneTemplates({QStringLiteral("del-stocky")}), 0);
}

// Transitions panel (0.32.2): with nothing selected a card goes on the cut nearest the playhead (the second of two
// here); a timeline with no cut is left as it was.
void EditorStateTest::transitionPanelPicksTheBestCut()
{
    const auto footageTrack = [](int clips) {
        drift::Track track{.type = drift::TrackType::Video};
        for (int i = 0; i < clips; ++i) {
            drift::Clip clip;
            clip.id = QStringLiteral("cut%1").arg(i);
            clip.type = drift::ClipType::Image;
            clip.timelineStart = drift::secondsToUs(5.0 * i);
            clip.timelineDuration = drift::secondsToUs(5.0);
            clip.srcOut = clip.timelineDuration;
            track.clips.append(clip);
        }
        return track;
    };
    {
        AssetLibrary library;
        AppController state(&library);
        state.project()->tracks().append(footageTrack(3));
        state.project()->ensureTrackIds();
        const QString trackId = state.project()->tracks().last().id;
        state.setPlayheadSeconds(9.4);
        QVERIFY(state.applyTransitionToBestCut(QStringLiteral("crossfade"), 0.5));
        const drift::Track &track = state.project()->tracks().at(state.project()->trackIndexById(trackId));
        QCOMPARE(track.transitions.size(), 1);
        QCOMPARE(track.transitions.first().fromClipId, QStringLiteral("cut1"));
        QCOMPARE(track.transitions.first().toClipId, QStringLiteral("cut2"));
        // The new transition is selected, so the inspector shows it at once.
        const int cutTrack = state.project()->trackIndexById(trackId);
        QCOMPARE(state.selectedTransitionTrack(), cutTrack);
        QCOMPARE(state.selectedTransitionLeftClip(), 1);
        QCOMPARE(state.selectedTransitionData().value(QStringLiteral("kind")).toString(), QStringLiteral("crossfade"));
        // Another card replaces it instead of adding a second one, and the selection reads the new kind.
        QString other = QStringLiteral("crossfade");
        for (const QVariant &row : state.transitionKindsForTrack(cutTrack)) {
            const QString kind = row.toMap().value(QStringLiteral("kind")).toString();
            if (kind != QLatin1String("crossfade")) {
                other = kind;
                break;
            }
        }
        QSignalSpy applied(&state, &AppController::transitionApplied);
        QVERIFY(state.applyTransitionToBestCut(other, 0.5));
        QCOMPARE(applied.count(), 1);
        QCOMPARE(state.project()->tracks().at(cutTrack).transitions.size(), 1);
        QCOMPARE(state.selectedTransitionData().value(QStringLiteral("kind")).toString(), other);
        QCOMPARE(state.selectedTransitionLeftClip(), 1);
    }
    {
        AssetLibrary library;
        AppController state(&library);
        state.project()->tracks().append(footageTrack(1));
        state.project()->ensureTrackIds();
        const QString trackId = state.project()->tracks().last().id;
        QVERIFY(!state.applyTransitionToBestCut(QStringLiteral("crossfade"), 0.5));
        QVERIFY(state.project()->tracks().at(state.project()->trackIndexById(trackId)).transitions.isEmpty());
    }
}

void EditorStateTest::userTemplateSavesFromComposition()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] {
        QDir(userSceneTemplatesDir()).removeRecursively();
        QStandardPaths::setTestModeEnabled(false);
        reloadSceneTemplateCatalog();
    });
    QDir(userSceneTemplatesDir()).removeRecursively();
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    const auto addImage = [&](const QString &name, QColor colour) {
        QImage image(64, 64, QImage::Format_RGB32);
        image.fill(colour);
        const QString path = dir.filePath(name);
        image.save(path);
        drift::MediaAsset asset;
        asset.kind = drift::MediaKind::Image;
        asset.name = name;
        asset.path = path;
        asset.width = 64;
        asset.height = 64;
        state.project()->addAsset(asset);
        library.syncToProject();
        return library.count() - 1;
    };
    const int photo = addImage(QStringLiteral("photo.png"), Qt::red);
    const int logo = addImage(QStringLiteral("logo.png"), Qt::blue);
    state.addClipFromAssetAt(photo, 0, 0.0);
    state.addClipFromAssetAt(logo, 0, 5.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    state.setSelection({QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}},
                        QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 1}}});
    state.makeCompositeFromSelection();
    const QString compositeAssetId = state.clipAssetId(0, 0);
    QVERIFY(!compositeAssetId.isEmpty());

    // Slots are marked inside the composition, and not on the main timeline.
    QVERIFY(state.clipPlaceholderState(0, 0).isEmpty());
    state.openCompositeClip(0, 0);
    QVERIFY(!state.project()->activeSequenceId().isEmpty());
    int photoTrack = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (!state.project()->tracks().at(t).clips.isEmpty())
            photoTrack = t;
    }
    QVERIFY(photoTrack >= 0);
    QCOMPARE(state.clipPlaceholderState(photoTrack, 0).value(QStringLiteral("kind")).toString(), QStringLiteral("media"));
    QVERIFY(state.setClipPlaceholder(photoTrack, 0, true));
    QVERIFY(state.clipPlaceholderState(photoTrack, 0).value(QStringLiteral("marked")).toBool());
    state.openSequence(QString());
    QCOMPARE(state.compositeTemplateSummary(compositeAssetId).value(QStringLiteral("slots")).toInt(), 1);

    const QString id = state.saveCompositeAsTemplate(compositeAssetId, QStringLiteral("Mi plantilla"));
    QVERIFY(id.startsWith(QStringLiteral("mine-mi-plantilla-")));
    const SceneTemplateEntry *entry = sceneTemplateForId(id);
    QVERIFY(entry);
    QCOMPARE(entry->origin, QStringLiteral("user"));
    QCOMPARE(entry->slotCount, 1);
    QCOMPARE(entry->category, QStringLiteral("mine"));
    QVERIFY(QFileInfo::exists(QDir(entry->packageDir).filePath(QStringLiteral("thumbnail.png"))));
    // The logo travels with it; the slot's photo does not.
    const QStringList media = QDir(QDir(entry->packageDir).filePath(QStringLiteral("media"))).entryList(QDir::Files);
    QCOMPARE(media.size(), 1);
    QVERIFY(media.first().endsWith(QStringLiteral("logo.png")));

    AssetLibrary otherLibrary;
    AppController other(&otherLibrary);
    QVERIFY(!other.insertSceneTemplate(id).isEmpty());
    const QString inserted = other.sceneTemplateAssetAt(other.selectedTrack(), other.selectedClip());
    const QVariantList slotList = other.sceneTemplateInfo(inserted).value(QStringLiteral("slots")).toList();
    QCOMPARE(slotList.size(), 1);
    QVERIFY(slotList.first().toMap().value(QStringLiteral("empty")).toBool());

    QVERIFY(state.deleteUserSceneTemplate(id));
    QVERIFY(!sceneTemplateForId(id));
}

// The bug this guards: the overlay used to place a clip's outline and grips with the eye fixed at
// the canvas centre, so turning the camera left the handles sitting away from the picture. The box
// the overlay reports has to agree with where the compositor actually draws the pixels.
void EditorStateTest::cameraMovesThePreviewOverlayWithThePicture()
{
    if (!GpuCompositor::isAvailable())
        QSKIP("OpenGL offscreen context unavailable");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    QImage white(40, 40, QImage::Format_RGBA8888);
    white.fill(Qt::white);
    const QString path = dir.filePath(QStringLiteral("white.png"));
    QVERIFY(white.save(path));

    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(400, 400);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("white.png");
    asset.kind = drift::MediaKind::Image;
    asset.path = path;
    asset.durationUs = drift::secondsToUs(5.0);
    asset.width = white.width();
    asset.height = white.height();
    state.project()->addAsset(asset);
    library.syncToProject();
    state.setSnapEnabled(false);
    // An image belongs on a graphic track, so let the controller make the right one.
    state.addClipFromAsset(0);
    // Where it landed, since the kind decides the track.
    int imageTrack = -1;
    for (int t = 0; t < state.project()->tracks().size() && imageTrack < 0; ++t) {
        for (const drift::Clip &clip : state.project()->tracks().at(t).clips) {
            if (clip.type == drift::ClipType::Image)
                imageTrack = t;
        }
    }
    QVERIFY(imageTrack >= 0);

    // A small card dead centre, with room to move before it reaches an edge.
    state.previewSetClipRect(imageTrack, 0, 180, 180, 40, 40);
    state.setPlayheadSeconds(0.0);

    // The white pixels' centre of mass in a composited frame.
    FrameCompositor compositor;
    compositor.setProject(state.project());
    const auto renderedCentre = [&]() {
        const QImage out = compositor.compositeAt(state.playheadUs())
                                   .convertToFormat(QImage::Format_RGBA8888);
        double sx = 0.0, sy = 0.0;
        int n = 0;
        for (int y = 0; y < out.height(); ++y) {
            for (int x = 0; x < out.width(); ++x) {
                if (out.pixelColor(x, y).red() > 128) {
                    sx += x;
                    sy += y;
                    ++n;
                }
            }
        }
        return n > 0 ? QPointF(sx / n, sy / n) : QPointF(-1, -1);
    };
    // The centre of the quad the overlay reports for the clip.
    const auto overlayBox = [&]() {
        for (const QVariant &entry : state.preview()->clipsAtPlayhead()) {
            const QVariantMap box = entry.toMap();
            if (box.value(QStringLiteral("kind")).toString() == QStringLiteral("image"))
                return box;
        }
        return QVariantMap{};
    };
    const auto overlayCentre = [](const QVariantMap &box) {
        const QVariantList quad = box.value(QStringLiteral("quad")).toList();
        if (quad.size() != 4)
            return QPointF(-1, -1);
        QPointF sum;
        for (const QVariant &corner : quad)
            sum += corner.toPointF();
        return sum / 4.0;
    };

    // Before any camera exists the two already agree, which is the baseline.
    QVariantMap box = overlayBox();
    QVERIFY(!box.isEmpty());
    QVERIFY(!box.value(QStringLiteral("cameraActive")).toBool());
    const QPointF restRendered = renderedCentre();
    QVERIFY(restRendered.x() > 0.0);
    QVERIFY2((overlayCentre(box) - restRendered).manhattanLength() < 2.0,
             qPrintable(QStringLiteral("overlay %1,%2 vs rendered %3,%4")
                                .arg(overlayCentre(box).x()).arg(overlayCentre(box).y())
                                .arg(restRendered.x()).arg(restRendered.y())));

    // Add a camera and pan it, which moves every track index down by one.
    state.addCameraTrack();
    QVERIFY(state.hasCameraTrack());
    const int cameraTrack = 0;
    QVERIFY(state.project()->tracks().at(cameraTrack).isCameraLayer());
    QCOMPARE(state.project()->tracks().at(cameraTrack).clips.size(), 1);
    QVERIFY(state.preview()->cameraActive());

    // Pan the camera 60 px right; the picture must go left, and the overlay with it.
    state.previewSetClipPosition(cameraTrack, 0, 60, 0);
    state.setPlayheadSeconds(0.0);

    const QPointF movedRendered = renderedCentre();
    QVERIFY2(movedRendered.x() < restRendered.x() - 20.0,
             qPrintable(QStringLiteral("rendered moved to %1 from %2")
                                .arg(movedRendered.x()).arg(restRendered.x())));

    // The clip is now on track 1, below the camera.
    QVariantMap moved;
    for (const QVariant &entry : state.preview()->clipsAtPlayhead()) {
        const QVariantMap candidate = entry.toMap();
        if (candidate.value(QStringLiteral("kind")).toString() == QStringLiteral("image"))
            moved = candidate;
    }
    QVERIFY(!moved.isEmpty());
    QVERIFY(moved.value(QStringLiteral("cameraActive")).toBool());

    // The whole point: the overlay follows the picture through the camera.
    QVERIFY2((overlayCentre(moved) - movedRendered).manhattanLength() < 2.0,
             qPrintable(QStringLiteral("overlay %1,%2 vs rendered %3,%4")
                                .arg(overlayCentre(moved).x()).arg(overlayCentre(moved).y())
                                .arg(movedRendered.x()).arg(movedRendered.y())));

    // Picking by canvas point has to follow it too, or clicking the clip would miss.
    const QVariantMap hit = state.preview()->clipAtCanvasPoint(movedRendered.x(), movedRendered.y());
    QVERIFY(!hit.isEmpty());
    QCOMPARE(hit.value(QStringLiteral("kind")).toString(), QStringLiteral("image"));
    // And where it used to be is now empty canvas.
    QVERIFY(state.preview()->clipAtCanvasPoint(restRendered.x(), restRendered.y()).isEmpty());
}

void EditorStateTest::cameraGizmoMovesAndTurnsTheEye()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(1000, 1000);

    // No camera, or the 2D view: nothing to put a gizmo on.
    QVERIFY(!state.cameraStateAtPlayhead().value(QStringLiteral("active")).toBool());
    state.addCameraTrack();
    state.setPlayheadSeconds(0.0);
    QVERIFY(state.preview()->cameraBox().isEmpty());

    state.preview()->setMode(QStringLiteral("3d"));
    QCOMPARE(state.preview()->mode(), QStringLiteral("3d"));
    const QVariantMap start = state.preview()->cameraBox();
    QCOMPARE(start.value(QStringLiteral("kind")).toString(), QStringLiteral("camera"));
    // The box stands at the eye: 2000 px in front of the canvas centre.
    QCOMPARE(start.value(QStringLiteral("x")).toDouble() + 0.5, 500.0);
    QCOMPARE(start.value(QStringLiteral("z")).toDouble(), 2000.0);
    const int track = start.value(QStringLiteral("track")).toInt();
    const int clip = start.value(QStringLiteral("clip")).toInt();

    // A click on the drawn body picks the camera; one far away does not.
    QVERIFY(!state.preview()->pickCamera(-5000.0, -5000.0, 10.0));
    QVariantList axes = state.preview()->axes();
    QCOMPARE(axes.size(), 3);
    state.preview()->toggleLookThrough();
    QVERIFY(state.preview()->lookThrough());
    state.preview()->toggleLookThrough();

    // Move along X through the 3D view: the eye goes right, so the camera's position does too
    // (unturned, position and eye differ only by the lens along z).
    QMatrix4x4 view = drift::editorViewProjection(drift::EditorView3d::overview(QSizeF(1000, 1000)),
                                                  QSizeF(1000, 1000));
    const auto onOverlay = [&view](const QVector3D &p) {
        const QVector4D h = view.map(QVector4D(p, 1.f));
        return QPointF(h.x() / h.w(), h.y() / h.w());
    };
    const QVector3D eye(0, 0, 2000);
    state.preview()->setGizmoTool(QStringLiteral("move"));
    state.preview()->setGizmoOrientation(QStringLiteral("global"));
    state.beginPreviewDrag();
    const QPointF press = onOverlay(eye);
    const QPointF now = onOverlay(eye + QVector3D(150, 0, 0));
    const QVariantMap moved = state.preview()->applyGizmoDrag(start, QStringLiteral("x"), press.x(), press.y(),
                                                          now.x(), now.y(), false, 1.0);
    state.commitPreviewDrag();
    const drift::Clip &camera = state.project()->tracks().at(track).clips.at(clip);
    QVERIFY2(std::abs(camera.transformX.evaluateAt(0) - 150.0) < 0.5,
             qPrintable(QString::number(camera.transformX.evaluateAt(0))));
    QVERIFY(std::abs(camera.positionZ.isEmpty() ? 0.0 : camera.positionZ.evaluateAt(0)) < 0.5);
    QVERIFY(std::abs(moved.value(QStringLiteral("x")).toDouble() + 0.5 - 650.0) < 0.5);

    // Turning keeps the eye where it is: a yaw about the eye moves the stored position, not the eye.
    const QVariantMap before = state.preview()->cameraBox();
    state.preview()->setGizmoTool(QStringLiteral("rotate"));
    const QVector3D eyeNow(150, 0, 2000);
    state.beginPreviewDrag();
    const QPointF a = onOverlay(eyeNow + QVector3D(60, 0, 0));
    const QPointF b = onOverlay(eyeNow + QVector3D(0, 0, -60));
    state.preview()->applyGizmoDrag(before, QStringLiteral("y"), a.x(), a.y(), b.x(), b.y(), false, 1.0);
    state.commitPreviewDrag();
    const QVariantMap after = state.preview()->cameraBox();
    QVERIFY(std::abs(after.value(QStringLiteral("rotationY")).toDouble()) > 1.0);
    QVERIFY(std::abs(after.value(QStringLiteral("x")).toDouble() - before.value(QStringLiteral("x")).toDouble()) < 0.5);
    QVERIFY(std::abs(after.value(QStringLiteral("z")).toDouble() - before.value(QStringLiteral("z")).toDouble()) < 0.5);

    // A camera has nothing to scale.
    state.preview()->setGizmoTool(QStringLiteral("scale"));
    QVERIFY(!state.preview()->gizmoGeometry(after, 1.0, 1.0).value(QStringLiteral("valid")).toBool());

    // Reset puts it back at rest, keeping the lens, in one undo step.
    state.project()->tracks()[track].clips[clip].perspective.setKeyframe(0, 1500.0);
    QVERIFY(state.preview()->resetSceneCamera());
    const QVariantMap rest = state.preview()->cameraBox();
    QCOMPARE(rest.value(QStringLiteral("x")).toDouble() + 0.5, 500.0);
    QCOMPARE(rest.value(QStringLiteral("z")).toDouble(), 1500.0);
    QCOMPARE(rest.value(QStringLiteral("rotationY")).toDouble(), 0.0);
    state.undo();
    QVERIFY(std::abs(state.preview()->cameraBox().value(QStringLiteral("rotationY")).toDouble()) > 1.0);
    QVERIFY(!state.preview()->resetSceneCamera(0, 99));

    // Adding a camera again makes a new shot on the same lane, never one on top of another.
    state.addCameraTrack();
    state.setPlayheadSeconds(20.0);
    state.addCameraClip();
    const QList<drift::Clip> &shots = state.project()->tracks().at(track).clips;
    QCOMPARE(shots.size(), 3);
    for (int i = 0; i < shots.size(); ++i) {
        for (int j = i + 1; j < shots.size(); ++j) {
            const drift::Clip &a = shots.at(i);
            const drift::Clip &b = shots.at(j);
            QVERIFY(a.timelineStart + a.timelineDuration <= b.timelineStart
                    || b.timelineStart + b.timelineDuration <= a.timelineStart);
        }
    }
    state.setPlayheadSeconds(0.0);

    state.preview()->setMode(QStringLiteral("2d"));
    QVERIFY(state.preview()->cameraBox().isEmpty());
}

// Reproduced in the app: a text alone over an adjustment layer made into a composite landed on a
// new video track under the layer, so the layer's grade suddenly reached the text. The composite
// takes the place of the lowest track it came from.
void EditorStateTest::compositeKeepsTheSelectionsPlaceInTheStack()
{
    AssetLibrary library;
    AppController state(&library);
    QList<drift::Track> &tracks = state.project()->tracks();
    tracks.clear();
    const auto clipOf = [](const QString &id, drift::ClipType type) {
        drift::Clip clip;
        clip.id = id;
        clip.type = type;
        clip.timelineStart = 0;
        clip.timelineDuration = drift::secondsToUs(5.0);
        clip.srcOut = clip.timelineDuration;
        return clip;
    };
    drift::Clip layer = clipOf(QStringLiteral("layer"), drift::ClipType::Adjustment);
    layer.adjustmentKind = drift::AdjustmentKind::VideoEffects;
    tracks.append(drift::Track{.type = drift::TrackType::Text,
                               .clips = {clipOf(QStringLiteral("text"), drift::ClipType::Text)}});
    tracks.append(drift::Track{.type = drift::TrackType::Adjustment, .clips = {layer}});
    tracks.append(drift::Track{.type = drift::TrackType::Video,
                               .clips = {clipOf(QStringLiteral("picture"), drift::ClipType::Image)}});
    state.project()->ensureTrackIds();

    const auto trackOf = [&state](const std::function<bool(const drift::Clip &)> &match) {
        const QList<drift::Track> &list = state.project()->tracks();
        for (int t = 0; t < list.size(); ++t) {
            for (const drift::Clip &clip : list.at(t).clips) {
                if (match(clip))
                    return t;
            }
        }
        return -1;
    };
    const auto isComposite = [](const drift::Clip &c) { return c.type == drift::ClipType::Composite; };
    const auto isLayer = [](const drift::Clip &c) { return c.id == QLatin1String("layer"); };
    const auto isPicture = [](const drift::Clip &c) { return c.id == QLatin1String("picture"); };

    state.selectClip(0, 0);
    QVERIFY(state.canMakeCompositeFromSelection());
    state.makeCompositeFromSelection();
    QVERIFY(trackOf(isComposite) >= 0);
    QVERIFY2(trackOf(isComposite) < trackOf(isLayer), "the text's composite went under the adjustment layer");
    // The text track it emptied is gone; nothing else was touched.
    QCOMPARE(state.project()->tracks().size(), 3);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).id, QStringLiteral("layer"));
    state.undo();
    QCOMPARE(state.project()->tracks().size(), 3);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).id, QStringLiteral("text"));

    // The picture alone stays in its own place: under the layer, on its own track.
    const int pictureTrack = trackOf(isPicture);
    state.selectClip(pictureTrack, 0);
    state.makeCompositeFromSelection();
    QCOMPARE(trackOf(isComposite), pictureTrack);
    QVERIFY(trackOf(isComposite) > trackOf(isLayer));
}

void EditorStateTest::compositeClipGetsAPreviewBox()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    state.makeCompositeFromSelection();
    state.setPlayheadSeconds(2.0);

    bool found = false;
    for (const QVariant &entry : state.preview()->clipsAtPlayhead()) {
        const QVariantMap box = entry.toMap();
        if (box.value(QStringLiteral("kind")).toString() == QStringLiteral("composite"))
            found = true;
    }
    QVERIFY(found);
}

void EditorStateTest::compositeClipSpeedRetimesToFit()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    state.makeCompositeFromSelection();

    QVERIFY(state.setClipSpeed(0, 0, 2.0));
    const drift::Clip composite = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(composite.speed, 2.0);
    QCOMPARE(composite.srcOut - composite.srcIn, drift::secondsToUs(14.0));
    QCOMPARE(composite.timelineDuration, drift::secondsToUs(7.0));

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(14.0));

    state.speedCurve()->begin(0, 0);
    QVERIFY(!state.speedCurve()->active());
    state.speedCurve()->begin(0, 0, true);
    QVERIFY(state.speedCurve()->active());
    state.speedCurve()->end();
}

void EditorStateTest::importedMediaIsCentredAndResetsToItsFit()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(1920, 1080);
    drift::MediaAsset asset;
    asset.name = QStringLiteral("square.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/nonexistent/square.mp4");
    asset.durationUs = drift::secondsToUs(5.0);
    asset.width = 1000;
    asset.height = 1000;
    state.project()->addAsset(asset);
    library.syncToProject();
    state.addClipFromAssetAt(0, 0, 0.0);

    const auto check = [&state]() {
        const drift::Clip &clip = state.project()->tracks().at(0).clips.at(0);
        QCOMPARE(clip.transformX.evaluateAt(0), 420.0);
        QCOMPARE(clip.transformY.evaluateAt(0), 0.0);
        QCOMPARE(clip.transformW.evaluateAt(0), 1080.0);
        QCOMPARE(clip.transformH.evaluateAt(0), 1080.0);
    };
    check();

    state.project()->tracks()[0].clips[0].transformX.setKeyframe(0, 5.0);
    state.project()->tracks()[0].clips[0].transformW.setKeyframe(0, 300.0);
    state.resetClipTransform(0, 0);
    check();

    state.addTextClip(QStringLiteral("Hi"), 0.0);
    const int textTrack = state.selectedTrack();
    state.resetClipTransform(textTrack, 0);
    const drift::Clip &text = state.project()->tracks().at(textTrack).clips.at(0);
#ifdef DRIFT_WITH_SKIA
    // A text that hugs its words resets to its fitted box, centred, and keeps hugging.
    QVERIFY(text.textAutoFit);
    QVERIFY(text.transformW.evaluateAt(0) < 1920.0 * 0.5);
    QVERIFY(qAbs(text.transformX.evaluateAt(0) + text.transformW.evaluateAt(0) / 2.0 - 960.0) < 0.5);
    QVERIFY(qAbs(text.transformY.evaluateAt(0) + text.transformH.evaluateAt(0) / 2.0 - 540.0) < 0.5);
#else
    QCOMPARE(text.transformX.evaluateAt(0), 0.0);
    QCOMPARE(text.transformW.evaluateAt(0), 1920.0);
#endif
}

namespace {

drift::Clip boxShape(const QString &id, const QRectF &rect)
{
    drift::Clip clip;
    clip.id = id;
    clip.name = id;
    clip.type = drift::ClipType::Shape;
    clip.timelineDuration = drift::secondsToUs(5.0);
    clip.srcOut = clip.timelineDuration;
    clip.shapeStyle.kind = drift::ShapeKind::Rectangle;
    clip.transformX.setKeyframe(0, rect.x());
    clip.transformY.setKeyframe(0, rect.y());
    clip.transformW.setKeyframe(0, rect.width());
    clip.transformH.setKeyframe(0, rect.height());
    return clip;
}

// Two graphic tracks and a video track under them, one box each.
void setUpTransformTracks(AppController &state)
{
    drift::Project &project = *state.project();
    project.setResolution(1920, 1080);
    project.tracks().clear();
    for (const QString &id : {QStringLiteral("s1"), QStringLiteral("s2"), QStringLiteral("s3")}) {
        drift::Track track{.type = drift::TrackType::Shape};
        track.id = id;
        project.tracks().append(track);
    }
    project.tracks()[0].clips.append(boxShape(QStringLiteral("a"), QRectF(100, 100, 200, 100)));
    project.tracks()[1].clips.append(boxShape(QStringLiteral("b"), QRectF(500, 500, 100, 100)));
    project.tracks()[2].clips.append(boxShape(QStringLiteral("c"), QRectF(900, 100, 100, 100)));
    state.setPlayheadSeconds(1.0);
}

QVariantMap previewBoxFor(AppController &state, const QString &name)
{
    for (const QVariant &entry : state.preview()->clipsAtPlayhead()) {
        const QVariantMap box = entry.toMap();
        if (box.value(QStringLiteral("name")).toString() == name)
            return box;
    }
    return {};
}

} // namespace

// The padlock: nothing on a locked track can be picked, split or dropped on, and locking a
// track drops its clips from the selection.
void EditorStateTest::lockedTrackRefusesSelectionSplitAndDrops()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);

    state.selectClip(1, 0);
    QCOMPARE(state.selectedTrack(), 1);
    state.setTrackLocked(1, true);
    QVERIFY(state.isTrackLocked(1));
    QVERIFY(state.project()->tracks().at(1).locked);
    QVERIFY(state.tracks().at(1).toMap().value(QStringLiteral("locked")).toBool());
    QCOMPARE(state.selectedTrack(), -1);

    state.selectClip(1, 0);
    QCOMPARE(state.selectedTrack(), -1);
    state.setSelection({QVariantMap{{QStringLiteral("track"), 1}, {QStringLiteral("clip"), 0}},
                        QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}}});
    QCOMPARE(state.m_selection.size(), 1);
    QCOMPARE(state.m_selection.constFirst().first, 0);

    QVERIFY(!state.trackAcceptsKind(1, QStringLiteral("image")));
    QVERIFY(!state.trackAcceptsDropKind(1, QStringLiteral("effect")));

    // Nothing picked: the split cuts every (unlocked) track.
    state.clearSelection();
    state.splitAtPlayhead();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 2);

    // Undo walks back the split, then the padlock.
    state.undo();
    state.undo();
    QVERIFY(!state.isTrackLocked(1));
    state.selectClip(1, 0);
    QCOMPARE(state.selectedTrack(), 1);
}

// As CapCut: with a clip picked under the playhead, Split (S) cuts that clip and leaves the other
// tracks whole.
void EditorStateTest::splitCutsOnlyThePickedClips()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);

    state.selectClip(1, 0);
    state.splitAtPlayhead();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 1);

    state.undo();
    state.clearSelection();
    state.splitAtPlayhead();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 2);
}

// CapCut's select-right / select-left tools: the clicked clip and everything after (or before)
// it on every track, but nothing on a locked one.
void EditorStateTest::selectToTheRightAndLeftTakeEveryTrack()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.tracks().clear();
    for (const QString &id : {QStringLiteral("t1"), QStringLiteral("t2"), QStringLiteral("t3")}) {
        drift::Track track{.type = drift::TrackType::Shape};
        track.id = id;
        project.tracks().append(track);
    }
    const auto at = [](const QString &id, double start, double length) {
        drift::Clip clip = boxShape(id, QRectF(0, 0, 10, 10));
        clip.timelineStart = drift::secondsToUs(start);
        clip.timelineDuration = drift::secondsToUs(length);
        clip.srcOut = clip.timelineDuration;
        return clip;
    };
    project.tracks()[0].clips = {at(QStringLiteral("x"), 0, 2), at(QStringLiteral("y"), 3, 2)};
    project.tracks()[1].clips = {at(QStringLiteral("z"), 1, 3)};
    project.tracks()[2].clips = {at(QStringLiteral("w"), 6, 1)};

    state.selectClipsFrom(1, 0, true); // from z (starts at 1): z, y, w
    QCOMPARE(state.m_selection.size(), 3);
    QCOMPARE(state.selectedTrack(), 1);
    QCOMPARE(state.selectedClip(), 0);

    state.selectClipsFrom(0, 0, false); // up to x (ends at 2): x only
    QCOMPARE(state.m_selection.size(), 1);

    state.selectClipsFrom(0, 1, false); // up to y (ends at 5): x, y, z
    QCOMPARE(state.m_selection.size(), 3);

    state.setTrackLocked(2, true);
    state.selectClipsFrom(0, 0, true); // from x: everything but the locked w
    QCOMPARE(state.m_selection.size(), 3);
}

// Any picture goes on any picture track (CapCut): a video now lands on a graphic track too.
void EditorStateTest::videoFitsAGraphicTrack()
{
    drift::Track graphic{.type = drift::TrackType::Shape};
    QVERIFY(graphic.allowsClipType(drift::ClipType::Video));
    QVERIFY(graphic.allowsClipType(drift::ClipType::Image));
    QVERIFY(!graphic.allowsClipType(drift::ClipType::Audio));
    QVERIFY(graphic.isPictureTrack());
    QVERIFY(graphic.carriesSound());
    drift::Track audio{.type = drift::TrackType::Audio};
    QVERIFY(!audio.allowsClipType(drift::ClipType::Video));
    QVERIFY(!audio.allowsClipType(drift::ClipType::Image));
}

// Video > Mask edits a clip's masks without leaving the clip: adding one keeps the clip
// selected and focuses the new mask, the keyframe rows reach the focused one, and removing a
// mask keeps the clip selected.
void EditorStateTest::masksAreEditedInPlaceOnTheClip()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.setResolution(1920, 1080);
    project.tracks().clear();
    drift::Track track{.type = drift::TrackType::Video};
    track.id = QStringLiteral("v1");
    drift::Clip photo;
    photo.id = QStringLiteral("photo");
    photo.type = drift::ClipType::Image;
    photo.timelineDuration = drift::secondsToUs(5.0);
    photo.srcOut = photo.timelineDuration;
    track.clips.append(photo);
    project.tracks().append(track);

    const auto hostIndex = [&state]() {
        for (int t = 0; t < state.project()->tracks().size(); ++t) {
            const drift::Track &tr = state.project()->tracks().at(t);
            for (int c = 0; c < tr.clips.size(); ++c) {
                if (tr.clips.at(c).id == QStringLiteral("photo"))
                    return QPair<int, int>(t, c);
            }
        }
        return QPair<int, int>(-1, -1);
    };

    const QString first = state.addMaskToClipInPlace(0, 0, QStringLiteral("ellipse"));
    QVERIFY(!first.isEmpty());
    QCOMPARE(state.focusedMask(), first);
    {
        const auto selected = qMakePair(state.selectedTrack(), state.selectedClip());
        QCOMPARE(selected, hostIndex());
    }

    auto host = hostIndex();
    const QString second = state.addMaskToClipInPlace(host.first, host.second, QStringLiteral("pen"));
    QVERIFY(!second.isEmpty() && second != first);
    QCOMPARE(state.focusedMask(), second);
    host = hostIndex();
    QVariantList masks = state.linkedMaskClips(host.first, host.second);
    QCOMPARE(masks.size(), 2);

    // The selected clip's "mask" is the focused one: the pen, a smooth freeform.
    QVariantMap mask = state.selectedClipData().value(QStringLiteral("mask")).toMap();
    QCOMPARE(mask.value(QStringLiteral("shape")).toString(), QStringLiteral("freeform"));
    QVERIFY(mask.value(QStringLiteral("smooth")).toBool());
    state.setFocusedMask(first);
    mask = state.selectedClipData().value(QStringLiteral("mask")).toMap();
    QCOMPARE(mask.value(QStringLiteral("shape")).toString(), QStringLiteral("ellipse"));

    // A point added and one removed on the pen.
    QVariantMap penRef;
    for (const QVariant &m : masks) {
        if (m.toMap().value(QStringLiteral("id")).toString() == second)
            penRef = m.toMap();
    }
    const int penTrack = penRef.value(QStringLiteral("track")).toInt();
    const int penClip = penRef.value(QStringLiteral("index")).toInt();
    const int before = state.project()->tracks().at(penTrack).clips.at(penClip).mask.points.size();
    state.insertMaskPoint(penTrack, penClip, 1, 0.5, 0.1);
    QCOMPARE(state.project()->tracks().at(penTrack).clips.at(penClip).mask.points.size(), before + 1);
    state.removeMaskPoint(penTrack, penClip, 0);
    QCOMPARE(state.project()->tracks().at(penTrack).clips.at(penClip).mask.points.size(), before);

    // Removing the pen keeps the photo selected.
    state.removeLinkedMask(penTrack, penClip);
    host = hostIndex();
    QCOMPARE(state.linkedMaskClips(host.first, host.second).size(), 1);
    const auto selectedAfter = qMakePair(state.selectedTrack(), state.selectedClip());
    QCOMPARE(selectedAfter, host);
}

// Sony Vegas' automatic crossfade: a side overlap of up to half the shorter clip stays and
// becomes a dissolve as long as the overlap; a deeper one is pushed clear as before.
void EditorStateTest::draggingAnEdgeOverANeighbourMakesADissolve()
{
    AssetLibrary library;
    AppController state(&library);
    state.setAutoCrossfade(true);
    state.setAllowClipOverlap(false);
    drift::Project &project = *state.project();
    project.tracks().clear();
    drift::Track track{.type = drift::TrackType::Shape};
    track.id = QStringLiteral("g");
    drift::Clip a = boxShape(QStringLiteral("a"), QRectF(0, 0, 10, 10));
    drift::Clip b = boxShape(QStringLiteral("b"), QRectF(0, 0, 10, 10));
    b.timelineStart = drift::secondsToUs(6.0);
    track.clips = {a, b};
    project.tracks().append(track);

    state.moveClip(0, 1, 4.0); // b's head runs 1 s over a's tail
    const drift::Track &after = state.project()->tracks().at(0);
    QCOMPARE(after.clips.at(1).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(after.transitions.size(), 1);
    QCOMPARE(after.transitions.at(0).fromClipId, QStringLiteral("a"));
    QCOMPARE(after.transitions.at(0).toClipId, QStringLiteral("b"));
    QCOMPARE(after.transitions.at(0).kindId, QStringLiteral("crossfade"));
    QCOMPARE(after.transitions.at(0).durationUs, drift::secondsToUs(1.0));

    // 4 s over a 5 s clip: dropped on it, not a fade. As in CapCut it goes in before a (it landed
    // before a's middle) and a moves right to make room.
    state.moveClip(0, 1, 1.0);
    const drift::Track &deep = state.project()->tracks().at(0);
    QCOMPARE(deep.clips.at(1).timelineStart, drift::TimeUs(0));
    QVERIFY(deep.clips.at(0).timelineStart >= deep.clips.at(1).timelineEnd());
    state.undo(); // back to b over a's tail, with its fade

    // Off: an edge overlap is pushed clear too, and no fade is made.
    state.moveClip(0, 1, 8.0); // apart: the old fade goes
    QCOMPARE(state.project()->tracks().at(0).transitions.size(), 0);
    state.setAutoCrossfade(false);
    state.moveClip(0, 1, 4.0);
    const drift::Track &off = state.project()->tracks().at(0);
    QVERIFY(off.clips.at(1).timelineStart >= off.clips.at(0).timelineEnd());
    QCOMPARE(off.transitions.size(), 0);
    state.setAutoCrossfade(true);
}

// Missing media, as Premiere relinks it: two files whose folder was moved. Finding one points
// its asset and clips at the new place and finds the other one there too, in one undo step.
// An adjustment layer's masks: adding one focuses it, the Masks tab and "mask.<key>" keyframes
// then edit that one, the others keep theirs, and removing re-focuses a neighbour.
void EditorStateTest::adjustmentLayerMaskStackIsEditedByFocus()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.tracks().clear();
    drift::Track track{.type = drift::TrackType::Adjustment};
    drift::Clip layer;
    layer.id = QStringLiteral("adj");
    layer.type = drift::ClipType::Adjustment;
    layer.adjustmentKind = drift::AdjustmentKind::VideoEffects;
    layer.timelineDuration = drift::secondsToUs(4.0);
    track.clips.append(layer);
    project.tracks().append(track);
    state.selectClip(0, 0);

    QVERIFY(state.addLayerMask(0, 0, QStringLiteral("ellipse")));
    QVERIFY(state.addLayerMask(0, 0, QStringLiteral("gradient")));
    const drift::Clip &clip = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(clip.mask.shape, drift::MaskShape::Ellipse);
    QCOMPARE(clip.extraMasks.size(), 1);
    QCOMPARE(clip.maskFocus, 1);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("layerMasks")).toList().size(), 2);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("mask")).toMap().value(QStringLiteral("shape")).toString(),
             QStringLiteral("gradient"));

    // A key on "mask.x" lands on the focused (second) mask only.
    state.setClipKeyframe(0, 0, QStringLiteral("mask.x"), 1.0, 0.25);
    QVERIFY(state.project()->tracks().at(0).clips.at(0).extraMasks.constFirst().keyframes.contains(QStringLiteral("x")));
    QVERIFY(!state.project()->tracks().at(0).clips.at(0).mask.keyframes.contains(QStringLiteral("x")));

    state.setLayerMaskFocus(0, 0, 0);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("mask")).toMap().value(QStringLiteral("shape")).toString(),
             QStringLiteral("ellipse"));

    QVERIFY(state.removeLayerMask(0, 0, 0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).mask.shape, drift::MaskShape::LinearGradient);
    QVERIFY(state.project()->tracks().at(0).clips.at(0).extraMasks.isEmpty());

    // Undo brings the removed mask back.
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).extraMasks.size(), 1);
}

// Importing a .cube copies it into the LUT library (once, however often it is imported), a broken
// file is refused with a reason, and a LUT a project names but nobody has is reported missing.
void EditorStateTest::importedLutGoesToTheLibraryAndBrokenOnesAreRefused()
{
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });
    QDir(AppController::lutLibraryDir()).removeRecursively();

    AssetLibrary library;
    AppController state(&library);
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString good = QDir(dir.path()).filePath(QStringLiteral("Mi look.cube"));
    {
        QFile f(good);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("TITLE \"Mi look\"\nLUT_1D_SIZE 2\n0 0 0\n1 1 1\n");
    }
    const QString broken = QDir(dir.path()).filePath(QStringLiteral("roto.cube"));
    {
        QFile f(broken);
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("LUT_3D_SIZE 4\n0 0 0\n");
    }

    QSignalSpy changed(&state, &AppController::lutLibraryChanged);
    const QVariantMap first = state.importLut(QUrl::fromLocalFile(good));
    QVERIFY2(first.value(QStringLiteral("ok")).toBool(), qPrintable(first.value(QStringLiteral("error")).toString()));
    const QString copy = first.value(QStringLiteral("path")).toString();
    QVERIFY(copy.startsWith(AppController::lutLibraryDir()));
    QVERIFY(QFileInfo::exists(copy));
    QCOMPARE(changed.count(), 1);
    // The same file again reuses the copy.
    QCOMPARE(state.importLut(QUrl::fromLocalFile(good)).value(QStringLiteral("path")).toString(), copy);

    bool listed = false;
    for (const QVariant &entry : state.lutLibrary()) {
        const QVariantMap m = entry.toMap();
        if (m.value(QStringLiteral("path")).toString() == copy)
            listed = !m.value(QStringLiteral("factory")).toBool();
    }
    QVERIFY(listed);

    const QVariantMap refused = state.importLut(QUrl::fromLocalFile(broken));
    QVERIFY(!refused.value(QStringLiteral("ok")).toBool());
    QVERIFY(!refused.value(QStringLiteral("error")).toString().isEmpty());

    // The original can go: the project points at the library copy, which stays.
    QVERIFY(QFile::remove(good));
    QVERIFY(state.lutInfo(copy).value(QStringLiteral("ok")).toBool());
    const QVariantMap gone = state.lutInfo(QStringLiteral("C:/nadie/tiene/este.cube"));
    QVERIFY(gone.value(QStringLiteral("missing")).toBool());

    QVERIFY(state.removeImportedLut(copy));
    QVERIFY(!QFileInfo::exists(copy));
}

void EditorStateTest::missingMediaIsFoundWithItsNeighbours()
{
    AssetLibrary library;
    AppController state(&library);
    QTemporaryDir moved;
    QVERIFY(moved.isValid());
    const QString gone = QDir(moved.path()).filePath(QStringLiteral("old-folder-that-is-gone"));
    for (const QString &name : {QStringLiteral("a.png"), QStringLiteral("b.png")}) {
        QFile f(QDir(moved.path()).filePath(name));
        QVERIFY(f.open(QIODevice::WriteOnly));
        f.write("not really a png");
    }

    drift::Project &project = *state.project();
    project.tracks().clear();
    drift::MediaAsset a;
    a.name = QStringLiteral("a.png");
    a.path = gone + QStringLiteral("/a.png");
    a.kind = drift::MediaKind::Image;
    const QString idA = project.addAsset(a);
    drift::MediaAsset b = a;
    b.id.clear();
    b.name = QStringLiteral("b.png");
    b.path = gone + QStringLiteral("/b.png");
    const QString idB = project.addAsset(b);
    drift::Track track{.type = drift::TrackType::Video};
    drift::Clip clip;
    clip.id = QStringLiteral("c");
    clip.type = drift::ClipType::Image;
    clip.assetId = idB;
    clip.path = b.path;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcOut = clip.timelineDuration;
    track.clips.append(clip);
    project.tracks().append(track);

    QCOMPARE(state.bin()->missingMedia().size(), 2);

    const int found = state.bin()->relinkMissing(
        idA, QUrl::fromLocalFile(QDir(moved.path()).filePath(QStringLiteral("a.png"))));
    QCOMPARE(found, 2);
    QCOMPARE(state.bin()->missingMedia().size(), 0);
    QCOMPARE(QFileInfo(state.project()->asset(idB)->path).fileName(), QStringLiteral("b.png"));
    QVERIFY(QFileInfo::exists(state.project()->asset(idB)->path));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).path, state.project()->asset(idB)->path);

    state.undo();
    QCOMPARE(state.bin()->missingMedia().size(), 2);

    // A folder search finds them by name, however deep.
    QCOMPARE(state.bin()->relinkMissingInFolder(QUrl::fromLocalFile(moved.path())), 2);
    QCOMPARE(state.bin()->missingMedia().size(), 0);
}

void EditorStateTest::transformTogetherWrapsTheSelection()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);
    state.setSelection({QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}},
                        QVariantMap{{QStringLiteral("track"), 1}, {QStringLiteral("clip"), 0}}});
    QVERIFY(state.canTransformSelectionTogether());
    state.triggerAction(QStringLiteral("transformTogether"));

    const QList<drift::Track> &tracks = state.project()->tracks();
    QCOMPARE(tracks.size(), 4);
    QVERIFY(tracks.at(0).isTransformLayer());
    QCOMPARE(tracks.at(0).spanEndTrackId, QStringLiteral("s2"));
    QCOMPARE(drift::transformSpanTrackIndexes(tracks, 0), (QList<int>{1, 2}));
    QCOMPARE(tracks.at(0).clips.size(), 1);
    QCOMPARE(tracks.at(0).clips.at(0).timelineDuration, drift::secondsToUs(5.0));
    QCOMPARE(state.selectedTrack(), 0);
    QCOMPARE(state.selectedClip(), 0);

    // The child reports its layer, and Shift+G walks up to it.
    const QVariantList parents = state.clipAt(2, 0).value(QStringLiteral("transformParents")).toList();
    QCOMPARE(parents.size(), 1);
    QCOMPARE(parents.constFirst().toMap().value(QStringLiteral("track")).toInt(), 0);
    state.selectClip(2, 0);
    state.triggerAction(QStringLiteral("selectTransformLayer"));
    QCOMPARE(state.selectedTrack(), 0);
    state.selectTransformChildren(0, 0);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("id")).toString(), QStringLiteral("b"));

    state.undo();
    QCOMPARE(state.project()->tracks().size(), 3);
}

void EditorStateTest::transformLayerParentsPreviewBoxes()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);
    state.addTransformLayerAbove(0);
    drift::Clip &layer = state.project()->tracks()[0].clips[0];
    layer.transformX.setKeyframe(0, 50.0);
    layer.transformY.setKeyframe(0, 20.0);

    const QVariantMap child = previewBoxFor(state, QStringLiteral("a"));
    QVERIFY(child.value(QStringLiteral("parentActive")).toBool());
    QVERIFY(child.value(QStringLiteral("parentAffine")).toBool());
    // The box stays in the child's own pixels; the parent carries the offset.
    QCOMPARE(child.value(QStringLiteral("x")).toDouble(), 100.0);
    QCOMPARE(state.preview()->mapFromClipSpace(child, 100, 100), QPointF(150, 120));
    const QVariantList quad = child.value(QStringLiteral("quad")).toList();
    QCOMPARE(quad.size(), 4);
    QCOMPARE(quad.at(0).toPointF(), QPointF(150, 120));
    QVERIFY(!previewBoxFor(state, QStringLiteral("b")).value(QStringLiteral("parentActive")).toBool());

    const QVariantMap frame = previewBoxFor(state, QStringLiteral("Transform"));
    QCOMPARE(frame.value(QStringLiteral("kind")).toString(), QStringLiteral("transform"));
    QCOMPARE(frame.value(QStringLiteral("childCount")).toInt(), 1);

    // Picking goes through the parent and never lands on the layer's own frame.
    QCOMPARE(state.preview()->clipAtCanvasPoint(160, 130).value(QStringLiteral("name")).toString(),
             QStringLiteral("a"));
    QVERIFY(state.preview()->clipAtCanvasPoint(110, 105).isEmpty());
}

void EditorStateTest::transformSpanOptionsAndValidation()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);
    state.addTransformTrack();
    QCOMPARE(state.project()->tracks().at(0).spanEndTrackId, QStringLiteral("s3"));

    QVariantList options = state.transformSpanOptions(0);
    QCOMPARE(options.size(), 3);
    QCOMPARE(options.at(0).toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("only"));
    QCOMPARE(options.at(1).toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("range"));
    QCOMPARE(options.at(2).toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("all"));
    QVERIFY(options.at(2).toMap().value(QStringLiteral("current")).toBool());

    QVERIFY(state.setTransformSpan(0, QStringLiteral("s1")));
    QCOMPARE(state.transformLayerCoverage(0).value(QStringLiteral("count")).toInt(), 1);
    QVERIFY(!state.setTransformSpan(0, QStringLiteral("nope")));
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).spanEndTrackId, QStringLiteral("s3"));

    // A nested layer over s2..s3 means the outer one cannot end at s2, cutting through it.
    state.addTransformLayerAbove(2);
    state.setTransformSpan(2, QStringLiteral("s3"));
    options = state.transformSpanOptions(0);
    QStringList ends;
    for (const QVariant &option : options)
        ends << option.toMap().value(QStringLiteral("endId")).toString();
    QCOMPARE(ends, (QStringList{QStringLiteral("s1"), QStringLiteral("s3")}));
    QVariantList inner;
    for (const QVariant &option : state.transformSpanOptions(2))
        inner << option.toMap().value(QStringLiteral("endId"));
    QCOMPARE(inner, (QVariantList{QStringLiteral("s2"), QStringLiteral("s3")}));
}

void EditorStateTest::transformLayerEntryPoints()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);
    state.addAdjustmentTrack(QStringLiteral("transform"));
    QVERIFY(state.project()->tracks().at(0).isTransformLayer());
    const QVariantMap track = state.tracks().at(0).toMap();
    QCOMPARE(track.value(QStringLiteral("adjustmentKind")).toString(), QStringLiteral("transform"));
    QCOMPARE(track.value(QStringLiteral("spanEndIndex")).toInt(), 3);
    QCOMPARE(state.tracks().at(2).toMap().value(QStringLiteral("transformCoveredBy")).toList(),
             QVariantList{0});

    // With nothing selected the toolbar entry covers everything below from the playhead.
    state.clearSelection();
    state.addTransformLayerForSelection();
    QVERIFY(state.project()->tracks().at(0).isTransformLayer());
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(1.0));

    // Effects and masks are refused on a transform layer.
    QVERIFY(!state.planAssetDrop(QStringLiteral("effect"), QStringLiteral("adjust.brightness"), 0, 1.0, -1)
                 .value(QStringLiteral("accepted")).toBool());

    // A transform clip moved onto a video row is refused, and so is a clip onto a layer.
    state.moveClipToTrack(0, 0, 3, 1.0);
    QVERIFY(state.project()->tracks().at(0).clips.size() == 1);
    state.moveClipToTrack(3, 0, 0, 1.0);
    QCOMPARE(state.project()->tracks().at(3).clips.size(), 1);
}

// Pasting a clip whose kind has no track mints one at the top, pushing the tracks an earlier clip
// of the same paste went to down a row; the selection used to point at the old positions.
void EditorStateTest::pasteSelectsWhatItPastedWhenATrackIsAdded()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTransformTracks(state);
    drift::Track text{.type = drift::TrackType::Text};
    drift::Clip caption;
    caption.id = QStringLiteral("caption");
    caption.type = drift::ClipType::Text;
    caption.timelineDuration = drift::secondsToUs(2.0);
    caption.srcOut = caption.timelineDuration;
    text.clips.append(caption);
    state.project()->tracks().append(text);
    state.project()->ensureTrackIds();

    state.setSelection({QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}},
                        QVariantMap{{QStringLiteral("track"), 3}, {QStringLiteral("clip"), 0}}});
    state.copySelection();
    state.removeTrack(3);
    state.setPlayheadSeconds(3.0);
    state.pasteAtPlayhead();

    const QVariantList selection = state.selection();
    QCOMPARE(selection.size(), 2);
    QSet<drift::ClipType> kinds;
    for (const QVariant &entry : selection) {
        const QVariantMap pair = entry.toMap();
        const drift::Clip &clip = state.project()->tracks()
                                      .at(pair.value(QStringLiteral("track")).toInt())
                                      .clips.at(pair.value(QStringLiteral("clip")).toInt());
        QVERIFY(clip.id != QStringLiteral("a") && clip.id != QStringLiteral("caption"));
        kinds.insert(clip.type);
    }
    QCOMPARE(kinds, (QSet<drift::ClipType>{drift::ClipType::Shape, drift::ClipType::Text}));
}

void EditorStateTest::compositeTabEditUndoesFromMain()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    state.makeCompositeFromSelection();
    const QString sequenceId = state.project()->tracks().at(0).clips.at(0).sequenceId;

    state.openCompositeClip(0, 0);
    QCOMPARE(state.activeSequenceId(), sequenceId);
    QCOMPARE(state.sequenceTabs().size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);

    // Content added past the composite's original end does not stretch the placed instance, but
    // it does raise how far that instance can be trimmed out.
    state.moveClip(0, 1, 20.0);
    const drift::Project &project = *state.project();
    QCOMPARE(project.sequenceDurationUs(sequenceId), drift::secondsToUs(25.0));
    const drift::Clip &instance = project.rootTracks().at(0).clips.at(0);
    QCOMPARE(instance.timelineDuration, drift::secondsToUs(14.0));
    QCOMPARE(drift::sourceDurationForClip(project, instance), drift::secondsToUs(25.0));
    QCOMPARE(project.asset(instance.assetId)->durationUs, drift::secondsToUs(25.0));

    // Undoing that edit from the main timeline takes you back into the tab it was made in.
    state.openSequence(QString());
    QVERIFY(state.activeSequenceId().isEmpty());
    state.undo();
    QCOMPARE(state.activeSequenceId(), sequenceId);
    QCOMPARE(state.project()->sequenceDurationUs(sequenceId), drift::secondsToUs(14.0));
    QCOMPARE(state.sequenceTabs().size(), 1);

    // Composites cannot be placed inside a composite.
    QVERIFY(!state.trackAcceptsKind(0, QStringLiteral("composite")));

    state.closeSequenceTab(sequenceId);
    QVERIFY(state.activeSequenceId().isEmpty());
    QVERIFY(state.sequenceTabs().isEmpty());
}

void EditorStateTest::compositeSeparateAudioAndRemoval()
{
    AssetLibrary library;
    AppController state(&library);
    setUpTwoClipSelection(library, state);
    state.makeCompositeFromSelection();
    const drift::Clip composite = state.project()->tracks().at(0).clips.at(0);

    state.selectClip(0, 0);
    QVERIFY(state.canSeparateAudioSelection());
    state.separateAudioFromSelection();
    const drift::Project &project = *state.project();
    const drift::Clip *audio = nullptr;
    for (const drift::Track &track : project.tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Audio)
                audio = &clip;
        }
    }
    QVERIFY(audio);
    QCOMPARE(audio->sequenceId, composite.sequenceId);
    QVERIFY(!audio->linkId.isEmpty());

    // Removing the composite from the bin takes its instances, its sequence and its tab with it.
    state.openCompositeClip(0, 0);
    QCOMPARE(state.removeAssetsAndClips({composite.assetId}), 1);
    QVERIFY(state.activeSequenceId().isEmpty());
    QVERIFY(!state.project()->hasSequence(composite.sequenceId));
    QVERIFY(state.sequenceTabs().isEmpty());
}

void EditorStateTest::sourceFramingPreservesOriginalAndUndoes()
{
    QTemporaryFile file;
    QVERIFY(file.open());
    AssetLibrary library;
    AppController state(&library);
    state.project()->setResolution(1920, 1080);
    drift::MediaAsset asset;
    asset.kind = drift::MediaKind::Video;
    asset.path = file.fileName();
    asset.width = 3840;
    asset.height = 2160;
    asset.durationUs = drift::secondsToUs(10);
    const QString id = state.project()->addAsset(asset);
    library.syncToProject();
    QVERIFY(state.bin()->saveEdit(0, 2, 8, 0.25, 0.25, 0.5, 0.5));
    QCOMPARE(state.project()->asset(id)->path, asset.path);
    QCOMPARE(state.project()->asset(id)->width, 3840);
    state.addClipFromAssetAt(0, 0, 0);
    const auto clip = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(clip.sourceFrame, QRectF(0.25, 0.25, 0.5, 0.5));
    QCOMPARE(clip.srcIn, drift::secondsToUs(2));
    QCOMPARE(clip.srcOut, drift::secondsToUs(8));
    QCOMPARE(clip.timelineDuration, drift::secondsToUs(6));
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("sourceWidth")).toInt(), 3840);
    QVERIFY(state.setClipSourceFrame(clip.id, 0, 0, 1, 1));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).sourceFrame, QRectF(0, 0, 1, 1));
    QCOMPARE(state.project()->asset(id)->sourceFrame, clip.sourceFrame);
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).sourceFrame, clip.sourceFrame);
    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).sourceFrame, QRectF(0, 0, 1, 1));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).path, asset.path);
    QVERIFY(!state.setClipSourceFrame(QStringLiteral("deleted"), 0, 0, 1, 1));

    auto &unlaid = state.project()->tracks()[0].clips[0];
    unlaid.transformW = {};
    unlaid.transformH = {};
    QVERIFY(state.setClipSourceFrame(clip.id, 0.25, 0.25, 0.5, 0.5));
    QVERIFY(state.project()->tracks().at(0).clips.at(0).transformW.isEmpty());
    QVERIFY(state.project()->tracks().at(0).clips.at(0).transformH.isEmpty());
}

void EditorStateTest::undoLibraryClipDropOntoExistingTrack()
{
    AssetLibrary library;
    AppController state(&library);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/nonexistent/clip.mp4");
    asset.durationUs = drift::secondsToUs(5.0);
    state.project()->addAsset(asset);
    library.syncToProject();
    QCOMPARE(library.count(), 1);

    QCOMPARE(state.tracks().size(), 1);
    QVERIFY(state.project()->tracks().at(0).clips.isEmpty());

    state.addClipFromAssetAt(0, 0, 1.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QVERIFY(state.undoAvailable());

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QVERIFY(state.redoAvailable());

    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
}

// CapCut/Filmora: a clip dropped into a gap shorter than itself lands there and the rest of the
// track moves right; it used to jump past the next clip (off screen) and the drop looked ignored.
void EditorStateTest::libraryDropIntoShortGapPushesTheRest()
{
    AssetLibrary library;
    AppController state(&library);
    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/nonexistent/clip.mp4");
    asset.durationUs = drift::secondsToUs(5.0);
    state.project()->addAsset(asset);
    library.syncToProject();
    state.setSnapEnabled(false);
    state.addClipFromAssetAt(0, 0, 0.0); // 0-5
    state.addClipFromAssetAt(0, 0, 7.0); // 7-12, a 2 s gap before it

    state.addClipFromAssetAt(0, 0, 5.0);
    const drift::Track &track = state.project()->tracks().at(0);
    QCOMPARE(track.clips.size(), 3);
    QCOMPARE(track.clips.at(2).timelineStart, drift::secondsToUs(5.0));
    QCOMPARE(track.clips.at(1).timelineStart, drift::secondsToUs(10.0));

    // A gap that is big enough is left alone.
    state.addClipFromAssetAt(0, 0, 20.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(10.0));
}

// CapCut: a clip dragged between two clips with no gap goes in between (before or after the clip
// it lands on, by which half) and the rest of the track moves right by its length.
void EditorStateTest::movingAClipOntoOthersOpensRoom()
{
    AssetLibrary library;
    AppController state(&library);
    const auto addAsset = [&](const QString &name, double seconds) {
        drift::MediaAsset asset;
        asset.name = name;
        asset.kind = drift::MediaKind::Video;
        asset.path = QStringLiteral("/nonexistent/") + name;
        asset.durationUs = drift::secondsToUs(seconds);
        state.project()->addAsset(asset);
        library.syncToProject();
        return library.count() - 1;
    };
    const int five = addAsset(QStringLiteral("five.mp4"), 5.0);
    const int three = addAsset(QStringLiteral("three.mp4"), 3.0);
    state.setSnapEnabled(false);
    state.setRippleEnabled(false);
    state.addClipFromAssetAt(five, 0, 0.0);   // A 0-5
    state.addClipFromAssetAt(five, 0, 5.0);   // B 5-10
    state.addClipFromAssetAt(three, 0, 12.0); // C 12-15
    const auto startOf = [&](const QString &name) {
        for (const drift::Clip &clip : state.project()->tracks().at(0).clips) {
            if (clip.name == name && (name != QStringLiteral("five.mp4") || clip.timelineStart >= 0))
                return clip.timelineStart;
        }
        return drift::TimeUs(-1);
    };
    QCOMPARE(startOf(QStringLiteral("three.mp4")), drift::secondsToUs(12.0));

    // While C is still being dragged the timeline already shows where it lands and B sliding over.
    const drift::Track &beforeMove = state.project()->tracks().at(0);
    const QString idB = beforeMove.clips.at(1).id;
    const QVariantMap room = state.moveRoomPreview(beforeMove.clips.at(2).id, 0, 4.0);
    QCOMPARE(room.value(QStringLiteral("start")).toDouble(), 5.0);
    QCOMPARE(room.value(QStringLiteral("ids")).toStringList(), QStringList{idB});
    QCOMPARE(room.value(QStringLiteral("delta")).toDouble(), 3.0);
    // Dropped in the empty space after C, nothing has to move.
    QVERIFY(state.moveRoomPreview(beforeMove.clips.at(2).id, 0, 20.0).value(QStringLiteral("ids"))
                .toStringList().isEmpty());

    // C dropped at 4 s: past A's middle, so it goes in after A and B moves to 8 s.
    state.moveClip(0, 2, 4.0);
    const drift::Track &track = state.project()->tracks().at(0);
    QList<drift::TimeUs> starts;
    for (const drift::Clip &clip : track.clips)
        starts.append(clip.timelineStart);
    std::sort(starts.begin(), starts.end());
    QCOMPARE(starts, (QList<drift::TimeUs>{0, drift::secondsToUs(5.0), drift::secondsToUs(8.0)}));
    QCOMPARE(startOf(QStringLiteral("three.mp4")), drift::secondsToUs(5.0));
}

void EditorStateTest::undoTrackMute()
{
    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.trackMuted(0));
    state.setTrackMuted(0, true);
    QVERIFY(state.trackMuted(0));
    QVERIFY(state.undoAvailable());
    state.undo();
    QVERIFY(!state.trackMuted(0));
}

void EditorStateTest::undoBookmarkAdd()
{
    AssetLibrary library;
    AppController state(&library);
    QCOMPARE(state.bookmarks().size(), 0);
    state.addBookmark(1.5, QStringLiteral("Test"));
    QCOMPARE(state.bookmarks().size(), 1);
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.bookmarks().size(), 0);
}

void EditorStateTest::bookmarkNavigationAndToggle()
{
    AssetLibrary library;
    AppController state(&library);
    // Project duration follows the longest clip; without one the playhead clamps to 0.
    state.addTextClip(QStringLiteral("Pad"), 0.0);
    state.setClipDuration(0, 0, 10.0);

    state.addBookmark(1.0, QStringLiteral("A"));
    state.addBookmark(3.0, QStringLiteral("B"));
    state.addBookmark(5.0, QStringLiteral("C"));
    QCOMPARE(state.bookmarks().size(), 3);

    state.setPlayheadSeconds(2.0);
    state.goToNextBookmark();
    QCOMPARE(state.playheadSeconds(), 3.0);

    state.goToNextBookmark();
    QCOMPARE(state.playheadSeconds(), 5.0);

    // Wrap to the earliest mark.
    state.goToNextBookmark();
    QCOMPARE(state.playheadSeconds(), 1.0);

    state.goToPreviousBookmark();
    QCOMPARE(state.playheadSeconds(), 5.0);

    state.updateBookmark(1, 3.0, QStringLiteral("Bridge"));
    QCOMPARE(state.bookmarks().at(1).toMap().value(QStringLiteral("label")).toString(),
             QStringLiteral("Bridge"));

    // Toggle at an existing mark removes it; toggle elsewhere adds one.
    state.setPlayheadSeconds(3.0);
    state.toggleBookmarkAtPlayhead();
    QCOMPARE(state.bookmarks().size(), 2);

    state.setPlayheadSeconds(4.0);
    state.toggleBookmarkAtPlayhead();
    QCOMPARE(state.bookmarks().size(), 3);
}

void EditorStateTest::editPointNavigationWalksEveryClipEdge()
{
    AssetLibrary library;
    AppController state(&library);
    // Snapping would drag the clips below onto each other's edges as they are placed.
    state.setSnapEnabled(false);
    state.addAdjustmentClip(0.0, 4.0);   // edges at 0 and 4
    state.addAdjustmentClip(6.0, 3.0);   // edges at 6 and 9, with a gap from 4
    // On its own track: cut points are timeline-wide, not scoped to the selection.
    state.addTextClip(QStringLiteral("Title"), 12.0);   // edges at 12 and 17

    state.setPlayheadSeconds(0.0);
    for (double expected : {4.0, 6.0, 9.0, 12.0, 17.0}) {
        state.triggerAction(QStringLiteral("nextEdit"));
        QCOMPARE(state.playheadSeconds(), expected);
    }
    // Clamps at the last cut rather than wrapping the way the bookmark pair does.
    state.triggerAction(QStringLiteral("nextEdit"));
    QCOMPARE(state.playheadSeconds(), 17.0);

    for (double expected : {12.0, 9.0, 6.0, 4.0, 0.0}) {
        state.triggerAction(QStringLiteral("previousEdit"));
        QCOMPARE(state.playheadSeconds(), expected);
    }
    state.triggerAction(QStringLiteral("previousEdit"));
    QCOMPARE(state.playheadSeconds(), 0.0);

    state.setPlayheadSeconds(5.0);
    state.triggerAction(QStringLiteral("goToStart"));
    QCOMPARE(state.playheadSeconds(), 0.0);
}

void EditorStateTest::arrowKeysJogAndJumpThePlayhead()
{
    // Isolated from whatever the host has stored under shortcuts/.
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestArrowKeys"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("shortcuts"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
    });
    QSettings().remove(QStringLiteral("shortcuts"));

    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Pad"), 0.0);
    state.setClipDuration(0, 0, 30.0);

    QCOMPARE(state.shortcutFor(QStringLiteral("stepBack")), QStringLiteral("Left"));
    QCOMPARE(state.shortcutFor(QStringLiteral("stepForward")), QStringLiteral("Right"));
    QCOMPARE(state.shortcutFor(QStringLiteral("jumpBack")), QStringLiteral("Shift+Left"));
    QCOMPARE(state.shortcutFor(QStringLiteral("jumpForward")), QStringLiteral("Shift+Right"));
    QCOMPARE(state.shortcutFor(QStringLiteral("jumpBackFar")), QStringLiteral("Ctrl+Left"));
    QCOMPARE(state.shortcutFor(QStringLiteral("jumpForwardFar")), QStringLiteral("Ctrl+Right"));

    // What Main.qml's editor FocusScope does with an unaccepted arrow.
    const auto jog = [&state](int key, Qt::KeyboardModifiers mods) {
        const QString actionId = state.actionForArrowChord(key, mods);
        if (actionId.isEmpty())
            return false;
        state.triggerAction(actionId);
        return true;
    };

    state.setPlayheadSeconds(15.0);
    QVERIFY(jog(Qt::Key_Left, Qt::NoModifier));
    QVERIFY(state.playheadSeconds() < 15.0);
    state.setPlayheadSeconds(15.0);
    QVERIFY(jog(Qt::Key_Right, Qt::NoModifier));
    QVERIFY(state.playheadSeconds() > 15.0);

    state.setPlayheadSeconds(15.0);
    QVERIFY(jog(Qt::Key_Left, Qt::ShiftModifier));
    QCOMPARE(state.playheadSeconds(), 14.0);
    QVERIFY(jog(Qt::Key_Right, Qt::ShiftModifier));
    QCOMPARE(state.playheadSeconds(), 15.0);

    QVERIFY(jog(Qt::Key_Left, Qt::ControlModifier));
    QCOMPARE(state.playheadSeconds(), 5.0);
    QVERIFY(jog(Qt::Key_Right, Qt::ControlModifier));
    QCOMPARE(state.playheadSeconds(), 15.0);

    QVERIFY(!jog(Qt::Key_A, Qt::NoModifier));
    QCOMPARE(state.playheadSeconds(), 15.0);

    // Only the arrow chords are claimed here — everything else still belongs to the
    // ApplicationShortcut items, and answering for them would double-fire.
    QVERIFY(state.actionForArrowChord(Qt::Key_Home, Qt::NoModifier).isEmpty());
    QVERIFY(state.actionForArrowChord(Qt::Key_Up, Qt::AltModifier)
            == QStringLiteral("previousEdit"));
    QVERIFY(state.actionForArrowChord(Qt::Key_Left, Qt::AltModifier)
            == QStringLiteral("nudgeLeft"));
    // Nothing is bound to Meta+Left.
    QVERIFY(state.actionForArrowChord(Qt::Key_Left, Qt::MetaModifier).isEmpty());

    state.triggerAction(QStringLiteral("jumpBack"));
    QCOMPARE(state.playheadSeconds(), 14.0);
    state.triggerAction(QStringLiteral("jumpForwardFar"));
    QCOMPARE(state.playheadSeconds(), 24.0);
}

// The arrow-jog release moved stepBack/stepForward off Shift+Left/Right and handed
// those chords to the new jumpBack/jumpForward. "Reset shortcuts" writes every binding,
// so a great many installs carried the old pair in QSettings — which left two actions
// claiming Shift+Left, nothing on the bare arrows, and QHash order deciding which of the
// two answered.
void EditorStateTest::storedArrowShortcutsMigrateOntoTheNewJogLayout()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestShortcutMigration"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("shortcuts"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
    });

    const auto seed = [](const QHash<QString, QString> &values) {
        QSettings settings;
        settings.remove(QStringLiteral("shortcuts"));
        settings.beginGroup(QStringLiteral("shortcuts"));
        for (auto it = values.cbegin(); it != values.cend(); ++it)
            settings.setValue(it.key(), it.value());
        settings.endGroup();
        settings.sync();
    };

    AssetLibrary library;

    // What an install that had ever used "Reset shortcuts" looked like before the move.
    seed({{QStringLiteral("stepBack"), QStringLiteral("Shift+Left")},
          {QStringLiteral("stepForward"), QStringLiteral("Shift+Right")},
          {QStringLiteral("playPause"), QStringLiteral("Space")}});
    {
        AppController state(&library);
        QCOMPARE(state.shortcutFor(QStringLiteral("stepBack")), QStringLiteral("Left"));
        QCOMPARE(state.shortcutFor(QStringLiteral("stepForward")), QStringLiteral("Right"));
        QCOMPARE(state.shortcutFor(QStringLiteral("jumpBack")), QStringLiteral("Shift+Left"));
        QCOMPARE(state.shortcutFor(QStringLiteral("jumpForward")), QStringLiteral("Shift+Right"));
        QCOMPARE(state.actionForArrowChord(Qt::Key_Left, Qt::NoModifier),
                 QStringLiteral("stepBack"));
        QCOMPARE(state.actionForArrowChord(Qt::Key_Left, Qt::ShiftModifier),
                 QStringLiteral("jumpBack"));
        // Stamped, so the next launch leaves the (now deliberate) bindings alone.
        QSettings settings;
        settings.beginGroup(QStringLiteral("shortcuts"));
        QCOMPARE(settings.value(QStringLiteral("schemaVersion")).toInt(), 1);
        settings.endGroup();
    }

    // A deliberate rebinding of the same action is not the superseded default, so it
    // survives untouched.
    seed({{QStringLiteral("stepBack"), QStringLiteral("Ctrl+Shift+Left")}});
    {
        AppController state(&library);
        QCOMPARE(state.shortcutFor(QStringLiteral("stepBack")),
                 QStringLiteral("Ctrl+Shift+Left"));
        QCOMPARE(state.actionForArrowChord(Qt::Key_Left, Qt::ControlModifier | Qt::ShiftModifier),
                 QStringLiteral("stepBack"));
    }

    // A stored binding that now clashes with someone else's default keeps the chord;
    // the default that would have duplicated it is dropped rather than left to race it.
    seed({{QStringLiteral("nudgeLeft"), QStringLiteral("Left")}});
    {
        AppController state(&library);
        QCOMPARE(state.shortcutFor(QStringLiteral("nudgeLeft")), QStringLiteral("Left"));
        QCOMPARE(state.actionForArrowChord(Qt::Key_Left, Qt::NoModifier),
                 QStringLiteral("nudgeLeft"));
        QVERIFY(state.shortcutFor(QStringLiteral("stepBack")).isEmpty());
        // Nothing else was disturbed.
        QCOMPARE(state.shortcutFor(QStringLiteral("stepForward")), QStringLiteral("Right"));
    }
}

void EditorStateTest::splitLeftRightUndoRestoresTheDiscardedHalf()
{
    AssetLibrary library;
    AppController state(&library);
    state.addAdjustmentClip(0.0, 10.0);

    const drift::Clip original = state.project()->tracks().at(0).clips.at(0);

    state.splitClipLeftAt(0, 0, 4.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(6.0));

    // Regression: the undo snapshot used to alias the very clip it was meant to preserve.
    // Project's QLists are copy-on-write, and the Track&/Clip& references were taken before
    // the copy, so the split wrote straight through into `before` and undo did nothing.
    state.undo();
    {
        const drift::Clip &restored = state.project()->tracks().at(0).clips.at(0);
        QCOMPARE(restored.timelineStart, original.timelineStart);
        QCOMPARE(restored.timelineDuration, original.timelineDuration);
        QCOMPARE(restored.srcIn, original.srcIn);
        QCOMPARE(restored.srcOut, original.srcOut);
    }

    state.splitClipRightAt(0, 0, 4.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(4.0));

    state.undo();
    {
        const drift::Clip &restored = state.project()->tracks().at(0).clips.at(0);
        QCOMPARE(restored.timelineStart, original.timelineStart);
        QCOMPARE(restored.timelineDuration, original.timelineDuration);
        QCOMPARE(restored.srcIn, original.srcIn);
        QCOMPARE(restored.srcOut, original.srcOut);
    }
}

void EditorStateTest::deleteLeftRightActionsCutAtThePlayhead()
{
    AssetLibrary library;
    AppController state(&library);
    state.addAdjustmentClip(0.0, 10.0);
    state.addAdjustmentClip(10.0, 5.0);

    state.selectClip(0, 0);
    state.setRippleEnabled(false);
    state.setPlayheadSeconds(4.0);
    state.triggerAction(QStringLiteral("deleteLeft"));

    // Without ripple the surviving half stays where it sits and leaves a gap behind it.
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(6.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(10.0));

    state.undo();

    // With ripple on it slides back to where the discarded head began, dragging followers.
    // The dead splitSelectedClipLeft carried its own copy of the split and missed this.
    state.setRippleEnabled(true);
    state.setPlayheadSeconds(4.0);
    state.triggerAction(QStringLiteral("deleteLeft"));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(6.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(6.0));

    state.undo();

    // deleteRight keeps the head and pulls the follower up by what it dropped.
    state.setPlayheadSeconds(4.0);
    state.triggerAction(QStringLiteral("deleteRight"));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(4.0));
}

// Windows fills QScreen::refreshRate() from GetDeviceCaps(VREFRESH), which answers 0 or 1 for
// "the adapter's default mode". Taking 1 Hz at face value gives the preview a one-second
// presentation lead and a two-second backstop timer, which is worse than no rate at all: with
// none, requestFrameForPresentation aims at now and the timer runs at the frame interval.
void EditorStateTest::displayRefreshRateIgnoresDriverPlaceholders()
{
    AssetLibrary library;
    AppController state(&library);
    PlaybackEngine *playback = state.playback();

    QCOMPARE(playback->displayRefreshRate(), 0.0);

    playback->setDisplayRefreshRate(60.0);
    QCOMPARE(playback->displayRefreshRate(), 60.0);

    for (double placeholder : {0.0, 1.0, -1.0}) {
        playback->setDisplayRefreshRate(placeholder);
        QCOMPARE(playback->displayRefreshRate(), 0.0);
        playback->setDisplayRefreshRate(60.0);
    }

    // A real panel that is not 60: 48 Hz on battery, 240 on a gaming display.
    playback->setDisplayRefreshRate(47.95);
    QCOMPARE(playback->displayRefreshRate(), 47.95);
    playback->setDisplayRefreshRate(240.0);
    QCOMPARE(playback->displayRefreshRate(), 240.0);
}

void EditorStateTest::playbackRateStepsThroughTheOfferedRates()
{
    AssetLibrary library;
    AppController state(&library);
    PlaybackEngine *playback = state.playback();

    QCOMPARE(playback->playbackRate(), 1.0);

    for (double expected : {1.5, 2.0, 4.0}) {
        playback->stepPlaybackRate(1);
        QCOMPARE(playback->playbackRate(), expected);
    }
    // Clamps at the top: a held-down key must not wrap 4x round to the slowest rate.
    playback->stepPlaybackRate(1);
    QCOMPARE(playback->playbackRate(), 4.0);

    for (double expected : {2.0, 1.5, 1.0, 0.5, 0.25}) {
        playback->stepPlaybackRate(-1);
        QCOMPARE(playback->playbackRate(), expected);
    }
    playback->stepPlaybackRate(-1);
    QCOMPARE(playback->playbackRate(), 0.25);

    playback->stepPlaybackRate(0);
    QCOMPARE(playback->playbackRate(), 0.25);
}

void EditorStateTest::workAreaMarkClearAndUndo()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Pad"), 0.0);
    state.setClipDuration(0, 0, 10.0);

    QVERIFY(!state.workAreaActive());

    state.setPlayheadSeconds(2.0);
    state.markWorkAreaIn();
    QVERIFY(state.workAreaInSeconds() >= 0);
    QVERIFY(!state.workAreaActive());

    state.setPlayheadSeconds(6.0);
    state.markWorkAreaOut();
    QVERIFY(state.workAreaActive());
    QCOMPARE(state.workAreaInSeconds(), 2.0);
    QCOMPARE(state.workAreaOutSeconds(), 6.0);

    state.goToWorkAreaIn();
    QCOMPARE(state.playheadSeconds(), 2.0);
    state.goToWorkAreaOut();
    QCOMPARE(state.playheadSeconds(), 6.0);

    state.setLoopWorkAreaEnabled(true);
    QVERIFY(state.loopWorkAreaEnabled());

    state.clearWorkArea();
    QVERIFY(!state.workAreaActive());
    QVERIFY(state.undoAvailable());
    state.undo();
    QVERIFY(state.workAreaActive());
}

void EditorStateTest::bookmarkSnapTarget()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(true);
    state.addBookmark(2.0, QStringLiteral("Snap me"));
    // Within the 150ms snap window of the bookmark.
    QCOMPARE(state.snapTime(2.05), 2.0);
}

void EditorStateTest::cancelledSessionKeepsWorkOfALeftOpenOne()
{
    // A caller that opened a session and failed before closing it (0.24: the keyframe diamond)
    // must not let the next Cancel undo everything done since.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    state.beginEditSession(QStringLiteral("left open"));
    state.setClipName(0, 0, QStringLiteral("Kept"));
    state.beginEditSession(QStringLiteral("Advanced text"));
    state.setClipName(0, 0, QStringLiteral("Cancelled"));
    state.endEditSession(false);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("name")).toString(), QStringLiteral("Kept"));
}

void EditorStateTest::renameClipAndAsset()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("name")).toString(), QStringLiteral("Hello"));

    state.setClipName(0, 0, QStringLiteral("Intro title"));
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("name")).toString(), QStringLiteral("Intro title"));
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("name")).toString(), QStringLiteral("Hello"));

    // Asset rename is independent of clip names that were copied at add time.
    // Seed a bin row through the project table the library is bound to.
    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-1");
    asset.name = QStringLiteral("clip.mp4");
    asset.path = QStringLiteral("/tmp/clip.mp4");
    asset.kind = drift::MediaKind::Video;
    state.project()->assets().insert(asset.id, asset);
    state.project()->assetOrder().append(asset.id);
    library.syncToProject();
    QCOMPARE(library.count(), 1);

    QVERIFY(state.renameAsset(0, QStringLiteral("A-roll")));
    QCOMPARE(library.assetAt(0).value(QStringLiteral("name")).toString(), QStringLiteral("A-roll"));
    // Existing timeline text clip is untouched.
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("name")).toString(), QStringLiteral("Hello"));
}

void EditorStateTest::createRenameAndDeleteBinFolder()
{
    AssetLibrary library;
    AppController state(&library);

    const QString id = state.bin()->createFolder(QStringLiteral("B-Roll"), QString());
    QVERIFY(!id.isEmpty());
    QCOMPARE(state.bin()->folderModel()->count(), 1);
    QCOMPARE(state.bin()->folderModel()->folderById(id).value(QStringLiteral("name")).toString(),
             QStringLiteral("B-Roll"));

    QVERIFY(state.bin()->renameFolder(id, QStringLiteral("A-Roll")));
    QCOMPARE(state.bin()->folderModel()->folderById(id).value(QStringLiteral("name")).toString(),
             QStringLiteral("A-Roll"));

    QVERIFY(state.bin()->deleteFolder(id));
    QCOMPARE(state.bin()->folderModel()->count(), 0);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.bin()->folderModel()->count(), 1);
    state.undo();
    QCOMPARE(state.bin()->folderModel()->folderById(id).value(QStringLiteral("name")).toString(),
             QStringLiteral("B-Roll"));
    state.undo();
    QCOMPARE(state.bin()->folderModel()->count(), 0);
}

void EditorStateTest::undoingBinFolderRenameEmitsDataChanged()
{
    AssetLibrary library;
    AppController state(&library);

    const QString id = state.bin()->createFolder(QStringLiteral("B-Roll"), QString());
    QVERIFY(state.bin()->renameFolder(id, QStringLiteral("A-Roll")));

    // Consumers bound to BinFolderModel (the breadcrumb, folder tiles) rely on dataChanged to
    // notice a rename that undo/redo reverted behind their backs — the row's own value changing
    // isn't enough if nothing signals that it did.
    QSignalSpy dataChangedSpy(state.bin()->folderModel(), &QAbstractItemModel::dataChanged);
    state.undo();
    QVERIFY(dataChangedSpy.count() >= 1);
    const QModelIndex changedIndex = state.bin()->folderModel()->index(state.bin()->folderModel()->indexOfId(id));
    bool sawNameRole = false;
    for (const QList<QVariant> &args : dataChangedSpy) {
        const QModelIndex topLeft = args.at(0).toModelIndex();
        const QList<int> roles = args.at(2).value<QList<int>>();
        if (topLeft == changedIndex && roles.contains(int(BinFolderListModel::NameRole)))
            sawNameRole = true;
    }
    QVERIFY(sawNameRole);
    QCOMPARE(state.bin()->folderModel()->folderById(id).value(QStringLiteral("name")).toString(),
             QStringLiteral("B-Roll"));
}

void EditorStateTest::importIntoDeletedFolderFallsBackToRoot()
{
    AssetLibrary library;
    AppController state(&library);

    const QString folderId = state.bin()->createFolder(QStringLiteral("Temp"), QString());
    library.setImportFolderId(folderId);
    // Mirrors a slow async import completing after its destination folder was deleted out from
    // under it — the captured id is stale by the time the placeholder row is created.
    QVERIFY(state.bin()->deleteFolder(folderId));

    QTemporaryFile file(QDir::tempPath() + QStringLiteral("/drift-import-XXXXXX.mp4"));
    QVERIFY(file.open());
    file.write("not a real media file");
    file.close();

    const QStringList ids = library.importLocalPaths({file.fileName()});
    QCOMPARE(ids.size(), 1);
    const int index = library.indexOfId(ids.first());
    QVERIFY(index >= 0);
    QCOMPARE(library.assetAt(index).value(QStringLiteral("folderId")).toString(), QString());

    // The probe this kicked off runs on a QtConcurrent worker thread that captures `library` by
    // raw pointer. Qt's queued-connection context-object safety only protects the case where the
    // object is destroyed after the worker has already posted its result; it does nothing if the
    // worker is still running and dereferences that pointer after `library` goes out of scope at
    // the end of this function. Wait for the probe to actually finish first.
    QTRY_VERIFY_WITH_TIMEOUT(!library.isImportPending(ids.first()), 5000);
}

void EditorStateTest::importUnreadableUrlReportsFailed()
{
    AssetLibrary library;
    AppController state(&library);

    // A dropped host path the sandbox cannot see used to land as a local URL, skip isFile(),
    // and toast "the format may be unsupported". Counting it as failed is what lets the UI
    // tell those two cases apart.
    QSignalSpy finished(&library, &AssetLibrary::importFinished);
    QVERIFY(library.importUrlsAsync(
        {QUrl::fromLocalFile(QStringLiteral("/no/such/drift-unreadable-import.mp4"))}));
    QVERIFY(finished.wait(5000));
    QCOMPARE(finished.size(), 1);
    QCOMPARE(finished.first().at(0).toInt(), 0);
    QCOMPARE(finished.first().at(1).toInt(), 1);
    QCOMPARE(library.count(), 0);
}

void EditorStateTest::importFolderMirrorsDirectoryTree()
{
    AssetLibrary library;
    AppController state(&library);

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QDir root(tempDir.path());
    QVERIFY(root.mkpath(QStringLiteral("SubA/SubB")));
    QVERIFY(root.mkpath(QStringLiteral("EmptyDir")));

    // Real 1x1 images, not placeholder bytes: a file that fails to probe is dropped from the bin
    // again, and the folder assertions below need the rows to still be there.
    auto writeMedia = [](const QString &path) {
        QImage image(1, 1, QImage::Format_RGB32);
        image.fill(Qt::black);
        QVERIFY(image.save(path));
    };
    writeMedia(root.filePath(QStringLiteral("root.png")));
    writeMedia(root.filePath(QStringLiteral("SubA/a.png")));
    writeMedia(root.filePath(QStringLiteral("SubA/SubB/b.png")));
    // A non-media sidecar file must be left out of the import.
    QFile notes(root.filePath(QStringLiteral("SubA/notes.txt")));
    QVERIFY(notes.open(QIODevice::WriteOnly));
    notes.write("not a real media file");
    notes.close();

    QSignalSpy finished(state.bin(), &MediaBinController::folderImportFinished);
    QVERIFY(state.bin()->importFolder(QUrl::fromLocalFile(tempDir.path())));
    QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 10000);
    // root, SubA, SubB, EmptyDir.
    QCOMPARE(finished.first().at(0).toInt(), 4);
    QCOMPARE(finished.first().at(1).toInt(), 3);
    // notes.txt, and nothing else.
    QCOMPARE(finished.first().at(2).toInt(), 1);
    QVERIFY(!finished.first().at(3).toBool());
    QCOMPARE(library.count(), 3);
    QCOMPARE(state.bin()->folderModel()->count(), 4);

    const QString rootFolderId = [&] {
        for (int i = 0; i < state.bin()->folderModel()->count(); ++i) {
            const QVariantMap folder = state.bin()->folderModel()->folderAt(i);
            if (folder.value(QStringLiteral("name")).toString() == root.dirName()
                && folder.value(QStringLiteral("parentId")).toString().isEmpty())
                return folder.value(QStringLiteral("id")).toString();
        }
        return QString();
    }();
    QVERIFY(!rootFolderId.isEmpty());

    auto folderNamed = [&](const QString &name, const QString &parentId) {
        for (int i = 0; i < state.bin()->folderModel()->count(); ++i) {
            const QVariantMap folder = state.bin()->folderModel()->folderAt(i);
            if (folder.value(QStringLiteral("name")).toString() == name
                && folder.value(QStringLiteral("parentId")).toString() == parentId)
                return folder.value(QStringLiteral("id")).toString();
        }
        return QString();
    };
    const QString subAId = folderNamed(QStringLiteral("SubA"), rootFolderId);
    QVERIFY(!subAId.isEmpty());
    const QString subBId = folderNamed(QStringLiteral("SubB"), subAId);
    QVERIFY(!subBId.isEmpty());
    QVERIFY(!folderNamed(QStringLiteral("EmptyDir"), rootFolderId).isEmpty());

    auto folderIdOfAsset = [&](const QString &fileName) {
        for (int i = 0; i < library.count(); ++i) {
            const QVariantMap asset = library.assetAt(i);
            if (QFileInfo(asset.value(QStringLiteral("path")).toString()).fileName() == fileName)
                return asset.value(QStringLiteral("folderId")).toString();
        }
        return QString(QStringLiteral("<not found>"));
    };
    QCOMPARE(folderIdOfAsset(QStringLiteral("root.png")), rootFolderId);
    QCOMPARE(folderIdOfAsset(QStringLiteral("a.png")), subAId);
    QCOMPARE(folderIdOfAsset(QStringLiteral("b.png")), subBId);

    // Import destination is left wherever the user was browsing (root), not inside the tree
    // this walk last populated.
    QCOMPARE(state.bin()->currentFolderId(), QString());

    // The probe this kicked off runs on a QtConcurrent worker thread that captures `library` by
    // raw pointer; wait for it to finish before the undo below tears the assets back down again.
    for (int i = 0; i < library.count(); ++i) {
        const QString id = library.assetIdAt(i);
        QTRY_VERIFY_WITH_TIMEOUT(!library.isImportPending(id), 5000);
    }

    // Marks the project dirty like any other bin folder mutation, or a close right after an
    // import silently drops the hierarchy with no prompt — but is not undoable: "undo" for a
    // folder import is deleting the folder by hand, the same as removing an imported asset.
    QVERIFY(state.projectFile()->hasUnsavedChanges());
    QVERIFY(!state.undoAvailable());
}

void EditorStateTest::importFolderMovesAlreadyImportedMediaIntoMirroredFolder()
{
    AssetLibrary library;
    AppController state(&library);

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QDir root(tempDir.path());
    QVERIFY(root.mkpath(QStringLiteral("SubA")));

    const QString filePath = root.filePath(QStringLiteral("SubA/a.png"));
    QImage image(1, 1, QImage::Format_RGB32);
    image.fill(Qt::black);
    QVERIFY(image.save(filePath));

    // The file is already in the bin — imported individually, at the root — before the folder
    // import ever runs.
    const QStringList preexistingIds = library.importLocalPaths({filePath});
    QCOMPARE(preexistingIds.size(), 1);
    const QString assetId = preexistingIds.first();
    QCOMPARE(library.assetAt(library.indexOfId(assetId)).value(QStringLiteral("folderId")).toString(),
             QString());

    QSignalSpy finished(state.bin(), &MediaBinController::folderImportFinished);
    QVERIFY(state.bin()->importFolder(QUrl::fromLocalFile(tempDir.path())));
    QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 10000);
    QCOMPARE(finished.first().at(1).toInt(), 1);
    QCOMPARE(library.count(), 1);

    // The mirrored SubA folder must actually contain the file, not sit empty while the count
    // above claims it was imported.
    QString subAId;
    for (int i = 0; i < state.bin()->folderModel()->count(); ++i) {
        const QVariantMap folder = state.bin()->folderModel()->folderAt(i);
        if (folder.value(QStringLiteral("name")).toString() == QStringLiteral("SubA"))
            subAId = folder.value(QStringLiteral("id")).toString();
    }
    QVERIFY(!subAId.isEmpty());
    QCOMPARE(library.assetAt(library.indexOfId(assetId)).value(QStringLiteral("folderId")).toString(),
             subAId);

    QTRY_VERIFY_WITH_TIMEOUT(!library.isImportPending(assetId), 5000);
}

void EditorStateTest::importFolderSkipsSymlinkCycles()
{
#ifdef Q_OS_WIN
    QSKIP("Symlink creation needs elevated privileges on Windows");
#endif
    AssetLibrary library;
    AppController state(&library);

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QDir root(tempDir.path());
    QVERIFY(root.mkpath(QStringLiteral("SubA")));

    // SubA/loop -> the temp dir itself, so recursing into it would walk back into root forever
    // without a visited-set guard.
    const QString linkPath = root.filePath(QStringLiteral("SubA/loop"));
    if (!QFile::link(tempDir.path(), linkPath))
        QSKIP("This filesystem does not support symlinks");

    // Hangs (or stack-overflows) here if the visited-set guard regresses — there is no bound on
    // the recursion otherwise, since the symlink always resolves back to an already-mirrored
    // directory.
    QSignalSpy finished(state.bin(), &MediaBinController::folderImportFinished);
    QVERIFY(state.bin()->importFolder(QUrl::fromLocalFile(tempDir.path())));
    QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 10000);
    // root and SubA only — the cycle back through the symlink is skipped, not re-descended.
    QCOMPARE(finished.first().at(0).toInt(), 2);
}

void EditorStateTest::importFolderStopsAtFileLimit()
{
    AssetLibrary library;
    AppController state(&library);

    QTemporaryDir tempDir;
    QVERIFY(tempDir.isValid());
    QDir root(tempDir.path());
    QVERIFY(root.mkpath(QStringLiteral("Deeper")));

    // Comfortably past the limit, and split across two directories so the walk has to stop
    // mid-tree rather than at a directory boundary.
    for (int i = 0; i < 400; ++i) {
        QFile file(root.filePath(QStringLiteral("root%1.mp4").arg(i)));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
    }
    for (int i = 0; i < 400; ++i) {
        QFile file(root.filePath(QStringLiteral("Deeper/deep%1.mp4").arg(i)));
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.close();
    }

    QSignalSpy finished(state.bin(), &MediaBinController::folderImportFinished);
    QVERIFY(state.bin()->importFolder(QUrl::fromLocalFile(tempDir.path())));
    QTRY_COMPARE_WITH_TIMEOUT(finished.count(), 1, 30000);
    QVERIFY(finished.first().at(3).toBool());
    QCOMPARE(finished.first().at(1).toInt(), 500);
    // Everything in the tree is media, so stopping early must not be reported as skipping.
    QCOMPARE(finished.first().at(2).toInt(), 0);

    // The probes these kicked off run on worker threads that capture `library` by raw pointer, so
    // they have to finish before teardown. None of the placeholder files is real media, so every
    // one of them fails to probe and drops its row again — draining the bin is the wait.
    QTRY_COMPARE_WITH_TIMEOUT(library.count(), 0, 60000);
}

void EditorStateTest::moveAssetToFolderAndUndo()
{
    AssetLibrary library;
    AppController state(&library);

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-1");
    asset.name = QStringLiteral("clip.mp4");
    asset.path = QStringLiteral("/tmp/clip.mp4");
    asset.kind = drift::MediaKind::Video;
    state.project()->assets().insert(asset.id, asset);
    state.project()->assetOrder().append(asset.id);
    library.syncToProject();
    QCOMPARE(library.count(), 1);

    const QString folderId = state.bin()->createFolder(QStringLiteral("B-Roll"), QString());
    QVERIFY(state.bin()->moveAssetToFolder(0, folderId));
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), folderId);

    state.undo();
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), QString());
}

void EditorStateTest::moveBinFolderReparentsAndUndo()
{
    AssetLibrary library;
    AppController state(&library);

    const QString interviewsId = state.bin()->createFolder(QStringLiteral("Interviews"), QString());
    const QString day1Id = state.bin()->createFolder(QStringLiteral("Day 1"), QString());
    const QString clipId = state.bin()->createFolder(QStringLiteral("Close-ups"), day1Id);

    // Reparent "Day 1" (and everything under it) into "Interviews".
    QVERIFY(state.bin()->moveFolder(day1Id, interviewsId));
    QCOMPARE(state.bin()->folderModel()->folderById(day1Id).value(QStringLiteral("parentId")).toString(),
             interviewsId);
    // The child folder never had its own parentId touched — it moved along for free.
    QCOMPARE(state.bin()->folderModel()->folderById(clipId).value(QStringLiteral("parentId")).toString(),
             day1Id);

    state.undo();
    QCOMPARE(state.bin()->folderModel()->folderById(day1Id).value(QStringLiteral("parentId")).toString(),
             QString());
}

void EditorStateTest::moveBinFolderRefusesCycle()
{
    AssetLibrary library;
    AppController state(&library);

    const QString parentId = state.bin()->createFolder(QStringLiteral("Interviews"), QString());
    const QString childId = state.bin()->createFolder(QStringLiteral("Day 1"), parentId);
    const QString grandchildId = state.bin()->createFolder(QStringLiteral("Close-ups"), childId);

    // Into itself, and into its own descendant at any depth — either would disconnect the
    // whole branch from the root by making "Interviews" its own ancestor.
    QVERIFY(!state.bin()->moveFolder(parentId, parentId));
    QVERIFY(!state.bin()->moveFolder(parentId, childId));
    QVERIFY(!state.bin()->moveFolder(parentId, grandchildId));
    QCOMPARE(state.bin()->folderModel()->folderById(parentId).value(QStringLiteral("parentId")).toString(),
             QString());

    // Already there is refused too — not a cycle, just not an actual move.
    QVERIFY(!state.bin()->moveFolder(childId, parentId));
}

void EditorStateTest::moveBinFolderRefusesNonexistentParent()
{
    AssetLibrary library;
    AppController state(&library);

    const QString folderId = state.bin()->createFolder(QStringLiteral("Interviews"), QString());

    // A stale or fabricated id (moveFolder is QML-invokable, so a caller could pass
    // anything) must not be assigned as-is — that would silently detach the folder and
    // everything under it from the root hierarchy instead of failing loudly.
    QVERIFY(!state.bin()->moveFolder(folderId, QStringLiteral("no-such-folder")));
    QCOMPARE(state.bin()->folderModel()->folderById(folderId).value(QStringLiteral("parentId")).toString(),
             QString());
}

void EditorStateTest::deleteBinFolderMovesChildrenAndUndo()
{
    AssetLibrary library;
    AppController state(&library);

    const QString parentId = state.bin()->createFolder(QStringLiteral("Interviews"), QString());
    const QString childId = state.bin()->createFolder(QStringLiteral("Day 1"), parentId);

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-1");
    asset.name = QStringLiteral("clip.mp4");
    asset.path = QStringLiteral("/tmp/clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.folderId = childId;
    state.project()->assets().insert(asset.id, asset);
    state.project()->assetOrder().append(asset.id);
    library.syncToProject();

    QVERIFY(state.bin()->deleteFolder(childId));
    QCOMPARE(state.bin()->folderModel()->count(), 1);
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), parentId);

    state.undo();
    QCOMPARE(state.bin()->folderModel()->count(), 2);
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), childId);
}

void EditorStateTest::removeAssetsIsOneUndoStep()
{
    AssetLibrary library;
    AppController state(&library);

    for (int i = 0; i < 3; ++i) {
        drift::MediaAsset asset;
        asset.id = QStringLiteral("asset-%1").arg(i);
        asset.name = QStringLiteral("clip-%1.mp4").arg(i);
        asset.path = QStringLiteral("/tmp/clip-%1.mp4").arg(i);
        asset.kind = drift::MediaKind::Video;
        state.project()->assets().insert(asset.id, asset);
        state.project()->assetOrder().append(asset.id);
    }
    library.syncToProject();
    QCOMPARE(library.count(), 3);

    // Removed out of position order deliberately — removeAssets must resolve each id fresh
    // rather than trusting indices captured before earlier removals shifted the rest down.
    const int removed = state.removeAssets({QStringLiteral("asset-2"), QStringLiteral("asset-0")});
    QCOMPARE(removed, 2);
    QCOMPARE(library.count(), 1);
    QCOMPARE(library.assetAt(0).value(QStringLiteral("id")).toString(), QStringLiteral("asset-1"));

    // One undo step restores both, not one step per asset.
    state.undo();
    QCOMPARE(library.count(), 3);
}

void EditorStateTest::removeAssetsRefusesBatchWithInUseAsset()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();

    for (int i = 0; i < 3; ++i) {
        drift::MediaAsset asset;
        asset.id = QStringLiteral("asset-%1").arg(i);
        asset.name = QStringLiteral("clip-%1.mp4").arg(i);
        asset.path = QStringLiteral("/tmp/clip-%1.mp4").arg(i);
        asset.kind = drift::MediaKind::Video;
        project.assets().insert(asset.id, asset);
        project.assetOrder().append(asset.id);
    }

    // asset-1 is still referenced by a clip on the timeline.
    drift::Clip clip;
    clip.id = QStringLiteral("clip-0");
    clip.assetId = QStringLiteral("asset-1");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(clip);
    project.tracks().append(track);
    library.syncToProject();
    QCOMPARE(library.count(), 3);

    // One in-use id anywhere in the batch must refuse the whole removal, not just skip
    // that one id — otherwise a caller that bypasses the QML confirmation flow's own
    // in-use check (AssetsPanel.qml's requestRemoveAsset) could orphan the clip above.
    const int removed = state.removeAssets(
        {QStringLiteral("asset-0"), QStringLiteral("asset-1"), QStringLiteral("asset-2")});
    QCOMPARE(removed, 0);
    QCOMPARE(library.count(), 3);
}

void EditorStateTest::removeAssetsAndClipsRemovesReferencesAndUndoesAtomically()
{
    AssetLibrary library;
    AppController state(&library);

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-used");
    asset.name = QStringLiteral("used.mp4");
    asset.path = QStringLiteral("/tmp/used.mp4");
    asset.kind = drift::MediaKind::Video;

    state.project()->assets().insert(asset.id, asset);
    state.project()->assetOrder().append(asset.id);

    library.syncToProject();

    QCOMPARE(library.count(), 1);

    // Build the timeline through the controller's public editing path instead
    // of manually mutating Project tracks. This mirrors actual application use.
    state.addClipsFromAssets({asset.id});

    int initialReferences = 0;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.assetId == asset.id)
                ++initialReferences;
        }
    }
    QCOMPARE(initialReferences, 1);

    const int removed =
        state.removeAssetsAndClips({QStringLiteral("asset-used")});

    QCOMPARE(removed, 1);
    QCOMPARE(library.count(), 0);

    int remainingReferences = 0;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.assetId == QStringLiteral("asset-used"))
                ++remainingReferences;
        }
    }
    QCOMPARE(remainingReferences, 0);

    // The destructive removal itself must be exactly one undo operation.
    state.undo();

    QCOMPARE(library.count(), 1);

    int restoredReferences = 0;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.assetId == QStringLiteral("asset-used"))
                ++restoredReferences;
        }
    }

    QCOMPARE(restoredReferences, 1);
}


void EditorStateTest::moveAssetsToFolderIsOneUndoStep()
{
    AssetLibrary library;
    AppController state(&library);

    const QString folderId = state.bin()->createFolder(QStringLiteral("B-Roll"), QString());
    for (int i = 0; i < 2; ++i) {
        drift::MediaAsset asset;
        asset.id = QStringLiteral("asset-%1").arg(i);
        asset.name = QStringLiteral("clip-%1.mp4").arg(i);
        asset.path = QStringLiteral("/tmp/clip-%1.mp4").arg(i);
        asset.kind = drift::MediaKind::Video;
        state.project()->assets().insert(asset.id, asset);
        state.project()->assetOrder().append(asset.id);
    }
    library.syncToProject();

    const int moved = state.bin()->moveAssetsToFolder(
        {QStringLiteral("asset-0"), QStringLiteral("asset-1")}, folderId);
    QCOMPARE(moved, 2);
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), folderId);
    QCOMPARE(library.assetAt(1).value(QStringLiteral("folderId")).toString(), folderId);

    state.undo();
    QCOMPARE(library.assetAt(0).value(QStringLiteral("folderId")).toString(), QString());
    QCOMPARE(library.assetAt(1).value(QStringLiteral("folderId")).toString(), QString());
}

void EditorStateTest::fitClipToVideoLengthTrimsTheMusic()
{
    // 0.29, CapCut's «Fit to video length»: a 10 s song under a 4 s video ends with the video.
    AssetLibrary library;
    AppController state(&library);
    drift::MediaAsset video;
    video.id = QStringLiteral("video-f");
    video.name = QStringLiteral("video-f.mp4");
    video.path = QStringLiteral("/tmp/video-f.mp4");
    video.kind = drift::MediaKind::Video;
    video.durationUs = drift::secondsToUs(4.0);
    drift::MediaAsset song;
    song.id = QStringLiteral("song-f");
    song.name = QStringLiteral("song-f.mp3");
    song.path = QStringLiteral("/tmp/song-f.mp3");
    song.kind = drift::MediaKind::Audio;
    song.durationUs = drift::secondsToUs(10.0);
    for (const drift::MediaAsset &a : {video, song}) {
        state.project()->assets().insert(a.id, a);
        state.project()->assetOrder().append(a.id);
    }
    library.syncToProject();
    state.setPlayheadSeconds(0.0);
    state.addClipsFromAssets({video.id});
    state.setPlayheadSeconds(0.0);
    state.addClipsFromAssets({song.id});
    int at = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        const drift::Track &t = state.project()->tracks().at(i);
        if (t.type == drift::TrackType::Audio && !t.clips.isEmpty() && t.clips.first().assetId == song.id)
            at = i;
    }
    QVERIFY(at >= 0);
    QVERIFY(state.fitClipToVideoLength(at, 0));
    const drift::Clip &music = state.project()->tracks().at(at).clips.at(0);
    QCOMPARE(music.timelineEnd(), drift::secondsToUs(4.0));
    QCOMPARE(music.srcOut - music.srcIn, drift::secondsToUs(4.0));
}

void EditorStateTest::splitTextIntoLettersMakesOneLayerEach()
{
    // 0.29, the Squash & Stretch tutorial's Split into characters: one layer per letter, in reading order,
    // left to right where the words were, the space left out, and all of them picked.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("AB C"), 0.0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    QVERIFY(t >= 0 && c >= 0);
    // Where each letter sits in the original, to check that splitting leaves them there (0.30 Academy: the
    // letters jumped up because each new box lays its glyph out on its own).
    const auto letterCentre = [&state](const drift::Clip &k, int from, int to) {
        const drift::TimeUs at = k.timelineStart + drift::secondsToUs(0.5);
        const FrameCompositor::TextEditGeometry g = FrameCompositor::textEditGeometry(
            k, k.textContent, at, state.project()->width(), state.project()->height(), 1.0);
        if (!g.set)
            return QPointF(-1e9, -1e9);
        const QList<QRectF> rects = drift::text::selectionRects(*g.set, from, to);
        return rects.isEmpty() ? QPointF(-1e9, -1e9) : rects.first().center() + g.layoutRect.topLeft();
    };
    const drift::Clip whole = state.project()->tracks().at(t).clips.at(c);
    const QList<QPointF> wasAt{letterCentre(whole, 0, 1), letterCentre(whole, 1, 2), letterCentre(whole, 3, 4)};
    QCOMPARE(state.splitTextIntoLetters(t, c), 3);
    QList<QPointF> nowAt;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Text)
                nowAt.append(letterCentre(clip, 0, int(clip.textContent.size())));
        }
    }
    QCOMPARE(nowAt.size(), 3);
    for (int i = 0; i < 3; ++i) {
        QVERIFY2(QLineF(wasAt.at(i), nowAt.at(i)).length() < 1.5,
                 qPrintable(QStringLiteral("letter %1 moved from %2,%3 to %4,%5").arg(i).arg(wasAt.at(i).x())
                                .arg(wasAt.at(i).y()).arg(nowAt.at(i).x()).arg(nowAt.at(i).y())));
    }
    QStringList letters;
    QList<double> xs;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type != drift::ClipType::Text)
                continue;
            letters.append(clip.textContent);
            xs.append(clip.transformX.evaluateAt(0) + clip.transformW.evaluateAt(0) / 2.0);
        }
    }
    QCOMPARE(letters, QStringList({QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C")}));
    QVERIFY(xs.at(0) < xs.at(1) && xs.at(1) < xs.at(2));
    QCOMPARE(state.selectionCount(), 3);
    state.undo();
    int texts = 0;
    for (const drift::Track &track : state.project()->tracks())
        texts += int(std::count_if(track.clips.cbegin(), track.clips.cend(),
                                   [](const drift::Clip &k) { return k.type == drift::ClipType::Text; }));
    QCOMPARE(texts, 1);
}

void EditorStateTest::shapesFromTextLandOnAShapeTrack()
{
    // 0.30 Academy: Create shapes from text left the shape layer on the text track, drawn as a text clip.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("AB"), 0.0);
    QVERIFY(state.selectedTrack() >= 0 && state.selectedClip() >= 0);
    state.createShapesFromText();
    int shapes = 0;
    int texts = 0;
    for (const drift::Track &track : state.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Shape) {
                ++shapes;
                QCOMPARE(int(track.type), int(drift::TrackType::Shape));
            } else if (clip.type == drift::ClipType::Text) {
                ++texts;
            }
        }
    }
    QCOMPARE(shapes, 1);
    QCOMPARE(texts, 0);
    QVERIFY(state.selectedTrack() >= 0);
    QCOMPARE(int(state.project()->tracks().at(state.selectedTrack()).type), int(drift::TrackType::Shape));
}

void EditorStateTest::removeClipKeysInRangeClearsEveryRow()
{
    // 0.29: a jump writes keys on several rows; «After the playhead (all rows)» clears them in one step.
    AssetLibrary library;
    AppController state(&library);
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Box"), 200, 200);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    state.setClipKeyframe(t, c, QStringLiteral("x"), 0.0, 0.0);
    state.setClipKeyframe(t, c, QStringLiteral("x"), 3.0, 500.0);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), 1.0, 1.0);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), 4.0, 0.0);
    // x is keyed with its linked y, so the 3 s key is on two rows plus opacity's 4 s one.
    QVERIFY(state.removeClipKeysInRange(t, c, 2.0, -1) >= 2);
    for (const QString &prop : state.clipAnimatedProperties(t, c)) {
        for (const QVariant &k : state.clipKeyframes(t, c, prop))
            QVERIFY(k.toMap().value(QStringLiteral("seconds")).toDouble() < 2.0);
    }
    QCOMPARE(state.clipKeyframes(t, c, QStringLiteral("x")).size(), 1);
    QCOMPARE(state.clipKeyframes(t, c, QStringLiteral("opacity")).size(), 1);
    state.undo();
    QCOMPARE(state.clipKeyframes(t, c, QStringLiteral("x")).size(), 2);
}

void EditorStateTest::frameSolidCoversTheWholeWork()
{
    // 0.29: the background of a motion piece in one click, under everything, from 0 to the end.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Title"), 2.0);
    state.addFrameSolid(QStringLiteral("#ff2b3440"));
    const drift::Track &bottom = state.project()->tracks().last();
    QCOMPARE(bottom.clips.size(), 1);
    const drift::Clip &solid = bottom.clips.first();
    QVERIFY(solid.isSolid);
    QCOMPARE(solid.timelineStart, drift::TimeUs(0));
    QCOMPARE(solid.timelineEnd(), state.project()->durationUs());
    QCOMPARE(solid.transformW.evaluateAt(0), double(state.project()->width()));
}

void EditorStateTest::colourWipeTakesUpToThreeAccents()
{
    // 0.29 (Jorge): the wipe of a label can sweep in up to three colours before the label, the first one deepest.
    AssetLibrary library;
    AppController state(&library);
    state.addShapeClip(QStringLiteral("rectangle"), 0.0);
    state.twoColourWipe(QStringLiteral("#ffd400"), 12, 0.0, QStringLiteral("#2a9df4"), QStringLiteral("#ffffff"));
    QMap<QString, int> trackOf;
    int accents = 0;
    const auto &tracks = state.project()->tracks();
    for (int t = 0; t < tracks.size(); ++t) {
        for (const drift::Clip &clip : tracks.at(t).clips) {
            if (clip.type != drift::ClipType::Shape || !clip.name.contains(QStringLiteral(" accent ")))
                continue;
            ++accents;
            for (const drift::TextShadingLayer &layer : clip.shapeStyle.layers) {
                if (layer.kind == drift::TextLayerKind::Fill)
                    trackOf.insert(layer.paint.color.name(), t);
            }
        }
    }
    QCOMPARE(accents, 3);
    const int first = trackOf.value(QStringLiteral("#ffd400"), -1);
    const int second = trackOf.value(QStringLiteral("#2a9df4"), -1);
    const int third = trackOf.value(QStringLiteral("#ffffff"), -1);
    QVERIFY(first >= 0 && second >= 0 && third >= 0);
    // Tracks run top to bottom: the label above the third, the first accent deepest.
    QVERIFY(state.selectedTrack() < third);
    QVERIFY(third < second);
    QVERIFY(second < first);

    // A label made for a text: the wipe puts the text inside it, so the words come in with the label (Jorge).
    AppController byHand(&library);
    byHand.addTextClip(QStringLiteral("Texto"), 0.0);
    const int tt = byHand.selectedTrack();
    const int tc = byHand.selectedClip();
    const QString textId = byHand.project()->tracks().at(tt).clips.at(tc).id;
    const QString labelId = byHand.makeLabelForText(tt, tc);
    QVERIFY(!labelId.isEmpty());
    byHand.twoColourWipe(QStringLiteral("#ffd400"), 12, 0.0);
    bool inside = false;
    for (const drift::Track &track : byHand.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.id == textId)
                inside = clip.matteClipId == labelId && clip.matteKeepsSource;
        }
    }
    QVERIFY(inside);

    // The lower-third maker gives every piece an entrance and an exit (Jorge, 0.29).
    AppController maker(&library);
    maker.createLowerThird({{QStringLiteral("style"), QStringLiteral("line")},
                            {QStringLiteral("name"), QStringLiteral("Ana")},
                            {QStringLiteral("role"), QStringLiteral("Chef")}});
    int pieces = 0;
    for (const drift::Track &track : maker.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            ++pieces;
            QVERIFY2(clip.animIn.presetId.startsWith(QStringLiteral("in-")), qPrintable(clip.name));
            QVERIFY2(clip.animOut.presetId.startsWith(QStringLiteral("out-")), qPrintable(clip.name));
        }
    }
    QVERIFY(pieces >= 3);

    // The entrance and the exit picked in the maker.
    AppController picked(&library);
    picked.createLowerThird({{QStringLiteral("style"), QStringLiteral("clean")},
                             {QStringLiteral("name"), QStringLiteral("Bo")},
                             {QStringLiteral("entrance"), QStringLiteral("fade")},
                             {QStringLiteral("exit"), QStringLiteral("none")}});
    for (const drift::Track &track : picked.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            QCOMPARE(clip.animIn.kind, drift::ClipAnimKind::Fade);
            QCOMPARE(clip.animOut.kind, drift::ClipAnimKind::None);
        }
    }

    // A dark label with white text: the role is a light grey, not the fixed #555 that vanished on it (0.37).
    AppController dark(&library);
    dark.createLowerThird({{QStringLiteral("style"), QStringLiteral("line")},
                           {QStringLiteral("name"), QStringLiteral("Ana")},
                           {QStringLiteral("role"), QStringLiteral("Chef")},
                           {QStringLiteral("labelColor"), QStringLiteral("#111418")},
                           {QStringLiteral("textColor"), QStringLiteral("#ffffff")}});
    bool roleChecked = false;
    for (const drift::Track &track : dark.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type != drift::ClipType::Text)
                continue;
            for (const drift::TextRun &run : clip.textStyle.runs) {
                if (run.colorEnabled) {
                    QVERIFY2(run.color.lightnessF() > 0.6, qPrintable(run.color.name()));
                    roleChecked = true;
                }
            }
        }
    }
    QVERIFY(roleChecked);

    // «Role in a bar»: white on a dark accent, dark on a light one (it was always #1a1a1a; 0.37 reels).
    for (const auto &[accent, light] : {std::pair{QStringLiteral("#7b2ff7"), true}, std::pair{QStringLiteral("#f5c518"), false}}) {
        AppController bar(&library);
        bar.createLowerThird({{QStringLiteral("style"), QStringLiteral("roleBar")},
                              {QStringLiteral("name"), QStringLiteral("Ana")},
                              {QStringLiteral("role"), QStringLiteral("Chef")},
                              {QStringLiteral("accentColor"), accent}});
        bool found = false;
        for (const drift::Track &track : bar.project()->tracks()) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.type == drift::ClipType::Text && clip.textContent == QStringLiteral("Chef")) {
                    QVERIFY2((clip.textStyle.primaryColor().lightnessF() > 0.9) == light, qPrintable(clip.textStyle.primaryColor().name()));
                    found = true;
                }
            }
        }
        QVERIFY(found);
    }

    // A slanted label has room for its lean on both sides: right-aligned, the role stayed inside (0.37).
    AppController leaning(&library);
    leaning.createLowerThird({{QStringLiteral("style"), QStringLiteral("slanted")},
                              {QStringLiteral("name"), QStringLiteral("Daniel Rivera")},
                              {QStringLiteral("role"), QStringLiteral("Creador de contenido")},
                              {QStringLiteral("align"), QStringLiteral("right")}});
    double textW = 0, slantLabelW = 0;
    for (const drift::Track &track : leaning.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Text)
                textW = clip.transformW.evaluateAt(0);
            else if (!clip.fitTextId.isEmpty() && clip.fitBarWidth == 0.0)
                slantLabelW = clip.transformW.evaluateAt(0);
        }
    }
    QVERIFY(textW > 0);
    QVERIFY2(slantLabelW - textW > 2 * 30.0 + 2 * 20.0, qPrintable(QString::number(slantLabelW - textW)));

    // Two more accents, optional: any style's label comes in after them.
    AppController accented(&library);
    accented.createLowerThird({{QStringLiteral("style"), QStringLiteral("line")},
                              {QStringLiteral("name"), QStringLiteral("Bo")},
                              {QStringLiteral("accent2Color"), QStringLiteral("#2a9df4")},
                              {QStringLiteral("accent3Color"), QStringLiteral("#e63946")}});
    int accentLayers = 0;
    for (const drift::Track &track : accented.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Shape && clip.name.contains(QStringLiteral(" accent ")))
                ++accentLayers;
        }
    }
    QCOMPARE(accentLayers, 3);

    // The line beside the name follows the label when the name changes (Jorge: it kept the old height).
    AppController lined(&library);
    lined.createLowerThird({{QStringLiteral("style"), QStringLiteral("line")},
                            {QStringLiteral("name"), QStringLiteral("Ana María Gómez")},
                            {QStringLiteral("role"), QStringLiteral("Diseñadora")}});
    const auto heights = [&lined](double *labelH, double *lineH, int *nameTrack) {
        const auto &tracks = lined.project()->tracks();
        for (int t = 0; t < tracks.size(); ++t) {
            for (const drift::Clip &clip : tracks.at(t).clips) {
                if (clip.type == drift::ClipType::Text)
                    *nameTrack = t;
                else if (clip.fitBarWidth != 0.0)
                    *lineH = clip.transformH.evaluateAt(0);
                else if (!clip.fitTextId.isEmpty())
                    *labelH = clip.transformH.evaluateAt(0);
            }
        }
    };
    double labelH = 0, lineH = 0;
    int nameTrack = -1;
    heights(&labelH, &lineH, &nameTrack);
    QVERIFY(labelH > 0);
    QCOMPARE(lineH, labelH);
    lined.setClipTextContent(nameTrack, 0, QStringLiteral("Bo"));
    double labelH2 = 0, lineH2 = 0;
    heights(&labelH2, &lineH2, &nameTrack);
    QVERIFY(labelH2 < labelH);
    QCOMPARE(lineH2, labelH2);

    // Right-aligned: the text keeps right, the block sits on the right and the bar goes on the right of the label.
    AppController right(&library);
    right.createLowerThird({{QStringLiteral("style"), QStringLiteral("line")},
                            {QStringLiteral("name"), QStringLiteral("Ana")},
                            {QStringLiteral("align"), QStringLiteral("right")}});
    double labelX = -1, labelR = -1, barX = -1;
    for (const drift::Track &track : right.project()->tracks()) {
        for (const drift::Clip &clip : track.clips) {
            if (clip.type == drift::ClipType::Text) {
                QCOMPARE(clip.textStyle.align, drift::TextAlign::Right);
            } else if (clip.fitBarWidth != 0.0) {
                barX = clip.transformX.evaluateAt(0);
            } else if (!clip.fitTextId.isEmpty()) {
                labelX = clip.transformX.evaluateAt(0);
                labelR = labelX + clip.transformW.evaluateAt(0);
            }
        }
    }
    QVERIFY(labelX > right.project()->width() / 2);
    QVERIFY(barX >= labelR);
}

void EditorStateTest::scaledSizeKeepsTheAnchorInPlace()
{
    // 0.29: Scale X / Y grow and shrink about the anchor (the centre), still or animated; the box used to keep its
    // top-left corner, so a squash moved the ball.
    AssetLibrary library;
    AppController state(&library);
    state.addShapeClip(QStringLiteral("circle"), 0.0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    // Where the box is drawn (0.30: a keyed size grows around the anchor in the renderer, from the
    // size it had when its stopwatch went on, instead of moving Position).
    const auto centreX = [&](double seconds) {
        const drift::Clip &clip = state.project()->tracks().at(t).clips.at(c);
        const double width = state.propertyValueAt(t, c, QStringLiteral("width"), seconds, 0.0);
        const double height = state.propertyValueAt(t, c, QStringLiteral("height"), seconds, 0.0);
        return state.propertyValueAt(t, c, QStringLiteral("x"), seconds, 0.0) + width / 2.0
               + clip.anchorShift(drift::secondsToUs(seconds) - clip.timelineStart, width, height, 0.0).x();
    };
    const double centre = centreX(0.0);
    const double w = state.propertyValueAt(t, c, QStringLiteral("width"), 0.0, 0.0);
    state.setClipScaledSize(t, c, QStringLiteral("width"), 0.0, w / 2.0);
    QCOMPARE(state.propertyValueAt(t, c, QStringLiteral("width"), 0.0, 0.0), w / 2.0);
    QVERIFY(qAbs(centreX(0.0) - centre) < 0.01);
    // Animated: a key at the start, then a wider one later; both keep the centre.
    state.setClipKeyframe(t, c, QStringLiteral("width"), 0.0, w / 2.0);
    state.setClipScaledSize(t, c, QStringLiteral("width"), 0.5, w * 1.5);
    QCOMPARE(state.propertyValueAt(t, c, QStringLiteral("width"), 0.5, 0.0), w * 1.5);
    QVERIFY(qAbs(centreX(0.0) - centre) < 0.01);
    QVERIFY(qAbs(centreX(0.5) - centre) < 0.01);
}

void EditorStateTest::typedValueOnAnAnimatedPropertyAddsAKey()
{
    // 0.29, as After Effects: with the stopwatch on, a value typed (or dragged) in the inspector at another time is a
    // new key there; it used to rewrite the only key, and the animation was lost.
    AssetLibrary library;
    AppController state(&library);
    drift::MediaAsset video;
    video.id = QStringLiteral("video-k");
    video.name = QStringLiteral("video-k.mp4");
    video.path = QStringLiteral("/tmp/video-k.mp4");
    video.kind = drift::MediaKind::Video;
    video.durationUs = drift::secondsToUs(4.0);
    state.project()->assets().insert(video.id, video);
    state.project()->assetOrder().append(video.id);
    library.syncToProject();
    state.setPlayheadSeconds(0.0);
    state.addClipsFromAssets({video.id});
    int t = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        if (state.project()->tracks().at(i).clips.size() == 1)
            t = i;
    }
    QVERIFY(t >= 0);
    state.setClipKeyframe(t, 0, QStringLiteral("opacity"), 0.0, 0.0);
    state.setPlayheadSeconds(1.0);
    state.beginPreviewDrag(QStringLiteral("Edit opacity"));
    state.previewSetClipKeyframe(t, 0, QStringLiteral("opacity"), 1.0, 1.0);
    state.commitPreviewDrag();
    const drift::Clip &clip = state.project()->tracks().at(t).clips.at(0);
    QCOMPARE(clip.opacity.keyframes().size(), 2);
    QCOMPARE(clip.opacity.evaluateAt(0), 0.0);
    QCOMPARE(clip.opacity.evaluateAt(drift::secondsToUs(1.0)), 1.0);
}

void EditorStateTest::slowingAClipKeepsItsMaterial()
{
    // 0.29, as CapCut: 0.5× keeps the clip's material and plays it twice as long, pushing the next
    // clip along; it used to keep the length and drop the second half of the material.
    AssetLibrary library;
    AppController state(&library);
    state.setPlayheadSeconds(0.0);
    QStringList ids;
    for (int i = 0; i < 2; ++i) {
        drift::MediaAsset video;
        video.id = QStringLiteral("video-%1").arg(i);
        video.name = QStringLiteral("video-%1.mp4").arg(i);
        video.path = QStringLiteral("/tmp/video-%1.mp4").arg(i);
        video.kind = drift::MediaKind::Video;
        video.durationUs = drift::secondsToUs(4.0);
        state.project()->assets().insert(video.id, video);
        state.project()->assetOrder().append(video.id);
        ids << video.id;
    }
    library.syncToProject();
    state.addClipsFromAssets(ids);
    int t = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        if (state.project()->tracks().at(i).clips.size() == 2)
            t = i;
    }
    QVERIFY(t >= 0);
    const drift::TimeUs srcIn = state.project()->tracks().at(t).clips.at(0).srcIn;
    const drift::TimeUs srcOut = state.project()->tracks().at(t).clips.at(0).srcOut;
    QVERIFY(state.setClipSpeed(t, 0, 0.5));
    const drift::Track &track = state.project()->tracks().at(t);
    QCOMPARE(track.clips.at(0).srcIn, srcIn);
    QCOMPARE(track.clips.at(0).srcOut, srcOut);
    QCOMPARE(track.clips.at(0).timelineDuration, drift::secondsToUs(8.0));
    QVERIFY(track.clips.at(1).timelineStart >= track.clips.at(0).timelineEnd());

    // Faster (0.32.7, as CapCut): the next clip closes up behind it, no black gap.
    QVERIFY(state.setClipSpeed(t, 0, 2.0));
    const drift::Track &faster = state.project()->tracks().at(t);
    QCOMPARE(faster.clips.at(0).timelineDuration, drift::secondsToUs(2.0));
    QCOMPARE(faster.clips.at(1).timelineStart, faster.clips.at(0).timelineEnd());
}

void EditorStateTest::addClipsFromAssetsPutsPhotosOnTheVideoTrack()
{
    // 0.29: «Add 3 items to the timeline» with photos made a new graphics track from 0; they go on the
    // video track after what is there, as dragging one does.
    AssetLibrary library;
    AppController state(&library);
    state.setPlayheadSeconds(0.0);
    QStringList ids;
    for (int i = 0; i < 3; ++i) {
        drift::MediaAsset photo;
        photo.id = QStringLiteral("photo-%1").arg(i);
        photo.name = QStringLiteral("photo-%1.jpg").arg(i);
        photo.path = QStringLiteral("/tmp/photo-%1.jpg").arg(i);
        photo.kind = drift::MediaKind::Image;
        state.project()->assets().insert(photo.id, photo);
        state.project()->assetOrder().append(photo.id);
        ids << photo.id;
    }
    library.syncToProject();
    state.addClipsFromAssets({ids.first()});
    const int tracksBefore = state.project()->tracks().size();
    state.addClipsFromAssets({ids.at(1), ids.at(2)});
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
    int photoTrack = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        if (state.project()->tracks().at(i).clips.size() == 3)
            photoTrack = i;
    }
    QVERIFY(photoTrack >= 0);
    const drift::Track &track = state.project()->tracks().at(photoTrack);
    QCOMPARE(track.type, drift::TrackType::Video);
    QCOMPARE(track.clips[1].timelineStart, track.clips[0].timelineEnd());
    QCOMPARE(track.clips[2].timelineStart, track.clips[1].timelineEnd());
}

void EditorStateTest::addClipsFromAssetsPlacesThemSequentially()
{
    AssetLibrary library;
    AppController state(&library);
    state.setPlayheadSeconds(0.0);

    drift::MediaAsset first;
    first.id = QStringLiteral("asset-0");
    first.name = QStringLiteral("first.mp4");
    first.path = QStringLiteral("/tmp/first.mp4");
    first.kind = drift::MediaKind::Video;
    first.durationUs = drift::secondsToUs(4.0);
    state.project()->assets().insert(first.id, first);
    state.project()->assetOrder().append(first.id);

    drift::MediaAsset second;
    second.id = QStringLiteral("asset-1");
    second.name = QStringLiteral("second.mp4");
    second.path = QStringLiteral("/tmp/second.mp4");
    second.kind = drift::MediaKind::Video;
    second.durationUs = drift::secondsToUs(2.0);
    state.project()->assets().insert(second.id, second);
    state.project()->assetOrder().append(second.id);
    library.syncToProject();

    state.addClipsFromAssets({QStringLiteral("asset-0"), QStringLiteral("asset-1")});

    // Both land on the same default video track, back to back in the order given — not both
    // sitting at the playhead on top of each other.
    int videoTrack = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        if (state.project()->tracks().at(i).clips.size() == 2) {
            videoTrack = i;
            break;
        }
    }
    QVERIFY(videoTrack >= 0);
    const drift::Track &track = state.project()->tracks().at(videoTrack);
    QCOMPARE(track.clips[0].assetId, QStringLiteral("asset-0"));
    QCOMPARE(track.clips[1].assetId, QStringLiteral("asset-1"));
    QCOMPARE(track.clips[0].timelineStart, drift::TimeUs(0));
    QCOMPARE(track.clips[1].timelineStart, track.clips[0].timelineEnd());

    // One undo step removes both clips added by the batch.
    state.undo();
    bool anyClipsLeft = false;
    for (const drift::Track &t : state.project()->tracks()) {
        if (!t.clips.isEmpty())
            anyClipsLeft = true;
    }
    QVERIFY(!anyClipsLeft);
}

void EditorStateTest::moveTrackReordersAndRemapsSelection()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Top"), 0.0);
    // addTextClip prepends a text track above the default video track.
    QCOMPARE(state.tracks().size(), 2);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("text"));
    QCOMPARE(state.tracks().at(1).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("video"));
    QCOMPARE(state.selectedTrack(), 0);

    state.moveTrack(0, 1);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("video"));
    QCOMPARE(state.tracks().at(1).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("text"));
    QCOMPARE(state.selectedTrack(), 1);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("text"));
    QCOMPARE(state.tracks().at(1).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("video"));
}

void EditorStateTest::addTrackInsertsEmptyTrackByType()
{
    AssetLibrary library;
    AppController state(&library);
    QCOMPARE(state.tracks().size(), 1);

    state.addTrack(QStringLiteral("audio"));
    QCOMPARE(state.tracks().size(), 2);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("audio"));
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("clips")).toList().size(), 0);

    state.addTrack(QStringLiteral("video"));
    QCOMPARE(state.tracks().size(), 3);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("video"));
    QCOMPARE(state.tracks().at(1).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("audio"));

    state.addTrack(QStringLiteral("not-a-type"));
    QCOMPARE(state.tracks().size(), 3);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.tracks().size(), 2);
}

void EditorStateTest::renameTrackAndUndo()
{
    AssetLibrary library;
    AppController state(&library);
    QCOMPARE(state.tracks().size(), 1);

    // No custom name yet.
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("name")).toString(), QString());

    QVERIFY(state.renameTrack(0, QStringLiteral("Dialogue")));
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("name")).toString(),
             QStringLiteral("Dialogue"));

    QString error;
    const drift::Project reloaded = drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(reloaded.tracks().at(0).name, QStringLiteral("Dialogue"));

    // Unchanged and out-of-range are both refused, not pushed as no-op undo steps.
    QVERIFY(!state.renameTrack(0, QStringLiteral("Dialogue")));
    QVERIFY(!state.renameTrack(5, QStringLiteral("Nope")));

    // Empty clears the custom name back to the type+position fallback, rather than being
    // refused the way an empty asset name is.
    QVERIFY(state.renameTrack(0, QStringLiteral("  ")));
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("name")).toString(), QString());

    state.undo();
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("name")).toString(),
             QStringLiteral("Dialogue"));
    state.undo();
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("name")).toString(), QString());
}

// Packaging embeds the derived artifacts and repoints the project at the extraction directory, so
// a matte survives its cache being swept — which is the whole reason the format exists.
void EditorStateTest::packagedProjectCarriesDerivedArtifacts()
{
    // Keeps the extraction directory out of the real app data location.
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });

    QTemporaryDir sources;
    QVERIFY(sources.isValid());
    const QString mattePath = sources.filePath(QStringLiteral("matte.mp4"));
    {
        QFile matte(mattePath);
        QVERIFY(matte.open(QIODevice::WriteOnly));
        matte.write(QByteArray(1024, '\x7f'));
    }

    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Masked"), 0.0);
    state.projectFile()->setProjectMetadata(QStringLiteral("Packaged"), QStringLiteral("Ada"),
                             QStringLiteral("With a matte"));

    // No QML-facing setter carries a media path; the segmentation job pins it directly.
    drift::setLinkedMask(*state.project(), 0, 0, drift::fullFrameMediaMask(mattePath));

    QTemporaryDir out;
    QVERIFY(out.isValid());
    const QString bundlePath = out.filePath(QStringLiteral("packaged.drift"));

    QSignalSpy finished(state.projectFile(), &ProjectFileController::packageFinished);
    state.projectFile()->packageProject(QUrl::fromLocalFile(bundlePath));
    QVERIFY(finished.wait(30000));
    QVERIFY2(finished.first().at(0).toBool(), qPrintable(finished.first().at(1).toString()));

    // The matte's own cache is gone, exactly as a sweep would leave it.
    QVERIFY(QFile::remove(mattePath));

    state.projectFile()->newProject();
    state.projectFile()->loadProject(QUrl::fromLocalFile(bundlePath));
    // Opening a bundle extracts its media on a worker thread and only applies the project
    // document once that finishes, so the timeline below is still the empty new project until
    // the load reports in.
    QTRY_COMPARE_WITH_TIMEOUT(state.lastMessage(), QStringLiteral("Project loaded"), 30000);

    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("title")).toString(),
             QStringLiteral("Packaged"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("author")).toString(),
             QStringLiteral("Ada"));

    const QList<drift::LaneMask> masks = drift::laneMasksAt(*state.project(), 0, 0, state.project()->tracks().at(0).clips.at(0).id);
    QCOMPARE(masks.size(), 1);
    const QString loadedPath = masks.constFirst().mask.mediaPath;
    QVERIFY(loadedPath != mattePath);
    QVERIFY2(QFileInfo::exists(loadedPath), qPrintable(loadedPath));
    QCOMPARE(QFileInfo(loadedPath).size(), 1024);
}

// Projects are saved as .flip now (the save dialogs suggest it) and a .drift from an earlier version
// still opens: the file is told by its contents, not its name.
void EditorStateTest::flipAndDriftProjectsBothOpen()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    for (const QString &name : {QStringLiteral("nuevo.flip"), QStringLiteral("antiguo.drift")}) {
        AssetLibrary library;
        AppController state(&library);
        state.addTextClip(name, 0.0);
        const QString path = dir.filePath(name);
        state.projectFile()->saveProject(QUrl::fromLocalFile(path));
        QVERIFY2(QFileInfo::exists(path), qPrintable(path));
        QFile file(path);
        QVERIFY(file.open(QIODevice::ReadOnly));
        QCOMPARE(file.read(8), QByteArray("DRIFTPRJ"));
        file.close();

        AssetLibrary otherLibrary;
        AppController other(&otherLibrary);
        other.projectFile()->loadProject(QUrl::fromLocalFile(path));
        QTRY_VERIFY(!other.projectFile()->projectLoadPending());
        QCOMPARE(other.tracks().at(0).toMap().value(QStringLiteral("type")).toString(), QStringLiteral("text"));
    }
}

void EditorStateTest::projectPersistenceRoundTrip()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Persist"), 0.0);
    state.setTrackMuted(0, true);
    state.addBookmark(2.0, QStringLiteral("Mark"));
    state.setMediaGridMode(false);
    QCOMPARE(state.tracks().size(), 2); // text + default video

    QTemporaryFile tempFile;
    QVERIFY(tempFile.open());
    tempFile.close();

    state.projectFile()->saveProject(QUrl::fromLocalFile(tempFile.fileName()));
    state.projectFile()->loadProject(QUrl::fromLocalFile(tempFile.fileName()));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());

    QVERIFY(state.durationSeconds() > 0.0);
    QCOMPARE(state.tracks().size(), 2);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("text"));
    QVERIFY(state.trackMuted(0));
    QCOMPARE(state.bookmarks().size(), 1);
    QCOMPARE(state.mediaGridMode(), false);
}

void EditorStateTest::saveProjectAsDuplicatesProject()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Original"), 0.0);
    state.projectFile()->setProjectMetadata(QStringLiteral("Wedding"), QStringLiteral("Ada"),
                             QStringLiteral("First cut"));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString originalPath = dir.filePath(QStringLiteral("wedding.drift"));
    const QString copyPath = dir.filePath(QStringLiteral("wedding-short.drift"));

    state.projectFile()->saveProject(QUrl::fromLocalFile(originalPath));
    QCOMPARE(state.projectFile()->currentProjectPath(), originalPath);
    const QString originalId = state.project()->id();
    const QByteArray originalBytes = readFile(originalPath);
    QVERIFY(!originalBytes.isEmpty());

    state.projectFile()->saveProjectAs(QUrl::fromLocalFile(copyPath));
    QCOMPARE(state.lastMessage(), QStringLiteral("Saved a copy"));
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    // The session continues in the copy, and the copy is its own project.
    QCOMPARE(state.projectFile()->currentProjectPath(), copyPath);
    QVERIFY(state.project()->id() != originalId);
    // Title follows the file name, so the header stops naming the project it came from.
    QCOMPARE(state.projectFile()->projectName(), QStringLiteral("wedding-short"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("author")).toString(),
             QStringLiteral("Ada"));

    // The whole point: the file it was copied from is byte-for-byte what it was.
    QCOMPARE(readFile(originalPath), originalBytes);

    // Editing the copy and saving must still leave the original alone.
    state.addTextClip(QStringLiteral("Only in the copy"), 5.0);
    state.projectFile()->saveProject(QUrl::fromLocalFile(copyPath));
    QCOMPARE(readFile(originalPath), originalBytes);

    const auto clipCount = [&state]() {
        int n = 0;
        for (const drift::Track &track : state.project()->tracks())
            n += int(track.clips.size());
        return n;
    };

    // And the original still opens as it was, under its own id and name.
    state.projectFile()->loadProject(QUrl::fromLocalFile(originalPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QCOMPARE(state.project()->id(), originalId);
    QCOMPARE(state.projectFile()->projectName(), QStringLiteral("Wedding"));
    QCOMPARE(clipCount(), 1); // without the clip that was only ever added to the copy

    state.projectFile()->loadProject(QUrl::fromLocalFile(copyPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QCOMPARE(state.projectFile()->projectName(), QStringLiteral("wedding-short"));
    QCOMPARE(clipCount(), 2);
}

void EditorStateTest::projectJsonExportImportRoundTrip()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("JsonRoundTrip"), 0.0);
    state.setTrackMuted(0, true);
    state.addBookmark(2.0, QStringLiteral("Mark"));
    state.setMediaGridMode(false);
    state.projectFile()->setProjectMetadata(QStringLiteral("FromJson"), QStringLiteral("Ada"), QString());

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString jsonPath = dir.filePath(QStringLiteral("project.json"));
    const QString driftPath = dir.filePath(QStringLiteral("project.drift"));

    state.projectFile()->saveProject(QUrl::fromLocalFile(driftPath));
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QCOMPARE(state.projectFile()->currentProjectPath(), driftPath);

    state.projectFile()->saveProjectJson(QUrl::fromLocalFile(jsonPath));
    QVERIFY(QFileInfo::exists(jsonPath));
    // Export leaves the .drift association and dirty flag alone.
    QCOMPARE(state.projectFile()->currentProjectPath(), driftPath);
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QCOMPARE(state.lastMessage(), QStringLiteral("Project JSON saved"));

    state.projectFile()->newProject();
    QVERIFY(state.projectFile()->currentProjectPath().isEmpty());

    state.projectFile()->loadProjectJson(QUrl::fromLocalFile(jsonPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QCOMPARE(state.lastMessage(), QStringLiteral("Project JSON loaded"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("title")).toString(),
             QStringLiteral("FromJson"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("author")).toString(),
             QStringLiteral("Ada"));
    QCOMPARE(state.tracks().size(), 2);
    QVERIFY(state.trackMuted(0));
    QCOMPARE(state.bookmarks().size(), 1);
    QCOMPARE(state.mediaGridMode(), false);
    // Import is not a project of record: Save must ask for a .drift path.
    QVERIFY(state.projectFile()->currentProjectPath().isEmpty());
    QVERIFY(state.projectFile()->hasUnsavedChanges());

    // loadProject sniffs JSON so a dropped file, CLI arg or MCP load_project works.
    state.projectFile()->newProject();
    state.projectFile()->loadProject(QUrl::fromLocalFile(jsonPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QCOMPARE(state.lastMessage(), QStringLiteral("Project JSON loaded"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("title")).toString(),
             QStringLiteral("FromJson"));
    QVERIFY(state.projectFile()->currentProjectPath().isEmpty());
    QVERIFY(state.projectFile()->hasUnsavedChanges());
}

void EditorStateTest::guidesTravelWithProject()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestGuides"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("preview"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
    });
    QSettings().remove(QStringLiteral("preview"));

    AssetLibrary library;
    AppController state(&library);
    state.setGuideSetActive(QStringLiteral("thirds"), true);
    state.setGuideSetActive(QStringLiteral("safe"), true);
    state.setGuideSetActive(QStringLiteral("no-such-set"), true);
    state.preview()->setGuidesEnabled(true);
    QVERIFY(state.projectFile()->hasUnsavedChanges());
    QCOMPARE(state.guideItems().size(), 6);

    state.setGuideSetActive(QStringLiteral("aspect-9x16"), true);
    const QVariantMap snap = state.guideSnapTargets(1920, 1080);
    const QVariantList xs = snap.value(QStringLiteral("x")).toList();
    const QVariantList ys = snap.value(QStringLiteral("y")).toList();
    for (double x : {640.0, 1280.0, 96.0, 1824.0, 48.0, 1872.0, 656.25, 1263.75})
        QVERIFY2(xs.contains(x), qPrintable(QString::number(x)));
    for (double y : {360.0, 720.0, 54.0, 1026.0, 0.0, 1080.0})
        QVERIFY2(ys.contains(y), qPrintable(QString::number(y)));
    state.setGuideSetActive(QStringLiteral("aspect-9x16"), false);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString jsonPath = dir.filePath(QStringLiteral("project.json"));
    state.projectFile()->saveProjectJson(QUrl::fromLocalFile(jsonPath));

    // A custom set from another machine's library rides along in the file.
    QJsonObject root = QJsonDocument::fromJson(readFile(jsonPath)).object();
    QJsonObject guides = root.value(QStringLiteral("guides")).toObject();
    QCOMPARE(guides.value(QStringLiteral("active")).toArray().size(), 2);
    QVERIFY(guides.value(QStringLiteral("sets")).toArray().isEmpty());
    drift::GuideSet custom{QStringLiteral("custom-1"), QStringLiteral("Mine"), false, {}};
    drift::GuideItem line;
    line.kind = drift::GuideKind::Horizontal;
    line.pos = 0.2;
    custom.items.append(line);
    guides.insert(QStringLiteral("active"), QJsonArray{QStringLiteral("custom-1")});
    guides.insert(QStringLiteral("sets"), QJsonArray{drift::guideSetToJson(custom)});
    root.insert(QStringLiteral("guides"), guides);
    {
        QFile file(jsonPath);
        QVERIFY(file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        file.write(QJsonDocument(root).toJson());
    }

    state.preview()->setGuidesEnabled(false);
    state.projectFile()->loadProjectJson(QUrl::fromLocalFile(jsonPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QVERIFY(state.preview()->guidesEnabled());
    const QVariantList items = state.guideItems();
    QCOMPARE(items.size(), 1);
    QCOMPARE(items.first().toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("h"));
    QCOMPARE(items.first().toMap().value(QStringLiteral("pos")).toDouble(), 0.2);
    QStringList active;
    for (const QVariant &entry : state.guideSets()) {
        if (entry.toMap().value(QStringLiteral("active")).toBool())
            active.append(entry.toMap().value(QStringLiteral("id")).toString());
    }
    QCOMPARE(active, QStringList{QStringLiteral("custom-1")});

    // Saving again keeps the copy, since this library still does not have it.
    state.projectFile()->saveProjectJson(QUrl::fromLocalFile(jsonPath));
    guides = QJsonDocument::fromJson(readFile(jsonPath)).object().value(QStringLiteral("guides")).toObject();
    QCOMPARE(guides.value(QStringLiteral("sets")).toArray().size(), 1);

    // Undo leaves guide state alone.
    state.addTextClip(QStringLiteral("Undo me"), 0.0);
    state.setGuideSetActive(QStringLiteral("thirds"), true);
    state.undo();
    QCOMPARE(state.guideItems().size(), 5);
}

void EditorStateTest::guideLibraryEditing()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestGuideLibrary"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("preview"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
    });
    QSettings().remove(QStringLiteral("preview"));

    const auto findSet = [](AppController &state, const QString &id) {
        for (const QVariant &entry : state.guideSets()) {
            if (entry.toMap().value(QStringLiteral("id")).toString() == id)
                return entry.toMap();
        }
        return QVariantMap();
    };

    AssetLibrary library;
    AppController state(&library);
    state.setGuideSetActive(QStringLiteral("thirds"), true);

    // Duplicating a built-in swaps the copy in, so the preview does not change.
    const QString copy = state.duplicateGuideSet(QStringLiteral("thirds"));
    QVERIFY(!copy.isEmpty());
    QVERIFY(!findSet(state, QStringLiteral("thirds")).value(QStringLiteral("active")).toBool());
    QVariantMap copied = findSet(state, copy);
    QVERIFY(copied.value(QStringLiteral("active")).toBool());
    QVERIFY(copied.value(QStringLiteral("inLibrary")).toBool());
    QCOMPARE(copied.value(QStringLiteral("items")).toList().size(), 4);

    // Built-ins stay read-only.
    QVERIFY(state.addGuideItem(QStringLiteral("thirds"), QStringLiteral("v")).isEmpty());

    const QString item = state.addGuideItem(copy, QStringLiteral("aspect"));
    state.setGuideItemProperty(copy, item, QStringLiteral("aspectW"), 4);
    state.setGuideItemProperty(copy, item, QStringLiteral("aspectH"), 5);
    state.setGuideItemProperty(copy, item, QStringLiteral("opacity"), 2.0);
    state.setGuideItemProperty(copy, item, QStringLiteral("color"), QStringLiteral("#80ff0000"));
    state.setGuideItemProperty(copy, item, QStringLiteral("locked"), true);
    state.renameGuideSet(copy, QStringLiteral("  Mine  "));
    copied = findSet(state, copy);
    QCOMPARE(copied.value(QStringLiteral("name")).toString(), QStringLiteral("Mine"));
    const QVariantMap added = copied.value(QStringLiteral("items")).toList().last().toMap();
    QCOMPARE(added.value(QStringLiteral("aspect")).toDouble(), 0.8);
    QCOMPARE(added.value(QStringLiteral("opacity")).toDouble(), 1.0);
    QCOMPARE(added.value(QStringLiteral("color")).toString(), QStringLiteral("#ff0000"));
    QVERIFY(added.value(QStringLiteral("locked")).toBool());

    // The library outlives the controller.
    {
        AppController reopened(&library);
        QCOMPARE(findSet(reopened, copy).value(QStringLiteral("items")).toList().size(), 5);
    }

    state.removeGuideItem(copy, item);
    QCOMPARE(findSet(state, copy).value(QStringLiteral("items")).toList().size(), 4);

    // Edit mode: library sets only, shows the set, and shares the preview with crop and mask modes.
    state.preview()->setGuideEditSetId(QStringLiteral("thirds"));
    QVERIFY(state.preview()->guideEditSetId().isEmpty());
    state.preview()->setGuidesEnabled(false);
    state.setGuideSetActive(copy, false);
    state.preview()->setGuideEditSetId(copy);
    QCOMPARE(state.preview()->guideEditSetId(), copy);
    QVERIFY(state.preview()->guidesEnabled());
    QVERIFY(findSet(state, copy).value(QStringLiteral("active")).toBool());
    state.preview()->setCanvasCropMode(true);
    QVERIFY(state.preview()->guideEditSetId().isEmpty());
    state.preview()->setGuideEditSetId(copy);
    QVERIFY(!state.preview()->canvasCropMode());
    state.preview()->setGuidesEnabled(false);
    QVERIFY(state.preview()->guideEditSetId().isEmpty());
    state.preview()->setGuideEditSetId(copy);

    state.deleteGuideSet(copy);
    QVERIFY(findSet(state, copy).isEmpty());
    QVERIFY(state.preview()->guideEditSetId().isEmpty());
    QVERIFY(state.guideItems().isEmpty());

    const QString fresh = state.createGuideSet(QString());
    QVERIFY(findSet(state, fresh).value(QStringLiteral("active")).toBool());
}

void EditorStateTest::projectJsonImportRejectsGarbageAndLeavesTimeline()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("KeepMe"), 0.0);
    QCOMPARE(state.tracks().size(), 2);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("nope.json"));
    {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("{ \"hello\": true }");
    }

    state.projectFile()->loadProjectJson(QUrl::fromLocalFile(path));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    QCOMPARE(state.lastMessageSeverity(), QStringLiteral("error"));
    QCOMPARE(state.lastMessage(), QStringLiteral("This file isn’t a Flip Studio project."));
    QCOMPARE(state.tracks().size(), 2);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("clips")).toList().size(), 1);
}

// Projects from before stabilized videos were bin assets kept the render on the clip as
// "stabilizePath". Loading one turns the render into a "(stabilized)" asset the clip reads, shared
// by every clip that used it; a render that is gone leaves the clip on its original.
void EditorStateTest::legacyStabilizedRenderBecomesBinAsset()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString original = dir.filePath(QStringLiteral("shaky.mp4"));
    const QString render = dir.filePath(QStringLiteral("render.mp4"));
    for (const QString &path : {original, render}) {
        QFile file(path);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("x");
    }

    drift::Project project;
    drift::MediaAsset asset;
    asset.kind = drift::MediaKind::Video;
    asset.path = original;
    asset.name = QStringLiteral("shaky");
    asset.durationUs = 10 * drift::kUsPerSecond;
    asset.width = 1080;
    asset.height = 1920;
    asset.rotationDegrees = 90;
    const QString assetId = project.addAsset(asset);
    for (int i = 0; i < 3; ++i) {
        drift::Clip clip;
        clip.id = QStringLiteral("clip-%1").arg(i);
        clip.type = drift::ClipType::Video;
        clip.assetId = assetId;
        clip.path = original;
        clip.timelineStart = i * 2 * drift::kUsPerSecond;
        clip.timelineDuration = 2 * drift::kUsPerSecond;
        clip.srcIn = i * 2 * drift::kUsPerSecond;
        clip.srcOut = clip.srcIn + 2 * drift::kUsPerSecond;
        project.tracks()[0].clips.append(clip);
    }

    QJsonObject root = project.toJson();
    QJsonArray tracks = root.value(QStringLiteral("tracks")).toArray();
    QJsonObject track = tracks.at(0).toObject();
    QJsonArray clips = track.value(QStringLiteral("clips")).toArray();
    for (int i = 0; i < 3; ++i) {
        QJsonObject clip = clips.at(i).toObject();
        clip.insert(QStringLiteral("stabilizePath"),
                    i < 2 ? render : dir.filePath(QStringLiteral("gone.mp4")));
        clip.insert(QStringLiteral("stabilizeSmoothing"), 22);
        clips.replace(i, clip);
    }
    track.insert(QStringLiteral("clips"), clips);
    tracks.replace(0, track);
    root.insert(QStringLiteral("tracks"), tracks);
    const QString jsonPath = dir.filePath(QStringLiteral("project.json"));
    {
        QFile file(jsonPath);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write(QJsonDocument(root).toJson());
    }

    AssetLibrary library;
    AppController state(&library);
    state.projectFile()->loadProjectJson(QUrl::fromLocalFile(jsonPath));
    QTRY_VERIFY(!state.projectFile()->projectLoadPending());
    const drift::Project &loaded = *state.project();
    QCOMPARE(loaded.assetOrder().size(), 2);

    const QList<drift::Clip> &loadedClips = loaded.tracks().at(0).clips;
    const drift::MediaAsset *stabilized = loaded.asset(loadedClips.at(0).assetId);
    QVERIFY(stabilized);
    QVERIFY(stabilized->id != assetId);
    QCOMPARE(stabilized->path, render);
    QCOMPARE(stabilized->name, QStringLiteral("shaky (stabilized)"));
    // Upright: the render dropped the tag and turned the pixels.
    QCOMPARE(stabilized->width, 1920);
    QCOMPARE(stabilized->height, 1080);
    QCOMPARE(stabilized->generator.value(QStringLiteral("kind")).toString(), QStringLiteral("stabilize"));
    QCOMPARE(stabilized->generator.value(QStringLiteral("sourceAssetId")).toString(), assetId);
    QCOMPARE(stabilized->generator.value(QStringLiteral("smoothing")).toInt(), 22);

    // The render covers the whole source in its own time, so the range carries over unchanged.
    QCOMPARE(loadedClips.at(0).path, render);
    QCOMPARE(loadedClips.at(0).srcIn, 0);
    QCOMPARE(loadedClips.at(1).assetId, stabilized->id);
    QCOMPARE(loadedClips.at(1).srcIn, 2 * drift::kUsPerSecond);
    QCOMPARE(loadedClips.at(2).assetId, assetId);
    QCOMPARE(loadedClips.at(2).path, original);
    for (const drift::Clip &clip : loadedClips)
        QVERIFY(clip.legacyStabilizePath.isEmpty());

    state.projectFile()->saveProjectJson(QUrl::fromLocalFile(jsonPath));
    QVERIFY(!readFile(jsonPath).contains("stabilizePath"));
}

// Bake mode renders only the clip's source range, with its audio, into a "(stabilized)" bin asset,
// points the clip at it and drops the linked audio clip — one undoable edit.
void EditorStateTest::stabilizeRendersRangeIntoBinAndSwapsClip()
{
    if (!drift::hasVideoFilter("vidstabdetect") || !drift::hasVideoFilter("vidstabtransform"))
        QSKIP("libavfilter here was built without vid.stab");
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not on PATH");
    QStandardPaths::setTestModeEnabled(true);
    const auto restore = qScopeGuard([] { QStandardPaths::setTestModeEnabled(false); });

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString source = dir.filePath(QStringLiteral("shaky.mp4"));
    QProcess process;
    process.start(ffmpeg, {QStringLiteral("-y"), QStringLiteral("-loglevel"), QStringLiteral("error"),
                           QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                           QStringLiteral("testsrc=d=2:r=30:s=400x300"),
                           QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                           QStringLiteral("sine=d=2"),
                           QStringLiteral("-vf"),
                           QStringLiteral("crop=320:240:40+30*sin(t*20):30+20*cos(t*17)"),
                           QStringLiteral("-pix_fmt"), QStringLiteral("yuv420p"),
                           QStringLiteral("-c:v"), QStringLiteral("libx264"),
                           QStringLiteral("-c:a"), QStringLiteral("aac"),
                           QStringLiteral("-shortest"), source});
    QVERIFY(process.waitForFinished(60'000));
    QCOMPARE(process.exitCode(), 0);

    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    drift::MediaAsset asset;
    asset.kind = drift::MediaKind::Video;
    asset.path = source;
    asset.name = QStringLiteral("shaky");
    asset.durationUs = 2 * drift::kUsPerSecond;
    asset.width = 320;
    asset.height = 240;
    asset.fps = 30.0;
    asset.hasAudio = true;
    asset.hasAudioKnown = true;
    const QString assetId = project.addAsset(asset);

    drift::Clip video;
    video.id = QStringLiteral("v1");
    video.type = drift::ClipType::Video;
    video.assetId = assetId;
    video.path = source;
    video.linkId = QStringLiteral("pair");
    video.suppressEmbeddedAudio = true;
    video.timelineStart = 0;
    video.timelineDuration = drift::kUsPerSecond;
    video.srcIn = 500'000;
    video.srcOut = 1'500'000;
    drift::Clip audio = video;
    audio.id = QStringLiteral("a1");
    audio.type = drift::ClipType::Audio;
    audio.suppressEmbeddedAudio = false;
    audio.volume.setKeyframe(0, 0.5);
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});
    project.tracks()[0].clips.append(video);
    project.tracks()[1].clips.append(audio);
    state.selectClip(0, 0);

    state.stabilize()->run(0, 0);
    QTRY_VERIFY_WITH_TIMEOUT(!state.project()->tracks().at(0).clips.at(0).stabilizing, 120'000);
    // On a runner whose driver only offers OpenGL 3.0 the preview's warning can land last; the
    // swap below is what this test is about.
    if (!state.lastMessage().contains(QStringLiteral("OpenGL")))
        QCOMPARE(state.lastMessage(), QStringLiteral("Stabilized video added to the media bin"));

    const drift::Clip &swapped = state.project()->tracks().at(0).clips.at(0);
    const drift::MediaAsset *stabilized = state.project()->asset(swapped.assetId);
    QVERIFY(stabilized);
    QVERIFY(stabilized->id != assetId);
    QCOMPARE(stabilized->name, QStringLiteral("shaky (stabilized)"));
    QCOMPARE(swapped.path, stabilized->path);
    QCOMPARE(stabilized->generator.value(QStringLiteral("sourceAssetId")).toString(), assetId);
    QCOMPARE(stabilized->generator.value(QStringLiteral("sourceInUs")).toInteger(), 500'000);
    // The render starts at the old in-point and holds only the range, with the audio.
    QCOMPARE(swapped.srcIn, 0);
    QCOMPARE(swapped.srcOut, drift::kUsPerSecond);
    const MediaInfo info = MediaProbe::probe(stabilized->path);
    QVERIFY(info.ok);
    QVERIFY(qAbs(info.durationUs - drift::kUsPerSecond) <= 50'000);
    QVERIFY(std::any_of(info.streams.begin(), info.streams.end(), [](const StreamInfo &stream) {
        return stream.type == StreamInfo::Type::Audio;
    }));

    QVERIFY(swapped.linkId.isEmpty());
    QVERIFY(!swapped.suppressEmbeddedAudio);
    QCOMPARE(swapped.volume.evaluateAt(0), 0.5);
    QVERIFY(state.project()->tracks().at(1).clips.isEmpty());
    QCOMPARE(swapped.stabilizeAppliedMode, drift::StabilizeMode::Bake);

    state.undo();
    const drift::Clip &restored = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(restored.assetId, assetId);
    QCOMPARE(restored.srcIn, 500'000);
    QCOMPARE(restored.linkId, QStringLiteral("pair"));
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
}

namespace {

// A clip's effect stack no longer lives on the clip: it sits on the adjustment linked to it, in
// one of its track's nested lanes. These resolve it the way the app does, so the tests below
// assert what a clip *has* rather than where it happens to be stored.
const drift::Clip *adjustmentFor(const drift::Project &project, const QString &clipId,
                                 drift::AdjustmentKind kind)
{
    for (const drift::Track &track : project.tracks()) {
        if (!track.isAdjustmentLane())
            continue;
        for (const drift::Clip &adjustment : track.clips) {
            if (adjustment.adjustmentKind == kind && adjustment.linkedClipId == clipId)
                return &adjustment;
        }
    }
    return nullptr;
}

QList<drift::Effect> videoEffectsOf(const drift::Project &project, const drift::Clip &clip)
{
    const drift::Clip *host =
        adjustmentFor(project, clip.id, drift::AdjustmentKind::VideoEffects);
    return host ? host->effects : clip.effects;
}

QList<drift::Effect> audioEffectsOf(const drift::Project &project, const drift::Clip &clip)
{
    const drift::Clip *host =
        adjustmentFor(project, clip.id, drift::AdjustmentKind::AudioEffects);
    return host ? host->audioEffects : clip.audioEffects;
}

// Adding an effect inserts a lane track, so a literal track index written before that no longer
// points where it did. This finds the nth track that actually carries media.
int mediaTrackIndex(const drift::Project &project, int nth)
{
    int seen = 0;
    for (int i = 0; i < project.tracks().size(); ++i) {
        if (project.tracks().at(i).isAdjustment())
            continue;
        if (seen++ == nth)
            return i;
    }
    return -1;
}

const drift::Clip &mediaClip(const drift::Project &project, int trackNth, int clipIndex)
{
    return project.tracks().at(mediaTrackIndex(project, trackNth)).clips.at(clipIndex);
}


bool writeSimpleZipForTest(const QString &outPath, const QList<QPair<QString, QByteArray>> &files)
{
    QFile out(outPath);
    if (!out.open(QIODevice::WriteOnly))
        return false;

    struct EntryRecord {
        QString name;
        quint32 crc = 0;
        quint32 size = 0;
        quint32 localOffset = 0;
    };
    QList<EntryRecord> records;

    for (const auto &file : files) {
        EntryRecord rec;
        rec.name = file.first;
        rec.size = static_cast<quint32>(file.second.size());
        rec.crc = crc32(0L, reinterpret_cast<const Bytef *>(file.second.constData()), rec.size);
        rec.localOffset = static_cast<quint32>(out.pos());

        const QByteArray nameBytes = rec.name.toUtf8();
        const quint16 nameLen = static_cast<quint16>(nameBytes.size());

        QByteArray header(30, 0);
        header[0] = 0x50; header[1] = 0x4b; header[2] = 0x03; header[3] = 0x04;
        header[4] = 20; header[5] = 0;
        header[6] = 0; header[7] = 0;
        header[8] = 0; header[9] = 0;
        header[10] = 0; header[11] = 0;
        header[12] = 0; header[13] = 0;
        header[14] = rec.crc & 0xff;
        header[15] = (rec.crc >> 8) & 0xff;
        header[16] = (rec.crc >> 16) & 0xff;
        header[17] = (rec.crc >> 24) & 0xff;
        header[18] = rec.size & 0xff;
        header[19] = (rec.size >> 8) & 0xff;
        header[20] = (rec.size >> 16) & 0xff;
        header[21] = (rec.size >> 24) & 0xff;
        header[22] = rec.size & 0xff;
        header[23] = (rec.size >> 8) & 0xff;
        header[24] = (rec.size >> 16) & 0xff;
        header[25] = (rec.size >> 24) & 0xff;
        header[26] = nameLen & 0xff;
        header[27] = (nameLen >> 8) & 0xff;
        header[28] = 0; header[29] = 0;

        out.write(header);
        out.write(nameBytes);
        out.write(file.second);

        records.append(rec);
    }

    const quint32 cdOffset = static_cast<quint32>(out.pos());
    QByteArray cd;

    for (const auto &rec : records) {
        const QByteArray nameBytes = rec.name.toUtf8();
        const quint16 nameLen = static_cast<quint16>(nameBytes.size());

        QByteArray cdh(46, 0);
        cdh[0] = 0x50; cdh[1] = 0x4b; cdh[2] = 0x01; cdh[3] = 0x02;
        cdh[4] = 20; cdh[5] = 0;
        cdh[6] = 20; cdh[7] = 0;
        cdh[8] = 0; cdh[9] = 0;
        cdh[10] = 0; cdh[11] = 0;
        cdh[12] = 0; cdh[13] = 0;
        cdh[14] = 0; cdh[15] = 0;
        cdh[16] = rec.crc & 0xff;
        cdh[17] = (rec.crc >> 8) & 0xff;
        cdh[18] = (rec.crc >> 16) & 0xff;
        cdh[19] = (rec.crc >> 24) & 0xff;
        cdh[20] = rec.size & 0xff;
        cdh[21] = (rec.size >> 8) & 0xff;
        cdh[22] = (rec.size >> 16) & 0xff;
        cdh[23] = (rec.size >> 24) & 0xff;
        cdh[24] = rec.size & 0xff;
        cdh[25] = (rec.size >> 8) & 0xff;
        cdh[26] = (rec.size >> 16) & 0xff;
        cdh[27] = (rec.size >> 24) & 0xff;
        cdh[28] = nameLen & 0xff;
        cdh[29] = (nameLen >> 8) & 0xff;
        cdh[30] = 0; cdh[31] = 0;
        cdh[32] = 0; cdh[33] = 0;
        cdh[34] = 0; cdh[35] = 0;
        cdh[36] = 0; cdh[37] = 0;
        cdh[38] = 0; cdh[39] = 0; cdh[40] = 0; cdh[41] = 0;
        cdh[42] = rec.localOffset & 0xff;
        cdh[43] = (rec.localOffset >> 8) & 0xff;
        cdh[44] = (rec.localOffset >> 16) & 0xff;
        cdh[45] = (rec.localOffset >> 24) & 0xff;

        cd.append(cdh);
        cd.append(nameBytes);
    }

    const quint32 cdSize = static_cast<quint32>(cd.size());
    out.write(cd);

    QByteArray eocd(22, 0);
    eocd[0] = 0x50; eocd[1] = 0x4b; eocd[2] = 0x05; eocd[3] = 0x06;
    eocd[4] = 0; eocd[5] = 0;
    eocd[6] = 0; eocd[7] = 0;
    const quint16 recCount = static_cast<quint16>(records.size());
    eocd[8] = recCount & 0xff;
    eocd[9] = (recCount >> 8) & 0xff;
    eocd[10] = recCount & 0xff;
    eocd[11] = (recCount >> 8) & 0xff;
    eocd[12] = cdSize & 0xff;
    eocd[13] = (cdSize >> 8) & 0xff;
    eocd[14] = (cdSize >> 16) & 0xff;
    eocd[15] = (cdSize >> 24) & 0xff;
    eocd[16] = cdOffset & 0xff;
    eocd[17] = (cdOffset >> 8) & 0xff;
    eocd[18] = (cdOffset >> 16) & 0xff;
    eocd[19] = (cdOffset >> 24) & 0xff;
    eocd[20] = 0; eocd[21] = 0;

    out.write(eocd);
    return true;
}
} // namespace

void EditorStateTest::mogrtImportIntoExistingProject()
{
    AssetLibrary library;
    AppController state(&library);

    // Add an initial text clip at 0
    state.addTextClip(QStringLiteral("Existing Scene"), 0.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString mogrtPath = dir.filePath(QStringLiteral("overlay.mogrt"));

    const QByteArray defJson = QByteArray(
        "{\n"
        "  \"name\": \"Overlay Title\",\n"
        "  \"sequence\": {\n"
        "    \"duration\": 2.5\n"
        "  },\n"
        "  \"properties\": [\n"
        "    {\n"
        "      \"name\": \"Title\",\n"
        "      \"type\": \"text\",\n"
        "      \"value\": \"Chapter 2\"\n"
        "    }\n"
        "  ]\n"
        "}");

    const QList<QPair<QString, QByteArray>> files = {
        {QStringLiteral("definition.json"), defJson}
    };
    QVERIFY(writeSimpleZipForTest(mogrtPath, files));

    // Place playhead at 5.0 seconds (5,000,000 us)
    state.setPlayheadUs(5000000LL);

    // Import into existing project
    state.projectFile()->importMogrt(QUrl::fromLocalFile(mogrtPath));

    // Existing clip at 0 should be intact
    bool foundExisting = false;
    bool foundImported = false;
    for (const auto &track : state.project()->tracks()) {
        for (const auto &clip : track.clips) {
            if (clip.textContent == QStringLiteral("Existing Scene")) {
                foundExisting = true;
                QCOMPARE(clip.timelineStart, 0LL);
            }
            if (clip.textContent == QStringLiteral("Chapter 2")) {
                foundImported = true;
                QCOMPARE(clip.timelineStart, 5000000LL);
                QCOMPARE(clip.timelineDuration, 2500000LL);
            }
        }
    }

    QVERIFY(foundExisting);
    QVERIFY(foundImported);
}

// resetToDefaultTimeline() only clears the tracks, so New Project used to keep the asset pool,
// name, canvas size, bookmarks and work area of the project it replaced.
void EditorStateTest::newProjectClearsEverything()
{
    AssetLibrary library;
    AppController state(&library);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("clip.mp4");
    asset.kind = drift::MediaKind::Video;
    asset.path = QStringLiteral("/nonexistent/clip.mp4");
    asset.durationUs = drift::secondsToUs(5.0);
    state.project()->addAsset(asset);
    library.syncToProject();
    QCOMPARE(library.count(), 1);

    state.addTextClip(QStringLiteral("Old"), 0.0);
    state.addBookmark(2.0, QStringLiteral("Mark"));
    state.setPlayheadSeconds(1.0);
    state.markWorkAreaIn();
    state.setPlayheadSeconds(3.0);
    state.markWorkAreaOut();
    state.projectFile()->setProjectMetadata(QStringLiteral("Old project"), QStringLiteral("Ada"),
                             QStringLiteral("Notes"));
    state.projectFile()->setProjectSetup(1080, 1920, 60);
    state.setMediaGridMode(false);
    QVERIFY(state.workAreaActive());
    QVERIFY(state.projectFile()->hasUnsavedChanges());

    state.projectFile()->newProject();

    QCOMPARE(library.count(), 0);
    QVERIFY(state.project()->assets().isEmpty());
    QVERIFY(state.project()->assetOrder().isEmpty());
    QCOMPARE(state.projectFile()->projectName(), QStringLiteral("Untitled Project"));
    QCOMPARE(state.projectFile()->projectMetadata().value(QStringLiteral("description")).toString(), QString());
    QCOMPARE(state.bookmarks().size(), 0);
    QVERIFY(!state.workAreaActive());
    QCOMPARE(state.projectFile()->projectWidth(), 1920);
    QCOMPARE(state.projectFile()->projectHeight(), 1080);
    QCOMPARE(state.projectFile()->projectFps(), 30);
    QCOMPARE(state.tracks().size(), 1);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("type")).toString(),
             QStringLiteral("video"));
    QVERIFY(state.project()->tracks().at(0).clips.isEmpty());
    QCOMPARE(state.mediaGridMode(), true);
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QVERIFY(!state.undoAvailable());
}

// Answering the first-run layout chooser is the project taking its initial shape, not an edit, so
// it must not leave a brand-new project dirty with an undo step.
void EditorStateTest::projectSetupOnPristineProjectStaysClean()
{
    AssetLibrary library;
    AppController state(&library);

    state.projectFile()->setProjectSetup(1080, 1920, 60);

    QCOMPARE(state.projectFile()->projectWidth(), 1080);
    QCOMPARE(state.projectFile()->projectHeight(), 1920);
    QCOMPARE(state.projectFile()->projectFps(), 60);
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QVERIFY(!state.undoAvailable());

    // Once there is something to undo back to, it is a real edit again.
    state.addTextClip(QStringLiteral("Titled"), 0.0);
    state.projectFile()->setProjectSetup(1920, 1080, 30);
    QVERIFY(state.projectFile()->hasUnsavedChanges());
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.projectFile()->projectWidth(), 1080);
    QCOMPARE(state.projectFile()->projectHeight(), 1920);
}

// A change of shape keeps what sat in the middle in the middle (0.32.3): a title or lower third centred in
// 16:9 slid to the left edge of the 9:16 frame and was cut in half, because the old frame was anchored on
// its top-left corner.
void EditorStateTest::projectSetupKeepsCentredLayersCentred()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Centred"), 0.0);
    int t = -1;
    int c = -1;
    for (int i = 0; i < state.project()->tracks().size() && t < 0; ++i) {
        for (int j = 0; j < state.project()->tracks().at(i).clips.size(); ++j) {
            if (state.project()->tracks().at(i).clips.at(j).type == drift::ClipType::Text) {
                t = i;
                c = j;
                break;
            }
        }
    }
    QVERIFY(t >= 0);
    {
        drift::Clip &clip = state.project()->tracks()[t].clips[c];
        clip.textAutoFit = false;
        clip.transformX = {};
        clip.transformY = {};
        clip.transformW = {};
        clip.transformH = {};
        clip.transformX.setKeyframe(0, 760.0);
        clip.transformY.setKeyframe(0, 490.0);
        clip.transformW.setKeyframe(0, 400.0);
        clip.transformH.setKeyframe(0, 100.0);
    }

    state.projectFile()->setProjectSetup(1080, 1920, 30);

    const drift::Clip &out = state.project()->tracks().at(t).clips.at(c);
    QCOMPARE(out.transformW.evaluateAt(0), 400.0);
    QCOMPARE(out.transformH.evaluateAt(0), 100.0);
    QCOMPARE(out.transformX.evaluateAt(0) + 200.0, 540.0);
    QCOMPARE(out.transformY.evaluateAt(0) + 50.0, 960.0);

    // And back: the same place it started.
    state.projectFile()->setProjectSetup(1920, 1080, 30);
    const drift::Clip &back = state.project()->tracks().at(t).clips.at(c);
    QCOMPARE(back.transformX.evaluateAt(0), 760.0);
    QCOMPARE(back.transformY.evaluateAt(0), 490.0);
}

void EditorStateTest::projectFpsCanChangeAfterSetup()
{
    AssetLibrary library;
    AppController state(&library);

    QCOMPARE(state.projectFile()->projectFps(), 30);
    QCOMPARE(state.projectFile()->projectWidth(), 1920);
    QCOMPARE(state.projectFile()->projectHeight(), 1080);

    state.projectFile()->setProjectFps(60);
    QCOMPARE(state.projectFile()->projectFps(), 60);
    QCOMPARE(state.projectFile()->projectWidth(), 1920);
    QCOMPARE(state.projectFile()->projectHeight(), 1080);

    state.projectFile()->setProjectFps(0);
    QCOMPARE(state.projectFile()->projectFps(), 1);
    state.projectFile()->setProjectFps(999);
    QCOMPARE(state.projectFile()->projectFps(), 240);
    state.projectFile()->setProjectFps(24);
    QCOMPARE(state.projectFile()->projectFps(), 24);
}

// The picker offers a backend only when its device opens here, and a mode naming one
// this machine lacks has to fall back to Auto rather than to a choice that would never
// engage — settings outlive the GPU they were written on.
void EditorStateTest::decodeModePickerListsOnlyWorkingBackends()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("preview/decodeMode"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });
    QSettings().remove(QStringLiteral("preview/decodeMode"));

    AssetLibrary library;
    AppController state(&library);
    PlaybackEngine *playback = state.playback();

    const QVariantList modes = playback->decodeModes();
    QVERIFY(modes.size() >= 2);
    QCOMPARE(modes.at(0).toMap().value(QStringLiteral("id")).toString(), QStringLiteral("auto"));
    QCOMPARE(modes.at(1).toMap().value(QStringLiteral("id")).toString(), QStringLiteral("software"));

    QStringList hardwareIds;
    for (qsizetype i = 2; i < modes.size(); ++i) {
        const QVariantMap row = modes.at(i).toMap();
        const QString id = row.value(QStringLiteral("id")).toString();
        QVERIFY(id.startsWith(QStringLiteral("hw:")));
        QVERIFY(!row.value(QStringLiteral("label")).toString().isEmpty());
        hardwareIds.append(id);
    }
    QCOMPARE(hardwareIds.size(), drift::hwaccel::availableDecodeBackends().size());

    QCOMPARE(playback->decodeMode(), QStringLiteral("auto"));

    playback->setDecodeMode(QStringLiteral("software"));
    QCOMPARE(playback->decodeMode(), QStringLiteral("software"));

    playback->setDecodeMode(QStringLiteral("hw:nosuchgpu"));
    QCOMPARE(playback->decodeMode(), QStringLiteral("auto"));

    // The previous two-state value resolves to whichever backend the probe would pick.
    playback->setDecodeMode(QStringLiteral("hardware"));
    QCOMPARE(playback->decodeMode(),
             hardwareIds.isEmpty() ? QStringLiteral("auto") : hardwareIds.first());

    for (const QString &id : std::as_const(hardwareIds)) {
        playback->setDecodeMode(id);
        QCOMPARE(playback->decodeMode(), id);
    }
}

// NVDEC while OpenGL draws on the integrated GPU: the row still has to be offered — the user
// may want it for a codec the iGPU cannot decode — but it has to carry the flag and the
// sentence the picker's warning glyph and its confirm dialog both read.
void EditorStateTest::decodeModePickerMarksOffGpuBackends()
{
    const QString liveVendor = drift::hwaccel::renderVendor();
    const auto restore = qScopeGuard([liveVendor] { drift::hwaccel::setRenderVendor(liveVendor); });
    drift::hwaccel::setRenderVendor(QStringLiteral("Intel"));

    AssetLibrary library;
    AppController state(&library);
    PlaybackEngine *playback = state.playback();

    const QVariantList modes = playback->decodeModes();
    QVERIFY(modes.size() >= 2);
    // Auto and Software decode wherever they land; neither can be on the wrong GPU.
    QVERIFY(!modes.at(0).toMap().value(QStringLiteral("warn")).toBool());
    QVERIFY(!modes.at(1).toMap().value(QStringLiteral("warn")).toBool());

    for (qsizetype i = 2; i < modes.size(); ++i) {
        const QVariantMap row = modes.at(i).toMap();
        const bool warn = row.value(QStringLiteral("warn")).toBool();
        const QString note = row.value(QStringLiteral("note")).toString();
        // NVDEC is the one backend bound to a vendor, so on an Intel renderer it is the one
        // that must warn — and every warning has to come with something to show the user.
        QCOMPARE(warn, row.value(QStringLiteral("id")).toString() == QStringLiteral("hw:nvdec"));
        QCOMPARE(note.isEmpty(), !warn);
    }
}

void EditorStateTest::darkModePreferencePersistsAcrossSessions()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("ui/darkMode"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });
    QSettings().remove(QStringLiteral("ui/darkMode"));

    AssetLibrary library;
    {
        AppController state(&library);
        // Never toggled: no override, so the UI is free to follow the OS scheme.
        QVERIFY(!state.preferences()->darkModeOverridden());

        QSignalSpy spy(state.preferences(), &PreferencesController::darkModePreferenceChanged);
        state.preferences()->setDarkModePreference(false);
        QCOMPARE(spy.count(), 1);
        QVERIFY(state.preferences()->darkModeOverridden());
        QCOMPARE(state.preferences()->darkModePreferred(), false);
    }

    AppController relaunched(&library);
    QVERIFY(relaunched.preferences()->darkModeOverridden());
    QCOMPARE(relaunched.preferences()->darkModePreferred(), false);
}

void EditorStateTest::uiScalePersistsAcrossSessions()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    const QByteArray previousScale = qgetenv("QT_SCALE_FACTOR");
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("ui/scale"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
        if (previousScale.isNull())
            qunsetenv("QT_SCALE_FACTOR");
        else
            qputenv("QT_SCALE_FACTOR", previousScale);
    });
    QSettings().remove(QStringLiteral("ui/scale"));

    AssetLibrary library;
    {
        AppController state(&library);
        QCOMPARE(state.preferences()->uiScale(), 1.0);

        QSignalSpy spy(state.preferences(), &PreferencesController::uiScaleChanged);
        state.preferences()->setUiScale(1.3);
        QCOMPARE(spy.count(), 1);
        QCOMPARE(state.preferences()->uiScale(), 1.25);

        state.preferences()->setUiScale(9.0);
        QCOMPARE(state.preferences()->uiScale(), 2.0);
        state.preferences()->setUiScale(0.1);
        QCOMPARE(state.preferences()->uiScale(), 1.0);
        QVERIFY(!QSettings().contains(QStringLiteral("ui/scale")));

        state.preferences()->setUiScale(1.5);
        QCOMPARE(state.preferences()->uiScale(), 1.5);
    }

    AppController relaunched(&library);
    QCOMPARE(relaunched.preferences()->uiScale(), 1.5);

    qunsetenv("QT_SCALE_FACTOR");
    PreferencesController::applyStoredUiScale();
    QCOMPARE(qgetenv("QT_SCALE_FACTOR"), QByteArray("1.5"));

    qputenv("QT_SCALE_FACTOR", "3");
    PreferencesController::applyStoredUiScale();
    QCOMPARE(qgetenv("QT_SCALE_FACTOR"), QByteArray("3"));
}

void EditorStateTest::uiLanguagePersistsAcrossSessions()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings settings;
        settings.remove(QStringLiteral("ui/language"));
        settings.remove(QStringLiteral("ui/languageChosen"));
        settings.remove(QStringLiteral("lastSessionPath"));
        settings.remove(QStringLiteral("recentProjects"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });
    {
        QSettings settings;
        settings.remove(QStringLiteral("ui/language"));
        settings.remove(QStringLiteral("ui/languageChosen"));
        settings.remove(QStringLiteral("lastSessionPath"));
        settings.remove(QStringLiteral("recentProjects"));
    }

    AssetLibrary library;
    {
        AppController state(&library);
        // Brand-new install: no session history, so the first-launch chooser should ask.
        QVERIFY(state.preferences()->needsUiLanguagePrompt());
        QCOMPARE(state.preferences()->uiLanguage(), QString());
        // The chooser's preselection is always one of its concrete entries.
        const QString suggested = state.preferences()->suggestedUiLanguage();
        QVERIFY(!suggested.isEmpty());
        bool listed = false;
        for (const QVariant &entry : state.preferences()->uiLanguages())
            listed = listed || entry.toMap().value(QStringLiteral("id")).toString() == suggested;
        QVERIFY2(listed, qPrintable(suggested));

        QSignalSpy spy(state.preferences(), &PreferencesController::uiLanguageChanged);
        state.preferences()->chooseUiLanguage(QStringLiteral("en"));
        QVERIFY(spy.count() >= 1);
        QCOMPARE(state.preferences()->uiLanguage(), QStringLiteral("en"));
        QVERIFY(!state.preferences()->needsUiLanguagePrompt());
        QCOMPARE(QSettings().value(QStringLiteral("ui/language")).toString(), QStringLiteral("en"));
        QVERIFY(QSettings().value(QStringLiteral("ui/languageChosen")).toBool());
    }

    {
        AppController relaunched(&library);
        QCOMPARE(relaunched.preferences()->uiLanguage(), QStringLiteral("en"));
        QVERIFY(!relaunched.preferences()->needsUiLanguagePrompt());

        relaunched.preferences()->setUiLanguage(QStringLiteral("es"));
        QCOMPARE(relaunched.preferences()->uiLanguage(), QStringLiteral("es"));
    }

    AppController afterSettingsChange(&library);
    QCOMPARE(afterSettingsChange.preferences()->uiLanguage(), QStringLiteral("es"));
    QVERIFY(!afterSettingsChange.preferences()->needsUiLanguagePrompt());

    {
        QSettings settings;
        settings.remove(QStringLiteral("ui/language"));
        settings.remove(QStringLiteral("ui/languageChosen"));
        settings.setValue(QStringLiteral("lastSessionPath"), QStringLiteral("/tmp/used.drift"));
    }
    AppController returningUser(&library);
    QVERIFY(!returningUser.preferences()->needsUiLanguagePrompt());
}

void EditorStateTest::invertTimelineScrollPersistsAcrossSessions()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("timeline/invertScroll"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });
    QSettings().remove(QStringLiteral("timeline/invertScroll"));

    AssetLibrary library;
    {
        AppController state(&library);
        QVERIFY(!state.preferences()->invertTimelineScroll());

        QSignalSpy spy(state.preferences(), &PreferencesController::invertTimelineScrollChanged);
        state.preferences()->setInvertTimelineScroll(true);
        QCOMPARE(spy.count(), 1);
        QVERIFY(state.preferences()->invertTimelineScroll());
        state.preferences()->setInvertTimelineScroll(true);
        QCOMPARE(spy.count(), 1);
    }

    AppController relaunched(&library);
    QVERIFY(relaunched.preferences()->invertTimelineScroll());
}

void EditorStateTest::exportFrameRatePersistsAcrossSessions()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("export"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });
    QSettings().remove(QStringLiteral("export"));

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString outPath = dir.filePath(QStringLiteral("out.mp4"));

    AssetLibrary library;
    {
        AppController state(&library);
        QVERIFY(state.lastExportSettings().isEmpty());

        // The default entry follows the project rather than pinning a rate.
        const QVariantList options = state.exportFrameRateOptions();
        QVERIFY(!options.isEmpty());
        QCOMPARE(options.first().toMap().value(QStringLiteral("id")).toString(),
                 QStringLiteral("project"));
        QCOMPARE(options.first().toMap().value(QStringLiteral("fpsNum")).toInt(), 0);

        QVariantMap settings;
        settings.insert(QStringLiteral("scaleId"), QStringLiteral("source"));
        settings.insert(QStringLiteral("videoCodecId"), QStringLiteral("h264"));
        settings.insert(QStringLiteral("audioCodecId"), QStringLiteral("aac"));
        settings.insert(QStringLiteral("fpsNum"), 30000);
        settings.insert(QStringLiteral("fpsDen"), 1001);

        // The choice is remembered before any encoding starts, so an empty timeline
        // still exercises the write path without needing an encoder.
        QSignalSpy finished(&state, &AppController::exportFinished);
        state.exportWithSettings(QUrl::fromLocalFile(outPath), settings);
        // Must not outlive the worker: it captures `state`.
        QVERIFY(finished.wait(15000));
    }

    AppController relaunched(&library);
    const QVariantMap remembered = relaunched.lastExportSettings();
    QCOMPARE(remembered.value(QStringLiteral("fpsNum")).toInt(), 30000);
    QCOMPARE(remembered.value(QStringLiteral("fpsDen")).toInt(), 1001);
    QCOMPARE(relaunched.lastExportFolder(), dir.path());
}

// A real relaunch re-parses the INI and every value comes back a QString. QML reads
// this map directly, and JavaScript treats the string "false" as truthy — so an
// untyped audioOnly opened the export dialog in audio mode on every launch after
// the first. Writing strings here reproduces that round-trip without a second
// process (same-process QSettings would otherwise serve typed values from cache).
void EditorStateTest::lastExportSettingsNormalisesStringTypedValues()
{
    QStandardPaths::setTestModeEnabled(true);
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTest"));
    const auto restore = qScopeGuard([&] {
        QSettings().remove(QStringLiteral("export"));
        QCoreApplication::setOrganizationName(org);
        QCoreApplication::setApplicationName(app);
        QStandardPaths::setTestModeEnabled(false);
    });

    {
        QSettings store;
        store.remove(QStringLiteral("export"));
        store.beginGroup(QStringLiteral("export"));
        store.setValue(QStringLiteral("scaleId"), QStringLiteral("source"));
        store.setValue(QStringLiteral("videoCodecId"), QStringLiteral("h264"));
        store.setValue(QStringLiteral("audioOnly"), QStringLiteral("false"));
        store.setValue(QStringLiteral("fpsNum"), QStringLiteral("30000"));
        store.setValue(QStringLiteral("fpsDen"), QStringLiteral("1001"));
        store.setValue(QStringLiteral("crf"), QStringLiteral("23"));
        store.endGroup();
    }

    AssetLibrary library;
    AppController state(&library);
    const QVariantMap remembered = state.lastExportSettings();

    // Types, not just values: QML branches on these directly.
    QCOMPARE(remembered.value(QStringLiteral("audioOnly")).typeId(), QMetaType::Bool);
    QCOMPARE(remembered.value(QStringLiteral("audioOnly")).toBool(), false);
    QCOMPARE(remembered.value(QStringLiteral("fpsNum")).typeId(), QMetaType::Int);
    QCOMPARE(remembered.value(QStringLiteral("fpsNum")).toInt(), 30000);
    QCOMPARE(remembered.value(QStringLiteral("fpsDen")).typeId(), QMetaType::Int);
    QCOMPARE(remembered.value(QStringLiteral("crf")).typeId(), QMetaType::Int);
    QCOMPARE(remembered.value(QStringLiteral("crf")).toInt(), 23);
}

void EditorStateTest::textStyleBlendModeKeyframesAndEffects()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hello"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(track >= 0);
    QVERIFY(clip >= 0);

    // Text style: partial update only touches the given keys.
    state.setTextStyle(track, clip,
                       QVariantMap{{"pixelSize", 120}, {"fontWeight", 300},
                                   {"color", QStringLiteral("#ffff0000")}});
    QVariantMap style = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("pixelSize")).toInt(), 120);
    QCOMPARE(style.value(QStringLiteral("fontWeight")).toInt(), 300);
    QCOMPARE(style.value(QStringLiteral("color")).toString(), QStringLiteral("#ffff0000"));

    // Nested animation maps patch-merge like any other key.
    state.setTextStyle(track, clip, QVariantMap{{"animIn", QVariantMap{{"kind", QStringLiteral("pop")},
                                                                       {"duration", 0.25}}}});
    style = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    const QVariantMap animIn = style.value(QStringLiteral("animIn")).toMap();
    QCOMPARE(animIn.value(QStringLiteral("kind")).toString(), QStringLiteral("pop"));
    QCOMPARE(animIn.value(QStringLiteral("duration")).toDouble(), 0.25);
    QCOMPARE(style.value(QStringLiteral("pixelSize")).toInt(), 120); // untouched

    // Presets overwrite the whole style.
    state.applyTextPreset(track, clip, QStringLiteral("title"));
    style = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("pixelSize")).toInt(), 96);
    QCOMPARE(style.value(QStringLiteral("fontWeight")).toInt(), 800);

    // Blend mode.
    state.setClipBlendMode(track, clip, QStringLiteral("multiply"));
    QCOMPARE(state.selectedClipData().value(QStringLiteral("blendMode")).toString(), QStringLiteral("multiply"));

    // Keyframes: add, list, remove.
    state.setClipKeyframe(track, clip, QStringLiteral("opacity"), 0.0, 0.5);
    QVariantList keyframes = state.clipKeyframes(track, clip, QStringLiteral("opacity"));
    QCOMPARE(keyframes.size(), 1);
    QCOMPARE(keyframes.first().toMap().value(QStringLiteral("value")).toDouble(), 0.5);

    // A preview drag announces only the properties it wrote; the full selectedClipData refresh
    // waits for the commit, though a read in between already sees the new value.
    QSignalSpy clipDataSpy(&state, &AppController::selectedClipDataChanged);
    QSignalSpy previewedSpy(&state, &AppController::clipPropertiesPreviewed);
    state.beginPreviewDrag(QStringLiteral("Move clip"));
    state.previewSetClipPosition(track, clip, 100.0, 200.0);
    QCOMPARE(clipDataSpy.count(), 0);
    QCOMPARE(previewedSpy.count(), 1);
    QCOMPARE(previewedSpy.first().at(2).toStringList(), QStringList({QStringLiteral("x"), QStringLiteral("y")}));
    const QVariantMap keys = state.selectedClipData().value(QStringLiteral("keyframes")).toMap();
    const QVariantList xKeys = keys.value(QStringLiteral("x")).toMap().value(QStringLiteral("points")).toList();
    QVERIFY(!xKeys.isEmpty());
    QCOMPARE(xKeys.first().toMap().value(QStringLiteral("value")).toDouble(), 100.0);
    state.commitPreviewDrag();
    QVERIFY(clipDataSpy.count() >= 1);

    state.beginPreviewDrag(QStringLiteral("Resize clip"));
    state.previewSetClipSize(track, clip, 640.0, 360.0);
    state.commitPreviewDrag();
    state.resetClipTransform(track, clip);
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("opacity")).size(), 0);
    // Reset writes a full-canvas layout keyframe at t=0 for each layout track.
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("x")).size(), 1);
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("width")).size(), 1);

    state.removeClipKeyframe(track, clip, QStringLiteral("opacity"), 0.0);
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("opacity")).size(), 0);

    // Effect catalog wiring: add a known effect, tweak its param, remove it.
    const QVariantList catalog = state.effectCatalog();
    QVERIFY(!catalog.isEmpty());

    state.addEffect(track, clip, QStringLiteral("adjust.contrast"));
    QVariantList effects = state.selectedClipData().value(QStringLiteral("effects")).toList();
    QCOMPARE(effects.size(), 1);
    QCOMPARE(state.selectedClipEffects().size(), 1);
    QCOMPARE(effects.first().toMap().value(QStringLiteral("catalogId")).toString(),
             QStringLiteral("adjust.contrast"));

    state.setEffectParam(track, clip, 0, QStringLiteral("contrast"), 2.5);
    effects = state.selectedClipData().value(QStringLiteral("effects")).toList();
    const QVariantList params = effects.first().toMap().value(QStringLiteral("params")).toList();
    QCOMPARE(params.first().toMap().value(QStringLiteral("value")).toDouble(), 2.5);

    // Preview drag coalesces many slider moves into a single undo step.
    state.beginPreviewDrag(QStringLiteral("Edit effect"));
    state.previewSetEffectParam(track, clip, 0, QStringLiteral("contrast"), 1.2);
    state.previewSetEffectParam(track, clip, 0, QStringLiteral("contrast"), 1.8);
    state.commitPreviewDrag();
    effects = state.selectedClipData().value(QStringLiteral("effects")).toList();
    const QVariantList previewParams = effects.first().toMap().value(QStringLiteral("params")).toList();
    QCOMPARE(previewParams.first().toMap().value(QStringLiteral("value")).toDouble(), 1.8);
    QVERIFY(state.undoAvailable());
    state.undo();
    effects = state.selectedClipData().value(QStringLiteral("effects")).toList();
    const QVariantList undoneParams = effects.first().toMap().value(QStringLiteral("params")).toList();
    QCOMPARE(undoneParams.first().toMap().value(QStringLiteral("value")).toDouble(), 2.5);

    state.removeEffect(track, clip, 0);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("effects")).toList().size(), 0);
    QCOMPARE(state.selectedClipEffects().size(), 0);
}

void EditorStateTest::effectParamKeyframes()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Animate me"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    state.addEffect(track, clip, QStringLiteral("adjust.contrast"));

    const QString prop = QStringLiteral("fx.0.contrast");

    // Reading a never-keyed param must not mint a track behind the const accessor.
    QCOMPARE(state.clipKeyframes(track, clip, prop).size(), 0);
    QVariantList params = state.selectedClipData().value(QStringLiteral("effects")).toList()
                              .first().toMap().value(QStringLiteral("params")).toList();
    QCOMPARE(params.first().toMap().value(QStringLiteral("keyframes")).toMap()
                 .value(QStringLiteral("points")).toList().size(), 0);
    QCOMPARE(params.first().toMap().value(QStringLiteral("prop")).toString(), prop);

    // Auto-key off: a slider drag moves the static value without animating the param.
    state.setAutoKeyEnabled(false);
    state.beginPreviewDrag(QStringLiteral("Edit effect"));
    state.previewSetClipKeyframe(track, clip, prop, 0.0, 1.4);
    state.commitPreviewDrag();
    QCOMPARE(state.clipKeyframes(track, clip, prop).size(), 0);
    params = state.selectedClipData().value(QStringLiteral("effects")).toList()
                 .first().toMap().value(QStringLiteral("params")).toList();
    QCOMPARE(params.first().toMap().value(QStringLiteral("value")).toDouble(), 1.4);

    // The diamond forces a key, and the static value tracks it.
    state.setClipKeyframe(track, clip, prop, 0.0, 0.5);
    state.setClipKeyframe(track, clip, prop, 2.0, 2.5);
    QVariantList keys = state.clipKeyframes(track, clip, prop);
    QCOMPARE(keys.size(), 2);
    QCOMPARE(keys.first().toMap().value(QStringLiteral("value")).toDouble(), 0.5);
    QCOMPARE(keys.last().toMap().value(QStringLiteral("seconds")).toDouble(), 2.0);

    // Easing applies to the key at the playhead, not to the whole track, and is reported
    // back on that key rather than on the track it belongs to.
    state.setPlayheadSeconds(0.0);
    state.setKeyframeInterpolation(track, clip, prop, QStringLiteral("ease"));
    keys = state.clipKeyframes(track, clip, prop);
    QCOMPARE(keys.first().toMap().value(QStringLiteral("easing")).toString(),
             QStringLiteral("ease"));
    QVERIFY(!keys.first().toMap().value(QStringLiteral("custom")).toBool());
    // The key at 2.0s was not touched, so it keeps the straight-line default.
    QCOMPARE(keys.last().toMap().value(QStringLiteral("easing")).toString(),
             QStringLiteral("linear"));

    // Dragging a tangent puts the key into a shape no preset describes.
    state.setKeyframeTangents(track, clip, prop, 0.0, 0.0, 0.0, 0.4, 1.7, false);
    keys = state.clipKeyframes(track, clip, prop);
    QVERIFY(keys.first().toMap().value(QStringLiteral("custom")).toBool());
    QVERIFY(std::abs(keys.first().toMap().value(QStringLiteral("outDx")).toDouble() - 0.4) < 1e-6);

    // Hold overrides the tangents when evaluated but does not destroy them, so switching it
    // back off restores the shape the user drew instead of silently flattening it.
    state.setKeyframeHold(track, clip, prop, 0.0, true);
    keys = state.clipKeyframes(track, clip, prop);
    QVERIFY(keys.first().toMap().value(QStringLiteral("hold")).toBool());
    QCOMPARE(keys.first().toMap().value(QStringLiteral("easing")).toString(),
             QStringLiteral("hold"));

    state.setKeyframeHold(track, clip, prop, 0.0, false);
    keys = state.clipKeyframes(track, clip, prop);
    QVERIFY(!keys.first().toMap().value(QStringLiteral("hold")).toBool());
    QVERIFY(std::abs(keys.first().toMap().value(QStringLiteral("outDx")).toDouble() - 0.4) < 1e-6);
    QVERIFY(keys.first().toMap().value(QStringLiteral("custom")).toBool());

    state.removeClipKeyframe(track, clip, prop, 2.0);
    QCOMPARE(state.clipKeyframes(track, clip, prop).size(), 1);

    // An out-of-range effect index resolves to nothing rather than crashing.
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("fx.9.contrast")).size(), 0);
}

void EditorStateTest::depthEffectEditorStateResolvesHandles()
{
    AssetLibrary library;
    AppController state(&library);
    // Without an effect with handles there is nothing to draw.
    state.addTextClip(QStringLiteral("Lit"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(state.preview()->depthEffectEditorState().isEmpty());

    state.addEffect(track, clip, QStringLiteral("adjust.contrast"));
    state.addEffect(track, clip, QStringLiteral("depth.relight"));
    state.addEffect(track, clip, QStringLiteral("depth.focus"));
    state.setPlayheadSeconds(1.0);

    QVariantMap editor = state.preview()->depthEffectEditorState();
    QVERIFY(editor.value(QStringLiteral("hasFrame")).toBool());
    QVariantList effects = editor.value(QStringLiteral("effects")).toList();
    QCOMPARE(effects.size(), 2);
    // Indices are the stack's, so the overlay's "fx.<i>.<key>" writes land on the right effect.
    QCOMPARE(effects.at(0).toMap().value(QStringLiteral("index")).toInt(), 1);
    QCOMPARE(effects.at(1).toMap().value(QStringLiteral("index")).toInt(), 2);
    QVariantMap relight = effects.at(0).toMap().value(QStringLiteral("params")).toMap();
    // Defaults are filled in for parameters the clip never set.
    QVERIFY(relight.value(QStringLiteral("light1_enabled")).toBool());
    QCOMPARE(relight.value(QStringLiteral("light1_x")).toDouble(), 0.2);

    // A handle drag writes the static value while the parameter is not animated...
    state.setAutoKeyEnabled(false);
    state.beginPreviewDrag(QStringLiteral("Move light"));
    state.previewSetClipKeyframe(track, clip, QStringLiteral("fx.1.light1_x"), 1.0, 0.6);
    state.commitPreviewDrag();
    relight = state.preview()->depthEffectEditorState().value(QStringLiteral("effects")).toList()
                  .at(0).toMap().value(QStringLiteral("params")).toMap();
    QCOMPARE(relight.value(QStringLiteral("light1_x")).toDouble(), 0.6);

    // ...and once it is, the handle sits where the animation puts it at the playhead.
    state.setClipKeyframe(track, clip, QStringLiteral("fx.1.light1_x"), 0.0, 0.0);
    state.setClipKeyframe(track, clip, QStringLiteral("fx.1.light1_x"), 2.0, 1.0);
    relight = state.preview()->depthEffectEditorState().value(QStringLiteral("effects")).toList()
                  .at(0).toMap().value(QStringLiteral("params")).toMap();
    QVERIFY(std::abs(relight.value(QStringLiteral("light1_x")).toDouble() - 0.5) < 1e-6);

    // A disabled effect draws no handles.
    state.setEffectEnabled(track, clip, 1, false);
    effects = state.preview()->depthEffectEditorState().value(QStringLiteral("effects")).toList();
    QCOMPARE(effects.size(), 1);
    QCOMPARE(effects.at(0).toMap().value(QStringLiteral("catalogId")).toString(),
             QStringLiteral("depth.focus"));
}

void EditorStateTest::behindSubjectTargetsAChosenClip()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    project.tracks().clear();
    for (int i = 0; i < 3; ++i)
        project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    // A title on top, two stills beneath it, the lower one estimated.
    const auto still = [&](const QString &id, const QString &name, int track) {
        drift::Clip clip;
        clip.id = id;
        clip.name = name;
        clip.type = drift::ClipType::Image;
        clip.path = QStringLiteral("/tmp/%1.png").arg(id);
        clip.timelineDuration = drift::secondsToUs(4.0);
        clip.srcOut = clip.timelineDuration;
        project.tracks()[track].clips.append(clip);
    };
    drift::Clip title;
    title.id = QStringLiteral("title");
    title.type = drift::ClipType::Text;
    title.textContent = QStringLiteral("Behind");
    title.timelineDuration = drift::secondsToUs(4.0);
    project.tracks()[0].clips.append(title);
    still(QStringLiteral("near"), QStringLiteral("Overlay"), 1);
    still(QStringLiteral("far"), QStringLiteral("Interview"), 2);
    project.tracks()[2].clips[0].depthPath = QStringLiteral("/tmp/far.driftdepth");

    state.addEffect(0, 0, QStringLiteral("depth.occlude"));
    state.selectClip(0, 0);
    state.setPlayheadSeconds(1.0);

    const QVariantList candidates = state.effectClipCandidates(0, 0);
    QCOMPARE(candidates.size(), 2);
    QCOMPARE(candidates.at(0).toMap().value(QStringLiteral("id")).toString(), QStringLiteral("near"));
    QCOMPARE(candidates.at(1).toMap().value(QStringLiteral("name")).toString(), QStringLiteral("Interview"));
    QVERIFY(candidates.at(1).toMap().value(QStringLiteral("hasDepth")).toBool());

    // Automatic is the nearest clip beneath, depth or not — the same one the renderer uses.
    QVariantMap target = state.effectClipTarget(0, 0, 0, QStringLiteral("target"));
    QCOMPARE(target.value(QStringLiteral("id")).toString(), QStringLiteral("near"));
    QVERIFY(!target.value(QStringLiteral("explicit")).toBool());
    QVERIFY(!target.value(QStringLiteral("hasDepth")).toBool());

    QVERIFY(state.setEffectClipParam(0, 0, 0, QStringLiteral("target"), QStringLiteral("far")));
    target = state.effectClipTarget(0, 0, 0, QStringLiteral("target"));
    QCOMPARE(target.value(QStringLiteral("id")).toString(), QStringLiteral("far"));
    QVERIFY(target.value(QStringLiteral("explicit")).toBool());
    QVERIFY(target.value(QStringLiteral("hasDepth")).toBool());
    // Adding the effect gave the title an adjustment lane, so indices are checked by what they
    // point at: they are what the inspector hands to depth.estimate.
    QCOMPARE(project.tracks().at(target.value(QStringLiteral("track")).toInt())
                 .clips.at(target.value(QStringLiteral("clip")).toInt()).id,
             QStringLiteral("far"));

    // Only clip params take a clip id.
    QVERIFY(!state.setEffectClipParam(0, 0, 0, QStringLiteral("depth"), QStringLiteral("far")));

    // One undo step back to automatic.
    state.undo();
    target = state.effectClipTarget(0, 0, 0, QStringLiteral("target"));
    QCOMPARE(target.value(QStringLiteral("id")).toString(), QStringLiteral("near"));
}

void EditorStateTest::effectRemovalRemapsGraphSelection()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Two effects"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    state.addEffect(track, clip, QStringLiteral("adjust.contrast"));
    state.addEffect(track, clip, QStringLiteral("adjust.brightness"));

    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("x"));
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx.0.contrast"));
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx.1.brightness"));
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             (QStringList { QStringLiteral("x"), QStringLiteral("fx.0.contrast"),
                            QStringLiteral("fx.1.brightness") }));

    // Dropping effect 0 must retire its entry and renumber the one above it, or brightness would
    // inherit contrast's folded-away state.
    state.removeEffect(track, clip, 0);
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             (QStringList { QStringLiteral("x"), QStringLiteral("fx.0.brightness") }));
}

void EditorStateTest::previewDragUndoEdges()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Nudge me"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    const double x0 = state.propertyValueAt(track, clip, QStringLiteral("x"), 0.0, 0.0);

    // A press and release with no movement leaves no undo step: the next undo is the add.
    state.beginPreviewDrag(QStringLiteral("Move clip"));
    state.commitPreviewDrag();
    QVERIFY(!state.previewDragActive());

    // A keyboard nudge begins its own drag, whose "before" must predate the write, and lands as
    // one undo step once the nudges stop.
    state.previewSetClipPosition(track, clip, x0 + 10.0, 0.0);
    state.previewSetClipPosition(track, clip, x0 + 20.0, 0.0);
    QVERIFY(state.previewDragActive());
    QTRY_VERIFY_WITH_TIMEOUT(!state.previewDragActive(), 2000);
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("x"), 0.0, 0.0), x0 + 20.0);
    state.undo();
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("x"), 0.0, 0.0), x0);

    state.undo();
    QVERIFY(state.clipAt(track, clip).isEmpty());
}

void EditorStateTest::previewSetTextRectScalesPixelSize()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Resize me"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();

    const QVariantMap before = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    const int basePixelSize = before.value(QStringLiteral("pixelSize")).toInt();
    QVERIFY(basePixelSize > 0);

    // Dragging a corner handle scales the glyphs with the box, not just the wrap container.
    state.beginPreviewDrag(QStringLiteral("Resize text"));
    state.previewSetTextRect(track, clip, 10.0, 20.0, 800.0, 600.0, basePixelSize * 2);
    state.commitPreviewDrag();

    QVariantMap after = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    QCOMPARE(after.value(QStringLiteral("pixelSize")).toInt(), basePixelSize * 2);
    const QVariantMap keys = state.selectedClipData().value(QStringLiteral("keyframes")).toMap();
    const QVariantList widthKeys =
        keys.value(QStringLiteral("width")).toMap().value(QStringLiteral("points")).toList();
    QCOMPARE(widthKeys.first().toMap().value(QStringLiteral("value")).toDouble(), 800.0);

    // The size and the rect land in one undo entry, so a single undo restores both.
    state.undo();
    after = state.selectedClipData().value(QStringLiteral("textStyle")).toMap();
    QCOMPARE(after.value(QStringLiteral("pixelSize")).toInt(), basePixelSize);
}

void EditorStateTest::fontCatalogIsExposedToQml()
{
    AssetLibrary library;
    AppController state(&library);

    const QVariantList catalog = state.fontCatalog();
    if (catalog.isEmpty())
        QSKIP("font bundle not present — see recipes/fetch-fonts.py in drift-addons");

    // Every key the FontPicker delegate and the weight combo read must actually arrive.
    for (const QVariant &entry : catalog) {
        const QVariantMap family = entry.toMap();
        QVERIFY(!family.value(QStringLiteral("family")).toString().isEmpty());
        QVERIFY(!family.value(QStringLiteral("qtFamily")).toString().isEmpty());
        QVERIFY(!family.value(QStringLiteral("categoryLabel")).toString().isEmpty());
        QVERIFY(!family.value(QStringLiteral("weights")).toList().isEmpty());
    }

    const auto findFamily = [&](const QString &name) {
        for (const QVariant &entry : catalog) {
            if (entry.toMap().value(QStringLiteral("family")).toString() == name)
                return entry.toMap();
        }
        return QVariantMap{};
    };

    const QVariantMap anton = findFamily(QStringLiteral("Anton"));
    QCOMPARE(anton.value(QStringLiteral("weights")).toList().size(), 1);
    QCOMPARE(anton.value(QStringLiteral("hasItalic")).toBool(), false);

    const QVariantMap montserrat = findFamily(QStringLiteral("Montserrat"));
    QVERIFY(montserrat.value(QStringLiteral("weights")).toList().size() >= 6);
    QCOMPARE(montserrat.value(QStringLiteral("hasItalic")).toBool(), true);

    QVERIFY(!state.fontCategories().isEmpty());
}

void EditorStateTest::effectBrowserCategoriesAndApply()
{
    AssetLibrary library;
    AppController state(&library);

    // Built-in categories (color first), plus extras contributed by bundled effect packages.
    // Counting exactly would just be a tally of how many packages ship today.
    const QVariantList categories = state.effectCategories();
    QVERIFY(categories.size() >= 5);
    QCOMPARE(categories.first().toMap().value(QStringLiteral("id")).toString(), QStringLiteral("color"));
    QCOMPARE(categories.first().toMap().value(QStringLiteral("label")).toString(),
             QStringLiteral("Color"));

    const QVariantList catalog = state.effectCatalog();
    QVERIFY(catalog.size() >= 16);

    QSet<QString> categoryIds;
    for (const QVariant &category : categories)
        categoryIds.insert(category.toMap().value(QStringLiteral("id")).toString());

    for (const QVariant &entry : catalog) {
        const QVariantMap preset = entry.toMap();
        QVERIFY(categoryIds.contains(preset.value(QStringLiteral("category")).toString()));
        QVERIFY(!preset.value(QStringLiteral("categoryLabel")).toString().isEmpty());
    }

    state.addTextClip(QStringLiteral("FX"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(track >= 0);
    QVERIFY(clip >= 0);

    state.addEffect(track, clip, QStringLiteral("rgb_split"));
    QVariantList effects = state.selectedClipData().value(QStringLiteral("effects")).toList();
    QCOMPARE(effects.size(), 1);
    QCOMPARE(state.selectedClipEffects().size(), 1);
    QCOMPARE(effects.first().toMap().value(QStringLiteral("catalogId")).toString(),
             QStringLiteral("rgb_split"));
    QCOMPARE(effects.first().toMap().value(QStringLiteral("label")).toString(), QStringLiteral("RGB Split"));
    QCOMPARE(videoEffectsOf(*state.project(),
                            state.project()->tracks()[track].clips[clip]).size(), 1);

    state.removeEffect(track, clip, 0);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("effects")).toList().size(), 0);
    QCOMPARE(state.selectedClipEffects().size(), 0);
    QCOMPARE(videoEffectsOf(*state.project(),
                            state.project()->tracks()[track].clips[clip]).size(), 0);
}

void EditorStateTest::multiSelectClipboardGuidesAndShortcuts()
{
    AssetLibrary library;
    AppController state(&library);

    state.addTextClip(QStringLiteral("A"), 0.0);
    state.addTextClip(QStringLiteral("B"), 2.0);

    const int track = state.selectedTrack();
    QVERIFY(track >= 0);

    // Build a two-clip selection.
    state.selectClip(track, 0);
    state.addToSelection(track, 1);
    QCOMPARE(state.selection().size(), 2);
    QVERIFY(state.selectionContains(track, 0));
    QVERIFY(state.selectionContains(track, 1));

    // Copy/paste at playhead keeps both clips.
    state.setPlayheadSeconds(10.0);
    state.copySelection();
    state.pasteAtPlayhead();
    QCOMPARE(state.tracks().at(track).toMap().value(QStringLiteral("clips")).toList().size(), 4);

    // Nudge and cut do not crash and remain undoable.
    state.nudgeSelection(0.25);
    QVERIFY(state.undoAvailable());
    state.cutSelection();
    QVERIFY(state.tracks().at(track).toMap().value(QStringLiteral("clips")).toList().size() <= 2);

    // Guides state is writable.
    state.preview()->setGuidesEnabled(true);
    QCOMPARE(state.preview()->guidesEnabled(), true);
    state.setGuideSetActive(QStringLiteral("safe"), true);
    QVERIFY(!state.guideItems().isEmpty());

    // Shortcut/action layer wiring.
    state.setShortcut(QStringLiteral("nudgeRight"), QStringLiteral("Ctrl+Alt+Right"));
    QCOMPARE(state.shortcutFor(QStringLiteral("nudgeRight")), QStringLiteral("Ctrl+Alt+Right"));

    bool found = false;
    for (const QVariant &entry : state.actions()) {
        const QVariantMap action = entry.toMap();
        if (action.value(QStringLiteral("id")).toString() != QStringLiteral("nudgeRight"))
            continue;
        QCOMPARE(action.value(QStringLiteral("shortcut")).toString(), QStringLiteral("Ctrl+Alt+Right"));
        found = true;
    }
    QVERIFY(found);

    state.triggerAction(QStringLiteral("toggleGuides"));
    QCOMPARE(state.preview()->guidesEnabled(), false);
}

static void appendAdjacentShapeClips(drift::Project &project, drift::TimeUs gapUs = 0)
{
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clipA;
    clipA.id = QStringLiteral("clip-a");
    clipA.type = drift::ClipType::Shape;
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(2.0);

    drift::Clip clipB;
    clipB.id = QStringLiteral("clip-b");
    clipB.type = drift::ClipType::Shape;
    clipB.timelineStart = clipA.timelineEnd() + gapUs;
    clipB.timelineDuration = drift::secondsToUs(2.0);

    project.tracks()[0].clips.append(clipA);
    project.tracks()[0].clips.append(clipB);
}

static void appendCombinedVideoClip(drift::Project &project)
{
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-video");
    asset.path = QStringLiteral("/tmp/video.mp4");
    asset.name = QStringLiteral("Video");
    asset.kind = drift::MediaKind::Video;
    asset.durationUs = drift::secondsToUs(4.0);
    asset.sampleRate = 48000;
    asset.channels = 2;
    project.assets().insert(asset.id, asset);
    project.assetOrder().append(asset.id);

    drift::Clip video;
    video.id = QStringLiteral("clip-video");
    video.assetId = asset.id;
    video.type = drift::ClipType::Video;
    video.name = asset.name;
    video.path = asset.path;
    video.timelineStart = 0;
    video.timelineDuration = drift::secondsToUs(4.0);
    video.srcIn = 0;
    video.srcOut = drift::secondsToUs(4.0);

    project.tracks()[0].clips.append(video);
}

static void appendLinkedVideoAudioPair(drift::Project &project)
{
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-video");
    asset.path = QStringLiteral("/tmp/video.mp4");
    asset.name = QStringLiteral("Video");
    asset.kind = drift::MediaKind::Video;
    asset.durationUs = drift::secondsToUs(4.0);
    asset.sampleRate = 48000;
    asset.channels = 2;
    project.assets().insert(asset.id, asset);
    project.assetOrder().append(asset.id);

    const QString linkId = QStringLiteral("link-1");

    drift::Clip video;
    video.id = QStringLiteral("clip-video");
    video.linkId = linkId;
    video.suppressEmbeddedAudio = true;
    video.assetId = asset.id;
    video.type = drift::ClipType::Video;
    video.name = asset.name;
    video.path = asset.path;
    video.timelineStart = 0;
    video.timelineDuration = drift::secondsToUs(4.0);
    video.srcIn = 0;
    video.srcOut = drift::secondsToUs(4.0);

    drift::Clip audio;
    audio.id = QStringLiteral("clip-audio");
    audio.linkId = linkId;
    audio.assetId = asset.id;
    audio.type = drift::ClipType::Audio;
    audio.name = asset.name;
    audio.path = asset.path;
    audio.timelineStart = 0;
    audio.timelineDuration = drift::secondsToUs(4.0);
    audio.srcIn = 0;
    audio.srcOut = drift::secondsToUs(4.0);

    project.tracks()[0].clips.append(video);
    project.tracks()[1].clips.append(audio);
}

// Separating audio and unlinking are two different operations: a combined clip carries its audio
// inside the video clip and has nothing to unlink, and separating it produces a linked pair that
// still moves together until the link itself is broken.
static void appendSubtitleLane(drift::Project &project)
{
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Subtitle});
    const double starts[] = {0.0, 5.0, 12.0};
    for (int i = 0; i < 3; ++i) {
        drift::Clip clip;
        clip.id = QStringLiteral("sub-%1").arg(i);
        clip.type = drift::ClipType::Subtitle;
        clip.timelineStart = drift::secondsToUs(starts[i]);
        clip.timelineDuration = drift::secondsToUs(2.0);
        clip.srcOut = clip.timelineDuration;
        clip.textStyle.pixelSize = 40 + i;
        clip.subtitleCues = {drift::SubtitleCue{0, drift::secondsToUs(1.0), QStringLiteral("cue %1").arg(i)}};
        project.tracks()[0].clips.append(clip);
    }
}

static QVariantMap clipPair(int track, int clip)
{
    return {{QStringLiteral("track"), track}, {QStringLiteral("clip"), clip}};
}

void EditorStateTest::mergeSelectedSubtitleClips()
{
    AssetLibrary library;
    AppController state(&library);
    appendSubtitleLane(*state.project());

    state.setSelection({clipPair(0, 2), clipPair(0, 0), clipPair(0, 1)});
    QVERIFY(state.canMergeSelection());
    state.mergeSelectedClips();

    const QList<drift::Clip> &clips = state.project()->tracks().at(0).clips;
    QCOMPARE(clips.size(), 1);
    const drift::Clip &merged = clips.at(0);
    QCOMPARE(merged.id, QStringLiteral("sub-0"));
    QCOMPARE(qRound(merged.textStyle.pixelSize), 40);
    QCOMPARE(merged.timelineStart, drift::TimeUs{0});
    QCOMPARE(merged.timelineDuration, drift::secondsToUs(14.0));
    QCOMPARE(merged.subtitleCues.size(), 3);
    QCOMPARE(merged.subtitleCues.at(1).startUs, drift::secondsToUs(5.0));
    QCOMPARE(merged.subtitleCues.at(2).startUs, drift::secondsToUs(12.0));
    QCOMPARE(merged.subtitleCues.at(2).text, QStringLiteral("cue 2"));

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 3);
}

void EditorStateTest::mergeAllSubtitlesOnTrackIgnoresSelection()
{
    AssetLibrary library;
    AppController state(&library);
    appendSubtitleLane(*state.project());

    state.selectClip(0, 1);
    QVERIFY(!state.canMergeSelection());
    QVERIFY(state.canMergeAllSubtitlesOnTrack(0));
    QVERIFY(!state.canMergeAllSubtitlesOnTrack(3));
    state.mergeAllSubtitlesOnTrack(0);

    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).subtitleCues.size(), 3);
    QVERIFY(!state.canMergeAllSubtitlesOnTrack(0));
}

void EditorStateTest::mergeTwoMediaClipsUnchanged()
{
    AssetLibrary library;
    AppController state(&library);
    appendCombinedVideoClip(*state.project());
    drift::Track &track = state.project()->tracks()[0];
    drift::Clip tail;
    QVERIFY(drift::splitClipAtOffset(track.clips[0], tail, drift::secondsToUs(2.0)));
    tail.id = QStringLiteral("clip-video-tail");
    track.clips.append(tail);
    drift::Clip third = tail;
    third.id = QStringLiteral("clip-video-third");
    third.timelineStart = drift::secondsToUs(10.0);
    track.clips.append(third);

    state.setSelection({clipPair(0, 0), clipPair(0, 1), clipPair(0, 2)});
    QVERIFY(!state.canMergeSelection());

    state.setSelection({clipPair(0, 0), clipPair(0, 1)});
    QVERIFY(state.canMergeSelection());
    state.mergeSelectedClips();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(4.0));
}

void EditorStateTest::exportSubtitleFileTimelineTimes()
{
    AssetLibrary library;
    AppController state(&library);
    appendSubtitleLane(*state.project());
    state.project()->tracks()[0].clips[2].timelineStart = drift::secondsToUs(90.0);

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString local = dir.filePath(QStringLiteral("local.srt"));
    const QString absolute = dir.filePath(QStringLiteral("absolute.srt"));
    QVERIFY(state.exportSubtitleFile(0, 2, QUrl::fromLocalFile(local)));
    QVERIFY(state.exportSubtitleFile(0, 2, QUrl::fromLocalFile(absolute), true));

    auto read = [](const QString &path) {
        QFile file(path);
        return file.open(QIODevice::ReadOnly) ? QString::fromUtf8(file.readAll()) : QString();
    };
    QVERIFY(read(local).contains(QStringLiteral("00:00:00,000 --> 00:00:01,000")));
    QVERIFY(read(absolute).contains(QStringLiteral("00:01:30,000 --> 00:01:31,000")));
}

void EditorStateTest::generateSubtitlesRefusesOverlappingSources()
{
    AssetLibrary library;
    AppController state(&library);
    appendCombinedVideoClip(*state.project());
    drift::Clip other = state.project()->tracks().at(0).clips.at(0);
    other.id = QStringLiteral("clip-video-2");
    other.timelineStart = drift::secondsToUs(2.0);
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});
    state.project()->tracks()[1].clips.append(other);

    state.setSelection({clipPair(0, 0), clipPair(1, 0)});
    QVERIFY(!state.generateSubtitlesForSelection());
    QVERIFY(!state.subtitleGenerating());
}

void EditorStateTest::separateAudioFromCombinedClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendCombinedVideoClip(*state.project());

    QCOMPARE(state.project()->tracks().size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);

    state.selectClip(0, 0);
    QVERIFY(state.canSeparateAudioSelection());
    QVERIFY(!state.canUnlinkSelection());
    QVERIFY(state.selectionContains(0, 0));

    state.moveClip(0, 0, 2.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(2.0));

    state.selectClip(0, 0);
    state.separateAudioFromSelection();
    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    // The video must stop playing the audio it just handed over.
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).suppressEmbeddedAudio, true);

    // The two halves come out linked, so there is now something to unlink.
    state.selectClip(0, 0);
    QVERIFY(state.canUnlinkSelection());
    QVERIFY(!state.canSeparateAudioSelection());
}


// Delete follows the same relationship semantics as move/trim:
//
//   linked video + audio
//       deleting either side removes the complete pair.
//
//   unlinked video + audio
//       deleting one side leaves the other side untouched.
void EditorStateTest::deleteLinkedPairTogetherAndUnlinkedClipAlone()
{
    auto countClipsOfType =
        [](const drift::Project &project,
           drift::ClipType type) {

        int count = 0;

        for (const drift::Track &track : project.tracks()) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.type == type)
                    ++count;
            }
        }

        return count;
    };

    AssetLibrary library;
    AppController state(&library);

    appendLinkedVideoAudioPair(
        *state.project());

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Video),
        1);

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Audio),
        1);

    // --------------------------------------------------------
    // LINKED:
    // selecting the audio and deleting it must remove BOTH.
    // --------------------------------------------------------

    state.selectClip(1, 0);

    QVERIFY(
        state.canUnlinkSelection());

    state.deleteSelectedClip();

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Video),
        0);

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Audio),
        0);

    // The pair deletion is one project edit.
    state.undo();

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Video),
        1);

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Audio),
        1);

    // --------------------------------------------------------
    // UNLINK:
    // break the relationship first.
    // --------------------------------------------------------

    state.selectClip(0, 0);

    QVERIFY(
        state.canUnlinkSelection());

    state.unlinkSelectedClips();

    QVERIFY(
        !state.canUnlinkSelection());

    // Re-select ONLY the audio after unlinking.
    //
    // The track indexes remain Video 0 / Audio 1 here.
    state.selectClip(1, 0);

    QCOMPARE(
        state.selection().size(),
        1);

    // --------------------------------------------------------
    // UNLINKED:
    // Delete must remove ONLY the audio.
    // --------------------------------------------------------

    state.deleteSelectedClip();

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Video),
        1);

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Audio),
        0);

    // Undo restores just that audio deletion.
    state.undo();

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Video),
        1);

    QCOMPARE(
        countClipsOfType(
            *state.project(),
            drift::ClipType::Audio),
        1);

    // They must remain unlinked after undoing only the deletion.
    state.selectClip(0, 0);

    QVERIFY(
        !state.canUnlinkSelection());
}

void EditorStateTest::linkedFadeCurveSyncsPartner()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());

    state.setClipFade(0, 0, 0.8, 0.4);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeInUs, drift::secondsToUs(0.8));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeInUs, drift::secondsToUs(0.8));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeOutUs, drift::secondsToUs(0.4));

    state.setClipFadeCurve(0, 0, QStringLiteral("equalPower"));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::EqualPower);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeCurve, drift::FadeCurve::EqualPower);

    state.beginPreviewDrag(QStringLiteral("Adjust fade"));
    state.previewSetClipFade(0, 0, 1.0, 0.5);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeInUs, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeOutUs, drift::secondsToUs(0.5));
    state.commitPreviewDrag();
}

void EditorStateTest::customFadeCurveSessionApplyAndCancel()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    state.setClipFade(0, 0, 1.0, 0.0);
    state.setClipFadeCurve(0, 0, QStringLiteral("linear"));

    state.curves()->beginFade(0, 0);
    QVERIFY(state.curves()->fadeActive());
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::Custom);

    state.curves()->setFadePoints(QVariantList{
        QVariantMap{{QStringLiteral("t"), 0.0}, {QStringLiteral("g"), 0.0}},
        QVariantMap{{QStringLiteral("t"), 0.5}, {QStringLiteral("g"), 0.2}},
        QVariantMap{{QStringLiteral("t"), 1.0}, {QStringLiteral("g"), 1.0}},
    });
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeCurve, drift::FadeCurve::Custom);
    QVERIFY(qAbs(state.project()->tracks().at(0).clips.at(0).fadeShape.gainAt(0.5) - 0.2) < 1e-6);

    state.curves()->endFade();
    QVERIFY(!state.curves()->fadeActive());
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::Linear);

    state.curves()->beginFade(0, 0);
    state.curves()->setFadePoints(QVariantList{
        QVariantMap{{QStringLiteral("t"), 0.0}, {QStringLiteral("g"), 0.0}},
        QVariantMap{{QStringLiteral("t"), 0.5}, {QStringLiteral("g"), 0.75}},
        QVariantMap{{QStringLiteral("t"), 1.0}, {QStringLiteral("g"), 1.0}},
    });
    state.curves()->applyFade();
    QVERIFY(!state.curves()->fadeActive());
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::Custom);
    QVERIFY(qAbs(state.project()->tracks().at(0).clips.at(0).fadeShape.gainAt(0.5) - 0.75) < 1e-6);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeCurve, drift::FadeCurve::Custom);
    QVERIFY(qAbs(state.project()->tracks().at(1).clips.at(0).fadeShape.gainAt(0.5) - 0.75) < 1e-6);
}


// Audio separation must mirror the vertical video hierarchy, regardless of the
// order in which the user performs the operation.
//
// Separate in deliberately scrambled order:
//
//     Video 3
//     Video 1
//     Video 2
//
// The final layout must still be:
//
//     Video 1
//     Video 2
//     Video 3
//     Audio 1
//     Audio 2
//     Audio 3
//
// Each audio clip also keeps the linkId of its corresponding video.
void EditorStateTest::separatedAudioTracksMirrorVideoHierarchy()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Project *project = state.project();
    project->tracks().clear();

    for (int i = 0; i < 3; ++i) {
        const QString suffix = QString::number(i + 1);
        const QString assetId =
            QStringLiteral("hierarchy-asset-%1").arg(suffix);

        drift::MediaAsset asset;
        asset.id = assetId;
        asset.name =
            QStringLiteral("video-%1.mp4").arg(suffix);
        asset.path =
            QStringLiteral("/tmp/video-%1.mp4").arg(suffix);
        asset.kind = drift::MediaKind::Video;
        asset.durationUs = drift::secondsToUs(5.0);
        asset.hasAudioKnown = true;
        asset.hasAudio = true;
        asset.channels = 2;
        asset.sampleRate = 48000;

        project->assets().insert(asset.id, asset);
        project->assetOrder().append(asset.id);

        drift::Clip clip;
        clip.id =
            QStringLiteral("hierarchy-video-%1").arg(suffix);
        clip.assetId = asset.id;
        clip.name = asset.name;
        clip.path = asset.path;
        clip.type = drift::ClipType::Video;
        clip.timelineStart = 0;
        clip.timelineDuration = drift::secondsToUs(5.0);
        clip.srcIn = 0;
        clip.srcOut = drift::secondsToUs(5.0);

        drift::Track track;
        track.type = drift::TrackType::Video;
        track.clips.append(clip);

        project->tracks().append(track);
    }

    library.syncToProject();

    QCOMPARE(project->tracks().size(), 3);

    // Intentionally separate out of visual order.
    state.selectClip(2, 0);
    state.separateAudioFromSelection();

    state.selectClip(0, 0);
    state.separateAudioFromSelection();

    state.selectClip(1, 0);
    state.separateAudioFromSelection();

    QCOMPARE(project->tracks().size(), 6);

    // Videos stay grouped at the top.
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(
            project->tracks().at(i).type,
            drift::TrackType::Video);

        QCOMPARE(
            project->tracks().at(i).clips.size(),
            1);
    }

    // Audio stays grouped below the videos.
    for (int i = 0; i < 3; ++i) {
        const int audioTrackIndex = 3 + i;

        QCOMPARE(
            project->tracks().at(audioTrackIndex).type,
            drift::TrackType::Audio);

        QCOMPARE(
            project->tracks().at(audioTrackIndex).clips.size(),
            1);

        const drift::Clip &video =
            project->tracks().at(i).clips.at(0);

        const drift::Clip &audio =
            project->tracks().at(audioTrackIndex).clips.at(0);

        QCOMPARE(audio.assetId, video.assetId);

        QVERIFY(!video.linkId.isEmpty());

        QCOMPARE(audio.linkId, video.linkId);

        QVERIFY(video.suppressEmbeddedAudio);
    }

    // One undo reverts only the most recent separation.
    state.undo();

    QCOMPARE(project->tracks().size(), 5);

    // Redo must reconstruct exactly the same hierarchy.
    state.redo();

    QCOMPARE(project->tracks().size(), 6);

    for (int i = 0; i < 3; ++i) {
        QCOMPARE(
            project->tracks().at(i).type,
            drift::TrackType::Video);

        QCOMPARE(
            project->tracks().at(3 + i).type,
            drift::TrackType::Audio);

        QCOMPARE(
            project->tracks().at(3 + i).clips.at(0).linkId,
            project->tracks().at(i).clips.at(0).linkId);
    }
}

void EditorStateTest::linkedAudioUnlinkAndMove()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());

    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);

    state.selectClip(0, 0);
    QVERIFY(state.canUnlinkSelection());
    QVERIFY(state.selectionContains(0, 0));

    // Linked: moving the video carries its audio along.
    state.moveClip(0, 0, 2.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(2.0));

    state.selectClip(0, 0);
    state.unlinkSelectedClips();
    QVERIFY(!state.canUnlinkSelection());

    // Unlinked: the audio stays where it was.
    state.moveClip(0, 0, 0.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(2.0));
}

// Link joins clips that did not come from the same media. They move and split together, and a
// trim moves the partner's matching edge by the same amount instead of copying the video's timing.
void EditorStateTest::linkUnrelatedClipsMoveTogetherKeepTiming()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());

    // Start from two unlinked clips of different lengths.
    drift::Clip &video = state.project()->tracks()[0].clips[0];
    drift::Clip &audio = state.project()->tracks()[1].clips[0];
    video.linkId.clear();
    audio.linkId.clear();
    audio.timelineStart = drift::secondsToUs(1.0);
    audio.timelineDuration = drift::secondsToUs(2.0);
    audio.srcIn = drift::secondsToUs(0.5);
    audio.srcOut = drift::secondsToUs(2.5);

    state.selectClip(0, 0);
    QVERIFY(!state.canLinkSelection());
    state.addToSelection(1, 0);
    QVERIFY(state.canLinkSelection());

    state.linkSelectedClips();
    QVERIFY(state.canUnlinkSelection());
    QVERIFY(!state.canLinkSelection());
    const QString linkId = state.project()->tracks().at(0).clips.at(0).linkId;
    QVERIFY(!linkId.isEmpty());
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).linkId, linkId);

    // Moving the video carries the audio by the same delta, offset preserved.
    state.selectClip(0, 0);
    state.moveClip(0, 0, 3.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(4.0));

    // Trimming the video's end pulls the audio's end in by the same second.
    state.setSnapEnabled(false);
    state.trimClipRight(0, 0, 6.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineDuration, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineDuration, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).srcIn, drift::secondsToUs(0.5));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).srcOut, drift::secondsToUs(1.5));

    // And its start, the same way: both lose half a second from the head.
    state.trimClipLeft(0, 0, 3.5);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(3.5));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(4.5));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineDuration, drift::secondsToUs(0.5));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).srcIn, drift::secondsToUs(1.0));

    // Extending the video back out extends the audio too, never past its media.
    state.trimClipLeft(0, 0, 3.0);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).srcIn, drift::secondsToUs(0.5));

    state.unlinkSelectedClips();
    QVERIFY(!state.canUnlinkSelection());
    QVERIFY(state.project()->tracks().at(1).clips.at(0).linkId.isEmpty());
    QVERIFY(!state.project()->tracks().at(1).clips.at(0).linkLoose);
    state.moveClip(0, 0, 0.0);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(4.0));
}

void EditorStateTest::pastedAndDuplicatedClipsAreNotLinkedToTheOriginal()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    const QString originalLink = state.project()->tracks().at(0).clips.at(0).linkId;

    // The pasted pair is linked to itself, not to the pair it was copied from.
    state.selectClip(0, 0);
    state.copySelection();
    state.setPlayheadSeconds(10.0);
    state.pasteAtPlayhead();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    const QString pastedLink = state.project()->tracks().at(0).clips.at(1).linkId;
    QVERIFY(!pastedLink.isEmpty());
    QVERIFY(pastedLink != originalLink);
    QCOMPARE(state.project()->tracks().at(1).clips.at(1).linkId, pastedLink);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).linkId, originalLink);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).linkId, originalLink);

    // A duplicate comes in on its own, and moving it leaves the original's audio alone.
    state.selectClip(0, 0);
    state.duplicateSelectedClip();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 3);
    QVERIFY(state.project()->tracks().at(0).clips.at(2).linkId.isEmpty());
    state.moveClip(0, 2, 20.0);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, 0);
}

// The editor drives one session for two different shapes, so the mode has to survive begin/apply
// rather than being forced back to Custom the way it was before bezier existed.
void EditorStateTest::bezierFadeCurveSessionKeepsItsMode()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    state.setClipFade(0, 0, 1.0, 0.0);
    state.setClipFadeCurve(0, 0, QStringLiteral("linear"));

    state.curves()->beginFade(0, 0);
    QCOMPARE(state.curves()->fadeMode(), QStringLiteral("points"));

    state.curves()->setFadeHandles(0.42, 0.0, 1.0, 1.0);
    QCOMPARE(state.curves()->fadeMode(), QStringLiteral("bezier"));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::Bezier);
    state.curves()->applyFade();
    QVERIFY(!state.curves()->fadeActive());

    const drift::Clip &clip = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(clip.fadeCurve, drift::FadeCurve::Bezier);
    QCOMPARE(clip.fadeShape.handle1(), QPointF(0.42, 0.0));
    // Ease-in: the halfway gain sits below the diagonal.
    QVERIFY(clip.fadeShape.bezierAt(0.5) < 0.5);
    // The linked audio partner follows.
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).fadeCurve, drift::FadeCurve::Bezier);

    // Reopening lands back in bezier rather than silently converting to a polyline.
    state.curves()->beginFade(0, 0);
    QCOMPARE(state.curves()->fadeMode(), QStringLiteral("bezier"));
    QCOMPARE(state.curves()->fadeHandles().at(0).toDouble(), 0.42);

    // Switching to points inside the same session commits the polyline instead.
    state.curves()->setFadePoints(QVariantList{
        QVariantMap{{QStringLiteral("t"), 0.0}, {QStringLiteral("g"), 0.0}},
        QVariantMap{{QStringLiteral("t"), 0.5}, {QStringLiteral("g"), 0.9}},
        QVariantMap{{QStringLiteral("t"), 1.0}, {QStringLiteral("g"), 1.0}},
    });
    QCOMPARE(state.curves()->fadeMode(), QStringLiteral("points"));
    state.curves()->applyFade();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeCurve, drift::FadeCurve::Custom);
}

void EditorStateTest::transitionCurveSessionApplyAndCancel()
{
    AssetLibrary library;
    AppController state(&library);
    appendAdjacentShapeClips(*state.project(), 500);
    state.selectClip(0, 0);
    state.addTransition(0, 0, QStringLiteral("wipe_left"), 0.5);

    const QString id = state.project()->tracks().at(0).transitions.at(0).id;
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).easingCurve,
             drift::FadeCurve::Linear);

    // Cancelling puts the previous curve back.
    state.curves()->beginTransition(0, id);
    QVERIFY(state.curves()->transitionActive());
    state.curves()->setTransitionHandles(0.0, 0.0, 0.58, 1.0);
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).easingCurve,
             drift::FadeCurve::Bezier);
    state.curves()->endTransition();
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).easingCurve,
             drift::FadeCurve::Linear);

    // Applying keeps it, and the remap actually reaches transitionProgress.
    state.curves()->beginTransition(0, id);
    state.curves()->setTransitionHandles(0.0, 0.0, 0.58, 1.0);
    state.curves()->applyTransition();
    QVERIFY(!state.curves()->transitionActive());

    const drift::Transition &t = state.project()->tracks().at(0).transitions.at(0);
    QCOMPARE(t.easingCurve, drift::FadeCurve::Bezier);
    QVERIFY(drift::transitionProgress(t, 250'000, 0, 1'000'000) > 0.25); // ease-out starts fast
    QCOMPARE(drift::transitionProgress(t, 0, 0, 1'000'000), 0.0);
    QCOMPARE(drift::transitionProgress(t, 1'000'000, 0, 1'000'000), 1.0);

    // A plain curve change is undoable and drops the handles.
    state.setTransitionEasing(0, id, QStringLiteral("smooth"));
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).easingCurve,
             drift::FadeCurve::Smooth);
}

void EditorStateTest::addTransitionBetweenAdjacentClips()
{
    AssetLibrary library;
    AppController state(&library);
    appendAdjacentShapeClips(*state.project(), 500);

    state.selectClip(0, 0);
    state.addTransition(0, 0, QStringLiteral("wipe_left"), 0.75);

    const QVariantMap transition = state.transitionBetweenClips(0, 0);
    QVERIFY(!transition.isEmpty());
    QCOMPARE(transition.value(QStringLiteral("kind")).toString(), QStringLiteral("wipe_left"));
    QCOMPARE(transition.value(QStringLiteral("duration")).toDouble(), 0.75);
}

void EditorStateTest::addTransitionBetweenAdjacentTextClips()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("One"), 0.0);
    state.setClipDuration(0, 0, 2.0);
    state.addTextClip(QStringLiteral("Two"), 2.0);
    state.setClipDuration(0, 1, 2.0);

    QCOMPARE(state.project()->tracks().at(0).type, drift::TrackType::Text);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);

    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    const QVariantMap transition = state.transitionBetweenClips(0, 0);
    QVERIFY(!transition.isEmpty());
    QCOMPARE(transition.value(QStringLiteral("kind")).toString(), QStringLiteral("crossfade"));
    QCOMPARE(transition.value(QStringLiteral("duration")).toDouble(), 0.5);
}

void EditorStateTest::clipAnimationUndoRestoresKind()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Title"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.kind, drift::ClipAnimKind::None);

    state.setClipAnimation(track, clip, QStringLiteral("animIn"),
                           QVariantMap{{QStringLiteral("kind"), QStringLiteral("pop")},
                                       {QStringLiteral("duration"), 0.4},
                                       {QStringLiteral("curve"), QStringLiteral("smooth")}});
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.kind, drift::ClipAnimKind::Pop);
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.durationUs,
             drift::secondsToUs(0.4));
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.curve, drift::FadeCurve::Smooth);
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).fadeInUs, drift::TimeUs{0});

    state.setClipAnimation(track, clip, QStringLiteral("animIn"),
                           QVariantMap{{QStringLiteral("kind"), QStringLiteral("fade")},
                                       {QStringLiteral("duration"), 0.6},
                                       {QStringLiteral("curve"), QStringLiteral("equalPower")}});
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.kind, drift::ClipAnimKind::Fade);
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).fadeInUs, drift::secondsToUs(0.6));
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).fadeCurve, drift::FadeCurve::EqualPower);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.kind, drift::ClipAnimKind::Pop);
    state.undo();
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).animIn.kind, drift::ClipAnimKind::None);
}

void EditorStateTest::setTransitionKindAndDurationPersist()
{
    AssetLibrary library;
    AppController state(&library);
    appendAdjacentShapeClips(*state.project());

    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    const QString transitionId = state.transitionBetweenClips(0, 0).value(QStringLiteral("id")).toString();
    QVERIFY(!transitionId.isEmpty());

    state.setTransitionKind(0, transitionId, QStringLiteral("zoom_in"));
    state.setTransitionDuration(0, transitionId, 1.25);

    const QVariantMap transition = state.transitionBetweenClips(0, 0);
    QCOMPARE(transition.value(QStringLiteral("kind")).toString(), QStringLiteral("zoom_in"));
    QCOMPARE(transition.value(QStringLiteral("duration")).toDouble(), 1.25);
}

void EditorStateTest::replaceTransitionOnDrop()
{
    AssetLibrary library;
    AppController state(&library);
    appendAdjacentShapeClips(*state.project());

    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    const QString firstId = state.transitionBetweenClips(0, 0).value(QStringLiteral("id")).toString();
    QVERIFY(!firstId.isEmpty());

    state.addTransition(0, 0, QStringLiteral("wipe_right"), 0.5);
    const QVariantMap replaced = state.transitionBetweenClips(0, 0);
    QCOMPARE(replaced.value(QStringLiteral("id")).toString(), firstId);
    QCOMPARE(replaced.value(QStringLiteral("kind")).toString(), QStringLiteral("wipe_right"));
    QCOMPARE(state.project()->tracks().at(0).transitions.size(), 1);

    // A length the user set survives swapping the kind (on a cut, not an overlap).
    state.setTransitionDuration(0, firstId, 1.25);
    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).kindId, QStringLiteral("crossfade"));
    QCOMPARE(state.project()->tracks().at(0).transitions.at(0).durationUs, drift::secondsToUs(1.25));
}

void EditorStateTest::overlapDoesNotAutoApplyCrossfade()
{
    AssetLibrary library;
    AppController state(&library);
    appendAdjacentShapeClips(*state.project(), -drift::secondsToUs(0.5)); // 0.5s physical overlap

    state.setAllowClipOverlap(true);
    state.moveClip(0, 1, drift::usToSeconds(state.project()->tracks().at(0).clips.at(1).timelineStart));

    QVERIFY(state.transitionBetweenClips(0, 0).isEmpty());
    QCOMPARE(state.project()->tracks().at(0).transitions.size(), 0);

    state.addTransition(0, 0, QStringLiteral("dip"), 0.5);
    QCOMPARE(state.transitionBetweenClips(0, 0).value(QStringLiteral("kind")).toString(),
             QStringLiteral("dip"));
}

namespace {

// A bare one-track project with a single synthetic clip, for the trim tests below. Shape clips
// take the synthetic path through the trims, which needs no media on disk.
void buildOneClipProject(AppController &state, double startSeconds, double durationSeconds)
{
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clip;
    clip.id = QStringLiteral("clip-a");
    clip.type = drift::ClipType::Shape;
    clip.timelineStart = drift::secondsToUs(startSeconds);
    clip.timelineDuration = drift::secondsToUs(durationSeconds);
    state.project()->tracks()[0].clips.append(clip);
}

} // namespace


namespace {

QString firstShapeId(const AppController &state)
{
    const QVariantList shapes = state.builtinShapes();
    return shapes.isEmpty() ? QString() : shapes.first().toMap().value(QStringLiteral("id")).toString();
}

} // namespace

// Dragging a shape into the new-track band inserts the track and the clip as one edit.
void EditorStateTest::dropShapeOnNewTrackIsOneUndo()
{
    AssetLibrary library;
    AppController state(&library);
    buildOneClipProject(state, 0.0, 4.0);
    const QString shape = firstShapeId(state);
    QVERIFY(!shape.isEmpty());
    const int undoBefore = state.m_undoStack.count();

    const QVariantMap plan = state.dropAsset(QStringLiteral("shape"), shape, QString(), -1, 1.0, 0);
    QVERIFY(plan.value(QStringLiteral("accepted")).toBool());
    QCOMPARE(plan.value(QStringLiteral("mode")).toString(), QStringLiteral("newTrack"));

    const QList<drift::Track> &tracks = state.project()->tracks();
    QCOMPARE(tracks.size(), 2);
    QCOMPARE(tracks.at(0).type, drift::TrackType::Shape);
    QCOMPARE(tracks.at(0).clips.size(), 1);
    QCOMPARE(state.m_undoStack.count(), undoBefore + 1);

    state.undo();
    QCOMPARE(state.project()->tracks().size(), 1);
}

void EditorStateTest::dropShapeOnTrackUsesThatTrack()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Shape});
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Shape});
    const QString shape = firstShapeId(state);

    const QVariantMap plan = state.planAssetDrop(QStringLiteral("shape"), shape, 1, 2.0, -1);
    QCOMPARE(plan.value(QStringLiteral("mode")).toString(), QStringLiteral("gap"));
    state.dropAsset(QStringLiteral("shape"), shape, QString(), 1, 2.0, -1);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);

    // A track that cannot take the kind is not a landing spot; the drop asks for a new track.
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});
    const QVariantMap onAudio = state.planAssetDrop(QStringLiteral("shape"), shape, 2, 2.0, -1);
    QCOMPARE(onAudio.value(QStringLiteral("mode")).toString(), QStringLiteral("newTrack"));
}

// addStickerClip used to drop its track argument on the floor.
void EditorStateTest::stickerLandsOnRequestedTrack()
{
    AssetLibrary library;
    AppController state(&library);
    const QVariantList stickers = state.builtinStickers();
    if (stickers.isEmpty())
        QSKIP("no built-in stickers in this build");
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Shape});
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Shape});

    state.addStickerClip(stickers.first().toMap().value(QStringLiteral("id")).toString(), 0.0, 1);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
}

void EditorStateTest::dropEffectOnGapAddsAdjustmentLayer()
{
    AssetLibrary library;
    AppController state(&library);
    buildOneClipProject(state, 0.0, 4.0);

    const QVariantMap onClip = state.planAssetDrop(QStringLiteral("effect"), QStringLiteral("x"), 0, 1.0, -1);
    QCOMPARE(onClip.value(QStringLiteral("mode")).toString(), QStringLiteral("clip"));
    QCOMPARE(onClip.value(QStringLiteral("clip")).toInt(), 0);

    const QVariantMap onGap = state.planAssetDrop(QStringLiteral("effect"), QStringLiteral("x"), 0, 6.0, -1);
    QCOMPARE(onGap.value(QStringLiteral("mode")).toString(), QStringLiteral("gap"));
    state.dropAsset(QStringLiteral("effect"), QStringLiteral("x"), QString(), 0, 6.0, -1);

    bool foundAdjustment = false;
    for (const drift::Track &track : state.project()->tracks()) {
        if (track.isAdjustment() && !track.clips.isEmpty())
            foundAdjustment = true;
    }
    QVERIFY(foundAdjustment);

    // On a lower track it lands directly above that track, not over everything; a second drop
    // there reuses the same adjustment track, and each drop is one undo step.
    setUpTransformTracks(state);
    for (drift::Track &track : state.project()->tracks())
        track.type = drift::TrackType::Video;
    const int tracksBefore = state.project()->tracks().size();
    state.dropAsset(QStringLiteral("effect"), QStringLiteral("x"), QString(), 2, 6.0, -1);
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);
    QVERIFY(state.project()->tracks().at(2).isAdjustment());
    QCOMPARE(state.project()->tracks().at(3).id, QStringLiteral("s3"));
    state.dropAsset(QStringLiteral("effect"), QStringLiteral("x"), QString(), 3, 12.0, -1);
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 2);
    state.undo();
    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
}

void EditorStateTest::dropRejectsClipKindOverEmptyNonVideoTrack()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});

    const QVariantMap plan = state.planAssetDrop(QStringLiteral("template"), QStringLiteral("x"), 0, 1.0, -1);
    QVERIFY(!plan.value(QStringLiteral("accepted")).toBool());
    QVERIFY(!plan.value(QStringLiteral("message")).toString().isEmpty());
}

void EditorStateTest::transitionJunctionFindsTheCut()
{
    AssetLibrary library;
    AppController state(&library);
    buildOneClipProject(state, 0.0, 4.0);
    drift::Clip second;
    second.id = QStringLiteral("clip-b");
    second.type = drift::ClipType::Shape;
    second.timelineStart = drift::secondsToUs(4.0);
    second.timelineDuration = drift::secondsToUs(4.0);
    state.project()->tracks()[0].clips.append(second);

    QCOMPARE(state.transitionJunctionAt(0, 4.1), 0);
    QCOMPARE(state.transitionJunctionAt(0, 3.9), 0);
    QCOMPARE(state.transitionJunctionAt(0, 2.0), -1);
}

// A shape dropped on the preview is centred on the drop point, and undoing once removes it.
void EditorStateTest::previewDropCentresOverlayInOneUndo()
{
    AssetLibrary library;
    AppController state(&library);
    buildOneClipProject(state, 0.0, 10.0);
    const QString shape = firstShapeId(state);
    const int undoBefore = state.m_undoStack.count();
    const int tracksBefore = state.project()->tracks().size();

    const QVariantMap plan = state.preview()->dropAsset(QStringLiteral("shape"), shape, QString(), 500.0, 400.0);
    QVERIFY(plan.value(QStringLiteral("accepted")).toBool());
    QCOMPARE(state.m_undoStack.count(), undoBefore + 1);

    const drift::Clip &added = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    const double w = added.transformW.evaluateAt(0);
    const double h = added.transformH.evaluateAt(0);
    QVERIFY(qAbs(added.transformX.evaluateAt(0) + w / 2.0 - 500.0) < 0.5);
    QVERIFY(qAbs(added.transformY.evaluateAt(0) + h / 2.0 - 400.0) < 0.5);

    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
}

void EditorStateTest::previewClipAtCanvasPointPicksTopmost()
{
    AssetLibrary library;
    AppController state(&library);
    const QString shape = firstShapeId(state);
    state.project()->tracks().clear();
    state.preview()->dropAsset(QStringLiteral("shape"), shape, QString(), 500.0, 400.0);
    state.preview()->dropAsset(QStringLiteral("shape"), shape, QString(), 520.0, 410.0);

    const QVariantMap hit = state.preview()->clipAtCanvasPoint(510.0, 405.0);
    QVERIFY(!hit.isEmpty());
    QCOMPARE(hit.value(QStringLiteral("track")).toInt(), 0);
    QVERIFY(state.preview()->clipAtCanvasPoint(-500.0, -500.0).isEmpty());
}

// A picture masked to a window lets a press outside the window reach the layer under it (reel 27: the
// white border under a masked clip could not be grabbed).
void EditorStateTest::previewClipAtCanvasPointSkipsMaskedOutParts()
{
    AssetLibrary library;
    AppController state(&library);
    const QString shape = firstShapeId(state);
    state.project()->tracks().clear();
    state.preview()->dropAsset(QStringLiteral("shape"), shape, QString(), 500.0, 400.0);
    state.preview()->dropAsset(QStringLiteral("shape"), shape, QString(), 500.0, 400.0);
    for (int t = 0; t < 2; ++t) {
        drift::Clip &clip = state.project()->tracks()[t].clips[0];
        clip.id = QStringLiteral("masked-%1").arg(t);
        clip.transformX.setKeyframe(0, 100.0);
        clip.transformY.setKeyframe(0, 100.0);
        clip.transformW.setKeyframe(0, 400.0);
        clip.transformH.setKeyframe(0, 400.0);
    }
    drift::Mask window;
    window.shape = drift::MaskShape::Rectangle;
    window.x = window.y = 0.5;
    window.w = window.h = 0.5;
    drift::addLinkedMask(*state.project(), 0, 0, window);
    const auto idAt = [&](double x, double y) {
        const QVariantMap hit = state.preview()->clipAtCanvasPoint(x, y);
        return hit.isEmpty() ? QString()
                             : state.project()->tracks().at(hit.value(QStringLiteral("track")).toInt())
                                   .clips.at(hit.value(QStringLiteral("clip")).toInt()).id;
    };
    QCOMPARE(idAt(300.0, 300.0), QStringLiteral("masked-0"));
    QCOMPARE(idAt(120.0, 120.0), QStringLiteral("masked-1"));
}

// The compositor used to rebuild each request from four fields and drop the rest, so proxies and
// the inline-edit skip never reached a frame. What decides "already drawn" must see every option,
// and a scrub's exact settle must never be mistaken for the approximate frame before it.
void EditorStateTest::compositorRequestDedupKeepsEveryOption()
{
    FrameCompositor::RenderOptions exact;
    exact.allowProxies = true;
    FrameCompositor::RenderOptions approx = exact;
    approx.approximateSeek = true;

    QVERIFY(CompositorService::isRedundantRequest(1000, exact, 1000, exact));
    QVERIFY(!CompositorService::isRedundantRequest(1001, exact, 1000, exact));
    QVERIFY(!CompositorService::isRedundantRequest(1000, exact, 1000, approx));
    QVERIFY(CompositorService::isRedundantRequest(1000, approx, 1000, exact));

    FrameCompositor::RenderOptions noProxies = exact;
    noProxies.allowProxies = false;
    QVERIFY(!CompositorService::isRedundantRequest(1000, noProxies, 1000, exact));
}

void EditorStateTest::movedClipDoesNotSnapToItsOwnEdges()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(true);
    buildOneClipProject(state, 10.0, 4.0);
    const QString id = state.project()->tracks()[0].clips[0].id;

    // Nudged well inside the 0.15s snap threshold of its own start.
    const double nudged = 10.05;
    // Without the exclusion the clip's own start is the nearest target, so it snaps home.
    QCOMPARE(state.snapTime(nudged), 10.0);
    // With it, the drag is free to land where it was put.
    QCOMPARE(state.snapTime(nudged, id), nudged);

    // Same at the far edge: 14.0 is this clip's own end.
    QCOMPARE(state.snapTime(13.97), 14.0);
    QCOMPARE(state.snapTime(13.97, id), 13.97);
}

void EditorStateTest::snapTargetsStillIncludeOtherClips()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(true);
    buildOneClipProject(state, 10.0, 4.0);

    drift::Clip neighbour;
    neighbour.id = QStringLiteral("clip-b");
    neighbour.type = drift::ClipType::Shape;
    neighbour.timelineStart = drift::secondsToUs(20.0);
    neighbour.timelineDuration = drift::secondsToUs(4.0);
    state.project()->tracks()[0].clips.append(neighbour);

    const QString dragged = state.project()->tracks()[0].clips[0].id;
    // Excluding the dragged clip must not disarm snapping generally: the neighbour's start is
    // still a target, which is the whole point of dragging up against it.
    QCOMPARE(state.snapTime(19.95, dragged), 20.0);
    QCOMPARE(state.snapTime(23.96, dragged), 24.0);
    // And the playhead stays a target too. Kept inside the project duration, which is what
    // setPlayheadUs clamps to.
    state.setPlayheadSeconds(22.0);
    QCOMPARE(state.playheadSeconds(), 22.0);
    QCOMPARE(state.snapTime(21.96, dragged), 22.0);
}


void EditorStateTest::trimmingCarriesTheLinkedAudioPartner()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);

    // An A/V pair as separateAudio leaves it: same linkId, no linkedClipId (that field is the
    // directional pin adjustments use, and confusing the two silently unlinks the audio).
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});

    drift::Clip video;
    video.id = QStringLiteral("v");
    video.type = drift::ClipType::Shape;
    video.linkId = QStringLiteral("pair-1");
    video.timelineStart = 0;
    video.timelineDuration = drift::secondsToUs(10.0);
    state.project()->tracks()[0].clips.append(video);

    drift::Clip audio = video;
    audio.id = QStringLiteral("a");
    audio.type = drift::ClipType::Audio;
    state.project()->tracks()[1].clips.append(audio);

    state.beginTrimGesture(0, 0, 1);
    state.trimClipRight(0, 0, 6.0);
    state.endTrimGesture();

    const drift::Clip &trimmedVideo = state.project()->tracks().at(0).clips.at(0);
    const drift::Clip &trimmedAudio = state.project()->tracks().at(1).clips.at(0);
    QCOMPARE(drift::usToSeconds(trimmedVideo.timelineDuration), 6.0);
    QCOMPARE(trimmedAudio.timelineDuration, trimmedVideo.timelineDuration);
    QCOMPARE(trimmedAudio.timelineStart, trimmedVideo.timelineStart);
}

void EditorStateTest::previewTrimMatchesTheCommittedTrim()
{
    // The whole point of the preview/commit split: the drag shows previewTrim's answer and the
    // release applies trimClip's, so if they ever disagreed the clip would jump on release.
    // They run the same computation, and this pins that down over the awkward inputs too --
    // past the source end, below the minimum duration, and onto snap targets.
    const QList<double> probes = {
        -5.0, 0.0, 0.001, 0.4, 1.0, 1.9, 2.0, 2.05, 3.0, 5.0, 9.99, 10.0, 25.0, 1000.0,
    };

    for (bool snap : {false, true}) {
        for (double probe : probes) {
            for (int side : {0, 1}) {
                AssetLibrary library;
                AppController state(&library);
                state.setSnapEnabled(snap);
                state.project()->tracks().clear();
                state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});
                for (int c = 0; c < 3; ++c) {
                    drift::Clip clip;
                    clip.id = QStringLiteral("clip-%1").arg(c);
                    clip.type = drift::ClipType::Shape;
                    clip.timelineStart = drift::secondsToUs(c * 4.0);
                    clip.timelineDuration = drift::secondsToUs(2.0);
                    state.project()->tracks()[0].clips.append(clip);
                }

                const QVariantMap preview = side == 0 ? state.previewTrimLeft(0, 1, probe)
                                                      : state.previewTrimRight(0, 1, probe);
                QVERIFY(preview.value(QStringLiteral("ok")).toBool());

                const int outcome = side == 0 ? state.trimClipLeft(0, 1, probe)
                                              : state.trimClipRight(0, 1, probe);
                const drift::Clip &after = state.project()->tracks().at(0).clips.at(1);

                const QString label = QStringLiteral("side=%1 snap=%2 probe=%3")
                                          .arg(side).arg(snap).arg(probe);
                QVERIFY2(preview.value(QStringLiteral("outcome")).toInt() == outcome,
                         qPrintable(label));
                QVERIFY2(qFuzzyCompare(preview.value(QStringLiteral("start")).toDouble() + 1.0,
                                       drift::usToSeconds(after.timelineStart) + 1.0),
                         qPrintable(label));
                QVERIFY2(qFuzzyCompare(preview.value(QStringLiteral("duration")).toDouble() + 1.0,
                                       drift::usToSeconds(after.timelineDuration) + 1.0),
                         qPrintable(label));
                QVERIFY2(qFuzzyCompare(preview.value(QStringLiteral("outPoint")).toDouble() + 1.0,
                                       drift::usToSeconds(after.srcOut) + 1.0),
                         qPrintable(label));
            }
        }
    }
}




void EditorStateTest::commitTrimSendsOneTimelineNotification()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    // Releasing a trim used to announce the timeline three times -- once for the edit, once for
    // the undo push, once from finishEdit -- and each one rebuilt every clip in the project into
    // QVariantMaps. commitTrim batches the lot behind a single notification.
    QSignalSpy spy(&state, &AppController::tracksChanged);
    state.beginPreviewDrag(QStringLiteral("Trim clip"));
    state.beginTrimGesture(0, 0, 1);
    state.commitTrim(0, 0, 1, 6.0);

    QCOMPARE(spy.count(), 1);
    QCOMPARE(state.m_undoStack.count(), 1);
    QVERIFY(state.projectFile()->hasUnsavedChanges());
    QCOMPARE(drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration), 6.0);

    // The cache must still be correct after a batched notification, not just eventually.
    const QVariantList tracks = state.tracks();
    QCOMPARE(tracks.at(0).toMap().value(QStringLiteral("clips")).toList()
                 .at(0).toMap().value(QStringLiteral("duration")).toDouble(), 6.0);

    state.undo();
    QCOMPARE(drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration), 10.0);
}

void EditorStateTest::commitTrimWithoutMovementLeavesNoUndoStep()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    // seconds < 0 is the handler saying the gesture never moved the edge.
    state.beginPreviewDrag(QStringLiteral("Trim clip"));
    state.beginTrimGesture(0, 0, 1);
    state.commitTrim(0, 0, 1, -1.0);

    QCOMPARE(state.m_undoStack.count(), 0);
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QCOMPARE(drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration), 10.0);
}

void EditorStateTest::trimPushesOneUndoStepAndMarksDirty()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    QVERIFY(!state.projectFile()->hasUnsavedChanges());
    QVERIFY(!state.undoAvailable());

    // What a drag actually looks like: one begin, a stream of steps, one commit.
    state.beginPreviewDrag(QStringLiteral("Trim clip"));
    state.beginTrimGesture(0, 0, 1);
    for (int i = 0; i < 40; ++i)
        state.trimClipRight(0, 0, 10.0 - i * 0.1);
    QVERIFY(state.trimGestureChangedProject());
    state.endTrimGesture();
    state.commitPreviewDrag();

    const double trimmed = drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration);
    QVERIFY(trimmed < 10.0);

    // The whole point: forty mutations, one undo step, and the project knows it is dirty.
    QCOMPARE(state.m_undoStack.count(), 1);
    QVERIFY(state.projectFile()->hasUnsavedChanges());

    state.undo();
    QCOMPARE(drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration), 10.0);
}

void EditorStateTest::trimClickWithoutMovementLeavesNoUndoStep()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    // Press and release on the handle without moving it.
    state.beginPreviewDrag(QStringLiteral("Trim clip"));
    state.beginTrimGesture(0, 0, 1);
    state.trimClipRight(0, 0, 10.0);
    QVERIFY(!state.trimGestureChangedProject());
    state.endTrimGesture();
    state.cancelPreviewDrag();

    QCOMPARE(state.m_undoStack.count(), 0);
    QVERIFY(!state.projectFile()->hasUnsavedChanges());
}

void EditorStateTest::trimClipRightRejectsANoOpMove()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    QSignalSpy spy(&state, &AppController::tracksChanged);

    // The edge is already here, so none of these should touch the project or notify.
    state.beginTrimGesture(0, 0, 1);
    for (int i = 0; i < 10; ++i)
        state.trimClipRight(0, 0, 10.0);
    state.endTrimGesture();

    QCOMPARE(spy.count(), 0);
    QCOMPARE(drift::usToSeconds(state.project()->tracks()[0].clips[0].timelineDuration), 10.0);
}

void EditorStateTest::tracksCacheIsInvalidatedByEveryMutation()
{
    AssetLibrary library;
    AppController state(&library);
    state.setSnapEnabled(false);
    buildOneClipProject(state, 0.0, 10.0);

    // The guard rail for the tracks() cache: a mutation that forgets to invalidate would serve
    // QML a stale model, which looks like a rendering bug rather than a caching one.
    auto durationInTracks = [&state] {
        const QVariantList tracks = state.tracks();
        const QVariantList clips = tracks.at(0).toMap().value(QStringLiteral("clips")).toList();
        return clips.at(0).toMap().value(QStringLiteral("duration")).toDouble();
    };

    QCOMPARE(durationInTracks(), 10.0);

    state.beginTrimGesture(0, 0, 1);
    state.trimClipRight(0, 0, 6.0);
    state.endTrimGesture();
    QCOMPARE(durationInTracks(), 6.0);

    state.setClipStart(0, 0, 3.0);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("clips")).toList()
                 .at(0).toMap().value(QStringLiteral("start")).toDouble(), 3.0);

    state.splitClipAt(0, 0, 5.0);
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("clips")).toList().size(), 2);

    state.undo();
    QCOMPARE(state.tracks().at(0).toMap().value(QStringLiteral("clips")).toList().size(), 1);
}

void EditorStateTest::trimmingOverlapClampsStaleTransitionDuration()
{
    AssetLibrary library;
    AppController state(&library);
    state.setAllowClipOverlap(true);
    state.setSnapEnabled(false);

    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});

    drift::Clip clipA;
    clipA.id = QStringLiteral("clip-a");
    clipA.type = drift::ClipType::Shape;
    clipA.timelineStart = 0;
    clipA.timelineDuration = drift::secondsToUs(24.0);

    drift::Clip clipB;
    clipB.id = QStringLiteral("clip-b");
    clipB.type = drift::ClipType::Shape;
    clipB.timelineStart = drift::secondsToUs(2.0);
    clipB.timelineDuration = drift::secondsToUs(20.0);

    state.project()->tracks()[0].clips.append(clipA);
    state.project()->tracks()[0].clips.append(clipB);

    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    const QVariantMap overlapping = state.transitionBetweenClips(0, 0);
    QVERIFY(!overlapping.isEmpty());
    QVERIFY(overlapping.value(QStringLiteral("duration")).toDouble() > 20.0);

    state.trimClipRight(0, 0, 2.0);

    const QVariantMap adjacent = state.transitionBetweenClips(0, 0);
    QVERIFY(!adjacent.isEmpty());
    QCOMPARE(adjacent.value(QStringLiteral("duration")).toDouble(), 0.5);
    QVERIFY(adjacent.value(QStringLiteral("start")).toDouble() >= 0.0);
}

void EditorStateTest::removeTransitionDoesNotMoveOverlappingClips()
{
    AssetLibrary library;
    AppController state(&library);
    state.setAllowClipOverlap(true);
    state.setSnapEnabled(false);

    state.addTextClip(QStringLiteral("One"), 0.0);
    state.setClipDuration(0, 0, 20.0);
    state.addTextClip(QStringLiteral("Two"), 20.0);
    state.setClipDuration(0, 1, 18.5);
    state.moveClip(0, 1, 0.0);

    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::TimeUs{0});
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::TimeUs{0});

    state.addTransition(0, 0, QStringLiteral("crossfade"), 0.5);
    const QVariantMap transition = state.transitionBetweenClips(0, 0);
    QVERIFY(!transition.isEmpty());
    const QString id = transition.value(QStringLiteral("id")).toString();
    const double durationBefore = state.durationSeconds();

    state.removeTransition(0, id);

    QCOMPARE(state.project()->tracks().at(0).transitions.size(), 0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::TimeUs{0});
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::TimeUs{0});
    QCOMPARE(state.durationSeconds(), durationBefore);
}

void EditorStateTest::keyframeGraphPropertySelection()
{
    AssetLibrary library;
    AppController state(&library);
    // Nothing is folded away to begin with: the strip shows every animated property of the clip.
    QVERIFY(state.keyframeGraphHiddenProperties().isEmpty());

    // A chip click hides that one curve and leaves the rest alone.
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("y"));
    QCOMPARE(state.keyframeGraphHiddenProperties(), QStringList { QStringLiteral("y") });
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("opacity"));
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             (QStringList { QStringLiteral("y"), QStringLiteral("opacity") }));

    // Clicking the same chip again brings the curve back.
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("y"));
    QCOMPARE(state.keyframeGraphHiddenProperties(), QStringList { QStringLiteral("opacity") });

    // Editing a property un-hides it, and is a no-op for one that was never hidden.
    state.showKeyframeGraphProperty(QStringLiteral("opacity"));
    QVERIFY(state.keyframeGraphHiddenProperties().isEmpty());
    state.showKeyframeGraphProperty(QStringLiteral("width"));
    QVERIFY(state.keyframeGraphHiddenProperties().isEmpty());

    // Effect param keys are verbatim manifest identifiers and are often camelCase, so they must
    // survive normalization intact while bare transform names stay case-insensitive.
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx.0.u_blurRadius"));
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             QStringList { QStringLiteral("fx.0.u_blurRadius") });
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("X"));
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             (QStringList { QStringLiteral("fx.0.u_blurRadius"), QStringLiteral("x") }));

    // Unknown and malformed keys never reach the strip.
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("bogus"));
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx."));
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx.a.b"));
    QCOMPARE(state.keyframeGraphHiddenProperties(),
             (QStringList { QStringLiteral("fx.0.u_blurRadius"), QStringLiteral("x") }));
}

// The inspector row's label switches a property's animation off without discarding its keys: the
// property freezes at its first key, and switching it back on restores the animation exactly.
void EditorStateTest::keyframesCanBeDisabledPerProperty()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Animate me"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();

    state.setClipKeyframe(track, clip, QStringLiteral("opacity"), 0.0, 0.0);
    state.setClipKeyframe(track, clip, QStringLiteral("opacity"), 2.0, 1.0);
    QCOMPARE(state.clipAnimatedProperties(track, clip), QStringList { QStringLiteral("opacity") });
    QVERIFY(state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity")));
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("opacity"), 2.0, 1.0), 1.0);

    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity"));
    QVERIFY(!state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity")));
    // Frozen at the first key, everywhere.
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("opacity"), 2.0, 1.0), 0.0);
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("opacity"), 1.0, 1.0), 0.0);
    // The keys themselves survive, so the strip still has a curve to draw.
    QCOMPARE(state.clipKeyframes(track, clip, QStringLiteral("opacity")).size(), 2);
    QCOMPARE(state.clipAnimatedProperties(track, clip), QStringList { QStringLiteral("opacity") });

    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity"));
    QCOMPARE(state.propertyValueAt(track, clip, QStringLiteral("opacity"), 2.0, 1.0), 1.0);

    // Undo takes the switch back with it.
    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity"));
    state.undo();
    QVERIFY(state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("opacity")));

    // A property with no keys has no animation to switch off.
    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation"));
    QVERIFY(state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation")));
    QVERIFY(!state.clipAnimatedProperties(track, clip).contains(QStringLiteral("rotation")));

    // A single key is the case where switching off changes nothing on screen, so it is also the
    // one most likely to look like a dead click: it still has to toggle both ways.
    state.setClipKeyframe(track, clip, QStringLiteral("rotation"), 1.0, 45.0);
    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation"));
    QVERIFY(!state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation")));
    state.toggleClipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation"));
    QVERIFY(state.clipPropertyKeyframesEnabled(track, clip, QStringLiteral("rotation")));
}

void EditorStateTest::linkedPositionKeyframesAndTangents()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Motion test"), 0.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();

    QVERIFY(state.positionLinked());

    // Initially position keyframes on x and y
    state.setClipKeyframe(track, clip, QStringLiteral("x"), 0.0, 100.0);
    state.setClipKeyframe(track, clip, QStringLiteral("y"), 0.0, 200.0);
    state.setClipKeyframe(track, clip, QStringLiteral("x"), 2.0, 500.0); // +400 span
    state.setClipKeyframe(track, clip, QStringLiteral("y"), 2.0, 400.0); // +200 span
    // Linked X and Y as two curves: Separate Dimensions (moving, Position is joined since 0.30).
    QVERIFY(state.positionJoined(track, clip));
    state.setPositionJoined(track, clip, false);

    // 1. Setting keyframe at 1.0 on x automatically generates keyframe on y
    state.setClipKeyframe(track, clip, QStringLiteral("x"), 1.0, 300.0);
    const QVariantList yKeys = state.clipKeyframes(track, clip, QStringLiteral("y"));
    bool foundYAt1 = false;
    for (const auto &item : yKeys) {
        if (qAbs(item.toMap().value(QStringLiteral("seconds")).toDouble() - 1.0) < 0.05)
            foundYAt1 = true;
    }
    QVERIFY(foundYAt1);

    // 2. Setting easing to Ease at playhead syncs both x and y
    state.setPlayheadSeconds(0.0);
    state.setKeyframeInterpolation(track, clip, QStringLiteral("x"), QStringLiteral("ease"));
    const QVariantList xKeysAt0 = state.clipKeyframes(track, clip, QStringLiteral("x"));
    const QVariantList yKeysAt0 = state.clipKeyframes(track, clip, QStringLiteral("y"));
    QCOMPARE(xKeysAt0.first().toMap().value(QStringLiteral("easing")).toString(), QStringLiteral("ease"));
    QCOMPARE(yKeysAt0.first().toMap().value(QStringLiteral("easing")).toString(), QStringLiteral("ease"));

    // 3. Tangents synchronization: setting tangents on x scales dy on y proportionally to deltaY / deltaX (200 / 400 = 0.5)
    // outDx = 0.5s, outDy = 50.0 on x -> on y: outDx = 0.5s, outDy = 25.0
    state.setKeyframeTangents(track, clip, QStringLiteral("x"), 0.0, 0.0, 0.0, 0.5, 50.0, false);
    const QVariantList xTangents = state.clipKeyframes(track, clip, QStringLiteral("x"));
    const QVariantList yTangents = state.clipKeyframes(track, clip, QStringLiteral("y"));
    QCOMPARE(xTangents.first().toMap().value(QStringLiteral("outDy")).toDouble(), 50.0);
    QCOMPARE(yTangents.first().toMap().value(QStringLiteral("outDy")).toDouble(), 25.0);

    // 4. Moving keyframe at 1.0s to 1.2s moves both
    state.previewMoveClipKeyframe(track, clip, QStringLiteral("x"), 1.0, 1.2, 320.0);
    state.commitPreviewDrag();
    const QVariantList movedYKeys = state.clipKeyframes(track, clip, QStringLiteral("y"));
    bool foundYAt1_2 = false;
    for (const auto &item : movedYKeys) {
        if (qAbs(item.toMap().value(QStringLiteral("seconds")).toDouble() - 1.2) < 0.05)
            foundYAt1_2 = true;
    }
    QVERIFY(foundYAt1_2);

    // 5. Removing keyframe at 1.2s on x removes both
    state.removeClipKeyframe(track, clip, QStringLiteral("x"), 1.2);
    const QVariantList afterRemoveX = state.clipKeyframes(track, clip, QStringLiteral("x"));
    const QVariantList afterRemoveY = state.clipKeyframes(track, clip, QStringLiteral("y"));
    for (const auto &item : afterRemoveX)
        QVERIFY(qAbs(item.toMap().value(QStringLiteral("seconds")).toDouble() - 1.2) > 0.05);
    for (const auto &item : afterRemoveY)
        QVERIFY(qAbs(item.toMap().value(QStringLiteral("seconds")).toDouble() - 1.2) > 0.05);

    // 6. Unlinking decoupling
    state.setPositionLinked(false);
    // Separate Dimensions is kept in the settings: put it back so later tests start linked.
    const auto relink = qScopeGuard([&state] { state.setPositionLinked(true); });
    QVERIFY(!state.positionLinked());
    // Separate Dimensions is the layer's own choice (0.30, as After Effects): asked for, the timeline
    // shows X Position and Y Position instead of the joined Position line.
    state.setPositionJoined(track, clip, false);
    bool joinedPosition = false;
    int separatedLines = 0;
    for (const QVariant &v : state.trackKeyframeRows(track)) {
        const QVariantMap r = v.toMap();
        if (r.value(QStringLiteral("group")).toString() != QLatin1String("position"))
            continue;
        joinedPosition = joinedPosition || !r.value(QStringLiteral("axis")).toBool();
        separatedLines += r.value(QStringLiteral("separated")).toBool() ? 1 : 0;
    }
    QVERIFY(!joinedPosition);
    QCOMPARE(separatedLines, 2);
    state.setClipKeyframe(track, clip, QStringLiteral("x"), 0.5, 150.0);
    const QVariantList unlinkedYKeys = state.clipKeyframes(track, clip, QStringLiteral("y"));
    bool foundYAt0_5 = false;
    for (const auto &item : unlinkedYKeys) {
        if (qAbs(item.toMap().value(QStringLiteral("seconds")).toDouble() - 0.5) < 0.05)
            foundYAt0_5 = true;
    }
    QVERIFY(!foundYAt0_5);
}

// End-to-end noise removal through the controller: the whole clip is rendered on a worker thread
// and the result lands on a new audio track directly above the source, as one undoable edit.
void EditorStateTest::denoiseAddsCleanedClipOnTrackAbove()
{
    const QString modelDir = QString::fromUtf8(DRIFT_TEST_DENOISE_MODEL_DIR);
    if (!QDir(modelDir).exists())
        QSKIP("DeepFilterNet3 model not installed");
    qputenv("DRIFT_DENOISE_MODEL_DIR", modelDir.toUtf8());

    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString source = dir.filePath(QStringLiteral("noisy.wav"));
    QProcess proc;
    proc.start(ffmpeg, {QStringLiteral("-y"), QStringLiteral("-f"), QStringLiteral("lavfi"),
                        QStringLiteral("-i"),
                        QStringLiteral("anoisesrc=d=3:c=white:r=48000:a=0.1"),
                        QStringLiteral("-ac"), QStringLiteral("2"),
                        QStringLiteral("-c:a"), QStringLiteral("pcm_s16le"), source});
    QVERIFY(proc.waitForFinished(60000) && proc.exitCode() == 0);

    AssetLibrary library;
    AppController state(&library);

    drift::Project &project = *state.project();
    drift::Track track{.type = drift::TrackType::Audio};
    drift::Clip clip;
    clip.id = QStringLiteral("src-clip");
    clip.type = drift::ClipType::Audio;
    clip.path = source;
    clip.name = QStringLiteral("Noisy");
    clip.timelineStart = drift::secondsToUs(1.5);
    clip.timelineDuration = drift::secondsToUs(3.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(3.0);
    track.clips.append(clip);
    // A new project comes with default tracks; drop them so the indices below are the ones set up
    // here. A video track sits above the audio one, so "directly above the clip's own track" is
    // distinguishable from "at the very top of the timeline".
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks().append(track);
    const int sourceTrack = 1;

    QSignalSpy finished(state.denoise(), &DenoiseController::finished);
    state.denoise()->apply(sourceTrack, 0);
    QVERIFY2(finished.wait(180000), "denoise did not finish");
    QCOMPARE(finished.count(), 1);
    QVERIFY2(finished.at(0).at(0).toBool(),
             qPrintable(finished.at(0).at(1).toString()));

    QCOMPARE(project.tracks().size(), 3);
    // Inserted at the source's index, pushing it down — not at the top of the timeline.
    QCOMPARE(project.tracks().at(0).type, drift::TrackType::Video);
    QCOMPARE(project.tracks().at(sourceTrack).type, drift::TrackType::Audio);
    QCOMPARE(project.tracks().at(sourceTrack + 1).clips.at(0).id, QStringLiteral("src-clip"));

    const drift::Clip &out = project.tracks().at(sourceTrack).clips.at(0);
    QVERIFY(out.id != clip.id);
    QVERIFY(out.name.contains(QStringLiteral("denoised")));
    QCOMPARE(out.type, drift::ClipType::Audio);
    QVERIFY(out.assetId.isEmpty());
    QVERIFY2(QFileInfo::exists(out.path), qPrintable(out.path));
    QVERIFY(out.path.endsWith(QStringLiteral(".flac")));
    // Stays put on the timeline, and the source window is rebased into the new media.
    QCOMPARE(out.timelineStart, clip.timelineStart);
    QCOMPARE(out.timelineDuration, clip.timelineDuration);
    QCOMPARE(out.srcIn, drift::TimeUs(0));
    QCOMPARE(out.srcOut, clip.srcOut - clip.srcIn);

    // One undoable edit: the track and the clip go together.
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(project.tracks().size(), 2);
    QCOMPARE(project.tracks().at(sourceTrack).clips.at(0).id, QStringLiteral("src-clip"));

    QFile::remove(out.path);
}

void EditorStateTest::audioRecordingVoiceoverWorkflow()
{
    AssetLibrary library;
    AppController state(&library);

    // Initial state
    QCOMPARE(state.isRecordingAudio(), false);
    QCOMPARE(state.isAudioRecordingPaused(), false);
    QCOMPARE(state.recordingTrackIndex(), -1);
    QCOMPARE(state.audioRecordLevel(), 0.0f);
    QCOMPARE(state.audioRecordSeconds(), 0.0);
    QCOMPARE(state.audioRecordGain(), 1.0f);
    QVERIFY(state.audioRecordLivePeaks().isEmpty());

    // Gain adjustment
    state.setAudioRecordGain(1.25f);
    QCOMPARE(state.audioRecordGain(), 1.25f);
    state.setAudioRecordGain(1.0f);

    // Set up project with a 10s audio track
    drift::Project &project = *state.project();
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});
    drift::Clip existingClip;
    existingClip.id = QStringLiteral("existing-audio");
    existingClip.type = drift::ClipType::Audio;
    existingClip.timelineStart = 0;
    existingClip.timelineDuration = drift::secondsToUs(10.0);
    project.tracks()[0].clips.append(existingClip);

    // Start recording at 2.5s
    state.setPlayheadSeconds(2.5);
    QCOMPARE(state.playheadSeconds(), 2.5);
    state.startAudioRecording(0);

    if (state.isRecordingAudio()) {
        QCOMPARE(state.recordingTrackIndex(), 0);
        QVERIFY(state.playing());
        QCOMPARE(state.isAudioRecordingPaused(), false);

        // Pause recording test
        state.pauseAudioRecording();
        QVERIFY(state.isAudioRecordingPaused());
        QVERIFY(!state.playing());

        // Resume recording test
        state.resumeAudioRecording();
        QVERIFY(!state.isAudioRecordingPaused());
        QVERIFY(state.playing());

        // Toggle pause test
        state.toggleAudioRecordingPause();
        QVERIFY(state.isAudioRecordingPaused());
        state.toggleAudioRecordingPause();
        QVERIFY(!state.isAudioRecordingPaused());

        // Cancel recording test
        state.cancelAudioRecording();
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(state.isAudioRecordingPaused(), false);
        QCOMPARE(state.recordingTrackIndex(), -1);
        QCOMPARE(state.playing(), false);
        QCOMPARE(state.playheadSeconds(), 2.5);
        QCOMPARE(project.tracks().at(0).clips.size(), 1);
        QVERIFY(state.audioRecordLivePeaks().isEmpty());

        // Start recording again to test commit and undo/redo
        state.setPlayheadSeconds(3.0);
        state.startAudioRecording(0);
        QVERIFY(state.isRecordingAudio());
        // A CI runner can expose an input device that never delivers samples (macOS with
        // microphone access denied), so recording starts but its clock stays at zero.
        if (!QTest::qWaitFor([&] { return state.audioRecordSeconds() >= 0.25; }, 2000)) {
            state.cancelAudioRecording();
            QSKIP("Audio input delivers no samples");
        }
        state.stopAudioRecording();
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(state.isAudioRecordingPaused(), false);
        QCOMPARE(state.playing(), false);
        QCOMPARE(project.tracks().at(0).clips.size(), 2);
        QVERIFY(state.audioRecordLivePeaks().isEmpty());

        const drift::Clip &newClip = project.tracks().at(0).clips.at(1);
        QCOMPARE(newClip.type, drift::ClipType::Audio);
        QCOMPARE(newClip.timelineStart, drift::secondsToUs(3.0));
        QVERIFY(newClip.timelineDuration > 0);
        QVERIFY(QFile::exists(newClip.path));

        // Test undo
        QVERIFY(state.undoAvailable());
        state.undo();
        QCOMPARE(project.tracks().at(0).clips.size(), 1);

        // Test redo
        QVERIFY(state.redoAvailable());
        state.redo();
        QCOMPARE(project.tracks().at(0).clips.size(), 2);

        // Record a second clip consecutively without moving playhead manually
        state.startAudioRecording(0);
        QVERIFY(state.isRecordingAudio());
        QTRY_VERIFY_WITH_TIMEOUT(state.audioRecordSeconds() >= 0.25, 2000);
        state.stopAudioRecording();
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(project.tracks().at(0).clips.size(), 3);

        const drift::Clip &secondClip = project.tracks().at(0).clips.at(2);
        QCOMPARE(secondClip.type, drift::ClipType::Audio);
        QVERIFY(secondClip.timelineDuration > 0);
        QVERIFY(QFile::exists(secondClip.path));
        QVERIFY(QFileInfo(secondClip.path).size() > 0);

        // Verify seeking and playback after recording two clips
        state.setPlayheadSeconds(0.0);
        QCOMPARE(state.playheadSeconds(), 0.0);
        state.setPlaying(true);
        QVERIFY(state.playing());
        QTest::qWait(500);
        state.setPlaying(false);
        QCOMPARE(state.playing(), false);
        state.setPlayheadSeconds(1.0);
        QCOMPARE(state.playheadSeconds(), 1.0);

        QFile::remove(newClip.path);
        QFile::remove(secondClip.path);

        // NOW TEST FROM SCRATCH: Empty track with 2 consecutive recordings
        project.tracks()[0].clips.clear();
        state.setPlayheadSeconds(0.0);
        QCOMPARE(project.durationUs(), 0);

        state.startAudioRecording(0);
        QVERIFY(state.isRecordingAudio());
        QTRY_VERIFY_WITH_TIMEOUT(state.audioRecordSeconds() >= 0.25, 2000);
        state.stopAudioRecording();
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(project.tracks().at(0).clips.size(), 1);
        const QString path1 = project.tracks().at(0).clips.at(0).path;
        const drift::TimeUs clip0End = project.tracks().at(0).clips.at(0).timelineEnd();
        QCOMPARE(state.playheadSeconds(), drift::usToSeconds(clip0End));

        // Second recording immediately after: must start right where clip 0 ended without overlap
        state.startAudioRecording(0);
        QVERIFY(state.isRecordingAudio());
        QCOMPARE(state.playheadSeconds(), drift::usToSeconds(clip0End));
        QTRY_VERIFY_WITH_TIMEOUT(state.audioRecordSeconds() >= 0.25, 2000);
        state.stopAudioRecording();
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(project.tracks().at(0).clips.size(), 2);
        const QString path2 = project.tracks().at(0).clips.at(1).path;
        const drift::TimeUs clip1Start = project.tracks().at(0).clips.at(1).timelineStart;
        const drift::TimeUs clip1End = project.tracks().at(0).clips.at(1).timelineEnd();

        // Clips must not overlap
        QVERIFY(clip1Start >= clip0End);
        QCOMPARE(state.playheadSeconds(), drift::usToSeconds(clip1End));

        // Verify FLAC files decode properly
        std::vector<float> testBuf(2048);
        int r1 = ClipReaderPool::instance().readAudioInterleaved(path1, 101, 0, 1024, 48000, testBuf.data());
        int r2 = ClipReaderPool::instance().readAudioInterleaved(path2, 102, 0, 1024, 48000, testBuf.data());
        QVERIFY(r1 > 0);
        QVERIFY(r2 > 0);

        // Third recording: test stopping via togglePlayback() (spacebar equivalent)
        state.startAudioRecording(0);
        QVERIFY(state.isRecordingAudio());
        QTRY_VERIFY_WITH_TIMEOUT(state.audioRecordSeconds() >= 0.25, 2000);
        state.togglePlayback(); // Spacebar stops recording
        QCOMPARE(state.isRecordingAudio(), false);
        QCOMPARE(state.playing(), false);
        QCOMPARE(project.tracks().at(0).clips.size(), 3);
        const QString path3 = project.tracks().at(0).clips.at(2).path;

        // Try moving the playhead to start
        state.setPlayheadSeconds(0.0);
        QCOMPARE(state.playheadSeconds(), 0.0);

        // Try playing via togglePlayback() (spacebar equivalent)
        state.togglePlayback();
        QVERIFY(state.playing());
        QTest::qWait(400);
        state.togglePlayback();
        QCOMPARE(state.playing(), false);

        // Verify seeking anywhere on timeline
        state.setPlayheadSeconds(0.5);
        QCOMPARE(state.playheadSeconds(), 0.5);

        QFile::remove(path1);
        QFile::remove(path2);
        QFile::remove(path3);
    }
}

void EditorStateTest::audioMixerTrackControlsAndMetering()
{
    AssetLibrary library;
    AppController state(&library);

    // Initial state
    QCOMPARE(state.preferences()->audioMixerVisible(), false);
    state.preferences()->setAudioMixerVisible(true);
    QCOMPARE(state.preferences()->audioMixerVisible(), true);
    state.preferences()->setAudioMixerVisible(false);
    QCOMPARE(state.preferences()->audioMixerVisible(), false);

    // Master volume & mute
    QCOMPARE(state.masterVolume(), 1.0);
    QCOMPARE(state.masterMuted(), false);
    state.setMasterVolume(1.5);
    QCOMPARE(state.masterVolume(), 1.5);
    state.setMasterMuted(true);
    QCOMPARE(state.masterMuted(), true);
    state.setMasterMuted(false);
    state.setMasterVolume(1.0);

    // Set up project with 2 audio tracks
    drift::Project &project = *state.project();
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});
    project.tracks().append(drift::Track{.type = drift::TrackType::Audio});

    // Initial track values
    QCOMPARE(state.trackSolo(0), false);
    QCOMPARE(state.trackSolo(1), false);
    QCOMPARE(state.trackVolume(0), 1.0);
    QCOMPARE(state.trackVolume(1), 1.0);
    QCOMPARE(state.trackPan(0), 0.0);
    QCOMPARE(state.trackPan(1), 0.0);

    // Track solo and undo
    state.setTrackSolo(0, true);
    QCOMPARE(state.trackSolo(0), true);
    QCOMPARE(state.trackSolo(1), false);
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.trackSolo(0), false);
    state.redo();
    QCOMPARE(state.trackSolo(0), true);

    // Track volume preview and commit
    state.previewTrackVolume(0, 0.75);
    QCOMPARE(state.trackVolume(0), 0.75);
    state.setTrackVolume(0, 0.5);
    QCOMPARE(state.trackVolume(0), 0.5);
    state.undo();
    QCOMPARE(state.trackVolume(0), 1.0);
    state.redo();
    QCOMPARE(state.trackVolume(0), 0.5);

    // Track pan preview and commit
    state.previewTrackPan(0, -0.4);
    QCOMPARE(state.trackPan(0), -0.4);
    state.setTrackPan(0, -0.5);
    QCOMPARE(state.trackPan(0), -0.5);
    state.undo();
    QCOMPARE(state.trackPan(0), 0.0);
    state.redo();
    QCOMPARE(state.trackPan(0), -0.5);

    // Verify tracks() dictionary exposure
    QVariantList tracks = state.tracks();
    QCOMPARE(tracks.size(), 2);
    QVariantMap t0 = tracks.at(0).toMap();
    QCOMPARE(t0.value(QStringLiteral("solo")).toBool(), true);
    QCOMPARE(t0.value(QStringLiteral("volume")).toDouble(), 0.5);
    QCOMPARE(t0.value(QStringLiteral("pan")).toDouble(), -0.5);

    // Audio levels query
    QVariantMap levels = state.trackAudioLevels(0);
    QVERIFY(levels.contains(QStringLiteral("left")));
    QVERIFY(levels.contains(QStringLiteral("right")));
    QVariantMap masterLevels = state.masterAudioLevels();
    QVERIFY(masterLevels.contains(QStringLiteral("left")));
    QVERIFY(masterLevels.contains(QStringLiteral("right")));
}

void EditorStateTest::shapeStylePartialUpdateAndUndo()
{
    AssetLibrary library;
    AppController state(&library);

    // "circle" is a catalog id, not a ShapeKind name — it must resolve to an ellipse in a square
    // box, since every shape now simply fills its layout rect.
    state.addShapeClip(QStringLiteral("circle"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(track >= 0);
    QVERIFY(clip >= 0);

    const auto layerNamed = [&](const QString &id) {
        const QVariantList layers = state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap()
                                        .value(QStringLiteral("layers")).toList();
        for (const QVariant &v : layers)
            if (v.toMap().value(QStringLiteral("id")).toString() == id)
                return v.toMap();
        return QVariantMap();
    };

    QVariantMap style = state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("kind")).toString(), QStringLiteral("ellipse"));
    QCOMPARE(style.value(QStringLiteral("layers")).toList().size(), 2);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("width")).toDouble(),
             state.selectedClipData().value(QStringLiteral("height")).toDouble());

    // The legacy flat keys still land on the well-known layers, touching only what they name.
    state.setShapeStyle(track, clip,
                        QVariantMap{{"fillKind", QStringLiteral("linear")},
                                    {"fill", QStringLiteral("#ff00ff00")},
                                    {"strokeStyle", QStringLiteral("dash")}});
    QVariantMap fill = layerNamed(QStringLiteral("fill"));
    QVariantMap stroke = layerNamed(QStringLiteral("stroke"));
    QCOMPARE(fill.value(QStringLiteral("paint")).toMap().value(QStringLiteral("kind")).toString(), QStringLiteral("gradient"));
    QCOMPARE(fill.value(QStringLiteral("paint")).toMap().value(QStringLiteral("color")).toString(), QStringLiteral("#ff00ff00"));
    QCOMPARE(stroke.value(QStringLiteral("dash")).toString(), QStringLiteral("dash"));
    QCOMPARE(stroke.value(QStringLiteral("width")).toDouble(), 4.0); // untouched

    // A layer patch by id merges into that layer only.
    state.setShapeStyle(track, clip,
                        QVariantMap{{"layer", QVariantMap{{"id", QStringLiteral("stroke")},
                                                          {"strokeAlign", QStringLiteral("center")},
                                                          {"width", 9.0},
                                                          {"paint", QVariantMap{{"color", QStringLiteral("#ff0000ff")}}}}}});
    stroke = layerNamed(QStringLiteral("stroke"));
    QCOMPARE(stroke.value(QStringLiteral("strokeAlign")).toString(), QStringLiteral("center"));
    QCOMPARE(stroke.value(QStringLiteral("width")).toDouble(), 9.0);
    QCOMPARE(stroke.value(QStringLiteral("paint")).toMap().value(QStringLiteral("color")).toString(), QStringLiteral("#ff0000ff"));
    QCOMPARE(stroke.value(QStringLiteral("dash")).toString(), QStringLiteral("dash"));
    QCOMPARE(layerNamed(QStringLiteral("fill")).value(QStringLiteral("paint")).toMap().value(QStringLiteral("kind")).toString(),
             QStringLiteral("gradient"));

    // Out-of-range values are clamped rather than stored.
    state.setShapeStyle(track, clip, QVariantMap{{"points", 900}, {"innerRatio", -3.0}});
    style = state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("points")).toInt(), 60);
    QCOMPARE(style.value(QStringLiteral("innerRatio")).toDouble(), 0.05);

    // Each committed change is its own undo step.
    state.undo();
    style = state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap();
    QCOMPARE(style.value(QStringLiteral("points")).toInt(), 5);
    QCOMPARE(layerNamed(QStringLiteral("stroke")).value(QStringLiteral("width")).toDouble(), 9.0);

    state.undo();
    QCOMPARE(layerNamed(QStringLiteral("stroke")).value(QStringLiteral("width")).toDouble(), 4.0);
    QCOMPARE(layerNamed(QStringLiteral("fill")).value(QStringLiteral("paint")).toMap().value(QStringLiteral("kind")).toString(),
             QStringLiteral("gradient"));

    state.undo();
    QCOMPARE(layerNamed(QStringLiteral("fill")).value(QStringLiteral("paint")).toMap().value(QStringLiteral("kind")).toString(),
             QStringLiteral("solid"));
}

// The generic layer ops work on a shape the way they do on a caption, and a shape's style
// scalars are keyframable under the "shape." prefix.
void EditorStateTest::shapeLayersAndKeyframes()
{
    AssetLibrary library;
    AppController state(&library);
    state.addShapeClip(QStringLiteral("star"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(track >= 0);

    const auto layers = [&] {
        return state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap().value(QStringLiteral("layers")).toList();
    };
    QCOMPARE(layers().size(), 2);

    const QString shadowId = state.addStyleLayer(track, clip, QStringLiteral("shadow"));
    QVERIFY(!shadowId.isEmpty());
    QCOMPARE(layers().size(), 3);
    // Shadows go behind everything.
    QCOMPARE(layers().first().toMap().value(QStringLiteral("id")).toString(), shadowId);

    QVERIFY(state.moveStyleLayer(track, clip, shadowId, 2));
    QCOMPARE(layers().last().toMap().value(QStringLiteral("id")).toString(), shadowId);
    state.undo();
    QCOMPARE(layers().first().toMap().value(QStringLiteral("id")).toString(), shadowId);

    // Keyframes: a geometry knob and a layer field, listed, labelled and evaluated.
    state.setClipKeyframe(track, clip, QStringLiteral("shape.cornerRadius"), 0.0, 0.0);
    state.setClipKeyframe(track, clip, QStringLiteral("shape.cornerRadius"), 1.0, 40.0);
    state.setClipKeyframe(track, clip, QStringLiteral("shape.layer.stroke.width"), 0.0, 2.0);
    state.setClipKeyframe(track, clip, QStringLiteral("shape.layer.stroke.width"), 1.0, 12.0);
    state.setClipKeyframe(track, clip, QStringLiteral("shape.layer.") + shadowId + QStringLiteral(".blur"), 0.5, 9.0);
    const QStringList animated = state.clipAnimatedProperties(track, clip);
    QVERIFY(animated.contains(QStringLiteral("shape.cornerRadius")));
    QVERIFY(animated.contains(QStringLiteral("shape.layer.stroke.width")));
    QVERIFY(animated.contains(QStringLiteral("shape.layer.") + shadowId + QStringLiteral(".blur")));
    QVERIFY(!animated.contains(QStringLiteral("shape.points")));
    QCOMPARE(state.keyframePropertyLabel(track, clip, QStringLiteral("shape.cornerRadius")), QStringLiteral("Corner radius"));
    QCOMPARE(state.keyframePropertyLabel(track, clip, QStringLiteral("shape.layer.stroke.width")), QStringLiteral("Stroke · Width"));
    QVERIFY(qAbs(state.propertyValueAt(track, clip, QStringLiteral("shape.cornerRadius"), 0.5, -1.0) - 20.0) < 1.0);
    const QVariantMap keyframes = state.selectedClipData().value(QStringLiteral("shapeStyle")).toMap()
                                      .value(QStringLiteral("keyframes")).toMap();
    QCOMPARE(keyframes.value(QStringLiteral("layer.stroke.width")).toMap().value(QStringLiteral("points")).toList().size(), 2);

    // An unknown layer field is refused rather than stored.
    QVERIFY(!state.clipAnimatedProperties(track, clip).contains(QStringLiteral("shape.layer.stroke.nope")));
    state.setClipKeyframe(track, clip, QStringLiteral("shape.layer.stroke.nope"), 0.0, 1.0);
    QVERIFY(!state.clipAnimatedProperties(track, clip).contains(QStringLiteral("shape.layer.stroke.nope")));

    // Removing a layer drops its tracks; the others stay.
    QVERIFY(state.removeStyleLayer(track, clip, shadowId));
    QCOMPARE(layers().size(), 2);
    QVERIFY(!state.clipAnimatedProperties(track, clip).contains(QStringLiteral("shape.layer.") + shadowId + QStringLiteral(".blur")));
    QVERIFY(state.clipAnimatedProperties(track, clip).contains(QStringLiteral("shape.layer.stroke.width")));

    // The text-only spelling refuses a shape; a caption goes through the generic ops too.
    QVERIFY(state.addTextLayer(track, clip, QStringLiteral("glow")).isEmpty());
    state.addTextClip(QStringLiteral("Hi"), 2.0);
    QVERIFY(!state.addStyleLayer(state.selectedTrack(), state.selectedClip(), QStringLiteral("glow")).isEmpty());

    // 0.30 Academy: an extrusion added to a big title is deep enough to see, in a darker tone of the letters.
    state.setTextStyle(state.selectedTrack(), state.selectedClip(), QVariantMap{{QStringLiteral("pixelSize"), 100.0}});
    const QString extrudeId = state.addStyleLayer(state.selectedTrack(), state.selectedClip(), QStringLiteral("extrude"));
    QVERIFY(!extrudeId.isEmpty());
    const drift::Clip &title = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    const drift::TextShadingLayer *extrude = drift::findTextLayer(title.textStyle.layers, extrudeId);
    QVERIFY(extrude);
    QVERIFY2(extrude->width >= 14.0, qPrintable(QStringLiteral("depth %1").arg(extrude->width)));
}

// A ramp on an audio clip goes through exactly the same session, apply and replace flow a video
// clip does — the only difference is that the editor has a waveform to draw instead of a filmstrip.
void EditorStateTest::speedCurveOnAudioClipRetimesAndReplaces()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Project &project = *state.project();
    drift::Clip clip;
    clip.id = QStringLiteral("clip-audio");
    clip.type = drift::ClipType::Audio;
    clip.name = QStringLiteral("Tone");
    clip.path = QStringLiteral("/tmp/tone.wav");
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(4.0);
    clip.volume.setKeyframe(0, 1.0);
    clip.volume.setKeyframe(drift::secondsToUs(4.0), 0.0);

    drift::Track track{.type = drift::TrackType::Audio};
    track.clips.append(clip);
    // A video track above the audio one, so "directly above the clip's own track" is
    // distinguishable from "at the very top".
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    project.tracks().append(track);
    const int sourceTrack = 1;

    state.speedCurve()->begin(sourceTrack, 0);
    QVERIFY2(state.speedCurve()->active(), qPrintable(state.lastMessage()));
    QCOMPARE(state.speedCurve()->clipPath(), clip.path);
    // No filmstrip on an audio clip, which is what makes the editor fall back to the waveform.
    QVERIFY(state.speedCurve()->filmstripPath().isEmpty());

    // Ramp from half speed up to double, so the retimed duration is neither the source length nor
    // a simple scale of it.
    state.speedCurve()->setPoints(QVariantList{
        QVariantMap{{QStringLiteral("pos"), 0.0}, {QStringLiteral("speed"), 0.5}},
        QVariantMap{{QStringLiteral("pos"), 1.0}, {QStringLiteral("speed"), 2.0}},
    });
    // Timeline length is the integral of 1/speed over the source, (2/3)·ln4 ≈ 0.924 of it here —
    // not the endpoint speed and not the average of the two.
    const double retimedSeconds = state.speedCurve()->retimedDuration();
    QVERIFY2(std::fabs(retimedSeconds - 3.697) < 0.12, qPrintable(QString::number(retimedSeconds)));

    state.speedCurve()->apply();

    // Nothing follows the clip on its track, so the retimed copy takes its place there: no new
    // track, and no empty one left behind.
    QCOMPARE(project.tracks().size(), 2);
    QCOMPARE(project.tracks().at(1).type, drift::TrackType::Audio);
    QCOMPARE(project.tracks().at(1).clips.size(), 1);

    const drift::Clip &retimed = project.tracks().at(1).clips.at(0);
    QVERIFY(retimed.hasSpeedCurve());
    QCOMPARE(retimed.type, drift::ClipType::Audio);
    QCOMPARE(retimed.timelineStart, clip.timelineStart);
    QCOMPARE(retimed.srcIn, clip.srcIn);
    QCOMPARE(retimed.srcOut, clip.srcOut);
    QCOMPARE(retimed.timelineDuration,
             retimed.speedCurve.retimedDurationUs(retimed.srcOut - retimed.srcIn));
    // Volume automation has to follow the retime, or the fade would land at the wrong moment. The
    // key that sat at the clip's old end belongs at its new one, not at the same wall-clock offset.
    QCOMPARE(retimed.volume.keyframes().size(), clip.volume.keyframes().size());
    QCOMPARE(retimed.volume.keyframes().firstKey(), drift::TimeUs{0});
    QVERIFY2(std::llabs(retimed.volume.keyframes().lastKey() - retimed.timelineDuration) < 100'000,
             qPrintable(QString::number(retimed.volume.keyframes().lastKey())));

    // The clip it was made from is gone rather than left playing underneath at the original rate.
    QCOMPARE(project.tracks().at(1).clips.at(0).name, clip.name + QStringLiteral(" (retimed)"));

    state.undo();
    QCOMPARE(project.tracks().size(), 2);
    QCOMPARE(project.tracks().at(1).clips.size(), 1);
    QVERIFY(!project.tracks().at(1).clips.at(0).hasSpeedCurve());
}

// An empty timeline has nothing to play: Play used to start the clock anyway and the playhead ran on
// past the end (01:13 / 00:00).
void EditorStateTest::playOnEmptyTimelineDoesNothing()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.togglePlayback();
    QVERIFY(!state.playing());
    QCOMPARE(state.playheadSeconds(), 0.0);
}

// A ramp that makes the clip longer than the gap before the next one cannot stay on its track; it
// goes on a new track above and the source track keeps the clip that follows.
void EditorStateTest::speedCurveApplyMovesUpWhenItRunsIntoTheNextClip()
{
    AssetLibrary library;
    AppController state(&library);
    drift::Project &project = *state.project();
    drift::Clip first;
    first.id = QStringLiteral("clip-first");
    first.type = drift::ClipType::Video;
    first.name = QStringLiteral("First");
    first.path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
    first.timelineStart = 0;
    first.timelineDuration = drift::secondsToUs(4.0);
    first.srcIn = 0;
    first.srcOut = drift::secondsToUs(4.0);
    drift::Clip second = first;
    second.id = QStringLiteral("clip-second");
    second.name = QStringLiteral("Second");
    second.timelineStart = drift::secondsToUs(4.0);
    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(first);
    track.clips.append(second);
    project.tracks().clear();
    project.tracks().append(track);

    state.speedCurve()->begin(0, 0);
    QVERIFY2(state.speedCurve()->active(), qPrintable(state.lastMessage()));
    // Half speed all the way: the clip doubles to 8 s and would cover the second one.
    state.speedCurve()->setPoints(QVariantList{
        QVariantMap{{QStringLiteral("pos"), 0.0}, {QStringLiteral("speed"), 0.5}},
        QVariantMap{{QStringLiteral("pos"), 1.0}, {QStringLiteral("speed"), 0.5}},
    });
    state.speedCurve()->apply();

    QCOMPARE(project.tracks().size(), 2);
    QCOMPARE(project.tracks().at(0).clips.size(), 1);
    QVERIFY(project.tracks().at(0).clips.at(0).hasSpeedCurve());
    QCOMPARE(project.tracks().at(1).clips.size(), 1);
    QCOMPARE(project.tracks().at(1).clips.at(0).name, QStringLiteral("Second"));
}

// The speed-curve editor plots its ramp over the clip's trimmed source window, so the waveform
// behind it has to cover that window and nothing else. Drawing the whole file put the audio under
// the wrong part of the curve on any clip that had been trimmed.
void EditorStateTest::waveformPeaksForSourceRangeSlicesToTheTrimmedWindow()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString source = dir.filePath(QStringLiteral("half-tone.wav"));
    // Four seconds: a tone for the first two, silence for the last two. Concatenated from two
    // sources rather than gated with volume=enable, which leaves the tail audible.
    QProcess proc;
    proc.start(ffmpeg, {QStringLiteral("-y"),
                        QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                        QStringLiteral("sine=frequency=440:sample_rate=48000:duration=2"),
                        QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                        QStringLiteral("anullsrc=r=48000:cl=mono:d=2"),
                        QStringLiteral("-filter_complex"),
                        QStringLiteral("[0:a][1:a]concat=n=2:v=0:a=1[out]"),
                        QStringLiteral("-map"), QStringLiteral("[out]"),
                        QStringLiteral("-c:a"), QStringLiteral("pcm_s16le"), source});
    QVERIFY(proc.waitForFinished(60000) && proc.exitCode() == 0);

    AssetLibrary library;
    AppController state(&library);

    // The first call kicks off the decode and comes back empty; the peaks land on waveformReady.
    QSignalSpy ready(&state, &AppController::waveformReady);
    QVERIFY(state.waveformPeaksForSourceRange(source, 0.0, 2.0).isEmpty());
    QVERIFY2(ready.wait(60000), "waveform decode did not finish");

    const QVariantList loud = state.waveformPeaksForSourceRange(source, 0.0, 2.0);
    const QVariantList quiet = state.waveformPeaksForSourceRange(source, 2.0, 2.0);
    QVERIFY(loud.size() > 10);
    QCOMPARE(quiet.size(), loud.size());

    // reduceDensePeaks floors silence at 0.05 so it still draws as a hairline.
    for (const QVariant &v : loud)
        QVERIFY2(v.toDouble() > 0.2, qPrintable(QString::number(v.toDouble())));
    for (const QVariant &v : quiet)
        QVERIFY2(v.toDouble() <= 0.06, qPrintable(QString::number(v.toDouble())));

    // The whole-file call is what the editor used to draw: it spans both halves, so it cannot be
    // standing in for either window.
    const QVariantList whole = state.waveformPeaks(source);
    QVERIFY(whole.size() > 10);
    double wholeMin = 1.0;
    double wholeMax = 0.0;
    for (const QVariant &v : whole) {
        wholeMin = qMin(wholeMin, v.toDouble());
        wholeMax = qMax(wholeMax, v.toDouble());
    }
    QVERIFY(wholeMax > 0.2);
    QVERIFY(wholeMin <= 0.06);
}

// The curve editor's filmstrip and waveform both span the clip's trimmed window while the strip's
// frames are sampled across the whole media file, so the session has to publish all three numbers.
// A zero media duration would silently drop the strip back to spreading the whole file across the
// clip, which is the bug this guards.
void EditorStateTest::speedCurveSessionExposesTrimmedSourceWindow()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Project &project = *state.project();

    drift::MediaAsset asset;
    asset.id = QStringLiteral("asset-video");
    asset.path = QStringLiteral("/tmp/video.mp4");
    asset.name = QStringLiteral("Video");
    asset.kind = drift::MediaKind::Video;
    asset.durationUs = drift::secondsToUs(20.0);
    project.assets().insert(asset.id, asset);
    project.assetOrder().append(asset.id);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-video");
    clip.assetId = asset.id;
    clip.type = drift::ClipType::Video;
    clip.name = asset.name;
    clip.path = asset.path;
    clip.filmstripPath = QStringLiteral("/tmp/video.strip.jpg");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(7.0);
    clip.srcIn = drift::secondsToUs(5.0);
    clip.srcOut = drift::secondsToUs(12.0);

    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(clip);
    project.tracks().clear();
    project.tracks().append(track);

    state.speedCurve()->begin(0, 0);
    QVERIFY2(state.speedCurve()->active(), qPrintable(state.lastMessage()));

    QVERIFY(std::fabs(state.speedCurve()->sourceStart() - 5.0) < 1e-6);
    QVERIFY(std::fabs(state.speedCurve()->sourceDuration() - 7.0) < 1e-6);
    QVERIFY(std::fabs(state.speedCurve()->mediaDuration() - 20.0) < 1e-6);

    // What ClipFilmstrip.sourceMapped needs: a real source length and a non-empty window inside it.
    QVERIFY(state.speedCurve()->mediaDuration() > 0.0);
    QVERIFY(state.speedCurve()->sourceDuration() > 0.0);
    QVERIFY(state.speedCurve()->sourceStart() + state.speedCurve()->sourceDuration()
            <= state.speedCurve()->mediaDuration());

    // With no asset entry the length still has to come out positive, or the strip silently falls
    // back to spreading the whole file across the clip.
    project.assets().clear();
    project.assetOrder().clear();
    state.speedCurve()->end();
    state.speedCurve()->begin(0, 0);
    QVERIFY(state.speedCurve()->active());
    QVERIFY(state.speedCurve()->mediaDuration() >= state.speedCurve()->sourceStart()
                                                  + state.speedCurve()->sourceDuration());
}

namespace {

// Generates a silent test pattern of `seconds` at `path`. Returns false when ffmpeg failed.
bool renderTestVideo(const QString &ffmpeg, const QString &path, int seconds)
{
    QProcess proc;
    proc.start(ffmpeg,
               {QStringLiteral("-y"), QStringLiteral("-f"), QStringLiteral("lavfi"),
                QStringLiteral("-i"),
                QStringLiteral("testsrc=d=%1:s=320x240:r=25").arg(seconds),
                QStringLiteral("-pix_fmt"), QStringLiteral("yuv420p"), path});
    return proc.waitForFinished(60000) && proc.exitCode() == 0;
}

// Imports one file into the bin and blocks until its probe has landed.
bool importAndAwait(AssetLibrary &library, const QString &path)
{
    QSignalSpy probed(&library, &AssetLibrary::assetMetadataChanged);
    const int before = library.count();
    library.importUrls({QUrl::fromLocalFile(path)});
    if (library.count() != before + 1)
        return false;
    return probed.wait(60000);
}

} // namespace

// The whole point of the feature: a project set up once — music, outro, CTA — is re-pointed at
// the next video by swapping the file under its bin row, and every clip using it stays put.
void EditorStateTest::replaceSourceRebindsClipsAndClampsTrim()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString original = dir.filePath(QStringLiteral("week1.mp4"));
    const QString replacement = dir.filePath(QStringLiteral("week2.mp4"));
    QVERIFY(renderTestVideo(ffmpeg, original, 10));
    QVERIFY(renderTestVideo(ffmpeg, replacement, 4));

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(importAndAwait(library, original));

    state.addClipFromAsset(0);
    const int trackIndex = state.selectedTrack();
    const int clipIndex = state.selectedClip();
    // addClipFromAsset returns silently on several distinct conditions, and this assertion has
    // failed on a macOS runner while passing everywhere else. Report the state that decides
    // which branch was taken, so the next such failure names the cause instead of just the line.
    QVERIFY2(trackIndex >= 0 && clipIndex >= 0,
             qPrintable(QStringLiteral("no clip selected: track=%1 clip=%2 assets=%3 kind='%4' "
                                       "path='%5' tracks=%6")
                            .arg(trackIndex)
                            .arg(clipIndex)
                            .arg(library.count())
                            .arg(library.assetAt(0).value(QStringLiteral("kind")).toString(),
                                 library.assetAt(0).value(QStringLiteral("path")).toString())
                            .arg(state.project()->tracks().size())));

    drift::Project &project = *state.project();
    // Trim to a window that only the 10s original can satisfy, and drop an effect on it so the
    // work that must survive the swap is represented.
    {
        drift::Clip &clip = project.tracks()[trackIndex].clips[clipIndex];
        clip.timelineStart = drift::secondsToUs(2.0);
        clip.srcIn = drift::secondsToUs(1.0);
        clip.srcOut = drift::secondsToUs(9.0);
        clip.timelineDuration = drift::secondsToUs(8.0);
        clip.effects.append(drift::Effect{.name = QStringLiteral("gblur")});
        clip.faceTrackPath = QStringLiteral("/tmp/stale.landmarks");
        clip.depthPath = QStringLiteral("/tmp/stale.driftdepth");
        clip.faceTrackSrcOffsetUs = drift::secondsToUs(1.0);
    }
    const QString assetId = library.assetIdAt(0);
    const drift::Clip beforeSwap = project.tracks().at(trackIndex).clips.at(clipIndex);

    QSignalSpy finished(state.bin(), &MediaBinController::replaceFinished);
    QVERIFY(state.bin()->replaceSource(0, QUrl::fromLocalFile(replacement)));
    QVERIFY2(finished.wait(60000), "replace did not finish");
    QCOMPARE(finished.count(), 1);
    QVERIFY2(finished.at(0).at(0).toBool(), qPrintable(finished.at(0).at(1).toString()));
    // The 9s out-point cannot survive a 4s file, so exactly this one clip is reported adjusted.
    QCOMPARE(finished.at(0).at(2).toInt(), 1);

    // The bin row is the same row, still the same id, now pointing somewhere else.
    QCOMPARE(library.count(), 1);
    QCOMPARE(library.assetIdAt(0), assetId);
    QCOMPARE(project.asset(assetId)->path, QFileInfo(replacement).absoluteFilePath());

    const drift::Clip &after = project.tracks().at(trackIndex).clips.at(clipIndex);
    QCOMPARE(after.id, beforeSwap.id);
    QCOMPARE(after.assetId, assetId);
    QCOMPARE(after.path, QFileInfo(replacement).absoluteFilePath());
    // Position on the timeline and the editing work on the clip both carry over untouched.
    QCOMPARE(after.timelineStart, beforeSwap.timelineStart);
    QCOMPARE(videoEffectsOf(project, after).size(), 1);
    // Landmarks were baked against the old pixels; keeping them would warp to a face the new
    // footage never had.
    QVERIFY(after.faceTrackPath.isEmpty());
    QCOMPARE(after.faceTrackSrcOffsetUs, drift::TimeUs(0));
    QVERIFY(after.depthPath.isEmpty());
    // The source window is pulled inside the shorter file, and the timeline duration follows so
    // the clip never addresses frames past the end of its media.
    const drift::TimeUs mediaDuration = project.asset(assetId)->durationUs;
    QVERIFY(mediaDuration > 0);
    QVERIFY(after.srcOut <= mediaDuration);
    QCOMPARE(after.srcIn, beforeSwap.srcIn);
    QVERIFY(after.timelineDuration < beforeSwap.timelineDuration);

    // One undo puts the asset and every clip bound to it back on the old file together.
    state.undo();
    QCOMPARE(project.asset(assetId)->path, QFileInfo(original).absoluteFilePath());
    const drift::Clip &undone = project.tracks().at(trackIndex).clips.at(clipIndex);
    QCOMPARE(undone.path, beforeSwap.path);
    QCOMPARE(undone.srcOut, beforeSwap.srcOut);
    QCOMPARE(undone.timelineDuration, beforeSwap.timelineDuration);
    QCOMPARE(undone.faceTrackPath, beforeSwap.faceTrackPath);
    QCOMPARE(undone.depthPath, beforeSwap.depthPath);
}

// A clip's type is fixed at creation and decides which track it may sit on, so audio cannot slot
// into a video row. The refusal has to leave the project exactly as it was.
void EditorStateTest::replaceSourceRefusesADifferentKind()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString video = dir.filePath(QStringLiteral("clip.mp4"));
    QVERIFY(renderTestVideo(ffmpeg, video, 4));

    const QString audio = dir.filePath(QStringLiteral("tone.wav"));
    QProcess proc;
    proc.start(ffmpeg, {QStringLiteral("-y"), QStringLiteral("-f"), QStringLiteral("lavfi"),
                        QStringLiteral("-i"), QStringLiteral("sine=f=440:d=4:r=48000"),
                        QStringLiteral("-c:a"), QStringLiteral("pcm_s16le"), audio});
    QVERIFY(proc.waitForFinished(60000) && proc.exitCode() == 0);

    AssetLibrary library;
    AppController state(&library);
    QVERIFY(importAndAwait(library, video));

    state.addClipFromAsset(0);
    // Asserted rather than assumed: both are dereferenced unguarded below, so a regression in
    // addClipFromAsset would segfault here and take the rest of the suite with it.
    const int trackIndex = state.selectedTrack();
    QVERIFY(trackIndex >= 0);
    drift::Project &project = *state.project();
    const QString assetId = library.assetIdAt(0);
    QVERIFY(project.asset(assetId));
    const QString originalPath = project.asset(assetId)->path;

    QSignalSpy undoStack(&state, &AppController::undoStackChanged);
    QSignalSpy finished(state.bin(), &MediaBinController::replaceFinished);
    QVERIFY(state.bin()->replaceSource(0, QUrl::fromLocalFile(audio)));
    QVERIFY2(finished.wait(60000), "replace did not finish");
    QVERIFY(!finished.at(0).at(0).toBool());
    QVERIFY(!finished.at(0).at(1).toString().isEmpty());

    QCOMPARE(project.asset(assetId)->path, originalPath);
    QCOMPARE(project.tracks().at(trackIndex).clips.at(0).path, originalPath);
    // A refused swap must not leave an empty step on the stack for the user to undo.
    QCOMPARE(undoStack.count(), 0);
}

// The way a freeze frame leaves the project: a PNG destination copies the bytes through
// untouched, while a .jpg destination re-encodes at the same size.
void EditorStateTest::exportImageWritesPngAndJpeg()
{
    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    QImage source(64, 48, QImage::Format_ARGB32);
    source.fill(Qt::red);
    const QString sourcePath = dir.filePath(QStringLiteral("freeze.png"));
    QVERIFY(source.save(sourcePath, "PNG"));

    AssetLibrary library;
    AppController state(&library);

    drift::MediaAsset asset;
    asset.name = QStringLiteral("Freeze frame");
    asset.path = sourcePath;
    asset.kind = drift::MediaKind::Image;
    asset.width = source.width();
    asset.height = source.height();
    QVERIFY(!library.addGeneratedAsset(asset).isEmpty());

    const QString pngOut = dir.filePath(QStringLiteral("out.png"));
    QVERIFY(state.bin()->exportImage(0, QUrl::fromLocalFile(pngOut)));
    QCOMPARE(QFileInfo(pngOut).size(), QFileInfo(sourcePath).size());

    const QString jpegOut = dir.filePath(QStringLiteral("out.jpg"));
    QVERIFY(state.bin()->exportImage(0, QUrl::fromLocalFile(jpegOut)));
    const QImage written(jpegOut);
    QVERIFY(!written.isNull());
    QCOMPARE(written.size(), source.size());

    QVERIFY(!state.bin()->exportImage(1, QUrl::fromLocalFile(dir.filePath(QStringLiteral("no.png")))));
}

void EditorStateTest::startupProjectUrlFromArguments()
{
    QCOMPARE(ProjectFileController::startupProjectUrlFromArguments({QStringLiteral("drift")}), QUrl());
    QCOMPARE(ProjectFileController::startupProjectUrlFromArguments(
                 {QStringLiteral("drift"), QStringLiteral("--verbose")}),
             QUrl());

    const QString spaced = QDir::temp().filePath(QStringLiteral("Untitled Project.drift"));
    const QUrl fromPath = ProjectFileController::startupProjectUrlFromArguments(
        {QStringLiteral("drift"), QStringLiteral("--verbose"), spaced});
    QCOMPARE(fromPath, QUrl::fromLocalFile(spaced));

    const QUrl fileUrl = QUrl::fromLocalFile(spaced);
    const QUrl fromFileUrl = ProjectFileController::startupProjectUrlFromArguments(
        {QStringLiteral("drift"), fileUrl.toString()});
    QCOMPARE(fromFileUrl.toLocalFile(), spaced);
}

// --- Multicam ------------------------------------------------------------------------------

namespace {

// Three stacked cameras, no empty program track. Camera 2's media is offset 100 s from
// timeline zero so a source time taken from the wrong clip is impossible to mistake.
void appendStackedCameras(drift::Project &project)
{
    project.tracks().clear();

    auto addAsset = [&project](const QString &id, const QString &path, double durationSeconds) {
        drift::MediaAsset asset;
        asset.id = id;
        asset.path = path;
        asset.name = id;
        asset.kind = drift::MediaKind::Video;
        asset.durationUs = drift::secondsToUs(durationSeconds);
        project.assets().insert(asset.id, asset);
        project.assetOrder().append(asset.id);
    };

    auto addClip = [](drift::Track &track, const QString &id, const QString &assetId,
                      const QString &path, double startSeconds, double durationSeconds,
                      double srcInSeconds) {
        drift::Clip clip;
        clip.id = id;
        clip.assetId = assetId;
        clip.path = path;
        clip.name = id;
        clip.type = drift::ClipType::Video;
        clip.timelineStart = drift::secondsToUs(startSeconds);
        clip.timelineDuration = drift::secondsToUs(durationSeconds);
        clip.srcIn = drift::secondsToUs(srcInSeconds);
        clip.srcOut = drift::secondsToUs(srcInSeconds + durationSeconds);
        track.clips.append(clip);
    };

    addAsset(QStringLiteral("asset-cam1"), QStringLiteral("/tmp/cam1.mp4"), 60.0);
    addAsset(QStringLiteral("asset-cam2"), QStringLiteral("/tmp/cam2.mp4"), 200.0);
    addAsset(QStringLiteral("asset-cam3"), QStringLiteral("/tmp/cam3.mp4"), 60.0);

    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    addClip(project.tracks()[0], QStringLiteral("cam1"), QStringLiteral("asset-cam1"),
            QStringLiteral("/tmp/cam1.mp4"), 0.0, 10.0, 0.0);

    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    addClip(project.tracks()[1], QStringLiteral("cam2"), QStringLiteral("asset-cam2"),
            QStringLiteral("/tmp/cam2.mp4"), 0.0, 10.0, 100.0);

    project.tracks().append(drift::Track{.type = drift::TrackType::Video});
    addClip(project.tracks()[2], QStringLiteral("cam3"), QStringLiteral("asset-cam3"),
            QStringLiteral("/tmp/cam3.mp4"), 0.0, 10.0, 50.0);
}

void selectStackedCameras(AppController &state)
{
    state.selectClip(0, 0);
    state.addToSelection(1, 0);
    state.addToSelection(2, 0);
}

drift::TimeUs frameSnapped(int fps, double seconds)
{
    const drift::TimeUs step = drift::frameDurationUs(fps);
    return ((drift::secondsToUs(seconds) + step / 2) / step) * step;
}

} // namespace

void EditorStateTest::multicamSessionDoesNotMutateTheProject()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);

    const drift::Project before = state.project()->detachedCopy();
    QVERIFY(state.beginMulticamSession());
    QCOMPARE(state.multicamAngles().size(), 3);
    QCOMPARE(state.multicamActiveAngle(), 0);

    state.setPlayheadSeconds(4.0);
    state.switchMulticamAngle(1);

    QCOMPARE(state.multicamActiveAngle(), 1);
    QCOMPARE(state.project()->toJson(), before.toJson());
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 1);

    const QVariantList lane = state.multicamProgramClips();
    QCOMPARE(lane.size(), 2);
    QCOMPARE(lane.at(0).toMap().value(QStringLiteral("angle")).toInt(), 0);
    QCOMPARE(lane.at(1).toMap().value(QStringLiteral("angle")).toInt(), 1);
}

void EditorStateTest::multicamRecutSplitsAnInterval()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);
    QVERIFY(state.beginMulticamSession());

    state.setPlayheadSeconds(4.0);
    state.switchMulticamAngle(1);

    const QVariantList lane = state.multicamProgramClips();
    QCOMPARE(lane.size(), 2);
    QCOMPARE(lane.at(0).toMap().value(QStringLiteral("angle")).toInt(), 0);
    QCOMPARE(lane.at(1).toMap().value(QStringLiteral("angle")).toInt(), 1);

    state.setPlayheadSeconds(2.0);
    state.switchMulticamAngle(2);
    const QVariantList recut = state.multicamProgramClips();
    QCOMPARE(recut.size(), 3);
    QCOMPARE(recut.at(0).toMap().value(QStringLiteral("angle")).toInt(), 0);
    QCOMPARE(recut.at(1).toMap().value(QStringLiteral("angle")).toInt(), 2);
    QCOMPARE(recut.at(2).toMap().value(QStringLiteral("angle")).toInt(), 1);
}

void EditorStateTest::multicamCancelIsIdentity()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);
    const drift::Project before = state.project()->detachedCopy();

    QVERIFY(state.beginMulticamSession());
    state.setPlayheadSeconds(4.0);
    state.switchMulticamAngle(1);
    state.endMulticamSession();

    QVERIFY(!state.multicamActive());
    QCOMPARE(state.project()->toJson(), before.toJson());
}

void EditorStateTest::multicamSaveSeparateWritesGappedClips()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);
    QVERIFY(state.beginMulticamSession());

    const drift::TimeUs cutUs = frameSnapped(state.projectFile()->projectFps(), 4.0);
    state.setPlayheadSeconds(4.0);
    state.switchMulticamAngle(1);
    state.saveMulticamAsSeparateTracks();

    QVERIFY(!state.multicamActive());
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineEnd(), cutUs);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).path, QStringLiteral("/tmp/cam1.mp4"));

    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    const drift::Clip &cam2 = state.project()->tracks().at(1).clips.at(0);
    QCOMPARE(cam2.timelineStart, cutUs);
    QCOMPARE(cam2.timelineEnd(), drift::secondsToUs(10.0));
    QCOMPARE(cam2.path, QStringLiteral("/tmp/cam2.mp4"));
    QCOMPARE(cam2.srcIn, drift::secondsToUs(100.0) + cutUs);

    QCOMPARE(state.project()->tracks().at(2).clips.size(), 0);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 1);
}

void EditorStateTest::multicamSaveCombinedFlattensOntoTopmost()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);
    QVERIFY(state.beginMulticamSession());

    const drift::TimeUs cutUs = frameSnapped(state.projectFile()->projectFps(), 4.0);
    state.setPlayheadSeconds(4.0);
    state.switchMulticamAngle(1);
    state.saveMulticamCombined();

    QVERIFY(!state.multicamActive());
    const drift::Track &top = state.project()->tracks().at(0);
    QCOMPARE(top.clips.size(), 2);
    QCOMPARE(top.clips.at(0).path, QStringLiteral("/tmp/cam1.mp4"));
    QCOMPARE(top.clips.at(0).timelineEnd(), cutUs);
    QCOMPARE(top.clips.at(1).path, QStringLiteral("/tmp/cam2.mp4"));
    QCOMPARE(top.clips.at(1).timelineStart, cutUs);
    QCOMPARE(top.clips.at(1).srcIn, drift::secondsToUs(100.0) + cutUs);

    QCOMPARE(state.project()->tracks().at(1).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 0);
}

void EditorStateTest::multicamSessionEndsWithTheProject()
{
    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    selectStackedCameras(state);
    QVERIFY(state.beginMulticamSession());
    QVERIFY(state.multicamActive());

    state.projectFile()->newProject();
    QVERIFY(!state.multicamActive());
}

void EditorStateTest::multicamSessionPublishesADecodedTilePerAngle()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate test clips");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString camA = dir.filePath(QStringLiteral("camA.mp4"));
    const QString camB = dir.filePath(QStringLiteral("camB.mp4"));
    QVERIFY(renderTestVideo(ffmpeg, camA, 5));
    QVERIFY(renderTestVideo(ffmpeg, camB, 5));

    AssetLibrary library;
    AppController state(&library);
    appendStackedCameras(*state.project());
    state.project()->tracks()[0].clips[0].path = camA;
    state.project()->tracks()[1].clips[0].path = camB;
    state.project()->tracks()[1].clips[0].srcIn = 0;
    state.project()->tracks()[1].clips[0].srcOut = drift::secondsToUs(5.0);
    selectStackedCameras(state);

    MulticamImageStore::clear();
    QVERIFY(MulticamImageStore::tile(0).isNull());

    QSignalSpy frames(&state, &AppController::multicamFramesChanged);
    state.setPlayheadSeconds(2.0);
    QVERIFY(state.beginMulticamSession());

    QVERIFY(frames.wait(60000));

    const QImage first = MulticamImageStore::tile(0);
    const QImage second = MulticamImageStore::tile(1);
    QVERIFY(!first.isNull());
    QVERIFY(!second.isNull());
    QCOMPARE(first.size(), QSize(320, 240));

    state.endMulticamSession();
    QVERIFY(!state.multicamActive());
    QVERIFY(MulticamImageStore::tile(0).isNull());
}

void EditorStateTest::multicamProviderServesTilesByAngleIdWithRevisionQuery()
{
    MulticamImageStore::clear();

    QImage stored(4, 3, QImage::Format_RGB32);
    stored.fill(Qt::green);
    MulticamImageStore::setTile(1, stored);

    MulticamImageProvider provider;
    QSize size;

    const QImage served = provider.requestImage(QStringLiteral("1?rev=7"), &size, QSize());
    QVERIFY(!served.isNull());
    QCOMPARE(served.size(), QSize(4, 3));
    QCOMPARE(size, QSize(4, 3));

    QCOMPARE(provider.requestImage(QStringLiteral("1"), &size, QSize()).size(), QSize(4, 3));
    QVERIFY(provider.requestImage(QStringLiteral("0?rev=7"), &size, QSize()).isNull());
    QVERIFY(provider.requestImage(QStringLiteral("bogus?rev=7"), &size, QSize()).isNull());

    MulticamImageStore::clear();
}

void EditorStateTest::multicamSetUpBuildsAWorkingRigFromTheBin()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate test clips");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QStringList cams = {dir.filePath(QStringLiteral("cam1.mp4")),
                              dir.filePath(QStringLiteral("cam2.mp4")),
                              dir.filePath(QStringLiteral("cam3.mp4"))};
    for (const QString &cam : cams)
        QVERIFY(renderTestVideo(ffmpeg, cam, 4));

    AssetLibrary library;
    AppController state(&library);
    for (const QString &cam : cams)
        QVERIFY(importAndAwait(library, cam));

    QVERIFY(state.multicamCanSetUp());
    QVERIFY(state.beginMulticamSession());
    state.setUpMulticamFromAssets();

    const QList<drift::Track> &tracks = state.project()->tracks();
    QCOMPARE(tracks.size(), 3);
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(tracks.at(i).type, drift::TrackType::Video);
        QCOMPARE(tracks.at(i).clips.size(), 1);
        QCOMPARE(tracks.at(i).clips.at(0).timelineStart, drift::TimeUs{0});
        QVERIFY(tracks.at(i).clips.at(0).timelineDuration > 0);
    }
    QCOMPARE(tracks.at(0).muted, false);
    QCOMPARE(tracks.at(1).muted, true);
    QCOMPARE(tracks.at(2).muted, true);

    QCOMPARE(state.multicamAngles().size(), 3);
    QVERIFY(!state.multicamCanSetUp());

    state.undo();
    QVERIFY(!state.multicamActive());
    QVERIFY(state.multicamCanSetUp());
}

namespace {

// Two video clips on one track, the second twice as long, so a paste between them has to rescale.
void appendTwoVideoClips(drift::Project &project)
{
    project.tracks().clear();
    project.tracks().append(drift::Track{.type = drift::TrackType::Video});

    for (int i = 0; i < 2; ++i) {
        drift::Clip clip;
        clip.id = QStringLiteral("clip-%1").arg(i);
        clip.type = drift::ClipType::Video;
        clip.name = QStringLiteral("Shot %1").arg(i);
        clip.timelineStart = i == 0 ? 0 : drift::secondsToUs(2.0);
        clip.timelineDuration = drift::secondsToUs(i == 0 ? 2.0 : 4.0);
        clip.srcIn = 0;
        clip.srcOut = clip.timelineDuration;
        project.tracks()[0].clips.append(clip);
    }
}

QList<drift::TimeUs> keyTimes(const drift::Effect &effect, const QString &param)
{
    return effect.paramKeyframes.value(param).keyframes().keys();
}

} // namespace

// Right after curves or a mask are set, their row is what is picked: Split did nothing then.
void EditorStateTest::splitWithTheEffectRowPickedCutsItsClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const drift::Clip host = state.project()->tracks().at(0).clips.at(0);
    const int clipsBefore = state.project()->tracks().at(0).clips.size();
    int lane = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        const drift::Track &track = state.project()->tracks().at(t);
        if (track.isAdjustmentLane() && !track.clips.isEmpty() && track.clips.at(0).linkedClipId == host.id)
            lane = t;
    }
    QVERIFY(lane >= 0);

    state.selectClip(lane, 0);
    state.setPlayheadSeconds(drift::usToSeconds(host.timelineStart + host.timelineDuration / 2));
    state.splitAtPlayhead();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), clipsBefore + 1);
    QCOMPARE(state.project()->tracks().at(lane).clips.size(), 2);
}

// Retiming carries each key across through the moment of source it sat on, but it used to rebuild
// the track from scratch and lose the enabled flag with it — silently switching an animation the
// user had turned off back on.
// 0.39.1 (Jorge, as CapCut): the left edge trims the picture under the keys, by dragging or in the inspector.
void EditorStateTest::trimLeftKeepsKeysOnThePicture()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->tracks()[0].clips.removeAt(1);
    state.selectClip(0, 0);
    const auto clip = [&]() -> const drift::Clip & { return state.project()->tracks().at(0).clips.at(0); };
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 0.25, 0.0);
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 1.5, 1.0);
    state.setSnapEnabled(false);
    const double whole = clip().opacity.evaluateAt(drift::secondsToUs(1.0));
    state.trimClipLeft(0, 0, 0.5);
    QCOMPARE(clip().timelineDuration, drift::secondsToUs(1.5));
    QCOMPARE(clip().opacity.keyframes().lastKey(), drift::secondsToUs(1.0));
    QVERIFY(qAbs(clip().opacity.evaluateAt(drift::secondsToUs(0.5)) - whole) < 1e-6);
    QCOMPARE(state.clipKeyframes(0, 0, QStringLiteral("opacity")).size(), 1); // the other is before the start
    state.trimClipLeft(0, 0, 0.0);
    QCOMPARE(state.clipKeyframes(0, 0, QStringLiteral("opacity")).size(), 2);
    QCOMPARE(clip().opacity.keyframes().firstKey(), drift::secondsToUs(0.25));
}

// 0.39.1: a custom speed left the clip's effects loose at the old length, and neither it nor the plain speed
// moved their keys with the picture.
void EditorStateTest::retimeKeepsEffectsPinnedAndTheirKeysInStep()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    drift::Project &project = *state.project();
    project.tracks()[0].clips.removeAt(1);
    project.tracks()[0].clips[0].path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
    const QString id = project.tracks().at(0).clips.at(0).id;
    state.selectClip(0, 0);
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 0.0, 1.0);
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 2.0, 0.0);
    drift::Clip pinned;
    pinned.id = QStringLiteral("pinned");
    pinned.type = drift::ClipType::Adjustment;
    pinned.adjustmentKind = drift::AdjustmentKind::Mask;
    pinned.mask.shape = drift::MaskShape::Rectangle;
    pinned.linkedClipId = id;
    pinned.timelineDuration = drift::secondsToUs(2.0);
    pinned.srcOut = pinned.timelineDuration;
    drift::KeyframeTrack<double> widths;
    widths.setKeyframe(0, 1.0);
    widths.setKeyframe(drift::secondsToUs(1.0), 0.5);
    pinned.mask.keyframes.insert(QStringLiteral("w"), widths);
    project.tracks()[0].clips.append(pinned);
    const auto find = [&](const QString &clipId) -> const drift::Clip * {
        for (const drift::Track &track : project.tracks()) {
            for (const drift::Clip &clip : track.clips) {
                if (clip.id == clipId)
                    return &clip;
            }
        }
        return nullptr;
    };
    const auto lastWidth = [&] { return find(pinned.id)->mask.keyframes.value(QStringLiteral("w")).keyframes().lastKey(); };

    QVERIFY(state.setClipSpeed(0, 0, 2.0));
    QVERIFY(find(id) && find(pinned.id));
    QCOMPARE(find(id)->opacity.keyframes().lastKey(), drift::secondsToUs(1.0));
    QCOMPARE(lastWidth(), drift::secondsToUs(0.5));

    // The edit lifted the mask onto a lane of its own, so the video's track number changed.
    int videoTrack = -1;
    int videoIndex = -1;
    for (int t = 0; t < project.tracks().size(); ++t) {
        for (int i = 0; i < project.tracks().at(t).clips.size(); ++i) {
            if (project.tracks().at(t).clips.at(i).id == id) {
                videoTrack = t;
                videoIndex = i;
            }
        }
    }
    QVERIFY(videoIndex >= 0);
    state.speedCurve()->begin(videoTrack, videoIndex);
    QVERIFY2(state.speedCurve()->active(), qPrintable(state.lastMessage()));
    state.speedCurve()->setPoints(QVariantList{
        QVariantMap{{QStringLiteral("pos"), 0.0}, {QStringLiteral("speed"), 0.5}},
        QVariantMap{{QStringLiteral("pos"), 1.0}, {QStringLiteral("speed"), 0.5}},
    });
    state.speedCurve()->apply();
    const drift::Clip *slow = find(id);
    QVERIFY(slow && find(pinned.id));
    QCOMPARE(find(pinned.id)->linkedClipId, id);
    QVERIFY(qAbs(slow->timelineDuration - drift::secondsToUs(4.0)) < 50000);
    QCOMPARE(find(pinned.id)->timelineDuration, slow->timelineDuration);
    QVERIFY(qAbs(slow->opacity.keyframes().lastKey() - slow->timelineDuration) < 50000);
    QVERIFY(qAbs(lastWidth() - slow->timelineDuration / 2) < 50000);
}

void EditorStateTest::retimeKeepsDisabledKeyframeTrackDisabled()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-retime");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Shot");
    clip.path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(4.0);

    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(clip);
    state.project()->tracks().clear();
    state.project()->tracks().append(track);

    state.selectClip(0, 0);
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 0.0, 1.0);
    state.setClipKeyframe(0, 0, QStringLiteral("opacity"), 4.0, 0.0);
    state.setClipPropertyKeyframesEnabled(0, 0, QStringLiteral("opacity"), false);
    QVERIFY(!state.clipPropertyKeyframesEnabled(0, 0, QStringLiteral("opacity")));

    state.speedCurve()->begin(0, 0);
    QVERIFY2(state.speedCurve()->active(), qPrintable(state.lastMessage()));
    state.speedCurve()->setPoints(QVariantList{
        QVariantMap{{QStringLiteral("x"), 0.0}, {QStringLiteral("y"), 0.5}},
        QVariantMap{{QStringLiteral("x"), 1.0}, {QStringLiteral("y"), 0.5}},
    });
    state.speedCurve()->apply();

    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    state.selectClip(0, 0);
    QVERIFY(!state.clipPropertyKeyframesEnabled(0, 0, QStringLiteral("opacity")));
}

// The headline behaviour: a copied stack lands on top of what the target already has, and its
// animation is stretched to the target's length rather than sliding against the picture.
void EditorStateTest::effectStackCopyPasteAppendsAndRescales()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.setClipKeyframe(0, 0, QStringLiteral("fx.0.contrast"), 0.0, 1.0);
    state.setClipKeyframe(0, 0, QStringLiteral("fx.0.contrast"), 2.0, 2.0);
    QCOMPARE(keyTimes(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0)).at(0),
                      QStringLiteral("contrast")).size(), 2);

    state.copyClipEffectsToClipboard(0, 0);
    QVERIFY(state.clipboardHasEffects());

    state.selectClip(0, 1);
    state.addEffect(0, 1, QStringLiteral("adjust.brightness"));
    state.pasteEffectsFromClipboard(0, 1);

    const QList<drift::Effect> target =
        videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1));
    QCOMPARE(target.size(), 2);
    // Appended, not prepended and not replacing.
    QCOMPARE(target.at(0).catalogId, QStringLiteral("adjust.brightness"));
    QCOMPARE(target.at(1).catalogId, QStringLiteral("adjust.contrast"));
    // 2s of source stretched over a 4s clip.
    QCOMPARE(keyTimes(target.at(1), QStringLiteral("contrast")),
             (QList<drift::TimeUs>{0, drift::secondsToUs(4.0)}));
    // The clip it was copied from is untouched.
    QCOMPARE(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0)).size(), 1);

    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).size(), 1);
}

// Chroma key's backdrop is picked with a swatch in the Effects card. The swatch shows only for
// params effectToMap flags as a hue, and it writes degrees through the same fx.<n>.<key> path as
// the slider — so the flag has to land on u_keyHue and nowhere else.
void EditorStateTest::chromaKeyHueIsFlaggedForTheColourSwatch()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("key.chroma"));
    const QVariantList effects = state.selectedClipEffects();
    QCOMPARE(effects.size(), 1);
    const QVariantList params = effects.first().toMap().value(QStringLiteral("params")).toList();
    QVERIFY(!params.isEmpty());
    for (const QVariant &value : params) {
        const QVariantMap param = value.toMap();
        const bool isKeyHue = param.value(QStringLiteral("key")).toString() == QStringLiteral("u_keyHue");
        QCOMPARE(param.value(QStringLiteral("hue")).toBool(), isKeyHue);
    }

    // Picking blue in the swatch lands as 240 degrees on the effect — as a plain value, not a key.
    // The swatch writes like the slider's drag; setClipKeyframe would force a key at the playhead
    // and a second pick elsewhere would animate the key colour.
    const auto pick = [&state](double atSeconds, double hue) {
        state.beginPreviewDrag(QStringLiteral("Edit Key Colour"));
        state.previewSetClipKeyframe(0, 0, QStringLiteral("fx.0.u_keyHue"), atSeconds, hue);
        state.commitPreviewDrag();
    };
    pick(1.0, 240.0);
    pick(3.0, 200.0);
    QList<drift::Effect> stack = videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0));
    QCOMPARE(stack.size(), 1);
    QCOMPARE(stack.first().parameters.value(QStringLiteral("u_keyHue")).toDouble(), 200.0);
    QVERIFY(stack.first().paramKeyframes.value(QStringLiteral("u_keyHue")).isEmpty());

    // Each pick is one undo step.
    state.undo();
    stack = videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0));
    QCOMPARE(stack.first().parameters.value(QStringLiteral("u_keyHue")).toDouble(), 240.0);

    // Ordinary float params stay unflagged.
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const QVariantMap contrast = state.selectedClipEffects().last().toMap();
    for (const QVariant &value : contrast.value(QStringLiteral("params")).toList())
        QVERIFY(!value.toMap().value(QStringLiteral("hue")).toBool());
}

// The executable form of "appending never shifts an existing effect index": keyframe-graph
// properties are addressed "fx.<n>.<key>", so a paste that prepended or replaced would silently
// repoint every one of them.
void EditorStateTest::pastedEffectsKeepTheKeyframeGraphSelection()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.copyClipEffectsToClipboard(0, 0);

    state.selectClip(0, 1);
    state.addEffect(0, 1, QStringLiteral("adjust.brightness"));
    state.toggleKeyframeGraphPropertyVisible(QStringLiteral("fx.0.brightness"));
    const QStringList before = state.keyframeGraphHiddenProperties();
    QVERIFY(before.contains(QStringLiteral("fx.0.brightness")));

    state.pasteEffectsFromClipboard(0, 1);
    QCOMPARE(state.keyframeGraphHiddenProperties(), before);
}

void EditorStateTest::copiedSingleEffectRoutesToTheRightList()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.addAudioEffect(0, 0, QStringLiteral("space.autopan"));
    QCOMPARE(audioEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0)).size(), 1);

    // One video effect: video side only.
    state.copyEffectToClipboard(0, 0, 0);
    state.pasteEffectsFromClipboard(0, 1);
    QCOMPARE(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).size(), 1);
    QCOMPARE(audioEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).size(), 0);

    // One audio effect: audio side only.
    state.copyAudioEffectToClipboard(0, 0, 0);
    state.pasteEffectsFromClipboard(0, 1);
    QCOMPARE(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).size(), 1);
    QCOMPARE(audioEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).size(), 1);
    QCOMPARE(audioEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).at(0).catalogId,
             QStringLiteral("space.autopan"));
}

// "afx.<i>.<key>" reaches the audio stack on the linked adjustment through the same keyframe
// invokables the video inspector uses, and the inspector map reports the track back.
void EditorStateTest::audioEffectParamsKeyframeThroughTheGenericApi()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addAudioEffect(0, 0, QStringLiteral("space.autopan"));
    const int track = mediaTrackIndex(*state.project(), 0);
    state.selectClip(track, 0);
    const QString prop = QStringLiteral("afx.0.rate");
    state.setClipKeyframe(track, 0, prop, 0.0, 0.5);
    state.setClipKeyframe(track, 0, prop, 2.0, 4.0);

    const drift::Effect effect = audioEffectsOf(*state.project(), mediaClip(*state.project(), 0, 0)).at(0);
    QCOMPARE(effect.paramKeyframes.value(QStringLiteral("rate")).keyframes().size(), 2);
    const double mid = state.propertyValueAt(track, 0, prop, 1.0, 0.0);
    QVERIFY2(mid > 0.5 && mid < 4.0, qPrintable(QString::number(mid)));
    QVERIFY(state.clipAnimatedProperties(track, 0).contains(prop));

    const QVariantMap first = state.selectedClipAudioEffects().value(0).toMap();
    const QVariantList params = first.value(QStringLiteral("params")).toList();
    bool found = false;
    for (const QVariant &p : params) {
        const QVariantMap param = p.toMap();
        if (param.value(QStringLiteral("key")).toString() != QLatin1String("rate"))
            continue;
        found = true;
        QCOMPARE(param.value(QStringLiteral("prop")).toString(), prop);
        QCOMPARE(param.value(QStringLiteral("keyframes")).toMap().value(QStringLiteral("points")).toList().size(), 2);
    }
    QVERIFY(found);
}

// Audio effects run in the mixer and the audio inspector is hidden for clips with no audio, so
// pasting them onto a title would leave them invisible and inert.
void EditorStateTest::pastedAudioEffectsAreDroppedOnClipsWithNoAudio()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.addAudioEffect(0, 0, QStringLiteral("space.autopan"));
    state.copyClipEffectsToClipboard(0, 0);

    state.addTextClip(QStringLiteral("Title"), 0.0);
    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QCOMPARE(state.project()->tracks().at(track).clips.at(clip).type, drift::ClipType::Text);

    state.pasteEffectsFromClipboard(track, clip);
    const drift::Clip &pasteTarget = state.project()->tracks().at(track).clips.at(clip);
    QCOMPARE(videoEffectsOf(*state.project(), pasteTarget).size(), 1);
    QVERIFY(audioEffectsOf(*state.project(), pasteTarget).isEmpty());
}

// An effect from an addon the user has not installed is kept, exactly as project load keeps it, so
// the stack survives the round-trip and starts working once the pack is installed.
void EditorStateTest::pastedUnknownEffectIsKeptAndReported()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    drift::EffectStackPreset stack;
    stack.sourceDurationUs = drift::secondsToUs(2.0);
    drift::Effect known;
    known.catalogId = QStringLiteral("adjust.contrast");
    stack.effects.append(known);
    drift::Effect unknown;
    unknown.catalogId = QStringLiteral("nope.not_installed");
    stack.effects.append(unknown);

    QGuiApplication::clipboard()->setText(QString::fromUtf8(
        QJsonDocument(drift::effectStackToJson(stack)).toJson(QJsonDocument::Compact)));

    state.selectClip(0, 1);
    state.pasteEffectsFromClipboard(0, 1);

    const QList<drift::Effect> target =
        videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1));
    QCOMPARE(target.size(), 2);
    QCOMPARE(target.at(1).catalogId, QStringLiteral("nope.not_installed"));
    // finishEdit() clears lastMessage, so the warning has to survive being emitted after it.
    QVERIFY(state.lastMessage().contains(QStringLiteral("nope.not_installed")));
}

void EditorStateTest::clipboardHasEffectsIgnoresOrdinaryText()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    QGuiApplication::clipboard()->setText(QStringLiteral("just some prose about \"drift\" wood"));
    QVERIFY(!state.clipboardHasEffects());

    state.selectClip(0, 1);
    state.pasteEffectsFromClipboard(0, 1);
    QVERIFY(videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1)).isEmpty());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.copyClipEffectsToClipboard(0, 0);
    QVERIFY(state.clipboardHasEffects());
}

void EditorStateTest::savedEffectPresetAppliesToAnotherClip()
{
    const QString org = QCoreApplication::organizationName();
    const QString app = QCoreApplication::applicationName();
    QStandardPaths::setTestModeEnabled(true);
    QCoreApplication::setOrganizationName(QStringLiteral("DriftTest"));
    QCoreApplication::setApplicationName(QStringLiteral("DriftTestEffectPresetApply"));
    QFile::remove(drift::EffectStackStore::storePath());
    drift::EffectStackStore::instance().reload();

    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    state.setClipKeyframe(0, 0, QStringLiteral("fx.0.contrast"), 0.0, 1.0);
    state.setClipKeyframe(0, 0, QStringLiteral("fx.0.contrast"), 2.0, 2.0);

    const QString id = state.saveClipEffectsAsPreset(0, 0, QStringLiteral("Grade"));
    QVERIFY(!id.isEmpty());
    QCOMPARE(state.userEffectPresets().size(), 1);

    state.selectClip(0, 1);
    state.addEffect(0, 1, QStringLiteral("adjust.brightness"));
    state.applyEffectPreset(0, 1, id);

    const QList<drift::Effect> target =
        videoEffectsOf(*state.project(), mediaClip(*state.project(), 0, 1));
    QCOMPARE(target.size(), 2);
    QCOMPARE(target.at(0).catalogId, QStringLiteral("adjust.brightness"));
    QCOMPARE(keyTimes(target.at(1), QStringLiteral("contrast")),
             (QList<drift::TimeUs>{0, drift::secondsToUs(4.0)}));

    QVERIFY(state.deleteUserEffectPreset(id));
    QFile::remove(drift::EffectStackStore::storePath());
    drift::EffectStackStore::instance().reload();
    QCoreApplication::setOrganizationName(org);
    QCoreApplication::setApplicationName(app);
    QStandardPaths::setTestModeEnabled(false);
}

void EditorStateTest::multiTrackAudioSelectionAndExtraction()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a multi-track test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());

    const QString multiTrack = dir.filePath(QStringLiteral("obs_multitrack.mkv"));
    QProcess make;
    make.start(ffmpeg,
               {QStringLiteral("-y"),
                QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"), QStringLiteral("color=c=blue:s=64x32:r=25:d=2"),
                QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"), QStringLiteral("sine=frequency=440:d=2"),
                QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"), QStringLiteral("sine=frequency=880:d=2"),
                QStringLiteral("-map"), QStringLiteral("0:v"),
                QStringLiteral("-map"), QStringLiteral("1:a"),
                QStringLiteral("-map"), QStringLiteral("2:a"),
                QStringLiteral("-metadata:s:a:0"), QStringLiteral("title=Desktop"),
                QStringLiteral("-metadata:s:a:1"), QStringLiteral("title=Mic"),
                QStringLiteral("-c:v"), QStringLiteral("libx264"),
                QStringLiteral("-c:a"), QStringLiteral("aac"),
                multiTrack});
    QVERIFY(make.waitForFinished(30000));
    QCOMPARE(make.exitCode(), 0);

    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-obs");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("OBS Recording");
    clip.path = multiTrack;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});
    state.project()->tracks()[0].clips.append(clip);
    state.selectClip(0, 0);

    // Check clip audio streams
    const QVariantList streams = state.clipAudioStreams(0, 0);
    QCOMPARE(streams.size(), 2);
    QCOMPARE(streams[0].toMap().value(QStringLiteral("title")).toString(), QStringLiteral("Desktop"));
    QCOMPARE(streams[1].toMap().value(QStringLiteral("title")).toString(), QStringLiteral("Mic"));
    QCOMPARE(state.clipAudioStreamCount(0, 0), 2);

    // Initial audioStreamIndex should be 0
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("audioStreamIndex")).toInt(), 0);

    // Select second audio stream
    state.setClipAudioStreamIndex(0, 0, 1);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("audioStreamIndex")).toInt(), 1);

    // Undo should restore audioStreamIndex to 0
    state.undo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("audioStreamIndex")).toInt(), 0);

    state.redo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("audioStreamIndex")).toInt(), 1);

    // Extract all audio tracks
    state.separateAllAudioTracks(0, 0);
    // Video clip should now have suppressEmbeddedAudio = true
    const drift::Clip &videoClip = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(videoClip.suppressEmbeddedAudio);
    QVERIFY(!videoClip.linkId.isEmpty());

    // Should have created audio tracks with companion clips
    bool hasAudioTrack1 = false;
    bool hasAudioTrack2 = false;
    for (const drift::Track &track : state.project()->tracks()) {
        if (track.type != drift::TrackType::Audio)
            continue;
        for (const drift::Clip &clip : track.clips) {
            if (clip.linkId == videoClip.linkId) {
                if (clip.audioStreamIndex == 0)
                    hasAudioTrack1 = true;
                else if (clip.audioStreamIndex == 1)
                    hasAudioTrack2 = true;
            }
        }
    }
    QVERIFY(hasAudioTrack1);
    QVERIFY(hasAudioTrack2);
}

// Pan is a plain scalar rather than a keyframe track, so it has its own save/load and undo
// path; showChannelWaveforms is view-only and takes no undo entry at all, which is the same
// split showWaveform already has.
void EditorStateTest::panAndChannelWaveformsPersistAndUndo()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-pan");
    clip.type = drift::ClipType::Audio;
    clip.path = QStringLiteral("/nonexistent/tone.wav");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});
    state.project()->tracks()[0].clips.append(clip);
    state.selectClip(0, 0);

    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), 0.0);

    state.setClipPan(0, 0, -0.6);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), -0.6);

    // Out of range is clamped rather than rejected, the way McpController::setClipVolume clamps.
    state.setClipPan(0, 0, -4.0);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), -1.0);

    state.undo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), -0.6);
    state.undo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), 0.0);
    state.redo();
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("pan")).toDouble(), -0.6);

    // View-only: no undo entry, so undoing after it must not switch it back off.
    QVERIFY(!state.trackShowChannelWaveforms(0));
    state.setTrackShowChannelWaveforms(0, true);
    QVERIFY(state.trackShowChannelWaveforms(0));

    QString error;
    const drift::Project loaded =
        drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QCOMPARE(loaded.tracks().size(), 1);
    QVERIFY(loaded.tracks().at(0).showChannelWaveforms);
    QCOMPARE(loaded.tracks().at(0).clips.at(0).pan, -0.6);
}

// Every one of these edit paths binds a `Clip &` or `Track &` before snapshotting the project
// for undo. Project's tracks deep-detach on copy so that the snapshot cannot alias the live
// project — without that, the write through the already-bound reference goes into the snapshot
// too, the "before" state becomes the "after" state, and undo restores the value just set.
// This asserts the whole class at once, since a regression would be silent and reach every one
// of them at the same time.
void EditorStateTest::undoRevertsClipPropertyEdits()
{
    const auto fresh = [](AppController &state, drift::ClipType type) {
        drift::Clip clip;
        clip.id = QStringLiteral("c1");
        clip.type = type;
        clip.path = QStringLiteral("/nonexistent/v.mp4");
        clip.name = QStringLiteral("orig");
        clip.timelineStart = 0;
        clip.timelineDuration = drift::secondsToUs(4.0);
        clip.srcIn = 0;
        clip.srcOut = clip.timelineDuration;
        state.project()->tracks().clear();
        state.project()->tracks().append(drift::Track{
            .type = type == drift::ClipType::Audio ? drift::TrackType::Audio
                                                   : drift::TrackType::Video});
        state.project()->tracks()[0].clips.append(clip);
        state.selectClip(0, 0);
    };
    const auto clip0 = [](AppController &s) { return s.project()->tracks().at(0).clips.at(0); };

    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipSpeed(0, 0, 2.0);
        QCOMPARE(clip0(s).speed, 2.0);
        s.undo();
        QCOMPARE(clip0(s).speed, 1.0);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Image);
        QVERIFY(!s.setClipSpeed(0, 0, 2.0));
        QCOMPARE(clip0(s).speed, 1.0);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Audio);
        s.setClipFade(0, 0, 1.0, 0.5);
        QCOMPARE(clip0(s).fadeInUs, drift::secondsToUs(1.0));
        s.undo();
        QCOMPARE(clip0(s).fadeInUs, 0);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipBlendMode(0, 0, QStringLiteral("multiply"));
        QCOMPARE(clip0(s).blendMode, drift::BlendMode::Multiply);
        s.undo();
        QCOMPARE(clip0(s).blendMode, drift::BlendMode::Normal);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipStart(0, 0, 3.0);
        QCOMPARE(clip0(s).timelineStart, drift::secondsToUs(3.0));
        s.undo();
        QCOMPARE(clip0(s).timelineStart, 0);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipFlip(0, 0, true, false);
        QVERIFY(clip0(s).flipH);
        s.undo();
        QVERIFY(!clip0(s).flipH);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipReverse(0, 0, true);
        QVERIFY(clip0(s).reverse);
        s.undo();
        QVERIFY(!clip0(s).reverse);
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.setClipTrim(0, 0, 1.0, 3.0);
        QCOMPARE(clip0(s).timelineDuration, drift::secondsToUs(2.0));
        s.undo();
        QCOMPARE(clip0(s).timelineDuration, drift::secondsToUs(4.0));
    }
    {
        AssetLibrary l; AppController s(&l); fresh(s, drift::ClipType::Video);
        s.stabilize()->setMode(0, 0, QStringLiteral("keyframes"));
        QCOMPARE(clip0(s).stabilizeMode, drift::StabilizeMode::Keyframes);
        s.undo();
        QCOMPARE(clip0(s).stabilizeMode, drift::StabilizeMode::Bake);
    }
}

// Audio effects live on an adjustment pinned to the clip, sitting on a lane of the clip's own
// track, and a lane's effects reach the mix through that track's clips. Separating audio sets
// suppressEmbeddedAudio, so the video clip stops contributing audio entirely — the adjustment
// has to move to the new audio track's lane or it silently applies to nothing. The speed curve
// has to come across for the same "still describes the same audio" reason.
void EditorStateTest::separateAudioCarriesAudioEffectsAndSpeedCurve()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("av.mkv"));
    QProcess make;
    make.start(ffmpeg, {QStringLiteral("-y"),
                        QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                        QStringLiteral("color=c=blue:s=64x32:r=25:d=2"),
                        QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                        QStringLiteral("sine=frequency=440:d=2"),
                        QStringLiteral("-c:v"), QStringLiteral("libx264"),
                        QStringLiteral("-c:a"), QStringLiteral("aac"), path});
    QVERIFY(make.waitForFinished(30000));
    QCOMPARE(make.exitCode(), 0);

    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-av");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("AV");
    clip.path = path;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(2.0);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    clip.speedCurve = drift::SpeedCurve::flat(0.5);
    clip.syncDurationFromSpeedCurve();
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});
    state.project()->tracks()[0].clips.append(clip);
    state.selectClip(0, 0);

    // Lands on an audio-kind adjustment pinned to the clip, on a lane of the video track.
    const QVariantList catalog = state.audioEffectCatalog();
    QVERIFY(!catalog.isEmpty());
    const QString effectId = catalog.first().toMap().value(QStringLiteral("id")).toString();
    QVERIFY(!effectId.isEmpty());
    state.addAudioEffect(0, 0, effectId);

    const auto audioEffectAdjustments = [](const drift::Project &p) {
        QList<QPair<QString, QString>> found; // parentTrackId, linkedClipId
        for (const drift::Track &t : p.tracks()) {
            if (!t.isAdjustmentLane())
                continue;
            for (const drift::Clip &c : t.clips) {
                if (c.adjustmentKind == drift::AdjustmentKind::AudioEffects
                    && !c.audioEffects.isEmpty())
                    found.append({t.parentTrackId, c.linkedClipId});
            }
        }
        return found;
    };

    QCOMPARE(audioEffectAdjustments(*state.project()).size(), 1);

    int videoTrack = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (state.project()->tracks().at(t).type == drift::TrackType::Video)
            videoTrack = t;
    }
    QVERIFY(videoTrack >= 0);
    state.selectClip(videoTrack, 0);
    state.separateAudioFromSelection();

    // The companion exists and mirrors the whole retiming, curve included.
    const drift::Clip *companion = nullptr;
    QString audioTrackId;
    for (const drift::Track &t : state.project()->tracks()) {
        if (t.type != drift::TrackType::Audio)
            continue;
        for (const drift::Clip &c : t.clips) {
            if (c.type == drift::ClipType::Audio) {
                companion = &c;
                audioTrackId = t.id;
            }
        }
    }
    QVERIFY(companion != nullptr);
    QVERIFY(!companion->speedCurve.isEmpty());
    QCOMPARE(companion->timelineDuration, clip.timelineDuration);

    // Exactly one audio-effect adjustment, now hanging off the audio track and pinned to the
    // companion — not left behind on the video track's lane.
    const auto after = audioEffectAdjustments(*state.project());
    QCOMPARE(after.size(), 1);
    QVERIFY(!audioTrackId.isEmpty());
    QCOMPARE(after.first().first, audioTrackId);
    QCOMPARE(after.first().second, companion->id);
}

// The timeline's keyframe lane is populated from clipAnimatedProperties, and only opens when
// that list is non-empty. Volume has to appear there for an audio clip or the lane stays shut on
// the Audio tab no matter what the visibility gate allows.
void EditorStateTest::volumeIsAnAnimatedPropertyOnAudioClips()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-vol");
    clip.type = drift::ClipType::Audio;
    clip.path = QStringLiteral("/nonexistent/tone.wav");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});
    state.project()->tracks()[0].clips.append(clip);
    state.selectClip(0, 0);

    // Unkeyed, and a static value kept as a lone key at the origin, both read as "not animated" —
    // that is the base value, not a curve, and it is the same rule every other property follows.
    QVERIFY(!state.clipAnimatedProperties(0, 0).contains(QStringLiteral("volume")));
    state.project()->tracks()[0].clips[0].volume.setKeyframe(0, 0.8);
    QVERIFY(!state.clipAnimatedProperties(0, 0).contains(QStringLiteral("volume")));
    // A key put on purpose (the diamond, After Effects' stopwatch) is an animation even alone at
    // the start (0.25, Jorge: «cuando se pone fotograma en el segundo 0 no aparece»).
    state.setClipKeyframe(0, 0, QStringLiteral("volume"), 0.0, 1.0);
    QVERIFY(state.clipAnimatedProperties(0, 0).contains(QStringLiteral("volume")));

    // A second key is a real ramp, so the lane has something to draw.
    state.setClipKeyframe(0, 0, QStringLiteral("volume"), 2.0, 0.25);
    QVERIFY(state.clipAnimatedProperties(0, 0).contains(QStringLiteral("volume")));

    const QVariantList points = state.clipKeyframes(0, 0, QStringLiteral("volume"));
    QCOMPARE(points.size(), 2);
    QCOMPARE(state.propertyValueAt(0, 0, QStringLiteral("volume"), 0.0, 1.0), 1.0);
    QCOMPARE(state.propertyValueAt(0, 0, QStringLiteral("volume"), 2.0, 1.0), 0.25);
}

// The track header's per-channel toggle is bound to trackMaxChannelCount, and bindings in the
// header re-evaluate on tracksChanged. Peak decoding reports through waveformRangeReady instead,
// so anything sourcing the channel count from the decode cache is unavailable at the moment the
// header is first built and only appears after some unrelated edit — which is exactly what a
// mute/unmute is. The count therefore has to come from the container metadata, available with no
// decode at all.
void EditorStateTest::channelCountIsKnownBeforeAnythingDecodes()
{
    const QString ffmpeg = QStandardPaths::findExecutable(QStringLiteral("ffmpeg"));
    if (ffmpeg.isEmpty())
        QSKIP("ffmpeg not available to generate a multi-channel test clip");

    QTemporaryDir dir;
    QVERIFY(dir.isValid());
    const QString path = dir.filePath(QStringLiteral("surround.wav"));
    QProcess make;
    make.start(ffmpeg, {QStringLiteral("-y"),
                        QStringLiteral("-f"), QStringLiteral("lavfi"), QStringLiteral("-i"),
                        QStringLiteral("sine=frequency=440:sample_rate=48000:duration=1"),
                        QStringLiteral("-af"), QStringLiteral("pan=6c|c0=c0|c1=c0|c2=c0"
                                                              "|c3=c0|c4=c0|c5=c0"),
                        QStringLiteral("-c:a"), QStringLiteral("pcm_s16le"), path});
    QVERIFY(make.waitForFinished(30000));
    QCOMPARE(make.exitCode(), 0);

    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-surround");
    clip.type = drift::ClipType::Audio;
    clip.path = path;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(1.0);
    clip.srcIn = 0;
    clip.srcOut = clip.timelineDuration;
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Audio});
    state.project()->tracks()[0].clips.append(clip);

    // No peaks have been requested, so nothing has decoded — the toggle's condition must hold
    // anyway. waveformChannelCount is the decode-backed one and is expected to be 0 here.
    QCOMPARE(state.waveformChannelCount(path, 0), 0);
    QCOMPARE(state.trackMaxChannelCount(0), 6);

    // Mono and missing sources give it nothing to split, so the toggle stays hidden.
    state.project()->tracks()[0].clips[0].path = QStringLiteral("/nonexistent/none.wav");
    QCOMPARE(state.trackMaxChannelCount(0), 0);
}

void EditorStateTest::adjustmentLayerCreationAndCompositing()
{
    AssetLibrary library;
    AppController state(&library);

    // Initial state: 1 default video track with 0 clips
    QCOMPARE(state.project()->tracks().size(), 1);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);

    // Add an adjustment clip at 0 with duration 5.0 seconds
    state.addAdjustmentClip(0.0, 5.0);

    // An adjustment is no longer a clip squatting on a video track: it gets a track of its own,
    // prepended so it composites over everything below it.
    QCOMPARE(state.project()->tracks().size(), 2);
    const drift::Track &track = state.project()->tracks().at(0);
    QCOMPARE(track.type, drift::TrackType::Adjustment);
    QCOMPARE(track.adjustmentScope, drift::AdjustmentScope::AllBelow);
    QVERIFY(!track.isAdjustmentLane());
    QCOMPARE(track.clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(1).type, drift::TrackType::Video);

    const drift::Clip &adjClip = track.clips.at(0);
    QCOMPARE(adjClip.type, drift::ClipType::Adjustment);
    QCOMPARE(adjClip.adjustmentKind, drift::AdjustmentKind::VideoEffects);
    QVERIFY(adjClip.linkedClipId.isEmpty());
    QCOMPARE(adjClip.timelineStart, 0);
    QCOMPARE(adjClip.timelineDuration, drift::secondsToUs(5.0));

    // Exposed to QML as "adjustment"
    const QVariantMap clipMap = state.clipAt(0, 0);
    QCOMPARE(clipMap.value(QStringLiteral("kind")).toString(), QStringLiteral("adjustment"));
    QCOMPARE(clipMap.value(QStringLiteral("duration")).toDouble(), 5.0);

    // Selection should be on the new clip
    QCOMPARE(state.selectedTrack(), 0);
    QCOMPARE(state.selectedClip(), 0);

    // An adjustment hosts its own stack, so an effect added to it lands on the clip itself
    // rather than being hoisted onto a lane.
    state.addEffect(0, 0, QStringLiteral("builtin.effects.gaussian_blur"));
    const drift::Clip &withEffect = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(withEffect.effects.size(), 1);
    QCOMPARE(withEffect.effects.at(0).catalogId, QStringLiteral("builtin.effects.gaussian_blur"));

    // The timeline labels an adjustment with the effects it carries and tints it by kind, so
    // both have to reach QML: a display label per effect, and the kind on the clip.
    const QVariantMap withEffectMap = state.clipAt(0, 0);
    QCOMPARE(withEffectMap.value(QStringLiteral("adjustmentKind")).toString(),
             QStringLiteral("videoEffects"));
    const QVariantList reportedEffects =
        withEffectMap.value(QStringLiteral("effects")).toList();
    QCOMPARE(reportedEffects.size(), 1);
    QVERIFY(!reportedEffects.at(0).toMap().value(QStringLiteral("label")).toString().isEmpty());

    // Test addAdjustmentClipWithEffect
    state.addAdjustmentClipWithEffect(QStringLiteral("builtin.effects.gaussian_blur"), -1, 6.0, 3.0);
    // Reuses the existing adjustment track (starts at 6.0, no overlap with 0..5.0)
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    const drift::Clip &secondAdj = state.project()->tracks().at(0).clips.at(1);
    QCOMPARE(secondAdj.type, drift::ClipType::Adjustment);
    QCOMPARE(secondAdj.effects.size(), 1);
    QCOMPARE(secondAdj.timelineDuration, drift::secondsToUs(3.0));

    // Test project JSON serialization roundtrip for Adjustment tracks and clips
    const QJsonObject json = state.project()->toJson();
    QString error;
    drift::Project reloaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(reloaded.tracks().size(), 2);
    QCOMPARE(reloaded.tracks().at(0).type, drift::TrackType::Adjustment);
    QCOMPARE(reloaded.tracks().at(0).id, state.project()->tracks().at(0).id);
    QCOMPARE(reloaded.tracks().at(0).clips.size(), 2);
    QCOMPARE(reloaded.tracks().at(0).clips.at(0).type, drift::ClipType::Adjustment);
    QCOMPARE(reloaded.tracks().at(0).clips.at(0).effects.size(), 1);

    // Test Undo/Redo
    state.undo(); // undo second adjustment clip
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);

    // A standalone adjustment still emits its own canvas-snapshot item.
    FrameCompositor compositor;
    compositor.setProject(state.project());
    GpuScene scene;
    QVERIFY(compositor.buildSceneAt(drift::secondsToUs(2.0), {}, &scene));
    QVERIFY(scene.items.size() > 0);
    bool foundAdjustment = false;
    for (const GpuItem &item : scene.items) {
        if (item.isAdjustment) {
            foundAdjustment = true;
            QCOMPARE(item.layer.effects.size(), 1);
            QCOMPARE(item.layer.effects.at(0).catalogId, QStringLiteral("builtin.effects.gaussian_blur"));
        }
    }
    QVERIFY(foundAdjustment);

    // Test trimming adjustment layer length (right edge): extend from 3.0s to 10.0s
    state.trimClipRight(0, 1, 16.0); // starts at 6.0, end dragged to 16.0 => duration 10.0s
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineDuration, drift::secondsToUs(10.0));

    // Test trimming adjustment layer left edge: trim start from 6.0s to 8.0s => duration 8.0s
    state.trimClipLeft(0, 1, 8.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(8.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineDuration, drift::secondsToUs(8.0));

    // Test setClipDuration on adjustment layer
    state.setClipDuration(0, 1, 25.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineDuration, drift::secondsToUs(25.0));

    // Test splitting adjustment layer at 15.0s (offset 7.0s into clip)
    state.splitClipAt(0, 1, 15.0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 3);
    const drift::Clip &head = state.project()->tracks().at(0).clips.at(1);
    const drift::Clip &tail = state.project()->tracks().at(0).clips.at(2);
    QCOMPARE(head.type, drift::ClipType::Adjustment);
    QCOMPARE(tail.type, drift::ClipType::Adjustment);
    QCOMPARE(head.timelineStart, drift::secondsToUs(8.0));
    QCOMPARE(head.timelineDuration, drift::secondsToUs(7.0));
    QCOMPARE(tail.timelineStart, drift::secondsToUs(15.0));
    QCOMPARE(tail.timelineDuration, drift::secondsToUs(18.0));
    QCOMPARE(head.effects.size(), 1);
    QCOMPARE(tail.effects.size(), 1);
}

// Adding an effect to a media clip no longer writes it onto the clip: it creates a nested lane on
// that clip's track holding an adjustment pinned to it. The clip still reports the stack as its
// own, so the inspector and the MCP tools see no difference.
// The stack lives on an adjustment pinned by linkedClipId, and split only ever handled the linkId
// that pairs audio with video — so the tail of a split came back ungraded and the grade had to be
// rebuilt by hand. The existing split test above covers a *standalone* adjustment clip, which was
// never broken; this is the linked case.
// "The next clip" means the one starting nearest the cut. Eligibility accepts anything starting
// between this clip's own start and just past its end, so with overlap on a clip that covers almost
// all of it also qualifies — and picking the earliest of them bound the transition to that one.
void EditorStateTest::transitionPartnerIsTheNearestClipNotTheEarliest()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.project()->tracks().append(drift::Track{.type = drift::TrackType::Video});

    const auto addClip = [&](const QString &id, double start, double duration) {
        drift::Clip clip;
        clip.id = id;
        clip.type = drift::ClipType::Video;
        clip.timelineStart = drift::secondsToUs(start);
        clip.timelineDuration = drift::secondsToUs(duration);
        clip.srcIn = 0;
        clip.srcOut = clip.timelineDuration;
        state.project()->tracks()[0].clips.append(clip);
    };
    // A runs 0-10. B sits almost entirely on top of it, C abuts its end — C is the neighbour.
    addClip(QStringLiteral("a"), 0.0, 10.0);
    addClip(QStringLiteral("b"), 1.0, 10.0);
    addClip(QStringLiteral("c"), 9.5, 5.0);
    state.project()->ensureTrackIds();

    state.addTransition(0, 0, QStringLiteral("crossfade"), 1.0);

    QCOMPARE(state.project()->tracks().at(0).transitions.size(), 1);
    const drift::Transition &transition = state.project()->tracks().at(0).transitions.first();
    QCOMPARE(transition.fromClipId, QStringLiteral("a"));
    QCOMPARE(transition.toClipId, QStringLiteral("c"));
}

void EditorStateTest::splittingAGradedClipKeepsEffectsOnBothHalves()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();

    // Grade the 4-second clip and animate a parameter across it.
    state.selectClip(0, 1);
    state.addEffect(0, 1, QStringLiteral("adjust.contrast"));
    const QString headId = state.project()->tracks().at(0).clips.at(1).id;
    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    state.setClipKeyframe(0, 1, QStringLiteral("fx.0.contrast"), 3.0, 0.5);

    // Cut it in half: clip runs 2.0-6.0, so 4.0 is the midpoint.
    state.splitClipAt(0, 1, 4.0);

    const drift::Track &media = state.project()->tracks().at(0);
    QCOMPARE(media.clips.size(), 3);
    const drift::Clip &head = media.clips.at(1);
    const drift::Clip &tail = media.clips.at(2);
    QCOMPARE(head.id, headId);
    QVERIFY(tail.id != headId);

    // One adjustment per half, each pinned to its own clip and spanning it.
    const drift::Track &lane = state.project()->tracks().at(1);
    QCOMPARE(lane.clips.size(), 2);
    QHash<QString, drift::Clip> byLink;
    for (const drift::Clip &adjustment : lane.clips)
        byLink.insert(adjustment.linkedClipId, adjustment);
    QVERIFY2(byLink.contains(head.id), "head lost its adjustment");
    QVERIFY2(byLink.contains(tail.id), "tail came back with no adjustment");
    QCOMPARE(byLink.value(head.id).effects.size(), 1);
    QCOMPARE(byLink.value(tail.id).effects.size(), 1);
    QCOMPARE(byLink.value(tail.id).timelineStart, tail.timelineStart);
    QCOMPARE(byLink.value(tail.id).timelineDuration, tail.timelineDuration);

    // The keyframe sat 1s into the original clip, which is 1s into the head and therefore before
    // the tail starts: the head keeps it, and the tail starts at the value it had at the cut (0.5)
    // instead of jumping back to the effect's own value.
    const drift::Effect &headEffect = byLink.value(head.id).effects.at(0);
    const drift::Effect &tailEffect = byLink.value(tail.id).effects.at(0);
    QVERIFY(headEffect.paramKeyframes.contains(QStringLiteral("contrast")));
    QCOMPARE(headEffect.paramKeyframes.value(QStringLiteral("contrast")).keyframes().firstKey(),
             drift::secondsToUs(1.0));
    const auto tailKeys = tailEffect.paramKeyframes.value(QStringLiteral("contrast")).keyframes();
    QCOMPARE(tailKeys.size(), 1);
    QCOMPARE(tailKeys.firstKey(), drift::TimeUs(0));
    QCOMPARE(tailKeys.first().value, 0.5);

    // And the clips themselves still report the stack, which is what the inspector and MCP read.
    QCOMPARE(state.clipAt(0, 1).value(QStringLiteral("effects")).toList().size(), 1);
    QCOMPARE(state.clipAt(0, 2).value(QStringLiteral("effects")).toList().size(), 1);
}

// An effect template is not a one-way bake. Put on a video, the video goes into a composition
// named after the template with the template's layer right above it inside, so the pulses stay
// tied to the footage when the composition is cut or trimmed outside. Inside, the layer's effects
// remember the template: intensity and decay rebuild every pulse at once, cutting the layer
// re-lays each piece, re-applying replaces it, and removing it takes the layer away while the
// video's own effects stay. snap_transition syncs to the clip, so no beat analysis is needed.
// The After Effects twirl on a track: unfolded, the row grows one line per animated property,
// and the keys on those lines are added, moved, shaped and removed in place.
// A cutout template (subject over a treated background, clones…) builds several tracks. They go
// into one composition with the hidden source, so the stack is moved and cut as one block.
// A template that follows the music, on a clip with no sound (a silent video, a photo): the
// analysis finds no beats, and the template used to wait for them forever without a word. It now
// lands on a steady 120 BPM beat.
void EditorStateTest::beatTemplateOnSilentClipStillApplies()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-silent");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Silent");
    clip.path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(4.0);
    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(clip);
    state.project()->tracks().clear();
    state.project()->tracks().append(track);

    const EffectTemplateEntry *entry = effectTemplateForId(QStringLiteral("anime_punch"));
    QVERIFY(entry);
    QCOMPARE(entry->sync, QStringLiteral("onset"));
    // Through the card's + button, with nothing selected: it takes the clip under the playhead.
    QVERIFY(state.selectedClip() < 0);
    state.applyEffectTemplateToCurrentClip(entry->id);

    // The analysis runs in the background; the template lands when it reports back empty.
    QTRY_VERIFY_WITH_TIMEOUT(state.project()->tracks().at(0).clips.at(0).type
                                 == drift::ClipType::Composite,
                             15000);
    const QList<drift::Track> &inner =
        state.project()->sequenceTracks(state.project()->tracks().at(0).clips.at(0).sequenceId);
    const drift::Effect *tagged = nullptr;
    for (const drift::Track &t : inner) {
        for (const drift::Clip &c : t.clips) {
            for (const drift::Effect &e : c.effects) {
                if (e.templateTag.isValid())
                    tagged = &e;
            }
        }
    }
    QVERIFY(tagged);
    // Every half second across the four seconds.
    QCOMPARE(tagged->templateTag.points.size(), 8);
    QCOMPARE(tagged->templateTag.points.at(1), drift::secondsToUs(0.5));
    // Remembered (and saved), so Effects › Template can say why the beat is steady.
    QVERIFY(tagged->templateTag.steadyBeat);
    QVERIFY(drift::effectsFromJson(drift::effectsToJson({*tagged})).first().templateTag.steadyBeat);
    QCOMPARE(state.lastMessageSeverity(), QStringLiteral("warning"));
    // The catalog marks every template that follows the music, whatever its source.
    bool marked = false;
    for (const QVariant &v : state.effectTemplateCatalog()) {
        const QVariantMap item = v.toMap();
        if (item.value(QStringLiteral("id")).toString() == entry->id)
            marked = item.value(QStringLiteral("followsMusic")).toBool();
    }
    QVERIFY(marked);
}

void EditorStateTest::cutoutTemplateLandsInAComposition()
{
    for (const QString &templateId : {QStringLiteral("blur_behind"), QStringLiteral("ghost_walk")}) {
        AssetLibrary library;
        AppController state(&library);

        drift::Clip clip;
        clip.id = QStringLiteral("clip-cutout");
        clip.type = drift::ClipType::Video;
        clip.name = QStringLiteral("Shot");
        clip.path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
        clip.timelineStart = drift::secondsToUs(2.0);
        clip.timelineDuration = drift::secondsToUs(4.0);
        clip.srcIn = 0;
        clip.srcOut = drift::secondsToUs(4.0);
        drift::Track track{.type = drift::TrackType::Video};
        track.clips.append(clip);
        state.project()->tracks().clear();
        state.project()->tracks().append(track);

        const EffectTemplateEntry *entry = effectTemplateForId(templateId);
        QVERIFY2(entry, qPrintable(templateId));
        QVERIFY(entry->usesMultiTrack());
        state.applyEffectTemplateInternal(0, 0, *entry, QStringLiteral("/tmp/matte.mp4"), 0);

        // Outside: one composition where the clip was, named after the template.
        int composites = 0;
        const drift::Clip *outer = nullptr;
        for (const drift::Track &t : state.project()->tracks()) {
            for (const drift::Clip &c : t.clips) {
                QCOMPARE(c.type, drift::ClipType::Composite);
                outer = &c;
                ++composites;
            }
        }
        QCOMPARE(composites, 1);
        QVERIFY(outer->name.contains(entry->displayName));
        QCOMPARE(outer->timelineStart, clip.timelineStart);
        // Ghost walk slows one of its layers down, which makes that layer (and the composition
        // that holds it) longer than the clip.
        bool slowsALayer = false;
        for (const EffectTemplateTrack &t : entry->tracks)
            slowsALayer = slowsALayer || t.speedPulse.valid;
        if (slowsALayer)
            QVERIFY(outer->timelineDuration > clip.timelineDuration);
        else
            QCOMPARE(outer->timelineDuration, clip.timelineDuration);
        QCOMPARE(state.selectedTrack(), 0);

        // Inside: the hidden source, the subject and background, and the clones, each on its track.
        const QList<drift::Track> &inner = state.project()->sequenceTracks(outer->sequenceId);
        QVERIFY(!inner.isEmpty());
        int pictureClips = 0;
        bool sourceHidden = false;
        for (const drift::Track &t : inner) {
            for (const drift::Clip &c : t.clips) {
                if (c.type != drift::ClipType::Video)
                    continue;
                ++pictureClips;
                QCOMPARE(c.timelineStart, drift::TimeUs{0});
                if (c.id == clip.id)
                    sourceHidden = c.opacity.evaluateAt(0) < 0.05;
            }
        }
        QVERIFY(sourceHidden);
        QCOMPARE(pictureClips, 3 + entry->clones.count);

        state.undo();
        QCOMPARE(state.project()->tracks().size(), 1);
        QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
        QCOMPARE(state.project()->tracks().at(0).clips.at(0).id, clip.id);
    }
}

// After Effects' Project panel (0.26): a solid files a bin item in Media › Solids that its layers
// share, and a composition can be made from the bin, empty or holding the picked media.
void EditorStateTest::solidsAndCompositionsInMedia()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();

    state.addSolidClip(QStringLiteral("#ffcc3344"), QStringLiteral("Red solid"), 640, 360);
    state.addSolidClip(QStringLiteral("#ff2244cc"), QStringLiteral("Blue solid"), 0, 0);
    QList<const drift::MediaAsset *> solids;
    for (const drift::MediaAsset &asset : state.project()->assets()) {
        if (asset.kind == drift::MediaKind::Solid)
            solids.append(&asset);
    }
    QCOMPARE(solids.size(), 2);
    // Both in the one «Solids» folder at the root, made the first time.
    QVERIFY(!solids.first()->folderId.isEmpty());
    QCOMPARE(solids.first()->folderId, solids.last()->folderId);
    const drift::BinFolder *folder = state.project()->binFolder(solids.first()->folderId);
    QVERIFY(folder);
    QVERIFY(folder->parentId.isEmpty());
    QCOMPARE(state.project()->binFolders().size(), 1);
    const drift::MediaAsset *red = solids.first()->name == QLatin1String("Red solid") ? solids.first() : solids.last();
    QCOMPARE(red->width, 640);
    QCOMPARE(red->height, 360);
    QCOMPARE(QColor(red->solidColor), QColor(QStringLiteral("#ffcc3344")));
    // Ids, not pointers: the asset list grows below.
    const QString redId = red->id;
    const QString blueId = solids.first()->id == redId ? solids.last()->id : solids.first()->id;

    // The layer points at its bin item, and its settings carry over to the item.
    int track = -1;
    int clip = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        for (int c = 0; c < state.project()->tracks().at(t).clips.size(); ++c) {
            if (state.project()->tracks().at(t).clips.at(c).assetId == redId) {
                track = t;
                clip = c;
            }
        }
    }
    QVERIFY(track >= 0);
    state.setSolidSettings(track, clip, QStringLiteral("#ff00ff00"), QStringLiteral("Green solid"), 0, 0);
    QCOMPARE(state.project()->asset(redId)->name, QStringLiteral("Green solid"));
    QCOMPARE(QColor(state.project()->asset(redId)->solidColor), QColor(QStringLiteral("#ff00ff00")));

    // Saved and read back.
    const drift::Project copy = drift::Project::fromJson(state.project()->toJson());
    QCOMPARE(copy.asset(redId)->kind, drift::MediaKind::Solid);
    QCOMPARE(QColor(copy.asset(redId)->solidColor), QColor(QStringLiteral("#ff00ff00")));

    // From the bin, a solid lands as a solid layer of its colour and size.
    const int index = library.indexOfId(redId);
    QVERIFY(index >= 0);
    state.addClipFromAssetOnNewTrack(index, 0.0);
    int placed = 0;
    for (const drift::Track &t : state.project()->tracks()) {
        for (const drift::Clip &c : t.clips) {
            if (c.assetId == redId) {
                QVERIFY(c.isSolid);
                QCOMPARE(c.type, drift::ClipType::Shape);
                QCOMPARE(c.shapeStyle.primaryColor(), QColor(QStringLiteral("#ff00ff00")));
                ++placed;
            }
        }
    }
    QCOMPARE(placed, 2);

    // A new composition: in Media, opened.
    const QString compId = state.newComposition(QStringLiteral("Intro"));
    QVERIFY(!compId.isEmpty());
    QCOMPARE(state.project()->asset(compId)->kind, drift::MediaKind::Composite);
    QCOMPARE(state.project()->activeSequenceId(), state.project()->asset(compId)->sequenceId);
    state.openSequence(QString());

    // From the picked media: both solids inside, the first on top.
    const QString fromId = state.newCompositionFromAssets({redId, blueId});
    QVERIFY(!fromId.isEmpty());
    QCOMPARE(state.project()->activeSequenceId(), state.project()->asset(fromId)->sequenceId);
    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.first().assetId, redId);
    QCOMPARE(state.project()->tracks().at(1).clips.first().assetId, blueId);
}

// Copying (or cloning) keys and pasting them back onto themselves carries the animation on after
// them, one step on, instead of landing on top (0.26, Jorge: as After Effects users expect).
void EditorStateTest::pasteOntoItsOwnKeysCarriesOn()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Box"), 200, 200);
    int track = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (!state.project()->tracks().at(t).clips.isEmpty())
            track = t;
    }
    QVERIFY(track >= 0);
    const QString rot = QStringLiteral("rotation");
    state.setClipKeyframe(track, 0, rot, 0.0, 0.0);
    state.setClipKeyframe(track, 0, rot, 1.0, 90.0);
    const QVariantList picked{
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), rot}, {QStringLiteral("seconds"), 0.0}},
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), rot}, {QStringLiteral("seconds"), 1.0}}};
    QCOMPARE(state.copyKeyframes(track, picked), 2);
    state.setPlayheadSeconds(1.0); // on the copied keys themselves
    QVERIFY(state.pasteKeyframes(track, 0));
    const auto times = [&] {
        QList<double> out;
        for (const QVariant &v : state.clipKeyframes(track, 0, rot))
            out.append(v.toMap().value(QStringLiteral("seconds")).toDouble());
        return out;
    };
    QCOMPARE(times(), (QList<double>{0.0, 1.0, 2.0, 3.0}));
    QCOMPARE(state.propertyValueAt(track, 0, rot, 2.0, 0.0), 0.0);
    QCOMPARE(state.propertyValueAt(track, 0, rot, 3.0, 0.0), 90.0);
    // The playhead waits one step on, so the next paste continues the chain.
    QVERIFY(qAbs(state.playheadSeconds() - 4.0) < 1e-6);
    QVERIFY(state.pasteKeyframes(track, 0));
    QCOMPARE(times().size(), 6);

    // A falling ball with Bounce, cloned further on (0.30, Jorge: «it copies the keyframe, not the
    // animation»): it rests on the floor until a frame before the copies, so the first fall still bounces.
    const QString y = QStringLiteral("y");
    state.setClipKeyframe(track, 0, y, 0.0, 100.0);
    state.setClipKeyframe(track, 0, y, 1.0, 800.0);
    {
        drift::KeyframeTrack<double> &kt = state.project()->tracks()[track].clips[0].transformY;
        drift::TrackBehavior b = kt.behavior();
        b.settle = drift::TrackBehavior::Settle::Bounce;
        kt.setBehavior(b);
    }
    const double bounced = state.propertyValueAt(track, 0, y, 1.2, 0.0);
    QVERIFY(bounced < 799.0); // off the floor, hopping
    const QVariantList fall{
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), y}, {QStringLiteral("seconds"), 0.0}},
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), y}, {QStringLiteral("seconds"), 1.0}}};
    QVERIFY(state.copyKeyframes(track, fall) >= 2); // joined Position brings X along
    state.setPlayheadSeconds(3.0);
    QVERIFY(state.pasteKeyframes(track, 0));
    {
        const double after = state.propertyValueAt(track, 0, y, 1.2, 0.0);
        QVERIFY2(qAbs(after - bounced) < 1e-6,
                 qPrintable(QStringLiteral("bounce at 1.2 s: %1 before the paste, %2 after (joined %3)")
                                .arg(bounced).arg(after)
                                .arg(state.project()->tracks().at(track).clips.at(0).positionJoined)));
    }
    QCOMPARE(state.propertyValueAt(track, 0, y, 3.0, 0.0), 100.0);
    QVERIFY(state.propertyValueAt(track, 0, y, 4.2, 0.0) < 799.0); // and the copy bounces too
}

// After Effects' Ctrl+click on a straight key (0.30 tutorial): Auto Bezier, handles along the slope
// from the previous key to the next, so the value keeps moving through the key.
// The rhombus on the last key of X (0.30, Academy capture): taking it away keeps the value it had, as
// After Effects' stopwatch; it used to drop to 0 and the layer jumped to the left edge.
void EditorStateTest::removingTheLastTransformKeyKeepsTheValue()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Box"), 200, 200);
    int track = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (!state.project()->tracks().at(t).clips.isEmpty())
            track = t;
    }
    QVERIFY(track >= 0);
    state.setClipKeyframe(track, 0, QStringLiteral("x"), 1.0, 640.0);
    state.removeClipKeyframe(track, 0, QStringLiteral("x"), 1.0);
    QVERIFY(qAbs(state.propertyValueAt(track, 0, QStringLiteral("x"), 1.0, -1.0) - 640.0) < 1e-6);
    QVERIFY(!state.clipAnimatedProperties(track, 0).contains(QStringLiteral("x")));
}

// A size driven by an expression grows around the anchor (0.30, Academy capture: a circle scaled by a
// Slider grew from its top-left corner): its centre stays where it was.
void EditorStateTest::scaleMovedByAnExpressionGrowsAroundTheAnchor()
{
    // The app wires up the expression engine the tracks evaluate through.
    AssetLibrary library;
    AppController state(&library);
    drift::Clip clip;
    clip.timelineDuration = drift::secondsToUs(5.0);
    clip.transformW.setKeyframe(0, 200.0);
    clip.transformH.setKeyframe(0, 200.0);
    drift::TrackBehavior b;
    b.expression = QStringLiteral("value * 1.5");
    clip.transformW.setBehavior(b);
    clip.transformH.setBehavior(b);
    const double w = clip.transformW.evaluateAt(0);
    QVERIFY(qAbs(w - 300.0) < 1e-6);
    const QPointF shift = clip.anchorShift(0, w, w, 0.0);
    // The box moves up and left by half the growth, so the middle stays put.
    QVERIFY(qAbs(shift.x() + 50.0) < 1e-6);
    QVERIFY(qAbs(shift.y() + 50.0) < 1e-6);
    // Placed by the layer transform too, with no anchor keys of its own (0.30 Academy: the circle grew from
    // its top-left corner because the renderer only shifted clips that had anchor keys).
    clip.transformX.setKeyframe(0, 100.0);
    clip.transformY.setKeyframe(0, 100.0);
    QVERIFY(clip.anchorX.isEmpty() && clip.anchorY.isEmpty());
    drift::Project project;
    const QPointF middle = drift::clipWorldPose(project, clip, 0).map(QPointF(0.0, 0.0));
    QVERIFY2(qAbs(middle.x() - 200.0) < 1e-6 && qAbs(middle.y() - 200.0) < 1e-6,
             qPrintable(QStringLiteral("middle at %1, %2").arg(middle.x()).arg(middle.y())));
}

void EditorStateTest::autoBezierKeyRunsThroughWithoutStopping()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Box"), 200, 200);
    int track = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (!state.project()->tracks().at(t).clips.isEmpty())
            track = t;
    }
    QVERIFY(track >= 0);
    const QString rot = QStringLiteral("rotation");
    state.setClipKeyframe(track, 0, rot, 0.0, 0.0);
    state.setClipKeyframe(track, 0, rot, 1.0, 90.0);
    state.setClipKeyframe(track, 0, rot, 2.0, 180.0);
    const QVariantList middle{
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), rot}, {QStringLiteral("seconds"), 1.0}}};
    state.setKeyframesEasing(track, middle, QStringLiteral("auto"));
    const drift::KeyframeTrack<double> &kt = state.project()->tracks().at(track).clips.at(0).rotation;
    const drift::Keyframe<double> key = kt.keyframes().value(drift::secondsToUs(1.0));
    QVERIFY(key.outDx > 0.0);
    QVERIFY(key.inDx < 0.0);
    QVERIFY(!key.corner);
    // 90° a second on both sides: the handles follow that slope, so nothing slows at the key.
    QVERIFY(qAbs(key.outDy / key.outDx - 90.0 / 1e6) < 1e-9);
    QVERIFY(qAbs(key.inDy / key.inDx - 90.0 / 1e6) < 1e-9);
    QVERIFY(qAbs(state.propertyValueAt(track, 0, rot, 1.0, 0.0) - 90.0) < 1e-6);
    // Ctrl+click again: straight.
    state.setKeyframesEasing(track, middle, QStringLiteral("linear"));
    const drift::Keyframe<double> flat = state.project()->tracks().at(track).clips.at(0).rotation.keyframes().value(
        drift::secondsToUs(1.0));
    QCOMPARE(flat.outDx, 0.0);
    QCOMPARE(flat.inDx, 0.0);
}

// After Effects' Rove Across Time (0.30 tutorial, the billiard ball): the keys in the middle go where an even
// speed puts them, it stays on, and easing the last key spreads them again so the ball brakes over the whole run.
void EditorStateTest::rovingKeysSpreadAgainAfterAnEase()
{
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Ball"), 100, 100);
    int track = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (!state.project()->tracks().at(t).clips.isEmpty())
            track = t;
    }
    QVERIFY(track >= 0);
    // 100 px, then 900 px, then 100 px: the middle key sits far too early for an even speed.
    const QList<QPair<double, double>> keys{{0.0, 0.0}, {0.5, 100.0}, {1.0, 1000.0}, {3.0, 1100.0}};
    for (const auto &k : keys) {
        state.setClipKeyframe(track, 0, QStringLiteral("x"), k.first, k.second);
        state.setClipKeyframe(track, 0, QStringLiteral("y"), k.first, 300.0);
    }
    const auto innerTimes = [&] {
        QList<double> out;
        const QVariantList all = state.clipKeyframes(track, 0, QStringLiteral("x"));
        for (int i = 1; i + 1 < all.size(); ++i)
            out.append(all.at(i).toMap().value(QStringLiteral("seconds")).toDouble());
        return out;
    };
    state.setPositionRoving(track, 0, true);
    QVERIFY(state.positionRoving(track, 0));
    QList<double> even = innerTimes();
    QCOMPARE(even.size(), 2);
    // Even speed over 1100 px in 3 s: 100 px at 0.27 s, 1000 px at 2.73 s.
    QVERIFY(qAbs(even.at(0) - 3.0 * 100.0 / 1100.0) < 0.02);
    QVERIFY(qAbs(even.at(1) - 3.0 * 1000.0 / 1100.0) < 0.02);
    // Easing the arrival of the last key slows the whole run down: the keys in the middle come earlier.
    const QVariantList last{
        QVariantMap{{QStringLiteral("clip"), 0}, {QStringLiteral("prop"), QStringLiteral("x")}, {QStringLiteral("seconds"), 3.0}}};
    state.setKeyframesEasing(track, last, QStringLiteral("easeIn"));
    const QList<double> eased = innerTimes();
    QCOMPARE(eased.size(), 2);
    QVERIFY(eased.at(1) < even.at(1) - 0.05);
    // Saved and loaded with the project.
    const QJsonObject json = state.project()->toJson();
    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(loaded.tracks().at(track).clips.at(0).positionRoving);
    // Locked to time: it stays where it is.
    state.setPositionRoving(track, 0, false);
    QVERIFY(!state.positionRoving(track, 0));
    QCOMPARE(innerTimes(), eased);

    // Joined Position (0.30.2, as After Effects): the eased run is one smooth speed curve, with no kink at
    // the roving keys (each stretch is its exact piece of the run's curve, not a third of its time).
    // A straight path, as the billiard ball: a curved one is measured in eighths of its arc, which bends the
    // speed of one axis a little on its own and would hide what this checks.
    state.setPositionJoined(track, 0, true);
    state.setPositionPath(track, 0, QStringLiteral("linear"), {});
    state.setPositionRoving(track, 0, true);
    QVERIFY(state.positionJoined(track, 0));
    const QList<double> joined = innerTimes();
    QCOMPARE(joined.size(), 2);
    const drift::Clip &ball = state.project()->tracks().at(track).clips.at(0);
    for (const double seconds : joined) {
        const drift::TimeUs at = drift::secondsToUs(seconds) - ball.timelineStart;
        const drift::TimeUs h = 10000;
        const double before = (ball.transformX.evaluateAt(at) - ball.transformX.evaluateAt(at - h)) / 0.01;
        const double after = (ball.transformX.evaluateAt(at + h) - ball.transformX.evaluateAt(at)) / 0.01;
        QVERIFY2(qAbs(after - before) < 0.03 * qMax(qAbs(after), qAbs(before)) + 2.0,
                 qPrintable(QStringLiteral("%1 s: %2 vs %3 px/s").arg(seconds).arg(before).arg(after)));
    }
}

void EditorStateTest::trackKeyframeRowsUnfoldAndEdit()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-rows");
    clip.type = drift::ClipType::Video;
    clip.name = QStringLiteral("Shot");
    clip.path = QStringLiteral("/tmp/does-not-need-to-exist.mp4");
    clip.timelineStart = drift::secondsToUs(1.0);
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcIn = 0;
    clip.srcOut = drift::secondsToUs(4.0);
    drift::Track track{.type = drift::TrackType::Video};
    track.clips.append(clip);
    state.project()->tracks().clear();
    state.project()->tracks().append(track);

    const QVariantMap metrics{{QStringLiteral("video"), 60.0}, {QStringLiteral("lane"), 20.0},
                              {QStringLiteral("keyframeRow"), 18.0}};
    QVERIFY(!state.trackHasKeyframes(0));
    // A picture track always has its five lines (0.25: Anchor point, Position, Rotation, Scale and
    // Opacity, as After Effects), so a clip can get its first key there; with no animation they carry no key at all (no diamond for
    // a property's resting value).
    const auto rowOf = [&](const QString &group) {
        for (const QVariant &v : state.trackKeyframeRows(0)) {
            const QVariantMap r = v.toMap();
            if (r.value(QStringLiteral("group")).toString() == group && !r.value(QStringLiteral("axis")).toBool())
                return r;
        }
        return QVariantMap{};
    };
    const auto keysOf = [](const QVariantMap &r) {
        return r.value(QStringLiteral("clips")).toList().first().toMap().value(QStringLiteral("keys")).toList();
    };
    QCOMPARE(state.trackKeyframeRows(0).size(), 5);
    for (const char *group : {"anchor", "position", "rotation", "scale", "opacity"})
        QVERIFY2(keysOf(rowOf(QLatin1String(group))).isEmpty(), group);

    const QString opacity = QStringLiteral("opacity");
    state.setClipKeyframe(0, 0, opacity, 1.0, 1.0);
    state.setClipKeyframe(0, 0, opacity, 3.0, 0.0);
    state.setClipKeyframe(0, 0, opacity, 5.0, 1.0);
    QVERIFY(state.trackHasKeyframes(0));
    QCOMPARE(state.trackKeyframeRows(0).size(), 5);
    const QVariantMap row = rowOf(opacity);
    QCOMPARE(row.value(QStringLiteral("prop")).toString(), opacity);
    QVERIFY(!row.value(QStringLiteral("label")).toString().isEmpty());
    const QVariantMap entry = row.value(QStringLiteral("clips")).toList().first().toMap();
    QCOMPARE(entry.value(QStringLiteral("start")).toDouble(), 1.0);
    QCOMPARE(entry.value(QStringLiteral("duration")).toDouble(), 4.0);
    QCOMPARE(entry.value(QStringLiteral("keys")).toList().size(), 3);
    QVERIFY(keysOf(rowOf(QStringLiteral("position"))).isEmpty());

    // Position joins X and Y: keys at the same time are one diamond carrying both, and the line
    // opens into its two axes.
    state.setClipKeyframe(0, 0, QStringLiteral("x"), 2.0, 10.0);
    state.setClipKeyframe(0, 0, QStringLiteral("y"), 2.0, 20.0);
    state.setClipKeyframe(0, 0, QStringLiteral("x"), 4.0, 30.0);
    const QVariantList joined = keysOf(rowOf(QStringLiteral("position")));
    QCOMPARE(joined.size(), 2);
    QCOMPARE(joined.first().toMap().value(QStringLiteral("refs")).toList().size(), 2);
    // Keying X keys the position pair: each joined diamond carries every axis key at its time.
    for (const QVariant &k : joined) {
        const QVariantMap key = k.toMap();
        int axes = 0;
        for (const QString &axis : {QStringLiteral("x"), QStringLiteral("y")})
            for (const QVariant &a : state.clipKeyframes(0, 0, axis))
                axes += std::abs(a.toMap().value(QStringLiteral("seconds")).toDouble()
                                 - key.value(QStringLiteral("seconds")).toDouble()) < 1e-6;
        QCOMPARE(key.value(QStringLiteral("refs")).toList().size(), axes);
    }
    state.setKeyframeGroupExpanded(0, QStringLiteral("position"), true);
    QCOMPARE(state.trackKeyframeRows(0).size(), 7);
    state.setKeyframeGroupExpanded(0, QStringLiteral("position"), false);
    QCOMPARE(state.trackKeyframeRows(0).size(), 5);

    // The lines act on the selected clip, else the one under the playhead.
    state.clearSelection();
    state.setPlayheadSeconds(2.0);
    QCOMPARE(state.keyframeTargetClip(0), 0);
    state.setPlayheadSeconds(9.0);
    QCOMPARE(state.keyframeTargetClip(0), -1);

    // «Reset» on Position: X and Y lose their keys and go back; Opacity keeps its animation.
    state.resetClipProperties(0, 0, {QStringLiteral("x"), QStringLiteral("y")});
    QVERIFY(keysOf(rowOf(QStringLiteral("position"))).isEmpty());
    QCOMPARE(keysOf(rowOf(opacity)).size(), 3);
    state.undo();
    QCOMPARE(keysOf(rowOf(QStringLiteral("position"))).size(), 2);

    // Folded the row keeps its height; unfolded it grows by its five lines, saved with the project.
    const int folded = state.trackRowHeight(0, metrics);
    state.setTrackKeyframesExpanded(0, true);
    QCOMPARE(state.trackRowHeight(0, metrics), folded + 5 * 18);
    {
        QString error;
        const drift::Project reloaded = drift::Project::fromJson(state.project()->toJson(), &error);
        QVERIFY2(error.isEmpty(), qPrintable(error));
        QVERIFY(reloaded.tracks().at(0).keyframesExpanded);
    }

    auto keyAt = [&](double seconds) {
        for (const QVariant &k : state.clipKeyframes(0, 0, opacity)) {
            const QVariantMap key = k.toMap();
            if (std::abs(key.value(QStringLiteral("seconds")).toDouble() - seconds) < 1e-6)
                return key;
        }
        return QVariantMap{};
    };

    // Easy ease in flattens only the side coming into the key, ease out only the side leaving it.
    state.setKeyframeEasingAt(0, 0, opacity, 3.0, QStringLiteral("easeIn"));
    QVariantMap key = keyAt(3.0);
    QVERIFY(key.value(QStringLiteral("inDx")).toDouble() < 0.0);
    QCOMPARE(key.value(QStringLiteral("outDx")).toDouble(), 0.0);
    state.setKeyframeEasingAt(0, 0, opacity, 3.0, QStringLiteral("easeOut"));
    key = keyAt(3.0);
    QCOMPARE(key.value(QStringLiteral("inDx")).toDouble(), 0.0);
    QVERIFY(key.value(QStringLiteral("outDx")).toDouble() > 0.0);
    state.setKeyframeEasingAt(0, 0, opacity, 3.0, QStringLiteral("hold"));
    QVERIFY(keyAt(3.0).value(QStringLiteral("hold")).toBool());
    state.setKeyframeEasingAt(0, 0, opacity, 3.0, QStringLiteral("ease"));
    key = keyAt(3.0);
    QVERIFY(key.value(QStringLiteral("inDx")).toDouble() < 0.0);
    QVERIFY(key.value(QStringLiteral("outDx")).toDouble() > 0.0);

    // Moving a key keeps its shape.
    state.beginPreviewDrag(QStringLiteral("Move keyframe"));
    state.previewMoveClipKeyframe(0, 0, opacity, 3.0, 2.5, 0.0);
    state.commitPreviewDrag();
    QVERIFY(keyAt(3.0).isEmpty());
    key = keyAt(2.5);
    QVERIFY(!key.isEmpty());
    QVERIFY(key.value(QStringLiteral("outDx")).toDouble() > 0.0);
    state.undo();
    QVERIFY(!keyAt(3.0).isEmpty());

    // Adding a key on the line holds the value the property already has there.
    const double before = state.propertyValueAt(0, 0, opacity, 4.0, -1.0);
    state.addClipKeyframeAt(0, 0, opacity, 4.0);
    QCOMPARE(state.clipKeyframes(0, 0, opacity).size(), 4);
    QVERIFY(std::abs(keyAt(4.0).value(QStringLiteral("value")).toDouble() - before) < 1e-6);

    state.removeClipKeyframe(0, 0, opacity, 4.0);
    QCOMPARE(state.clipKeyframes(0, 0, opacity).size(), 3);
}

void EditorStateTest::effectTemplateStaysEditable()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const drift::Clip video = state.project()->tracks().at(0).clips.at(0);

    const EffectTemplateEntry *entry = effectTemplateForId(QStringLiteral("snap_transition"));
    QVERIFY2(entry, "snap_transition should be among the bundled templates");
    QCOMPARE(entry->sync, QStringLiteral("clip"));
    QVERIFY(!entry->speedPulse.valid);
    const EffectTemplatePulse pulse = entry->layers.at(0).pulse;
    QVERIFY(pulse.valid);

    state.applyEffectTemplate(0, 0, QStringLiteral("snap_transition"));

    // Outside: one composition where the video was, selected; the other video untouched.
    const drift::Clip composite = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    QCOMPARE(composite.type, drift::ClipType::Composite);
    QCOMPARE(composite.timelineStart, video.timelineStart);
    QCOMPARE(composite.timelineDuration, video.timelineDuration);
    QVERIFY(!composite.sequenceId.isEmpty());
    bool otherStays = false;
    for (const drift::Track &t : state.project()->tracks())
        for (const drift::Clip &c : t.clips)
            otherStays = otherStays || c.id == QStringLiteral("clip-1");
    QVERIFY(otherStays);
    // One undo step brings the plain video back.
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).id, video.id);
    state.redo();

    // Inside: the template layer on top, the video (with its contrast) below.
    state.openSequence(composite.sequenceId);
    QCOMPARE(state.project()->activeSequenceId(), composite.sequenceId);
    const drift::Clip layer = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(layer.type, drift::ClipType::Adjustment);
    QVERIFY(layer.linkedClipId.isEmpty());
    QCOMPARE(layer.timelineStart, drift::TimeUs(0));
    QCOMPARE(layer.timelineDuration, video.timelineDuration);
    QList<drift::Effect> fx = layer.effects;
    QCOMPARE(fx.size(), entry->layers.size());
    const QString instance = fx.at(0).templateTag.instance;
    QVERIFY(!instance.isEmpty());
    for (int i = 0; i < fx.size(); ++i) {
        QCOMPARE(fx.at(i).templateTag.templateId, QStringLiteral("snap_transition"));
        QCOMPARE(fx.at(i).templateTag.instance, instance);
        QCOMPARE(fx.at(i).templateTag.layer, i);
    }
    QCOMPARE(fx.at(0).valueAt(pulse.param, 0).toDouble(), pulse.peak);
    bool videoInside = false;
    for (const drift::Track &t : state.project()->tracks())
        for (const drift::Clip &c : t.clips)
            if (c.id == video.id) {
                videoInside = true;
                QCOMPARE(videoEffectsOf(*state.project(), c).size(), 1);
            }
    QVERIFY(videoInside);

    QVariantMap info = state.effectTemplateInfo(0, 0);
    QCOMPARE(info.value(QStringLiteral("templateId")).toString(), QStringLiteral("snap_transition"));
    QCOMPARE(info.value(QStringLiteral("intensity")).toDouble(), 1.0);
    QCOMPARE(info.value(QStringLiteral("sync")).toString(), QStringLiteral("clip"));

    // Half intensity: every pulse rebuilt at half height, in one undo step.
    state.setEffectTemplateShape(0, 0, 0.5, 1.0);
    fx = state.project()->tracks().at(0).clips.at(0).effects;
    const double halfPeak = pulse.rest + (pulse.peak - pulse.rest) * 0.5;
    QCOMPARE(fx.at(0).valueAt(pulse.param, 0).toDouble(), halfPeak);
    QCOMPARE(state.effectTemplateInfo(0, 0).value(QStringLiteral("intensity")).toDouble(), 0.5);
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).effects.at(0).valueAt(pulse.param, 0).toDouble(),
             pulse.peak);
    state.redo();

    // Cutting the layer re-lays each piece's pulses over its own span.
    {
        const drift::Clip whole = state.project()->tracks().at(0).clips.at(0);
        state.splitClipAt(0, 0, drift::usToSeconds(whole.timelineStart + whole.timelineDuration / 2));
        QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
        for (const drift::Clip &piece : state.project()->tracks().at(0).clips) {
            const drift::Effect &e = piece.effects.at(0);
            QCOMPARE(e.templateTag.spanStart, piece.timelineStart);
            QCOMPARE(e.templateTag.spanDuration, piece.timelineDuration);
            QCOMPARE(e.valueAt(pulse.param, 0).toDouble(), halfPeak);
            QCOMPARE(e.valueAt(pulse.param, piece.timelineDuration).toDouble(), pulse.rest);
        }
        state.undo();
        QCOMPARE(state.project()->tracks().at(0).clips.size(), 1);
    }

    // The tag survives saving and loading.
    QString error;
    state.openSequence(QString());
    const drift::Project reloaded = drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    QVERIFY(reloaded.hasSequence(composite.sequenceId));
    state.openSequence(composite.sequenceId);

    // Applying it again on the layer replaces it instead of stacking a second set of pulses.
    state.selectClip(0, 0);
    const int innerTracks = state.project()->tracks().size();
    state.applyEffectTemplate(0, 0, QStringLiteral("snap_transition"));
    QCOMPARE(state.project()->tracks().size(), innerTracks);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).effects.size(), entry->layers.size());

    // Copies are plain effects: a pasted stack must not claim the template's pulses.
    state.copyEffectToClipboard(0, 0, 0);
    QVERIFY(!drift::effectStackFromJson(QJsonDocument::fromJson(
                 QGuiApplication::clipboard()->text().toUtf8()).object())
                 .effects.value(0).templateTag.isValid());

    // Remove: the layer and its track go; the video and its contrast stay inside.
    state.removeEffectTemplate(0, 0);
    QCOMPARE(state.project()->tracks().size(), innerTracks - 1);
    bool contrastStays = false;
    for (const drift::Track &t : state.project()->tracks())
        for (const drift::Clip &c : t.clips)
            if (c.id == video.id) {
                const QList<drift::Effect> left = videoEffectsOf(*state.project(), c);
                contrastStays = left.size() == 1 && left.at(0).catalogId == QStringLiteral("adjust.contrast");
            }
    QVERIFY(contrastStays);
}

// Auto keyframes with the playhead off the clip (0.34): it moves, it does not start an animation.
void EditorStateTest::autoKeyframesNeedThePlayheadOnTheClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const bool wasOn = state.autoKeyEnabled();
    const auto restore = qScopeGuard([&] { state.setAutoKeyEnabled(wasOn); });
    state.setAutoKeyEnabled(true);
    const auto clip = [&]() -> const drift::Clip & { return state.project()->tracks().at(0).clips.at(0); };
    state.setPlayheadSeconds(drift::usToSeconds(clip().timelineEnd()) + 0.2);
    state.project()->tracks()[0].clips[0].transformX.setKeyframe(0, 10.0); // where it was placed
    state.previewSetClipPosition(0, 0, 300.0, 40.0);
    state.commitPreviewDrag();
    QCOMPARE(clip().transformX.keyframes().size(), 1);
    QCOMPARE(clip().transformX.evaluateAt(0), 300.0);
    QCOMPARE(clip().transformX.evaluateAt(clip().timelineDuration), 300.0);
}

// "Remove template" on the composition a template made puts the original clip back where it was,
// with its own effects and without the template's layer, and the composition leaves Media.
// A composition from 0.11.0, without the template record, is recognised by what is inside.
void EditorStateTest::removingATemplatePutsTheClipBack()
{
    for (const bool legacy : {false, true}) {
        AssetLibrary library;
        AppController state(&library);
        appendTwoVideoClips(*state.project());
        state.project()->ensureTrackIds();
        state.selectClip(0, 0);
        state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
        const drift::Clip video = state.project()->tracks().at(0).clips.at(0);
        const int tracksBefore = state.project()->tracks().size();

        state.applyEffectTemplate(0, 0, QStringLiteral("snap_transition"));
        const int t = state.selectedTrack();
        const int c = state.selectedClip();
        const drift::Clip composite = state.project()->tracks().at(t).clips.at(c);
        QCOMPARE(composite.type, drift::ClipType::Composite);
        drift::MediaAsset *asset = state.project()->asset(composite.assetId);
        QVERIFY(asset);
        QCOMPARE(asset->generator.value(QStringLiteral("kind")).toString(), QStringLiteral("template"));
        QCOMPARE(asset->generator.value(QStringLiteral("added")).toArray().size(), 1);
        if (legacy)
            asset->generator = {};

        const QVariantMap info = state.templateCompositeInfo(t, c);
        QCOMPARE(info.value(QStringLiteral("assetId")).toString(), composite.assetId);
        QVERIFY(!info.value(QStringLiteral("inside")).toBool());
        QVERIFY(!info.value(QStringLiteral("name")).toString().isEmpty());
        // Inside, the open tab says which composition it is.
        state.openSequence(composite.sequenceId);
        QCOMPARE(state.templateCompositeInfo(0, 0).value(QStringLiteral("assetId")).toString(),
                 composite.assetId);
        QVERIFY(state.templateCompositeInfo(0, 0).value(QStringLiteral("inside")).toBool());

        // Removed from inside: back on the main timeline, the video where it was.
        QVERIFY(state.removeTemplateComposite(composite.assetId));
        QVERIFY(state.project()->activeSequenceId().isEmpty());
        QVERIFY(!state.project()->asset(composite.assetId));
        QVERIFY(!state.project()->hasSequence(composite.sequenceId));
        int found = 0;
        bool templateLayerLeft = false;
        for (const drift::Track &track : state.project()->tracks()) {
            for (const drift::Clip &clip : track.clips) {
                QVERIFY(clip.type != drift::ClipType::Composite);
                for (const drift::Effect &e : clip.effects)
                    templateLayerLeft = templateLayerLeft || e.templateTag.isValid();
                if (clip.type == drift::ClipType::Video && clip.assetId == video.assetId
                    && clip.timelineStart == video.timelineStart) {
                    ++found;
                    QCOMPARE(clip.timelineDuration, video.timelineDuration);
                    const QList<drift::Effect> left = videoEffectsOf(*state.project(), clip);
                    QCOMPARE(left.size(), 1);
                    QCOMPARE(left.at(0).catalogId, QStringLiteral("adjust.contrast"));
                }
            }
        }
        QCOMPARE(found, 1);
        QVERIFY(!templateLayerLeft);
        QCOMPARE(state.project()->tracks().size(), tracksBefore);

        // One undo step brings the composition back.
        state.undo();
        QVERIFY(state.project()->asset(composite.assetId));
        bool compositeBack = false;
        for (const drift::Track &track : state.project()->tracks())
            for (const drift::Clip &clip : track.clips)
                compositeBack = compositeBack || clip.id == composite.id;
        QVERIFY(compositeBack);
    }
}

void EditorStateTest::clipEffectsLiveOnALinkedAdjustmentLane()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));

    // A lane appeared, stored below its parent so the parent's index did not move.
    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(0).id, videoTrackId);
    const drift::Track &lane = state.project()->tracks().at(1);
    QVERIFY(lane.isAdjustmentLane());
    QCOMPARE(lane.adjustmentScope, drift::AdjustmentScope::ParentTrack);
    QCOMPARE(lane.parentTrackId, videoTrackId);
    QCOMPARE(drift::adjustmentLaneParentIndex(*state.project(), 1), 0);

    // Nothing is left on the clip itself.
    const drift::Clip &clip = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(clip.effects.isEmpty());

    // The adjustment is pinned to the clip: same span, and it says which clip it follows.
    QCOMPARE(lane.clips.size(), 1);
    const drift::Clip &adjustment = lane.clips.at(0);
    QCOMPARE(adjustment.linkedClipId, clip.id);
    QCOMPARE(adjustment.adjustmentKind, drift::AdjustmentKind::VideoEffects);
    QCOMPARE(adjustment.timelineStart, clip.timelineStart);
    QCOMPARE(adjustment.timelineDuration, clip.timelineDuration);

    // The clip still reports the stack as its own.
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("effects")).toList().size(), 1);
    QCOMPARE(state.selectedClipEffects().size(), 1);

    // A second effect reuses the lane rather than stacking up rows.
    state.addEffect(0, 0, QStringLiteral("adjust.brightness"));
    QCOMPARE(state.project()->tracks().size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("effects")).toList().size(), 2);

    // A lane contributes to its parent's clips inside their own layer pass, so it emits no item
    // of its own — unlike a standalone adjustment track.
    //
    // A text clip, because the clips appendTwoVideoClips() makes have no media behind them:
    // buildGpuLayer drops a layer with no pixels, so there would be nothing to inspect.
    AppController scened(&library);
    scened.addTextClip(QStringLiteral("Lane"), 0.0);
    const int textTrack = scened.selectedTrack();
    const int textClip = scened.selectedClip();
    scened.addEffect(textTrack, textClip, QStringLiteral("adjust.contrast"));
    scened.addEffect(textTrack, textClip, QStringLiteral("adjust.brightness"));

#ifndef DRIFT_WITH_SKIA
    QSKIP("text clips in compositor need DRIFT_WITH_SKIA");
#else
    FrameCompositor compositor;
    compositor.setProject(scened.project());
    GpuScene scene;
    QVERIFY(compositor.buildSceneAt(drift::secondsToUs(1.0), {}, &scene));
    int adjustmentItems = 0;
    int layersCarryingTheStack = 0;
    for (const GpuItem &item : scene.items) {
        if (item.isAdjustment)
            ++adjustmentItems;
        else if (item.layer.effects.size() == 2)
            ++layersCarryingTheStack;
    }
    QCOMPARE(adjustmentItems, 0);
    QCOMPARE(layersCarryingTheStack, 1);
#endif
}

// The pin is enforced centrally, so every path that moves or trims a clip keeps it true without
// knowing adjustments exist.
void EditorStateTest::linkedAdjustmentFollowsItsClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));

    const auto adjustmentSpan = [&state]() {
        const drift::Clip &a = state.project()->tracks().at(1).clips.at(0);
        return QPair<drift::TimeUs, drift::TimeUs>{a.timelineStart, a.timelineDuration};
    };

    // Trimming the clip drags the adjustment with it.
    state.trimClipRight(0, 0, 1.5);
    const drift::Clip &trimmed = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(adjustmentSpan().first, trimmed.timelineStart);
    QCOMPARE(adjustmentSpan().second, trimmed.timelineDuration);

    // Unlinking leaves it where it is but stops it following.
    state.unlinkAdjustment(1, 0);
    QVERIFY(state.project()->tracks().at(1).clips.at(0).linkedClipId.isEmpty());
    const QPair<drift::TimeUs, drift::TimeUs> frozen = adjustmentSpan();
    state.trimClipRight(0, 0, 1.9);
    QCOMPARE(adjustmentSpan(), frozen);

    // Once unlinked the stack is no longer reported as the clip's own — it is an independent
    // adjustment the user edits by selecting it.
    QCOMPARE(state.clipAt(0, 0).value(QStringLiteral("effects")).toList().size(), 0);
}

// Retouch > Hair: the colour is an effects adjustment of its own, pinned to the clip and masked by
// the hair matte. Picking another colour only changes its shade; the clip's other effects never
// land on it (they would then show on the hair only); removing it takes the row away.
void EditorStateTest::hairColorPinsItsOwnMaskedAdjustment()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    const drift::Clip source = state.project()->tracks().at(0).clips.at(0);
    const int tracksBefore = state.project()->tracks().size();

    state.body()->finalizeHair(source.id, QStringLiteral("/tmp/mattes/hair.mp4"), drift::secondsToUs(0.5),
                               QStringLiteral("#3c6fd2"));
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);

    const QVariantMap hair = state.body()->hairColor(0, 0);
    QCOMPARE(hair.value(QStringLiteral("shade")).toString(), QStringLiteral("#3c6fd2"));
    const int laneIndex = hair.value(QStringLiteral("trackIndex")).toInt();
    const drift::Clip adjustment =
        state.project()->tracks().at(laneIndex).clips.at(hair.value(QStringLiteral("clipIndex")).toInt());
    QVERIFY(state.project()->tracks().at(laneIndex).isAdjustmentLane());
    QCOMPARE(adjustment.adjustmentKind, drift::AdjustmentKind::VideoEffects);
    QCOMPARE(adjustment.linkedClipId, source.id);
    QCOMPARE(adjustment.mask.shape, drift::MaskShape::Media);
    QCOMPARE(adjustment.mask.mediaPath, QStringLiteral("/tmp/mattes/hair.mp4"));
    QCOMPARE(adjustment.mask.mediaSrcOffsetUs, drift::secondsToUs(0.5));
    QCOMPARE(adjustment.mask.w, 1.0);
    QCOMPARE(adjustment.effects.size(), 1);
    QCOMPARE(adjustment.effects.at(0).catalogId, QStringLiteral("hair.color"));
    // The clip itself is left alone and stays selected for the next swatch.
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).path, source.path);
    QCOMPARE(state.selectedTrack(), 0);
    QCOMPARE(state.selectedClip(), 0);

    // Another colour: same row, new shade, no second scan.
    state.body()->colorHair(0, 0, QStringLiteral("#E27AA8"));
    QVERIFY(!state.body()->running());
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);
    QCOMPARE(state.body()->hairColor(0, 0).value(QStringLiteral("shade")).toString(), QStringLiteral("#e27aa8"));

    // An ordinary effect gets a host of its own instead of joining the masked one.
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const drift::ClipRef host = state.effectHostRef(0, 0, drift::AdjustmentKind::VideoEffects, false);
    QVERIFY(host.trackIndex >= 0);
    const drift::Clip &plain = state.project()->tracks().at(host.trackIndex).clips.at(host.clipIndex);
    QVERIFY(plain.id != adjustment.id);
    QCOMPARE(plain.mask.shape, drift::MaskShape::None);
    // Retouch comes back to the clip after the add moved the selection to the new host.
    QVERIFY(state.selectClipById(source.id));
    QCOMPARE(state.selectedTrack(), 0);
    QCOMPARE(state.selectedClip(), 0);
    QVERIFY(!state.selectClipById(QStringLiteral("no-such-clip")));

    // A Retouch tile: the look lands on the clip's stack with its values, the clip stays selected,
    // and a second tile reuses the same effect rather than stacking another.
    state.applyRetouchLook(0, 0, QStringLiteral("body.reshape"), {{QStringLiteral("slim"), 0.8}});
    QCOMPARE(state.selectedTrack(), 0);
    QCOMPARE(state.selectedClip(), 0);
    const auto bodyLooks = [&state]() {
        int count = 0;
        for (const QVariant &e : state.selectedClipEffects()) {
            if (e.toMap().value(QStringLiteral("catalogId")).toString() == QStringLiteral("body.reshape"))
                ++count;
        }
        return count;
    };
    QCOMPARE(bodyLooks(), 1);
    state.applyRetouchLook(0, 0, QStringLiteral("body.reshape"), {{QStringLiteral("waist"), 0.8}});
    QCOMPARE(bodyLooks(), 1);
    const drift::Clip *bodyHost = state.effectHostClip(0, 0, drift::AdjustmentKind::VideoEffects);
    QVERIFY(bodyHost);
    bool found = false;
    for (const drift::Effect &e : bodyHost->effects) {
        if (e.catalogId == QStringLiteral("body.reshape")) {
            QCOMPARE(e.parameters.value(QStringLiteral("slim")).toDouble(), 0.8);
            QCOMPARE(e.parameters.value(QStringLiteral("waist")).toDouble(), 0.8);
            found = true;
        }
    }
    QVERIFY(found);
    QCOMPARE(state.body()->hairColor(0, 0).value(QStringLiteral("shade")).toString(), QStringLiteral("#e27aa8"));

    state.body()->removeHairColor(0, 0);
    QVERIFY(state.body()->hairColor(0, 0).isEmpty());
    state.undo();
    QCOMPARE(state.body()->hairColor(0, 0).value(QStringLiteral("shade")).toString(), QStringLiteral("#e27aa8"));
}

// The body pose rides on the clip like the face track: saved with the project, dropped when the
// clip's media is swapped for another.
void EditorStateTest::poseTrackTravelsWithTheClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    drift::Clip &clip = state.project()->tracks()[0].clips[0];
    clip.poseTrackPath = QStringLiteral("/tmp/posetracks/pose-1.json");
    clip.poseTrackSrcOffsetUs = drift::secondsToUs(1.25);

    QString error;
    const drift::Project back = drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY2(error.isEmpty(), qPrintable(error));
    const drift::Clip &read = back.tracks().at(0).clips.at(0);
    QCOMPARE(read.poseTrackPath, QStringLiteral("/tmp/posetracks/pose-1.json"));
    QCOMPARE(read.poseTrackSrcOffsetUs, drift::secondsToUs(1.25));
}

// The cutout feature: running segmentation adds one mask layer inside the clip's own track and
// leaves the clip and the track list otherwise alone. It used to prepend two derived video
// tracks, leaving the timeline holding three copies of one shot.
void EditorStateTest::cutoutLandsAsAMaskLayerOnTheClipsOwnLane()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    const int tracksBefore = state.project()->tracks().size();
    const drift::Clip source = state.project()->tracks().at(0).clips.at(0);

    state.segmentation()->finalizeSegmentation(source.id, QStringLiteral("/tmp/mattes/subject.mkv"),
                               QStringLiteral("/tmp/mattes/subject.fgr.mkv"),
                               drift::secondsToUs(0.5), QStringLiteral("adjustment"));

    // Exactly one track added — the lane — and the original clip is byte-for-byte untouched.
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 1);
    const drift::Clip &after = state.project()->tracks().at(0).clips.at(0);
    QCOMPARE(after.id, source.id);
    QCOMPARE(after.timelineStart, source.timelineStart);
    QCOMPARE(after.timelineDuration, source.timelineDuration);
    QCOMPARE(after.path, source.path);

    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);
    const drift::Track &lane = state.project()->tracks().at(pinned.constFirst().trackIndex);
    QVERIFY2(lane.isAdjustmentLane(), "a cutout must not become a canvas-wide adjustment track");

    const drift::Clip &adjustment = lane.clips.at(pinned.constFirst().clipIndex);
    QCOMPARE(adjustment.adjustmentKind, drift::AdjustmentKind::Mask);
    QCOMPARE(adjustment.linkedClipId, source.id);
    QCOMPARE(adjustment.mask.shape, drift::MaskShape::Media);
    QCOMPARE(adjustment.mask.mediaPath, QStringLiteral("/tmp/mattes/subject.mkv"));
    QCOMPARE(adjustment.mask.mediaFgrPath, QStringLiteral("/tmp/mattes/subject.fgr.mkv"));
    QCOMPARE(adjustment.mask.mediaSrcOffsetUs, drift::secondsToUs(0.5));
    // Full-frame, or the matte would be scaled to the parametric default and crop the subject.
    QCOMPARE(adjustment.mask.w, 1.0);
    QCOMPARE(adjustment.mask.h, 1.0);

    // Pinned, so it tracks the clip through a trim like any other linked adjustment.
    state.trimClipRight(0, 0, 1.5);
    const QList<drift::ClipRef> stillPinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(stillPinned.size(), 1);
    const drift::Clip &trimmedClip = state.project()->tracks().at(0).clips.at(0);
    const drift::Clip &trimmedMask = state.project()
                                         ->tracks()
                                         .at(stillPinned.constFirst().trackIndex)
                                         .clips.at(stillPinned.constFirst().clipIndex);
    QCOMPARE(trimmedMask.timelineStart, trimmedClip.timelineStart);
    QCOMPARE(trimmedMask.timelineDuration, trimmedClip.timelineDuration);
}

// Added up, what the first people cutout got wrong stayed in sight; a click-picked subject still stacks.
void EditorStateTest::peopleCutoutDoneAgainReplacesItself()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    const QString id = state.project()->tracks().at(0).clips.at(0).id;
    const auto cut = [&](const QString &matte, const QString &foreground) {
        state.segmentation()->finalizeSegmentation(id, matte, foreground, 0, QStringLiteral("adjustment"));
    };
    cut(QStringLiteral("/tmp/mattes/picked.mkv"), {});
    cut(QStringLiteral("/tmp/mattes/first.mkv"), QStringLiteral("/tmp/mattes/first.fgr.mkv"));
    cut(QStringLiteral("/tmp/mattes/second.mkv"), QStringLiteral("/tmp/mattes/second.fgr.mkv"));

    QStringList mattes;
    for (const drift::ClipRef &ref : drift::linkedMaskAdjustments(*state.project(), 0, 0))
        mattes.append(state.project()->tracks().at(ref.trackIndex).clips.at(ref.clipIndex).mask.mediaPath);
    mattes.sort();
    QCOMPARE(mattes, QStringList({QStringLiteral("/tmp/mattes/picked.mkv"),
                                  QStringLiteral("/tmp/mattes/second.mkv")}));
}

// The inspector edits a mask by copying the map clipAt() reports, changing one key and handing it
// back. Anything the map drops is silently reset — which is how toggling Invert on a cutout used
// to erase its media path and leave a mask pointing at nothing.
void EditorStateTest::maskRoundTripsThroughTheInspectorMap()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    const drift::Clip source = state.project()->tracks().at(0).clips.at(0);
    state.segmentation()->finalizeSegmentation(source.id, QStringLiteral("/tmp/mattes/subject.mkv"),
                               QStringLiteral("/tmp/mattes/subject.fgr.mkv"),
                               drift::secondsToUs(0.5), QStringLiteral("adjustment"));

    // The media clip reports the mask pinned to it, the way the Masks tab reads it.
    QVariantMap mask = state.clipAt(0, 0).value(QStringLiteral("mask")).toMap();
    QCOMPARE(mask.value(QStringLiteral("shape")).toString(), QStringLiteral("media"));
    QCOMPARE(mask.value(QStringLiteral("mediaPath")).toString(),
             QStringLiteral("/tmp/mattes/subject.mkv"));
    QCOMPARE(mask.value(QStringLiteral("invert")).toBool(), false);

    // Exactly what MasksInspector's Invert switch does.
    mask.insert(QStringLiteral("invert"), true);
    state.setClipMask(0, 0, mask);

    const QVariantMap after = state.clipAt(0, 0).value(QStringLiteral("mask")).toMap();
    QCOMPARE(after.value(QStringLiteral("invert")).toBool(), true);
    QVERIFY2(after.value(QStringLiteral("mediaPath")).toString()
                     == QStringLiteral("/tmp/mattes/subject.mkv"),
             "toggling invert must not discard the cutout's media");
    QCOMPARE(after.value(QStringLiteral("mediaFgrPath")).toString(),
             QStringLiteral("/tmp/mattes/subject.fgr.mkv"));
    QCOMPARE(drift::TimeUs(after.value(QStringLiteral("mediaSrcOffsetUs")).toLongLong()),
             drift::secondsToUs(0.5));

    // And it wrote through to the adjustment rather than onto the media clip.
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).mask.shape, drift::MaskShape::None);
    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);
    QVERIFY(state.project()
                ->tracks()
                .at(pinned.constFirst().trackIndex)
                .clips.at(pinned.constFirst().clipIndex)
                .mask.invert);

    // Removing it takes the adjustment away rather than leaving an inert row behind.
    QVariantMap cleared = after;
    cleared.insert(QStringLiteral("shape"), QStringLiteral("none"));
    state.setClipMask(0, 0, cleared);
    QVERIFY(drift::linkedMaskAdjustments(*state.project(), 0, 0).isEmpty());
}

// Mask scalars animate through the same generic keyframe API as everything else, addressed as
// "mask.<key>". The user has the media clip selected, but the mask lives on the adjustment pinned
// to it — redirectToKeyframeHost is what makes the plain (track, clip) pair reach it.
void EditorStateTest::maskScalarsKeyframeThroughTheGenericApi()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    drift::Mask ellipse;
    ellipse.shape = drift::MaskShape::Ellipse;
    ellipse.x = 0.5;
    drift::setLinkedMask(*state.project(), 0, 0, ellipse);

    // Addressed against the media clip, not the adjustment.
    state.setClipKeyframe(0, 0, QStringLiteral("mask.x"), 0.0, 0.2);
    state.setClipKeyframe(0, 0, QStringLiteral("mask.x"), 2.0, 0.8);

    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);
    const drift::Clip &adjustment =
        state.project()->tracks().at(pinned.constFirst().trackIndex).clips.at(
            pinned.constFirst().clipIndex);

    // The keys landed on the adjustment's mask, not on the media clip.
    QVERIFY(state.project()->tracks().at(0).clips.at(0).mask.keyframes.isEmpty());
    QVERIFY(adjustment.mask.isAnimated());
    QCOMPARE(adjustment.mask.keyframes.value(QStringLiteral("x")).keyframes().size(), 2);

    // And they evaluate: halfway between the two keys is halfway between the two values.
    const drift::Mask midway = adjustment.mask.resolvedAt(drift::secondsToUs(1.0));
    QVERIFY(qAbs(midway.x - 0.5) < 1e-6);
    QCOMPARE(adjustment.mask.resolvedAt(0).x, 0.2);
    QCOMPARE(adjustment.mask.resolvedAt(drift::secondsToUs(2.0)).x, 0.8);

    // The strip enumerates it for the media clip, which is what the user has selected.
    QVERIFY(state.clipAnimatedProperties(0, 0).contains(QStringLiteral("mask.x")));

    // The inspector's readout goes through the same path.
    QCOMPARE(state.propertyValueAt(0, 0, QStringLiteral("mask.x"), 1.0, 0.0), 0.5);
    // An unkeyed scalar falls back to the mask's own static value, not to the caller's default.
    QCOMPARE(state.propertyBaseValue(0, 0, QStringLiteral("mask.y"), -1.0), 0.5);

    // Round-trips to the project document.
    QString error;
    const drift::Project reloaded =
        drift::Project::fromJson(state.project()->toJson(), &error);
    QVERIFY(error.isEmpty());
    const QList<drift::LaneMask> masks =
        drift::laneMasksAt(reloaded, 0, drift::secondsToUs(1.0), reloaded.tracks().at(0).clips.at(0).id);
    QCOMPARE(masks.size(), 1);
    // laneMasksAt resolves as it gathers, so this is the baked value the compositor sees.
    QVERIFY(qAbs(masks.constFirst().mask.x - 0.5) < 1e-6);

    state.removeClipKeyframe(0, 0, QStringLiteral("mask.x"), 0.0);
    state.removeClipKeyframe(0, 0, QStringLiteral("mask.x"), 2.0);
    QVERIFY(!state.clipAnimatedProperties(0, 0).contains(QStringLiteral("mask.x")));
}

// A freeform with no vertices rasterizes to an empty path, which blanks the clip with no way back
// except deleting the mask. Picking the shape has to hand the user something to drag.
void EditorStateTest::freeformMaskPointsAreEditable()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    QVariantMap mask;
    mask.insert(QStringLiteral("shape"), QStringLiteral("freeform"));
    mask.insert(QStringLiteral("x"), 0.5);
    mask.insert(QStringLiteral("y"), 0.5);
    mask.insert(QStringLiteral("w"), 0.6);
    mask.insert(QStringLiteral("h"), 0.6);
    state.setClipMask(0, 0, mask);

    const auto points = [&state]() {
        const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
        if (pinned.isEmpty())
            return QVector<QPointF>{};
        return state.project()
            ->tracks()
            .at(pinned.constFirst().trackIndex)
            .clips.at(pinned.constFirst().clipIndex)
            .mask.points;
    };

    // Seeded from the rect it would have had, not left empty.
    QCOMPARE(points().size(), 4);
    QCOMPARE(points().at(0), QPointF(0.2, 0.2));
    QCOMPARE(points().at(2), QPointF(0.8, 0.8));

    // Splitting an edge inserts at the requested slot.
    state.insertMaskPoint(0, 0, 1, 0.5, 0.2);
    QCOMPARE(points().size(), 5);
    QCOMPARE(points().at(1), QPointF(0.5, 0.2));

    state.removeMaskPoint(0, 0, 1);
    QCOMPARE(points().size(), 4);

    // A polygon needs three vertices to enclose anything, so removal stops there rather than
    // silently blanking the clip.
    state.removeMaskPoint(0, 0, 0);
    QCOMPARE(points().size(), 3);
    state.removeMaskPoint(0, 0, 0);
    QCOMPARE(points().size(), 3);
}

// The preview overlay resolves its host frame, its layer list and which layer is selected in one
// call, so the three can never disagree. Selecting the mask adjustment and selecting the clip it
// masks must both land on the same host.
void EditorStateTest::maskEditorStateResolvesTheHostFrame()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    drift::Mask ellipse;
    ellipse.shape = drift::MaskShape::Ellipse;
    drift::setLinkedMask(*state.project(), 0, 0, ellipse);

    const drift::Clip clip = state.project()->tracks().at(0).clips.at(0);
    state.setPlayheadSeconds(drift::usToSeconds(clip.timelineStart) + 0.1);

    // Selected via the media clip.
    state.selectClip(0, 0);
    const QVariantMap viaClip = state.preview()->maskEditorState();
    QCOMPARE(viaClip.value(QStringLiteral("hostTrack")).toInt(), 0);
    QCOMPARE(viaClip.value(QStringLiteral("hostClip")).toInt(), 0);
    QCOMPARE(viaClip.value(QStringLiteral("layers")).toList().size(), 1);
    QVERIFY(viaClip.value(QStringLiteral("layers")).toList().constFirst().toMap()
                .value(QStringLiteral("selected")).toBool());
    // The frame the handles are placed against defaults to the whole canvas for an untransformed
    // clip, which is what mask coordinates are normalized to.
    QCOMPARE(viaClip.value(QStringLiteral("width")).toInt(), state.project()->width());

    // Selected via the adjustment itself resolves to the same host.
    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);
    state.selectClip(pinned.constFirst().trackIndex, pinned.constFirst().clipIndex);
    const QVariantMap viaLane = state.preview()->maskEditorState();
    QCOMPARE(viaLane.value(QStringLiteral("hostTrack")).toInt(), 0);
    QCOMPARE(viaLane.value(QStringLiteral("hostClip")).toInt(), 0);
    QVERIFY(viaLane.value(QStringLiteral("layers")).toList().constFirst().toMap()
                .value(QStringLiteral("selected")).toBool());
}

// Selecting a mask clip on a lane is itself the request to edit it. Requiring the toolbar toggle
// as well made the handles undiscoverable — you had to already know they existed.
// The assets-panel drop path. Dropping onto a clip pins a mask and selects the adjustment it
// minted — that selection is what opens the Masks inspector and the preview handles.
// An effect stack is only editable in the inspector of the adjustment holding it — the Effects
// tab is not offered for the clip the effect was aimed at — so adding one has to leave the
// selection there rather than back on the media clip.
void EditorStateTest::addingAnEffectSelectsTheAdjustmentCarryingIt()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));

    const drift::Clip &selected =
        state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    QCOMPARE(selected.type, drift::ClipType::Adjustment);
    QCOMPARE(selected.adjustmentKind, drift::AdjustmentKind::VideoEffects);
    QVERIFY(state.project()->tracks().at(state.selectedTrack()).isAdjustmentLane());
    QCOMPARE(state.selectedClipData().value(QStringLiteral("adjustmentKind")).toString(),
             QStringLiteral("videoEffects"));
    QCOMPARE(state.selectedClipEffects().size(), 1);

    // A second effect on the same clip reuses that adjustment and stays on it.
    const QString hostId = selected.id;
    state.addEffect(0, 0, QStringLiteral("adjust.brightness"));
    QCOMPARE(state.project()
                 ->tracks()
                 .at(state.selectedTrack())
                 .clips.at(state.selectedClip())
                 .id,
             hostId);
    QCOMPARE(state.selectedClipEffects().size(), 2);

    // Audio effects land on their own kind of adjustment, and selection follows there too.
    state.selectClip(0, 1);
    state.addAudioEffect(0, 1, QStringLiteral("space.autopan"));
    const drift::Clip &audioHost =
        state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    QCOMPARE(audioHost.type, drift::ClipType::Adjustment);
    QCOMPARE(audioHost.adjustmentKind, drift::AdjustmentKind::AudioEffects);
}

// Face landmarks are baked onto the media clip, but the only thing that can ask for a scan now is
// the adjustment's inspector, so a linked adjustment has to report its source clip's state.
void EditorStateTest::effectAdjustmentReportsItsSourceClipsFaceState()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->tracks()[0].clips[0].path = QStringLiteral("/tmp/shot.mp4");

    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const int hostTrack = state.selectedTrack();
    const int hostClip = state.selectedClip();

    QVariantMap data = state.selectedClipData();
    QCOMPARE(data.value(QStringLiteral("canFaceTrack")).toBool(), true);
    QCOMPARE(data.value(QStringLiteral("hasFaceTrack")).toBool(), false);

    // A track baked onto the media clip shows up on the adjustment.
    state.project()->tracks()[0].clips[0].faceTrackPath = QStringLiteral("/tmp/shot.facetrack");
    state.selectClip(hostTrack, hostClip);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("hasFaceTrack")).toBool(), true);

    // And the scan reaches through: asking the adjustment to clear it clears the clip's.
    state.faces()->clearTrack(hostTrack, hostClip);
    QVERIFY(state.project()->tracks().at(0).clips.at(0).faceTrackPath.isEmpty());

    // A standalone adjustment layer has no one clip to scan, so it must not offer to.
    state.addAdjustmentClipWithEffect(QStringLiteral("adjust.contrast"), -1, 0.0);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("canFaceTrack")).toBool(), false);
}

void EditorStateTest::droppingAMaskOnAClipStacksAndSelectsIt()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.addMaskToClip(0, 0, QStringLiteral("ellipse"));
    QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);
    QCOMPARE(state.selectedTrack(), pinned.constFirst().trackIndex);
    QCOMPARE(state.selectedClip(), pinned.constFirst().clipIndex);
    QCOMPARE(state.selectedClipData().value(QStringLiteral("adjustmentKind")).toString(),
             QStringLiteral("mask"));
    // Selecting the mask clip is what arms the preview handles, with no toolbar toggle.
    QVERIFY(state.preview()->maskEditActive());

    // A second drop stacks rather than replacing.
    state.addMaskToClip(0, 0, QStringLiteral("star"));
    pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 2);
    QCOMPARE(drift::laneMasksAt(*state.project(), 0, drift::secondsToUs(1.0), state.project()->tracks().at(0).clips.at(0).id).size(), 2);

    // Freeform arrives with the quad its rect implies, not as an empty path that would blank
    // the clip.
    state.addMaskToClip(0, 0, QStringLiteral("freeform"));
    pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 3);
    const drift::Clip &freeform = state.project()
                                      ->tracks()
                                      .at(pinned.constLast().trackIndex)
                                      .clips.at(pinned.constLast().clipIndex);
    QCOMPARE(freeform.mask.shape, drift::MaskShape::Freeform);
    QCOMPARE(freeform.mask.points.size(), 4);

    state.undo();
    QCOMPARE(drift::linkedMaskAdjustments(*state.project(), 0, 0).size(), 2);
}

// Dropped on empty track space instead, it becomes a lane clip of its own: unpinned, with its
// own span, masking whatever the track shows there. It has to survive finishEdit's normalization.
void EditorStateTest::droppingAMaskOnEmptyTrackSpaceMakesALaneClip()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.addMaskLaneClip(0, QStringLiteral("rectangle"), 8.0, 3.0);

    const int track = state.selectedTrack();
    const int clip = state.selectedClip();
    QVERIFY(track >= 0);
    QVERIFY(state.project()->tracks().at(track).isAdjustmentLane());

    const drift::Clip &adjustment = state.project()->tracks().at(track).clips.at(clip);
    QCOMPARE(adjustment.adjustmentKind, drift::AdjustmentKind::Mask);
    QVERIFY2(adjustment.linkedClipId.isEmpty(), "a lane mask must keep its own draggable edges");
    QCOMPARE(adjustment.timelineStart, drift::secondsToUs(8.0));
    QCOMPARE(adjustment.timelineDuration, drift::secondsToUs(3.0));

    // It masks the track over its span and nowhere else, and belongs to no clip.
    QCOMPARE(drift::laneMasksAt(*state.project(), 0, drift::secondsToUs(9.0), state.project()->tracks().at(0).clips.at(0).id).size(), 1);
    QVERIFY(drift::laneMasksAt(*state.project(), 0, drift::secondsToUs(1.0), state.project()->tracks().at(0).clips.at(0).id).isEmpty());
    QVERIFY(drift::linkedMaskAdjustments(*state.project(), 0, 0).isEmpty());
}

void EditorStateTest::selectingAMaskClipTurnsOnThePreviewHandles()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    drift::Mask ellipse;
    ellipse.shape = drift::MaskShape::Ellipse;
    drift::setLinkedMask(*state.project(), 0, 0, ellipse);

    // A media clip alone does not: the transform gizmo owns the preview there.
    state.selectClip(0, 0);
    QVERIFY(!state.preview()->maskEditActive());

    const QList<drift::ClipRef> pinned = drift::linkedMaskAdjustments(*state.project(), 0, 0);
    QCOMPARE(pinned.size(), 1);

    QSignalSpy activeSpy(state.preview(), &PreviewController::maskEditActiveChanged);
    state.selectClip(pinned.constFirst().trackIndex, pinned.constFirst().clipIndex);
    QVERIFY2(state.preview()->maskEditActive(), "selecting the mask clip must show its handles");
    QVERIFY(activeSpy.count() > 0);

    // The toolbar toggle still forces them on while something else is selected, which is how you
    // edit a mask without leaving the clip it masks.
    state.selectClip(0, 0);
    QVERIFY(!state.preview()->maskEditActive());
    state.preview()->setMaskEditMode(true);
    QVERIFY(state.preview()->maskEditActive());

    // Entering canvas crop takes the preview back, since both claim the same grips.
    state.preview()->setCanvasCropMode(true);
    QVERIFY(!state.preview()->maskEditMode());
}

// A mask on a standalone adjustment track masks the canvas composited so far, so its frame is the
// canvas rather than any one clip. It still needs handles.
void EditorStateTest::standaloneMaskAdjustmentGetsAnEditorFrame()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    drift::Track lane;
    lane.type = drift::TrackType::Adjustment;
    lane.adjustmentScope = drift::AdjustmentScope::AllBelow;
    drift::Clip adjustment;
    adjustment.id = QStringLiteral("standalone-mask");
    adjustment.type = drift::ClipType::Adjustment;
    adjustment.adjustmentKind = drift::AdjustmentKind::Mask;
    adjustment.timelineStart = 0;
    adjustment.timelineDuration = drift::secondsToUs(4.0);
    adjustment.mask.shape = drift::MaskShape::Bars;
    adjustment.mask.h = 0.3;
    lane.clips.append(adjustment);
    state.project()->tracks().prepend(lane);

    state.setPlayheadSeconds(0.5);
    state.selectClip(0, 0);
    QVERIFY(state.preview()->maskEditActive());

    const QVariantMap editor = state.preview()->maskEditorState();
    QVERIFY2(editor.value(QStringLiteral("hasFrame")).toBool(),
             "a standalone mask still needs a frame to place handles against");
    QCOMPARE(editor.value(QStringLiteral("width")).toInt(), state.project()->width());
    const QVariantList layers = editor.value(QStringLiteral("layers")).toList();
    QCOMPARE(layers.size(), 1);
    QVERIFY(layers.constFirst().toMap().value(QStringLiteral("selected")).toBool());
    QCOMPARE(layers.constFirst().toMap().value(QStringLiteral("mask")).toMap()
                 .value(QStringLiteral("shape")).toString(), QStringLiteral("bars"));
}

// The shape of a freeform mask over time: a key at one moment, the points moved at another, and
// the change of any other setting of the mask leaves the keys alone.
void EditorStateTest::freeformMaskShapeKeyframes()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    const auto mask = [&] { return state.clipAt(0, 0).value(QStringLiteral("mask")).toMap(); };
    const auto shapeAt = [&](double seconds) {
        const drift::ClipRef ref = drift::linkedMaskAdjustments(*state.project(), 0, 0).constFirst();
        return state.project()->tracks().at(ref.trackIndex).clips.at(ref.clipIndex).mask
            .resolvedAt(drift::secondsToUs(seconds)).points;
    };

    QVERIFY2(!state.setMaskPathKey(0, 0, 0.0), "no freeform mask yet");
    state.setClipMask(0, 0, QVariantMap{{QStringLiteral("shape"), QStringLiteral("freeform")}});
    QVERIFY(state.setMaskPathKey(0, 0, 0.0));
    QCOMPARE(mask().value(QStringLiteral("pathKeys")).toList().size(), 1);

    // A point moved at another moment, as the preview does it: a second key, not a new still shape.
    state.setPlayheadSeconds(1.0);
    QVariantMap edited = mask();
    QVariantList points = edited.value(QStringLiteral("points")).toList();
    points[0] = QVariantMap{{QStringLiteral("x"), 0.0}, {QStringLiteral("y"), 0.2}};
    edited.insert(QStringLiteral("points"), points);
    state.setClipMask(0, 0, edited);
    QCOMPARE(mask().value(QStringLiteral("pathKeys")).toList().size(), 2);
    QVERIFY(qAbs(shapeAt(0.0).at(0).x() - 0.2) < 1e-6);
    QVERIFY(qAbs(shapeAt(0.5).at(0).x() - 0.1) < 1e-6);
    QVERIFY(qAbs(shapeAt(1.0).at(0).x()) < 1e-6);

    // Any other setting keeps both kinds of keys.
    state.setClipKeyframe(0, 0, QStringLiteral("mask.feather"), 0.0, 5.0);
    state.setPlayheadSeconds(0.5);
    edited = mask();
    edited.insert(QStringLiteral("invert"), true);
    state.setClipMask(0, 0, edited);
    QVERIFY(mask().value(QStringLiteral("invert")).toBool());
    QCOMPARE(mask().value(QStringLiteral("pathKeys")).toList().size(), 2);
    QCOMPARE(mask().value(QStringLiteral("keyframes")).toMap().size(), 1);
    QVERIFY(qAbs(shapeAt(0.5).at(0).x() - 0.1) < 1e-6);

    QVERIFY(!state.removeMaskPathKey(0, 0, 0.5));
    QVERIFY(state.removeMaskPathKey(0, 0, 1.0));
    QVERIFY(state.removeMaskPathKey(0, 0, 0.0));
    QVERIFY(!mask().contains(QStringLiteral("pathKeys")));
    QVERIFY(qAbs(shapeAt(0.5).at(0).x() - 0.2) < 1e-6);
}

// Vertices reach QML as {x, y} objects, not [x, y] pairs: a Repeater delegate's `modelData` does
// not index a nested array reliably, and the pair form left every vertex undefined and stacked in
// the corner. The pair form is still accepted on the way back in, for anything already sending it.
void EditorStateTest::freeformPointsCrossToQmlAsNamedFields()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    QVariantMap freeform;
    freeform.insert(QStringLiteral("shape"), QStringLiteral("freeform"));
    freeform.insert(QStringLiteral("x"), 0.5);
    freeform.insert(QStringLiteral("y"), 0.5);
    freeform.insert(QStringLiteral("w"), 0.6);
    freeform.insert(QStringLiteral("h"), 0.6);
    state.setClipMask(0, 0, freeform);

    const QVariantList points =
        state.clipAt(0, 0).value(QStringLiteral("mask")).toMap()
            .value(QStringLiteral("points")).toList();
    QCOMPARE(points.size(), 4);
    const QVariantMap first = points.constFirst().toMap();
    QVERIFY2(first.contains(QStringLiteral("x")) && first.contains(QStringLiteral("y")),
             "a vertex must carry named fields QML can bind to");
    QCOMPARE(first.value(QStringLiteral("x")).toDouble(), 0.2);
    QCOMPARE(first.value(QStringLiteral("y")).toDouble(), 0.2);

    // Round-trips: handing the map straight back preserves the polygon.
    QVariantMap edited = state.clipAt(0, 0).value(QStringLiteral("mask")).toMap();
    QVariantList moved;
    moved.append(QVariantMap{{QStringLiteral("x"), 0.1}, {QStringLiteral("y"), 0.1}});
    moved.append(QVariantMap{{QStringLiteral("x"), 0.9}, {QStringLiteral("y"), 0.1}});
    moved.append(QVariantMap{{QStringLiteral("x"), 0.5}, {QStringLiteral("y"), 0.9}});
    edited.insert(QStringLiteral("points"), moved);
    state.setClipMask(0, 0, edited);

    const QVariantList after =
        state.clipAt(0, 0).value(QStringLiteral("mask")).toMap()
            .value(QStringLiteral("points")).toList();
    QCOMPARE(after.size(), 3);
    QCOMPARE(after.at(2).toMap().value(QStringLiteral("y")).toDouble(), 0.9);

    // The older [x, y] pair form still parses, so an agent already sending it keeps working.
    QVariantMap legacy = edited;
    legacy.insert(QStringLiteral("points"),
                  QVariantList{QVariantList{0.25, 0.25}, QVariantList{0.75, 0.25},
                               QVariantList{0.5, 0.75}});
    state.setClipMask(0, 0, legacy);
    const QVariantList parsed =
        state.clipAt(0, 0).value(QStringLiteral("mask")).toMap()
            .value(QStringLiteral("points")).toList();
    QCOMPARE(parsed.size(), 3);
    QCOMPARE(parsed.constFirst().toMap().value(QStringLiteral("x")).toDouble(), 0.25);
}

// Deleting a clip must not silently promote its lane to a standalone adjustment, which would
// start applying the effect to the whole canvas.
void EditorStateTest::deletingAClipUnlinksRatherThanStrandsItsAdjustment()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    state.selectClip(0, 0);
    state.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 1);

    state.selectClip(0, 0);
    state.deleteSelectedClip();

    // The adjustment survives — the effects are the user's work — but it is no longer pinned,
    // and it is still a lane, so it still only affects the track it was nested in.
    const drift::Track &lane = state.project()->tracks().at(1);
    QVERIFY(lane.isAdjustmentLane());
    QCOMPARE(lane.clips.size(), 1);
    QVERIFY(lane.clips.at(0).linkedClipId.isEmpty());
}

// Reordering a track takes its nested lanes with it, and deleting one takes them away.
void EditorStateTest::trackMovesAndDeletesCarryTheirAdjustmentLanes()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.addTrack(QStringLiteral("video")); // prepends, so the clip track is now index 1

    const int clipTrack = 1;
    state.selectClip(clipTrack, 0);
    state.addEffect(clipTrack, 0, QStringLiteral("adjust.contrast"));

    state.project()->ensureTrackIds();
    const QString parentId = state.project()->tracks().at(clipTrack).id;
    QCOMPARE(state.project()->tracks().size(), 3);
    QCOMPARE(state.project()->tracks().at(2).parentTrackId, parentId);

    // Move the parent to the top; its lane comes along and stays directly below it.
    state.moveTrack(clipTrack, 0);
    QCOMPARE(state.project()->tracks().at(0).id, parentId);
    QVERIFY(state.project()->tracks().at(1).isAdjustmentLane());
    QCOMPARE(state.project()->tracks().at(1).parentTrackId, parentId);

    // Deleting the parent takes the lane with it: a lane exists only to modify that track, so
    // leaving it would strand the effects and quietly widen what they apply to.
    state.removeTrack(0);
    QCOMPARE(state.project()->tracks().size(), 1);
    QVERIFY(!state.project()->tracks().at(0).isAdjustment());
}

// The timeline asks C++ for a row's height so the desktop panel, the track headers and the
// Android timeline cannot disagree. Two things it has to get right: an adjustment is a label, not
// a picture, and a nested lane has no row of its own.
void EditorStateTest::trackRowHeightsForAdjustmentsAndLanes()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;

    const QVariantMap metrics{
        {QStringLiteral("video"), 65.0},   {QStringLiteral("audio"), 50.0},
        {QStringLiteral("text"), 25.0},    {QStringLiteral("subtitle"), 25.0},
        {QStringLiteral("shape"), 50.0},   {QStringLiteral("adjustment"), 28.0},
        {QStringLiteral("lane"), 20.0},
    };

    const int videoRow = state.trackRowHeight(0, metrics);
    QCOMPARE(videoRow, 65);

    // A standalone adjustment track is short: it shows the effects it carries and nothing else.
    state.addAdjustmentClip(0.0, 2.0);
    const int adjustmentIndex = state.project()->trackIndexById(videoTrackId) == 1 ? 0 : 1;
    QCOMPARE(state.trackRowHeight(adjustmentIndex, metrics), 28);

    // A nested lane takes no row, and its parent grows by exactly one lane's worth.
    AppController laned(&library);
    appendTwoVideoClips(*laned.project());
    laned.selectClip(0, 0);
    laned.addEffect(0, 0, QStringLiteral("adjust.contrast"));
    const int parent = 0;
    const QList<int> lanes = drift::adjustmentLaneIndexes(*laned.project(), parent);
    QCOMPARE(lanes.size(), 1);
    QCOMPARE(laned.trackRowHeight(lanes.at(0), metrics), 0);
    QCOMPARE(laned.trackRowHeight(parent, metrics), 65 + 20);

    // A second lane adds another strip rather than scaling the row.
    laned.addAudioEffect(0, 0, QStringLiteral("space.autopan"));
    QCOMPARE(drift::adjustmentLaneIndexes(*laned.project(), parent).size(), 2);
    QCOMPARE(laned.trackRowHeight(parent, metrics), 65 + 40);

    // Missing keys fall back rather than collapsing the row to nothing.
    QVERIFY(laned.trackRowHeight(parent, QVariantMap{}) > 0);
}

// The two placements are the whole point of the feature: a standalone adjustment applies to
// everything composited below it, a nested one only to the track it sits in. Dragging between
// them is how you switch, and it is a one-way door in neither direction.
void EditorStateTest::adjustmentMovesBetweenStandaloneAndNested()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;

    // A free-standing adjustment gets a track of its own, above the video track.
    state.addAdjustmentClip(0.0, 2.0);
    QCOMPARE(state.project()->tracks().size(), 2);
    const int standalone = state.project()->trackIndexById(videoTrackId) == 1 ? 0 : 1;
    QVERIFY(state.project()->tracks().at(standalone).isAdjustment());
    QVERIFY(!state.project()->tracks().at(standalone).isAdjustmentLane());

    // Drag it onto the video track: it becomes a lane nested in that track, and the track it
    // came from is dropped rather than left behind as an empty row.
    state.moveAdjustmentToLane(standalone, 0, state.project()->trackIndexById(videoTrackId), 1.0);
    QCOMPARE(state.project()->tracks().size(), 2);
    const int videoIndex = state.project()->trackIndexById(videoTrackId);
    QVERIFY(videoIndex >= 0);
    const QList<int> lanes = drift::adjustmentLaneIndexes(*state.project(), videoIndex);
    QCOMPARE(lanes.size(), 1);
    const drift::Track &lane = state.project()->tracks().at(lanes.at(0));
    QCOMPARE(lane.clips.size(), 1);
    QCOMPARE(lane.parentTrackId, videoTrackId);
    // The drag also carried it along the timeline.
    QCOMPARE(lane.clips.at(0).timelineStart, drift::secondsToUs(1.0));
    // Re-scoping breaks any pin: it now belongs to a track, not to a clip.
    QVERIFY(lane.clips.at(0).linkedClipId.isEmpty());

    // Drag it back out: a track of its own again, and the emptied lane goes away.
    state.moveAdjustmentToOwnTrack(lanes.at(0), 0, 3.0);
    QCOMPARE(state.project()->tracks().size(), 2);
    int nowStandalone = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        const drift::Track &track = state.project()->tracks().at(i);
        QVERIFY(!track.isAdjustmentLane());
        if (track.isAdjustment())
            nowStandalone = i;
    }
    QVERIFY(nowStandalone >= 0);
    // Above the track it was nested in, not below it. A lane is stored below its parent, so
    // detaching at the lane's own index would land the new track under the one it came from —
    // where a canvas-snapshot adjustment no longer affects it at all.
    QVERIFY2(nowStandalone < state.project()->trackIndexById(videoTrackId),
             "a detached adjustment must sit above the track it was nested in");
    QCOMPARE(state.project()->tracks().at(nowStandalone).clips.size(), 1);
    QCOMPARE(state.project()->tracks().at(nowStandalone).clips.at(0).timelineStart,
             drift::secondsToUs(3.0));

    // Both moves are ordinary undoable edits.
    QVERIFY(state.undoAvailable());
    state.undo();
    QCOMPARE(drift::adjustmentLaneIndexes(*state.project(),
                                          state.project()->trackIndexById(videoTrackId)).size(), 1);
}

// The "Applies to" choice, as Photoshop's clipped adjustment layers: over everything below, or
// clipped to one clip below (pinned in that clip's lane) — in one undo step, keeping it selected.
void EditorStateTest::adjustmentTargetClipsToOneClipLikePhotoshop()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;

    state.addAdjustmentClip(0.0, 2.0);
    const int standalone = state.project()->trackIndexById(videoTrackId) == 1 ? 0 : 1;
    const QString adjustmentId = state.project()->tracks().at(standalone).clips.at(0).id;

    QVariantMap target = state.adjustmentTargetState(standalone, 0);
    QCOMPARE(target.value(QStringLiteral("mode")).toString(), QStringLiteral("allBelow"));
    // Only what it overlaps: the first shot (0-2 s), not the second (2-6 s).
    const QVariantList targets = target.value(QStringLiteral("targets")).toList();
    QCOMPARE(targets.size(), 1);
    QCOMPARE(targets.at(0).toMap().value(QStringLiteral("id")).toString(), QStringLiteral("clip-0"));

    // Clip it to the first shot.
    state.setAdjustmentTarget(standalone, 0, state.project()->trackIndexById(videoTrackId), 0);
    const int videoIndex = state.project()->trackIndexById(videoTrackId);
    const QList<int> lanes = drift::adjustmentLaneIndexes(*state.project(), videoIndex);
    QCOMPARE(lanes.size(), 1);
    QCOMPARE(state.project()->tracks().size(), 2); // the emptied standalone row is gone
    const drift::Clip &clipped = state.project()->tracks().at(lanes.at(0)).clips.at(0);
    QCOMPARE(clipped.id, adjustmentId);
    QCOMPARE(clipped.linkedClipId, QStringLiteral("clip-0"));
    QCOMPARE(state.selectedTrack(), lanes.at(0));
    QCOMPARE(state.selectedClip(), 0);
    target = state.adjustmentTargetState(lanes.at(0), 0);
    QCOMPARE(target.value(QStringLiteral("mode")).toString(), QStringLiteral("clip"));
    QCOMPARE(target.value(QStringLiteral("targetClipId")).toString(), QStringLiteral("clip-0"));

    // And back over everything below: a row of its own, above the track it was clipped to.
    state.setAdjustmentTarget(lanes.at(0), 0, -1, -1);
    int nowStandalone = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        QVERIFY(!state.project()->tracks().at(i).isAdjustmentLane());
        if (state.project()->tracks().at(i).isAdjustment())
            nowStandalone = i;
    }
    QVERIFY(nowStandalone >= 0 && nowStandalone < state.project()->trackIndexById(videoTrackId));
    QVERIFY(state.project()->tracks().at(nowStandalone).clips.at(0).linkedClipId.isEmpty());
    QCOMPARE(state.adjustmentTargetState(nowStandalone, 0).value(QStringLiteral("mode")).toString(),
             QStringLiteral("allBelow"));

    // Each change is one undo step.
    state.undo();
    QCOMPARE(drift::adjustmentLaneIndexes(*state.project(),
                                          state.project()->trackIndexById(videoTrackId)).size(), 1);
}

// A lane's mask is measured on the clip under it and a standalone one's on the canvas, so changing
// what the layer applies to re-expresses the mask: it stays where it was on screen.
void EditorStateTest::adjustmentTargetKeepsTheMaskInPlace()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;
    const double canvasW = state.project()->width();
    const double canvasH = state.project()->height();
    {
        // A square shot, off to the right: its frame is not the canvas.
        drift::Clip &shot = state.project()->tracks()[0].clips[0];
        shot.transformX.setKeyframe(0, 420.0);
        shot.transformY.setKeyframe(0, 0.0);
        shot.transformW.setKeyframe(0, canvasH);
        shot.transformH.setKeyframe(0, canvasH);
    }

    state.addAdjustmentClip(0.0, 2.0);
    const int standalone = state.project()->trackIndexById(videoTrackId) == 1 ? 0 : 1;
    drift::Mask &mask = state.project()->tracks()[standalone].clips[0].mask;
    mask.shape = drift::MaskShape::Ellipse;
    mask.x = 0.4;
    mask.y = 0.5;
    mask.w = 0.22;
    mask.h = 0.6;

    state.setAdjustmentTarget(standalone, 0, state.project()->trackIndexById(videoTrackId), 0);
    const QList<int> lanes =
        drift::adjustmentLaneIndexes(*state.project(), state.project()->trackIndexById(videoTrackId));
    QCOMPARE(lanes.size(), 1);
    const drift::Mask &onClip = state.project()->tracks().at(lanes.at(0)).clips.at(0).mask;
    QVERIFY(qAbs(onClip.x - (0.4 * canvasW - 420.0) / canvasH) < 1e-9);
    QVERIFY(qAbs(onClip.y - 0.5) < 1e-9);
    QVERIFY(qAbs(onClip.w - 0.22 * canvasW / canvasH) < 1e-9);
    QVERIFY(qAbs(onClip.h - 0.6) < 1e-9);

    // Released again: back on the canvas, exactly where it started.
    state.setAdjustmentTarget(lanes.at(0), 0, -1, -1);
    int nowStandalone = -1;
    for (int i = 0; i < state.project()->tracks().size(); ++i) {
        if (state.project()->tracks().at(i).isAdjustment())
            nowStandalone = i;
    }
    QVERIFY(nowStandalone >= 0);
    const drift::Mask &back = state.project()->tracks().at(nowStandalone).clips.at(0).mask;
    QVERIFY(qAbs(back.x - 0.4) < 1e-9);
    QVERIFY(qAbs(back.y - 0.5) < 1e-9);
    QVERIFY(qAbs(back.w - 0.22) < 1e-9);
    QVERIFY(qAbs(back.h - 0.6) < 1e-9);
}

// Two adjustments of the same kind overlapping in time cannot share a lane, so a second one
// appears — but only then.
void EditorStateTest::overlappingAdjustmentsGetASecondLane()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->ensureTrackIds();
    const QString videoTrackId = state.project()->tracks().at(0).id;
    const int videoIndex = 0;

    // Both clips on the track take an effect. They do not overlap, so one lane holds both.
    state.addEffect(videoIndex, 0, QStringLiteral("adjust.contrast"));
    state.addEffect(state.project()->trackIndexById(videoTrackId), 1,
                    QStringLiteral("adjust.contrast"));
    int parent = state.project()->trackIndexById(videoTrackId);
    QCOMPARE(drift::adjustmentLaneIndexes(*state.project(), parent).size(), 1);
    QCOMPARE(state.project()->tracks().at(
                 drift::adjustmentLaneIndexes(*state.project(), parent).at(0)).clips.size(), 2);

    // An audio stack is a different kind, so it gets its own lane rather than sharing.
    state.addAudioEffect(state.project()->trackIndexById(videoTrackId), 0,
                         QStringLiteral("space.autopan"));
    parent = state.project()->trackIndexById(videoTrackId);
    const QList<int> lanes = drift::adjustmentLaneIndexes(*state.project(), parent);
    QCOMPARE(lanes.size(), 2);

    // Each lane holds one kind.
    for (const int laneIndex : lanes) {
        const drift::Track &lane = state.project()->tracks().at(laneIndex);
        QVERIFY(!lane.clips.isEmpty());
        const drift::AdjustmentKind kind = lane.clips.at(0).adjustmentKind;
        for (const drift::Clip &clip : lane.clips)
            QCOMPARE(clip.adjustmentKind, kind);
    }
}

// A v3 project loads into the new shape: adjustment clips become their own tracks, and per-clip
// effects become adjustments pinned to those clips.
void EditorStateTest::projectV3MigratesEffectsOntoAdjustmentLanes()
{
    drift::Project legacy;
    legacy.tracks().clear();

    drift::Track video;
    video.type = drift::TrackType::Video;

    drift::Clip clip;
    clip.id = QStringLiteral("legacy-clip");
    clip.type = drift::ClipType::Video;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcOut = clip.timelineDuration;
    drift::Effect fx;
    fx.catalogId = QStringLiteral("adjust.contrast");
    fx.name = QStringLiteral("eq");
    clip.effects.append(fx);
    drift::Effect afx;
    afx.catalogId = QStringLiteral("space.autopan");
    clip.audioEffects.append(afx);
    video.clips.append(clip);

    drift::Clip legacyAdjustment;
    legacyAdjustment.id = QStringLiteral("legacy-adjustment");
    legacyAdjustment.type = drift::ClipType::Adjustment;
    legacyAdjustment.timelineStart = drift::secondsToUs(6.0);
    legacyAdjustment.timelineDuration = drift::secondsToUs(2.0);
    video.clips.append(legacyAdjustment);

    legacy.tracks().append(video);

    // Write it out as a v3 document, which is what an existing project on disk looks like.
    QJsonObject json = legacy.toJson();
    json.insert(QStringLiteral("version"), 3);

    QString error;
    const drift::Project loaded = drift::Project::fromJson(json, &error);
    QVERIFY(error.isEmpty());

    // The legacy adjustment was lifted onto a standalone track directly above the video track it
    // was sharing, which is the z-position it already had.
    int mediaTrack = -1;
    int standalone = -1;
    QList<int> lanes;
    for (int i = 0; i < loaded.tracks().size(); ++i) {
        const drift::Track &track = loaded.tracks().at(i);
        QVERIFY(!track.id.isEmpty());
        if (!track.isAdjustment())
            mediaTrack = i;
        else if (track.isAdjustmentLane())
            lanes.append(i);
        else
            standalone = i;
    }
    QVERIFY(mediaTrack >= 0);
    QVERIFY(standalone >= 0);
    QCOMPARE(loaded.tracks().at(standalone).clips.size(), 1);
    QCOMPARE(loaded.tracks().at(standalone).clips.at(0).id, QStringLiteral("legacy-adjustment"));
    QVERIFY(standalone < mediaTrack);

    // The clip's own stacks moved onto adjustments pinned to it, one lane per kind.
    const drift::Clip &migrated = loaded.tracks().at(mediaTrack).clips.at(0);
    QCOMPARE(migrated.id, QStringLiteral("legacy-clip"));
    QVERIFY(migrated.effects.isEmpty());
    QVERIFY(migrated.audioEffects.isEmpty());
    QCOMPARE(lanes.size(), 2);

    bool foundVideo = false;
    bool foundAudio = false;
    for (const int laneIndex : lanes) {
        const drift::Track &lane = loaded.tracks().at(laneIndex);
        QCOMPARE(lane.parentTrackId, loaded.tracks().at(mediaTrack).id);
        QCOMPARE(lane.clips.size(), 1);
        const drift::Clip &adjustment = lane.clips.at(0);
        QCOMPARE(adjustment.linkedClipId, QStringLiteral("legacy-clip"));
        // Pinned, so effect keyframes measure from the same origin they always did.
        QCOMPARE(adjustment.timelineStart, migrated.timelineStart);
        QCOMPARE(adjustment.timelineDuration, migrated.timelineDuration);
        if (adjustment.adjustmentKind == drift::AdjustmentKind::VideoEffects) {
            foundVideo = true;
            QCOMPARE(adjustment.effects.size(), 1);
            QCOMPARE(adjustment.effects.at(0).catalogId, QStringLiteral("adjust.contrast"));
        } else if (adjustment.adjustmentKind == drift::AdjustmentKind::AudioEffects) {
            foundAudio = true;
            QCOMPARE(adjustment.audioEffects.size(), 1);
            QCOMPARE(adjustment.audioEffects.at(0).catalogId, QStringLiteral("space.autopan"));
        }
    }
    QVERIFY(foundVideo);
    QVERIFY(foundAudio);

    // Re-loading the migrated document is a no-op: the migration is not applied twice.
    const drift::Project again = drift::Project::fromJson(loaded.toJson(), &error);
    QVERIFY(error.isEmpty());
    QCOMPARE(again.tracks().size(), loaded.tracks().size());
}

void EditorStateTest::multiClipMoveLeftPreservesSelectionAndRelativeSpacing()
{
    AssetLibrary library;
    AppController state(&library);

    // Create 3 clips on track 0:
    // Clip 0 at 1.0s (duration 2.0s, spans 1.0..3.0s)
    // Clip 1 at 7.0s (duration 2.0s, spans 7.0..9.0s)
    // Clip 2 at 10.0s (duration 2.0s, spans 10.0..12.0s)
    state.addAdjustmentClip(1.0, 2.0);
    state.addAdjustmentClip(7.0, 2.0);
    state.addAdjustmentClip(10.0, 2.0);

    QCOMPARE(state.project()->tracks().at(0).clips.size(), 3);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(7.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(10.0));

    // Select Clip 1 and Clip 2
    state.selectClip(0, 1);
    state.addToSelection(0, 2);
    QCOMPARE(state.selection().size(), 2);
    QCOMPARE(state.selectionEarliestStartSeconds(), 7.0);

    // Move Clip 1 left from 7.0s to 5.0s (delta = -2.0s).
    // Clip 1 should move to 5.0s, Clip 2 should move to 8.0s.
    // Clip 0 (not in selection) must remain untouched at 1.0s.
    state.moveClip(0, 1, 5.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(5.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(8.0));

    // Select all 3 clips
    state.selectClip(0, 0);
    state.addToSelection(0, 1);
    state.addToSelection(0, 2);
    QCOMPARE(state.selection().size(), 3);
    QCOMPARE(state.selectionEarliestStartSeconds(), 1.0);

    // Move Clip 2 left from 8.0s to 7.0s (delta = -1.0s).
    // All 3 clips should move left together by 1.0s:
    // Clip 0: 1.0s -> 0.0s (reaches timeline start)
    // Clip 1: 5.0s -> 4.0s
    // Clip 2: 8.0s -> 7.0s
    state.moveClip(0, 2, 7.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(7.0));
    QCOMPARE(state.selectionEarliestStartSeconds(), 0.0);

    // Test undo/redo
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(5.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(8.0));
    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(7.0));

    // Now try to move Clip 1 left from 4.0s to 2.0s (delta = -2.0s).
    // Since earliest clip (Clip 0) is already at 0.0s, the group delta is clamped to 0.
    // All clips stay at their current positions (0.0s, 4.0s, 7.0s).
    // None should collapse or overlap!
    state.moveClip(0, 1, 2.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(0.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(2).timelineStart, drift::secondsToUs(7.0));
    QCOMPARE(state.selectionEarliestStartSeconds(), 0.0);
}

void EditorStateTest::multiClipMoveCrossTracks()
{
    AssetLibrary library;
    AppController state(&library);

    // Two adjustment clips, which land together on an auto-created adjustment track:
    // Clip 0: start 2.0s, dur 2.0s
    // Clip 1: start 6.0s, dur 2.0s
    state.addAdjustmentClipAt(-1, 2.0, 2.0);
    state.addAdjustmentClipAt(-1, 6.0, 2.0);

    // A second adjustment track to drag them onto. It prepends, so the clips are now on Track 1
    // and the empty destination is Track 0.
    state.addAdjustmentTrack(QStringLiteral("videoEffects"));
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);

    // Select both clips on Track 1
    state.selectClip(1, 0);
    state.addToSelection(1, 1);
    QCOMPARE(state.selection().size(), 2);

    // Drag both clips from Track 1 up to Track 0, shifting right by 1.0s (start 2.0 -> 3.0)
    state.moveClipToTrack(1, 0, 0, 3.0);

    // Verify both clips moved to Track 0
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(7.0));

    // Verify selection follows to Track 0
    QCOMPARE(state.selection().size(), 2);
    QCOMPARE(state.selection().at(0).toMap().value("track").toInt(), 0);
    QCOMPARE(state.selection().at(1).toMap().value("track").toInt(), 0);

    // Undo restores to Track 1
    state.undo();
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(1).timelineStart, drift::secondsToUs(6.0));

    // Redo puts both back on Track 0
    state.redo();
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(7.0));
}

void EditorStateTest::multiClipMoveCrossTracksWithLinkedPartners()
{
    AssetLibrary library;
    AppController state(&library);

    // Track 0: Video (default)
    // Track 1: Audio
    // Track 2: Video
    state.addTrack(QStringLiteral("audio"));
    state.addTrack(QStringLiteral("video"));
    QCOMPARE(state.project()->tracks().size(), 3);

    // Build 2 video clips on Track 0, each with a linked audio companion on Track 1
    drift::Clip v1;
    v1.id = QStringLiteral("v1");
    v1.linkId = QStringLiteral("link-1");
    v1.type = drift::ClipType::Video;
    v1.timelineStart = drift::secondsToUs(2.0);
    v1.timelineDuration = drift::secondsToUs(2.0);
    state.project()->tracks()[0].clips.append(v1);

    drift::Clip a1;
    a1.id = QStringLiteral("a1");
    a1.linkId = QStringLiteral("link-1");
    a1.type = drift::ClipType::Audio;
    a1.timelineStart = drift::secondsToUs(2.0);
    a1.timelineDuration = drift::secondsToUs(2.0);
    state.project()->tracks()[1].clips.append(a1);

    drift::Clip v2;
    v2.id = QStringLiteral("v2");
    v2.linkId = QStringLiteral("link-2");
    v2.type = drift::ClipType::Video;
    v2.timelineStart = drift::secondsToUs(6.0);
    v2.timelineDuration = drift::secondsToUs(2.0);
    state.project()->tracks()[0].clips.append(v2);

    drift::Clip a2;
    a2.id = QStringLiteral("a2");
    a2.linkId = QStringLiteral("link-2");
    a2.type = drift::ClipType::Audio;
    a2.timelineStart = drift::secondsToUs(6.0);
    a2.timelineDuration = drift::secondsToUs(2.0);
    state.project()->tracks()[1].clips.append(a2);

    // Select v1 and v2 on Track 0 (which brings their linked companions into selection)
    state.selectClip(0, 0);
    state.addToSelection(0, 1);
    // Selection should now have all 4 clips (2 video on Track 0, 2 audio on Track 1)
    QCOMPARE(state.selection().size(), 4);

    // Drag from Track 0 to Track 2, moving start 2.0 -> 3.0s (+1.0s)
    state.moveClipToTrack(0, 0, 2, 3.0);

    // Verify video clips moved to Track 2, while audio companions STAYED on Track 1
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 2);

    // Video clips on Track 2 at 3.0s and 7.0s
    QCOMPARE(state.project()->tracks().at(2).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(2).clips.at(1).timelineStart, drift::secondsToUs(7.0));

    // Audio companions on Track 1 at 3.0s and 7.0s
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(1).timelineStart, drift::secondsToUs(7.0));

    // Selection has 4 clips across Track 2 and Track 1
    QCOMPARE(state.selection().size(), 4);

    // Test Undo
    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(6.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(1).timelineStart, drift::secondsToUs(6.0));

    // Test Redo
    state.redo();
    QCOMPARE(state.project()->tracks().at(0).clips.size(), 0);
    QCOMPARE(state.project()->tracks().at(1).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.size(), 2);
    QCOMPARE(state.project()->tracks().at(2).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(2).clips.at(1).timelineStart, drift::secondsToUs(7.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(0).timelineStart, drift::secondsToUs(3.0));
    QCOMPARE(state.project()->tracks().at(1).clips.at(1).timelineStart, drift::secondsToUs(7.0));
}

void EditorStateTest::pasteAttributesToMultipleClips()
{
    AssetLibrary library;
    AppController state(&library);

    // Create 3 visual clips
    state.addTextClip(QStringLiteral("Source"), 0.0);
    state.addTextClip(QStringLiteral("Target1"), 4.0);
    state.addTextClip(QStringLiteral("Target2"), 8.0);

    const int track = state.selectedTrack();
    QVERIFY(track >= 0);

    // Set custom transform on clip 0 (Source)
    drift::Clip &sourceClip = state.project()->tracks()[track].clips[0];
    sourceClip.rotation.setKeyframe(0, 45.0);
    sourceClip.opacity.setKeyframe(0, 0.75);
    sourceClip.flipH = true;
    sourceClip.blendMode = drift::BlendMode::Screen;
    sourceClip.transformX.setKeyframe(0, 100.0);
    sourceClip.transformX.setKeyframe(sourceClip.timelineDuration, 200.0);

    // Copy clip 0
    state.selectClip(track, 0);
    state.copySelection();
    QVERIFY(state.canPasteAttributes());

    QVariantMap summary = state.clipboardAttributes();
    QCOMPARE(summary.value(QStringLiteral("hasClip")).toBool(), true);
    QCOMPARE(summary.value(QStringLiteral("hasTransform")).toBool(), true);

    // Select target clips 1 and 2
    state.selectClip(track, 1);
    state.addToSelection(track, 2);
    QCOMPARE(state.selection().size(), 2);

    summary = state.clipboardAttributes();
    QCOMPARE(summary.value(QStringLiteral("targetClipCount")).toInt(), 2);

    // Initial check on Target1 and Target2: their flipH is false, blendMode is normal.
    // Copied out by value: pasteAttributes detaches the clip list, so references
    // taken here would dangle by the time the undo is checked below.
    const drift::Clip t1Before = state.project()->tracks().at(track).clips.at(1);
    const drift::Clip t2Before = state.project()->tracks().at(track).clips.at(2);
    QCOMPARE(t1Before.flipH, false);
    QCOMPARE(t2Before.flipH, false);
    QCOMPARE(t1Before.blendMode, drift::BlendMode::Normal);
    QCOMPARE(t2Before.blendMode, drift::BlendMode::Normal);

    // Paste attributes with transform only
    QVariantMap options;
    options.insert(QStringLiteral("transform"), true);
    state.pasteAttributes(options);

    // Verify both Target1 and Target2 received the transform
    const drift::Clip &t1After = state.project()->tracks().at(track).clips.at(1);
    const drift::Clip &t2After = state.project()->tracks().at(track).clips.at(2);
    QCOMPARE(t1After.flipH, true);
    QCOMPARE(t2After.flipH, true);
    QCOMPARE(t1After.blendMode, drift::BlendMode::Screen);
    QCOMPARE(t2After.blendMode, drift::BlendMode::Screen);
    QCOMPARE(t1After.transformX.keyframes().size(), 2);
    QCOMPARE(t2After.transformX.keyframes().size(), 2);

    // Verify single undo step restores BOTH targets at once!
    QVERIFY(state.undoAvailable());
    state.undo();

    const drift::Clip &t1Undone = state.project()->tracks().at(track).clips.at(1);
    const drift::Clip &t2Undone = state.project()->tracks().at(track).clips.at(2);
    QCOMPARE(t1Undone.flipH, false);
    QCOMPARE(t2Undone.flipH, false);
    QCOMPARE(t1Undone.blendMode, drift::BlendMode::Normal);
    QCOMPARE(t2Undone.blendMode, drift::BlendMode::Normal);
    QCOMPARE(t1Undone.transformX.keyframes().size(), t1Before.transformX.keyframes().size());
    QCOMPARE(t2Undone.transformX.keyframes().size(), t2Before.transformX.keyframes().size());

    // Redo restores them both
    QVERIFY(state.redoAvailable());
    state.redo();

    const drift::Clip &t1Redone = state.project()->tracks().at(track).clips.at(1);
    const drift::Clip &t2Redone = state.project()->tracks().at(track).clips.at(2);
    QCOMPARE(t1Redone.flipH, true);
    QCOMPARE(t2Redone.flipH, true);
}

// TimelineClipItem is a Repeater delegate over clipsModel() that declares `required property var
// model` and reads its clip through it. Required properties turn off the delegate's context
// object, so whether the roles still arrive is a property of QQmlDelegateModel rather than of
// anything in this repo — and getting it wrong renders every clip blank. Pinned here.
void EditorStateTest::textConvertedToSubtitleLeavesNoEmptyTrack()
{
    // 0.30 Academy: Convert to subtitle left the text's track behind, empty.
    AssetLibrary library;
    AppController state(&library);
    state.project()->tracks().clear();
    state.addTextClip(QStringLiteral("Hola a todos"), 0.0);
    QVERIFY(state.selectedTrack() >= 0);
    state.convertSelectionToSubtitle();
    int subtitles = 0;
    for (const drift::Track &track : state.project()->tracks()) {
        QVERIFY2(track.type != drift::TrackType::Text || !track.clips.isEmpty(), "an empty text track stayed");
        for (const drift::Clip &clip : track.clips)
            subtitles += clip.type == drift::ClipType::Subtitle ? 1 : 0;
    }
    QCOMPARE(subtitles, 1);
    QVERIFY(state.selectedTrack() >= 0);
    QCOMPARE(int(state.project()->tracks().at(state.selectedTrack()).type), int(drift::TrackType::Subtitle));
}

void EditorStateTest::clipsModelReportsShownInsideTheLayerBelow()
{
    // 0.30 Academy: the clip menu kept offering «Show only inside the layer below» after it was on, because
    // the timeline's model had no insideBelow; it now reads «Show whole again».
    AssetLibrary library;
    AppController state(&library);
    state.addSolidClip(QStringLiteral("#ff336699"), QStringLiteral("Box"), 400, 200);
    state.addTextClip(QStringLiteral("Hola"), 0.0);
    int textTrack = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t) {
        if (state.project()->tracks().at(t).type == drift::TrackType::Text)
            textTrack = t;
    }
    QVERIFY(textTrack >= 0);
    QVERIFY(state.showInsideLayerBelow(textTrack, 0));
    auto *model = qobject_cast<QAbstractItemModel *>(state.clipsModel(textTrack));
    QVERIFY(model);
    QCOMPARE(model->data(model->index(0, 0), TimelineClipsModel::InsideBelowRole).toBool(), true);
    state.showInsideLayerBelow(textTrack, 0);
    QCOMPARE(model->data(model->index(0, 0), TimelineClipsModel::InsideBelowRole).toBool(), false);
}

void EditorStateTest::clipsModelFeedsDelegateRequiredProperties()
{
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.notifyTracksChanged();

    auto *model = qobject_cast<QAbstractItemModel *>(state.clipsModel(0));
    QVERIFY(model);
    QCOMPARE(model->rowCount(), 2);

    QQmlEngine engine;
    engine.rootContext()->setContextProperty(QStringLiteral("clipsModel"), model);
    QQmlComponent component(&engine);
    component.setData(R"QML(
import QtQuick
Item {
    id: probeRoot
    property var names: []
    property var starts: []
    Repeater {
        model: clipsModel
        delegate: Item {
            required property int index
            required property var model
            Component.onCompleted: {
                probeRoot.names[index] = model.name
                probeRoot.starts[index] = model.start
            }
        }
    }
}
)QML", QUrl());
    QVERIFY2(component.isReady(), qPrintable(component.errorString()));
    std::unique_ptr<QObject> root(component.create());
    QVERIFY2(root, qPrintable(component.errorString()));

    const QVariantList names = root->property("names").toList();
    const QVariantList starts = root->property("starts").toList();
    QCOMPARE(names.size(), 2);
    QCOMPARE(names.at(0).toString(), QStringLiteral("Shot 0"));
    QCOMPARE(names.at(1).toString(), QStringLiteral("Shot 1"));
    QCOMPARE(starts.at(1).toDouble(), 2.0);
}

// The whole point of the model: moving one clip must not tell the others they changed, and must
// not name roles that did not move. A reset or a blanket dataChanged would re-run every
// delegate's filmstrip, waveform and fade-canvas bindings across the project.
void EditorStateTest::clipsModelNotifiesOnlyTheClipThatChanged()
{
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.notifyTracksChanged();

    auto *model = qobject_cast<QAbstractItemModel *>(state.clipsModel(0));
    QVERIFY(model);
    QSignalSpy dataSpy(model, &QAbstractItemModel::dataChanged);
    QSignalSpy resetSpy(model, &QAbstractItemModel::modelReset);

    state.project()->tracks()[0].clips[1].timelineStart = drift::secondsToUs(3.0);
    state.notifyTracksChanged();

    QCOMPARE(resetSpy.count(), 0);
    QCOMPARE(dataSpy.count(), 1);
    const QList<QVariant> args = dataSpy.takeFirst();
    QCOMPARE(args.at(0).toModelIndex().row(), 1);
    QCOMPARE(args.at(1).toModelIndex().row(), 1);
    const QList<int> roles = args.at(2).value<QList<int>>();
    QCOMPARE(roles, QList<int>{TimelineClipsModel::StartRole});
}

// Adding or removing a clip must leave every other delegate on the track standing.
void EditorStateTest::clipsModelInsertsAndRemovesWithoutReset()
{
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.notifyTracksChanged();

    auto *model = qobject_cast<QAbstractItemModel *>(state.clipsModel(0));
    QVERIFY(model);
    QSignalSpy resetSpy(model, &QAbstractItemModel::modelReset);
    QSignalSpy insertSpy(model, &QAbstractItemModel::rowsInserted);
    QSignalSpy removeSpy(model, &QAbstractItemModel::rowsRemoved);

    drift::Clip extra = state.project()->tracks().at(0).clips.at(0);
    extra.id = QStringLiteral("clip-mid");
    state.project()->tracks()[0].clips.insert(1, extra);
    state.notifyTracksChanged();
    QCOMPARE(resetSpy.count(), 0);
    QCOMPARE(insertSpy.count(), 1);
    QCOMPARE(insertSpy.at(0).at(1).toInt(), 1);
    QCOMPARE(model->rowCount(), 3);
    QCOMPARE(model->index(1, 0).data(TimelineClipsModel::IdRole).toString(), QStringLiteral("clip-mid"));

    state.project()->tracks()[0].clips.removeAt(0);
    state.notifyTracksChanged();
    QCOMPARE(resetSpy.count(), 0);
    QCOMPARE(removeSpy.count(), 1);
    QCOMPARE(removeSpy.at(0).at(1).toInt(), 0);
    QCOMPARE(model->rowCount(), 2);
    QCOMPARE(model->index(0, 0).data(TimelineClipsModel::IdRole).toString(), QStringLiteral("clip-mid"));

    // A reorder cannot be expressed as inserts and removes around fixed rows.
    auto &clips = state.project()->tracks()[0].clips;
    clips.swapItemsAt(0, 1);
    state.notifyTracksChanged();
    QCOMPARE(resetSpy.count(), 1);
}

void EditorStateTest::clipsModelDerivesGapsAndOverlaps()
{
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.project()->tracks()[0].clips[1].timelineStart = drift::secondsToUs(3.0);
    state.notifyTracksChanged();

    auto *model = qobject_cast<TimelineClipsModel *>(state.clipsModel(0));
    QVERIFY(model);
    QCOMPARE(model->decorations().gaps.size(), 1);
    QCOMPARE(model->decorations().gaps.at(0).start, 2.0);
    QCOMPARE(model->decorations().gaps.at(0).end, 3.0);
    QVERIFY(model->decorations().transitions.isEmpty());

    QSignalSpy decorationsSpy(model, &TimelineClipsModel::decorationsChanged);
    state.project()->tracks()[0].clips[1].timelineStart = drift::secondsToUs(1.5);
    state.notifyTracksChanged();
    QCOMPARE(decorationsSpy.count(), 1);
    QVERIFY(model->decorations().gaps.isEmpty());
    QCOMPARE(model->decorations().transitions.size(), 1);
    const TimelineClipsModel::TransitionRegion region = model->decorations().transitions.at(0);
    QCOMPARE(region.leftClip, 0);
    QCOMPARE(region.start, 1.5);
    QCOMPARE(region.end, 2.0);
    QVERIFY(!region.hasTransition);

    // An edit that leaves the decorations as they were must not re-announce them.
    state.project()->tracks()[0].clips[1].name = QStringLiteral("Renamed");
    state.notifyTracksChanged();
    QCOMPARE(decorationsSpy.count(), 1);
}

void EditorStateTest::timelineLayoutCullsTilesAndHits()
{
    using namespace timelinelayout;
    const QRectF rect = clipRect(2.0, 3.0, 100.0, 60.0, 1.5, 24.0);
    QCOMPARE(rect, QRectF(201.5, 1.5, 297.0, 57.0));
    // Floored to the minimum width at a low zoom.
    QCOMPARE(clipRect(0.0, 0.01, 10.0, 60.0, 1.5, 24.0).width(), 24.0);

    const Window window = contentWindow(1000.0, 800.0);
    QCOMPARE(window.left, 512.0);
    QCOMPARE(window.right, 2560.0);
    // Scrolling inside a chunk leaves the window alone.
    QCOMPARE(contentWindow(1100.0, 800.0), window);

    // A body 10 000 px wide showing source 10..20 s of a 100 s file: only tiles near the window.
    const TileGrid grid = tileGrid(0.0, 10000.0, 10.0, 20.0, 100.0, window);
    QVERIFY(grid.sourceMapped);
    QCOMPARE(grid.pxPerSourceSec, 1000.0);
    QCOMPARE(grid.stripOriginX, -10000.0);
    QCOMPARE(grid.firstTile, int(std::floor((512.0 + 10000.0) / 120.0)));
    QCOMPARE(grid.lastTile, int(std::floor((2560.0 + 10000.0) / 120.0)));
    QCOMPARE(frameForTile(grid, grid.firstTile, 100.0, 8), 0);
    // 0.12 s per tile rounds down past the finest level, which clamps.
    QCOMPARE(tileLevel(grid), -3);

    const Span span = waveformSpan(400.0, 5000.0, window);
    QCOMPARE(span.left, 112.0);
    QCOMPARE(span.width, 2048.0);

    const QRectF clip(100.0, 0.0, 200.0, 40.0);
    QCOMPARE(hitZone(clip, {200.0, 20.0}, 14.0, 10.0), Zone::Body);
    QCOMPARE(hitZone(clip, {105.0, 20.0}, 14.0, 10.0), Zone::Hover);
    QCOMPARE(hitZone(clip, {95.0, 20.0}, 14.0, 10.0), Zone::Hover);
    QCOMPARE(hitZone(clip, {80.0, 20.0}, 14.0, 10.0), Zone::None);
}

// The QML overlay exists only for the clips that need trim handles: the selected ones.
void EditorStateTest::trackItemOverlaysFollowSelection()
{
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.notifyTracksChanged();

    TimelineViewState view;
    TimelineTrackItem item;
    item.setViewState(&view);
    item.setEditor(&state);
    item.setClipsModel(state.clipsModel(0));
    item.setTrackIndex(0);

    QAbstractItemModel *active = item.activeClips();
    QCOMPARE(active->rowCount(), 0);

    state.selectClip(0, 1);
    QCOMPARE(active->rowCount(), 1);
    QCOMPARE(active->index(0, 0).data(ActiveClipsModel::SourceIndexRole).toInt(), 1);

    // A clip inserted ahead of it shifts the index the overlay addresses it by.
    QSignalSpy changed(active, &QAbstractItemModel::dataChanged);
    drift::Clip extra = state.project()->tracks().at(0).clips.at(0);
    extra.id = QStringLiteral("clip-head");
    state.project()->tracks()[0].clips.prepend(extra);
    state.notifyTracksChanged();
    QVERIFY(changed.count() > 0);
    QCOMPARE(active->rowCount(), 1);
    const QString activeId = active->index(0, 0).data(TimelineClipsModel::IdRole).toString();
    const int sourceIndex = active->index(0, 0).data(ActiveClipsModel::SourceIndexRole).toInt();
    QCOMPARE(state.project()->tracks().at(0).clips.at(sourceIndex).id, activeId);
}

// The clips are drawn, not items, so a screen reader only finds them through the track item's
// accessible interface: one button per drawn clip, named and selectable like the old delegates.
void EditorStateTest::trackItemExposesDrawnClipsToAccessibility()
{
    struct PolishableTrackItem : TimelineTrackItem
    {
        using TimelineTrackItem::updatePolish;
    };

    TimelineTrackItem::installAccessibility();
    AssetLibrary library;
    TestController state(&library);
    appendTwoVideoClips(*state.project());
    state.notifyTracksChanged();

    TimelineViewState view;
    view.setPxPerSecond(100.0);
    view.setViewX(0.0);
    view.setViewW(1000.0);
    PolishableTrackItem item;
    item.setSize(QSizeF(1000.0, 40.0));
    item.setViewState(&view);
    item.setEditor(&state);
    item.setClipsModel(state.clipsModel(0));
    item.setTrackIndex(0);
    item.updatePolish();

    QAccessibleInterface *track = QAccessible::queryAccessibleInterface(&item);
    QVERIFY(track);
    QCOMPARE(track->childCount(), 2);
    QAccessibleInterface *second = track->child(1);
    QVERIFY(second);
    QCOMPARE(second->role(), QAccessible::Button);
    QCOMPARE(second->text(QAccessible::Name), QStringLiteral("Shot 1, track 1"));
    QCOMPARE(track->indexOfChild(second), 1);
    QVERIFY(!second->state().selected);

    QAccessibleActionInterface *action = second->actionInterface();
    QVERIFY(action);
    action->doAction(QAccessibleActionInterface::pressAction());
    QVERIFY(state.selectionContains(0, 1));
    QVERIFY(second->state().selected);
}

// tracks() is the panel's layout data and nothing more. Everything an inspector opens has to
// keep coming through clipAt(), which is the map the MCP tools and every inspector read.
void EditorStateTest::tracksCarriesLayoutOnlyWhileClipAtStaysFull()
{
    AssetLibrary library;
    AppController state(&library);
    appendTwoVideoClips(*state.project());

    const QVariantMap layoutClip = state.tracks().at(0).toMap()
                                       .value(QStringLiteral("clips")).toList().at(0).toMap();
    QCOMPARE(layoutClip.keys(), (QStringList{QStringLiteral("duration"), QStringLiteral("id"),
                                             QStringLiteral("name"), QStringLiteral("start")}));

    const QVariantMap fullClip = state.clipAt(0, 0);
    for (const char *key : {"textStyle", "shapeStyle", "mask", "keyframes", "assetIndex",
                            "orientation", "stabilizeMode", "animIn", "volume"})
        QVERIFY2(fullClip.contains(QLatin1String(key)), key);
}


// A follower pair behind the fixture's linked clip, so ripple has something to move on both tracks.
static void appendFollowerPair(drift::Project &project)
{
    for (int t = 0; t < 2; ++t) {
        drift::Clip follower = project.tracks().at(t).clips.at(0);
        follower.id = t == 0 ? QStringLiteral("follow-video") : QStringLiteral("follow-audio");
        follower.linkId = QStringLiteral("link-2");
        follower.timelineStart = drift::secondsToUs(4.0);
        follower.timelineDuration = drift::secondsToUs(2.0);
        follower.srcIn = 0;
        follower.srcOut = drift::secondsToUs(2.0);
        project.tracks()[t].clips.append(follower);
    }
}

void EditorStateTest::splitLeftKeepsLinkedAudioInSync()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    state.setRippleEnabled(true);

    state.splitClipLeftAt(0, 0, 1.0);
    const drift::Project &p = *state.project();
    for (int t = 0; t < 2; ++t) {
        const drift::Clip &kept = p.tracks().at(t).clips.at(0);
        QCOMPARE(kept.id, t == 0 ? QStringLiteral("clip-video") : QStringLiteral("clip-audio"));
        QCOMPARE(kept.timelineStart, 0);
        QCOMPARE(kept.timelineDuration, drift::secondsToUs(3.0));
        QCOMPARE(kept.srcIn, drift::secondsToUs(1.0));
        QCOMPARE(kept.linkId, QStringLiteral("link-1"));
        QCOMPARE(p.tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(3.0));
    }

    state.undo();
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineDuration, drift::secondsToUs(4.0));
        QCOMPARE(state.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    }
}

void EditorStateTest::splitRightKeepsLinkedAudioInSync()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    state.setRippleEnabled(true);

    state.splitClipRightAt(1, 0, 3.0);
    const drift::Project &p = *state.project();
    for (int t = 0; t < 2; ++t) {
        const drift::Clip &kept = p.tracks().at(t).clips.at(0);
        QCOMPARE(kept.timelineDuration, drift::secondsToUs(3.0));
        QCOMPARE(kept.srcOut, drift::secondsToUs(3.0));
        QCOMPARE(p.tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(3.0));
    }

    // Without ripple nothing behind the cut moves.
    state.undo();
    state.setRippleEnabled(false);
    state.splitClipRightAt(0, 0, 3.0);
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineDuration, drift::secondsToUs(3.0));
        QCOMPARE(state.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    }
}

// #249: dragging a clip edge with "Close gaps when trimming" on used to leave the gap behind.
void EditorStateTest::edgeTrimRipplesFollowers()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    state.setRippleEnabled(true);

    const QVariantMap preview = state.previewTrimRight(0, 0, 3.0);
    QCOMPARE(preview.value(QStringLiteral("rippleDelta")).toDouble(), -1.0);
    QStringList previewIds = preview.value(QStringLiteral("rippleIds")).toStringList();
    previewIds.sort();
    QCOMPARE(previewIds, (QStringList{QStringLiteral("follow-audio"), QStringLiteral("follow-video")}));

    state.trimClipRight(0, 0, 3.0);
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineDuration, drift::secondsToUs(3.0));
        QCOMPARE(state.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(3.0));
    }

    // Extending pushes the followers back out instead of stopping at them.
    state.trimClipRight(0, 0, 4.0);
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineDuration, drift::secondsToUs(4.0));
        QCOMPARE(state.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    }

    // The left edge stays put and the clip's content slides under it.
    state.trimClipLeft(1, 0, 1.0);
    for (int t = 0; t < 2; ++t) {
        const drift::Clip &kept = state.project()->tracks().at(t).clips.at(0);
        QCOMPARE(kept.timelineStart, 0);
        QCOMPARE(kept.timelineDuration, drift::secondsToUs(3.0));
        QCOMPARE(kept.srcIn, drift::secondsToUs(1.0));
        QCOMPARE(state.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(3.0));
    }

    // Without ripple the trim leaves the gap, as before.
    AppController plain(&library);
    appendLinkedVideoAudioPair(*plain.project());
    appendFollowerPair(*plain.project());
    plain.setRippleEnabled(false);
    QVERIFY(plain.previewTrimRight(0, 0, 3.0).value(QStringLiteral("rippleIds")).toStringList().isEmpty());
    plain.trimClipRight(0, 0, 3.0);
    plain.trimClipLeft(0, 0, 1.0);
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(plain.project()->tracks().at(t).clips.at(0).timelineStart, drift::secondsToUs(1.0));
        QCOMPARE(plain.project()->tracks().at(t).clips.at(1).timelineStart, drift::secondsToUs(4.0));
    }
}

// Deleting a split piece with "Close gaps when trimming" on used to leave the hole (Jorge, 2026-10-18).
void EditorStateTest::deleteRipplesFollowers()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    state.setRippleEnabled(true);

    // The video and its linked audio go together, and both tracks close up once.
    state.selectClip(0, 0);
    state.deleteSelectedClip();
    for (int t = 0; t < 2; ++t) {
        QCOMPARE(state.project()->tracks().at(t).clips.size(), 1);
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineStart, 0);
    }

    // Without ripple the followers stay where they were.
    state.undo();
    state.setRippleEnabled(false);
    state.selectClip(0, 0);
    state.deleteSelectedClip();
    for (int t = 0; t < 2; ++t)
        QCOMPARE(state.project()->tracks().at(t).clips.at(0).timelineStart, drift::secondsToUs(4.0));
}

// A piece of the talk deleted or shortened with "Close gaps" on: the titles and sounds of the other rows keep their
// phrase, and music laid in pieces does not pile up (found with a 27 min video, 0.34).
void EditorStateTest::rippleKeepsTitlesOnTheirPhrase()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    const auto row = [&](drift::TrackType type, drift::ClipType clipType, const QList<QPair<double, double>> &spans) {
        drift::Track track{.type = type};
        for (const auto &span : spans) {
            drift::Clip clip;
            clip.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
            clip.type = clipType;
            clip.timelineStart = drift::secondsToUs(span.first);
            clip.timelineDuration = drift::secondsToUs(span.second);
            clip.srcOut = clip.timelineDuration;
            track.clips.append(clip);
        }
        state.project()->tracks().append(track);
    };
    row(drift::TrackType::Text, drift::ClipType::Text, {{1.0, 1.0}, {4.5, 1.0}});
    row(drift::TrackType::Audio, drift::ClipType::Audio, {{0.0, 3.0}, {3.0, 3.0}});
    state.setRippleEnabled(true);
    const auto start = [&](int t, int i) {
        return drift::usToSeconds(std::as_const(*state.project()).tracks().at(t).clips.at(i).timelineStart);
    };

    // Deleting the first 4 s: the title at 4.5 goes with its phrase to 0.5, behind the one that lost its own.
    state.selectClip(0, 0);
    state.deleteSelectedClip();
    QCOMPARE(start(0, 0), 0.0);
    QCOMPARE(start(2, 0), 0.0);
    QCOMPARE(start(2, 1), 1.0);
    QCOMPARE(start(3, 1), 3.0); // the second piece of music stays after the first
    state.undo();
    QCOMPARE(start(2, 1), 4.5);

    // Cutting what is right of 3 s takes 1 s out; dropping what is left of 1 s, another.
    state.splitClipRightAt(0, 0, 3.0);
    QCOMPARE(start(2, 0), 1.0);
    QCOMPARE(start(2, 1), 3.5);
    QCOMPARE(start(3, 1), 3.0);
    state.undo();

    // The same with the edge dragged, and back out again.
    state.beginPreviewDrag();
    state.beginTrimGesture(0, 0, 1);
    state.commitTrim(0, 0, 1, 2.0);
    QCOMPARE(start(0, 1), 2.0);
    QCOMPARE(start(2, 1), 2.5);
    state.beginPreviewDrag();
    state.beginTrimGesture(0, 0, 1);
    state.commitTrim(0, 0, 1, 4.0);
    QCOMPARE(start(2, 1), 4.5);
    QCOMPARE(start(3, 1), 3.0);

    // A title deleted on its own row moves nothing else.
    state.selectClip(2, 0);
    state.deleteSelectedClip();
    QCOMPARE(start(0, 1), 4.0);
    QCOMPARE(start(3, 1), 3.0);
}

// CapCut's magnet: with "Close gaps" on, a clip dragged past the next one goes in after it and the
// video track closes up; its linked audio follows (Jorge, 2026-10-18).
void EditorStateTest::moveWithRippleClosesTheTrack()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());
    appendFollowerPair(*state.project());
    state.setRippleEnabled(true);

    // Video 0-4 dragged to 3.5: its middle (5.5) passes the follower's (5), so the follower goes
    // first at 0-2 and the video after it at 2-6.
    state.moveClip(0, 0, 3.5);
    const drift::Project &p = *state.project();
    QCOMPARE(p.tracks().at(0).clips.at(1).timelineStart, 0);
    QCOMPARE(p.tracks().at(0).clips.at(0).timelineStart, drift::secondsToUs(2.0));
    for (const drift::Clip &clip : p.tracks().at(1).clips) {
        if (clip.id == QStringLiteral("clip-audio"))
            QCOMPARE(clip.timelineStart, drift::secondsToUs(2.0));
        if (clip.id == QStringLiteral("follow-audio"))
            QCOMPARE(clip.timelineStart, 0);
    }

    state.undo();
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).timelineStart, 0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(1).timelineStart, drift::secondsToUs(4.0));
}

// #249: a fixed 150 ms pull was under a pixel when zoomed out, so snapping looked switched off.
void EditorStateTest::snapRadiusFollowsZoom()
{
    AssetLibrary library;
    AppController state(&library);
    appendLinkedVideoAudioPair(*state.project());

    QCOMPARE(state.snapTime(4.125), 4.0);
    state.setSnapRadius(8.0, 1000.0); // 8 ms
    QCOMPARE(state.snapTime(4.125), 4.125);
    state.setSnapRadius(8.0, 10.0); // 800 ms
    QCOMPARE(state.snapTime(4.5), 4.0);
}

void EditorStateTest::splitLeftRightKeepOuterFades()
{
    AssetLibrary library;
    AppController state(&library);
    state.addAdjustmentClip(0.0, 10.0);
    state.project()->tracks()[0].clips[0].fadeInUs = drift::secondsToUs(1.0);
    state.project()->tracks()[0].clips[0].fadeOutUs = drift::secondsToUs(2.0);

    // A trim keeps the fade on the edge that moved, like dragging that edge would.
    state.splitClipLeftAt(0, 0, 4.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeInUs, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeOutUs, drift::secondsToUs(2.0));
    state.undo();
    state.splitClipRightAt(0, 0, 4.0);
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeInUs, drift::secondsToUs(1.0));
    QCOMPARE(state.project()->tracks().at(0).clips.at(0).fadeOutUs, drift::secondsToUs(2.0));
}

void EditorStateTest::audioTrackTakesTransitions()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTrack(QStringLiteral("audio"));
    int audio = -1;
    for (int t = 0; t < state.project()->tracks().size(); ++t)
        if (state.project()->tracks().at(t).type == drift::TrackType::Audio)
            audio = t;
    QVERIFY(audio >= 0);
    for (int i = 0; i < 2; ++i) {
        drift::Clip c;
        c.id = QStringLiteral("a%1").arg(i);
        c.type = drift::ClipType::Audio;
        c.timelineStart = drift::secondsToUs(2.0 * i);
        c.timelineDuration = drift::secondsToUs(2.0);
        c.srcOut = c.timelineDuration;
        state.project()->tracks()[audio].clips.append(c);
    }
    state.addTransition(audio, 0, QStringLiteral("crossfade"), 0.4);
    QCOMPARE(state.project()->tracks().at(audio).transitions.size(), 1);
    // Clips pulled apart lose it, as on any other track.
    state.project()->tracks()[audio].clips[1].timelineStart = drift::secondsToUs(3.0);
    state.addTextClip(QStringLiteral("x"), 0.0); // any edit runs finishEdit
    QCOMPARE(state.project()->tracks().at(audio).transitions.size(), 0);
}

void EditorStateTest::videoTransitionMirrorsToLinkedAudio()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTrack(QStringLiteral("audio"));
    drift::Project &p = *state.project();
    int vt = -1, at = -1;
    for (int t = 0; t < p.tracks().size(); ++t)
        (p.tracks().at(t).type == drift::TrackType::Audio ? at : vt) = t;
    QVERIFY(vt >= 0 && at >= 0);
    for (int i = 0; i < 2; ++i) {
        drift::Clip v;
        v.id = QStringLiteral("v%1").arg(i);
        v.linkId = QStringLiteral("link-%1").arg(i);
        v.type = drift::ClipType::Video;
        v.suppressEmbeddedAudio = true;
        v.timelineStart = drift::secondsToUs(2.0 * i);
        v.timelineDuration = drift::secondsToUs(2.0);
        v.srcOut = v.timelineDuration;
        drift::Clip a = v;
        a.id = QStringLiteral("a%1").arg(i);
        a.type = drift::ClipType::Audio;
        a.suppressEmbeddedAudio = false;
        p.tracks()[vt].clips.append(v);
        p.tracks()[at].clips.append(a);
    }
    state.addTransition(vt, 0, QStringLiteral("crossfade"), 0.6);
    QCOMPARE(state.project()->tracks().at(at).transitions.size(), 1);
    QCOMPARE(state.project()->tracks().at(at).transitions.at(0).fromClipId, QStringLiteral("a0"));
    QCOMPARE(state.project()->tracks().at(at).transitions.at(0).durationUs, drift::secondsToUs(0.6));

    const QString id = state.project()->tracks().at(vt).transitions.at(0).id;
    state.setTransitionDuration(vt, id, 0.3);
    QCOMPARE(state.project()->tracks().at(at).transitions.at(0).durationUs, drift::secondsToUs(0.3));
    state.removeTransition(vt, id);
    QCOMPARE(state.project()->tracks().at(at).transitions.size(), 0);
    state.undo();
    QCOMPARE(state.project()->tracks().at(at).transitions.size(), 1);

    // Opting out leaves the audio alone.
    state.removeTransition(vt, id);
    state.addTransition(vt, 0, QStringLiteral("crossfade"), 0.5, false);
    QCOMPARE(state.project()->tracks().at(vt).transitions.size(), 1);
    QCOMPARE(state.project()->tracks().at(at).transitions.size(), 0);
}

// Edit › Find and replace: the options narrow the matches, Replace all is one undo step, the
// per-letter styles stay on their letters and a single match can be replaced alone.
void EditorStateTest::findAndReplaceInTexts()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Hola mundo, hola holanda"), 0.0);
    const QString idA = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    state.patchTextRuns(state.selectedTrack(), state.selectedClip(), 5, 10,
                        QVariantMap{{QStringLiteral("color"), QStringLiteral("#ff0000")}});
    state.addTextClip(QStringLiteral("HOLA hola"), 10.0);
    const QString idB = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    const auto clipById = [&](const QString &id) -> const drift::Clip * {
        for (const drift::Track &track : state.project()->tracks())
            for (const drift::Clip &clip : track.clips)
                if (clip.id == id)
                    return &clip;
        return nullptr;
    };
    QVERIFY(clipById(idA) && clipById(idB));
    QCOMPARE(clipById(idA)->textContent, QStringLiteral("Hola mundo, hola holanda"));
    QVERIFY(drift::textRunAt(clipById(idA)->textStyle.runs, 5));

    const auto opts = [](bool matchCase, bool wholeWord) {
        return QVariantMap{{QStringLiteral("matchCase"), matchCase}, {QStringLiteral("wholeWord"), wholeWord}};
    };
    const QString needle = QStringLiteral("hola");
    QCOMPARE(state.findInTexts(needle, opts(false, false)).size(), 5);
    QCOMPARE(state.findInTexts(needle, opts(true, false)).size(), 3);
    QCOMPARE(state.findInTexts(needle, opts(false, true)).size(), 4);
    QCOMPARE(state.findInTexts(needle, opts(true, true)).size(), 2);
    QVERIFY(state.findInTexts(QString(), opts(false, false)).isEmpty());
    QVERIFY(state.findInTexts(needle, QVariantMap{{QStringLiteral("scope"), QStringLiteral("subtitles")}}).isEmpty());

    const QVariantMap first = state.findInTexts(needle, opts(false, true)).first().toMap();
    QCOMPARE(first.value(QStringLiteral("cue")).toInt(), -1);
    QCOMPARE(first.value(QStringLiteral("start")).toInt(), 0);
    QCOMPARE(first.value(QStringLiteral("length")).toInt(), 4);
    QCOMPARE(first.value(QStringLiteral("match")).toString(), QStringLiteral("Hola"));
    QCOMPARE(first.value(QStringLiteral("kind")).toString(), QStringLiteral("text"));

    // Replace all, longer than what it replaces: "mundo" keeps its colour, one letter further on.
    QCOMPARE(state.replaceInTexts(needle, QStringLiteral("adiós"), opts(false, true), QVariantList{}), 4);
    QVERIFY(state.undoAvailable());
    QCOMPARE(clipById(idA)->textContent, QStringLiteral("adiós mundo, adiós holanda"));
    QCOMPARE(clipById(idB)->textContent, QStringLiteral("adiós adiós"));
    const drift::TextRun *mundo = drift::textRunAt(clipById(idA)->textStyle.runs, 6);
    QVERIFY(mundo && mundo->colorEnabled);
    QCOMPARE(mundo->start, 6);
    QCOMPARE(mundo->end, 11);
    QVERIFY(!drift::textRunAt(clipById(idA)->textStyle.runs, 5));
    QVERIFY(state.findInTexts(needle, opts(false, true)).isEmpty());

    // One undo puts every text back, the colour on its old letters.
    state.undo();
    QCOMPARE(clipById(idA)->textContent, QStringLiteral("Hola mundo, hola holanda"));
    QCOMPARE(clipById(idB)->textContent, QStringLiteral("HOLA hola"));
    const drift::TextRun *back = drift::textRunAt(clipById(idA)->textStyle.runs, 5);
    QVERIFY(back && back->start == 5 && back->end == 10);

    // Replace: only the match handed over.
    QVariantMap pick;
    for (const QVariant &value : state.findInTexts(needle, opts(true, true))) {
        const QVariantMap m = value.toMap();
        if (clipById(idB) == &state.project()->tracks().at(m.value(QStringLiteral("track")).toInt())
                                  .clips.at(m.value(QStringLiteral("clip")).toInt()))
            pick = m;
    }
    QVERIFY(!pick.isEmpty());
    QCOMPARE(state.replaceInTexts(needle, QStringLiteral("chau"), opts(true, true), QVariantList{QVariant(pick)}), 1);
    QCOMPARE(clipById(idB)->textContent, QStringLiteral("HOLA chau"));
    QCOMPARE(clipById(idA)->textContent, QStringLiteral("Hola mundo, hola holanda"));
    // Nothing found: no undo step, so the next undo still takes the "chau" back.
    QCOMPARE(state.replaceInTexts(QStringLiteral("zzz"), QStringLiteral("y"), QVariantMap{}, QVariantList{}), 0);
    state.undo();
    QCOMPARE(clipById(idB)->textContent, QStringLiteral("HOLA hola"));
}

void EditorStateTest::findAndReplaceInSubtitleCues()
{
    AssetLibrary library;
    AppController state(&library);
    appendSubtitleLane(*state.project());
    // The first two captions were aligned word by word.
    state.project()->tracks()[0].clips[0].subtitleCues[0].wordEndsUs = {drift::secondsToUs(0.4),
                                                                         drift::secondsToUs(0.9)};
    state.project()->tracks()[0].clips[1].subtitleCues[0].wordEndsUs = {drift::secondsToUs(0.4),
                                                                             drift::secondsToUs(0.9)};

    const QVariantMap subtitles{{QStringLiteral("scope"), QStringLiteral("subtitles")}};
    const QVariantList found = state.findInTexts(QStringLiteral("CUE"), subtitles);
    QCOMPARE(found.size(), 3);
    const QVariantMap second = found.at(1).toMap();
    QCOMPARE(second.value(QStringLiteral("cue")).toInt(), 0);
    QCOMPARE(second.value(QStringLiteral("kind")).toString(), QStringLiteral("subtitle"));
    QCOMPARE(second.value(QStringLiteral("seconds")).toDouble(), 5.0);
    QVERIFY(state.findInTexts(QStringLiteral("cue"), QVariantMap{{QStringLiteral("scope"), QStringLiteral("texts")}})
                .isEmpty());

    // Same number of words: the timings still fit and stay.
    QCOMPARE(state.replaceInTexts(QStringLiteral("cue"), QStringLiteral("line"), subtitles, QVariantList{}), 3);
    const auto cue = [&](int clip) -> const drift::SubtitleCue & {
        return state.project()->tracks().at(0).clips.at(clip).subtitleCues.at(0);
    };
    QCOMPARE(cue(0).text, QStringLiteral("line 0"));
    QCOMPARE(cue(2).text, QStringLiteral("line 2"));
    QCOMPARE(cue(0).wordEndsUs.size(), 2);

    // A different number of words: the timings are carried over word by word (realignWordEnds), one
    // per new word, so the karaoke keeps following the voice.
    QCOMPARE(state.replaceInTexts(QStringLiteral("line 1"), QStringLiteral("one more line"), subtitles, QVariantList{}), 1);
    QCOMPARE(cue(1).text, QStringLiteral("one more line"));
    QCOMPARE(cue(1).wordEndsUs.size(), 3);

    state.undo();
    QCOMPARE(cue(1).text, QStringLiteral("line 1"));
    // Replace all was one step: one more undo brings every caption back.
    state.undo();
    QCOMPARE(cue(0).text, QStringLiteral("cue 0"));
    QCOMPARE(cue(2).text, QStringLiteral("cue 2"));
    QCOMPARE(cue(1).text, QStringLiteral("cue 1"));
    QCOMPARE(cue(1).wordEndsUs.size(), 2);
}

// A shape as another clip's mask (0.26): the clip takes it as its alpha matte; "stuck" parents the
// shape to the clip, "fixed" leaves it on screen; switching between the two is one undo step each.
void EditorStateTest::penDrawsTheShapeLayerLive()
{
    // After Effects' Pen (0.26, Jorge): the layer is on the timeline from the first click, an open
    // path is kept with a stroke, the box fits the path, and the whole drawing undoes at once.
    AssetLibrary library;
    AppController state(&library);
    const auto count = [&] {
        int n = 0;
        for (const drift::Track &track : state.project()->tracks())
            n += int(track.clips.size());
        return n;
    };
    const int before = count();
    const QString id = state.beginPenShape(QString());
    QVERIFY(!id.isEmpty());
    QCOMPARE(state.penShapeClipId(), id);
    QCOMPARE(count(), before + 1);
    const auto vertex = [](double x, double y) {
        return QVariantMap{{QStringLiteral("x"), x}, {QStringLiteral("y"), y}, {QStringLiteral("ix"), x},
                           {QStringLiteral("iy"), y}, {QStringLiteral("ox"), x}, {QStringLiteral("oy"), y}};
    };
    // Canvas fractions while drawing: a line from a quarter to three quarters across.
    QVariantList points{vertex(0.25, 0.5)};
    state.setShapePathPoints(state.selectedTrack(), state.selectedClip(),
                             {QVariantMap{{QStringLiteral("closed"), false}, {QStringLiteral("points"), points}}});
    points.append(vertex(0.75, 0.25));
    state.setShapePathPoints(state.selectedTrack(), state.selectedClip(),
                             {QVariantMap{{QStringLiteral("closed"), false}, {QStringLiteral("points"), points}}});
    state.finishPenShape(true);
    QVERIFY(state.penShapeClipId().isEmpty());
    QCOMPARE(count(), before + 1);
    const drift::Clip &clip = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip());
    QCOMPARE(clip.id, id);
    const double W = state.project()->width();
    const double H = state.project()->height();
    QVERIFY(std::abs(clip.transformX.evaluateAt(0) - 0.25 * W) < 2.0);
    QVERIFY(std::abs(clip.transformW.evaluateAt(0) - 0.5 * W) < 2.0);
    QVERIFY(std::abs(clip.transformY.evaluateAt(0) - 0.25 * H) < 2.0);
    bool stroked = false;
    for (const drift::TextShadingLayer &layer : clip.shapeStyle.layers)
        stroked = stroked || (layer.enabled && layer.kind == drift::TextLayerKind::Stroke && layer.width > 0.0);
    QVERIFY(stroked);
    state.undo();
    QCOMPARE(count(), before);

    // Taken back: nothing stays.
    state.beginPenShape(QString());
    state.finishPenShape(false);
    QCOMPARE(count(), before);

    // Pucker & Bloat is a keyable operator that changes the pixels.
    drift::ShapeStyle style;
    const quint64 plain = drift::shapeStyleHash(style);
    QVERIFY(drift::setShapeStyleScalar(style, QStringLiteral("puckerBloat"), 60.0));
    QCOMPARE(style.puckerBloat, 60.0);
    QVERIFY(drift::shapeStyleHash(style) != plain);
    QVERIFY(drift::shapeKeyframeProperties(style).contains(QStringLiteral("puckerBloat")));
}

void EditorStateTest::gradientHandlesAndToolPaintOptions()
{
    // Fill Options (0.29): a gradient chosen for the tools bar paints the next shape drawn.
    AssetLibrary library;
    AppController state(&library);
    QVERIFY(state.preview());
    const QVariantMap gradient{{QStringLiteral("kind"), QStringLiteral("radial")},
                               {QStringLiteral("stops"), QVariantList{
                                    QVariantMap{{QStringLiteral("pos"), 0.0}, {QStringLiteral("color"), QStringLiteral("#ffffffff")}},
                                    QVariantMap{{QStringLiteral("pos"), 1.0}, {QStringLiteral("color"), QStringLiteral("#ff0000ff")}}}}};
    state.preview()->setToolFillOptions(QVariantMap{
        {QStringLiteral("opacity"), 0.5},
        {QStringLiteral("paint"), QVariantMap{{QStringLiteral("kind"), QStringLiteral("gradient")},
                                             {QStringLiteral("gradient"), gradient}}}});
    state.addDrawnShape(QStringLiteral("rectangle"), 100, 100, 200, 200, QStringLiteral("#ffffffff"),
                        QStringLiteral("none"), 0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    QVERIFY(t >= 0 && c >= 0);
    const drift::Clip &clip = state.project()->tracks().at(t).clips.at(c);
    const drift::TextShadingLayer *fill =
        drift::firstTextLayerOfKind(clip.shapeStyle.layers, drift::TextLayerKind::Fill, true);
    QVERIFY(fill);
    QCOMPARE(fill->paint.kind, drift::TextPaintKind::Gradient);
    QCOMPARE(fill->paint.gradient.kind, drift::TextGradientKind::Radial);
    QCOMPARE(fill->opacity, 0.5);

    // Its handles read back, and a drag of them is one undo step that lands where it was dropped.
    QVariantMap h = state.gradientHandles(t, c);
    QCOMPARE(h.value(QStringLiteral("layerId")).toString(), fill->id);
    QCOMPARE(h.value(QStringLiteral("kind")).toString(), QStringLiteral("radial"));
    state.beginPreviewDrag(QStringLiteral("Move gradient"));
    state.previewGradientHandles(t, c, fill->id, 0.25, 0.3, 0.6, 0.3);
    state.commitPreviewDrag();
    h = state.gradientHandles(t, c);
    QVERIFY(std::abs(h.value(QStringLiteral("x0")).toDouble() - 0.25) < 1e-6);
    QVERIFY(std::abs(h.value(QStringLiteral("y0")).toDouble() - 0.3) < 1e-6);
    QVERIFY(std::abs(h.value(QStringLiteral("x1")).toDouble() - 0.6) < 1e-6);
    QVERIFY(std::abs(h.value(QStringLiteral("y1")).toDouble() - 0.3) < 1e-6);
    state.undo();
    h = state.gradientHandles(t, c);
    QVERIFY(std::abs(h.value(QStringLiteral("x0")).toDouble() - 0.5) < 1e-6);
}

void EditorStateTest::motionToolsReverseMirrorsPickedKeys()
{
    // Motion Tools › Reverse (0.29, After Effects' Time-Reverse Keyframes): the picked keys trade
    // places end for end within their span, and a Hold moves with its stretch.
    AssetLibrary library;
    AppController state(&library);
    state.addDrawnShape(QStringLiteral("rectangle"), 100, 100, 200, 200, QStringLiteral("#ff0000"),
                        QStringLiteral("none"), 0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const double start = drift::usToSeconds(state.project()->tracks().at(t).clips.at(c).timelineStart);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 0.0, 0.0);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 0.5, 0.25);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 2.0, 1.0);
    state.setKeyframeHold(t, c, QStringLiteral("opacity"), start + 0.0, true);
    QVariantList keys;
    for (double s : {0.0, 0.5, 2.0})
        keys.append(QVariantMap{{QStringLiteral("clip"), c}, {QStringLiteral("prop"), QStringLiteral("opacity")},
                                {QStringLiteral("seconds"), start + s}});
    state.setPickedKeyframes(QVariantMap{{QStringLiteral("track"), t}, {QStringLiteral("keys"), keys}});
    QVERIFY(state.reversePickedKeyframes());
    const auto values = state.project()->tracks().at(t).clips.at(c).opacity.keyframes();
    QCOMPARE(values.size(), 3);
    QCOMPARE(values.value(0).value, 1.0);
    QCOMPARE(values.value(drift::secondsToUs(1.5)).value, 0.25);
    QCOMPARE(values.value(drift::secondsToUs(2.0)).value, 0.0);
    // The held stretch was 0 → 0.5 s; reversed it is 1.5 → 2 s, held from its new first key.
    QVERIFY(!values.value(0).hold);
    QVERIFY(values.value(drift::secondsToUs(1.5)).hold);
}

void EditorStateTest::curvesPanelAppliesAndReadsCurves()
{
    // Curvas (0.26, EasyCurve): a 4-key curve on three picked keys bends the stretch up to the
    // middle key with `a` and the one back down with `b`, as one undo step; Read gives them back.
    AssetLibrary library;
    AppController state(&library);
    state.addDrawnShape(QStringLiteral("rectangle"), 100, 100, 200, 200, QStringLiteral("#ff0000"),
                        QStringLiteral("none"), 0);
    const int t = state.selectedTrack();
    const int c = state.selectedClip();
    const double start = drift::usToSeconds(state.project()->tracks().at(t).clips.at(c).timelineStart);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 0.0, 0.0);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 1.0, 1.0);
    state.setClipKeyframe(t, c, QStringLiteral("opacity"), start + 2.0, 0.0);
    QVariantList keys;
    for (double s : {0.0, 1.0, 2.0})
        keys.append(QVariantMap{{QStringLiteral("clip"), c}, {QStringLiteral("prop"), QStringLiteral("opacity")},
                                {QStringLiteral("seconds"), start + s}});
    state.setPickedKeyframes(QVariantMap{{QStringLiteral("track"), t}, {QStringLiteral("keys"), keys}});
    state.applyCurveToPicked({0.4, 0.0, 0.6, 1.0}, {0.1, 0.0, 0.9, 1.0});
    const QVariantMap read = state.pickedKeyframeCurves();
    QVERIFY(read.value(QStringLiteral("ok")).toBool());
    QCOMPARE(read.value(QStringLiteral("keys")).toInt(), 3);
    const QVariantList a = read.value(QStringLiteral("a")).toList();
    const QVariantList b = read.value(QStringLiteral("b")).toList();
    QCOMPARE(a.size(), 4);
    QCOMPARE(b.size(), 4);
    QVERIFY(std::abs(a.at(0).toDouble() - 0.4) < 1e-3);
    QVERIFY(std::abs(a.at(3).toDouble() - 1.0) < 1e-3);
    QVERIFY(std::abs(b.at(0).toDouble() - 0.1) < 1e-3);
    QVERIFY(std::abs(b.at(2).toDouble() - 0.9) < 1e-3);

    // TextEvo's rows (0.26): Character Offset / Replace, Edges in and From index survive the JSON.
    drift::TextAnimator animator;
    animator.props.charOffset = drift::TextAnimParam(5.0);
    animator.props.charReplace = drift::TextAnimParam(60.0);
    drift::TextRangeSelector sel;
    sel.order = drift::TextAnimOrder::EdgesIn;
    sel.fromIndex = 3;
    animator.selectors.append(sel);
    const drift::TextAnimator back = drift::textAnimatorFromJson(drift::textAnimatorToJson(animator));
    QCOMPARE(back.props.charOffset.value, 5.0);
    QCOMPARE(back.props.charReplace.value, 60.0);
    QCOMPARE(back.selectors.first().order, drift::TextAnimOrder::EdgesIn);
    QCOMPARE(back.selectors.first().fromIndex, 3);
    QCOMPARE(drift::textanim::reindexForOrder(0, 5, drift::TextAnimOrder::EdgesIn, 0), 0.0);
    QCOMPARE(drift::textanim::reindexForOrder(2, 5, drift::TextAnimOrder::EdgesIn, 0), 2.0);
}

void EditorStateTest::motionToolsTrimBendAndCaps()
{
    AssetLibrary library;
    AppController state(&library);
    state.addDrawnShape(QStringLiteral("ellipse"), 600, 300, 400, 400, QStringLiteral("none"),
                        QStringLiteral("#ffffff"), 12);
    const QString id = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    const auto where = [&]() {
        const QList<drift::Track> &tracks = state.project()->tracks();
        for (int t = 0; t < tracks.size(); ++t)
            for (int c = 0; c < tracks.at(t).clips.size(); ++c)
                if (tracks.at(t).clips.at(c).id == id)
                    return qMakePair(t, c);
        return qMakePair(-1, -1);
    };
    state.selectClip(where().first, where().second);

    // Trim: In draws the line on over 20 frames from the playhead.
    state.setPlayheadSeconds(0.0);
    state.applyTrimPack(QStringLiteral("in"), 20, 180, 4, false, false);
    const int fps = state.project()->fps();
    QCOMPARE(state.propertyValueAt(where().first, where().second, QStringLiteral("shape.trimEnd"), 0.0, -1), 0.0);
    QCOMPARE(state.propertyValueAt(where().first, where().second, QStringLiteral("shape.trimEnd"), 20.0 / fps, -1),
             100.0);
    // Copies: three more on tracks of their own above.
    const int tracksBefore = state.project()->tracks().size();
    state.selectClip(where().first, where().second);
    state.applyTrimPack(QStringLiteral("copies"), 20, 180, 3, false, false);
    QCOMPARE(state.project()->tracks().size(), tracksBefore + 3);
    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);

    // Reverse Path Direction flips the way the trim runs.
    state.selectClip(where().first, where().second);
    state.applyTrimPack(QStringLiteral("reversePath"), 20, 180, 4, false, false);
    QVERIFY(state.project()->tracks().at(where().first).clips.at(where().second).shapeStyle.trimReverse > 0.5);
    state.undo();
    // Trace In: with no other layer picked, a dot rides the line's end, keyed frame by frame.
    const int tracksTrace = state.project()->tracks().size();
    state.selectClip(where().first, where().second);
    state.setPlayheadSeconds(0.0);
    state.applyTrimPack(QStringLiteral("traceIn"), 20, 180, 4, false, false);
    QCOMPARE(state.project()->tracks().size(), tracksTrace + 1);
    const drift::Clip &rider = state.project()->tracks().at(where().first - 1).clips.first();
    QVERIFY(rider.transformX.keyframes().size() > 5);
    state.undo();

    // Caps: the stroke ends flat and turns with a bevel.
    state.selectClip(where().first, where().second);
    state.setStrokeCaps(QStringLiteral("butt"), QStringLiteral("bevel"));
    const QVariantMap caps = state.strokeCapsState();
    QCOMPARE(caps.value(QStringLiteral("cap")).toString(), QStringLiteral("butt"));
    QCOMPARE(caps.value(QStringLiteral("join")).toString(), QStringLiteral("bevel"));

    // Bend: the effect goes on with the angle asked for.
    state.selectClip(where().first, where().second);
    state.applyBend(QStringLiteral("set"), 120, false, 30, 70, 20);
    state.selectClip(where().first, where().second);
    bool bent = false;
    for (const QVariant &e : state.selectedClipEffects()) {
        const QVariantMap m = e.toMap();
        if (m.value(QStringLiteral("catalogId")).toString() == QLatin1String("ae.bend"))
            bent = true;
    }
    QVERIFY(bent);
}

void EditorStateTest::morphAndLiquidTools()
{
    AssetLibrary library;
    AppController state(&library);
    state.addDrawnShape(QStringLiteral("ellipse"), 200, 200, 200, 200, QStringLiteral("#ff0000"),
                        QStringLiteral("none"), 0);
    const QString a = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    state.addDrawnShape(QStringLiteral("rectangle"), 1200, 500, 300, 300, QStringLiteral("#00ff00"),
                        QStringLiteral("none"), 0);
    const QString b = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    const auto where = [&](const QString &id) {
        const QList<drift::Track> &tracks = state.project()->tracks();
        for (int t = 0; t < tracks.size(); ++t)
            for (int c = 0; c < tracks.at(t).clips.size(); ++c)
                if (tracks.at(t).clips.at(c).id == id)
                    return qMakePair(t, c);
        return qMakePair(-1, -1);
    };

    // Morph: the circle flies into the square and the picture cuts to it.
    state.setPlayheadSeconds(0.0);
    state.selectClip(where(a).first, where(a).second);
    state.addToSelection(where(b).first, where(b).second);
    state.morphLayers(0.5, 1, 0.25, 90);
    const auto value = [&](const QString &id, const QString &prop, double at) {
        return state.propertyValueAt(where(id).first, where(id).second, prop, at, -1);
    };
    QVERIFY(value(a, QStringLiteral("opacity"), 0.2) > 0.9);
    QCOMPARE(value(a, QStringLiteral("opacity"), 0.6), 0.0);
    QCOMPARE(value(b, QStringLiteral("opacity"), 0.2), 0.0);
    QVERIFY(value(b, QStringLiteral("opacity"), 0.6) > 0.9);
    // It ends where the square is, the size of it.
    QVERIFY(qAbs(value(a, QStringLiteral("x"), 0.5) + value(a, QStringLiteral("width"), 0.5) / 2 - 1350) < 2);
    state.undo();
    QVERIFY(value(a, QStringLiteral("opacity"), 0.6) > 0.9);

    // Liquid trail: the circle slides across; drops come off it on a layer behind, melted.
    state.selectClip(where(a).first, where(a).second);
    state.setClipKeyframe(where(a).first, where(a).second, QStringLiteral("x"), 0.0, 100);
    state.setClipKeyframe(where(a).first, where(a).second, QStringLiteral("x"), 1.0, 1500);
    const int tracksBefore = state.project()->tracks().size();
    state.selectClip(where(a).first, where(a).second);
    state.generateLiquidTrail({{QStringLiteral("perFrame"), 4}, {QStringLiteral("threshold"), 100}});
    // Its own track behind the circle (and the lane of its Liquid effect under that).
    QVERIFY(state.project()->tracks().size() >= tracksBefore + 1);
    const int under = where(a).first + 1;
    const drift::Clip &trail = state.project()->tracks().at(under).clips.first();
    QCOMPARE(trail.type, drift::ClipType::Shape);
    QVERIFY(trail.shapeStyle.pathShapes.size() > 10);
    QVERIFY(trail.shapeStyle.pathShapes.at(10).count(QLatin1Char('M')) >= 2);

    // Slicer: the circle in three bands, each shown through a band stuck to it.
    state.selectClip(where(a).first, where(a).second);
    state.addToSelection(where(b).first, where(b).second);
    const int beforeSlices = state.project()->tracks().size();
    state.morphLayers(0.5, 0, 0.25, 90, 3);
    int mattes = 0;
    for (const drift::Track &track : state.project()->tracks())
        for (const drift::Clip &clip : track.clips)
            mattes += clip.matteMode == drift::Clip::TrackMatte::Alpha ? 1 : 0;
    QCOMPARE(mattes, 3);
    QVERIFY(state.project()->tracks().size() >= beforeSlices + 5);
    state.undo();

    // Liquid line: a stream along the square's outline.
    state.selectClip(where(b).first, where(b).second);
    state.setPlayheadSeconds(0.0);
    state.generateLiquidLine(1.0, 40, 0.35, 0.5, QStringLiteral("#2244ff"));
    bool found = false;
    for (const drift::Track &track : state.project()->tracks())
        for (const drift::Clip &clip : track.clips)
            found = found || (clip.type == drift::ClipType::Shape && clip.shapeStyle.pathShapes.size() > 20);
    QVERIFY(found);
}

void EditorStateTest::squashAnimationWritesKeysAndDeformer()
{
    AssetLibrary library;
    AppController state(&library);
    QVERIFY(!state.squashAnimations().isEmpty());
    state.addDrawnShape(QStringLiteral("rectangle"), 800, 400, 300, 300, QStringLiteral("#ffffff"),
                        QStringLiteral("none"), 0);
    const QString shapeId = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    const auto where = [&](const QString &id) {
        const QList<drift::Track> &tracks = state.project()->tracks();
        for (int t = 0; t < tracks.size(); ++t)
            for (int c = 0; c < tracks.at(t).clips.size(); ++c)
                if (tracks.at(t).clips.at(c).id == id)
                    return qMakePair(t, c);
        return qMakePair(-1, -1);
    };
    const double y0 = state.propertyValueAt(where(shapeId).first, where(shapeId).second, QStringLiteral("y"), 0.0, 0.0);

    state.setPlayheadSeconds(0.0);
    state.applySquashAnimation(where(shapeId).first, where(shapeId).second, QStringLiteral("sq-hop"), 100, 100, 100);
    const int t = where(shapeId).first;
    const int c = where(shapeId).second;
    // The hop lifts it halfway through and puts it back down where it was.
    QVERIFY(state.clipKeyframes(t, c, QStringLiteral("y")).size() >= 3);
    QVERIFY(state.propertyValueAt(t, c, QStringLiteral("y"), 0.9 * 0.55, 0.0) < y0 - 50);
    QVERIFY(qAbs(state.propertyValueAt(t, c, QStringLiteral("y"), 0.9, 0.0) - y0) < 1.0);
    // The deformer is on the clip, keyed.
    state.selectClip(t, c);
    int deform = -1;
    const QVariantList effects = state.selectedClipEffects();
    for (int i = 0; i < effects.size(); ++i) {
        if (effects.at(i).toMap().value(QStringLiteral("catalogId")).toString() == QLatin1String("squash.deform"))
            deform = i;
    }
    QVERIFY(deform >= 0);
    QVERIFY(state.clipKeyframes(t, c, QStringLiteral("fx.%1.stretch").arg(deform)).size() >= 3);

    // A second one further on keeps the first: two hops on the same layer.
    state.setPlayheadSeconds(2.0);
    state.applySquashAnimation(t, c, QStringLiteral("sq-hop"), 100, 100, 100);
    QVERIFY(state.propertyValueAt(t, c, QStringLiteral("y"), 0.9 * 0.55, 0.0) < y0 - 50);
    QVERIFY(state.propertyValueAt(t, c, QStringLiteral("y"), 2.0 + 0.9 * 0.55, 0.0) < y0 - 50);
    QVERIFY(qAbs(state.propertyValueAt(t, c, QStringLiteral("y"), 1.5, 0.0) - y0) < 1.0);

    // Each one is a single undo step, deformer included.
    state.undo();
    QVERIFY(qAbs(state.propertyValueAt(where(shapeId).first, where(shapeId).second, QStringLiteral("y"),
                                       2.0 + 0.9 * 0.55, 0.0) - y0) < 1.0);
    QVERIFY(state.propertyValueAt(where(shapeId).first, where(shapeId).second, QStringLiteral("y"), 0.9 * 0.55, 0.0)
            < y0 - 50);
    state.undo();
    QVERIFY(state.clipKeyframes(where(shapeId).first, where(shapeId).second, QStringLiteral("y")).size() <= 1);
    state.selectClip(where(shapeId).first, where(shapeId).second);
    for (const QVariant &e : state.selectedClipEffects())
        QVERIFY(e.toMap().value(QStringLiteral("catalogId")).toString() != QLatin1String("squash.deform"));
}

void EditorStateTest::squashDropInAtPlayheadWaitsAboveTheFrame()
{
    // Reels (0.37): a letter is placed with a single key at 0; a Drop In applied at 1 s kept that key, so
    // the letter flew up from its place for a second before dropping. Now it waits where the drop starts.
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("AB"), 0.0);
    int t = state.selectedTrack();
    int c = state.selectedClip();
    QCOMPARE(state.splitTextIntoLetters(t, c), 2);
    t = state.selectedTrack();
    c = state.selectedClip();
    const double rest = state.propertyValueAt(t, c, QStringLiteral("y"), 0.0, 0.0);
    state.setPlayheadSeconds(1.0);
    state.applySquashAnimation(t, c, QStringLiteral("sq-drop-in"), 100, 100, 100, QStringLiteral("start"));
    const double top = state.propertyValueAt(t, c, QStringLiteral("y"), 1.0, 0.0);
    QVERIFY2(top < rest - 300, qPrintable(QStringLiteral("drop starts at %1, rest %2").arg(top).arg(rest)));
    QVERIFY(qAbs(state.propertyValueAt(t, c, QStringLiteral("y"), 0.0, 0.0) - top) < 1.0);
    QVERIFY(qAbs(state.propertyValueAt(t, c, QStringLiteral("y"), 0.5, 0.0) - top) < 1.0);
    QVERIFY(qAbs(state.propertyValueAt(t, c, QStringLiteral("y"), 3.0, 0.0) - rest) < 1.0);
#ifdef DRIFT_WITH_SKIA
    // The squash stands on the letter's foot, inside its box, not on the box's bottom edge: squashing from
    // the box's foot pushed each letter some 200 px under its place on landing.
    double ground = -1.0;
    for (const drift::Track &track : state.project()->tracks())
        for (const drift::Clip &clip : track.clips)
            for (const auto &fx : clip.effects)
                if (fx.catalogId == QLatin1String("squash.deform"))
                    ground = fx.parameters.value(QStringLiteral("ground")).toDouble();
    QVERIFY2(ground > 30.0 && ground < 99.0, qPrintable(QString::number(ground)));
#endif
}

void EditorStateTest::shapeAsFixedOrStuckMask()
{
    AssetLibrary library;
    AppController state(&library);
    state.addTextClip(QStringLiteral("Aparece"), 0.0);
    const QString textId = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    state.addDrawnShape(QStringLiteral("rectangle"), 100, 100, 400, 200, QStringLiteral("#ffffff"),
                        QStringLiteral("none"), 0);
    const QString shapeId = state.project()->tracks().at(state.selectedTrack()).clips.at(state.selectedClip()).id;
    QVERIFY(!textId.isEmpty() && !shapeId.isEmpty() && textId != shapeId);
    const auto where = [&](const QString &id) {
        const QList<drift::Track> &tracks = state.project()->tracks();
        for (int t = 0; t < tracks.size(); ++t)
            for (int c = 0; c < tracks.at(t).clips.size(); ++c)
                if (tracks.at(t).clips.at(c).id == id)
                    return qMakePair(t, c);
        return qMakePair(-1, -1);
    };
    const auto clip = [&](const QString &id) {
        const auto at = where(id);
        return &state.project()->tracks().at(at.first).clips.at(at.second);
    };

    bool offered = false;
    for (const QVariant &v : state.matteTargetOptions(where(shapeId).first, where(shapeId).second))
        offered = offered || v.toMap().value(QStringLiteral("id")).toString() == textId;
    QVERIFY(offered);

    state.useAsMatteFor(where(shapeId).first, where(shapeId).second, where(textId).first, where(textId).second,
                        false);
    QCOMPARE(clip(textId)->matteMode, drift::Clip::TrackMatte::Alpha);
    QCOMPARE(clip(textId)->matteClipId, shapeId);
    QVERIFY(clip(shapeId)->parentId.isEmpty());
    QVERIFY(clip(shapeId)->timelineEnd() >= clip(textId)->timelineEnd());
    QVERIFY(!state.clipMotionInfo(where(textId).first, where(textId).second)
                 .value(QStringLiteral("matteFollows"))
                 .toBool());

    state.useAsMatteFor(where(shapeId).first, where(shapeId).second, where(textId).first, where(textId).second,
                        true);
    QCOMPARE(clip(shapeId)->parentId, textId);
    QVERIFY(state.clipMotionInfo(where(textId).first, where(textId).second)
                .value(QStringLiteral("matteFollows"))
                .toBool());

    state.undo();
    QVERIFY(clip(shapeId)->parentId.isEmpty());
    QCOMPARE(clip(textId)->matteClipId, shapeId);
    state.undo();
    QCOMPARE(clip(textId)->matteMode, drift::Clip::TrackMatte::None);

    // Deleting the mask: its emptied track goes with it, and the text shows whole again.
    state.useAsMatteFor(where(shapeId).first, where(shapeId).second, where(textId).first, where(textId).second,
                        false);
    const int tracksBefore = state.project()->tracks().size();
    state.selectClip(where(shapeId).first, where(shapeId).second);
    state.deleteSelectedClip();
    QCOMPARE(where(shapeId).first, -1);
    QCOMPARE(state.project()->tracks().size(), tracksBefore - 1);
    QCOMPARE(clip(textId)->matteMode, drift::Clip::TrackMatte::None);
    QVERIFY(clip(textId)->matteClipId.isEmpty());
    state.undo();
    QCOMPARE(state.project()->tracks().size(), tracksBefore);
    QCOMPARE(clip(textId)->matteClipId, shapeId);
}

// After Effects' spatial interpolation and roving keys (0.30): a curved path through three Position keys
// gives the middle key smooth tangents; roving moves it in time so the speed along the path is even.
void EditorStateTest::positionPathAndRovingKeys()
{
    AssetLibrary library;
    AppController state(&library);

    drift::Clip clip;
    clip.id = QStringLiteral("clip-path");
    clip.type = drift::ClipType::Shape;
    clip.timelineStart = 0;
    clip.timelineDuration = drift::secondsToUs(4.0);
    clip.srcOut = drift::secondsToUs(4.0);
    // 100 px in the first second, 900 px in the next three: roving puts the middle key at 0.4 s.
    clip.transformX.setKeyframe(0, 0.0);
    clip.transformX.setKeyframe(drift::secondsToUs(1.0), 100.0);
    clip.transformX.setKeyframe(drift::secondsToUs(4.0), 1000.0);
    clip.transformY.setKeyframe(0, 0.0);
    clip.transformY.setKeyframe(drift::secondsToUs(1.0), 0.0);
    clip.transformY.setKeyframe(drift::secondsToUs(4.0), 0.0);

    drift::Track track{.type = drift::TrackType::Shape};
    track.clips.append(clip);
    state.project()->tracks().clear();
    state.project()->tracks().append(track);

    state.setPositionPath(0, 0, QStringLiteral("auto"), {});
    const drift::Keyframe<double> mid = state.project()->tracks().at(0).clips.at(0).transformX.keyframes().value(
        drift::secondsToUs(1.0));
    // The slope through the middle key is the one between its neighbours: 1000 px over 4 s.
    QVERIFY(std::abs(mid.outDy / mid.outDx - 1000.0 / drift::secondsToUs(4.0)) < 1e-9);
    QVERIFY(std::abs(mid.inDy / mid.inDx - 1000.0 / drift::secondsToUs(4.0)) < 1e-9);

    state.setPositionPath(0, 0, QStringLiteral("linear"), {});
    state.roveKeyframes(0, 0);
    const QList<drift::TimeUs> times = state.project()->tracks().at(0).clips.at(0).transformX.keyframes().keys();
    QCOMPARE(times.size(), 3);
    QVERIFY(std::abs(drift::usToSeconds(times.at(1)) - 0.4) < 0.01);
    QCOMPARE(times.last(), drift::secondsToUs(4.0));
}

// After Effects (0.30): Position becomes one property when it starts moving, Separate Dimensions
// splits it, and the tools work on keys picked on several tracks at once, as one undo step.
void EditorStateTest::joinedPositionAndKeysOfSeveralTracks()
{
    AssetLibrary library;
    AppController state(&library);

    state.project()->tracks().clear();
    for (int i = 0; i < 2; ++i) {
        drift::Clip clip;
        clip.id = QStringLiteral("clip-%1").arg(i);
        clip.type = drift::ClipType::Shape;
        clip.timelineStart = 0;
        clip.timelineDuration = drift::secondsToUs(4.0);
        clip.srcOut = drift::secondsToUs(4.0);
        drift::Track track{.type = drift::TrackType::Shape};
        track.clips.append(clip);
        state.project()->tracks().append(track);
    }

    state.setClipKeyframe(0, 0, QStringLiteral("x"), 0.0, 0.0);
    state.setClipKeyframe(0, 0, QStringLiteral("x"), 2.0, 200.0);
    const drift::Clip &moving = state.project()->tracks().at(0).clips.at(0);
    QVERIFY(moving.positionJoined);
    QCOMPARE(moving.transformY.keyframes().size(), moving.transformX.keyframes().size());
    QVERIFY(std::abs(moving.transformX.evaluateAt(drift::secondsToUs(1.0)) - 100.0) < 0.5);
    QVERIFY(std::abs(state.propertyValueAt(0, 0, QStringLiteral("position"), 2.0, 0.0) - 200.0) < 0.5);

    state.setPositionJoined(0, 0, false);
    QVERIFY(!state.project()->tracks().at(0).clips.at(0).positionJoined);
    QVERIFY(state.project()->tracks().at(0).clips.at(0).positionSeparated);
    state.undo();
    QVERIFY(state.project()->tracks().at(0).clips.at(0).positionJoined);

    // Keys picked on two tracks: one ease reaches both, in one undo step.
    state.setClipKeyframe(1, 0, QStringLiteral("opacity"), 0.0, 0.0);
    state.setClipKeyframe(1, 0, QStringLiteral("opacity"), 2.0, 1.0);
    const QVariantList keys{
        QVariantMap{{QStringLiteral("track"), 0}, {QStringLiteral("clip"), 0}, {QStringLiteral("prop"), QStringLiteral("x")},
                    {QStringLiteral("seconds"), 0.0}},
        QVariantMap{{QStringLiteral("track"), 1}, {QStringLiteral("clip"), 0}, {QStringLiteral("prop"), QStringLiteral("opacity")},
                    {QStringLiteral("seconds"), 0.0}}};
    state.setPickedKeyframes({{QStringLiteral("track"), 1}, {QStringLiteral("keys"), keys}});
    state.easePickedKeyframes(QStringLiteral("ease"), 50.0, 50.0, 0.0);
    QVERIFY(state.project()->tracks().at(0).clips.at(0).transformX.keyframes().first().outDx > 0.0);
    QVERIFY(state.project()->tracks().at(1).clips.at(0).opacity.keyframes().first().outDx > 0.0);
    state.undo();
    QVERIFY(qFuzzyIsNull(state.project()->tracks().at(0).clips.at(0).transformX.keyframes().first().outDx));
    QVERIFY(qFuzzyIsNull(state.project()->tracks().at(1).clips.at(0).opacity.keyframes().first().outDx));
}

// Text to speech (0.30): the script is spoken sentence by sentence; [pausa 1s] is a silence of its
// own, a blank line a longer breath, and the last sentence has nothing after it.
void EditorStateTest::speechScriptSplitsIntoSentencesAndPauses()
{
    const auto parts = TtsController::splitScript(
        QStringLiteral("Hola a todos. Bienvenidos al canal! [pausa 1,5s] Hoy vemos algo nuevo.\n\nEmpecemos [pause] ya"));
    QCOMPARE(parts.size(), 5);
    QCOMPARE(parts.at(0).first, QStringLiteral("Hola a todos."));
    QCOMPARE(parts.at(1).first, QStringLiteral("Bienvenidos al canal!"));
    QCOMPARE(parts.at(1).second, 1.5);
    QCOMPARE(parts.at(2).first, QStringLiteral("Hoy vemos algo nuevo."));
    QVERIFY(parts.at(2).second > parts.at(0).second); // the blank line
    QCOMPARE(parts.at(3).first, QStringLiteral("Empecemos"));
    QCOMPARE(parts.at(3).second, 0.5);
    QCOMPARE(parts.at(4).first, QStringLiteral("ya"));
    QCOMPARE(parts.at(4).second, 0.0);
    // The dot of an abbreviation or a list number does not end the sentence (0.42).
    const auto people = TtsController::splitScript(QStringLiteral("Llegó el Sr. Pérez de EE. UU. a las 3. 1. Abre Flip Studio. Listo."));
    QCOMPARE(people.size(), 3);
    QCOMPARE(people.at(0).first, QStringLiteral("Llegó el Sr. Pérez de EE. UU. a las 3."));
    QCOMPARE(people.at(1).first, QStringLiteral("1. Abre Flip Studio."));
    QCOMPARE(people.at(2).first, QStringLiteral("Listo."));
    // One before the first word is not lost.
    QCOMPARE(TtsController::leadingPause(QStringLiteral(" [pausa 0,7s] Hola.")), 0.7);
    QCOMPARE(TtsController::leadingPause(QStringLiteral("Hola [pausa 2s] ya")), 0.0);
}

QTEST_MAIN(EditorStateTest)
#include "tst_editorstate.moc"
