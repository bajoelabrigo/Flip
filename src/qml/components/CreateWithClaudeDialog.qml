import QtQuick
import QtQuick.Controls.Basic
import QtMultimedia
import Drift

// «What do you want to make?» (0.39): pick a look, write the idea, and the request is ready for Claude.
ThemedDialog {
    id: root

    readonly property var claude: EditorState.mcp.claude
    property string pick: "collage"
    property bool sent: false
    property bool openedClaude: false
    signal connectRequested()

    // `topic` is the guide in plugin/flip-studio that the assistant reads first.
    readonly property var looks: [
        { id: "collage", topic: "escena-collage", name: qsTr("Collage"), hint: qsTr("Photos that become a film"), example: qsTr("The story of my town, with these photos") },
        { id: "story", topic: "escena-cuento", name: qsTr("Tale"), hint: qsTr("An illustrated story"), example: qsTr("A girl who looks after a fallen star") },
        { id: "blocks", topic: "escena-bloques", name: qsTr("Blocks"), hint: qsTr("Toy characters in 3D"), example: qsTr("Coffee or tea: which side are you on?") },
        { id: "ink", topic: "escena-tinta", name: qsTr("Ink"), hint: qsTr("A drawn figure in a 3D place"), example: qsTr("Your first night as a lighthouse keeper") },
        { id: "pixel", topic: "escena-pixel", name: qsTr("Pixel"), hint: qsTr("How something works"), example: qsTr("How does a key open a lock?") },
        { id: "board", topic: "escena-documental", name: qsTr("Documentary"), hint: qsTr("Maps, photos and thread"), example: qsTr("Who reached Machu Picchu first?") },
        { id: "mannequin", topic: "escena-maniqui", name: qsTr("Mannequins"), hint: qsTr("Rebuild what happened"), example: qsTr("The day the Mona Lisa was stolen") },
        { id: "object", topic: "escena-objeto", name: qsTr("Object"), hint: qsTr("The secret of a thing"), example: qsTr("Why does a pen cap have a hole?") },
        { id: "paper", topic: "escena-papel", name: qsTr("Paper"), hint: qsTr("Lit paper in layers"), example: qsTr("Jonah inside the great fish") },
        { id: "shadow", topic: "escena-sombras", name: qsTr("Shadows"), hint: qsTr("Puppets behind a cloth"), example: qsTr("The father who ran to meet his son") },
        { id: "map", topic: "escena-mapa", name: qsTr("Living map"), hint: qsTr("A journey over the map"), example: qsTr("Paul's voyage to Rome") },
        { id: "cutaway", topic: "escena-corte", name: qsTr("Cutaway"), hint: qsTr("A machine seen from inside"), example: qsTr("How does a canal lock lift a boat?") },
        { id: "noir", topic: "escena-cine-oscuro", name: qsTr("Dark cinema"), hint: qsTr("Silhouettes, mist and light"), example: qsTr("The shepherd who found the Dead Sea Scrolls") },
        { id: "dossier", topic: "escena-expediente", name: qsTr("Printed file"), hint: qsTr("Cut-outs and huge numbers"), example: qsTr("The warship that sank on its first voyage") },
        { id: "crumple", topic: "escena-papel-arrugado", name: qsTr("Crumpled paper"), hint: qsTr("Torn paper and relief maps"), example: qsTr("Why the Dead Sea is sinking") },
        { id: "motion", topic: "escena-motion", name: qsTr("Motion graphics"), hint: qsTr("Shapes that move to the beat"), example: qsTr("A minute of video is 1800 photos") },
        { id: "film", topic: "escena-pelicula", name: qsTr("Little film"), hint: qsTr("One take, one lamp, one story"), example: qsTr("Two robots and a single light") },
        { id: "real", topic: "escena-real", name: qsTr("Real light"), hint: qsTr("Wood, glass and things that fall"), example: qsTr("A marble that switches on my sign") },
        { id: "host", topic: "escena-personaje", name: qsTr("Talking character"), hint: qsTr("A person who tells it"), example: qsTr("Remove silences, explained in 15 seconds") }
    ]
    readonly property var tasks: [
        { id: "reel", topic: "reel-flip", name: qsTr("Faceless reel"), glyph: Theme.icons.smartphone, example: qsTr("Three tricks to save time cooking") },
        { id: "captions", topic: "subtitulos", name: qsTr("Captions"), glyph: Theme.icons.captions, example: qsTr("Big and yellow, one word at a time") },
        { id: "background", topic: "quitar-fondo", name: qsTr("Remove the background"), glyph: Theme.icons.scissors, example: qsTr("The person in the first clip") },
        { id: "before", topic: "antes-despues", name: qsTr("Before and after"), glyph: Theme.icons.blend, example: qsTr("The colour filter on this clip") },
        { id: "hook", topic: "gancho", name: qsTr("Hook"), glyph: Theme.icons.sparkles, example: qsTr("A reel about sleeping better") }
    ]
    readonly property var chosen: looks.concat(tasks).find(o => o.id === pick) || looks[0]
    readonly property bool drawn: looks.some(o => o.id === pick)
    readonly property bool wholeVideo: drawn || pick === "reel"

    title: qsTr("What do you want to make?")
    preferredWidth: 760
    acceptOnReturn: false
    showFooter: false

    function openDialog() {
        sent = false
        claude.look()
        claude.lookForMusic()
        open()
    }

    function request() {
        const lines = [qsTr("With Flip Studio, make this: %1 — %2").arg(chosen.name).arg(idea.text.trim().length > 0 ? idea.text.trim() : chosen.example) + "."]
        // The names in brackets are for the assistant.
        lines.push(qsTr("First read the Flip Studio guide “%1”.").arg(chosen.topic) + " (how_to)")
        if (wholeVideo) {
            lines.push(vertical.selected ? qsTr("Vertical, 1080×1920.") : qsTr("Horizontal, 1920×1080."))
            if (voice.checked)
                lines.push(qsTr("With a voice-over from Flip Studio's own voice.") + " (local_tts_generate)")
            if (music.visible && music.checked)
                lines.push(qsTr("With a new song made on this computer.") + " (music_generate)")
            lines.push(qsTr("Show me the script first and wait for my OK."))
        }
        return lines.join("\n")
    }

    function send(open) {
        const text = request()
        openedClaude = open && claude.send(text)
        if (!open)
            EditorState.mcp.copyText(text)
        sent = true
    }

    contentItem: Flickable {
        id: flick
        implicitHeight: Math.min(body.height, root.availableContentHeight)
        contentWidth: width
        contentHeight: body.height
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        interactive: contentHeight > height
        ScrollBar.vertical: AppScrollBar { policy: flick.contentHeight > flick.height ? ScrollBar.AlwaysOn : ScrollBar.AsNeeded }

        Column {
            id: body
            width: flick.width - (flick.contentHeight > flick.height ? Theme.spacing2xl : 0)
            spacing: Theme.spacing2xl

            Grid {
                id: grid
                width: parent.width
                columns: width > 560 ? 4 : 2
                spacing: Theme.spacingLg

                Repeater {
                    model: root.looks
                    delegate: AbstractButton {
                        id: card
                        required property var modelData
                        readonly property bool current: root.pick === modelData.id
                        width: (grid.width - grid.spacing * (grid.columns - 1)) / grid.columns
                        height: 142
                        hoverEnabled: true
                        focusPolicy: Qt.StrongFocus
                        Accessible.name: modelData.name + ". " + modelData.hint
                        onClicked: { root.pick = modelData.id; root.sent = false }

                        background: Rectangle {
                            radius: Theme.radiusMd
                            color: Theme.panelAccent
                            border.width: card.current || card.activeFocus ? 2 : Theme.borderWidth
                            border.color: card.current ? Theme.primary : card.hovered || card.activeFocus ? Theme.mutedForeground : Theme.panelBorder
                        }
                        contentItem: Item {
                            Image {
                                id: picture
                                anchors { left: parent.left; right: parent.right; top: parent.top; margins: 3 }
                                height: 94
                                source: "qrc:/qt/qml/Drift/resources/claude/" + card.modelData.id + ".jpg"
                                fillMode: Image.PreserveAspectCrop
                                verticalAlignment: Image.AlignTop
                                asynchronous: true
                            }
                            // The sample moves while the pointer rests on the card, or when the card has the focus.
                            Loader {
                                anchors.fill: picture
                                active: root.opened && (card.hovered || card.visualFocus)
                                sourceComponent: Item {
                                    VideoOutput {
                                        id: screen
                                        anchors.fill: parent
                                        fillMode: VideoOutput.PreserveAspectCrop
                                        visible: sample.position > 0
                                    }
                                    MediaPlayer {
                                        id: sample
                                        source: "qrc:/qt/qml/Drift/resources/claude/" + card.modelData.id + ".mp4"
                                        videoOutput: screen
                                        loops: MediaPlayer.Infinite
                                        Component.onCompleted: play()
                                    }
                                }
                            }
                            Column {
                                anchors { left: parent.left; right: parent.right; top: picture.bottom; leftMargin: Theme.spacingLg; rightMargin: Theme.spacingSm; topMargin: Theme.spacingSm }
                                ThemedLabel { width: parent.width; size: "sm"; tone: "default"; font.weight: Font.Medium; wrapMode: Text.NoWrap; elide: Text.ElideRight; text: card.modelData.name }
                                ThemedLabel { width: parent.width; wrapMode: Text.NoWrap; elide: Text.ElideRight; text: card.modelData.hint }
                            }
                        }
                    }
                }
            }

            Flow {
                width: parent.width
                spacing: Theme.spacingLg
                Repeater {
                    model: root.tasks
                    delegate: ThemedButton {
                        required property var modelData
                        variant: root.pick === modelData.id ? "primary" : "secondary"
                        glyph: modelData.glyph
                        text: modelData.name
                        onClicked: { root.pick = modelData.id; root.sent = false }
                    }
                }
            }

            Column {
                width: parent.width
                spacing: Theme.spacingMd
                ThemedLabel { size: "sm"; tone: "default"; text: qsTr("Your idea") }
                ThemedTextArea {
                    id: idea
                    width: parent.width
                    height: Math.max(64, implicitHeight)
                    placeholderText: qsTr("For example: %1").arg(root.chosen.example)
                    placeholderTextColor: Theme.mutedForeground
                    onTextChanged: root.sent = false
                    Accessible.name: qsTr("Your idea")
                }
            }

            Flow {
                width: parent.width
                spacing: Theme.spacing2xl
                visible: root.wholeVideo

                Row {
                    spacing: Theme.spacingSm
                    ThemedChip { id: vertical; text: qsTr("Vertical"); selected: true; onClicked: { selected = true; root.sent = false } }
                    ThemedChip { text: qsTr("Horizontal"); selected: !vertical.selected; onClicked: { vertical.selected = false; root.sent = false } }
                }
                ThemedCheckBox { id: voice; text: qsTr("With voice-over"); checked: true; onToggled: root.sent = false }
                ThemedCheckBox {
                    id: music
                    visible: root.claude.musicReady
                    text: qsTr("With my own music")
                    tooltip: qsTr("A new song made on this computer by your ComfyUI, with the ACE Music model")
                    onToggled: root.sent = false
                }
            }

            Rectangle { width: parent.width; height: Theme.borderWidth; color: Theme.panelBorder }

            Column {
                width: parent.width
                spacing: Theme.spacingLg

                Flow {
                    width: parent.width
                    spacing: Theme.spacingLg
                    layoutDirection: Qt.RightToLeft

                    ThemedButton {
                        visible: root.claude.connected && root.claude.canOpen()
                        variant: "primary"
                        glyph: Theme.icons.sparkles
                        text: qsTr("Open in Claude")
                        tooltip: qsTr("Opens Claude Code with your request written: press Enter there")
                        onClicked: root.send(true)
                    }
                    ThemedButton {
                        visible: !root.claude.connected
                        variant: "primary"
                        glyph: Theme.icons.bot
                        text: qsTr("Connect with Claude")
                        onClicked: { root.close(); root.connectRequested() }
                    }
                    ThemedButton {
                        variant: "secondary"
                        glyph: Theme.icons.copy
                        text: qsTr("Copy the request")
                        onClicked: root.send(false)
                    }
                }
                ThemedLabel {
                    width: parent.width
                    size: "sm"
                    text: !root.sent ? (root.claude.connected ? qsTr("Claude does it here, in this window, and you watch.")
                                                              : qsTr("The first time, connect Flip Studio with Claude: it is one button."))
                          : root.openedClaude ? qsTr("Claude Code opened with your request: press Enter there. If you do not see it, paste it: it is copied too.")
                                              : qsTr("Copied. Paste it in Claude and press Enter.")
                    color: root.sent ? Theme.constructive : Theme.mutedForeground
                }
            }
        }
    }
}
