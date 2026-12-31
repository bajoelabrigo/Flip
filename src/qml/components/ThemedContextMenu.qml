import QtQuick
import QtQuick.Controls.Basic
import Drift

// Themed right-click menu.
//
// The app previously had no context menus at all: right-clicking a clip, track,
// or ruler did nothing, so several actions were reachable only by unlabelled
// keyboard shortcut or not at all. Bookmarks now have a context menu too.
//
// Use with ThemedMenuItem for entries.
Menu {
    id: root

    property real minimumWidth: 200

    // As wide as the longest entry (translations run longer than the English labels), so no
    // label loses its end; minimumWidth is the floor, and a submenu arrow gets room of its own.
    implicitWidth: {
        let widest = 0
        for (let i = 0; i < count; ++i) {
            const item = itemAt(i)
            if (item && item.visible && item.contentItem)
                widest = Math.max(widest, item.contentItem.implicitWidth
                                  + (item.subMenu ? Theme.iconSizeMd + Theme.spacingLg : 0))
        }
        return Math.min(440, Math.max(minimumWidth, widest + Theme.spacingLg + leftPadding + rightPadding))
    }
    padding: Theme.spacingSm
    // Escape closes; clicking outside dismisses.
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    background: Rectangle {
        radius: Theme.radiusSm
        color: Theme.menuBackground
        border.width: Theme.borderWidth
        border.color: Theme.panelBorder
    }

    onAboutToShow: { Haptics.press(); noteOpen(true) }
    onClosed: noteOpen(false)

    // Escape is an application-wide shortcut: the window has to know this menu is the one to close.
    function noteOpen(open) {
        const w = Overlay.overlay ? Overlay.overlay.Window.window : null
        if (w && w.notePopupOpen)
            w.notePopupOpen(root, open)
    }

    // Opacity alone made the menu appear out of nothing; pairing it with a scale
    // gives it presence, matching ThemedDialog. Enter is deliberate, exit snaps.
    // A QML Popup has no transformOrigin, so this scales from the menu's own
    // centre rather than from the click point — close enough at this size.
    enter: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 0.0
                to: 1.0
                duration: Theme.durationBase
                easing.type: Theme.easing
            }
            NumberAnimation {
                property: "scale"
                from: 0.96
                to: 1.0
                duration: Theme.durationBase
                easing.type: Theme.easing
            }
        }
    }

    exit: Transition {
        ParallelAnimation {
            NumberAnimation {
                property: "opacity"
                from: 1.0
                to: 0.0
                duration: Theme.durationFast
                easing.type: Theme.easing
            }
            NumberAnimation {
                property: "scale"
                from: 1.0
                to: 0.96
                duration: Theme.durationFast
                easing.type: Theme.easing
            }
        }
    }

    // Styles Action-based entries. Inline MenuItem children bypass this
    // delegate, so declare those as ThemedMenuItem (same styling) instead.
    delegate: ThemedMenuItem {}
}
