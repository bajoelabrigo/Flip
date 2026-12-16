import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Window
import Drift
import ".."

// Fill template: a scene template's photo slots and texts, as CapCut asks for them after you pick
// a template. A slot takes a file (click, or several at once), a drop from the file manager or a
// drag from Media; the picture is cut to fill the slot's box and keeps the template's motion.
Item {
    id: root

    property string assetId: ""
    property int revision: 0
    property int localRevision: 0
    readonly property var info: {
        void revision
        void localRevision
        return assetId.length > 0 ? EditorState.sceneTemplateInfo(assetId) : ({})
    }
    readonly property var slots: info.slots || []
    readonly property var texts: info.texts || []
    // A slot turned off is neither filled nor waiting.
    readonly property int shownSlots: slots.length - (info.offSlots || 0)
    readonly property int filled: shownSlots - (info.emptySlots || 0)
    readonly property var colours: {
        void revision
        void localRevision
        return assetId.length > 0 ? EditorState.templateColours(assetId) : []
    }

    // How it fills a longer clip, for the one selected on the main timeline (0.34).
    readonly property var stretch: {
        void revision
        void localRevision
        return info.inside === true ? ({}) : EditorState.templateStretch(EditorState.selectedTrack, EditorState.selectedClip)
    }

    height: contentCol.height
    implicitHeight: contentCol.height

    function refreshFields() {}

    Connections {
        target: EditorState
        function onTracksChanged() { root.localRevision++ }
        function onSelectedClipDataChanged() { root.localRevision++ }
    }

    function timeLabel(seconds) {
        const s = Math.max(0, seconds)
        return Math.floor(s / 60) + ":" + (s % 60).toFixed(1).padStart(4, "0")
    }

    function pickFiles(firstSlotClipId, many) {
        const filters = [AssetLibrary.mediaNameFilter()]
        const urls = many ? FileDialogs.openFiles(qsTr("Choose photos and videos"), filters)
                          : [FileDialogs.openFile(qsTr("Choose a photo or video"), filters)]
        const chosen = urls.filter(u => u.toString().length > 0)
        if (chosen.length > 0)
            EditorState.fillTemplateSlotsFromUrls(root.assetId, firstSlotClipId, chosen)
    }

    Column {
        id: contentCol
        width: root.width
        spacing: Theme.spacingLg

        // Inside the template the way out comes first.
        ThemedButton {
            width: parent.width
            visible: root.info.inside === true
            variant: "primary"
            glyph: Theme.icons.chevronLeft
            text: qsTranslate("TimelinePanel", "Back to the video")
            onClicked: EditorState.openSequence("")
        }

        Column {
            width: parent.width
            spacing: 2

            Text {
                width: parent.width
                text: root.info.name || ""
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeBase
                font.weight: Font.DemiBold
                elide: Text.ElideRight
            }
            Text {
                width: parent.width
                visible: root.shownSlots > 0
                text: root.filled === root.shownSlots
                      ? qsTr("All %n slot(s) filled. Click one to change it.", "", root.shownSlots)
                      : qsTr("%1 of %2 filled. Click a slot, or drop photos and videos on it.")
                            .arg(root.filled).arg(root.shownSlots)
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                wrapMode: Text.WordWrap
            }
        }

        ThemedButton {
            width: parent.width
            visible: root.slots.length > 1 && root.shownSlots > 0
            variant: root.filled === 0 ? "primary" : "secondary"
            glyph: Theme.icons.image
            text: root.filled === 0 ? qsTr("Fill with several photos…") : qsTr("Fill the empty slots…")
            tooltip: qsTr("Pick several files at once: they go in order into the empty slots")
            onClicked: root.pickFiles("", true)
        }

        Flow {
            id: slotFlow
            width: parent.width
            spacing: Theme.spacingSm
            readonly property int columns: Math.max(3, Math.floor((width + spacing) / (78 + spacing)))
            readonly property real tile: Math.floor((width - spacing * (columns - 1)) / columns)

            Repeater {
                model: root.slots

                delegate: Rectangle {
                    id: tile
                    required property var modelData
                    readonly property bool empty: modelData.empty === true
                    readonly property bool off: modelData.off === true
                    width: slotFlow.tile
                    height: Math.round(slotFlow.tile * 1.33)
                    radius: Theme.radiusSm
                    color: Theme.panelAccent
                    border.width: drop.containsDrag || tileHover.hovered ? 2 : 1
                    border.color: drop.containsDrag ? Theme.primary
                                  : (tile.empty ? Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, 0.6)
                                                : Theme.panelBorder)
                    clip: true

                    HoverHandler { id: tileHover; cursorShape: Qt.PointingHandCursor }

                    Image {
                        anchors.fill: parent
                        anchors.margins: 1
                        visible: !tile.empty
                        opacity: tile.off ? 0.25 : 1
                        source: tile.empty ? "" : (tile.modelData.thumbnail || "")
                        fillMode: Image.PreserveAspectCrop
                        asynchronous: true
                        sourceSize: Qt.size(Math.ceil(width * Screen.devicePixelRatio), Math.ceil(height * Screen.devicePixelRatio))
                    }

                    Column {
                        anchors.centerIn: parent
                        visible: tile.empty
                        opacity: tile.off ? 0.35 : 1
                        spacing: 4
                        IconGlyph {
                            anchors.horizontalCenter: parent.horizontalCenter
                            glyph: Theme.icons.plus
                            iconSize: 18
                            iconColor: Theme.primary
                        }
                        Text {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: qsTr("Add")
                            color: Theme.mutedForeground
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSizeXs
                        }
                    }

                    Rectangle {
                        anchors.left: parent.left
                        anchors.top: parent.top
                        anchors.margins: 4
                        width: 18
                        height: 18
                        radius: 9
                        color: Qt.rgba(0, 0, 0, 0.72)
                        Text {
                            anchors.centerIn: parent
                            text: tile.modelData.number
                            color: "white"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSizeXs
                            font.weight: Font.DemiBold
                        }
                    }

                    Rectangle {
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.bottom: parent.bottom
                        height: 16
                        color: Qt.rgba(0, 0, 0, 0.6)
                        // When it shows up in the template: what tells the slots of a pile apart.
                        Text {
                            anchors.centerIn: parent
                            text: root.timeLabel(tile.modelData.startSec)
                            color: "white"
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSizeXs
                        }
                    }

                    // Off: the template without this photo or video, over whatever is under it (0.34).
                    Rectangle {
                        id: eye
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.margins: 3
                        width: 24
                        height: 24
                        radius: 12
                        color: eyeHover.hovered ? Theme.primary : Qt.rgba(0, 0, 0, 0.72)
                        HoverHandler { id: eyeHover }
                        IconGlyph {
                            anchors.centerIn: parent
                            glyph: tile.off ? Theme.icons.eyeOff : Theme.icons.eye
                            iconSize: 14
                            iconColor: eyeHover.hovered ? Theme.primaryForeground : "white"
                        }
                    }

                    ThemedToolTip {
                        visible: tileHover.hovered && !drop.containsDrag
                        text: eyeHover.hovered
                              ? (tile.off ? qsTr("Show this photo or video") : qsTr("Hide this photo or video"))
                              : tile.empty
                              ? qsTr("Slot %1 (from %2): click to choose a photo or video, or drop one here")
                                    .arg(tile.modelData.number).arg(root.timeLabel(tile.modelData.startSec))
                              : qsTr("%1 — click to change it").arg(tile.modelData.mediaName || tile.modelData.label)
                    }

                    TapHandler {
                        onTapped: (point) => {
                            if (eye.contains(eye.mapFromItem(tile, point.position)))
                                EditorState.setTemplateSlotShown(root.assetId, tile.modelData.slotId, tile.off)
                            else
                                root.pickFiles(tile.modelData.clipId, false)
                        }
                    }

                    // Files from the file manager, or a card dragged from Media.
                    DropArea {
                        id: drop
                        anchors.fill: parent
                        keys: ["text/uri-list", "text/plain"]
                        onDropped: (event) => {
                            if (event.hasUrls && event.urls.length > 0) {
                                EditorState.fillTemplateSlotsFromUrls(root.assetId, tile.modelData.clipId, event.urls)
                            } else {
                                const payload = AssetDrag.current.kind === "media" ? AssetDrag.current.payload : event.text
                                const assetId = AssetLibrary.assetIdAt(parseInt(payload))
                                if (assetId)
                                    EditorState.fillTemplateSlot(tile.modelData.clipId, assetId)
                            }
                            event.acceptProposedAction()
                        }
                    }
                }
            }
        }

        ThemedCheckBox {
            width: parent.width
            visible: root.slots.length > 0
            text: root.slots.length > 1 ? qsTr("Show photos and videos") : qsTr("Show photo or video")
            checked: root.shownSlots > 0
            onClicked: {
                EditorState.setTemplateSlotShown(root.assetId, "", checked)
                checked = Qt.binding(() => root.shownSlots > 0)
            }
        }

        // The text form: every editable text at once, named by what it is for (business name,
        // phone, price…), applied together as one undo step.
        Column {
            id: textForm
            width: parent.width
            spacing: Theme.spacingSm
            visible: root.texts.length > 0

            property var drafts: ({})
            property int draftCount: 0

            function edit(clipId, value, original) {
                const next = Object.assign({}, drafts)
                if (value === original)
                    delete next[clipId]
                else
                    next[clipId] = value
                drafts = next
                draftCount = Object.keys(next).length
            }
            // Typed and left for another clip: applied to the template it was typed for.
            Connections {
                target: root
                function onAssetIdChanged() { textForm.apply() }
            }
            function apply() {
                if (draftCount === 0)
                    return
                const pending = drafts
                drafts = ({})
                draftCount = 0
                EditorState.setTemplateTexts(pending)
            }

            Text {
                text: qsTr("Texts")
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                font.weight: Font.DemiBold
            }

            Repeater {
                // By count: an edit refreshes the rows instead of making them again, which took the focus from the
                // field being typed in and the drag from the size being scrubbed.
                model: root.texts.length

                delegate: Column {
                    id: textRow
                    required property int index
                    readonly property var modelData: root.texts[index] || ({})
                    width: parent.width
                    spacing: 2

                    Text {
                        text: textRow.modelData.fieldLabel || textRow.modelData.label || qsTr("Text")
                        color: Theme.mutedForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeXs
                    }
                    Row {
                        width: parent.width
                        spacing: Theme.spacingSm

                        ThemedTextField {
                            id: textField
                            width: parent.width - (sizeField.visible ? sizeField.width + parent.spacing : 0)
                            placeholderText: textRow.modelData.original || ""
                            readonly property string current: textRow.modelData.text || ""
                            readonly property string clipId: textRow.modelData.clipId || ""
                            Component.onCompleted: text = current
                            onCurrentChanged: if (textForm.drafts[clipId] === undefined) text = current
                            onClipIdChanged: text = textForm.drafts[clipId] !== undefined ? textForm.drafts[clipId] : current
                            onTextEdited: textForm.edit(clipId, text, current)
                            // Enter, or leaving the field: the text is in, no button to look for.
                            onEditingFinished: textForm.apply()
                        }
                        // Its size (0.32.6, Jorge: it meant opening the composition). A title of loose letters has none.
                        ThemedNumberField {
                            id: sizeField
                            width: 78
                            visible: textRow.modelData.letters !== true && (textRow.modelData.pixelSize || 0) > 0
                            from: 8
                            to: 800
                            decimals: 0
                            unit: "px"
                            value: Math.round(textRow.modelData.pixelSize || 8)
                            // The clip it was typed for, even if the selection moved on before the field was left.
                            property string typedFor: ""
                            onTextEdited: typedFor = textRow.modelData.clipId || ""
                            onEdited: v => EditorState.setTemplateTextSize(typedFor || textRow.modelData.clipId, v)
                            ThemedToolTip {
                                visible: sizeField.hovered
                                text: qsTranslate("MotionLinkSection", "Text size")
                            }
                        }
                    }
                }
            }

            ThemedButton {
                width: parent.width
                variant: textForm.draftCount > 0 ? "primary" : "secondary"
                enabled: textForm.draftCount > 0
                glyph: Theme.icons.check
                text: textForm.draftCount > 0 ? qsTr("Apply %n text(s)", "", textForm.draftCount) : qsTr("Apply texts")
                tooltip: qsTr("Changes every text you edited at once (one undo step)")
                onClicked: textForm.apply()
            }
        }

        // Colours (0.32, as CapCut and Canva): every colour the template paints with, most used
        // first; picking another one repaints it everywhere at once (one undo step).
        Column {
            width: parent.width
            spacing: Theme.spacingSm
            visible: root.colours.length > 0

            Text {
                text: qsTr("Colours")
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                font.weight: Font.DemiBold
            }
            Text {
                width: parent.width
                text: qsTr("Click a colour to change it everywhere in the template")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                wrapMode: Text.WordWrap
            }
            Flow {
                width: parent.width
                spacing: Theme.spacingSm

                Repeater {
                    model: root.colours

                    delegate: ColorSwatchField {
                        required property var modelData
                        showHex: false
                        swatchSize: 30
                        hex: modelData.hex
                        tooltip: qsTr("%1 — used %n time(s). Click to change it", "", modelData.uses)
                                     .arg(String(modelData.hex).toUpperCase())
                        // After the picker has closed: the edit rebuilds this list (and maybe the panel).
                        onEdited: value => {
                            const asset = root.assetId
                            const from = modelData.hex
                            Qt.callLater(() => EditorState.replaceTemplateColour(asset, from, value))
                        }
                    }
                }
            }
        }

        // A clip longer than the template (0.34): it plays again and again, or it stays on screen for as long as asked
        // and only then leaves.
        Column {
            id: stretchForm
            width: parent.width
            spacing: Theme.spacingSm
            visible: root.stretch.available === true
            readonly property bool hold: root.stretch.mode === "hold"

            function setMode(mode) {
                EditorState.setTemplateStretchMode(EditorState.selectedTrack, EditorState.selectedClip, mode)
            }

            Text {
                text: qsTr("When it lasts longer")
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                font.weight: Font.DemiBold
            }
            Flow {
                width: parent.width
                spacing: Theme.spacingSm
                ThemedChip {
                    text: qsTr("Repeat")
                    selected: !stretchForm.hold
                    tooltip: qsTr("The template plays again from the start")
                    onClicked: stretchForm.setMode("repeat")
                }
                ThemedChip {
                    text: qsTr("Stay on screen")
                    selected: stretchForm.hold
                    tooltip: qsTr("It enters once, stays on screen and leaves at the end")
                    onClicked: stretchForm.setMode("hold")
                }
            }
            Row {
                width: parent.width
                spacing: Theme.spacingSm
                visible: stretchForm.hold
                Text {
                    width: parent.width - holdField.width - parent.spacing
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Extra time before the exit")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    wrapMode: Text.WordWrap
                }
                ThemedNumberField {
                    id: holdField
                    width: 86
                    from: 0
                    to: 3600
                    decimals: 1
                    unit: "s"
                    // Set, not bound: the field writes its own value when it is typed into, which ends a binding, and the
                    // edge pulled on the timeline after that was not shown.
                    Component.onCompleted: value = root.stretch.holdSec || 0
                    Connections {
                        target: root
                        function onStretchChanged() { holdField.value = root.stretch.holdSec || 0 }
                    }
                    onEdited: v => EditorState.setTemplateHoldSeconds(EditorState.selectedTrack,
                                                                     EditorState.selectedClip, v)
                }
            }
            Text {
                width: parent.width
                visible: stretchForm.hold
                text: qsTr("Or pull the end of the clip on the timeline. The exit starts at %1 of the template.")
                          .arg(root.timeLabel(root.stretch.exitSec || 0))
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                wrapMode: Text.WordWrap
            }
            Flow {
                width: parent.width
                spacing: Theme.spacingSm
                visible: stretchForm.hold
                ThemedButton {
                    variant: "ghost"
                    text: qsTr("Stop at the playhead")
                    tooltip: qsTr("What you see now is what stays on screen; the exit goes on from here")
                    onClicked: EditorState.setTemplateExitAtPlayhead(EditorState.selectedTrack, EditorState.selectedClip)
                }
                ThemedButton {
                    variant: "ghost"
                    text: qsTr("Automatic")
                    tooltip: qsTr("Finds where the template starts to leave")
                    onClicked: EditorState.setTemplateExitAutomatic(EditorState.selectedTrack, EditorState.selectedClip)
                }
            }
        }

        // Its sound (0.34): off with one click, or out on a track of its own.
        Column {
            width: parent.width
            spacing: Theme.spacingSm
            visible: root.stretch.hasSound === true

            ThemedCheckBox {
                width: parent.width
                text: qsTr("Template sound")
                checked: root.stretch.soundOn === true
                onClicked: {
                    EditorState.setTemplateSound(EditorState.selectedTrack, EditorState.selectedClip, checked)
                    checked = Qt.binding(() => root.stretch.soundOn === true)
                }
            }
            ThemedButton {
                width: parent.width
                variant: "secondary"
                glyph: Theme.icons.audioLines
                visible: root.stretch.soundOn === true
                text: qsTranslate("TimelineClipItem", "Separate audio")
                tooltip: qsTr("Puts the template's sound on its own audio track, to move it, trim it or delete it")
                onClicked: EditorState.separateAudioFromSelection()
            }
        }

        // Music: another song, and the cuts between the photos moved to its beat.
        Column {
            width: parent.width
            spacing: Theme.spacingSm

            Text {
                text: qsTr("Music")
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                font.weight: Font.DemiBold
            }
            Text {
                width: parent.width
                text: root.info.hasMusic ? (root.info.musicName || qsTr("The template's music"))
                                         : qsTr("No music in this template")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                elide: Text.ElideRight
            }
            ThemedCheckBox {
                id: fitOnChange
                // Cuts between photos: a lower third or a title has none.
                visible: root.slots.length > 1
                width: parent.width
                text: qsTr("Fit the cuts to the beat of the new song")
                checked: true
            }
            ThemedButton {
                width: parent.width
                variant: "secondary"
                glyph: Theme.icons.music
                text: root.info.hasMusic ? qsTr("Change the music…") : qsTr("Add music…")
                tooltip: qsTr("A song from your computer, cut to the template's length")
                onClicked: {
                    const url = FileDialogs.openFile(qsTr("Choose a song"), [AssetLibrary.mediaNameFilter()])
                    if (url.toString().length > 0)
                        EditorState.replaceTemplateMusic(root.assetId, url, fitOnChange.checked)
                }
            }
            ThemedButton {
                width: parent.width
                variant: "ghost"
                glyph: Theme.icons.audioLines
                visible: root.slots.length > 1
                enabled: !EditorState.templateBeatFitRunning
                text: EditorState.templateBeatFitRunning ? qsTr("Listening to the music…") : qsTr("Fit the cuts to the beat")
                tooltip: qsTr("Moves the change from one photo to the next onto the nearest beat, keeping their order (one undo step). Without a beat, a steady 120 BPM.")
                onClicked: EditorState.fitTemplateCutsToBeat(root.assetId)
            }
        }

        ThemedButton {
            width: parent.width
            visible: root.info.inside !== true
            variant: "secondary"
            glyph: Theme.icons.shuffle
            text: qsTr("Change template…")
            tooltip: qsTr("Another template with the same photos and texts")
            onClicked: EditorState.requestTemplatePicker("swap", root.assetId, [])
        }

        ThemedButton {
            id: brandButton
            width: parent.width
            property bool hasKit: !EditorState.brandKit().empty
            visible: hasKit
            variant: "ghost"
            glyph: Theme.icons.store
            text: qsTr("Apply my brand")
            tooltip: qsTr("Your logo, colours and font (Templates › My brand)")
            onClicked: EditorState.applyBrandKitToTemplate(root.assetId)
            Connections {
                target: EditorState
                function onBrandKitChanged() { brandButton.hasKit = !EditorState.brandKit().empty }
            }
        }

        ThemedButton {
            width: parent.width
            variant: "ghost"
            visible: root.info.inside !== true
            glyph: Theme.icons.layers
            text: qsTr("Open the composition")
            tooltip: qsTr("Edit the template inside: move, retime or restyle any of its layers")
            onClicked: EditorState.openCompositeAsset(root.assetId)
        }

        ThemedButton {
            width: parent.width
            variant: "ghost"
            glyph: Theme.icons.download
            text: qsTr("Save as my template…")
            tooltip: qsTr("Keep this version, with your changes, in Templates › Scenes")
            onClicked: EditorState.requestSaveTemplate(root.assetId)
        }
    }
}
