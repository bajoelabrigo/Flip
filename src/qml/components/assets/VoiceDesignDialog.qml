import QtQuick
import QtQuick.Controls.Basic
import Drift
import ".."

// A voice nobody recorded (0.43): the person writes how it should sound, hears three and keeps one, which
// from then on is one of their voices.
ThemedDialog {
    id: root

    property string lang: "es"
    property int chosen: -1
    // What the panel's player is playing, to turn that ▷ into ‖.
    property string playingUrl: ""
    signal playRequested(url source)
    signal stopRequested()
    // The voice was saved; `language` is the one it was made to speak.
    signal voiceKept(string language)

    readonly property bool working: EditorState.voices.designing
    readonly property var proposals: EditorState.voices.proposals
    readonly property var languages: {
        // The languages VoiceDesign speaks, by the name the panel gives them.
        const known = ["es", "en", "pt", "fr", "de", "it", "ru", "ja", "ko", "zh"]
        return EditorState.tts.languageOptions().filter(o => known.indexOf(o.code) >= 0)
    }
    // An idea fills everything; what it says can then be changed.
    readonly property var ideas: [
        { "label": qsTr("Storyteller"), "who": "man", "age": "elderly", "text": qsTr("Deep and warm voice, speaks slowly, like a grandfather telling a story") },
        { "label": qsTr("Friend"), "who": "woman", "age": "young", "text": qsTr("Cheerful and close, natural pace, like talking to a friend") },
        { "label": qsTr("Documentary"), "who": "man", "age": "adult", "text": qsTr("Calm, clear and serious narrator, deliberate pace") },
        { "label": qsTr("Radio"), "who": "man", "age": "adult", "text": qsTr("Powerful radio host, a lot of energy, speaks fast") },
        { "label": qsTr("Bedtime"), "who": "woman", "age": "adult", "text": qsTr("Soft, sweet and slow voice, for bedtime stories") },
        { "label": qsTr("Child"), "who": "girl", "age": "", "text": qsTr("Playful and curious, tells what happened at school") }
    ]
    readonly property var people: [
        { "id": "woman", "label": qsTr("Woman") }, { "id": "man", "label": qsTr("Man") },
        { "id": "girl", "label": qsTr("Girl") }, { "id": "boy", "label": qsTr("Boy") }
    ]
    readonly property var ages: [
        { "id": "young", "label": qsTr("Young") }, { "id": "adult", "label": qsTr("Adult") }, { "id": "elderly", "label": qsTr("Elderly") }
    ]
    property string who: ""
    property string age: ""
    property string country: ""
    readonly property var countries: EditorState.voices.designCountries(languageBox.currentValue || "")
    // The sentence of the language, until the person writes their own.
    property bool ownSample: false
    readonly property bool sampleReady: sampleField.text.trim().length === 0 || sampleField.text.trim().length >= 40
                                        || ["ja", "ko", "zh"].indexOf(languageBox.currentValue) >= 0

    title: qsTr("Create a voice")
    preferredWidth: Theme.dialogWidthMd
    acceptText: qsTr("Save voice")
    showAccept: !working && chosen >= 0 && chosen < proposals.length && nameField.text.trim().length > 0

    function openFor(code) {
        if (!root.working) {
            const at = languageBox.indexOfValue(code)
            languageBox.currentIndex = Math.max(0, at)
            root.fillSample()
        }
        open()
        Qt.callLater(() => descriptionField.forceActiveFocus())
    }

    function fillSample() {
        if (!root.ownSample)
            sampleField.text = EditorState.voices.designSample(languageBox.currentValue)
    }

    function make() {
        root.stopRequested()
        root.chosen = -1
        EditorState.voices.design(descriptionField.text, languageBox.currentValue, root.who, root.age, sampleField.text, root.country)
    }

    onAccepted: {
        root.stopRequested()
        if (EditorState.voices.keepProposal(root.chosen, nameField.text)) {
            root.chosen = -1
            nameField.text = ""
            root.voiceKept(languageBox.currentValue)
        }
    }
    onClosed: root.stopRequested()

    // In a small window the three voices do not fit under the form: it scrolls, and what was just added
    // (a voice, the field for its name) comes into view.
    contentItem: Flickable {
        id: scroller
        implicitHeight: Math.min(body.implicitHeight, root.availableContentHeight)
        contentHeight: body.implicitHeight
        clip: true
        boundsBehavior: Flickable.StopAtBounds
        ScrollBar.vertical: AppScrollBar { }

        function showEnd() {
            scroller.contentY = Math.max(0, scroller.contentHeight - scroller.height)
        }
        onContentHeightChanged: {
            if (root.working || root.chosen >= 0)
                Qt.callLater(scroller.showEnd)
        }

        Column {
            id: body
            spacing: Theme.spacingLg
            width: parent.width

            // 1. The voice, in the person's own words.
            Column {
                width: parent.width
                spacing: Theme.spacingXs
                ThemedLabel { text: qsTr("Describe the voice") }
                ThemedTextArea {
                    id: descriptionField
                    width: parent.width
                    height: 64
                    enabled: !root.working
                    placeholderText: qsTr("Tone, pace and mood: deep and warm, speaks slowly…")
                }
                ChipScroller {
                    width: parent.width
                    Repeater {
                        model: root.ideas
                        delegate: ThemedChip {
                            required property var modelData
                            text: modelData.label
                            variant: "outline"
                            enabled: !root.working
                            selected: descriptionField.text === modelData.text
                            onClicked: {
                                descriptionField.text = modelData.text
                                root.who = modelData.who
                                root.age = modelData.age
                            }
                        }
                    }
                }
            }

            // 2. Who speaks: a second press takes it off.
            Column {
                width: parent.width
                spacing: Theme.spacingXs
                Item {
                    width: parent.width
                    height: languageBox.height
                    ThemedLabel {
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Who speaks")
                    }
                    ThemedComboBox {
                        id: languageBox
                        anchors.right: parent.right
                        width: parent.width / 2
                        enabled: !root.working
                        model: root.languages
                        textRole: "label"
                        valueRole: "code"
                        onActivated: {
                            root.country = ""
                            root.fillSample()
                        }
                    }
                }
                Flow {
                    width: parent.width
                    spacing: Theme.spacingXs
                    Repeater {
                        model: root.people
                        delegate: ThemedChip {
                            required property var modelData
                            text: modelData.label
                            variant: "outline"
                            enabled: !root.working
                            selected: root.who === modelData.id
                            onClicked: root.who = selected ? "" : modelData.id
                        }
                    }
                }
                Flow {
                    visible: root.who !== "girl" && root.who !== "boy"
                    width: parent.width
                    spacing: Theme.spacingXs
                    Repeater {
                        model: root.ages
                        delegate: ThemedChip {
                            required property var modelData
                            text: modelData.label
                            variant: "outline"
                            enabled: !root.working
                            selected: root.age === modelData.id
                            onClicked: root.age = selected ? "" : modelData.id
                        }
                    }
                }
                // Whose accent: one is always on, the first until another is pressed.
                ThemedLabel {
                    visible: root.countries.length > 1
                    text: qsTr("Accent")
                }
                Flow {
                    visible: root.countries.length > 1
                    width: parent.width
                    spacing: Theme.spacingXs
                    Repeater {
                        model: root.countries
                        delegate: ThemedChip {
                            required property var modelData
                            required property int index
                            text: modelData.label
                            variant: "outline"
                            enabled: !root.working
                            selected: root.country === modelData.code || (root.country.length === 0 && index === 0)
                            onClicked: root.country = modelData.code
                        }
                    }
                }
            }

            // 3. What the three will say.
            Column {
                width: parent.width
                spacing: Theme.spacingXs
                ThemedLabel { text: qsTr("Test text") }
                ThemedTextArea {
                    id: sampleField
                    width: parent.width
                    height: 64
                    enabled: !root.working
                    onTextChanged: root.ownSample = text.trim().length > 0
                                                    && text !== EditorState.voices.designSample(languageBox.currentValue)
                }
                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: root.sampleReady ? qsTr("Best with words that suit the voice.") : qsTr("Write at least 40 letters.")
                    color: root.sampleReady ? Theme.mutedForeground : Theme.destructive
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                }
            }

            // 4. Three people to choose from.
            ThemedButton {
                width: parent.width
                visible: !root.working
                text: root.proposals.length > 0 ? qsTr("Three others") : qsTr("Create three voices")
                variant: root.proposals.length > 0 ? "secondary" : "primary"
                glyph: Theme.icons.sparkles
                enabled: (descriptionField.text.trim().length > 0 || root.who.length > 0) && root.sampleReady
                         && !EditorState.tts.running && !EditorState.voices.encoding
                onClicked: root.make()
            }
            ThemedButton {
                width: parent.width
                visible: root.working
                text: qsTr("Stop")
                variant: "destructive"
                glyph: Theme.icons.x
                onClicked: EditorState.voices.cancelDesign()
            }

            Column {
                visible: root.working
                width: parent.width
                spacing: Theme.spacingXs
                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: EditorState.voices.designStatus
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                }
                ThemedProgressBar {
                    width: parent.width
                    value: EditorState.voices.designProgress
                }
                Text {
                    width: parent.width
                    wrapMode: Text.WordWrap
                    text: qsTr("One to two minutes each. You can hear them as they are ready, or close this and come back.")
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                }
            }

            Repeater {
                model: root.proposals
                delegate: Rectangle {
                    id: proposal
                    required property var modelData
                    required property int index
                    readonly property bool picked: root.chosen === index
                    readonly property bool playing: root.playingUrl.length > 0 && root.playingUrl === modelData.url.toString()
                    width: parent ? parent.width : 0
                    height: 40
                    radius: Theme.radiusMd
                    color: picked ? Qt.rgba(Theme.primary.r, Theme.primary.g, Theme.primary.b, 0.15) : "transparent"
                    border.width: 1
                    border.color: picked ? Theme.primary : Theme.border

                    MouseArea {
                        anchors.fill: parent
                        cursorShape: Qt.PointingHandCursor
                        onClicked: {
                            root.chosen = proposal.index
                            root.playRequested(proposal.modelData.url)
                        }
                    }
                    IconButton {
                        id: playButton
                        anchors.left: parent.left
                        anchors.leftMargin: Theme.spacingSm
                        anchors.verticalCenter: parent.verticalCenter
                        glyph: proposal.playing ? Theme.icons.pause : Theme.icons.play
                        variant: "ghost"
                        tooltip: qsTr("Hear this voice")
                        onClicked: {
                            root.chosen = proposal.index
                            root.playRequested(proposal.modelData.url)
                        }
                    }
                    Text {
                        anchors.left: playButton.right
                        anchors.leftMargin: Theme.spacingSm
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Voice %1").arg(proposal.index + 1)
                        color: Theme.panelForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeSm
                    }
                    Text {
                        anchors.right: parent.right
                        anchors.rightMargin: Theme.spacingLg
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("%1 s").arg(Number(proposal.modelData.seconds).toFixed(1))
                        color: Theme.mutedForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeXs
                    }
                }
            }

            ThemedTextField {
                id: nameField
                visible: root.chosen >= 0 && !root.working
                width: parent.width
                placeholderText: qsTr("Name for this voice")
            }
        }
    }
}
