import QtQuick
import QtQuick.Controls.Basic
import Drift
import ".."

// How the voice says names and words (0.42): «Claude» is said «Clod». One list per language; the script
// and its captions keep the word as it is written.
ThemedDialog {
    id: root

    property string lang: "es"
    property string langName: ""
    property var entries: []

    title: qsTr("How words are said")
    preferredWidth: Theme.dialogWidthMd
    showAccept: false
    rejectText: qsTr("Close")

    function openFor(code, name) {
        root.lang = code
        root.langName = name
        reload()
        writeField.text = ""
        sayField.text = ""
        open()
        Qt.callLater(() => writeField.forceActiveFocus())
    }

    function reload() {
        root.entries = EditorState.tts.pronunciations(root.lang)
    }

    function add() {
        if (writeField.text.trim().length === 0 || sayField.text.trim().length === 0)
            return
        EditorState.tts.setPronunciation(root.lang, writeField.text, sayField.text)
        writeField.text = ""
        sayField.text = ""
        writeField.forceActiveFocus()
    }

    Connections {
        target: EditorState.tts
        function onPronunciationsChanged() { root.reload() }
    }

    contentItem: Column {
        spacing: Theme.spacingLg
        width: parent ? parent.width : 420

        ThemedLabel {
            width: parent.width
            wrapMode: Text.WordWrap
            text: qsTr("Write a name the voice says wrong and, next to it, how it sounds. For the voice in %1; the captions keep it as you wrote it.").arg(root.langName)
        }

        Row {
            width: parent.width
            spacing: Theme.spacingSm

            ThemedTextField {
                id: writeField
                width: (parent.width - addButton.width - parent.spacing * 2) / 2
                placeholderText: qsTr("As it is written")
                onAccepted: sayField.forceActiveFocus()
            }
            ThemedTextField {
                id: sayField
                width: writeField.width
                placeholderText: qsTr("As it sounds")
                onAccepted: root.add()
            }
            ThemedButton {
                id: addButton
                text: qsTr("Add")
                variant: "primary"
                enabled: writeField.text.trim().length > 0 && sayField.text.trim().length > 0
                onClicked: root.add()
            }
        }

        Text {
            visible: root.entries.length === 0
            width: parent.width
            wrapMode: Text.WordWrap
            text: ["es", "en", "pt"].indexOf(root.lang) >= 0
                  ? qsTr("No words yet. Numbers, measures, dates and Bible verses are already read in words.")
                  : qsTr("No words yet.")
            color: Theme.mutedForeground
            font.family: Theme.fontFamily
            font.pixelSize: Theme.fontSizeXs
        }

        ListView {
            id: list
            visible: root.entries.length > 0
            width: parent.width
            height: Math.min(contentHeight, 260)
            clip: true
            model: root.entries
            spacing: Theme.spacingXs
            ScrollBar.vertical: AppScrollBar { }

            delegate: Item {
                id: entry
                required property var modelData
                width: list.width
                height: removeButton.height

                Text {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width - removeButton.width) / 2 - Theme.spacingSm
                    elide: Text.ElideRight
                    text: entry.modelData.write
                    color: Theme.panelForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeSm
                }
                Text {
                    x: (parent.width - removeButton.width) / 2
                    anchors.verticalCenter: parent.verticalCenter
                    width: (parent.width - removeButton.width) / 2 - Theme.spacingSm
                    elide: Text.ElideRight
                    text: entry.modelData.say
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeSm
                }
                IconButton {
                    id: removeButton
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    glyph: Theme.icons.trash
                    tooltip: qsTr("Forget this word")
                    onClicked: EditorState.tts.setPronunciation(root.lang, entry.modelData.write, "")
                }
            }
        }
    }
}
