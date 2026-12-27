import QtQuick
import QtQuick.Controls.Basic
import Drift

// Localhost MCP, written for the person connecting an assistant rather than for someone
// reading a protocol spec. Access is per session; the key persists so a pasted setup keeps
// working across launches.
//
// One surface, two hosts: AgentAccessDialog (the desktop header button) and the Agent
// access section of SettingsPane, which is where the phone reaches it. Phase 0 added a
// cut-down copy of this to SettingsPane, and the two immediately said different things
// about the same switch — the mobile copy offered only the Claude command, so an "Allow
// for this session" toggled there could not be connected from Cursor at all.
Column {
    id: root

    property bool detailsOpen: false
    property bool pressed: false
    readonly property bool phone: Qt.platform.os === "android"
    signal createRequested()
    // The dialog leads with its own explanation; the settings section has a heading above
    // it and does not need a second one.
    property bool showIntro: true

    spacing: Theme.spacingXl

    readonly property var claude: EditorState.mcp.claude
    // After a test that found something wrong, the button puts it right.
    readonly property bool working: claude.connected && (claude.checks.length === 0 || claude.allGood)

    Component.onCompleted: claude.look()

    ThemedLabel {
        width: parent.width
        size: "sm"
        visible: root.showIntro
        text: qsTr("Tell Claude what you want and it edits here, in this window: videos from an idea, captions, cuts, music. You watch, you can stop it at any moment, and everything can be undone.")
    }

    // One button (0.39). What it needs — access, the plugin, where this program is — is done by it.
    Column {
        width: parent.width
        spacing: Theme.spacingLg
        visible: !root.phone

        ThemedButton {
            width: parent.width
            variant: root.working ? "secondary" : "primary"
            glyph: Theme.icons.sparkles
            enabled: !root.claude.busy
            text: root.claude.busy ? qsTr("One moment…")
                  : root.working ? qsTr("Test the connection") : qsTr("Connect with Claude")
            onClicked: {
                root.pressed = true
                if (root.working)
                    root.claude.test()
                else
                    root.claude.connectNow()
            }
        }

        Repeater {
            model: root.claude.checks
            delegate: Row {
                required property var modelData
                width: root.width
                spacing: Theme.spacingMd
                IconGlyph {
                    id: mark
                    glyph: modelData.ok ? Theme.icons.success : Theme.icons.warning
                    iconSize: Theme.iconSizeMd
                    iconColor: modelData.ok ? Theme.constructive : Theme.warning
                }
                ThemedLabel {
                    width: parent.width - mark.width - parent.spacing
                    size: "sm"
                    tone: "default"
                    text: modelData.text + (modelData.detail.length > 0 ? ": " + modelData.detail : "")
                }
            }
        }

        ThemedLabel {
            width: parent.width
            size: "sm"
            visible: !root.claude.busy && root.claude.allGood
            color: Theme.constructive
            text: qsTr("Ready. Open a new conversation in Claude Code and ask for your video. If Flip Studio is closed, it opens by itself.")
        }

        // Claude Code is not here: say how to get it instead of failing.
        Column {
            width: parent.width
            spacing: Theme.spacingLg
            visible: root.pressed && !root.claude.busy && !root.claude.found

            ThemedLabel {
                width: parent.width
                size: "sm"
                tone: "default"
                text: qsTr("Claude Code is not on this computer yet. Install it, sign in once, come back and press Connect again.")
            }
            ThemedButton {
                width: parent.width
                variant: "secondary"
                glyph: Theme.icons.download
                text: qsTr("How to install Claude Code")
                onClicked: Qt.openUrlExternally("https://getflipstudio.com/claude")
            }
        }

        ThemedButton {
            width: parent.width
            visible: root.showIntro && root.claude.connected
            variant: "primary"
            glyph: Theme.icons.wand
            text: qsTr("What do you want to make?")
            onClicked: root.createRequested()
        }
    }

    Rectangle { width: parent.width; height: Theme.borderWidth; color: Theme.panelBorder; visible: !root.phone }

    ThemedSwitch {
        checked: EditorState.mcp.enabled
        text: qsTr("Allow for this session")
        tooltip: qsTr("Let an assistant on this device edit this project until you turn it off or quit.")
        onToggled: EditorState.mcp.enabled = checked
    }

    // Visible whenever there is something to act on: normally that means access is
    // currently on, but a start-on-launch attempt that failed leaves startOnLaunch
    // set and running false — the switch has to stay reachable then too, or turning
    // it back off (to stop the next launch from trying again) has nowhere to happen.
    ThemedSwitch {
        visible: EditorState.mcp.running || EditorState.mcp.startOnLaunch
        checked: EditorState.mcp.startOnLaunch
        text: qsTr("Start agent on startup")
        tooltip: qsTr("Skip the manual toggle next time you open Flip Studio. Turning access off resets this.")
        onToggled: EditorState.mcp.startOnLaunch = checked
    }

    ThemedLabel {
        width: parent.width
        visible: EditorState.mcp.error.length > 0
        text: EditorState.mcp.error
        color: Theme.destructive
    }

    ThemedLabel {
        width: parent.width
        visible: !EditorState.mcp.running && root.phone
        wrapMode: Text.WordWrap
        text: qsTr("Turn this on, then copy the setup for Cursor or Claude and paste it into that app.")
    }

    Column {
        width: parent.width
        spacing: Theme.spacingLg
        visible: EditorState.mcp.running

        Row {
            spacing: Theme.spacingMd

            IconGlyph {
                glyph: Theme.icons.success
                iconSize: Theme.iconSizeMd
                iconColor: Theme.constructive
                anchors.verticalCenter: parent.verticalCenter
            }

            Text {
                text: qsTr("Access is on")
                color: Theme.constructive
                font.family: Theme.fontFamily
                font.pixelSize: Theme.fontSizeSm
                font.weight: Font.Medium
                anchors.verticalCenter: parent.verticalCenter
            }
        }

        // The address alone is not enough to connect — the server rejects any request
        // without the session token — so the copyable setup has to sit beside the switch.
        ThemedLabel {
            width: parent.width
            wrapMode: Text.WordWrap
            visible: EditorState.mcp.url.length > 0
            size: "sm"
            text: qsTr("Listening on %1").arg(EditorState.mcp.url)
        }

        ThemedButton {
            variant: "ghost"
            glyph: root.detailsOpen ? Theme.icons.chevronDown : Theme.icons.chevronRight
            text: qsTr("Other assistants and more options")
            onClicked: root.detailsOpen = !root.detailsOpen
        }

        Column {
            width: parent.width
            spacing: Theme.spacingMd
            visible: root.detailsOpen

            ThemedButton {
                variant: "ghost"
                glyph: Theme.icons.refresh
                text: qsTr("New key")
                tooltip: qsTr("Replace the key. Every assistant set up with the old one stops working until you copy the setup again.")
                onClicked: {
                    EditorState.mcp.rotateToken()
                    Toasts.success(qsTr("New key made — copy the setup again"))
                }
            }

            ThemedLabel {
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("Copy the setup for the assistant you use. You only need one.")
            }

            ThemedButton {
                width: parent.width
                variant: "secondary"
                glyph: Theme.icons.copy
                text: qsTr("Copy for Cursor")
                tooltip: qsTr("Copy a setup snippet to paste into Cursor")
                onClicked: {
                    EditorState.mcp.copyCursorSnippet()
                    Toasts.success(qsTr("Copied for Cursor"))
                }
            }

            ThemedButton {
                width: parent.width
                variant: "secondary"
                glyph: Theme.icons.copy
                text: qsTr("Copy for Claude")
                tooltip: qsTr("Copy a command to paste into Claude Code")
                onClicked: {
                    EditorState.mcp.copyClaudeCommand()
                    Toasts.success(qsTr("Copied for Claude"))
                }
            }

            ThemedLabel {
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("Paste that into the assistant. To help it use this editor, copy the how-to next and paste it into the chat.")
            }

            ThemedButton {
                width: parent.width
                variant: "ghost"
                glyph: Theme.icons.copy
                text: qsTr("Copy a how-to for the agent")
                tooltip: qsTr("A short list of what the agent can do here — paste it into the chat")
                onClicked: {
                    EditorState.mcp.copyAgentGuide()
                    Toasts.success(qsTr("Copied how-to"))
                }
            }


            ThemedLabel {
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("For a different assistant, copy a one-time setup: it opens Flip Studio by itself.")
            }

            ThemedButton {
                width: parent.width
                variant: "ghost"
                glyph: Theme.icons.copy
                text: qsTr("Copy one-time setup")
                tooltip: qsTr("Add this once to the assistant’s config. Access still has to be turned on here.")
                onClicked: {
                    EditorState.mcp.copyStdioSnippet()
                    Toasts.success(qsTr("Copied one-time setup"))
                }
            }

            ThemedButton {
                visible: root.claude.connected && !root.claude.busy
                variant: "ghost"
                glyph: Theme.icons.x
                text: qsTr("Disconnect from Claude")
                tooltip: qsTr("Takes the plugin out of Claude Code and turns access off")
                onClicked: root.claude.disconnectNow()
            }
        }
    }
}
