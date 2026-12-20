import QtQuick
import QtQuick.Controls.Basic
import Drift
import ".."

Item {
    id: root

    property int clipDataRevision: 0
    readonly property var clipData: {
        void clipDataRevision
        return EditorState.selectedClipData
    }
    readonly property bool hasSelection: !!clipData && Object.keys(clipData).length > 0
    readonly property string clipKind: hasSelection ? (clipData.kind || "") : ""
    // A model clip is always a 3D layer: its rect is the model's bounding-box front face.
    readonly property bool isModel3d: clipKind === "model3d"
    readonly property bool isTransformLayer: clipKind === "adjustment"
                                             && clipData.adjustmentKind === "transform"
    // The dest-reading blend modes copy the canvas aside before they draw, so a depth test cannot
    // sort them; depth occlusion is only offered on a Normal blend.
    readonly property bool blendIsNormal: !hasSelection
                                          || (clipData.blendMode || "normal") === "normal"
    // The transform clips over this one, innermost first; the nearest names its frame.
    readonly property var transformParents: hasSelection ? (clipData.transformParents || []) : []
    readonly property string parentName: transformParents.length > 0
                                         ? (transformParents[0].name || qsTr("Transform")) : ""
    readonly property int canvasW: {
        void EditorState.tracksRevision
        return Math.max(1, EditorState.projectFile.projectWidth())
    }
    readonly property int canvasH: {
        void EditorState.tracksRevision
        return Math.max(1, EditorState.projectFile.projectHeight())
    }

    readonly property var propOpacity: { "key": "opacity", "label": qsTr("Opacity"), "def": 1.0, "decimals": 2 }
    readonly property var propX: { "key": "x", "label": "X", "def": 0.0, "decimals": 0 }
    readonly property var propY: { "key": "y", "label": "Y", "def": 0.0, "decimals": 0 }
    readonly property var propWidth: { "key": "width", "label": qsTr("Width"), "def": root.canvasW, "decimals": 0 }
    readonly property var propHeight: { "key": "height", "label": qsTr("Height"), "def": root.canvasH, "decimals": 0 }
    readonly property var propRotation: { "key": "rotation", "label": qsTr("Angle"), "def": 0.0, "decimals": 1 }
    readonly property var propRotationX: { "key": "rotationX", "label": qsTr("Tilt X"), "def": 0.0, "decimals": 1 }
    readonly property var propRotationY: { "key": "rotationY", "label": qsTr("Tilt Y"), "def": 0.0, "decimals": 1 }
    readonly property var propZ: { "key": "z", "label": qsTr("Depth"), "def": 0.0, "decimals": 0 }
    readonly property var propPerspective: { "key": "perspective", "label": qsTr("Perspective"), "def": 2000.0, "decimals": 0 }

    // Link X and Y keyframes and motion curves together for synchronized 2D paths
    property bool positionLinked: EditorState.positionLinked
    onPositionLinkedChanged: {
        if (EditorState.positionLinked !== positionLinked)
            EditorState.positionLinked = positionLinked
    }

    // One slider that scales width and height together about the box centre; the link button
    // swaps it for the separate Width/Height rows.
    property bool sizeLinked: true
    readonly property bool isText: clipKind === "text" || clipKind === "subtitle"

    // 100% is the box that fills the canvas on its tighter axis — what Reset and a fitted
    // import both produce — whatever the clip's own aspect ratio.
    property int liveRevision: 0
    readonly property real scaleAtPlayhead: {
        void clipDataRevision
        void liveRevision
        if (!hasSelection)
            return 1
        const w = transformAt("width", canvasW)
        const h = transformAt("height", canvasH)
        // A text's or a shape's 100 % is its own size, as the timeline's Scale line reads it (0.30:
        // a new title read «Scale 10 %», tests #10); anything else, the frame.
        if (clipKind === "text" || clipKind === "shape") {
            const nat = EditorState.clipNaturalSize(EditorState.selectedTrack, EditorState.selectedClip)
            if (nat && nat.w > 0 && nat.h > 0)
                return Math.max(w / nat.w, h / nat.h)
        }
        return Math.max(w / canvasW, h / canvasH)
    }

    property var scaleDragStart: null

    // The keys a row shows: a lone static key (the clip's own value, `static`) is no keys, so the row is not
    // "animated" and the diamond, not typing, starts the animation (0.29).
    function keysOf(key) {
        const entry = clipData.keyframes && clipData.keyframes[key]
        return entry && entry.points && !entry["static"] ? entry.points : []
    }

    function transformAt(key, def) {
        return EditorState.propertyValueAt(EditorState.selectedTrack, EditorState.selectedClip,
                                           key, EditorState.inspectorPlayheadSeconds, def)
    }

    function beginScaleDrag() {
        scaleDragStart = {
            "x": transformAt("x", 0),
            "y": transformAt("y", 0),
            "w": transformAt("width", canvasW),
            "h": transformAt("height", canvasH),
            "scale": scaleAtPlayhead,
            "pixelSize": (clipData.textStyle && clipData.textStyle.pixelSize) || 64
        }
    }

    function keyScaleAtPlayhead() {
        const at = EditorState.inspectorPlayheadSeconds
        const values = {
            "x": transformAt("x", 0),
            "y": transformAt("y", 0),
            "width": transformAt("width", canvasW),
            "height": transformAt("height", canvasH)
        }
        EditorState.beginEditSession(qsTr("Scale keyframe"))
        for (const key in values)
            EditorState.setClipKeyframe(EditorState.selectedTrack, EditorState.selectedClip, key, at, values[key])
        EditorState.endEditSession(true)
    }

    function applyScale(scale) {
        const s = scaleDragStart
        if (!s || s.scale <= 0)
            return
        const k = scale / s.scale
        const w = Math.max(1, s.w * k)
        const h = Math.max(1, s.h * k)
        // A keyed size is grown about its anchor by the renderer: X/Y stay where they are, or it moves twice.
        const pivoted = EditorState.sizeGrowsAboutAnchor(EditorState.selectedTrack, EditorState.selectedClip)
        const x = pivoted ? s.x : s.x + (s.w - w) / 2
        const y = pivoted ? s.y : s.y + (s.h - h) / 2
        if (isText) {
            EditorState.previewSetTextRect(EditorState.selectedTrack, EditorState.selectedClip,
                                           x, y, w, h, Math.round(s.pixelSize * k))
        } else {
            EditorState.previewSetClipRect(EditorState.selectedTrack, EditorState.selectedClip,
                                           x, y, w, h)
        }
    }

    height: contentCol.height
    implicitHeight: contentCol.height

    function refreshFields() {}

    Connections {
        target: EditorState
        function onSelectionChanged() { root.clipDataRevision++ }
        function onSelectedClipDataChanged() { root.clipDataRevision++ }
        function onTracksChanged() { root.clipDataRevision++ }
        function onClipPropertiesPreviewed(trackIndex, clipIndex, keys) {
            if (!scaleSlider.pressed && (keys.indexOf("width") >= 0 || keys.indexOf("height") >= 0))
                root.liveRevision++
        }
    }

    Column {
        id: contentCol
        width: root.width
        spacing: Theme.spacingXl

        Column {
            width: root.width
            spacing: 10

            TransformLayerCard {
                visible: root.isTransformLayer
                width: parent.width
                clipData: root.clipData
            }

            // After Effects' Align panel (0.29, lower thirds): one layer lines up with the frame, several with
            // each other; three or more can be spaced evenly.
            Row {
                width: parent.width
                spacing: 2
                readonly property bool many: (EditorState.selection || []).length > 1
                Text {
                    width: 74
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Align")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                }
                Repeater {
                    model: [
                        { mode: "left", glyph: "align-start-vertical", tip: qsTr("Align left edges") },
                        { mode: "hcenter", glyph: "align-center-vertical", tip: qsTr("Align centres across") },
                        { mode: "right", glyph: "align-end-vertical", tip: qsTr("Align right edges") },
                        { mode: "top", glyph: "align-start-horizontal", tip: qsTr("Align top edges") },
                        { mode: "vcenter", glyph: "align-center-horizontal", tip: qsTr("Align centres up and down") },
                        { mode: "bottom", glyph: "align-end-horizontal", tip: qsTr("Align bottom edges") },
                        { mode: "distH", glyph: "align-horizontal-distribute-center", tip: qsTr("Space evenly across (three or more)") },
                        { mode: "distV", glyph: "align-vertical-distribute-center", tip: qsTr("Space evenly up and down (three or more)") }
                    ]
                    IconButton {
                        required property var modelData
                        buttonSize: 30
                        iconSize: 16
                        glyph: modelData.glyph
                        tooltip: modelData.tip + (parent.many ? "" : " · " + qsTr("with the frame"))
                        onClicked: EditorState.alignSelected(modelData.mode)
                    }
                }
            }

            Row {
                visible: root.transformParents.length > 0 && !root.isTransformLayer
                width: parent.width
                spacing: Theme.spacingMd

                Text {
                    anchors.verticalCenter: parent.verticalCenter
                    width: parent.width - selectParentButton.width - parent.spacing
                    wrapMode: Text.WordWrap
                    text: qsTr("Also moved by %1").arg(root.parentName)
                    color: Theme.clipTransform
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                }
                ThemedButton {
                    id: selectParentButton
                    text: qsTr("Select")
                    onClicked: EditorState.selectTransformParent()
                }
            }

            // The how-to of keyframes lives in the chip's tooltip: as the first thing on screen
            // when a clip is picked it read as a lesson before the sliders a beginner came for.
            ThemedChip {
                text: qsTr("Auto keyframes")
                selected: EditorState.autoKeyEnabled
                tooltip: qsTr("Move to a time, set a value, then click the diamond to add a keyframe. With Auto keyframes on, dragging a slider or the preview also creates them.")
                onClicked: EditorState.autoKeyEnabled = !EditorState.autoKeyEnabled
            }

            Item {
                width: parent.width
                height: posLinkButton.height

                Text {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    text: root.positionLinked ? qsTr("Position (px, linked)") : qsTr("Position (px)")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    font.weight: Font.Medium
                }

                IconButton {
                    id: posLinkButton
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 24
                    iconSize: 14
                    glyph: root.positionLinked ? Theme.icons.linkTwo : Theme.icons.unlink
                    active: root.positionLinked
                    tooltip: root.positionLinked ? qsTr("Separate X and Y keyframes")
                                                 : qsTr("Link X and Y keyframes and motion curves")
                    onClicked: root.positionLinked = !root.positionLinked
                }
            }

            Text {
                visible: root.transformParents.length > 0 && !root.isTransformLayer
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("Measured inside %1's frame").arg(root.parentName)
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
            }

            PropertyKeyframeRow {
                width: parent.width
                propDef: root.propX
                keyframeList: root.keysOf("x")
                linkedPropKey: root.positionLinked ? "y" : ""
                useSlider: true
                sliderFrom: -root.canvasW
                sliderTo: root.canvasW * 2
                unit: "px"
            }
            PropertyKeyframeRow {
                width: parent.width
                propDef: root.propY
                keyframeList: root.keysOf("y")
                linkedPropKey: root.positionLinked ? "x" : ""
                useSlider: true
                sliderFrom: -root.canvasH
                sliderTo: root.canvasH * 2
                unit: "px"
            }

            Item {
                width: parent.width
                height: sizeLinkButton.height

                Text {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    text: root.sizeLinked ? qsTr("Scale") : qsTr("Size (px)")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    font.weight: Font.Medium
                }

                IconButton {
                    id: sizeLinkButton
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 24
                    iconSize: 14
                    glyph: root.sizeLinked ? Theme.icons.linkTwo : Theme.icons.unlink
                    active: root.sizeLinked
                    tooltip: root.sizeLinked ? qsTr("Edit width and height separately")
                                             : qsTr("Scale width and height together")
                    onClicked: {
                        root.sizeLinked = !root.sizeLinked
                        // The box as it is now is 100 % of Scale X / Y, the first time they are split.
                        if (!root.sizeLinked && !(root.clipData.scaleRefW > 0))
                            EditorState.setClipScaleReference(EditorState.selectedTrack, EditorState.selectedClip,
                                                              root.transformAt("width", root.canvasW),
                                                              root.transformAt("height", root.canvasH))
                    }
                }
            }

            Row {
                visible: root.sizeLinked
                width: parent.width
                spacing: 8

                // The joined Scale keys as After Effects' does: Position and Size together at the
                // playhead, so the clip grows from its centre (0.29: the row had no diamond).
                // Lit while Scale is animated, and a remove button on its own key (0.37: it always looked the
                // same, so a key made from it seemed not to have been made).
                IconButton {
                    id: scaleKeyButton
                    readonly property var keyHere: {
                        void EditorState.inspectorPlayheadSeconds
                        const list = root.keysOf("width")
                        const t = EditorState.inspectorPlayheadSeconds
                        for (let i = 0; i < list.length; ++i) {
                            if (Math.abs(list[i].seconds - t) <= 1 / 30)
                                return list[i]
                        }
                        return null
                    }
                    anchors.verticalCenter: parent.verticalCenter
                    buttonSize: 24
                    iconSize: 16
                    active: root.keysOf("width").length > 0
                    glyph: keyHere ? Theme.icons.diamondMinus : Theme.icons.diamondPlus
                    tooltip: keyHere ? qsTr("Remove the Scale keyframe at the playhead")
                                     : qsTr("Add a keyframe for Scale at the playhead")
                    onClicked: {
                        if (!keyHere) {
                            root.keyScaleAtPlayhead()
                            return
                        }
                        const at = keyHere.seconds
                        EditorState.beginEditSession(qsTr("Scale keyframe"))
                        for (const key of ["width", "height"])
                            EditorState.removeClipKeyframe(EditorState.selectedTrack, EditorState.selectedClip, key, at)
                        EditorState.endEditSession(true)
                    }
                }

                ThemedSlider {
                    id: scaleSlider
                    lockWhilePlaying: true
                    label: qsTr("Scale")
                    width: parent.width - scaleReadout.width - scaleKeyButton.width - 2 * parent.spacing
                    anchors.verticalCenter: parent.verticalCenter
                    from: 0.05
                    to: 4
                    valueFormatter: function (v) { return Math.round(v * 100) + "%" }
                    Binding on value {
                        when: !scaleSlider.pressed
                        restoreMode: Binding.RestoreNone
                        value: root.scaleAtPlayhead
                    }
                    onPressedChanged: {
                        if (pressed) {
                            root.beginScaleDrag()
                            EditorState.beginPreviewDrag(qsTr("Scale clip"))
                        } else {
                            EditorState.commitPreviewDrag()
                        }
                    }
                    onMoved: root.applyScale(value)
                }

                Text {
                    id: scaleReadout
                    width: 48
                    anchors.verticalCenter: parent.verticalCenter
                    horizontalAlignment: Text.AlignRight
                    text: Math.round((scaleSlider.pressed ? scaleSlider.value : root.scaleAtPlayhead) * 100) + "%"
                    color: Theme.panelForeground
                    font.family: Theme.monoFontFamily
                    font.pixelSize: Theme.fontSizeSm

                    // Dragged sideways like After Effects' values (0.29): one per cent a pixel.
                    ScrubArea {
                        anchors.fill: parent
                        anchors.margins: -3
                        value: root.scaleAtPlayhead
                        from: scaleSlider.from
                        to: scaleSlider.to
                        stepPerPixel: 0.01
                        onStarted: {
                            root.beginScaleDrag()
                            EditorState.beginPreviewDrag(qsTr("Scale clip"))
                        }
                        onScrubbed: v => root.applyScale(v)
                        onFinished: EditorState.commitPreviewDrag()
                    }
                }
            }

            // Scale X / Y in % as After Effects (0.29, Jorge): squash and stretch read as 120 % / 80 %, not pixels.
            // 100 % is the box when the scale was split (or «This size is 100 %»); the keys are Width / Height's.
            Column {
                id: scalePercent
                visible: !root.sizeLinked
                width: parent.width
                spacing: Theme.spacingXs
                // Without a reference yet (the scale was split on another layer: the switch is remembered), 100 % is
                // the layer's own size at its start, not the frame (a new shape read 11 % / 19 %).
                readonly property real refW: root.clipData.scaleRefW > 0 ? root.clipData.scaleRefW
                    : EditorState.propertyValueAt(EditorState.selectedTrack, EditorState.selectedClip, "width", 0, root.canvasW)
                readonly property real refH: root.clipData.scaleRefH > 0 ? root.clipData.scaleRefH
                    : EditorState.propertyValueAt(EditorState.selectedTrack, EditorState.selectedClip, "height", 0, root.canvasH)
                readonly property real w: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("width", root.canvasW) }
                readonly property real h: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("height", root.canvasH) }
                function setSize(key, value) {
                    // The size the percentages count from is kept on the first edit, so it does not move with the keys.
                    const fromW = refW, fromH = refH
                    if (!(root.clipData.scaleRefW > 0))
                        EditorState.setClipScaleReference(EditorState.selectedTrack, EditorState.selectedClip, fromW, fromH)
                    // About the anchor point, as After Effects: the position follows (it used to grow from the corner).
                    EditorState.setClipScaledSize(EditorState.selectedTrack, EditorState.selectedClip, key,
                                                  EditorState.inspectorPlayheadSeconds, Math.max(1, value))
                }
                Row {
                    width: parent.width
                    spacing: Theme.spacingSm
                    IconButton {
                        anchors.verticalCenter: parent.verticalCenter
                        buttonSize: 28
                        iconSize: 14
                        glyph: Theme.icons.diamondPlus
                        tooltip: qsTr("Add a keyframe for Scale X and Y at the playhead")
                        onClicked: {
                            const at = EditorState.inspectorPlayheadSeconds
                            EditorState.beginEditSession(qsTr("Scale keyframe"))
                            EditorState.setClipKeyframe(EditorState.selectedTrack, EditorState.selectedClip, "width", at, scalePercent.w)
                            EditorState.setClipKeyframe(EditorState.selectedTrack, EditorState.selectedClip, "height", at, scalePercent.h)
                            EditorState.endEditSession(true)
                        }
                    }
                    ThemedLabel { anchors.verticalCenter: parent.verticalCenter; text: qsTr("Scale X"); size: "sm" }
                    ThemedNumberField {
                        id: scaleXField
                        width: (parent.width - 28 - 2 * 60 - 5 * parent.spacing) / 2
                        from: 0
                        to: 10000
                        unit: "%"
                        Binding on value {
                            when: !scaleXField.activeFocus
                            restoreMode: Binding.RestoreNone
                            value: Math.round(scalePercent.w / scalePercent.refW * 1000) / 10
                        }
                        onEdited: v => scalePercent.setSize("width", v / 100 * scalePercent.refW)
                    }
                    ThemedLabel { anchors.verticalCenter: parent.verticalCenter; text: qsTr("Scale Y"); size: "sm" }
                    ThemedNumberField {
                        id: scaleYField
                        width: (parent.width - 28 - 2 * 60 - 5 * parent.spacing) / 2
                        from: 0
                        to: 10000
                        unit: "%"
                        Binding on value {
                            when: !scaleYField.activeFocus
                            restoreMode: Binding.RestoreNone
                            value: Math.round(scalePercent.h / scalePercent.refH * 1000) / 10
                        }
                        onEdited: v => scalePercent.setSize("height", v / 100 * scalePercent.refH)
                    }
                }
                ThemedButton {
                    text: qsTr("This size is 100 %")
                    tooltip: qsTr("Scale X and Y count from the box as it is now")
                    onClicked: EditorState.setClipScaleReference(EditorState.selectedTrack, EditorState.selectedClip,
                                                                 scalePercent.w, scalePercent.h)
                }
            }

            PropertyKeyframeRow {
                visible: !root.sizeLinked
                width: parent.width
                propDef: root.propWidth
                keyframeList: root.keysOf("width")
                useSlider: true
                sliderFrom: 1
                sliderTo: Math.max(root.canvasW * 2, 2)
                unit: "px"
            }
            PropertyKeyframeRow {
                visible: !root.sizeLinked
                width: parent.width
                propDef: root.propHeight
                keyframeList: root.keysOf("height")
                useSlider: true
                sliderFrom: 1
                sliderTo: Math.max(root.canvasH * 2, 2)
                unit: "px"
            }

            // The anchor point in px of the layer's box (0.29): the turn and the 3D tilt pivot there;
            // changing it keeps the layer where it is, as the Anchor tool and the timeline row do.
            Column {
                id: anchorSection
                width: parent.width
                spacing: Theme.spacingXs
                readonly property real boxW: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("width", root.canvasW) }
                readonly property real boxH: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("height", root.canvasH) }
                readonly property real fx: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("anchorX", 0.5) }
                readonly property real fy: { void root.clipDataRevision; void root.liveRevision; return root.transformAt("anchorY", 0.5) }
                function setPx(x, y) {
                    EditorState.setAnchorKeepingPlace(EditorState.selectedTrack, EditorState.selectedClip,
                                                      boxW > 0 ? x / boxW : 0.5, boxH > 0 ? y / boxH : 0.5)
                }

                Text {
                    text: qsTr("Anchor point (px)")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    font.weight: Font.Medium
                }
                Row {
                    width: parent.width
                    spacing: Theme.spacingSm
                    ThemedNumberField {
                        width: (parent.width - centreAnchorButton.width - 2 * parent.spacing) / 2
                        from: -100000
                        to: 100000
                        unit: "px"
                        id: anchorXField
                        // A Binding, not a plain value: typing into the field breaks a plain binding, and the
                        // field then kept showing the last clip's anchor when another was picked (0.29).
                        Binding on value {
                            when: !anchorXField.activeFocus
                            // Keep the shown value while typing: restoring dropped it to 0, so a typed 0 was
                            // "no change" and never applied.
                            restoreMode: Binding.RestoreNone
                            value: Math.round(anchorSection.fx * anchorSection.boxW)
                        }
                        onEdited: v => anchorSection.setPx(v, anchorSection.fy * anchorSection.boxH)
                    }
                    ThemedNumberField {
                        width: (parent.width - centreAnchorButton.width - 2 * parent.spacing) / 2
                        from: -100000
                        to: 100000
                        unit: "px"
                        id: anchorYField
                        // A Binding, not a plain value: typing into the field breaks a plain binding, and the
                        // field then kept showing the last clip's anchor when another was picked (0.29).
                        Binding on value {
                            when: !anchorYField.activeFocus
                            // Keep the shown value while typing: restoring dropped it to 0, so a typed 0 was
                            // "no change" and never applied.
                            restoreMode: Binding.RestoreNone
                            value: Math.round(anchorSection.fy * anchorSection.boxH)
                        }
                        onEdited: v => anchorSection.setPx(anchorSection.fx * anchorSection.boxW, v)
                    }
                    // The 3×3 grid of Motion Tools here too (0.29): a corner or an edge in one click, so a
                    // label can grow from its left edge without typing its width.
                    Grid {
                        id: centreAnchorButton
                        columns: 3
                        spacing: 3
                        width: 54
                        height: 54
                        Repeater {
                            model: 9
                            Rectangle {
                                id: cell
                                required property int index
                                readonly property real cx: (index % 3) / 2
                                readonly property real cy: Math.floor(index / 3) / 2
                                readonly property bool current: Math.abs(anchorSection.fx - cx) < 0.01
                                                                && Math.abs(anchorSection.fy - cy) < 0.01
                                width: 16
                                height: 16
                                radius: 3
                                color: current ? Theme.primary : cellMouse.containsMouse ? Theme.mutedForeground : Theme.panelBorder
                                MouseArea {
                                    id: cellMouse
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    cursorShape: Qt.PointingHandCursor
                                    onClicked: anchorSection.setPx(cell.cx * anchorSection.boxW, cell.cy * anchorSection.boxH)
                                }
                                ThemedToolTip {
                                    visible: cellMouse.containsMouse
                                    text: cell.index === 4 ? qsTr("Anchor in the centre")
                                                           : qsTr("Anchor point here (the layer stays where it is)")
                                }
                            }
                        }
                    }
                }
            }

            Text {
                text: qsTr("Opacity & rotation")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                font.weight: Font.Medium
            }

            PropertyKeyframeRow {
                width: parent.width
                propDef: root.propOpacity
                keyframeList: root.keysOf("opacity")
                useSlider: true
                sliderFrom: 0
                sliderTo: 1
                percent: true
            }

            PropertyKeyframeRow {
                width: parent.width
                propDef: root.propRotation
                keyframeList: root.keysOf("rotation")
                useSlider: true
                sliderFrom: -180
                sliderTo: 180
                inputFrom: -3600
                inputTo: 3600
                unit: "°"
            }

            Text {
                text: qsTr("Rotate 90°")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                font.weight: Font.Medium
            }

            Flow {
                width: parent.width
                spacing: 6
                Repeater {
                    // Plain ints avoid JS-object model role quirks (e.g. "value").
                    model: [0, 90, 180, -90]
                    delegate: ThemedChip {
                        required property int modelData
                        text: modelData + "°"
                        selected: {
                            void root.clipDataRevision
                            void EditorState.inspectorPlayheadSeconds
                            const cur = Number(root.clipData.rotationAtPlayhead || 0)
                            return Math.abs(cur - modelData) < 0.5
                        }
                        onClicked: EditorState.setClipRotationSnap(
                                       EditorState.selectedTrack, EditorState.selectedClip,
                                       modelData)
                    }
                }
            }

            ThemedSwitch {
                visible: !root.isModel3d
                text: qsTr("3D layer")
                tooltip: root.isTransformLayer
                         ? qsTr("Tilt the whole group as one flat card")
                         : qsTr("Tilt the clip and push it in depth, with 3D grips on the preview. Turning it off flattens the clip again.")
                // A Binding rather than a plain one: the click itself assigns `checked`, which
                // would otherwise sever it and leave the switch stale on the next clip.
                Binding on checked {
                    value: {
                        void root.clipDataRevision
                        return !!root.clipData.layer3d
                    }
                }
                onToggled: EditorState.setClipLayer3d(EditorState.selectedTrack,
                                                      EditorState.selectedClip, checked)
            }

            // Depth occlusion. Off by default everywhere, because track order deciding what covers
            // what is the rule the rest of the timeline relies on; this opts one clip out of it.
            ThemedSwitch {
                visible: !!root.clipData.layer3d
                enabled: root.blendIsNormal
                text: qsTr("Occlude by depth")
                tooltip: root.blendIsNormal
                         ? qsTr("Let depth decide what covers this clip, instead of its track position. Only clips with this on sort against each other; everything else still draws in track order.")
                         : qsTr("Needs the Normal blend mode — the others read the canvas behind the clip, which depth cannot sort.")
                Binding on checked {
                    value: {
                        void root.clipDataRevision
                        return !!root.clipData.depthOcclude
                    }
                }
                onToggled: EditorState.setClipDepthOcclude(EditorState.selectedTrack,
                                                           EditorState.selectedClip, checked)
            }

            // The preview gizmo's tool and the axes its handles follow. Editor preferences shared by
            // every clip, not stored on this one.
            Row {
                visible: !!root.clipData.layer3d
                spacing: 6

                Repeater {
                    model: [
                        { value: "move", glyph: Theme.icons.move3d, label: qsTr("Move"), action: "gizmoMove",
                          tip: qsTr("Arrows on the preview move the clip along each axis") },
                        { value: "rotate", glyph: Theme.icons.rotate3d, label: qsTr("Rotate"), action: "gizmoRotate",
                          tip: qsTr("Rings on the preview turn the clip about each axis") },
                        { value: "scale", glyph: Theme.icons.scale3d, label: qsTr("Scale"), action: "gizmoScale",
                          tip: qsTr("Handles on the preview stretch the clip along its own edges") }
                    ]
                    delegate: IconButton {
                        required property var modelData
                        readonly property string key: EditorState.shortcutFor(modelData.action)
                        glyph: modelData.glyph
                        variant: "text"
                        tooltip: (key.length > 0 ? qsTr("%1 (%2)").arg(modelData.label).arg(key)
                                                 : modelData.label) + "\n" + modelData.tip
                        Accessible.name: modelData.label
                        active: EditorState.preview.gizmoTool === modelData.value
                        onClicked: EditorState.preview.gizmoTool = modelData.value
                    }
                }
            }

            Flow {
                visible: !!root.clipData.layer3d
                width: parent.width
                spacing: 6

                Repeater {
                    model: [
                        { value: "global", label: qsTr("Global"),
                          tip: qsTr("Gizmo follows the camera: X across, Y down, Z toward you") },
                        { value: "local", label: qsTr("Local"),
                          tip: qsTr("Gizmo follows the clip's own edges and face, however it is turned") }
                    ]
                    delegate: ThemedChip {
                        required property var modelData
                        text: modelData.label
                        tooltip: modelData.tip
                        selected: EditorState.preview.gizmoOrientation === modelData.value
                        onClicked: EditorState.preview.gizmoOrientation = modelData.value
                    }
                }
            }

            PropertyKeyframeRow {
                visible: !!root.clipData.layer3d
                width: parent.width
                propDef: root.propRotationX
                keyframeList: root.keysOf("rotationX")
                useSlider: true
                sliderFrom: -180
                sliderTo: 180
                unit: "°"
            }
            PropertyKeyframeRow {
                visible: !!root.clipData.layer3d
                width: parent.width
                propDef: root.propRotationY
                keyframeList: root.keysOf("rotationY")
                useSlider: true
                sliderFrom: -180
                sliderTo: 180
                unit: "°"
            }
            PropertyKeyframeRow {
                visible: !!root.clipData.layer3d
                width: parent.width
                propDef: root.propZ
                keyframeList: root.keysOf("z")
                useSlider: true
                sliderFrom: -4000
                sliderTo: 1500
                unit: "px"
            }
            PropertyKeyframeRow {
                visible: !!root.clipData.layer3d
                width: parent.width
                propDef: root.propPerspective
                keyframeList: root.keysOf("perspective")
                useSlider: true
                sliderFrom: 200
                sliderTo: 8000
                unit: "px"
            }

            Text {
                visible: root.clipKind === "video"
                text: qsTr("Fix orientation")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                font.weight: Font.Medium
            }

            Text {
                visible: root.clipKind === "video"
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("Corrects the source's own rotation losslessly — unlike Angle above, this changes decoding, not just the on-screen box.")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
            }

            Flow {
                visible: root.clipKind === "video"
                width: parent.width
                spacing: 6
                Repeater {
                    model: [0, 90, 180, 270]
                    delegate: ThemedChip {
                        required property int modelData
                        text: modelData + "°"
                        selected: {
                            void root.clipDataRevision
                            return Number(root.clipData.orientation) === modelData
                        }
                        onClicked: EditorState.setClipOrientation(
                                       EditorState.selectedTrack, EditorState.selectedClip,
                                       modelData)
                    }
                }
            }

            Text {
                text: qsTr("Flip")
                color: Theme.mutedForeground
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeXs
                font.weight: Font.Medium
            }

            Flow {
                width: parent.width
                spacing: 6
                ThemedChip {
                    text: qsTr("Flip H")
                    selected: {
                        void root.clipDataRevision
                        return !!root.clipData.flipH
                    }
                    onClicked: EditorState.setClipFlip(
                                   EditorState.selectedTrack, EditorState.selectedClip,
                                   !root.clipData.flipH, !!root.clipData.flipV)
                }
                ThemedChip {
                    text: qsTr("Flip V")
                    selected: {
                        void root.clipDataRevision
                        return !!root.clipData.flipV
                    }
                    onClicked: EditorState.setClipFlip(
                                   EditorState.selectedTrack, EditorState.selectedClip,
                                   !!root.clipData.flipH, !root.clipData.flipV)
                }
            }

            // Corner pin (0.22.1): move each corner to warp the picture in perspective — a sign
            // on a wall, a screen. Offsets in project px from where the corner sits now.
            ThemedSwitch {
                text: qsTr("Distort (corner pin)")
                tooltip: qsTr("Move each corner on its own to put the clip in perspective, like a sign on a wall")
                Binding on checked {
                    value: {
                        void root.clipDataRevision
                        return !!root.clipData.cornerPinEnabled
                    }
                }
                onToggled: EditorState.setClipCornerPin(EditorState.selectedTrack, EditorState.selectedClip,
                                                        { "enabled": checked })
            }
            Column {
                width: parent.width
                visible: !!root.clipData.cornerPinEnabled
                spacing: 6
                Repeater {
                    model: [qsTr("Top left"), qsTr("Top right"), qsTr("Bottom right"), qsTr("Bottom left")]
                    // The corner's name above its two fields: «Arriba a la izquierda» does not fit
                    // beside them in a narrow panel.
                    delegate: Column {
                        id: cornerRow
                        required property string modelData
                        required property int index
                        width: parent.width
                        spacing: 2
                        function setPoint(slot, v) {
                            const pts = (root.clipData.cornerPin || [0, 0, 0, 0, 0, 0, 0, 0]).slice()
                            pts[slot] = v
                            EditorState.setClipCornerPin(EditorState.selectedTrack, EditorState.selectedClip,
                                                         { "enabled": true, "points": pts })
                        }
                        Text {
                            width: parent.width
                            text: cornerRow.modelData
                            elide: Text.ElideRight
                            color: Theme.mutedForeground
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSizeXs
                        }
                        Row {
                            width: parent.width
                            spacing: 6
                            ThemedNumberField {
                                width: (cornerRow.width - 6) / 2
                                unit: "X"
                                value: {
                                    void root.clipDataRevision
                                    return Number((root.clipData.cornerPin || [])[cornerRow.index * 2] || 0)
                                }
                                onEdited: v => cornerRow.setPoint(cornerRow.index * 2, v)
                            }
                            ThemedNumberField {
                                width: (cornerRow.width - 6) / 2
                                unit: "Y"
                                value: {
                                    void root.clipDataRevision
                                    return Number((root.clipData.cornerPin || [])[cornerRow.index * 2 + 1] || 0)
                                }
                                onEdited: v => cornerRow.setPoint(cornerRow.index * 2 + 1, v)
                            }
                        }
                    }
                }
            }
            ThemedButton {
                visible: !!root.clipData.cornerPinEnabled
                text: qsTr("Reset corners")
                onClicked: EditorState.setClipCornerPin(EditorState.selectedTrack, EditorState.selectedClip,
                                                        { "points": [0, 0, 0, 0, 0, 0, 0, 0] })
            }

            ThemedButton {
                text: qsTr("Reset position & size")
                onClicked: EditorState.resetClipTransform(
                               EditorState.selectedTrack, EditorState.selectedClip)
            }
        }
    }
}
