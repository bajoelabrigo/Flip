import QtQuick
import QtQuick.Window
import QtQuick.Controls.Basic
import Drift
import ".."

// Timeline toolbar: transport, user-arranged edit actions with a More menu, timeline
// switcher (main / composites), snap/ripple toggles, zoom controls and the overview toggle. Zoom and the
// time readout are read from and written back to the owning TimelinePanel via `panel`.
// New tracks are added from the plus button above the track headers.
Item {
    id: toolbar

    // Owning TimelinePanel; provides zoom (read/write via setZoom), zoom bounds and formatTime.
    property var panel

    height: Theme.timelineToolbarHeight

    // Appends an action's current binding to its tooltip. Every action here has one,
    // but only the header's Save button used to show it, so the keyboard route to
    // anything on this toolbar was undiscoverable. Rebound keys follow automatically
    // because shortcutFor reads the live map.
    function withShortcut(label, actionId) {
        const key = EditorState.shortcutFor(actionId)
        return key.length > 0 ? qsTr("%1 (%2)").arg(label).arg(key) : label
    }

    Rectangle {
        anchors.bottom: parent.bottom
        width: parent.width
        height: 1
        color: Theme.panelBorder
    }

    // Every customisable edit action, keyed by the id stored in the toolbar layout.
    // `tip` is the longer toolbar tooltip where the menu label alone would be too terse.
    readonly property var actionMeta: ({
        "select": { glyph: Theme.icons.mousePointer, label: qsTr("Select"),
                    tip: qsTr("Select — normal editing"), shortcut: "selectTool" },
        "cut": { glyph: Theme.icons.scissors, label: qsTr("Cut mode"),
                 tip: qsTr("Cut mode — click a clip to split it"), shortcut: "bladeTool" },
        "separateAudio": { glyph: Theme.icons.audioLines, label: qsTr("Show audio on separate track"),
                           shortcut: "separateAudio" },
        "unlink": { glyph: Theme.icons.unlink, label: qsTr("Unlink video and audio"),
                    shortcut: "unlink" },
        "link": { glyph: Theme.icons.link, label: qsTr("Link selected clips"), shortcut: "link" },
        "trimStart": { glyph: Theme.icons.trimStart, label: qsTr("Trim start"),
                       tip: qsTr("Trim start — click a clip to drop everything left of the cut") },
        "trimEnd": { glyph: Theme.icons.trimEnd, label: qsTr("Trim end"),
                     tip: qsTr("Trim end — click a clip to drop everything right of the cut") },
        // The two a beginner reaches for first carry their names, as in CapCut.
        "split": { glyph: "square-split-horizontal", label: qsTr("Split"), caption: qsTr("Split"),
                   tip: qsTr("Split at the current time"), shortcut: "split" },
        "deleteLeft": { glyph: Theme.icons.trimStart, label: qsTr("Delete left"),
                        tip: qsTr("Delete left — remove the selected clip's part before the current time"),
                        shortcut: "deleteLeft" },
        "deleteRight": { glyph: Theme.icons.trimEnd, label: qsTr("Delete right"),
                         tip: qsTr("Delete right — remove the selected clip's part after the current time"),
                         shortcut: "deleteRight" },
        "flip": { glyph: "flip-horizontal-2", label: qsTr("Mirror"), tip: qsTr("Mirror the selected clip") },
        // Shown only while a clip they apply to is selected, as in CapCut.
        "crop": { glyph: Theme.icons.crop, label: qsTr("Crop"), tip: qsTr("Crop the selected video") },
        "transform": { glyph: "flip-horizontal-2", label: qsTr("Reverse, mirror, rotate"),
                       tip: qsTr("Reverse, mirror or rotate the selected clip"), menu: true },
        "transcribe": { glyph: Theme.icons.captions, label: qsTr("Transcription"),
                        tip: qsTr("Transcription — create captions from what is said") },
        "cutSilences": { glyph: "scissors-line-dashed", label: qsTr("Remove silences"),
                         tip: qsTr("Remove silences and filler words — keep only the spoken parts (eh, mmm and long pauses go)") },
        "removeBg": { glyph: "eraser", label: qsTr("Remove background"),
                      tip: qsTr("Remove background — cut out the person or subject") },
        "enhanceAudio": { glyph: "audio-waveform", label: qsTr("Enhance audio"),
                          tip: qsTr("Enhance audio — reduce noise or enhance the voice"), menu: true },
        "enhanceVideo": { glyph: Theme.icons.sparkles, label: qsTr("Enhance video"),
                          tip: qsTr("Enhance video — sharper, cleaner picture (HD)") },
        "rotate": { glyph: "rotate-cw-square", label: qsTr("Rotate"), tip: qsTr("Rotate the selected clip 90°") },
        "undo": { glyph: Theme.icons.undo, label: qsTr("Undo"), shortcut: "undo" },
        "redo": { glyph: Theme.icons.redo, label: qsTr("Redo"), shortcut: "redo" },
        "delete": { glyph: Theme.icons.trash, label: qsTr("Delete clip"), caption: qsTr("Delete"), shortcut: "delete" },
        "copy": { glyph: Theme.icons.copy, label: qsTr("Copy selection"), shortcut: "copy" },
        "paste": { glyph: Theme.icons.clipboardPaste, label: qsTr("Paste at current time"),
                   shortcut: "paste" },
        "duplicate": { glyph: Theme.icons.copyPlus, label: qsTr("Duplicate clip"),
                       shortcut: "duplicate" },
        "bookmark": { glyph: Theme.icons.bookmark, label: qsTr("Add/remove bookmark at current time"),
                      shortcut: "toggleBookmark" },
        "markIn": { glyph: Theme.icons.setStart, label: qsTr("Mark work area in"), shortcut: "markIn" },
        "markOut": { glyph: Theme.icons.setEnd, label: qsTr("Mark work area out"), shortcut: "markOut" },
        "loop": { glyph: Theme.icons.repeat, label: qsTr("Loop work area playback"),
                  shortcut: "toggleLoop" },
        "clearWorkArea": { glyph: Theme.icons.x, label: qsTr("Clear work area"),
                           shortcut: "clearInOut" },
        "merge": { glyph: Theme.icons.linkTwo, label: qsTr("Merge adjacent clips"), shortcut: "merge" },
        "freeze": { glyph: Theme.icons.snowflake, label: qsTr("Freeze frame at current time") },
        // Named on the bar as well as drawn: an icon alone did not say what it adds.
        "adjustmentLayer": { glyph: "layers", label: qsTr("Add adjustment layer"), caption: qsTr("Adjustment layer"),
                             tip: qsTr("Adjustment layer: its effects, colour and masks apply to everything under it while it lasts, without touching those clips") },
        "transformLayer": { glyph: Theme.icons.group, label: qsTr("Add transform layer"),
                            tip: qsTr("Add transform layer — moves the selected clips' tracks as one"),
                            shortcut: "transformTogether" },
        "camera": { glyph: Theme.icons.video, label: qsTr("Add camera"),
                    tip: qsTr("Add camera — one viewpoint the whole timeline is seen through. With a camera already there, adds a new camera clip (a cut to a new framing) at the playhead") }
    })

    // Laid out like CapCut's: tools, history, the cut group, then what acts on the selected clip.
    readonly property var defaultToolbarItems: [
        "select", "cut", "separator", "undo", "redo", "separator",
        "split", "deleteLeft", "deleteRight", "delete", "bookmark", "separator",
        "crop", "freeze", "transform", "transcribe", "cutSilences", "removeBg", "separateAudio", "enhanceAudio",
        "enhanceVideo", "unlink", "link"
    ]
    readonly property var defaultMenuItems: [
        // The adjustment layer moved here from the bar: it was its only named button, and an
        // advanced one.
        "adjustmentLayer", "separator",
        "trimStart", "trimEnd", "separator", "copy", "paste", "duplicate", "separator",
        "markIn", "markOut", "loop", "clearWorkArea", "separator",
        "merge", "flip", "rotate", "transformLayer", "camera"
    ]

    readonly property bool hasSelection: EditorState.selectedTrack >= 0 && EditorState.selectedClip >= 0
    readonly property string selectedKind: {
        const data = EditorState.selectedClipData
        return (data && data.kind) ? data.kind : ""
    }
    readonly property bool selectionIsVideo: hasSelection && selectedKind === "video"
    // A video or a photo: cropping and removing the background work on both.
    readonly property bool selectionIsPicture: hasSelection && (selectedKind === "video" || selectedKind === "image")
    readonly property bool selectionHasSound: hasSelection && (selectedKind === "video" || selectedKind === "audio")

    // The pointer tools behind the arrow's menu, as on CapCut.
    readonly property var pointerTools: [
        { id: "select", tool: "", label: qsTr("Select"), glyph: Theme.icons.mousePointer, shortcut: "selectTool" },
        { id: "cut", tool: "split", label: qsTr("Split"), glyph: Theme.icons.scissors, shortcut: "bladeTool" },
        { id: "selectLeft", tool: "selectLeft", label: qsTr("Select to the left"), glyph: "arrow-big-left-dash", shortcut: "selectLeftTool" },
        { id: "selectRight", tool: "selectRight", label: qsTr("Select to the right"), glyph: "arrow-big-right-dash", shortcut: "selectRightTool" }
    ]
    // The arrow shows the tool in use, so a select-left mode is never mistaken for plain Select.
    readonly property string pointerGlyph: {
        for (const t of pointerTools) {
            if (t.tool !== "" && t.tool === panel.timelineTool)
                return t.glyph
        }
        return Theme.icons.mousePointer
    }

    // The choices behind a menu button.
    function menuEntries(id) {
        if (id === "transform")
            return [
                { id: "reverse", label: qsTr("Reverse"), glyph: Theme.icons.rewind, enabled: toolbar.selectionIsVideo },
                { id: "flip", label: qsTr("Mirror"), glyph: "flip-horizontal-2", enabled: toolbar.selectionIsVisual },
                { id: "rotate", label: qsTr("Rotate 90°"), glyph: "rotate-cw-square", enabled: toolbar.selectionIsVisual }
            ]
        if (id === "enhanceAudio")
            return [
                { id: "denoise", label: qsTr("Reduce noise"), glyph: Theme.icons.volumeOff, enabled: toolbar.selectionHasSound },
                { id: "enhanceVoice", label: qsTr("Enhance voice"), glyph: Theme.icons.mic, enabled: toolbar.selectionHasSound }
            ]
        return []
    }

    // Clips with a picture to turn or mirror.
    readonly property bool selectionIsVisual: hasSelection && selectedKind !== "audio"
                                              && selectedKind !== "subtitle" && selectedKind !== "adjustment"

    // The stored layout, cleaned: unknown or repeated ids are dropped and any action missing
    // from both lists (one added in a later version) lands at the end of the menu.
    readonly property var layout: {
        const storedToolbar = EditorState.preferences.timelineToolbarItems
        const storedMenu = EditorState.preferences.timelineMenuItems
        if (storedToolbar.length === 0 && storedMenu.length === 0)
            return { toolbar: defaultToolbarItems, menu: defaultMenuItems }
        const seen = {}
        const clean = (list) => list.filter((id) => {
            if (id === "separator")
                return true
            if (!actionMeta[id] || seen[id])
                return false
            seen[id] = true
            return true
        })
        const toolbarItems = clean(storedToolbar)
        const menuItems = clean(storedMenu)
        for (const id of Object.keys(actionMeta)) {
            if (!seen[id])
                menuItems.push(id)
        }
        return { toolbar: toolbarItems, menu: menuItems }
    }

    // Buttons whose tool runs an AI model on this computer: a small "AI" on the button and the
    // local-and-offline line in its tooltip (AiBadge, Filmora's mark).
    readonly property var aiActions: ["transcribe", "cutSilences", "removeBg", "enhanceAudio", "enhanceVideo",
                                      "denoise", "enhanceVoice"]

    function actionTooltip(id) {
        const meta = actionMeta[id]
        const label = meta.tip || meta.label
        const text = meta.shortcut ? withShortcut(label, meta.shortcut) : label
        return aiActions.indexOf(id) >= 0
               ? text + "\n\n" + qsTr("Runs with AI on your computer, without internet: your video never leaves it.")
               : text
    }

    function triggerAction(id) {
        switch (id) {
        case "select": panel.timelineTool = ""; break
        case "selectLeft": panel.timelineTool = panel.timelineTool === "selectLeft" ? "" : "selectLeft"; break
        case "selectRight": panel.timelineTool = panel.timelineTool === "selectRight" ? "" : "selectRight"; break
        case "cut": panel.timelineTool = panel.timelineTool === "split" ? "" : "split"; break
        case "trimStart": panel.timelineTool = panel.timelineTool === "trimStart" ? "" : "trimStart"; break
        case "trimEnd": panel.timelineTool = panel.timelineTool === "trimEnd" ? "" : "trimEnd"; break
        case "separateAudio": EditorState.separateAudioFromSelection(); break
        case "unlink": EditorState.unlinkSelectedClips(); break
        case "split": EditorState.triggerAction("split"); break
        case "crop": toolbar.Window.window.openCrop(EditorState.selectedTrack, EditorState.selectedClip); break
        case "transcribe": toolbar.Window.window.showAssetsTab("subtitles"); break
        case "removeBg": {
            const data = EditorState.selectedClipData
            toolbar.Window.window.openSegmentation(EditorState.selectedTrack, EditorState.selectedClip,
                                                   data && data.start !== undefined ? data.start : 0,
                                                   data && data.duration !== undefined ? data.duration : 0)
            break
        }
        case "enhanceVideo": toolbar.Window.window.openRestore(EditorState.selectedTrack, EditorState.selectedClip); break
        case "reverse": EditorState.requestClipReverse(EditorState.selectedTrack, EditorState.selectedClip); break
        case "denoise": {
            const data = EditorState.selectedClipData
            toolbar.Window.window.openDenoise(EditorState.selectedTrack, EditorState.selectedClip,
                                              data && data.duration !== undefined ? data.duration : 0)
            break
        }
        case "enhanceVoice": EditorState.enhanceVoice(EditorState.selectedTrack, EditorState.selectedClip); break
        case "cutSilences":
            // Finding the pauses needs the speech model; without it, offer it rather than fail.
            if (!Addons.hasKind("whisper-model"))
                toolbar.Window.window.openAddonManager("whisper-model")
            else
                // Reviewed one by one before cutting (the window opens once the timings are there).
                EditorState.cutSilencesAndFillers(EditorState.selectedTrack, EditorState.selectedClip, 0.6, true, true)
            break
        // From the overflow menu, where there is no submenu: the first choice.
        case "transform": toolbar.triggerAction("flip"); break
        case "enhanceAudio": toolbar.triggerAction("denoise"); break
        case "deleteLeft": EditorState.splitSelectedClipLeft(); break
        case "deleteRight": EditorState.splitSelectedClipRight(); break
        case "flip": {
            const data = EditorState.selectedClipData
            EditorState.setClipFlip(EditorState.selectedTrack, EditorState.selectedClip,
                                    !(data && data.flipH), !!(data && data.flipV))
            break
        }
        case "rotate": {
            const data = EditorState.selectedClipData
            const current = (data && data.orientation) ? data.orientation : 0
            EditorState.setClipOrientation(EditorState.selectedTrack, EditorState.selectedClip,
                                           (current + 90) % 360)
            break
        }
        case "link": EditorState.linkSelectedClips(); break
        case "undo": EditorState.undo(); break
        case "redo": EditorState.redo(); break
        case "delete": EditorState.deleteSelectedClip(); break
        case "copy": EditorState.copySelection(); break
        case "paste": EditorState.pasteAtPlayhead(); break
        case "duplicate": EditorState.duplicateSelectedClip(); break
        case "bookmark": EditorState.toggleBookmarkAtPlayhead(); break
        case "markIn": EditorState.markWorkAreaIn(); break
        case "markOut": EditorState.markWorkAreaOut(); break
        case "loop": EditorState.toggleLoopWorkArea(); break
        case "clearWorkArea": EditorState.clearWorkArea(); break
        case "merge": EditorState.mergeSelectedClips(); break
        case "freeze": EditorState.freezeFrameAtPlayhead(); break
        case "adjustmentLayer": EditorState.addAdjustmentClip(-1, -1); break
        case "transformLayer": EditorState.addTransformLayerForSelection(); break
        case "camera": EditorState.addCameraTrack(); break
        }
    }

    function actionEnabled(id) {
        switch (id) {
        case "separateAudio": return EditorState.separateAudioAvailable
        case "unlink": return EditorState.unlinkAvailable
        case "link": return EditorState.linkAvailable
        case "undo": return EditorState.undoAvailable
        case "redo": return EditorState.redoAvailable
        case "loop": return EditorState.workAreaActive
        case "clearWorkArea": return EditorState.workAreaInSeconds >= 0
                                     || EditorState.workAreaOutSeconds >= 0
        case "merge": return EditorState.mergeAvailable
        case "deleteLeft":
        case "deleteRight":
        case "delete":
        case "freeze": return toolbar.hasSelection
        case "flip":
        case "rotate": return toolbar.selectionIsVisual
        }
        return true
    }

    function actionActive(id) {
        switch (id) {
        case "select": return panel.timelineTool === "" || panel.timelineTool === "selectLeft"
                              || panel.timelineTool === "selectRight"
        case "cut": return panel.timelineTool === "split"
        case "trimStart": return panel.timelineTool === "trimStart"
        case "trimEnd": return panel.timelineTool === "trimEnd"
        case "markIn": return EditorState.workAreaInSeconds >= 0
        case "markOut": return EditorState.workAreaOutSeconds >= 0
        case "loop": return EditorState.loopWorkAreaEnabled
        }
        return false
    }

    // On the toolbar the A/V pair only appears when it applies to the selection, so a
    // selection shows one or the other rather than two mostly-disabled buttons.
    function actionShownOnToolbar(id) {
        if (id === "separator")
            return true
        if (id === "separateAudio")
            return EditorState.separateAudioAvailable
        if (id === "unlink")
            return EditorState.unlinkAvailable
        if (id === "link")
            return EditorState.linkAvailable
        switch (id) {
        case "crop":
        case "removeBg": return toolbar.selectionIsPicture
        case "freeze":
        case "enhanceVideo": return toolbar.selectionIsVideo
        case "transform":
        case "flip":
        case "rotate": return toolbar.selectionIsVisual
        case "transcribe":
        case "cutSilences":
        case "enhanceAudio": return toolbar.selectionHasSound
        }
        return true
    }

    // A separator only divides something: not at either end, and not next to another one
    // (which happens when the buttons between them are all contextually hidden).
    function separatorNeeded(list, i, shown) {
        var before = false
        for (var b = i - 1; b >= 0 && list[b] !== "separator"; b--) {
            if (shown(list[b])) { before = true; break }
        }
        if (!before)
            return false
        for (var a = i + 1; a < list.length; a++) {
            if (list[a] === "separator")
                return false
            if (shown(list[a]))
                return true
        }
        return false
    }

    Row {
        id: leftControls
        anchors.left: parent.left
        anchors.leftMargin: Theme.spacingLg
        anchors.verticalCenter: parent.verticalCenter
        spacing: Theme.spacingLg
        // Never runs under the right-hand controls; buttons past the
        // available width are clipped rather than overlapping. Worked out from
        // widths, not x: under RTL mirroring the two groups swap edges.
        width: Math.max(0, toolbar.width - rightControls.width - Theme.spacingLg * 3)
        clip: true

        IconButton {
            glyph: EditorState.playing ? Theme.icons.pause : Theme.icons.play
            variant: "text"
            tooltip: EditorState.playing ? qsTr("Pause") : qsTr("Play")
            onClicked: EditorState.togglePlayback()
        }

        Text {
            text: toolbar.panel.formatTime(EditorState.playheadSeconds) + " / " + toolbar.panel.formatTime(EditorState.durationSeconds)
            color: Theme.mutedForeground
            font.family: Theme.monoFontFamily
            font.pixelSize: Theme.fontSizeXs
            anchors.verticalCenter: parent.verticalCenter
        }

        Rectangle {
            width: Theme.borderWidth
            height: Theme.spacing3xl
            color: Theme.panelBorder
            anchors.verticalCenter: parent.verticalCenter
        }

        Repeater {
            model: toolbar.layout.toolbar

            delegate: Item {
                id: slot
                required property string modelData
                required property int index
                readonly property bool isSeparator: modelData === "separator"

                visible: isSeparator
                         ? toolbar.separatorNeeded(toolbar.layout.toolbar, index,
                                                   toolbar.actionShownOnToolbar)
                         : toolbar.actionShownOnToolbar(modelData)
                width: isSeparator ? Theme.borderWidth + Theme.spacingLg * 2
                       : actionButton.width + (modelData === "select" ? Theme.controlHeightSm - 4 : 0)
                height: isSeparator ? Theme.spacing3xl : actionButton.height
                anchors.verticalCenter: parent ? parent.verticalCenter : undefined

                Rectangle {
                    visible: slot.isSeparator
                    anchors.centerIn: parent
                    width: Theme.borderWidth
                    height: parent.height
                    color: Theme.panelBorder
                }

                readonly property bool isMenu: !slot.isSeparator && !!toolbar.actionMeta[slot.modelData].menu

                IconButton {
                    id: actionButton
                    visible: !slot.isSeparator
                    glyph: slot.isSeparator ? ""
                           : slot.modelData === "select" ? toolbar.pointerGlyph
                           : toolbar.actionMeta[slot.modelData].glyph
                    variant: "text"
                    text: slot.isSeparator ? "" : (toolbar.actionMeta[slot.modelData].caption || "")
                    tooltip: slot.isSeparator ? "" : toolbar.actionTooltip(slot.modelData)
                    active: toolbar.actionActive(slot.modelData) || slotMenu.opened
                    enabled: toolbar.actionEnabled(slot.modelData)
                    onClicked: slot.isMenu ? slotMenu.popup(actionButton, 0, actionButton.height)
                                           : toolbar.triggerAction(slot.modelData)

                    AiBadge {
                        compact: true
                        showTip: false
                        visible: !slot.isSeparator && toolbar.aiActions.indexOf(slot.modelData) >= 0
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.rightMargin: -1
                        anchors.topMargin: 0
                    }
                }

                // The arrow's chevron opens the pointer tools: Select, Split and select to the
                // left or right, each with its key, as CapCut lists them.
                IconButton {
                    id: pointerChevron
                    visible: slot.modelData === "select"
                    anchors.left: actionButton.right
                    anchors.leftMargin: -4
                    anchors.verticalCenter: actionButton.verticalCenter
                    glyph: pointerMenu.opened ? Theme.icons.chevronUp : Theme.icons.chevronDown
                    variant: "text"
                    buttonSize: Theme.controlHeightSm
                    iconSize: 12
                    tooltip: qsTr("Pointer tools")
                    onClicked: pointerMenu.opened ? pointerMenu.close()
                                                  : pointerMenu.popup(actionButton, 0, actionButton.height)
                }

                ThemedContextMenu {
                    id: pointerMenu
                    minimumWidth: 280
                    Instantiator {
                        model: slot.modelData === "select" ? toolbar.pointerTools : []
                        delegate: ThemedMenuItem {
                            required property var modelData
                            text: modelData.label
                            icon.name: modelData.glyph
                            shortcutText: EditorState.shortcutFor(modelData.shortcut)
                            onTriggered: toolbar.triggerAction(modelData.id)
                        }
                        onObjectAdded: (index, object) => pointerMenu.insertItem(index, object)
                        onObjectRemoved: (index, object) => pointerMenu.removeItem(object)
                    }
                }

                // A small mark that the button opens a menu.
                IconGlyph {
                    visible: slot.isMenu
                    anchors.right: actionButton.right
                    anchors.bottom: actionButton.bottom
                    anchors.rightMargin: -2
                    glyph: Theme.icons.chevronDown
                    iconSize: 8
                    iconColor: Theme.mutedForeground
                }

                ThemedContextMenu {
                    id: slotMenu
                    Instantiator {
                        model: slot.isMenu ? toolbar.menuEntries(slot.modelData) : []
                        delegate: ThemedMenuItem {
                            required property var modelData
                            text: modelData.label
                            icon.name: modelData.glyph
                            enabled: modelData.enabled
                            onTriggered: toolbar.triggerAction(modelData.id)
                        }
                        onObjectAdded: (index, object) => slotMenu.insertItem(index, object)
                        onObjectRemoved: (index, object) => slotMenu.removeItem(object)
                    }
                }
            }
        }

        IconButton {
            id: overflowButton
            glyph: Theme.icons.ellipsis
            variant: "text"
            tooltip: qsTr("More edit actions")
            active: overflowMenu.opened
            onClicked: overflowMenu.opened ? overflowMenu.close()
                                           : overflowMenu.popup(0, overflowButton.height)

            ThemedContextMenu {
                id: overflowMenu
                minimumWidth: 260

                // Rebuilt on each open from the current layout. A Menu cannot host a
                // Repeater, and Instantiator cannot mix items with separators.
                onAboutToShow: toolbar.rebuildOverflowMenu()

                ThemedMenuSeparator { id: customizeSeparator }
                ThemedMenuItem {
                    text: qsTr("Customize toolbar…")
                    icon.name: Theme.icons.sliders
                    onTriggered: customizeDialog.open()
                }
            }
        }
    }

    Component {
        id: overflowItemComponent
        ThemedMenuItem {
            property string actionId
            text: toolbar.actionMeta[actionId].shortcut
                  ? toolbar.withShortcut(toolbar.actionMeta[actionId].label,
                                         toolbar.actionMeta[actionId].shortcut)
                  : toolbar.actionMeta[actionId].label
            icon.name: toolbar.actionMeta[actionId].glyph
            enabled: toolbar.actionEnabled(actionId)
            onTriggered: toolbar.triggerAction(actionId)
        }
    }

    Component {
        id: overflowSeparatorComponent
        ThemedMenuSeparator {}
    }

    // Every entry made here belongs to the toolbar: without an owner the garbage collector took them while the menu
    // was open, and it shrank to an empty strip (0.32.6, Jorge: «se cierra rápidamente y no deja cambiar»).
    function rebuildOverflowMenu() {
        // Everything before the fixed "Customize" tail is generated.
        while (overflowMenu.count > 2)
            overflowMenu.removeItem(overflowMenu.itemAt(0))
        const list = layout.menu
        const always = () => true
        var at = 0
        for (var i = 0; i < list.length; i++) {
            if (list[i] === "separator") {
                if (separatorNeeded(list, i, always))
                    overflowMenu.insertItem(at++, overflowSeparatorComponent.createObject(toolbar))
                continue
            }
            overflowMenu.insertItem(at++, overflowItemComponent.createObject(toolbar,
                                                                            { actionId: list[i] }))
        }
        customizeSeparator.visible = at > 0
    }

    TimelineToolbarCustomizeDialog {
        id: customizeDialog
        toolbar: toolbar
    }

    Rectangle {
        id: sceneBadge

        // Sits between the two button groups, which are anchored to the
        // toolbar edges and grow freely. Prefer dead centre, but slide
        // aside to stay clear of them, and drop out entirely once the
        // gap can no longer fit the badge.
        // leftControls is stretched up to rightControls so it can clip, so its buttons
        // end at implicitWidth, not width.
        // Worked out left-to-right and flipped at the end: an explicit x is not
        // mirrored along with the anchors that swap the two groups under RTL.
        readonly property real gapStart: Theme.spacingLg
                                         + Math.min(leftControls.implicitWidth, leftControls.width) + 12
                                         + (backToMain.wanted ? backToMain.width + 6 : 0)
        readonly property real gapEnd: toolbar.width - Theme.spacingLg - rightControls.width - 12
        readonly property real ltrX: Math.max(gapStart, Math.min((toolbar.width - width) / 2,
                                                                  gapEnd - width))

        x: Qt.application.layoutDirection === Qt.RightToLeft ? toolbar.width - ltrX - width : ltrX
        anchors.verticalCenter: parent.verticalCenter
        visible: gapEnd - gapStart >= width
        width: sceneRow.implicitWidth + 20
        height: 26
        radius: Theme.radiusSm
        color: "transparent"
        border.width: 1
        border.color: Qt.rgba(Theme.panelForeground.r, Theme.panelForeground.g, Theme.panelForeground.b, 0.1)

        // The active timeline: "Main", or the open composite's name.
        readonly property string activeName: {
            const active = EditorState.activeSequenceId
            if (active === "")
                return qsTr("Main")
            const tabs = EditorState.sequenceTabs
            for (var i = 0; i < tabs.length; i++) {
                if (tabs[i].id === active)
                    return tabs[i].name
            }
            return qsTr("Composite")
        }

        Row {
            id: sceneRow
            anchors.centerIn: parent
            spacing: 6

            IconGlyph {
                glyph: EditorState.activeSequenceId === "" ? Theme.icons.film : Theme.icons.layers
                iconSize: 14
                iconColor: Theme.mutedForeground
                anchors.verticalCenter: parent.verticalCenter
            }
            Text {
                text: sceneBadge.activeName
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                elide: Text.ElideRight
                width: Math.min(implicitWidth, 180)
                anchors.verticalCenter: parent.verticalCenter
            }
            IconGlyph {
                glyph: Theme.icons.chevronDown
                iconSize: 12
                iconColor: Theme.mutedForeground
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        MouseArea {
            id: sceneMouse
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: sceneMenu.opened ? sceneMenu.close() : sceneMenu.popup(0, sceneBadge.height + 4)
        }

        ThemedToolTip {
            visible: sceneMouse.containsMouse && !sceneMenu.opened
            text: qsTr("Switch between the main timeline and composite clips")
        }

        ThemedContextMenu {
            id: sceneMenu
            minimumWidth: 240

            // Composites come and go with the project's assets, which have no notify of
            // their own here, so the list is read fresh on each open.
            onAboutToShow: toolbar.rebuildSceneMenu()
        }
    }

    // Inside a composition: one click back to the main timeline, as After Effects' and CapCut's breadcrumb.
    Rectangle {
        id: backToMain
        readonly property bool wanted: EditorState.activeSequenceId !== ""
        visible: wanted && sceneBadge.visible
        anchors.right: sceneBadge.left
        anchors.rightMargin: 6
        anchors.verticalCenter: parent.verticalCenter
        width: backRow.implicitWidth + 20
        height: sceneBadge.height
        radius: Theme.radiusSm
        color: backMouse.containsMouse ? Theme.primary : Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, 0.16)

        Row {
            id: backRow
            anchors.centerIn: parent
            spacing: 6
            IconGlyph {
                glyph: Theme.icons.chevronLeft
                iconSize: 14
                iconColor: backMouse.containsMouse ? Theme.primaryForeground : Theme.primary
                anchors.verticalCenter: parent.verticalCenter
            }
            Text {
                text: qsTr("Main")
                color: backMouse.containsMouse ? Theme.primaryForeground : Theme.primary
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                anchors.verticalCenter: parent.verticalCenter
            }
        }
        Accessible.role: Accessible.Button
        Accessible.name: qsTr("Main")
        MouseArea {
            id: backMouse
            anchors.fill: parent
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            onClicked: EditorState.openSequence("")
        }
    }

    Component {
        id: sceneItemComponent
        ThemedMenuItem {
            property string sequenceId
            property string sequenceName
            text: sequenceName
            icon.name: EditorState.activeSequenceId === sequenceId
                       ? Theme.icons.check
                       : (sequenceId === "" ? Theme.icons.film : Theme.icons.layers)
            onTriggered: EditorState.openSequence(sequenceId)
        }
    }

    Component {
        id: sceneEmptyComponent
        ThemedMenuItem {
            enabled: false
            text: qsTr("No composite clips yet")
            icon.name: Theme.icons.info
        }
    }

    function rebuildSceneMenu() {
        while (sceneMenu.count > 0)
            sceneMenu.removeItem(sceneMenu.itemAt(0))
        sceneMenu.addItem(sceneItemComponent.createObject(toolbar,
            { sequenceId: "", sequenceName: qsTr("Main") }))
        sceneMenu.addItem(overflowSeparatorComponent.createObject(toolbar))
        const composites = EditorState.compositeSequences()
        if (composites.length === 0)
            sceneMenu.addItem(sceneEmptyComponent.createObject(toolbar))
        for (var i = 0; i < composites.length; i++) {
            sceneMenu.addItem(sceneItemComponent.createObject(toolbar,
                { sequenceId: composites[i].id, sequenceName: composites[i].name }))
        }
    }

    Row {
        id: rightControls
        anchors.right: parent.right
        anchors.rightMargin: Theme.spacingLg
        anchors.verticalCenter: parent.verticalCenter
        spacing: Theme.spacingLg

        IconButton {
            id: micButton
            glyph: EditorState.isRecordingAudio ? Theme.icons.micOff : Theme.icons.mic
            variant: "text"
            active: EditorState.isRecordingAudio
            tooltip: EditorState.isRecordingAudio ? qsTr("Stop recording")
                                                  : qsTr("Record voiceover at the current time")
            onClicked: EditorState.isRecordingAudio ? EditorState.stopAudioRecording()
                                                    : EditorState.startAudioRecording(-1)
        }

        Rectangle {
            width: Theme.borderWidth
            height: Theme.spacing3xl
            color: Theme.panelBorder
            anchors.verticalCenter: parent.verticalCenter
        }

        IconButton {
            id: magnetButton
            glyph: Theme.icons.magnet
            variant: "text"
            tooltip: qsTr("Toggle snapping")
            active: EditorState.snapEnabled
            onClicked: EditorState.snapEnabled = !EditorState.snapEnabled
        }
        IconButton {
            id: rippleButton
            glyph: Theme.icons.foldHorizontal
            variant: "text"
            tooltip: qsTr("Close gaps when trimming")
            active: EditorState.rippleEnabled
            onClicked: EditorState.rippleEnabled = !EditorState.rippleEnabled
        }
        IconButton {
            id: overlapButton
            glyph: Theme.icons.option
            variant: "text"
            tooltip: qsTr("Allow clip overlap")
            active: EditorState.allowClipOverlap
            onClicked: EditorState.allowClipOverlap = !EditorState.allowClipOverlap
        }
        // Sony Vegas' automatic crossfade: drag a clip's edge over its neighbour and the overlap
        // becomes a dissolve.
        IconButton {
            id: autoCrossfadeButton
            glyph: "arrow-right-left"
            variant: "text"
            tooltip: EditorState.autoCrossfade
                     ? qsTr("Automatic dissolve: on. Drag a clip's edge over the next one and the overlap becomes a dissolve")
                     : qsTr("Automatic dissolve: off")
            active: EditorState.autoCrossfade
            onClicked: EditorState.autoCrossfade = !EditorState.autoCrossfade
        }

        Rectangle {
            width: Theme.borderWidth
            height: Theme.spacing3xl
            color: Theme.panelBorder
            anchors.verticalCenter: parent.verticalCenter
        }

        IconButton {
            glyph: Theme.icons.zoomOut
            variant: "text"
            tooltip: qsTr("Zoom out")
            onClicked: toolbar.panel.setZoom(toolbar.panel.zoom / 1.5)
        }
        ThemedSlider {
            id: zoomSlider
            label: qsTr("Timeline zoom")
            width: 112
            anchors.verticalCenter: parent.verticalCenter
            // Logarithmic mapping so the wide zoom range stays controllable.
            from: 0
            to: 1
            value: Math.log(toolbar.panel.zoom / toolbar.panel.minZoom) / Math.log(toolbar.panel.maxZoom / toolbar.panel.minZoom)
            onMoved: toolbar.panel.setZoom(
                toolbar.panel.minZoom * Math.pow(toolbar.panel.maxZoom / toolbar.panel.minZoom, value))
            // There was no zoom readout anywhere, so the current level
            // was simply unknowable.
            valueFormatter: function () {
                return qsTr("Zoom %1×").arg(toolbar.panel.zoom.toFixed(2))
            }
        }

        // Numeric zoom level, and a click target to return to 1×.
        Text {
            anchors.verticalCenter: parent.verticalCenter
            width: 44
            text: toolbar.panel.zoom.toFixed(2) + "×"
            color: Theme.mutedForeground
            font.family: Theme.monoFontFamily
            font.pixelSize: Theme.fontSizeTick
            horizontalAlignment: Text.AlignHCenter

            ThemedToolTip {
                text: qsTr("Zoom level — click to reset to 1×. Ctrl+wheel over the timeline also zooms.")
                visible: zoomLabelMouse.containsMouse
            }

            MouseArea {
                id: zoomLabelMouse
                anchors.fill: parent
                hoverEnabled: true
                cursorShape: Qt.PointingHandCursor
                onClicked: toolbar.panel.setZoom(1.0)
            }
        }
        IconButton {
            glyph: Theme.icons.zoomIn
            variant: "text"
            tooltip: qsTr("Zoom in")
            onClicked: toolbar.panel.setZoom(toolbar.panel.zoom * 1.5)
        }
        IconButton {
            glyph: Theme.icons.zoomFit
            variant: "text"
            tooltip: qsTr("Fit timeline in view")
            onClicked: toolbar.panel.fitZoom()
        }

        Rectangle {
            width: Theme.borderWidth
            height: Theme.spacing3xl
            color: Theme.panelBorder
            anchors.verticalCenter: parent.verticalCenter
        }

        IconButton {
            glyph: Theme.icons.slidersVertical
            variant: "text"
            tooltip: qsTr("Toggle audio mixer strip")
            active: EditorState.preferences.audioMixerVisible
            onClicked: EditorState.preferences.audioMixerVisible = !EditorState.preferences.audioMixerVisible
        }

        IconButton {
            glyph: Theme.icons.panelTop
            variant: "text"
            tooltip: qsTr("Timeline overview — a minimap of the whole project; click or drag it to jump the view")
            active: EditorState.preferences.timelineOverviewVisible
            onClicked: EditorState.preferences.timelineOverviewVisible = !EditorState.preferences.timelineOverviewVisible
        }
    }
}
