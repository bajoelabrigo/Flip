import QtQuick
import QtQuick.Controls.Basic
import Drift
import ".."

// The texts and colours of a video drawn by code (0.41): change them here and it is drawn again in its place.
Item {
    id: root

    property var info: ({})
    property var edits: ({})
    property bool busy: false
    readonly property var fields: info.fields || []
    readonly property int pending: Object.keys(edits).length

    height: contentCol.height
    implicitHeight: contentCol.height

    function reload() {
        info = EditorState.drawnSceneInfo(EditorState.selectedTrack, EditorState.selectedClip)
        edits = ({})
        busy = EditorState.drawnSceneBusy()
    }

    function edit(index, value) {
        const next = Object.assign({}, edits)
        if (value === fields[index].value)
            delete next[index]
        else
            next[index] = value
        edits = next
    }

    Component.onCompleted: reload()

    Connections {
        target: EditorState
        function onSelectionChanged() { Qt.callLater(root.reload) }
        function onDrawnSceneChanged() { root.reload() }
    }

    Column {
        id: contentCol
        width: root.width
        spacing: Theme.spacingLg

        ThemedLabel {
            width: parent.width
            size: "sm"
            text: root.fields.length > 0
                  ? qsTr("Change a text or a colour and press Update: the video is drawn again in its place.")
                  : qsTr("This video has no texts or colours that can be changed here. Ask Claude to change it.")
        }

        Repeater {
            model: root.fields.length
            delegate: Column {
                id: row
                required property int index
                readonly property var field: root.fields[index] || ({})
                readonly property string shown: root.edits[index] !== undefined ? root.edits[index] : (field.value || "")
                width: contentCol.width
                spacing: Theme.spacingXs

                ThemedLabel {
                    width: parent.width
                    size: "sm"
                    text: row.field.label || ""
                }
                ThemedTextField {
                    width: parent.width
                    visible: row.field.colour !== true
                    enabled: !root.busy
                    text: row.field.value || ""
                    onTextEdited: root.edit(row.index, text)
                }
                ColorSwatchField {
                    visible: row.field.colour === true
                    enabled: !root.busy
                    hex: row.shown
                    tooltip: row.field.label || ""
                    // #aarrggbb from the picker; the scene takes #rrggbb.
                    onEdited: v => root.edit(row.index, "#" + v.toString().slice(-6))
                }
            }
        }

        ThemedButton {
            width: parent.width
            visible: root.fields.length > 0
            variant: "primary"
            enabled: root.pending > 0 && !root.busy
            text: root.busy ? qsTr("Drawing…") : qsTr("Update")
            onClicked: {
                const changes = Object.keys(root.edits).map(i => ({ path: root.fields[i].path, value: root.edits[i] }))
                if (EditorState.updateDrawnScene(EditorState.selectedTrack, EditorState.selectedClip, changes))
                    root.busy = true
            }
        }

        ThemedButton {
            width: parent.width
            visible: (root.info.events || 0) > 0
            enabled: !root.busy
            glyph: Theme.icons.audioLines
            text: qsTr("Add sounds to the scene")
            onClicked: EditorState.addDrawnSceneSounds(EditorState.selectedTrack, EditorState.selectedClip)
        }
    }
}
