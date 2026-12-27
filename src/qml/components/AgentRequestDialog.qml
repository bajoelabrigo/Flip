import QtQuick
import QtQuick.Controls.Basic
import Drift

// An assistant called and access was off (0.39): the user decides here instead of looking for the switch.
ThemedDialog {
    id: root

    property string who: EditorState.mcp.agentRequest

    title: qsTr("%1 wants to edit with you").arg(shownWho)
    property string shownWho: ""
    preferredWidth: Theme.dialogWidthMd
    acceptText: qsTr("Allow")
    rejectText: qsTr("No")
    acceptOnReturn: false
    closePolicy: Popup.NoAutoClose

    onWhoChanged: {
        if (who.length > 0) {
            shownWho = who
            always.checked = true
            open()
        } else if (opened) {
            close()
        }
    }
    onAccepted: {
        EditorState.mcp.answerAgentRequest(true, always.checked)
        if (EditorState.mcp.error.length > 0)
            Toasts.error(EditorState.mcp.error)
    }
    onRejected: EditorState.mcp.answerAgentRequest(false, false)

    contentItem: Column {
        width: parent ? parent.width : root.preferredWidth
        spacing: Theme.spacingXl

        ThemedLabel {
            width: parent.width
            size: "sm"
            text: qsTr("It is a program on this computer. It will be able to change this project, use your files and export. You will see what it does, you can stop it at any moment, and everything can be undone.")
        }
        ThemedCheckBox {
            id: always
            text: qsTr("Do not ask again")
            tooltip: qsTr("You can change it in Advanced › Agent Access")
        }
    }
}
