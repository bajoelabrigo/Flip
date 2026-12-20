import QtQuick
import Drift
import ".."

// The interactive chrome of one timeline clip: trim handles, fade dots and the context menu.
// The clip itself — body, filmstrip, waveform, labels — is drawn by TimelineTrackClips, which
// also owns the body gestures (select, move). This overlay only exists for the clips that need
// it right now (see TimelineTrackClips.activeClips), sits exactly over the drawn clip, and leaves
// its middle empty so presses there reach the renderer.
Item {
    id: clipItem

    // Owning TimelinePanel (pxPerSecond, clipColor, trackIndexAtY, landing
    // preview + effect-drop state, tracks) and the enclosing column.
    //
    // trackRow is whatever Item this delegate is parented to — the track row itself, or the
    // clip-area / adjustment-lane wrapper inside it. Sizing off `parent` is what lets a clip in
    // a nested lane fit its strip without knowing lanes exist.
    //
    // Because this property exists, `trackRow` inside a binding AT THE CALL SITE resolves to it
    // and NOT to an enclosing `id: trackRow` — so a call site must never write
    // `trackIndex: trackRow.trackIndex`. It reads as the row's index and silently yields 0 when
    // the immediate parent is a wrapper, which renders every track's clips as track 0's. Bind
    // through the wrapper's own id instead (see trackClipArea / laneStrip in TimelinePanel).
    property var panel
    readonly property var trackRow: parent
    property var timelineColumn
    // Filled by Repeater when used as a delegate (AOT-safe).
    required property int index
    property int trackIndex
    property int clipIndex: index
    // Wider trim hit areas for phones; desktop leaves this false.
    property bool touchMode: false
    // The renderer, told about the live trim so it draws the body where the edge currently is.
    property var trackClips: null

    // Desktop timeline deletion is intentionally scoped to the clip that owns
    // keyboard focus. Clicking a clip already calls forceActiveFocus(), so this
    // does not steal Delete from the Media Bin, dialogs or other editor surfaces.
    //
    // macOS sends the key labelled Delete on MacBook keyboards as Backspace;
    // extended keyboards can also send the forward-delete Key_Delete.
    //
    // deleteSelectedClip() owns the A/V semantics:
    //   linked pair   -> delete the whole linked set
    //   unlinked pair -> delete only the current selection
    Keys.onPressed: function(event) {
        if ((event.key === Qt.Key_Delete
                || event.key === Qt.Key_Backspace)
                && clipItem.selected) {

            EditorState.deleteSelectedClip()
            event.accepted = true
        }
    }

    // The row object from EditorState.clipsModel(trackIndex), whose properties are that model's
    // roles. Required rather than passed in, so this can only ever be a delegate of that model.
    //
    // Roles, not a QVariantMap out of panel.tracks: that rebuilt and re-converted every clip in
    // the project on every edit, and handed each delegate a brand-new JS object, so every
    // binding through it re-ran even for a clip nothing had touched.
    required property var model
    readonly property var clipData: model
    // The revision, not the selection itself: reading EditorState.selection rebuilt a list of
    // maps for the whole selection, and this binding exists once per clip in the project.
    property bool selected: (EditorState.selectionRevision,
                             EditorState.selectionContains(trackIndex, clipIndex))
    // Live trim geometry, held here instead of being written to the project on every pointer
    // sample. Applying the edit per sample meant rebuilding the whole timeline model each time —
    // ~33 ms on a heavy project, several frames — for a change to one clip. The drag now previews
    // against these and commits once on release; EditorState.previewTrim* runs the same
    // computation the commit will, so the clip does not move when it lands.
    property bool trimPreviewActive: false
    property real trimPreviewStart: 0
    property real trimPreviewDuration: 0
    property real trimPreviewIn: 0
    property real trimPreviewOut: 0

    // The A/V companion of the clip being trimmed. The commit hands it identical timing, so it
    // follows the same preview rather than sitting still until release.
    readonly property bool trimFollowFollower: panel.trimFollowActive
                                               && !!clipData.linkId
                                               && clipData.linkId === panel.trimFollowLinkId
                                               && clipData.id !== panel.trimFollowClipId
    // A clip after the one being trimmed, pushed along by ripple.
    readonly property bool rippleShifted: panel.rippleShiftIds.length > 0
                                          && panel.rippleShiftMap[clipData.id] === true

    function syncLivePreview() {
        if (trackClips)
            trackClips.setLivePreview(clipData.id, trimPreviewActive, trimPreviewStart,
                                      trimPreviewDuration, trimPreviewIn, trimPreviewOut)
    }
    onTrimPreviewActiveChanged: syncLivePreview()
    onTrimPreviewStartChanged: syncLivePreview()
    onTrimPreviewDurationChanged: syncLivePreview()
    onTrimPreviewInChanged: syncLivePreview()
    onTrimPreviewOutChanged: syncLivePreview()

    readonly property real effectiveStart: trimPreviewActive ? trimPreviewStart
                                           : trimFollowFollower ? panel.trimFollowStart
                                           : rippleShifted ? (clipData.start || 0) + panel.rippleShiftDelta
                                           : (clipData.start || 0)
    readonly property real effectiveDuration: trimPreviewActive ? trimPreviewDuration
                                              : trimFollowFollower ? panel.trimFollowDuration
                                              : (clipData.duration || 0)

    // The bin asset behind this clip, by path: the clip model carries no asset id.
    readonly property string mediaAssetId: (AssetLibrary.badgeRevision,
                                            clipData.kind === "video"
                                            ? AssetLibrary.assetIdForPath(clipData.path || "") : "")
    readonly property bool mediaEditFriendly: (AssetLibrary.badgeRevision,
                                               mediaAssetId.length > 0
                                               && AssetLibrary.isEditFriendly(mediaAssetId))
    property string trackType: panel.tracks[trackIndex].type
    property var clipEffects: clipData.effects || []
    property var clipAudioEffects: clipData.audioEffects || []
    readonly property bool hasAnyEffects: clipEffects.length > 0 || clipAudioEffects.length > 0
    readonly property bool isTransformClip: clipData.kind === "adjustment"
                                            && clipData.adjustmentKind === "transform"
    // A transform layer moves this clip's track.
    readonly property bool hasTransformParent:
        (panel.tracks[trackIndex].transformCoveredBy || []).length > 0
    // Named so tooling (and a screen reader) can address a clip by what the user sees on it
    // rather than by pixel position. The timeline is the app's main interaction surface and had
    // no accessible identity at all.
    Accessible.role: Accessible.Button
    Accessible.name: qsTr("%1, track %2").arg(clipItem.clipData.name || "").arg(clipItem.trackIndex + 1)
    Accessible.selected: clipItem.selected
    Accessible.onPressAction: EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)

    // Subtitles keep cue-owned timing; text clips use the same edge fades as video. On touch the
    // fades live in the toolbar's Fade sheet: a dot a finger can hit sits right next to the trim
    // handle, and one of the two always got grabbed instead of the other.
    readonly property bool timelineFadeHandles: trackType !== "subtitle" && !touchMode

    // Four ToolTips — each a Popup — existed on every clip in the project for the sake of the
    // one clip the pointer is actually over. Gated on the clip being touched at all; each
    // tooltip keeps its own visible binding inside, so the reveal delay and the conditions are
    // exactly what they were.
    readonly property bool tooltipsActive:
        leftTrimMouse.containsMouse || leftTrimMouse.pressed || leftTrimHover.hovered
        || rightTrimMouse.containsMouse || rightTrimMouse.pressed || rightTrimHover.hovered
        || fadeInMouse.containsMouse || fadeInMouse.pressed
        || fadeOutMouse.containsMouse || fadeOutMouse.pressed

    // Arms the Loader holding the context menu and pops it. Re-pops an already-loaded menu
    // rather than reloading it, for the second right-click that lands while the first is still
    // closing.
    function openContextMenu() {
        if (clipContextMenuLoader.active && clipContextMenuLoader.item) {
            popupContextMenu(clipContextMenuLoader.item)
            return
        }
        clipContextMenuLoader.active = true
    }

    // A finger leaves no cursor position behind, so the menu opens where the press landed.
    function popupContextMenu(menu) {
        if (trackClips && trackClips.lastPressTouch && !touchMode)
            menu.popup(trackClips, trackClips.dragPointer.x, trackClips.dragPointer.y)
        else
            menu.popup()
    }

    // Premiere-style trim pointer (vertical bar + arrow), sized to this clip.
    //
    // A press owns the cursor for the whole gesture. containsMouse goes false the moment the
    // pointer leaves the strip, and during a trim the handle geometry trails the pointer by a
    // frame — so it flapped, and every flap was a restoreOverrideCursor()/setOverrideCursor()
    // pair with a freshly rasterised pixmap behind it.
    readonly property int trimCursorSide: leftTrimMouse.pressed ? -1
                                          : rightTrimMouse.pressed ? 1
                                          : leftTrimMouse.containsMouse ? -1
                                          : rightTrimMouse.containsMouse ? 1 : 0
    readonly property int trimCursorHeight: Math.round(height)
    // Identifies this clip to the shared override cursor. Not derived from trackIndex/clipIndex:
    // those shift when a clip is inserted or removed, which would orphan a held cursor.
    property int trimCursorToken: 0
    function applyTrimCursor() {
        if (trimCursorSide !== 0 && trimCursorToken === 0)
            trimCursorToken = EditorState.acquireTrimCursorToken()
        EditorState.setTimelineTrimCursor(trimCursorSide, trimCursorHeight, trimCursorToken)
        if (trimCursorSide === 0)
            trimCursorToken = 0
    }
    onTrimCursorSideChanged: applyTrimCursor()
    onTrimCursorHeightChanged: if (trimCursorSide !== 0) applyTrimCursor()
    Component.onDestruction: {
        if (trimPreviewActive && trackClips)
            trackClips.setLivePreview(clipData.id, false, 0, 0, 0, 0)
        if (trimCursorSide !== 0)
            EditorState.setTimelineTrimCursor(0, 0, trimCursorToken)
    }

    // An adjustment still mirroring its host clip takes its extent from that clip, so its edges
    // are not the user's to drag. The first trim or move sets `independentRange` on it, and from
    // then on the edges are live — that is what makes an effect a layer rather than a property of
    // the clip it sits on.
    readonly property bool pinnedToClip: clipData.kind === "adjustment"
                                         && !!clipData.linkedClipId
                                         && !clipData.independentRange

    // Trim handles stay on whenever selected.
    // Width is floored so the clip never becomes
    // an unusable sliver; at that floor both
    // edges stay trimmable and the middle moves.
    readonly property bool showTrimHandles: selected && !pinnedToClip
    readonly property real minDurationSeconds: Math.max(
        Theme.clipMinDurationSeconds,
        Theme.clipMinWidth / panel.pxPerSecond)
    // On touch the bars give way on a narrow clip, so its middle — where a long-press picks it
    // up — never shrinks to a sliver between two trim handles. The grab outside the clip stays.
    readonly property real trimHandleWidth: touchMode
                                            ? Math.min(Theme.androidClipTrimHandleWidth,
                                                       Math.max(6, width * 0.25))
                                            : Theme.clipTrimHandleWidth
    readonly property real trimHotspotExtra: touchMode
                                             ? Theme.androidTrimHotspotExtra
                                             : 10

    // --- Trim strips vs. scrolling the layers ---------------------------------------------
    // On touch each trim strip is ~38dp wide and runs the full height of the clip, at both
    // edges, and it holds the grab: MouseArea copies preventStealing into stealMouse once, in
    // mousePressEvent, so nothing that starts on a strip can ever be handed back to the
    // Flickable. It has to hold it, or the Flickable would steal a horizontal trim mid-drag.
    //
    // The cost is that those two bands cover the clip you are working on, which is exactly
    // where a finger lands when it goes to scroll to another layer — and with the timeline
    // pane only a couple of rows tall, scrolling is not a rare thing to want. So the strips
    // arbitrate instead of refusing: the first movement past the drag threshold decides
    // whether the gesture is a trim or a scroll, and a scroll drives the timeline for the rest
    // of the gesture. Whichever it picks, it keeps for the whole press, so a trim cannot turn
    // into a scroll halfway through a frame-accurate drag.
    //
    // Scene coordinates throughout. Scrolling moves this item under a finger that has not
    // moved, so in local coordinates the pointer would appear to travel and feed the scroll
    // back into itself.
    property int edgeAxis: 0 // 0 undecided, 1 trimming, 2 scrolling
    property real edgePressSceneX: 0
    property real edgePressSceneY: 0
    property real edgeLastSceneY: 0

    function beginEdgeGesture(area, mouse) {
        const p = area.mapToItem(null, mouse.x, mouse.y)
        // A pointer has a scroll wheel and never needed this; starting it already decided keeps
        // every branch below dead for it. A finger on the desktop timeline arbitrates too.
        edgeAxis = (touchMode || mouse.source !== Qt.MouseEventNotSynthesized) ? 0 : 1
        edgePressSceneX = p.x
        edgePressSceneY = p.y
        edgeLastSceneY = p.y
    }

    // True when this move belongs to the timeline rather than to the strip, in which case it
    // has already been applied and the caller must not also trim.
    function edgeGestureScrolled(area, mouse) {
        if (edgeAxis === 1)
            return false
        const p = area.mapToItem(null, mouse.x, mouse.y)
        if (edgeAxis === 0) {
            const dx = Math.abs(p.x - edgePressSceneX)
            const dy = Math.abs(p.y - edgePressSceneY)
            const slop = Qt.styleHints.startDragDistance
            // Vertical has to both clear the threshold and beat horizontal: a trim is the
            // reason these strips exist, so anything ambiguous stays a trim.
            if (dy > slop && dy > dx)
                edgeAxis = 2
            else if (dx > slop)
                edgeAxis = 1
            if (edgeAxis !== 2)
                return false
            // Re-anchored at the moment it arms, so the view does not jump by the threshold
            // that was spent deciding.
            edgeLastSceneY = p.y
        }
        // Shares the drag autoscroll's mover, which already clamps to the content bounds --
        // writing contentY directly goes around boundsBehavior. Android-only, like it.
        if (typeof panel.dragEdgeScroll === "function")
            panel.dragEdgeScroll(0, edgeLastSceneY - p.y)
        edgeLastSceneY = p.y
        return true
    }

    // Fade dots, pointer only (see timelineFadeHandles): at the clip's top corners, where the trim
    // strips leave room for them.
    readonly property real fadeHandleSize: 13
    readonly property real fadeHandleInset: 0
    readonly property real fadeHandleMinWidth: 26

    // Floored so short clips stay visible and
    // trimmable even at low zoom.
    width: Math.max(Theme.clipMinWidth,
                    effectiveDuration * panel.pxPerSecond
                    - 2 * Theme.clipSelectionRingWidth)
    height: Math.max(0, trackRow.height - 2 * Theme.clipSelectionRingWidth)

    // Selected clips slide with a move the renderer is dragging — the dragged one included, since
    // its handles have to ride along with it.
    readonly property bool moveFollowFollower: panel.moveFollowActive && selected
    readonly property real followOffsetX: moveFollowFollower ? panel.moveFollowDeltaX : 0
    readonly property real followOffsetY: (moveFollowFollower && trackIndex === panel.moveLeaderTrack)
                                          ? panel.moveFollowDeltaY : 0

    x: Math.max(Theme.clipSelectionRingWidth,
                effectiveStart * panel.pxPerSecond + Theme.clipSelectionRingWidth + followOffsetX)
    y: Theme.clipSelectionRingWidth + followOffsetY

    // Stands in for the rect the Menu used to be parented to, so it resolves the same parent item
    // and clamps against the same bounds.
    Loader {
        id: clipContextMenuLoader
        anchors.fill: parent
        active: false
        asynchronous: false
        sourceComponent: clipContextMenuComponent
        onLoaded: clipItem.popupContextMenu(item)
    }

    Component {
        id: clipContextMenuComponent

        ThemedContextMenu {
            id: clipContextMenu

            property bool canPasteEffects: false
            property bool canPasteAttributes: false
            property bool canMergeTrackSubtitles: false
            // Inside a composition: a photo or video can be a template slot, a text an editable text.
            property var placeholder: ({})
            // A shape layer's own parts (0.28), for «Separate into layers».
            property int shapeTopParts: 0
            onAboutToShow: {
                placeholder = EditorState.clipPlaceholderState(clipItem.trackIndex, clipItem.clipIndex)
                shapeTopParts = clipItem.clipData.kind === "shape"
                        ? EditorState.shapePartFrames(clipItem.trackIndex, clipItem.clipIndex)
                                     .filter(f => f.parent === "").length : 0
                canPasteEffects = EditorState.clipboardHasEffects()
                canPasteAttributes = EditorState.canPasteAttributes()
                canMergeTrackSubtitles = clipItem.trackType === "subtitle"
                        && EditorState.canMergeAllSubtitlesOnTrack(clipItem.trackIndex)
            }
            // Deferred: onClosed runs inside the Popup's own close path, and dropping the
            // Loader's item there would destroy an object still unwinding.
            onClosed: Qt.callLater(function() { clipContextMenuLoader.active = false })

            // Several clips selected: first thing offered, as Photoshop's Group. A group is a
            // composite — one clip on the timeline, opened to edit what is inside, and an
            // adjustment or mask layer can be clipped to it alone.
            ThemedMenuItem {
                text: qsTr("Group")
                icon.name: Theme.icons.group
                visible: EditorState.selection.length > 1 && EditorState.makeCompositeAvailable
                onTriggered: EditorState.makeCompositeFromSelection()
            }
            ThemedMenuSeparator { visible: EditorState.selection.length > 1 && EditorState.makeCompositeAvailable }

            // After Effects' shape layers (0.28, Pro): several shapes into one layer of parts, and back.
            ThemedMenuItem {
                text: qsTr("Combine into one shape layer")
                icon.name: Theme.icons.layers
                visible: EditorState.preferences.proMode && EditorState.selection.length > 1
                         && clipItem.clipData.kind === "shape"
                onTriggered: EditorState.combineSelectedShapes()
            }
            ThemedMenuItem {
                text: qsTr("Separate into layers")
                icon.name: Theme.icons.layers
                visible: EditorState.preferences.proMode && EditorState.selection.length <= 1
                         && clipContextMenu.shapeTopParts > 1
                onTriggered: EditorState.separateShapeParts(clipItem.trackIndex, clipItem.clipIndex)
            }

            // AI transition (RIFE): blends this clip's last frame into the next clip's first.
            ThemedMenuItem {
                text: qsTr("AI transition to the next clip")
                icon.name: Theme.icons.sparkles
                visible: clipItem.clipData.kind === "video" || clipItem.clipData.kind === "image"
                onTriggered: {
                    if (EditorState.aiTransitionAvailable())
                        EditorState.addAiTransitionAfter(clipItem.trackIndex, clipItem.clipIndex)
                    else
                        clipItem.Window.window.openAddonManager("interp-model")
                }
            }

            ThemedMenuItem {
                text: qsTr("Properties")
                icon.name: Theme.icons.sliders
                onTriggered: {
                    if (!clipItem.selected)
                        EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    if (typeof panel.openClipProperties === "function")
                        panel.openClipProperties()
                }
            }
            ThemedMenuItem {
                // Touch route into multi-clip selection; the panel owns the mode and
                // the desktop panel does not declare the property at all.
                text: qsTr("Select multiple")
                icon.name: Theme.icons.check
                visible: panel.multiSelectActive === false
                onTriggered: panel.multiSelectActive = true
            }
            ThemedMenuItem {
                visible: clipContextMenu.placeholder.kind === "media"
                text: clipContextMenu.placeholder.marked ? qsTr("Stop being a template slot")
                                                         : qsTr("Make template slot")
                icon.name: Theme.icons.image
                onTriggered: EditorState.setClipPlaceholder(clipItem.trackIndex, clipItem.clipIndex,
                                                            !clipContextMenu.placeholder.marked)
            }
            ThemedMenuItem {
                visible: clipContextMenu.placeholder.kind === "text"
                text: clipContextMenu.placeholder.marked ? qsTr("Stop being an editable template text")
                                                         : qsTr("Make editable template text")
                icon.name: Theme.icons.type
                onTriggered: EditorState.setClipPlaceholder(clipItem.trackIndex, clipItem.clipIndex,
                                                            !clipContextMenu.placeholder.marked)
            }
            ThemedMenuSeparator { visible: !!clipContextMenu.placeholder.kind }
            ThemedMenuItem {
                // A composition, and everything in it, becomes a template of one's own.
                text: qsTr("Save as template…")
                icon.name: Theme.icons.layers
                visible: clipItem.clipData.kind === "composite"
                onTriggered: EditorState.requestSaveTemplate(EditorState.clipAssetId(clipItem.trackIndex, clipItem.clipIndex))
            }
            ThemedMenuItem {
                text: qsTr("Open composite")
                icon.name: Theme.icons.layers
                visible: clipItem.clipData.kind === "composite"
                onTriggered: EditorState.openCompositeClip(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                // A template in a longer clip: once with a wait before its exit, or over and over (0.34).
                readonly property var stretch: clipItem.clipData.kind === "composite"
                        ? EditorState.templateStretch(clipItem.trackIndex, clipItem.clipIndex) : ({})
                readonly property bool hold: stretch.mode === "hold"
                text: hold ? qsTr("Repeat when longer") : qsTr("Stay on screen when longer")
                icon.name: hold ? Theme.icons.repeat : Theme.icons.clock
                visible: stretch.available === true
                onTriggered: EditorState.setTemplateStretchMode(clipItem.trackIndex, clipItem.clipIndex,
                                                                hold ? "repeat" : "hold")
            }
            ThemedMenuItem {
                // A template's composition: the original clip back in its place, without it.
                readonly property var templateInfo: clipItem.clipData.kind === "composite"
                        ? EditorState.templateCompositeInfo(clipItem.trackIndex, clipItem.clipIndex) : ({})
                text: qsTr("Remove template")
                icon.name: Theme.icons.trash
                visible: !!templateInfo.assetId
                onTriggered: EditorState.removeTemplateComposite(templateInfo.assetId)
            }
            ThemedMenuItem {
                // Puts its clips back on the timeline, as Photoshop's Ungroup.
                text: qsTr("Ungroup")
                icon.name: Theme.icons.group
                visible: clipItem.clipData.kind === "composite"
                onTriggered: EditorState.ungroupComposite(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                // Renders it into one video clip.
                text: qsTr("Flatten composite")
                icon.name: Theme.icons.film
                visible: clipItem.clipData.kind === "composite"
                enabled: !EditorState.exportInProgress
                onTriggered: EditorState.flattenComposite(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Make composite")
                icon.name: Theme.icons.layers
                // With several clips selected, Group (at the top) is this same action.
                visible: EditorState.makeCompositeAvailable && EditorState.selection.length <= 1
                onTriggered: EditorState.makeCompositeFromSelection()
            }
            ThemedMenuItem {
                text: EditorState.selection.length > 1 ? qsTr("Transform together")
                                                       : qsTr("Add transform layer")
                icon.name: Theme.icons.group
                visible: EditorState.transformTogetherAvailable && !clipItem.isTransformClip
                onTriggered: EditorState.makeTransformLayerFromSelection()
            }
            ThemedMenuItem {
                // Over everything, for exactly this clip's time: what it grades or masks is the
                // picture under it, and the clip itself is left untouched.
                text: qsTr("Add adjustment layer")
                icon.name: Theme.icons.layers
                visible: ["video", "image", "text"].indexOf(clipItem.clipData.kind) >= 0
                onTriggered: EditorState.addAdjustmentClip(clipItem.clipData.start || 0,
                                                          clipItem.clipData.duration || -1)
            }
            ThemedMenuItem {
                text: qsTr("Select transform layer")
                icon.name: Theme.icons.maximize
                visible: clipItem.hasTransformParent && !clipItem.isTransformClip
                onTriggered: {
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    EditorState.selectTransformParent()
                }
            }
            ThemedMenuItem {
                text: qsTr("Covers…")
                icon.name: Theme.icons.layers
                visible: clipItem.isTransformClip
                onTriggered: {
                    if (!clipItem.selected)
                        EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    if (typeof panel.openClipProperties === "function")
                        panel.openClipProperties()
                }
            }
            ThemedMenuItem {
                text: qsTr("Select covered clips")
                icon.name: Theme.icons.maximize
                visible: clipItem.isTransformClip
                onTriggered: EditorState.selectTransformChildren(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuSeparator { }
            ThemedMenuItem {
                // One Split, for this clip (and its linked audio). A second entry that cut every
                // track sat next to it with almost the same name; the toolbar keeps that one.
                text: qsTr("Split at current time")
                icon.name: Theme.icons.scissors
                shortcutText: "S"
                visible: EditorState.playheadSeconds > clipItem.clipData.start
                        && EditorState.playheadSeconds < clipItem.clipData.start + clipItem.clipData.duration
                onTriggered: EditorState.splitClipAt(clipItem.trackIndex, clipItem.clipIndex,
                                                     EditorState.playheadSeconds)
            }
            ThemedMenuItem {
                text: qsTr("Separate audio")
                icon.name: Theme.icons.audioLines
                // CapCut: only offer extract when the clip still has embedded audio.
                visible: (clipItem.trackType === "video" || clipItem.clipData.kind === "composite")
                         && EditorState.separateAudioAvailable
                onTriggered: EditorState.separateAudioFromSelection()
            }
            ThemedMenuItem {
                text: qsTr("Separate all audio tracks")
                icon.name: Theme.icons.audioLines
                visible: clipItem.trackType === "video" && EditorState.separateAudioAvailable
                         && EditorState.clipAudioStreamCount(clipItem.trackIndex, clipItem.clipIndex) > 1
                onTriggered: EditorState.separateAllAudioTracks(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Convert to edit-friendly format")
                icon.name: Theme.icons.rabbit
                // Converts the bin media, so every clip using it follows along.
                visible: clipItem.mediaAssetId.length > 0 && !clipItem.mediaEditFriendly
                onTriggered: EditorState.bin.convertToConstantFrameRate([clipItem.mediaAssetId])
            }
            ThemedMenuItem {
                text: qsTr("Crop…")
                icon.name: Theme.icons.crop
                // Desktop only: AndroidMain has no crop window for timeline clips.
                visible: (clipItem.clipData.kind === "video" || clipItem.clipData.kind === "image")
                         && typeof clipItem.Window.window.openCrop === "function"
                onTriggered: clipItem.Window.window.openCrop(clipItem.trackIndex, clipItem.clipIndex)
            }
            // CapCut's «Fit to video length» (0.29): the music ends where the video does, in one click.
            ThemedMenuItem {
                text: qsTr("Fit to video length")
                visible: clipItem.clipData.kind === "audio"
                onTriggered: EditorState.fitClipToVideoLength(clipItem.trackIndex, clipItem.clipIndex)
            }
            // Lower thirds (0.29): a label that fits the words and grows with them.
            ThemedMenuItem {
                text: qsTr("Make a label for this text")
                visible: clipItem.clipData.kind === "text"
                onTriggered: EditorState.makeLabelForText(clipItem.trackIndex, clipItem.clipIndex)
            }
            // Lower thirds (0.29): the name only inside its label, the label still drawn.
            ThemedMenuItem {
                text: clipItem.clipData.insideBelow ? qsTr("Show whole again")
                                                     : qsTr("Show only inside the layer below")
                visible: clipItem.clipData.kind !== "audio" && clipItem.clipData.kind !== "adjustment"
                onTriggered: EditorState.showInsideLayerBelow(clipItem.trackIndex, clipItem.clipIndex)
            }
            // After Effects' Split into characters (0.29): one layer per letter, for letter-by-letter animation.
            ThemedMenuItem {
                text: qsTr("Split into letters")
                visible: clipItem.clipData.kind === "text"
                onTriggered: EditorState.splitTextIntoLetters(clipItem.trackIndex, clipItem.clipIndex)
            }
            // After Effects' Create Shapes from Vector Layer (0.30): an SVG (Illustrator's export) as shape parts.
            ThemedMenuItem {
                text: qsTr("Create shapes from vector layer")
                visible: clipItem.clipData.kind === "vector"
                onTriggered: {
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    EditorState.createShapesFromVectorLayer()
                }
            }
            // After Effects' Create Shapes from Text (0.30): one shape layer, a part per letter.
            ThemedMenuItem {
                text: qsTr("Create shapes from text")
                visible: clipItem.clipData.kind === "text"
                onTriggered: {
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    EditorState.createShapesFromText()
                }
            }
            // Every row's keys at once (0.29): a Squash jump writes six rows; picking them key by key was the
            // only way to clear them.
            ThemedContextMenu {
                title: qsTr("Delete keyframes")
                ThemedMenuItem {
                    text: qsTr("After the playhead (all rows)")
                    onTriggered: EditorState.removeClipKeysInRange(clipItem.trackIndex, clipItem.clipIndex,
                                                                   EditorState.playheadSeconds, -1)
                }
                ThemedMenuItem {
                    text: qsTr("Before the playhead (all rows)")
                    onTriggered: EditorState.removeClipKeysInRange(clipItem.trackIndex, clipItem.clipIndex,
                                                                   0, EditorState.playheadSeconds)
                }
                ThemedMenuItem {
                    text: qsTr("All of this clip")
                    onTriggered: EditorState.removeClipKeysInRange(clipItem.trackIndex, clipItem.clipIndex, 0, -1)
                }
            }
            // Also in the clip's menu (0.29, as CapCut), not only as the snowflake on the toolbar.
            ThemedMenuItem {
                text: qsTr("Freeze frame at current time")
                icon.name: Theme.icons.snowflake
                visible: clipItem.clipData.kind === "video"
                onTriggered: {
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    EditorState.freezeFrameAtPlayhead(false)
                }
            }
            // CapCut's clone trick (0.37): the still on a new track above, to the clip's end, nothing pushed.
            ThemedMenuItem {
                text: qsTr("Freeze frame on a new track")
                icon.name: Theme.icons.snowflake
                visible: clipItem.clipData.kind === "video"
                onTriggered: {
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                    EditorState.freezeFrameAtPlayhead(true)
                }
            }
            ThemedMenuItem {
                text: qsTr("Enhance video…")
                icon.name: Theme.icons.sparkles
                // Desktop only: AndroidMain has no restore window.
                visible: clipItem.clipData.kind === "video"
                         && typeof clipItem.Window.window.openRestore === "function"
                onTriggered: clipItem.Window.window.openRestore(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Unlink")
                icon.name: Theme.icons.unlink
                visible: !!clipItem.clipData.linked && EditorState.unlinkAvailable
                onTriggered: EditorState.unlinkSelectedClips()
            }
            ThemedMenuItem {
                text: qsTr("Link")
                icon.name: Theme.icons.link
                // Needs two or more unlinked clips selected (Shift+click to add).
                visible: EditorState.linkAvailable
                onTriggered: EditorState.linkSelectedClips()
            }
            ThemedMenuItem {
                text: qsTr("Merge subtitle clips")
                icon.name: Theme.icons.linkTwo
                visible: clipItem.trackType === "subtitle"
                enabled: EditorState.mergeAvailable
                onTriggered: EditorState.mergeSelectedClips()
            }
            ThemedMenuItem {
                text: qsTr("Merge all subtitles on this track")
                icon.name: Theme.icons.linkTwo
                visible: clipItem.trackType === "subtitle"
                enabled: clipContextMenu.canMergeTrackSubtitles
                onTriggered: EditorState.mergeAllSubtitlesOnTrack(clipItem.trackIndex)
            }
            ThemedMenuItem {
                text: qsTr("Convert to text clips")
                icon.name: Theme.icons.type
                visible: clipItem.trackType === "subtitle"
                onTriggered: EditorState.convertSubtitleToTextClips(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Convert to subtitle")
                icon.name: Theme.icons.captions
                visible: clipItem.trackType === "text" && EditorState.textToSubtitleAvailable
                onTriggered: clipItem.panel.requestConvertTextToSubtitle()
            }
            ThemedMenuSeparator { }
            ThemedMenuItem {
                text: qsTr("Cut")
                shortcutText: "Ctrl+X"
                icon.name: Theme.icons.scissors
                onTriggered: EditorState.cutSelection()
            }
            ThemedMenuItem {
                text: qsTr("Copy")
                shortcutText: "Ctrl+C"
                icon.name: Theme.icons.copy
                onTriggered: EditorState.copySelection()
            }
            ThemedMenuItem {
                text: qsTr("Paste attributes…")
                shortcutText: "Ctrl+Alt+V"
                icon.name: Theme.icons.clipboardPaste
                enabled: clipContextMenu.canPasteAttributes
                onTriggered: EditorState.requestPasteAttributes()
            }
            ThemedMenuItem {
                text: qsTr("Duplicate")
                shortcutText: "Ctrl+D"
                icon.name: Theme.icons.copyPlus
                onTriggered: EditorState.duplicateSelectedClip()
            }
            ThemedMenuItem {
                text: qsTr("Rename…")
                icon.name: Theme.icons.pencil
                onTriggered: clipItem.panel.requestRenameClip(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuSeparator { visible: !clipItem.isTransformClip }
            ThemedMenuItem {
                text: qsTr("Copy effects")
                shortcutText: "Ctrl+Alt+C"
                icon.name: Theme.icons.wand
                visible: clipItem.hasAnyEffects
                onTriggered: EditorState.copyClipEffectsToClipboard(clipItem.trackIndex,
                                                                    clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Paste effects")
                shortcutText: "Ctrl+Shift+V"
                icon.name: Theme.icons.clipboardPaste
                visible: !clipItem.isTransformClip
                enabled: clipContextMenu.canPasteEffects
                onTriggered: EditorState.pasteEffectsFromClipboard(clipItem.trackIndex,
                                                                   clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Save effects as preset…")
                icon.name: Theme.icons.save
                visible: clipItem.hasAnyEffects
                onTriggered: clipItem.panel.requestSaveEffectPreset(clipItem.trackIndex,
                                                                     clipItem.clipIndex)
            }
            ThemedMenuSeparator { visible: clipItem.clipData.kind === "adjustment" && !clipItem.isTransformClip }
            ThemedMenuItem {
                text: qsTr("Unlink from clip")
                icon.name: Theme.icons.unlink
                visible: clipItem.pinnedToClip
                onTriggered: EditorState.unlinkAdjustment(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuItem {
                text: qsTr("Move to its own track")
                icon.name: Theme.icons.layers
                // Only meaningful for a nested one: a standalone adjustment already has one.
                visible: clipItem.clipData.kind === "adjustment"
                         && clipItem.panel.tracks[clipItem.trackIndex].isAdjustmentLane === true
                onTriggered: EditorState.moveAdjustmentToOwnTrack(clipItem.trackIndex,
                                                                  clipItem.clipIndex)
            }
            ThemedMenuItem {
                // After Effects' Solid Settings (Ctrl+Shift+Y there), on a solid (0.25).
                text: qsTr("Solid settings…")
                visible: {
                    void EditorState.tracksRevision
                    return clipItem.clipData.kind === "shape"
                           && !!EditorState.solidSettings(clipItem.trackIndex, clipItem.clipIndex).name
                }
                height: visible ? implicitHeight : 0
                onTriggered: clipItem.panel.openSolidSettings(clipItem.trackIndex, clipItem.clipIndex)
            }
            // After Effects' Parent column and Motion Blur switch (0.26), for anything drawn.
            ThemedMenuSeparator {
                visible: clipItem.trackType !== "audio" && clipItem.clipData.kind !== "adjustment"
            }
            // The After Effects tools (Parent, mattes, motion blur, auto-orient, time remap) in one
            // submenu: at the top level they buried Split, Copy and Delete for a beginner.
            ThemedContextMenu {
                id: advancedMenu
                title: qsTr("Advanced")
                ThemedContextMenu {
                    id: parentMenu
                    title: qsTr("Parent")
                    property var options: []
                    property var info: ({})
                    onAboutToShow: {
                        info = EditorState.clipMotionInfo(clipItem.trackIndex, clipItem.clipIndex)
                        options = EditorState.clipParentOptions(clipItem.trackIndex, clipItem.clipIndex)
                    }
                    ThemedMenuItem {
                        text: qsTr("None")
                        icon.name: !parentMenu.info.parentId ? Theme.icons.check : ""
                        onTriggered: EditorState.setClipParent(clipItem.trackIndex, clipItem.clipIndex, -1, -1)
                    }
                    Instantiator {
                        model: parentMenu.options
                        delegate: ThemedMenuItem {
                            required property var modelData
                            text: modelData.name
                            icon.name: parentMenu.info.parentId === modelData.id ? Theme.icons.check
                                       : modelData.nullObject ? Theme.icons.locateFixed : ""
                            onTriggered: EditorState.setClipParent(clipItem.trackIndex, clipItem.clipIndex,
                                                                   modelData.track, modelData.clip)
                        }
                        onObjectAdded: (index, object) => parentMenu.insertItem(index + 1, object)
                        onObjectRemoved: (index, object) => parentMenu.removeItem(object)
                    }
                }
                // A shape (or a text, a photo) as the mask of any other clip (0.26): fixed on screen, so
                // the clip appears out of nothing as it moves through it, or stuck to that clip.
                // A Menu cannot hide a submenu, so the two are made only for the kinds that offer them,
                // and slotted in under Parent.
                Instantiator {
                    model: ["shape", "text", "image"].indexOf(clipItem.clipData.kind) >= 0 ? [false, true] : []
                    delegate: ThemedContextMenu {
                        id: matteMenu
                        required property bool modelData
                        title: modelData ? qsTr("Use as mask stuck to") : qsTr("Use as fixed mask of")
                        property var options: []
                        onAboutToShow: options = EditorState.matteTargetOptions(clipItem.trackIndex, clipItem.clipIndex)
                        Instantiator {
                            model: matteMenu.options
                            delegate: ThemedMenuItem {
                                required property var modelData
                                text: modelData.name
                                onTriggered: EditorState.useAsMatteFor(clipItem.trackIndex, clipItem.clipIndex,
                                                                       modelData.track, modelData.clip,
                                                                       matteMenu.modelData)
                            }
                            onObjectAdded: (index, object) => matteMenu.insertItem(index, object)
                            onObjectRemoved: (index, object) => matteMenu.removeItem(object)
                        }
                    }
                    onObjectAdded: (index, object) => {
                        let at = advancedMenu.count
                        for (let i = 0; i < advancedMenu.count; ++i) {
                            const item = advancedMenu.itemAt(i)
                            if (item && item.subMenu === parentMenu)
                                at = i + 1
                        }
                        advancedMenu.insertMenu(at + index, object)
                    }
                    onObjectRemoved: (index, object) => advancedMenu.removeMenu(object)
                }
                ThemedMenuItem {
                    text: qsTr("Motion blur")
                    readonly property bool on: {
                        void EditorState.tracksRevision
                        return !!EditorState.clipMotionInfo(clipItem.trackIndex, clipItem.clipIndex).motionBlur
                    }
                    icon.name: on ? Theme.icons.check : ""
                    visible: clipItem.trackType !== "audio" && clipItem.clipData.kind !== "adjustment"
                    height: visible ? implicitHeight : 0
                    onTriggered: EditorState.setClipMotionBlur(clipItem.trackIndex, clipItem.clipIndex, !on)
                }
                ThemedMenuItem {
                    // After Effects' Auto-Orient: turn to face the way the clip moves (0.26).
                    text: qsTr("Auto-orient along path")
                    readonly property bool on: {
                        void EditorState.tracksRevision
                        return !!EditorState.clipMotionInfo(clipItem.trackIndex, clipItem.clipIndex).autoOrient
                    }
                    icon.name: on ? Theme.icons.check : ""
                    visible: clipItem.trackType !== "audio" && clipItem.clipData.kind !== "adjustment"
                    height: visible ? implicitHeight : 0
                    onTriggered: EditorState.setClipAutoOrient(clipItem.trackIndex, clipItem.clipIndex, !on)
                }
                ThemedMenuItem {
                    // After Effects' Time Remapping (Ctrl+Alt+T there): a Time remap row whose keys say
                    // which moment of the video shows when (0.26).
                    text: qsTr("Time remapping")
                    readonly property bool on: {
                        void EditorState.tracksRevision
                        return !!EditorState.clipMotionInfo(clipItem.trackIndex, clipItem.clipIndex).timeRemap
                    }
                    icon.name: on ? Theme.icons.check : ""
                    visible: clipItem.clipData.kind === "video" || clipItem.clipData.kind === "composite"
                    height: visible ? implicitHeight : 0
                    onTriggered: EditorState.setClipTimeRemap(clipItem.trackIndex, clipItem.clipIndex, !on)
                }
            }
            ThemedMenuItem {
                // Premiere-style: the fades become points on the volume line (0.25).
                text: qsTr("Fades to volume keyframes")
                visible: {
                    void EditorState.tracksRevision
                    return (clipItem.trackType === "audio" || clipItem.clipData.kind === "video")
                           && EditorState.clipHasSoundFades(clipItem.trackIndex, clipItem.clipIndex)
                }
                height: visible ? implicitHeight : 0
                onTriggered: EditorState.convertFadesToVolumeKeys(clipItem.trackIndex, clipItem.clipIndex)
            }
            ThemedMenuSeparator { }
            ThemedMenuItem {
                text: qsTr("Delete")
                shortcutText: qsTr("Del")
                icon.name: Theme.icons.trash
                onTriggered: EditorState.deleteSelectedClip()
            }
        }
    }


    // The volume line over an audio clip's waveform, as Premiere's (0.25).
    ClipVolumeLine {
        anchors.fill: parent
        anchors.topMargin: 3
        anchors.bottomMargin: 3
        z: 30
        visible: clipItem.trackType === "audio" && !clipItem.touchMode && clipItem.width > 12
                 && clipItem.height >= 24
        trackIndex: clipItem.trackIndex
        clipIndex: clipItem.clipIndex
        clipStart: clipItem.effectiveStart
        pxPerSecond: clipItem.panel.pxPerSecond
        staticGain: {
            void EditorState.tracksRevision
            return EditorState.propertyValueAt(clipItem.trackIndex, clipItem.clipIndex, "volume",
                                               clipItem.effectiveStart, 1.0)
        }
    }

    // Fade dots sit above trim handles so they stay
    // grabable at the corners (zero fade). Trim the
    // edge below the dots; grab the dots to fade.
    Rectangle {
        id: fadeInHandle
        width: clipItem.fadeHandleSize
        height: clipItem.fadeHandleSize
        radius: clipItem.fadeHandleSize / 2
        y: 2
        z: 40
        visible: clipItem.timelineFadeHandles && clipItem.selected
                 && clipItem.width > clipItem.fadeHandleMinWidth
        color: Theme.primary
        border.color: Theme.onMedia
        border.width: 2

        Binding {
            target: fadeInHandle
            property: "x"
            when: !fadeInMouse.pressed
            value: Math.max(clipItem.fadeHandleInset,
                            Math.min(clipItem.width - clipItem.fadeHandleInset - fadeInHandle.width,
                                     (clipItem.clipData.fadeIn || 0) * panel.pxPerSecond - fadeInHandle.width / 2))
        }

        MouseArea {
            id: fadeInMouse
            anchors.fill: parent
            anchors.leftMargin: -6
            anchors.rightMargin: -6
            anchors.topMargin: -6
            anchors.bottomMargin: clipItem.height < 35 ? 4 : -6
            z: 1
            preventStealing: true
            hoverEnabled: true
            cursorShape: Qt.SizeHorCursor
            onPressed: (mouse) => {
                // On a short clip (a text track) the dot's reach covered most of the edge, so trimming the
                // end caught the fade instead (0.37): a press on the clip's own edge goes on to the trim.
                const px = mapToItem(clipItem, mouse.x, mouse.y).x
                if (clipItem.height < 35 && px < 5) {
                    mouse.accepted = false
                    return
                }
                Qt.callLater(function() { clipItem.forceActiveFocus() })
                mouse.accepted = true
                EditorState.beginPreviewDrag(qsTr("Adjust fade"))
            }
            onPositionChanged: (mouse) => {
                if (!pressed)
                    return
                const px = Math.max(0, Math.min(clipItem.width,
                                                mapToItem(clipItem, mouse.x, mouse.y).x))
                fadeInHandle.x = Math.max(clipItem.fadeHandleInset,
                                          Math.min(clipItem.width - clipItem.fadeHandleInset
                                                   - fadeInHandle.width,
                                                   px - fadeInHandle.width / 2))
                EditorState.previewSetClipFade(clipItem.trackIndex, clipItem.clipIndex,
                                               px / panel.pxPerSecond,
                                               clipItem.clipData.fadeOut || 0)
            }
            onReleased: EditorState.commitPreviewDrag()
            onCanceled: EditorState.cancelPreviewDrag()

            HoverHandler { cursorShape: Qt.SizeHorCursor }

            Loader {
                anchors.fill: parent
                active: clipItem.tooltipsActive
                sourceComponent: Component {
                    ThemedToolTip {
                        visible: fadeInMouse.pressed || fadeInMouse.containsMouse
                        text: qsTr("Fade in %1s").arg((clipItem.clipData.fadeIn || 0).toFixed(2))
                    }
                }
            }
        }
    }

    Rectangle {
        id: fadeOutHandle
        width: clipItem.fadeHandleSize
        height: clipItem.fadeHandleSize
        radius: clipItem.fadeHandleSize / 2
        y: 2
        z: 40
        visible: clipItem.timelineFadeHandles && clipItem.selected
                 && clipItem.width > clipItem.fadeHandleMinWidth
        color: Theme.primary
        border.color: Theme.onMedia
        border.width: 2

        Binding {
            target: fadeOutHandle
            property: "x"
            when: !fadeOutMouse.pressed
            value: Math.max(clipItem.fadeHandleInset,
                            Math.min(clipItem.width - clipItem.fadeHandleInset - fadeOutHandle.width,
                                     clipItem.width - (clipItem.clipData.fadeOut || 0) * panel.pxPerSecond - fadeOutHandle.width / 2))
        }

        MouseArea {
            id: fadeOutMouse
            anchors.fill: parent
            anchors.leftMargin: -6
            anchors.rightMargin: -6
            anchors.topMargin: -6
            anchors.bottomMargin: clipItem.height < 35 ? 4 : -6
            z: 1
            preventStealing: true
            hoverEnabled: true
            cursorShape: Qt.SizeHorCursor
            onPressed: (mouse) => {
                // On a short clip (a text track) the dot's reach covered most of the edge, so trimming the
                // end caught the fade instead (0.37): a press on the clip's own edge goes on to the trim.
                const px = mapToItem(clipItem, mouse.x, mouse.y).x
                if (clipItem.height < 35 && px > clipItem.width - 5) {
                    mouse.accepted = false
                    return
                }
                Qt.callLater(function() { clipItem.forceActiveFocus() })
                mouse.accepted = true
                EditorState.beginPreviewDrag(qsTr("Adjust fade"))
            }
            onPositionChanged: (mouse) => {
                if (!pressed)
                    return
                const px = Math.max(0, Math.min(clipItem.width,
                                                mapToItem(clipItem, mouse.x, mouse.y).x))
                fadeOutHandle.x = Math.max(clipItem.fadeHandleInset,
                                           Math.min(clipItem.width - clipItem.fadeHandleInset
                                                    - fadeOutHandle.width,
                                                    px - fadeOutHandle.width / 2))
                EditorState.previewSetClipFade(clipItem.trackIndex, clipItem.clipIndex,
                                               clipItem.clipData.fadeIn || 0,
                                               Math.max(0, (clipItem.width - px) / panel.pxPerSecond))
            }
            onReleased: EditorState.commitPreviewDrag()
            onCanceled: EditorState.cancelPreviewDrag()

            HoverHandler { cursorShape: Qt.SizeHorCursor }

            Loader {
                anchors.fill: parent
                active: clipItem.tooltipsActive
                sourceComponent: Component {
                    ThemedToolTip {
                        visible: fadeOutMouse.pressed || fadeOutMouse.containsMouse
                        text: qsTr("Fade out %1s").arg((clipItem.clipData.fadeOut || 0).toFixed(2))
                    }
                }
            }
        }
    }

    Rectangle {
        id: leftTrimHandle
        // Thin edge bar; hotspots still use the wide Theme width when idle.
        // The pointer gets a hairline to trim to; a finger covers the bar anyway, so on touch it
        // stays full width and keeps its grip.
        width: !clipItem.touchMode
               && (leftTrimMouse.containsMouse || leftTrimHover.hovered || leftTrimMouse.pressed)
               ? Math.max(2, clipItem.trimHandleWidth * 0.35)
               : clipItem.trimHandleWidth
        radius: clipItem.touchMode ? Theme.radiusXs : 0

        // Grip notch: says "this edge moves" without a tooltip, which touch cannot show.
        Rectangle {
            anchors.centerIn: parent
            visible: clipItem.touchMode && clipItem.showTrimHandles
            width: 3
            height: Math.min(16, parent.height * 0.4)
            radius: 1.5
            color: Theme.onMedia
            opacity: 0.9
        }
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        color: clipItem.showTrimHandles ? Theme.primary : "transparent"
        opacity: !clipItem.showTrimHandles ? 0
                 : (leftTrimMouse.containsMouse || leftTrimHover.hovered || leftTrimMouse.pressed)
                   ? 1.0 : 0.85

        Behavior on opacity {
            enabled: clipItem.showTrimHandles
            NumberAnimation { duration: Theme.durationFast; easing.type: Theme.easing }
        }
        Behavior on width {
            enabled: clipItem.showTrimHandles
            NumberAnimation { duration: Theme.durationFast; easing.type: Theme.easing }
        }

        Loader {
            anchors.fill: parent
            active: clipItem.tooltipsActive
            sourceComponent: Component {
                ThemedToolTip {
                    text: qsTr("Drag to trim the start")
                    visible: clipItem.showTrimHandles
                             && (leftTrimMouse.containsMouse || leftTrimHover.hovered)
                             && !leftTrimMouse.pressed
                }
            }
        }
        z: 30

        MouseArea {
            id: leftTrimMouse
            // The hot zone keeps the idle bar's width: tied to the bar, it shrank with the hairline
            // the hover draws, the pointer fell out, the bar grew back, and so on (it shook under the
            // fade dot: Jorge, 0.26).
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: clipItem.trimHandleWidth + clipItem.trimHotspotExtra + 4
            anchors.leftMargin: -clipItem.trimHotspotExtra
            // Leave the top corner for the fade-in dot.
            anchors.topMargin: clipItem.timelineFadeHandles && clipItem.showTrimHandles
                               && !clipItem.touchMode ? (clipItem.height < 35 ? 10 : 16) : -6
            anchors.bottomMargin: -6
            // Same reason as the move drag: these are ~38px strips at both edges of
            // every clip and they hold the grab, so on touch they turned each clip
            // boundary into another place the timeline could not be panned. Only the
            // selected clip — the one actually showing trim handles — arms them.
            enabled: !clipItem.touchMode || clipItem.showTrimHandles
            preventStealing: true
            hoverEnabled: true
            cursorShape: Qt.BlankCursor

            HoverHandler {
                id: leftTrimHover
                cursorShape: Qt.BlankCursor
            }

            // Last position this edge was actually committed at, in whole pixels. A high-polling
            // mouse delivers several positionChanged per frame, and each one used to mutate the
            // project and rebuild the whole timeline model. Same idiom the move drag uses above.
            property int lastTrimPx: -2147483647
            // Where the edge was last asked to go. Negative means the gesture never moved it,
            // so there is nothing to commit.
            property real lastTrimSeconds: -1
            // Set while this handle owns an open preview drag, so the drag is closed exactly
            // once however the gesture ends.
            property bool trimming: false

            onPressed: (mouse) => {
                Qt.callLater(function() { clipItem.forceActiveFocus() })
                const wasSelected = clipItem.selected
                Haptics.reset()
                clipItem.beginEdgeGesture(leftTrimMouse, mouse)
                if (!clipItem.selected)
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                if (!wasSelected)
                    Haptics.select()
                // One undo entry and one dirty mark for the whole drag. Without this a trim was
                // invisible to both: it never moved the undo stack index, and the dirty flag is
                // only ever set from that index changing — so trimming, closing, and being asked
                // nothing about saving lost the work outright.
                EditorState.beginPreviewDrag(qsTr("Trim clip"))
                EditorState.beginTrimGesture(clipItem.trackIndex, clipItem.clipIndex, -1)
                lastTrimPx = -2147483647
                lastTrimSeconds = -1
                trimming = true
            }
            onPositionChanged: (mouse) => {
                if (!pressed)
                    return
                // A vertical drag on this strip is someone reaching for another layer, not for
                // this clip's in point.
                if (clipItem.edgeGestureScrolled(leftTrimMouse, mouse))
                    return
                const end = (clipItem.clipData.start || 0)
                            + (clipItem.clipData.duration || 0)
                const raw = mapToItem(trackRow, mouse.x, mouse.y).x / panel.pxPerSecond
                // Floor duration so the clip stays at least
                // clipMinWidth; handles remain draggable to extend.
                const newStart = Math.max(0, Math.min(raw, end - clipItem.minDurationSeconds))
                const px = Math.round(newStart * panel.pxPerSecond)
                if (px === lastTrimPx)
                    return
                lastTrimPx = px
                lastTrimSeconds = newStart
                // Previewed, not applied. The reply reports what the trim would do -- snapping
                // and every limit that can stop this edge live inside it, and the one the user
                // needs told, the source running out, has no cue on screen at all.
                const p = EditorState.previewTrimLeft(clipItem.trackIndex, clipItem.clipIndex,
                                                      newStart)
                if (p.ok && p.changed) {
                    clipItem.trimPreviewStart = p.start
                    clipItem.trimPreviewDuration = p.duration
                    clipItem.trimPreviewIn = p.inPoint
                    clipItem.trimPreviewOut = p.outPoint
                    clipItem.trimPreviewActive = true
                    panel.setTrimFollow(clipItem.clipData.linkId, clipItem.clipData.id,
                                        p.start, p.duration, p.inPoint, p.outPoint,
                                        p.rippleIds, p.rippleDelta)
                }
                Haptics.trimStep(p.ok ? p.outcome : 0)
            }
            onReleased: {
                Haptics.reset()
                if (trimming) {
                    trimming = false
                    // The one and only edit of the gesture. Dropping the preview first so the
                    // geometry bindings are reading the project again by the time it lands.
                    clipItem.trimPreviewActive = false
                    panel.clearTrimFollow()
                    // One call, so the edit, the undo push and finishEdit announce the timeline
                    // once between them rather than three times.
                    EditorState.commitTrim(clipItem.trackIndex, clipItem.clipIndex,
                                           -1, lastTrimSeconds)
                }
            }
            onCanceled: {
                Haptics.reset()
                if (trimming) {
                    trimming = false
                    clipItem.trimPreviewActive = false
                    panel.clearTrimFollow()
                    EditorState.endTrimGesture()
                    EditorState.cancelPreviewDrag()
                }
            }
        }
    }

    Rectangle {
        id: rightTrimHandle
        // The pointer gets a hairline to trim to; a finger covers the bar anyway, so on touch it
        // stays full width and keeps its grip.
        width: !clipItem.touchMode
               && (rightTrimMouse.containsMouse || rightTrimHover.hovered || rightTrimMouse.pressed)
               ? Math.max(2, clipItem.trimHandleWidth * 0.35)
               : clipItem.trimHandleWidth
        radius: clipItem.touchMode ? Theme.radiusXs : 0

        // Grip notch: says "this edge moves" without a tooltip, which touch cannot show.
        Rectangle {
            anchors.centerIn: parent
            visible: clipItem.touchMode && clipItem.showTrimHandles
            width: 3
            height: Math.min(16, parent.height * 0.4)
            radius: 1.5
            color: Theme.onMedia
            opacity: 0.9
        }
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        color: clipItem.showTrimHandles ? Theme.primary : "transparent"
        opacity: !clipItem.showTrimHandles ? 0
                 : (rightTrimMouse.containsMouse || rightTrimHover.hovered || rightTrimMouse.pressed)
                   ? 1.0 : 0.85

        Behavior on opacity {
            enabled: clipItem.showTrimHandles
            NumberAnimation { duration: Theme.durationFast; easing.type: Theme.easing }
        }
        Behavior on width {
            enabled: clipItem.showTrimHandles
            NumberAnimation { duration: Theme.durationFast; easing.type: Theme.easing }
        }

        Loader {
            anchors.fill: parent
            active: clipItem.tooltipsActive
            sourceComponent: Component {
                ThemedToolTip {
                    text: qsTr("Drag to trim the end")
                    visible: clipItem.showTrimHandles
                             && (rightTrimMouse.containsMouse || rightTrimHover.hovered)
                             && !rightTrimMouse.pressed
                }
            }
        }
        z: 30

        MouseArea {
            id: rightTrimMouse
            // Same fixed hot zone as the start's.
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: clipItem.trimHandleWidth + clipItem.trimHotspotExtra + 4
            anchors.rightMargin: -clipItem.trimHotspotExtra
            // Leave the top corner for the fade-out dot.
            anchors.topMargin: clipItem.timelineFadeHandles && clipItem.showTrimHandles
                               && !clipItem.touchMode ? (clipItem.height < 35 ? 10 : 16) : -6
            anchors.bottomMargin: -6
            // Same reason as the move drag: these are ~38px strips at both edges of
            // every clip and they hold the grab, so on touch they turned each clip
            // boundary into another place the timeline could not be panned. Only the
            // selected clip — the one actually showing trim handles — arms them.
            enabled: !clipItem.touchMode || clipItem.showTrimHandles
            preventStealing: true
            hoverEnabled: true
            cursorShape: Qt.BlankCursor

            HoverHandler {
                id: rightTrimHover
                cursorShape: Qt.BlankCursor
            }

            // See the matching properties on the left handle.
            property int lastTrimPx: -2147483647
            // Where the edge was last asked to go. Negative means the gesture never moved it,
            // so there is nothing to commit.
            property real lastTrimSeconds: -1
            property bool trimming: false

            onPressed: (mouse) => {
                Qt.callLater(function() { clipItem.forceActiveFocus() })
                const wasSelected = clipItem.selected
                Haptics.reset()
                clipItem.beginEdgeGesture(rightTrimMouse, mouse)
                if (!clipItem.selected)
                    EditorState.selectClip(clipItem.trackIndex, clipItem.clipIndex)
                if (!wasSelected)
                    Haptics.select()
                EditorState.beginPreviewDrag(qsTr("Trim clip"))
                EditorState.beginTrimGesture(clipItem.trackIndex, clipItem.clipIndex, 1)
                lastTrimPx = -2147483647
                lastTrimSeconds = -1
                trimming = true
            }
            onPositionChanged: (mouse) => {
                if (!pressed)
                    return
                if (clipItem.edgeGestureScrolled(rightTrimMouse, mouse))
                    return
                const start = clipItem.clipData.start || 0
                const raw = mapToItem(trackRow, mouse.x, mouse.y).x / panel.pxPerSecond
                const newEnd = Math.max(raw, start + clipItem.minDurationSeconds)
                const px = Math.round(newEnd * panel.pxPerSecond)
                if (px === lastTrimPx)
                    return
                lastTrimPx = px
                lastTrimSeconds = newEnd
                // See the left handle: previewed here, committed once on release.
                const p = EditorState.previewTrimRight(clipItem.trackIndex, clipItem.clipIndex,
                                                       newEnd)
                if (p.ok && p.changed) {
                    clipItem.trimPreviewStart = p.start
                    clipItem.trimPreviewDuration = p.duration
                    clipItem.trimPreviewIn = p.inPoint
                    clipItem.trimPreviewOut = p.outPoint
                    clipItem.trimPreviewActive = true
                    panel.setTrimFollow(clipItem.clipData.linkId, clipItem.clipData.id,
                                        p.start, p.duration, p.inPoint, p.outPoint,
                                        p.rippleIds, p.rippleDelta)
                }
                Haptics.trimStep(p.ok ? p.outcome : 0)
            }
            onReleased: {
                Haptics.reset()
                if (trimming) {
                    trimming = false
                    // The one and only edit of the gesture. Dropping the preview first so the
                    // geometry bindings are reading the project again by the time it lands.
                    clipItem.trimPreviewActive = false
                    panel.clearTrimFollow()
                    // One call, so the edit, the undo push and finishEdit announce the timeline
                    // once between them rather than three times.
                    EditorState.commitTrim(clipItem.trackIndex, clipItem.clipIndex,
                                           1, lastTrimSeconds)
                }
            }
            onCanceled: {
                Haptics.reset()
                if (trimming) {
                    trimming = false
                    clipItem.trimPreviewActive = false
                    panel.clearTrimFollow()
                    EditorState.endTrimGesture()
                    EditorState.cancelPreviewDrag()
                }
            }
        }
    }

    // ----- After Effects' pick whip and Parent (0.26) -------------------------------------------
    // Which clip this one follows, shown on the clip as "↳ name".
    readonly property string parentName: {
        void EditorState.tracksRevision
        if (clipItem.trackType === "audio" || clipItem.clipData.kind === "adjustment")
            return ""
        return EditorState.clipMotionInfo(clipItem.trackIndex, clipItem.clipIndex).parentName || ""
    }
    Text {
        visible: clipItem.parentName.length > 0 && clipItem.width > 60 && clipItem.height >= 24
        anchors.left: parent.left
        anchors.leftMargin: 6
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 3
        width: parent.width - 30
        z: 35
        elide: Text.ElideRight
        text: "↳ " + clipItem.parentName
        color: Qt.rgba(1, 1, 1, 0.9)
        font.family: Theme.fontFamily
        font.pixelSize: Theme.fontSizeXs
    }

    // The spiral: drag it onto another clip and this one follows it; dropped on nothing, it
    // unlinks. On every layer in Pro, as After Effects' Parent column (0.30: only the selected clip
    // had it and it was not found, tests #11); faint on the others until the pointer is on it.
    Item {
        id: pickWhip
        visible: (clipItem.selected || EditorState.preferences.proMode) && !clipItem.touchMode
                 && clipItem.trackType !== "audio"
                 && clipItem.clipData.kind !== "adjustment" && clipItem.width > 40 && clipItem.height >= 20
        width: 16
        height: 16
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        z: 60
        property var line: null

        // The clip item under a point of the window, if any. Only the clip items themselves are
        // measured: the rows and columns that hold them can be zero-sized with their children laid out
        // past their edges, and pruning by those boxes never reached a clip (0.30 tests E41: the whip
        // drew its line and dropped onto the null without linking).
        function clipItemAt(item, gx, gy) {
            if (!item || !item.visible)
                return null
            const kids = item.children
            for (let i = kids.length - 1; i >= 0; --i) {
                const k = kids[i]
                if (!k || !k.visible)
                    continue
                if (k.clipData !== undefined && k.trackIndex !== undefined && k.clipIndex !== undefined) {
                    if (k === clipItem || k.width <= 0 || k.height <= 0)
                        continue
                    const p = k.mapFromItem(null, gx, gy)
                    if (p.x >= 0 && p.y >= 0 && p.x <= k.width && p.y <= k.height)
                        return k
                    continue
                }
                const inner = clipItemAt(k, gx, gy)
                if (inner)
                    return inner
            }
            return null
        }

        IconGlyph {
            anchors.centerIn: parent
            glyph: "pick-whip"
            iconSize: 16
            iconColor: whipArea.containsMouse || whipArea.pressed ? Theme.primary
                       : Qt.rgba(1, 1, 1, clipItem.selected || clipItem.parentName.length > 0 ? 0.95 : 0.7)
        }
        MouseArea {
            id: whipArea
            anchors.fill: parent
            anchors.margins: -3
            hoverEnabled: true
            preventStealing: true
            cursorShape: Qt.PointingHandCursor
            onPressed: mouse => {
                const root = clipItem.Window.window ? clipItem.Window.window.contentItem : null
                if (!root)
                    return
                const start = pickWhip.mapToItem(root, pickWhip.width / 2, pickWhip.height / 2)
                pickWhip.line = Qt.createQmlObject('import QtQuick; Canvas { z: 100000; property point a; property point b; '
                    + 'onPaint: { const c = getContext("2d"); c.reset(); c.strokeStyle = "' + Theme.primary + '"; c.lineWidth = 2; '
                    + 'c.beginPath(); c.moveTo(a.x, a.y); c.lineTo(b.x, b.y); c.stroke(); c.beginPath(); c.arc(b.x, b.y, 4, 0, 6.3); c.fill() } }',
                    root)
                pickWhip.line.anchors.fill = root
                pickWhip.line.a = start
                pickWhip.line.b = start
                pickWhip.line.requestPaint()
            }
            onPositionChanged: mouse => {
                if (!pressed || !pickWhip.line)
                    return
                const root = clipItem.Window.window.contentItem
                pickWhip.line.b = whipArea.mapToItem(root, mouse.x, mouse.y)
                pickWhip.line.requestPaint()
            }
            onReleased: mouse => {
                const root = clipItem.Window.window ? clipItem.Window.window.contentItem : null
                if (pickWhip.line) {
                    pickWhip.line.destroy()
                    pickWhip.line = null
                }
                if (!root)
                    return
                // Clips are drawn by the track renderer and only the active ones have an item (the
                // null had none: 0.30 tests E41), so the layer is found by its place on the timeline.
                const g = whipArea.mapToItem(null, mouse.x, mouse.y)
                const hit = clipItem.panel && clipItem.panel.clipAtScenePoint
                            ? clipItem.panel.clipAtScenePoint(g.x, g.y) : null
                let target = hit && !(hit.track === clipItem.trackIndex && hit.clip === clipItem.clipIndex)
                             ? { "trackIndex": hit.track, "clipIndex": hit.clip } : null
                if (!target)
                    target = pickWhip.clipItemAt(clipItem.panel, g.x, g.y)
                if (target)
                    EditorState.setClipParent(clipItem.trackIndex, clipItem.clipIndex, target.trackIndex, target.clipIndex)
                else if (clipItem.parentName.length > 0)
                    EditorState.setClipParent(clipItem.trackIndex, clipItem.clipIndex, -1, -1)
            }
        }
        ThemedToolTip {
            visible: whipArea.containsMouse && !whipArea.pressed
            text: qsTr("Drag onto another layer to make it the parent (After Effects' pick whip)")
        }
    }

}
