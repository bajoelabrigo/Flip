import QtQuick
import QtQuick.Controls.Basic
import Drift

// What the assistant is doing, with a Stop button (0.39): a small card at the bottom of the window while it works,
// so nobody wonders whether something is happening or how to end it.
Rectangle {
    id: root

    readonly property bool stopped: EditorState.mcp.agentStopped

    visible: EditorState.mcp.agentBusy
    width: Math.min(420, parent ? parent.width - Theme.spacing3xl * 2 : 420)
    height: body.implicitHeight + Theme.spacingXl * 2
    radius: Theme.radiusMd
    color: Theme.panelBackground
    border.width: Theme.borderWidth
    border.color: stopped ? Theme.warning : Theme.primary

    Accessible.role: Accessible.StatusBar
    Accessible.name: title.text + ". " + action.text

    // The card is not a hole: a click on it does not reach the timeline.
    MouseArea { anchors.fill: parent }

    Column {
        id: body
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.verticalCenter: parent.verticalCenter
        anchors.leftMargin: Theme.spacingXl
        anchors.rightMargin: Theme.spacingXl
        spacing: Theme.spacingMd

        Item {
            width: parent.width
            height: Math.max(words.implicitHeight, stopButton.height)

            IconGlyph {
                id: icon
                glyph: root.stopped ? Theme.icons.warning : Theme.icons.sparkles
                iconSize: Theme.iconSizeMd
                iconColor: root.stopped ? Theme.warning : Theme.primary
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter

                SequentialAnimation on opacity {
                    running: root.visible && !root.stopped
                    loops: Animation.Infinite
                    alwaysRunToEnd: true
                    NumberAnimation { to: 0.35; duration: 700; easing.type: Easing.InOutQuad }
                    NumberAnimation { to: 1; duration: 700; easing.type: Easing.InOutQuad }
                }
            }

            Column {
                id: words
                anchors.left: icon.right
                anchors.leftMargin: Theme.spacingLg
                anchors.right: stopButton.left
                anchors.rightMargin: Theme.spacingLg
                anchors.verticalCenter: parent.verticalCenter
                spacing: Theme.spacingXs

                ThemedLabel {
                    id: title
                    width: parent.width
                    size: "sm"
                    tone: "default"
                    font.weight: Font.Medium
                    wrapMode: Text.NoWrap
                    elide: Text.ElideRight
                    text: root.stopped ? qsTr("You stopped %1").arg(EditorState.mcp.agentName)
                                       : qsTr("%1 is working").arg(EditorState.mcp.agentName)
                }
                ThemedLabel {
                    id: action
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: root.stopped ? qsTr("Nothing more changes until you let it continue. What it did can be undone.")
                          : EditorState.mcp.agentAction
                            + (EditorState.mcp.agentProgress >= 0 ? " · " + Math.round(EditorState.mcp.agentProgress * 100) + " %" : "…")
                }
            }

            ThemedButton {
                id: stopButton
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                variant: root.stopped ? "primary" : "secondary"
                glyph: root.stopped ? Theme.icons.play : Theme.icons.square
                text: root.stopped ? qsTr("Let it continue") : qsTr("Stop")
                tooltip: root.stopped ? qsTr("Then write to %1 to go on").arg(EditorState.mcp.agentName)
                                      : qsTr("Stop the assistant and what it is making")
                onClicked: root.stopped ? EditorState.mcp.resumeAgent() : EditorState.mcp.stopAgent()
            }
        }

        ThemedProgressBar {
            width: parent.width
            barHeight: 4
            visible: !root.stopped && EditorState.mcp.agentProgress >= 0
            value: Math.max(0, EditorState.mcp.agentProgress)
        }
    }
}
