import QtQuick
import QtQuick.Controls.Basic
import Drift

// Numeric inspector field: arrow up/down nudges the value; commits on focus loss
// or Enter. Avoid binding `text` to the model — set `value` from refresh logic
// while the field is not focused.
//
// Out-of-range and unparseable input used to be corrected silently, so a user's
// typing simply vanished with no explanation. Both cases now flash the field and
// say what happened, so the limit is learnable.
ThemedTextField {
    id: root

    property real value: 0
    property real from: -1e9
    property real to: 1e9
    property real step: 1
    property int decimals: 0
    // Appended to the range hint, e.g. "px", "s", "%".
    property string unit: ""

    signal edited(real value)

    // After Effects' scrubby numbers (0.29, Jorge: «a todo ponle manejadores»): over the field the pointer is ↔ and
    // dragging sideways changes the value live (Shift ×10, Ctrl ×0.1); a click without a drag types. A drag is one
    // undo step: its own edit session unless a dialog already holds one.
    property bool scrubbable: true
    property real scrubStep: decimals > 0 ? Math.max(step * 0.1, Math.pow(10, -decimals)) : step
    property bool _scrubSession: false

    ScrubArea {
        anchors.fill: parent
        visible: root.scrubbable && root.enabled && !root.readOnly && !root.activeFocus
        value: root.value
        stepPerPixel: root.scrubStep
        from: root.from
        to: root.to
        onStarted: {
            root._scrubSession = typeof EditorState !== "undefined" && !EditorState.editSessionOpen()
            if (root._scrubSession)
                EditorState.beginEditSession(qsTr("Change value"))
        }
        onScrubbed: v => root.applyValue(root.decimals > 0 ? Number(v.toFixed(root.decimals)) : Math.round(v))
        onFinished: {
            if (root._scrubSession)
                EditorState.endEditSession(true)
            root._scrubSession = false
        }
        onClickedWithoutDrag: {
            root._lastPress = Date.now()
            root.forceActiveFocus()
            root.selectAll()
        }
    }

    // A double click marks the whole number (0.34): the text field's own marks one word, and in «0.0» that is only the
    // decimal, so typing 4 gave 0.4.
    property real _lastPress: 0
    property bool _secondPress: false
    onPressed: {
        const now = Date.now()
        _secondPress = now - _lastPress < Application.styleHints.mouseDoubleClickInterval
        _lastPress = now
    }
    onReleased: {
        if (_secondPress)
            selectAll()
        _secondPress = false
    }

    inputMethodHints: Qt.ImhFormattedNumbersOnly

    readonly property bool _bounded: from > -1e9 || to < 1e9
    readonly property string rangeHint: _bounded
        ? qsTr("Allowed range: %1 – %2%3").arg(format(from)).arg(format(to))
                                          .arg(unit.length > 0 ? " " + unit : "")
        : ""

    function clamp(v) {
        return Math.min(to, Math.max(from, v))
    }

    function format(v) {
        if (decimals > 0)
            return Number(v).toFixed(decimals)
        return String(Math.round(v))
    }

    function applyValue(v) {
        const clamped = clamp(v)
        // Surface the correction rather than performing it silently.
        if (Math.abs(clamped - v) > 1e-9) {
            _flash(rangeHint.length > 0 ? rangeHint
                                        : qsTr("Value clamped to %1").arg(format(clamped)))
            Haptics.boundary()
        }
        const changed = decimals === 0
                ? (Math.round(clamped) !== Math.round(value))
                : (Math.abs(clamped - value) > 1e-9)
        value = clamped
        text = format(clamped)
        if (changed)
            edited(clamped)
    }

    function parseAndCommit() {
        // Sums too (0.30, as After Effects): "+50" adds to the value, "*2" doubles it, "100+20" is 120.
        const v = ValueMath.evaluate(text, value)
        if (isNaN(v)) {
            _flash(qsTr("Enter a number"))
            Haptics.error()
            text = format(value)
            return
        }
        applyValue(v)
    }

    // --- Correction feedback ---------------------------------------------------
    property string _flashMessage: ""

    function _flash(message) {
        _flashMessage = message
        flashTimer.restart()
    }

    Timer {
        id: flashTimer
        interval: 2200
        onTriggered: root._flashMessage = ""
    }

    // Reuses the inherited error chrome for a moment, then clears itself.
    errorText: _flashMessage

    // Static range hint on hover/focus, so the bound is discoverable *before*
    // the user hits it.
    ThemedToolTip {
        text: root.rangeHint
        visible: root.rangeHint.length > 0 && root._flashMessage.length === 0
                 && (root.hovered || root.activeFocus)
    }

    Keys.onUpPressed: function(event) {
        applyValue(value + step)
        event.accepted = true
    }

    Keys.onDownPressed: function(event) {
        applyValue(value - step)
        event.accepted = true
    }

    Keys.onPressed: function(event) {
        if (event.modifiers & Qt.ShiftModifier) {
            if (event.key === Qt.Key_Up) {
                applyValue(value + step * 10)
                event.accepted = true
            } else if (event.key === Qt.Key_Down) {
                applyValue(value - step * 10)
                event.accepted = true
            }
        }
    }

    // Typed into since it got the focus or since its last commit. A value that changes under a field that only has the
    // focus (Tab passed through it, then another clip was picked) is shown, not sent back: leaving the field sent the
    // old clip's number to the new one (0.32.7: a lower third's name went to 800 px with the title's size).
    property bool _typed: false
    onTextEdited: _typed = true

    onActiveFocusChanged: {
        if (!activeFocus) {
            if (_typed)
                parseAndCommit()
            else
                text = format(value)
        }
        _typed = false
    }
    onEditingFinished: {
        if (_typed)
            parseAndCommit()
        _typed = false
    }

    onValueChanged: if (!activeFocus || !_typed)
        text = format(value)

    Component.onCompleted: text = format(value)
}
