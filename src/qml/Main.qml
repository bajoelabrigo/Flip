import Qt.labs.platform as Platform
import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Window
import Drift
import "components"

ApplicationWindow {
    id: window

    // Qt creates some chrome itself — most visibly the Undo/Cut/Copy/Paste menu on every
    // TextField and TextArea (Basic/TextField.qml declares ContextMenu.menu). Drift styles
    // none of that, so it fell through to the palette the platform theme supplies and picked
    // up the desktop's colour scheme: on a KDE session with a custom scheme the editing menu
    // rendered in that scheme's colours next to Drift's own. Palette propagates down the item
    // hierarchy, popups included, so setting the roles the Basic style reads brings Qt's own
    // chrome under Theme — and binding them keeps it following the light/dark toggle.
    palette.window: Theme.panelBackground
    palette.windowText: Theme.panelForeground
    palette.base: Theme.panelAccent
    palette.text: Theme.panelForeground
    palette.button: Theme.panelAccent
    palette.buttonText: Theme.panelForeground
    palette.placeholderText: Theme.mutedForeground
    // Menu border and item states: dark draws the frame, light the hovered row,
    // midlight the pressed one.
    palette.dark: Theme.panelBorder
    palette.mid: Theme.panelMuted
    palette.midlight: Theme.panelAccent
    palette.light: Theme.popoverHover
    // Drawn at 12% and 50% alpha for the menu's drop shadow; appBackground would
    // make that a white glow in light mode.
    palette.shadow: "#000000"
    palette.highlight: Theme.primary
    palette.highlightedText: Theme.primaryForeground
    palette.toolTipBase: Theme.panelBackground
    palette.toolTipText: Theme.panelForeground

    width: 1280
    height: 800
    // Below this the split minimums cannot all be satisfied and panels overlap.
    // Left at the expanded-layout floor on purpose. Lowering it is a prerequisite for the
    // single-pane collapse below 600dp, which is not built yet — until it is, a narrower window
    // would only let the desktop arrangement be squashed into a size it cannot lay out in.
    minimumWidth: Theme.windowMinimumWidth
    minimumHeight: Theme.windowMinimumHeight

    // Shown from Component.onCompleted, once the stored geometry is in place:
    // assigning it to a window that is already up makes it jump across the screen,
    // and a session left maximized would flash at its windowed size first.
    // Use visibility only — setting both this and `visible` makes Qt warn
    // "Conflicting properties 'visible' and 'visibility'" (Maximized + hidden).
    visibility: Window.Hidden
    title: "Flip Studio"
    color: Theme.appBackground

    LayoutMirroring.enabled: Qt.application.layoutDirection === Qt.RightToLeft
    LayoutMirroring.childrenInherit: true

    // This shell is reachable on Android (DeX, tablets with a mouse). Android defaults to touch
    // metrics, which would also switch off mouse drag and tap on the asset tiles. A Binding
    // rather than onCompleted, so it is in place before any child reads Theme.touchUi.
    Binding {
        target: Theme
        property: "inputModeOverride"
        value: PointerDevices.mousePresent ? "pointer" : "touch"
        when: Qt.platform.os === "android"
    }

    AndroidLifecycle {
        enabled: Qt.platform.os === "android"
        denoiseWindow: denoiseWindowLoader.item
    }

    // Set true after the unsaved prompt resolves so onClosing can finish quit.
    property bool forceClose: false

    // How many Overlay-hosted dialogs/tool windows are open. Touch only: PointerHandlers on
    // the editor hit-test their parent bounds, not z-order, so a finger on empty dialog chrome
    // would still reach the timeline; this count drives a guard over the page.
    property int overlayModalCount: 0

    function pushOverlayModal() {
        overlayModalCount++
    }

    function popOverlayModal() {
        overlayModalCount = Math.max(0, overlayModalCount - 1)
    }
    property bool manualUpdateCheck: false

    // On macOS, instantiate a native MenuBar via Qt.labs.platform.
    // On other platforms (Windows, Linux, Android), no menu bar is created so the
    // custom in-window header (EditorHeader) and window chrome are completely untouched.
    Loader {
        active: Theme.isMacOS
        sourceComponent: Component {
        Platform.MenuBar {
            window: window

            Platform.Menu {
                title: qsTr("&File")

                Platform.MenuItem {
                    text: qsTr("&New Project")
                    shortcut: StandardKey.New
                    onTriggered: window.requestNewProject()
                }
                Platform.MenuItem {
                    text: qsTr("&Open Project…")
                    shortcut: StandardKey.Open
                    onTriggered: window.requestOpenProjectDialog()
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("&Save Project")
                    shortcut: StandardKey.Save
                    enabled: !window.showStartScreen
                    onTriggered: editorHeader.saveProject()
                }
                Platform.MenuItem {
                    text: qsTr("Save Project &As…")
                    shortcut: StandardKey.SaveAs
                    enabled: !window.showStartScreen
                    onTriggered: editorHeader.saveProjectAs()
                }
                Platform.MenuItem {
                    text: qsTr("Save Project &JSON…")
                    enabled: !window.showStartScreen
                    onTriggered: editorHeader.saveProjectJson()
                }
                Platform.MenuItem {
                    text: qsTr("Open Project JSON…")
                    onTriggered: editorHeader.openProjectJson()
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("&Export Video…")
                    enabled: !window.showStartScreen && !EditorState.exportInProgress
                    onTriggered: editorHeader.exportVideo()
                }
                Platform.MenuItem {
                    text: qsTr("&Package Project…")
                    enabled: !window.showStartScreen
                    onTriggered: editorHeader.packageProject()
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("&Close Project")
                    shortcut: StandardKey.Close
                    enabled: !window.showStartScreen
                    onTriggered: window.requestCloseProject()
                }
            }

            Platform.Menu {
                title: qsTr("&Edit")

                Platform.MenuItem {
                    text: qsTr("&Undo")
                    shortcut: StandardKey.Undo
                    enabled: !window.showStartScreen && EditorState.undoAvailable
                    onTriggered: window.dispatchAction("undo")
                }
                Platform.MenuItem {
                    text: qsTr("&Redo")
                    shortcut: StandardKey.Redo
                    enabled: !window.showStartScreen && EditorState.redoAvailable
                    onTriggered: window.dispatchAction("redo")
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Cu&t")
                    shortcut: StandardKey.Cut
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("cut")
                }
                Platform.MenuItem {
                    text: qsTr("&Copy")
                    shortcut: StandardKey.Copy
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("copy")
                }
                Platform.MenuItem {
                    text: qsTr("&Paste")
                    shortcut: StandardKey.Paste
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("paste")
                }
                Platform.MenuItem {
                    text: qsTr("&Delete")
                    shortcut: StandardKey.Delete
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("delete")
                }
                Platform.MenuItem {
                    text: qsTr("Select &All")
                    shortcut: StandardKey.SelectAll
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("selectAll")
                }
                Platform.MenuItem {
                    text: qsTr("Clear Selection")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("clearSelection")
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Split Clip")
                    shortcut: "S"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("split")
                }
                Platform.MenuItem {
                    text: qsTr("Duplicate Clip")
                    shortcut: "Ctrl+D"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("duplicate")
                }
                Platform.MenuItem {
                    text: qsTr("Copy Effects")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("copyEffects")
                }
                Platform.MenuItem {
                    text: qsTr("Paste Effects")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("pasteEffects")
                }
                Platform.MenuItem {
                    text: qsTr("Paste Attributes…")
                    shortcut: "Ctrl+Alt+V"
                    enabled: !window.showStartScreen
                    onTriggered: window.openPasteAttributes()
                }
                Platform.MenuItem {
                    text: qsTr("Find and Replace…")
                    enabled: !window.showStartScreen
                    onTriggered: window.openFindReplace()
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("About Flip Studio")
                    role: Platform.MenuItem.AboutRole
                    onTriggered: window.openAboutDialog()
                }
                Platform.MenuItem {
                    text: qsTr("Settings…")
                    shortcut: StandardKey.Preferences
                    role: Platform.MenuItem.ApplicationSpecificRole
                    onTriggered: window.openSettings()
                }
                Platform.MenuItem {
                    text: qsTr("Check for Updates…")
                    role: Platform.MenuItem.ApplicationSpecificRole
                    onTriggered: window.checkForUpdates()
                }
            }

            Platform.Menu {
                title: qsTr("&Playback")

                Platform.MenuItem {
                    text: qsTr("Play / Pause")
                    shortcut: "Space"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("playPause")
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Step Back One Frame")
                    shortcut: "Left"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("stepBack")
                }
                Platform.MenuItem {
                    text: qsTr("Step Forward One Frame")
                    shortcut: "Right"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("stepForward")
                }
                Platform.MenuItem {
                    text: qsTr("Previous Cut Point")
                    shortcut: "Up"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("previousEdit")
                }
                Platform.MenuItem {
                    text: qsTr("Next Cut Point")
                    shortcut: "Down"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("nextEdit")
                }
                Platform.MenuItem {
                    text: qsTr("Go to Start of Timeline")
                    shortcut: "Home"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("goToStart")
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Toggle Bookmark")
                    shortcut: "M"
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("toggleBookmark")
                }
                Platform.MenuItem {
                    text: qsTr("Next Bookmark")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("nextBookmark")
                }
                Platform.MenuItem {
                    text: qsTr("Previous Bookmark")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("previousBookmark")
                }
            }

            Platform.Menu {
                title: qsTr("&View")

                Platform.MenuItem {
                    text: qsTr("Zoom &In")
                    shortcut: StandardKey.ZoomIn
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("zoomIn")
                }
                Platform.MenuItem {
                    text: qsTr("Zoom &Out")
                    shortcut: StandardKey.ZoomOut
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("zoomOut")
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Toggle Fullscreen Preview")
                    enabled: !window.showStartScreen
                    onTriggered: window.togglePreviewFullscreen()
                }
                Platform.MenuItem {
                    text: qsTr("Toggle Guides")
                    enabled: !window.showStartScreen
                    onTriggered: window.dispatchAction("toggleGuides")
                }
            }

            Platform.Menu {
                id: windowMenu
                title: qsTr("&Window")

                Platform.MenuItem {
                    text: qsTr("Auto Workspace (Follow Canvas)")
                    checkable: true
                    checked: !EditorState.preferences.workspaceLayoutOverridden
                    onTriggered: EditorState.preferences.clearWorkspaceLayoutPreference()
                }
                Instantiator {
                    model: window.workspacesModel
                    delegate: Platform.MenuItem {
                        required property var modelData
                        text: modelData.label
                        checkable: true
                        checked: EditorState.preferences.workspaceLayoutOverridden && window.workspaceLayout === modelData.id
                        onTriggered: window.chooseWorkspace(modelData.id)
                    }
                    onObjectAdded: (index, object) => windowMenu.insertItem(1 + index, object)
                    onObjectRemoved: (index, object) => windowMenu.removeItem(object)
                }
                Platform.MenuItem {
                    text: window.arrangingPanels ? qsTr("Done arranging") : qsTr("Arrange panels")
                    onTriggered: window.arrangingPanels = !window.arrangingPanels
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Downloads")
                    onTriggered: downloadsWindowLoader.ensure().show()
                }
                Platform.MenuItem {
                    text: qsTr("Multicam")
                    onTriggered: window.openMulticam()
                }
            }

            Platform.Menu {
                title: qsTr("&Help")

                Platform.MenuItem {
                    text: qsTr("Keyboard Shortcuts")
                    shortcut: "F1"
                    onTriggered: {
                        if (window.previewFullscreen)
                            window.togglePreviewFullscreen()
                        assetsPanel.showTab("shortcuts")
                    }
                }
                Platform.MenuItem {
                    text: qsTr("Extras…")
                    onTriggered: window.openExtras()
                }
                Platform.MenuSeparator {}
                Platform.MenuItem {
                    text: qsTr("Debug Info…")
                    onTriggered: window.openDebugInfo()
                }
            }
        }
        }
    }


    onClosing: function (close) {
        // Before any of the branches below, so a quit that is cancelled at the
        // unsaved prompt still records where the window was.
        window.persistLayout()
        // CapCut and Filmora: the window's X in the editor goes back to the home screen; on the home
        // screen (or File › Quit) it quits. Windows and Linux only — macOS quits with Cmd+Q, which
        // arrives here too.
        if (!window.forceClose && !window.quitRequested && !window.showStartScreen
                && (Qt.platform.os === "windows" || Qt.platform.os === "linux")) {
            close.accepted = false
            if (window.previewFullscreen)
                window.togglePreviewFullscreen()
            window.requestCloseProject()
            return
        }
        // Install all still running (0.32): the project is closed as always, then the window hides
        // and the process finishes the extras from the tray, quitting on its own when they are in.
        if (Addons.bulk.active && (window.forceClose || !EditorState.projectFile.hasUnsavedChanges)) {
            close.accepted = false
            window.forceClose = false
            window.hide()
            Addons.continueInBackground()
            return
        }
        if (window.forceClose || !EditorState.projectFile.hasUnsavedChanges)
            return
        close.accepted = false
        // Leave preview fullscreen so the save prompt isn't sitting on a blank
        // full-window preview.
        if (window.previewFullscreen)
            window.togglePreviewFullscreen()
        editorHeader.confirmIfDirty(function () {
            // Don't Save leaves dirty true; clear it so aboutToQuit does not
            // write a recovery the user just declined. Harmless after Save.
            EditorState.projectFile.discardUnsavedChanges()
            window.forceClose = true
            window.close()
        })
    }

    // ── Session layout memory ───────────────────────────────────────────────────
    // Window placement and panel proportions come back from the last session
    // (LayoutStore / QSettings) instead of resetting to the defaults every launch.
    // App-wide, not per-project: the layout follows the display the user is at.

    // The rect to reopen at. Sampled only while the window is ordinary-sized, so
    // maximizing or going fullscreen never overwrites what a restore should return
    // to — which is also what "restore down" means to the window manager.
    property rect windowedGeometry: Qt.rect(0, 0, 0, 0)

    // Platforms report the new size before the new visibility when a window is
    // maximized, so sampling on the geometry change itself would record the
    // maximized rect as the windowed one. Letting it settle sidesteps the race, and
    // keeps a drag-resize from writing on every frame.
    Timer {
        id: geometrySettleTimer
        interval: 250
        onTriggered: {
            // Tested by exclusion rather than against Window.Windowed: a window shown
            // via AutomaticVisibility can report that instead of Windowed, and that is
            // an ordinary window — it is only the three modes below that are not.
            const mode = window.visibility
            if (mode !== Window.Maximized && mode !== Window.FullScreen
                    && mode !== Window.Minimized && !window.previewFullscreen)
                window.windowedGeometry = Qt.rect(window.x, window.y, window.width, window.height)
            window.persistWindowState()
        }
    }

    onXChanged: geometrySettleTimer.restart()
    onYChanged: geometrySettleTimer.restart()
    onWidthChanged: {
        // Theme is a singleton and cannot see a window, so the size class it reports has to be
        // fed from whichever root is live. Screen is the wrong source: it ignores tiling.
        Theme.windowWidth = width
        geometrySettleTimer.restart()
    }

    Binding {
        target: Theme
        property: "keyboardInset"
        value: {
            if (Qt.platform.os !== "android" && Qt.platform.os !== "ios")
                return 0
            const r = Qt.inputMethod.keyboardRectangle
            return Qt.inputMethod.visible && r.height > 0 ? Math.max(0, window.height - r.y) : 0
        }
    }
    onHeightChanged: geometrySettleTimer.restart()

    // System-bar and cutout insets. Desktop windows have none, so this stays 0 there.
    function _safeMargin(side) {
        return Qt.platform.os === "android" ? window.contentItem.SafeArea.margins[side] : 0
    }

    function restoreWindowGeometry() {
        // The platform sizes the window on Android; a stored desktop rect means nothing there.
        if (Qt.platform.os === "android")
            return
        const geometry = LayoutMemory.savedWindowGeometry(window.minimumWidth, window.minimumHeight)
        // Null rect: nothing stored, or the monitor it was stored on is gone. Either
        // way the window keeps the declared defaults above.
        if (geometry.width <= 0 || geometry.height <= 0)
            return
        window.x = geometry.x
        window.y = geometry.y
        window.width = geometry.width
        window.height = geometry.height
        window.windowedGeometry = geometry
    }

    function showRestored() {
        if (Qt.platform.os === "android") {
            window.visibility = Window.Maximized
            return
        }
        // Assigning visibility shows the window too, so a session that was left
        // maximized never appears at its windowed size on the way there.
        window.visibility = LayoutMemory.savedWindowMaximized()
                            ? Window.Maximized : Window.Windowed
        // A launch nobody resizes never emits a geometry change, so the sampler that
        // hangs off those signals would never run and the session would save nothing.
        geometrySettleTimer.restart()
    }

    // Which of the two reopen modes the window is currently in, or -1 while it is in
    // a state that says nothing about it. Fullscreen is a mode the user toggles into,
    // not a size to reopen at, so it answers for what was underneath it; minimized
    // answers for nothing at all and leaves the stored choice alone.
    function restoreModeIsMaximized() {
        switch (window.visibility) {
        case Window.Maximized:
            return 1
        case Window.Windowed:
        case Window.AutomaticVisibility:
            return 0
        case Window.FullScreen:
            return window._preFullscreenVisibility === Window.Maximized ? 1 : 0
        default:
            return -1
        }
    }

    // Written as the values settle rather than only on the way out: a session that
    // ends in a crash, a SIGTERM from the session manager, or a force quit never runs
    // a teardown handler, and losing the layout to that is exactly the annoyance this
    // is here to remove.
    function persistWindowState() {
        if (Qt.platform.os === "android")
            return
        const maximized = window.restoreModeIsMaximized()
        if (maximized < 0)
            return
        LayoutMemory.saveWindowState(window.windowedGeometry, maximized === 1)
    }

    function persistLayout() {
        window.persistWindowState()
    }

    // The workspaces (0.26, as After Effects): the ones that come with Flip, the user's own and
    // the changes made to them. Each remembers its own panel sizes and arrangement.
    Workspaces {
        id: workspaces
    }
    readonly property var workspaceTree: workspaces.treeFor(window.workspaceLayout)
    // Window › Arrange panels: drag a panel onto another to swap them or onto its edge to dock.
    property bool arrangingPanels: false
    function chooseWorkspace(id) {
        window.arrangingPanels = false
        EditorState.preferences.setWorkspaceLayoutPreference(id)
    }
    function saveWorkspaceAs(label) {
        const name = String(label || "").trim()
        if (name.length === 0)
            return
        window.chooseWorkspace(workspaces.saveAs(name, workspaces.treeFor(window.workspaceLayout)))
    }
    function togglePanel(id) {
        const tree = workspaces.treeFor(window.workspaceLayout)
        const shown = workspaceView.panelsIn(tree).indexOf(id) >= 0
        if (shown && workspaceView.panelsIn(tree).length <= 1)
            return
        workspaces.edit(window.workspaceLayout, shown ? workspaceView.without(workspaceView.clone(tree), id)
                                                      : workspaceView.shown(tree, id))
    }
    function panelShown(id) {
        return workspaceView.panelsIn(window.workspaceTree).indexOf(id) >= 0
    }
    readonly property var workspacesModel: workspaces.all
    function workspaceEdited(id) { return workspaces.isEdited(id) }
    function workspaceLabel(id) { return workspaces.label(id) }
    function resetWorkspace(id) { workspaces.reset(id) }
    function deleteWorkspace(id) {
        if (id === window.workspaceLayout)
            window.chooseWorkspace("landscape")
        workspaces.remove(id)
    }
    function askWorkspaceName() {
        workspaceNameDialog.openWith(qsTr("Save workspace"), qsTr("My workspace"))
    }
    NameDialog {
        id: workspaceNameDialog
        placeholder: qsTr("My workspace")
        onSubmitted: name => window.saveWorkspaceAs(name)
    }

    // Fullscreen preview: the window goes fullscreen *and* every panel around the
    // preview collapses, so the video actually fills the display. Toggling the
    // window alone just scaled the same three-pane layout up.
    property bool previewFullscreen: false
    // Restoring to Windowed unconditionally would silently un-maximize a window
    // that was maximized before going fullscreen.
    property int _preFullscreenVisibility: Window.Windowed

    function togglePreviewFullscreen() {
        if (previewFullscreen) {
            previewFullscreen = false
            // KDE Plasma doesn't handle Fullscreen -> Maximized for some reason
            visibility = _preFullscreenVisibility // Fullscreen -> Windowed
            visibility = _preFullscreenVisibility // Windowed -> Maximized (if it was previously maximized)
        } else {
            _preFullscreenVisibility = visibility
            previewFullscreen = true
            visibility = Window.FullScreen
        }
    }

    // Android's system Back, which is not Escape. Newest-on-top: a tool window is a full-screen
    // surface over everything else, then dialogs, then fullscreen preview. Nothing to unwind does
    // nothing: Back must not close the main window from here.
    Shortcut {
        sequences: [StandardKey.Back]
        context: Qt.ApplicationShortcut
        enabled: Qt.platform.os === "android"
        onActivated: window.handleBack()
    }

    function handleBack() {
        if (window.mediaPreviewPage) {
            window.mediaPreviewPage.close()
            return
        }
        const tools = [segmentationWindowLoader, denoiseWindowLoader, silenceReviewWindowLoader, textEditWindowLoader, restoreWindowLoader,
                       multicamWindowLoader, speedCurveWindowLoader, fadeCurveWindowLoader,
                       downloadsWindowLoader]
        for (var t = 0; t < tools.length; ++t) {
            if (tools[t].shown) {
                tools[t].item.close()
                return
            }
        }
        const modals = [shellSwitchDialogLoader.item, debugInfoDialogLoader.item, settingsDialogLoader.item,
                        pasteAttributesDialogLoader.item, findReplaceDialogLoader.item, updateDialogLoader.item, aboutDialogLoader.item,
                        addonManagerDialogLoader.item, missingAddonsDialogLoader.item,
                        missingMediaDialogLoader.item, addonStartupDialog,
                        projectSetupDialogLoader.item, layoutChooserDialogLoader.item,
                        languageChooserDialogLoader.item, recoveryDialogLoader.item,
                        reverseProgressDialogLoader.item, subtitleProgressDialogLoader.item]
        for (var i = 0; i < modals.length; ++i) {
            const m = modals[i]
            if (!m || !m.visible)
                continue
            // close() skips accepted()/rejected(), so a dialog with no dismissal (recovery, the
            // first-run choosers) would be left unanswered. Those two progress dialogs cancel their
            // job on close; their own Cancel button stays the way out.
            if (!(m.closePolicy & Popup.CloseOnEscape)
                    || m === reverseProgressDialogLoader.item || m === subtitleProgressDialogLoader.item)
                return
            m.close()
            return
        }
        if (editorHeader.closeTopDialog())
            return
        if (window.previewFullscreen)
            window.togglePreviewFullscreen()
    }

    Shortcut {
        sequence: "Esc"
        enabled: window.previewFullscreen && !window.showStartScreen
        onActivated: window.togglePreviewFullscreen()
    }

    // Which of the two panel arrangements the editor is in. The preference is
    // stored as "not chosen" / portrait / landscape rather than a single bool, so
    // the canvas can keep driving it until the user takes the decision away — the
    // effective value is resolved here because it depends on both preference and
    // canvas, which are separate notifiers on the C++ side.
    readonly property string workspaceLayout: EditorState.preferences.workspaceLayoutOverridden
                                              ? EditorState.preferences.workspaceLayoutPreferred
                                              : (EditorState.projectPortrait ? "portrait" : "landscape")
    readonly property bool portraitWorkspace: workspaceLayout === "portrait"
    // The video turned vertical (a Short) or horizontal (Video › format, a template, another
    // project): the panels follow it, as Auto does, even when a workspace had been picked by hand
    // (Jorge, 0.27: picking Short left the landscape panels). Only a real flip changes it.
    readonly property bool canvasPortrait: EditorState.projectPortrait
    onCanvasPortraitChanged: {
        if (EditorState.preferences.workspaceLayoutOverridden
                && window.workspaceLayout !== (canvasPortrait ? "portrait" : "landscape"))
            EditorState.preferences.clearWorkspaceLayoutPreference()
    }

    // Set when the project was created with "Automatic" on the home screen: the first clip decides
    // the canvas, so the width/height/fps dialog is not asked as well.
    property bool autoSetupFromFirstClip: false

    function configureAndAddAsset(assetIndex, runner) {
        if (!EditorState.shouldConfigureProjectForAsset(assetIndex)) {
            runner()
            return
        }
        if (window.autoSetupFromFirstClip) {
            window.autoSetupFromFirstClip = false
            const s = EditorState.suggestedProjectSetupForAsset(assetIndex)
            const w = s.width || 1920
            const h = s.height || 1080
            EditorState.projectFile.setProjectSetup(w, h, s.fps || 30)
            EditorState.markProjectLayoutChosen()
            runner()
            Toasts.post("info", qsTr("Your video takes this clip's shape: %1×%2").arg(w).arg(h), 7000,
                        qsTr("Change"), () => editorHeader.openVideoSize())
            return
        }
        projectSetupDialogLoader.ensure().openForAsset(assetIndex, runner)
    }

    // "Decide later" closes the first-run chooser without settling on a canvas size.
    // Tracked separately from EditorState.projectLayoutChosen — which means "the canvas
    // size is decided" and gates ProjectSetupDialog — so the chooser can move on while
    // the first video/image clip still gets offered a setup step. Session-only,
    // matching projectLayoutChosen itself.
    property bool layoutPromptDismissed: false

    // True only during the startup window where continueStartupAfterLanguage() has
    // decided to ask which project to open, rather than settle on one itself.
    // Cleared for good once that choice is made.
    property bool showStartScreen: false

    // Header Extras icon pulses while true; never auto-opens a dialog.
    readonly property alias addonAttentionNeeded: addonStartupDialog.needsAttention

    // The account welcome closed this session (signed in or "Continue without an account").
    property bool accountWelcomeDone: false

    // After the language, on a new install: Simple or Pro (0.27), once.
    function promptUiModeIfNeeded() {
        if (EditorState.preferences.uiModeChosen)
            return false
        if (uiModeDialogLoader.shown)
            return true
        uiModeDialogLoader.ensure().open()
        return true
    }

    // After the language: "Sign in with Google / Continue without an account", once.
    function promptAccountWelcomeIfNeeded() {
        if (!Account.needsWelcome || window.accountWelcomeDone)
            return false
        if (accountWelcomeDialogLoader.shown)
            return true
        accountWelcomeDialogLoader.ensure().open()
        return true
    }

    function promptLanguageChooserIfNeeded() {
        if (!EditorState.preferences.needsUiLanguagePrompt)
            return false
        if (languageChooserDialogLoader.shown)
            return true
        languageChooserDialogLoader.ensure().openChooser()
        return true
    }

    function promptLayoutChooserIfNeeded() {
        if (EditorState.preferences.needsUiLanguagePrompt || languageChooserDialogLoader.shown
                || accountWelcomeDialogLoader.shown)
            return
        if (EditorState.projectFile.recoveryAvailable || EditorState.projectLayoutChosen)
            return
        if (window.layoutPromptDismissed)
            return
        // The start screen is its own waiting room: land there and let the user pick
        // New / Open / a recent project rather than racing them with this dialog too.
        if (window.showStartScreen)
            return
        if (layoutChooserDialogLoader.shown || recoveryDialogLoader.shown)
            return
        layoutChooserDialogLoader.ensure().openChooser()
    }

    // Quiet catalog refresh for the header attention indicator.
    function refreshAddonAttention() {
        addonStartupDialog.refreshAttention()
    }

    // Settings / header: reopen platform layout picker anytime.
    function openLayoutChooser() {
        layoutChooserDialogLoader.ensure().openFromSettings()
    }

    LazyLoader {
        id: projectSetupDialogLoader
        sourceComponent: Component {
            ProjectSetupDialog { }
        }
    }

    // Pro turned on (0.30): offer After Effects' shortcuts, once.
    LazyLoader {
        id: aeShortcutsDialogLoader
        sourceComponent: Component {
            AeShortcutsDialog { }
        }
    }
    Connections {
        target: EditorState.preferences
        function onProModeChanged() {
            // In the editor only: the first-run dialogs (language, mode, account) come one at a time.
            if (window.showStartScreen || !EditorState.preferences.proMode
                    || EditorState.shortcutPreset() === "afterEffects" || !EditorState.takeAeShortcutsOffer())
                return
            Qt.callLater(() => aeShortcutsDialogLoader.ensure().open())
        }
    }

    LazyLoader {
        id: uiModeDialogLoader
        sourceComponent: Component {
            UiModeDialog {
                // Either button sets the mode (uiModeChosen), so this runs on past it.
                onClosed: window.continueStartupAfterLanguage()
            }
        }
    }

    LazyLoader {
        id: accountWelcomeDialogLoader
        sourceComponent: Component {
            AccountWelcomeDialog {
                onClosed: {
                    window.accountWelcomeDone = true
                    Account.dismissWelcome()
                    window.continueStartupAfterLanguage()
                }
            }
        }
    }

    LazyLoader {
        id: languageChooserDialogLoader
        sourceComponent: Component {
            LanguageChooserDialog {
                // First-launch only. After Continue the language is stored, then the usual
                // recovery / layout prompts can run.
                onClosed: window.continueStartupAfterLanguage()
            }
        }
    }

    LazyLoader {
        id: layoutChooserDialogLoader
        sourceComponent: Component {
            LayoutChooserDialog {
                // rejected() fires before closed(), so the flag is already set by the time
                // callers check it.
                onFirstRunDismissed: window.layoutPromptDismissed = true
            }
        }
    }

    ProjectLoadDialog { }

    LazyLoader {
        id: recoveryDialogLoader
        sourceComponent: Component {
            RecoveryDialog {
                onClosed: {
                    Qt.callLater(window.promptLayoutChooserIfNeeded)
                    window.openPendingLaunch()
                }
            }
        }
    }

    LazyLoader {
        id: subtitleProgressDialogLoader
        sourceComponent: Component {
            SubtitleProgressDialog { }
        }
    }

    LazyLoader {
        id: reverseProgressDialogLoader
        sourceComponent: Component {
            ReverseProgressDialog { }
        }
    }

    LazyLoader {
        id: addonManagerDialogLoader
        sourceComponent: Component {
            AddonManagerDialog { }
        }
    }

    AddonStartupDialog {
        id: addonStartupDialog
    }

    // «Install all» (0.32): the confirmation, the progress card at the bottom left, and what the
    // queue says when it ends. The queue lives in Addons, so none of this has to stay open.
    AddonInstallAllDialog {
        id: addonInstallAllDialog
    }

    function askInstallAllAddons(only) {
        addonInstallAllDialog.ask(only || [])
    }

    // The assistant (0.39): its card while it works, its request to come in, and the gallery of ideas.
    AgentActivityStrip {
        id: agentStrip
        z: 998
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: Theme.spacing3xl
    }
    AgentRequestDialog {}
    AgentAccessDialog {
        id: startAgentDialog
        onCreateRequested: createWithClaudeLoader.ensure().openDialog()
    }
    LazyLoader {
        id: createWithClaudeLoader
        sourceComponent: Component { CreateWithClaudeDialog { onConnectRequested: startAgentDialog.openDialog() } }
    }

    AddonBulkStrip {
        id: addonBulkStrip
        z: 999
        // Bottom right: on the left it covered the account card of the start screen and the track headers
        // (window test, 2026-11-16).
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: Theme.spacing3xl
        anchors.bottomMargin: Theme.spacing3xl
        onOpenRequested: window.openAddonManager()
    }

    Connections {
        target: Addons
        function onBulkFinished(installed, failed, failedNames, cancelled) {
            if (cancelled)
                Toasts.info(qsTr("Installing the extras was cancelled."))
            else if (failed === 0)
                Toasts.post("success", qsTr("Done: %n extra(s) installed.", "", installed), 8000)
            else
                Toasts.post("warning", qsTr("%1 installed, %2 could not be installed: %3")
                                           .arg(installed).arg(failed).arg(failedNames.join(", ")),
                            15000, qsTr("Retry"), () => window.askInstallAllAddons([]))
            // In the background, the taskbar button flashes until the window is looked at.
            if (!window.active)
                window.alert(0)
        }
        function onShowWindowRequested() {
            window.show()
            window.raise()
            window.requestActivate()
        }
    }

    // A queue the app was killed in the middle of: offer the rest once, a moment after start.
    Timer {
        interval: 5000
        running: true
        onTriggered: {
            if (Addons.bulk.active)
                return
            if (Addons.installAllRunningElsewhere()) {
                Toasts.info(qsTr("Flip Studio is still finishing installing the extras in the background."))
                return
            }
            const pending = Addons.pendingInstallAll()
            if (pending.length === 0) {
                if (Addons.catalog.length > 0)
                    Addons.forgetPendingInstallAll()
                return
            }
            Toasts.post("info", qsTr("%n extra(s) were left to install last time.", "", pending.length), 20000,
                        qsTr("Install them"), () => window.askInstallAllAddons(pending))
        }
    }

    LazyLoader {
        id: missingAddonsDialogLoader
        sourceComponent: Component {
            MissingAddonsDialog { }
        }
    }

    LazyLoader {
        id: missingMediaDialogLoader
        sourceComponent: Component {
            MissingMediaDialog { }
        }
    }

    LazyLoader {
        id: saveTemplateDialogLoader
        sourceComponent: Component {
            SaveTemplateDialog { }
        }
    }

    LazyLoader {
        id: templatePickerDialogLoader
        sourceComponent: Component {
            SceneTemplatePickerDialog { }
        }
    }

    LazyLoader {
        id: brandKitDialogLoader
        sourceComponent: Component {
            BrandKitDialog { }
        }
    }

    Connections {
        target: EditorState
        function onSaveTemplateRequested(assetId, name) {
            saveTemplateDialogLoader.ensure().openFor(assetId, name)
        }
        function onTemplatePickerRequested(mode, assetId, urls) {
            if (mode === "swap")
                templatePickerDialogLoader.ensure().openForSwap(assetId)
            else
                templatePickerDialogLoader.ensure().openForMedia(urls)
        }
        function onBrandKitDialogRequested() {
            brandKitDialogLoader.ensure().openKit()
        }
    }

    Connections {
        target: Updates
        function onUpdateReady() {
            window.openUpdateDialog()
        }
        function onInstallReady() {
            window.openUpdateDialog()
        }
        function onDownloadStarted() {
            downloadsWindowLoader.ensure().show()
        }
        function onQuitRequested() {
            // A real quit, like File › Quit: a plain close() is the editor's X, which goes back to
            // the home screen (0.17) and left the downloaded update waiting forever.
            window.quitApp()
        }
        function onActivityChanged() {
            if (!Updates.checking && window.manualUpdateCheck) {
                window.manualUpdateCheck = false
                if (Updates.updateAvailable) {
                    window.openUpdateDialog()
                } else if (Updates.status.length > 0) {
                    if (Updates.status.indexOf(Updates.currentVersion) !== -1) {
                        Toasts.success(Updates.status)
                    } else {
                        Toasts.info(Updates.status)
                    }
                } else {
                    Toasts.success(qsTr("Flip Studio %1 is the latest version.").arg(Updates.currentVersion))
                }
            }
        }
    }

    LazyLoader {
        id: aboutDialogLoader
        sourceComponent: Component {
            AboutDialog { }
        }
    }

    LazyLoader {
        id: updateDialogLoader
        sourceComponent: Component {
            UpdateDialog { }
        }
    }

    // Kept after its first close: it holds the last benchmark result.
    LazyLoader {
        id: debugInfoDialogLoader
        keepLoaded: true
        sourceComponent: Component {
            DebugInfoDialog { }
        }
    }

    LazyLoader {
        id: settingsDialogLoader
        sourceComponent: Component {
            SettingsDialog { }
        }
    }

    LazyLoader {
        id: shellSwitchDialogLoader
        sourceComponent: Component {
            ShellSwitchDialog { }
        }
    }

    LazyLoader {
        id: pasteAttributesDialogLoader
        sourceComponent: Component {
            PasteAttributesDialog { }
        }
    }

    LazyLoader {
        id: findReplaceDialogLoader
        sourceComponent: Component {
            FindReplaceDialog { }
        }
    }

    LazyLoader {
        id: segmentationWindowLoader
        sourceComponent: Component {
            SegmentationWindow { }
        }
    }

    Connections {
        target: EditorState.segmentation
        function onOpenWindowRequested(track, clip, startSeconds, durationSeconds) {
            segmentationWindowLoader.ensure().openFor(track, clip, startSeconds, durationSeconds, true)
        }
    }

    Connections {
        target: EditorState
        function onOpenPasteAttributesRequested() {
            window.openPasteAttributes()
        }
        function onOpenFindReplaceRequested() {
            window.openFindReplace()
        }
        // These two dialogs open themselves from the same signals, but only once they exist.
        function onSubtitleGeneratingChanged() {
            if (EditorState.subtitleGenerating)
                subtitleProgressDialogLoader.ensure().open()
        }
        function onReverseConfirmRequested(trackIndex, clipIndex, seconds) {
            const dialog = reverseProgressDialogLoader.ensure()
            dialog.pendingTrack = trackIndex
            dialog.pendingClip = clipIndex
            dialog.pendingSeconds = seconds
            dialog.open()
        }
    }

    // Another view of the same timeline rather than an editor of its own — see MulticamWindow.
    LazyLoader {
        id: multicamWindowLoader
        sourceComponent: Component {
            MulticamWindow { }
        }
    }

    LazyLoader {
        id: downloadsWindowLoader
        sourceComponent: Component {
            DownloadsWindow { }
        }
    }

    // A download no longer opens the downloads window (0.29, as CapCut): a filter of a few KB put a window
    // over the editor; the header badge and the notice report it, and the badge opens the window.

    LazyLoader {
        id: denoiseWindowLoader
        sourceComponent: Component {
            DenoiseWindow { }
        }
    }

    LazyLoader {
        id: silenceReviewWindowLoader
        sourceComponent: Component {
            SilenceReviewWindow { }
        }
    }

    LazyLoader {
        id: textEditWindowLoader
        sourceComponent: Component {
            TextEditWindow { }
        }
    }

    // «Remove silences» has the clip's word timings: the pauses to pick from; «Edit by text», the words.
    Connections {
        target: EditorState
        function onSilenceReviewReady(track, clip) {
            silenceReviewWindowLoader.ensure().openFor(track, clip)
        }
        function onTextEditReady(track, clip) {
            textEditWindowLoader.ensure().openFor(track, clip)
        }
        // Open at once while the clip is listened to (it shows the progress itself from then on).
        function onTextEditListening(track, clip) {
            textEditWindowLoader.ensure().openListening(track, clip)
        }
    }

    LazyLoader {
        id: restoreWindowLoader
        sourceComponent: Component {
            RestoreWindow { }
        }
    }

    LazyLoader {
        id: speedCurveWindowLoader
        sourceComponent: Component {
            SpeedCurveWindow { }
        }
    }

    LazyLoader {
        id: fadeCurveWindowLoader
        sourceComponent: Component {
            FadeCurveWindow { }
        }
    }

    property var mediaPreviewPage: null
    // The open caption editor (Subtitles tab), so I / O set its caption's start and end.
    property var subtitleCueEditor: null

    LazyLoader {
        id: mediaPreviewWindowLoader
        sourceComponent: Component {
            MediaPreviewWindow { }
        }
    }

    // Opened from the clip inspector; a window rather than a dialog so the timeline stays visible.
    function openSegmentation(track, clip, startSeconds, durationSeconds, backend) {
        segmentationWindowLoader.ensure().openFor(track, clip, startSeconds, durationSeconds, false, backend || "")
    }

    // Jumps the assets panel to a tab ("subtitles", "effects", ...): toolbar shortcuts into it.
    function requestSignIn(reason, action) {
        editorHeader.requestSignIn(reason, action)
    }

    function showAssetsTab(tabId) {
        assetsPanel.showTab(tabId)
    }
    // «Edit script…» on a voice the app spoke: the Voz tab, with its script (0.30).
    Connections {
        target: EditorState.tts
        function onEditRequested(settings) { assetsPanel.showTab("speech") }
    }

    // File › Import Media… in the menu bar: the Media tab, then the file picker.
    function importMediaFiles() {
        assetsPanel.showTab("media")
        assetsPanel.importMedia()
    }

    function openDenoise(track, clip, durationSeconds) {
        denoiseWindowLoader.ensure().openFor(track, clip, durationSeconds)
    }

    function openRestore(track, clip) {
        const w = restoreWindowLoader.ensure()
        w.host = window
        w.openFor(track, clip)
    }

    function openRestoreAsset(assetId) {
        const w = restoreWindowLoader.ensure()
        w.host = window
        w.openForAsset(assetId)
    }

    function openSpeedCurve(track, clip) {
        speedCurveWindowLoader.ensure().openFor(track, clip)
    }

    function openFadeCurve(track, clip) {
        fadeCurveWindowLoader.ensure().openFor(track, clip)
    }

    function openTransitionCurve(track, transitionId) {
        fadeCurveWindowLoader.ensure().openForTransition(track, transitionId)
    }

    function openMediaPreview(assetIndex) {
        // A VideoOutput in a secondary window paints black on Android, so use the in-window page.
        if (Qt.platform.os === "android") {
            if (window.mediaPreviewPage)
                return
            androidMediaPreviewLoader.active = true
            window.mediaPreviewPage = androidMediaPreviewLoader.item
            window.mediaPreviewPage.openFor(assetIndex)
            return
        }
        const w = mediaPreviewWindowLoader.ensure()
        w.host = window
        w.openFor(assetIndex)
    }

    function openCrop(track, clip) {
        // Same reason as openMediaPreview: the secondary window paints black on Android.
        if (Qt.platform.os === "android") {
            if (window.mediaPreviewPage)
                return
            androidMediaPreviewLoader.active = true
            window.mediaPreviewPage = androidMediaPreviewLoader.item
            window.mediaPreviewPage.openClip(track, clip)
            return
        }
        mediaPreviewWindowLoader.ensure().openClip(track, clip)
    }

    // Opened from the header and from the "multicam" shortcut. Unlike the windows above it is
    // not bound to one clip, so it survives any edit and only closes when the document does.
    function openMulticam() {
        multicamWindowLoader.ensure().openSession()
    }

    // Opened from the header's Settings menu. Every preference lives here now; the
    // assets rail no longer carries a settings tab.
    function openSettings() {
        settingsDialogLoader.ensure().open()
    }

    // My account: from the picture in the editor header and the card on the start screen.
    function openAccount() {
        accountDialogLoader.ensure().open()
    }

    LazyLoader {
        id: accountDialogLoader
        sourceComponent: Component {
            AccountDialog {
                onAssetsTabRequested: (tabId) => {
                    close()
                    // From the start screen the panels are behind it.
                    window.showStartScreen = false
                    window.showAssetsTab(tabId)
                }
                onSettingsRequested: {
                    close()
                    window.openSettings()
                }
            }
        }
    }

    function switchShell(target) {
        shellSwitchDialogLoader.ensure().openFor(target, false)
    }

    // Shell.qml only builds a shell at startup, so applying a layout change is a relaunch.
    // Android has no quit to hang it on (aboutToQuit never runs), so the recovery snapshot
    // carries unsaved work across instead of the prompt.
    function restartToApplyShell() {
        if (Qt.platform.os === "android") {
            EditorState.projectFile.flushRecoverySnapshot()
            EditorState.preferences.restartApp()
            return
        }
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.discardUnsavedChanges()
            EditorState.preferences.restartApp()
            window.forceClose = true
            window.close()
        })
    }

    // ── Project lifecycle: New / Open / Open recent / Close ─────────────────────
    // The single gate for every entry point that starts, opens, or discards a
    // project — Ctrl+N/Ctrl+O, the header's Projects menu, the start screen's own
    // tiles, and an externally requested open (double-click a .drift, launch args)
    // all call these rather than keeping their own copy of the confirm-if-dirty
    // check and the showStartScreen bookkeeping.

    // Whether a load is in flight lives on EditorState (AppController::projectLoadPending),
    // not as a flag one of these functions sets — loadProject()/loadProjectJson() can be
    // reached from C++ too (consumeStartupProject, restoreLastSessionIfEnabled), and a
    // QML-only flag would miss those, letting Close/New race a startup load that is still
    // unpacking a bundle in the background.
    //
    // A second New/Open/Close while a load is still in flight has nowhere good to go:
    // loadProject()'s own generation counter guards against a *stale* extraction landing
    // on top of a *newer* one, but nothing invalidates one that is discarded by New/Close.
    // Simplest correct fix: only one project action in flight at a time.
    function rejectIfProjectOpenPending() {
        if (!EditorState.projectFile.projectLoadPending)
            return false
        Toasts.info(qsTr("Still opening a project — try again in a moment."))
        return true
    }

    function requestNewProject() {
        if (window.rejectIfProjectOpenPending())
            return
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.newProject()
            window.autoSetupFromFirstClip = false
            window.showStartScreen = false
            window.promptLayoutChooserIfNeeded()
        })
    }

    // The home screen's Create project: a project already in the chosen canvas (0×0 = it takes the
    // first clip's shape, so no layout question first), opening on a tool's assets tab if asked.
    function requestNewProjectWithSetup(width, height, tabId) {
        if (window.rejectIfProjectOpenPending())
            return
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.newProject()
            window.autoSetupFromFirstClip = false
            if (width > 0 && height > 0) {
                EditorState.projectFile.setProjectSetup(width, height, EditorState.projectFile.projectFps())
                EditorState.markProjectLayoutChosen()
            } else {
                window.layoutPromptDismissed = true
                window.autoSetupFromFirstClip = true
            }
            window.showStartScreen = false
            if (tabId && tabId.length > 0)
                assetsPanel.showTab(tabId)
        })
    }

    function requestOpenProjectDialog() {
        if (window.rejectIfProjectOpenPending())
            return
        editorHeader.confirmIfDirty(function () {
            var url = FileDialogs.openFile(qsTr("Open Project"), editorHeader.projectFilter,
                                           editorHeader.projectMimeTypes)
            if (url == "")
                return
            EditorState.projectFile.loadProject(url)
        })
    }

    function requestOpenSample(id) {
        if (window.rejectIfProjectOpenPending())
            return
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.openSampleProject(id || "")
        })
    }

    // Help › Examples: back home with the examples showing, also after "Hide" or with many projects.
    property bool samplesForced: false
    function showExamples() {
        window.samplesForced = true
        window.requestCloseProject()
    }

    function requestOpenRecentProject(path) {
        if (window.rejectIfProjectOpenPending())
            return
        if (!path || path.length === 0)
            return
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.openRecentProject(path)
        })
    }

    // Header's "Close project". Confirms like every action above, then discards the
    // document the same way New Project does — just landing on the start screen
    // afterwards instead of an empty one.
    // File › Quit: out of the app even from the editor (the window's X goes back home first).
    property bool quitRequested: false

    function quitApp() {
        window.quitRequested = true
        window.close()
        // A quit cancelled at the unsaved prompt leaves the next X going home again.
        Qt.callLater(() => { window.quitRequested = false })
    }

    function requestCloseProject() {
        if (window.rejectIfProjectOpenPending())
            return
        editorHeader.confirmIfDirty(function () {
            // Set before newProject(): it resets projectLayoutChosen, which a
            // Connections handler below reacts to by reopening the layout chooser —
            // the start screen needs to already be up so promptLayoutChooserIfNeeded()
            // defers to it instead.
            window.showStartScreen = true
            // silent: newProject()'s own "New project" toast is right for the header's
            // New Project action, wrong here — setting lastMessage again afterwards
            // would not replace it, since every change queues its own toast.
            EditorState.projectFile.newProject(true)
            EditorState.setLastMessage(qsTr("Project closed"))
        })
    }

    // Opened from the header, and from every empty state that a missing addon causes.
    function openAddonManager(kind) {
        if (kind === undefined)
            addonManagerDialogLoader.ensure().open()
        else
            addonManagerDialogLoader.ensure().openForKind(kind)
    }

    // A .driftfx from Drift Forge; an empty url asks with a file dialog. Shared with the effects
    // panel's Import button.
    function importUserPackage(url) {
        addonManagerDialogLoader.ensure().importUserPackage(url)
    }

    // Header Extras button: open the essential/update nudge when the icon is pulsing,
    // otherwise the full manager — same idea as the update badge vs silent check.
    function openExtras() {
        if (addonStartupDialog.openForAttention())
            return
        openAddonManager()
    }

    // Opened from the header badge, which only exists while there is something to show.
    function openAboutDialog() {
        aboutDialogLoader.ensure().open()
    }

    function checkForUpdates() {
        if (Updates.updateAvailable) {
            openUpdateDialog()
            return
        }
        if (Updates.checking) {
            Toasts.info(qsTr("Already checking for updates…"))
            return
        }
        window.manualUpdateCheck = true
        Toasts.info(qsTr("Checking for updates…"))
        Updates.checkNow()
    }

    function openUpdateDialog() {
        // Android updates come from the store; the dialog installs a desktop package.
        if (Qt.platform.os === "android")
            return
        updateDialogLoader.ensure().open()
    }

    function openDebugInfo() {
        debugInfoDialogLoader.ensure().open()
    }

    function openPasteAttributes() {
        pasteAttributesDialogLoader.ensure().openDialog()
    }

    function openFindReplace() {
        if (window.showStartScreen)
            return
        findReplaceDialogLoader.ensure().openDialog()
    }

    function promptRecoveryIfNeeded() {
        if (EditorState.preferences.needsUiLanguagePrompt || languageChooserDialogLoader.shown
                || accountWelcomeDialogLoader.shown)
            return
        if (!EditorState.projectFile.recoveryAvailable || recoveryDialogLoader.shown)
            return
        // Opt-in reopen handles recovery (and last .drift) without asking.
        if (EditorState.preferences.reopenLastProject)
            return
        recoveryDialogLoader.ensure().open()
    }

    // Ask every launch while the previous session left an autosave snapshot
    // (typically a crash — a confirmed close already cleared it).
    Timer {
        id: recoveryOpenTimer
        interval: 150
        repeat: true
        triggeredOnStart: false
        property int attempts: 0
        onTriggered: {
            if (!EditorState.projectFile.recoveryAvailable) {
                stop()
                attempts = 0
                Qt.callLater(window.promptLayoutChooserIfNeeded)
                return
            }
            promptRecoveryIfNeeded()
            if (recoveryDialogLoader.shown || ++attempts >= 20)
                stop()
        }
    }

    Timer {
        id: layoutChooserOpenTimer
        interval: 120
        repeat: false
        onTriggered: window.promptLayoutChooserIfNeeded()
    }

    Component.onCompleted: {
        Theme.windowWidth = window.width
        window.restoreWindowGeometry()
        window.beginStartupProject()
        // Independent of the project-restore sequence above — it neither gates nor is
        // gated by it, so ordering here doesn't matter.
        EditorState.mcp.applyStartOnLaunch()
        // Last: the window is placed by now, and the startup flow keeps the ordering
        // it had when the window was shown at the end of completion.
        window.showRestored()
    }

    function beginStartupProject() {
        if (window.promptLanguageChooserIfNeeded())
            return
        window.continueStartupAfterLanguage()
    }

    // A launch or share intent from Android. Returns true when it took over startup, so the
    // reopen-last-project and recovery paths stand down.
    function routeAndroidIntent(intent) {
        if (!intent || !intent.kind)
            return false
        const urls = intent.urls || []
        if (intent.kind === "view") {
            const url = urls.length > 0 ? String(urls[0]) : ""
            if (url === "" || Market.handleIncomingUrl(url))
                return url !== ""
            if (Addons.isUserPackage(url)) {
                window.importUserPackage(url)
                return false
            }
            // Loading deletes the recovery snapshot unasked, so let that prompt run first.
            if (EditorState.projectFile.recoveryAvailable && !EditorState.preferences.reopenLastProject) {
                window._pendingLaunchUrl = url
                recoveryOpenTimer.start()
                return true
            }
            window.openLaunchedProject(url)
            return true
        }
        if (intent.kind === "sendMedia") {
            if (urls.length > 0)
                MediaImport.importUrls(urls, false)
            return false
        }
        if (intent.kind === "sendText")
            Toasts.info(qsTr("Links can’t be opened in this layout."))
        return false
    }

    property string _pendingLaunchUrl: ""

    function openLaunchedProject(url) {
        if (window.rejectIfProjectOpenPending())
            return
        window.showStartScreen = false
        editorHeader.confirmIfDirty(function () {
            EditorState.projectFile.loadProject(url)
        })
    }

    function openPendingLaunch() {
        if (window._pendingLaunchUrl === "")
            return
        // A recovery restore is still landing; onProjectLoadFinished comes back here so the
        // unsaved prompt sees the recovered work.
        if (EditorState.projectFile.projectLoadPending)
            return
        const url = window._pendingLaunchUrl
        window._pendingLaunchUrl = ""
        window.openLaunchedProject(url)
    }

    function continueStartupAfterLanguage() {
        if (window.promptUiModeIfNeeded())
            return
        if (window.promptAccountWelcomeIfNeeded())
            return
        if (Qt.platform.os === "android" && window.routeAndroidIntent(FileDialogs.takeLaunchIntent()))
            return
        // A document the shell asked us to open (argv / QFileOpenEvent) wins over last-session
        // reopen and the recovery prompt.
        if (EditorState.projectFile.consumeStartupProject())
            return
        // Opt-in: restore unsaved recovery or the last clean project silently.
        if (EditorState.projectFile.restoreLastSessionIfEnabled())
            return
        if (EditorState.projectFile.recoveryAvailable) {
            recoveryOpenTimer.start()
            return
        }
        // Reopen is off (or the last project could not be restored): rather than land in a
        // fresh empty project, ask which project to work on.
        if (!EditorState.preferences.reopenLastProject) {
            window.showStartScreen = true
            return
        }
        layoutChooserOpenTimer.start()
    }

    onVisibilityChanged: {
        // Maximizing does not have to change the window size (a window already filling
        // the work area does not), so the geometry sampler alone can miss the switch.
        window.persistWindowState()
        if (visible && EditorState.projectFile.recoveryAvailable && !EditorState.preferences.reopenLastProject)
            recoveryOpenTimer.start()
    }

    // Warm start: a project tapped or media shared while Drift was already running.
    Connections {
        target: FileDialogs
        enabled: Qt.platform.os === "android"
        function onLaunchUrlReceived(url) {
            window.routeAndroidIntent({ kind: "view", urls: [url] })
        }
        function onIncomingIntent(intent) {
            if (intent && intent.kind !== "view")
                window.routeAndroidIntent(intent)
        }
    }

    Connections {
        target: EditorState
        function onExternalProjectOpenRequested(url) {
            if (window.rejectIfProjectOpenPending())
                return
            editorHeader.confirmIfDirty(function () {
                EditorState.projectFile.loadProject(url)
            })
        }

        // Each of these edits one clip of the project that was just discarded, so there is
        // nothing left for them to act on. The C++ sessions are already torn down; onClosing
        // calls the same end*Session() again, which no-ops.
        // Multicam addresses tracks by index, so it has nothing to act on either once the
        // document behind those indices is gone.
        function onProjectReset() {
            if (segmentationWindowLoader.item)
                segmentationWindowLoader.item.close()
            if (denoiseWindowLoader.item)
                denoiseWindowLoader.item.close()
            if (speedCurveWindowLoader.item)
                speedCurveWindowLoader.item.close()
            if (fadeCurveWindowLoader.item)
                fadeCurveWindowLoader.item.close()
            if (multicamWindowLoader.item)
                multicamWindowLoader.item.close()
        }

        function onOpenMulticamWindowRequested() {
            multicamWindowLoader.ensure().openSession()
        }

        function onProjectLayoutChosenChanged() {
            if (!EditorState.projectLayoutChosen) {
                // New Project reasserts this even when already false, so the layout
                // question is genuinely open again — including for a user who chose
                // "Decide later" last time round.
                window.layoutPromptDismissed = false
                layoutChooserOpenTimer.restart()
            }
        }

        // --- Error and status surfacing -------------------------------------
        // These signals previously had no handler anywhere in QML, so a failed
        // export or transcription was reported only to the console.
        function onExportFinished(success) {
            if (success) {
                // Where the video went is the first thing anyone asks after exporting.
                Toasts.post("success", qsTr("Export finished."), 8000, qsTr("Show in folder"),
                            () => EditorState.revealLastExport())
                return
            }
            // Exporter reports cancellation as a failed run with this message —
            // surface it as a neutral note, not a disk/location error.
            if (EditorState.lastMessage === "Export cancelled")
                Toasts.info(qsTr("Export cancelled."))
            else
                Toasts.error(qsTr("Export failed. Check the save location and free space on your disk."))
        }

        function onSubtitleGenerationFinished(ok, message) {
            if (ok)
                Toasts.success(message.length > 0 ? message : qsTr("Captions created."))
            else
                Toasts.error(message.length > 0
                             ? qsTr("Couldn’t create captions: %1").arg(message)
                             : qsTr("Couldn’t create captions."))
        }

        // `lastMessage` is the backend's general-purpose status line. It used to
        // render as static muted text in the header that one message silently
        // overwrote; it now goes through the toast queue like everything else.
        function onLastMessageChanged() {
            const message = EditorState.lastMessage
            if (message.length === 0)
                return
            // Severity comes from the backend. This used to infer it by regexing the
            // message prose, which matched none of the real failure strings — a
            // corrupt-project open read as a neutral info toast that auto-dismissed
            // in five seconds, identical to "Project saved".
            switch (EditorState.lastMessageSeverity) {
            case "error":   Toasts.error(message); break
            case "warning": Toasts.warning(message); break
            case "success": Toasts.success(message); break
            default:        Toasts.info(message); break
            }
        }

        // Raised when an edit is refused (e.g. transforming a locked clip).
        // Only PreviewPanel used to show this, so the same block initiated from
        // the timeline was silent.
        function onTransformBlocked(reason) {
            Toasts.warning(reason)
        }
    }

    Connections {
        target: EditorState.projectFile

        function onRecoveryChanged() {
            if (EditorState.preferences.needsUiLanguagePrompt || languageChooserDialogLoader.shown
                    || accountWelcomeDialogLoader.shown)
                return
            if (EditorState.preferences.reopenLastProject)
                return
            if (EditorState.projectFile.recoveryAvailable) {
                recoveryOpenTimer.start()
            } else {
                Qt.callLater(window.promptLayoutChooserIfNeeded)
            }
        }

        // Terminal result of a loadProject()/loadProjectJson() call, from any source —
        // unlike lastMessageChanged, this does not also fire for the "Unpacking project
        // media…" progress message a bundle with embedded media raises first, so it's
        // safe to treat as "the open is done" rather than mistaking progress for success.
        // rejectIfProjectOpenPending() keeps at most one load in flight at a time, so
        // whichever request this is, it's the one the start screen (if up) is waiting on.
        function onAgentProjectCreated() { window.showStartScreen = false }
        function onProjectLoadFinished(ok) {
            if (ok) {
                window.showStartScreen = false
                // An agent opened a project while the question about the last session was up: it was
                // answered by that, and it covered the window (0.35). The saved copy stays.
                recoveryOpenTimer.stop()
                if (recoveryDialogLoader.shown)
                    recoveryDialogLoader.ensure().close()
            }
            window.openPendingLaunch()
            // Media deleted, renamed or moved since the project was saved: offer to find it, as
            // Premiere does on open.
            if (ok) {
                Qt.callLater(() => {
                    const missing = EditorState.bin.missingMedia()
                    if (missing.length > 0)
                        missingMediaDialogLoader.ensure().openFor(missing)
                })
            }
        }

        function onMissingAddons(addons) {
            missingAddonsDialogLoader.ensure().openFor(addons)
        }

        function onPackageFinished(ok, message) {
            if (ok)
                Toasts.success(message)
            else
                Toasts.error(qsTr("Couldn't create the shareable copy: %1").arg(message))
        }
    }

    Connections {
        target: Addons
        function onRefreshingChanged() {
            if (!Addons.refreshing)
                Qt.callLater(window.refreshAddonAttention)
        }
        function onCatalogChanged() {
            Qt.callLater(window.refreshAddonAttention)
        }
        function onRemindEssentialChanged() {
            Qt.callLater(window.refreshAddonAttention)
        }
        function onRemindUpdatesChanged() {
            Qt.callLater(window.refreshAddonAttention)
        }

        // A download or signature failure only reached the addon manager dialog's
        // status line, so a pack that failed to install while that dialog was closed
        // — the normal case for the attention nudge — failed completely silently.
        function onTransferFailed(id, reason) {
            if (reason === "Cancelled")
                return
            // Install all reports its failures together when it ends.
            if (Addons.isBulkItem(id))
                return
            Toasts.error(qsTr("Couldn’t install “%1”: %2").arg(id).arg(reason))
        }
    }

    Connections {
        target: Market
        function onAuthFinished(ok, message) {
            if (ok)
                Toasts.success(message)
            else
                Toasts.error(message)
        }
        function onDownloadImported(itemId, name) {
            // Says where the file went, with a jump there: the download itself leaves the user on
            // the Stock tab, where nothing shows that the clip is now in the bin.
            Toasts.post("success",
                        name.length > 0 ? qsTr("“%1” was added to Media.").arg(name)
                                        : qsTr("Added to Media."),
                        8000, qsTr("Show"), () => window.showAssetsTab("media"))
        }
        function onDownloadInstalled(itemId, name, where) {
            // A text style from Stock lives in Titles › Trending: the jump goes there.
            const textStyle = Market.deliveryForItem(Market.itemById(itemId)) === "text-style"
                              || itemId.indexOf("flip:text-style:") === 0
            const message = name.length === 0 ? (where.length > 0 ? where : qsTr("Installed"))
                          : (where.length > 0 ? qsTr("“%1” is ready. %2.").arg(name).arg(where)
                                              : qsTr("“%1” is installed.").arg(name))
            Toasts.post("success", message,
                        8000, textStyle ? qsTr("Show") : "",
                        textStyle ? () => assetsPanel.showTextSection("trends") : null)
        }
        function onDownloadFailed(itemId, code, message) {
            Toasts.error(message)
        }
    }

    // The one place a bound action is dispatched, shared by the ApplicationShortcut
    // Repeater below and the editor FocusScope's arrow handling. A handful of ids are
    // QML state and have no triggerAction branch at all, so a second dispatch site
    // that called EditorState.triggerAction directly would turn them into dead keys
    // the moment someone rebound one onto an arrow chord.
    //
    // Escape (clearSelection): CapCut-style — if a timeline cut tool is active,
    // first press returns to Select; only then does Escape clear the selection.
    // Drop-down lists open right now (ThemedComboBox tells): Escape closes the newest first.
    property var openPopups: []
    function notePopupOpen(popup, open) {
        const rest = window.openPopups.filter((p) => p !== popup)
        window.openPopups = open ? rest.concat([popup]) : rest
    }
    function dispatchAction(id) {
        if (id === "clearSelection" && window.openPopups.length > 0) {
            // A menu inside a loader can be gone without having said it closed.
            const open = window.openPopups.filter((p) => p && p.visible)
            const top = open.pop()
            window.openPopups = open
            if (top) {
                top.close()
                return
            }
        }
        // While a text field has the keyboard, the editing keys are its own (0.29: Ctrl+A in a colour's hex
        // field picked every clip on the timeline, and the typed colour was thrown away).
        const typing = window.activeFocusItem
        if (typing && typing.cursorPosition !== undefined && typing.selectAll !== undefined && !typing.readOnly) {
            if (id === "selectAll") { typing.selectAll(); return }
            if (id === "copy" && typing.copy) { typing.copy(); return }
            if (id === "cut" && typing.cut) { typing.cut(); return }
            if (id === "paste" && typing.paste) { typing.paste(); return }
            if (id === "delete" && typing.remove) {
                if (typing.selectedText && typing.selectedText.length > 0)
                    typing.remove(typing.selectionStart, typing.selectionEnd)
                else if (typing.cursorPosition < typing.length)
                    typing.remove(typing.cursorPosition, typing.cursorPosition + 1)
                return
            }
        }
        // A shape layer's parts (0.28), as After Effects. These shortcuts are application-wide and reach
        // here before any Keys handler in the preview or the Contents list, so they are decided here:
        // Esc with the shape tool lets go of the layer (the next shape gets a layer of its own), Esc with a
        // part picked goes up a level, Delete and Ctrl+D act on the picked part, never on the whole layer.
        if (id === "clearSelection" && EditorState.preview.tool === "shape" && EditorState.selectedClip >= 0) {
            EditorState.clearSelection()
            return
        }
        if ((id === "markIn" || id === "markOut") && window.subtitleCueEditor
                && window.subtitleCueEditor.markCueEdge(id === "markIn" ? "start" : "end"))
            return
        const pickedPart = EditorState.selectedShapePart
        if (pickedPart !== "" && (id === "clearSelection" || id === "duplicate" || id === "transformTogether")) {
            const track = EditorState.selectedTrack
            const clip = EditorState.selectedClip
            if (id === "clearSelection") {
                const crumbs = EditorState.shapePartCrumbs()
                EditorState.selectShapePart(track, clip, crumbs.length >= 2 ? crumbs[crumbs.length - 2].id : "")
            } else if (id === "duplicate") {
                EditorState.duplicateShapePart(track, clip, pickedPart)
            } else {
                EditorState.groupShapePart(track, clip, pickedPart)
            }
            return
        }
        // Escape leaves a preview tool first, back to selection as in After Effects.
        if (id === "clearSelection" && EditorState.preview.tool !== "select") {
            EditorState.preview.tool = "select"
            return
        }
        if (id === "clearSelection" && EditorState.preview.guideEditSetId !== "") {
            EditorState.preview.guideEditSetId = ""
            return
        }
        if (id === "clearSelection"
                && timelinePanel.visible
                && timelinePanel.timelineTool !== "") {
            timelinePanel.timelineTool = ""
            return
        }
        // Picked keyframes go before the clip they are on, as in After Effects.
        if (id === "delete" && timelinePanel.visible && timelinePanel.deletePickedKeys())
            return
        if (id === "delete" && EditorState.selectedShapePart !== "") {
            EditorState.removeShapePart(EditorState.selectedTrack, EditorState.selectedClip, EditorState.selectedShapePart)
            return
        }
        if (id === "copy" && timelinePanel.visible) {
            if (timelinePanel.copyPickedKeys())
                return
            timelinePanel.forgetCopiedKeys()
        }
        if (id === "paste" && timelinePanel.visible && timelinePanel.pasteCopiedKeys())
            return
        // Alt+Left / Alt+Right move picked keys a frame, as in After Effects.
        if ((id === "nudgeLeft" || id === "nudgeRight") && timelinePanel.visible
                && timelinePanel.nudgePickedKeys(id === "nudgeLeft" ? -1 : 1))
            return
        if (id === "selectAll" && timelinePanel.visible && timelinePanel.pickAllKeys())
            return
        // Tool modes are QML state, so they are dispatched here rather
        // than by triggerAction.
        if (id === "selectTool") {
            timelinePanel.timelineTool = ""
            EditorState.preview.tool = "select"
            return
        }
        // The preview toolbar's tools (0.26).
        const previewTools = { previewHandTool: "hand", previewZoomTool: "zoom", previewAnchorTool: "anchor",
                               previewShapeTool: "shape", previewPenTool: "pen", previewTextTool: "text" }
        if (previewTools[id] !== undefined) {
            EditorState.preview.tool = EditorState.preview.tool === previewTools[id] ? "select" : previewTools[id]
            return
        }
        if (id === "previewCameraTool") {
            EditorState.preview.mode = EditorState.preview.mode === "3d" ? "2d" : "3d"
            return
        }
        if (id === "bladeTool") {
            timelinePanel.timelineTool = "split"
            return
        }
        if (id === "selectLeftTool") {
            timelinePanel.timelineTool = "selectLeft"
            return
        }
        if (id === "selectRightTool") {
            timelinePanel.timelineTool = "selectRight"
            return
        }
        // Timeline zoom is QML state as well, and the 1.5 step matches the
        // toolbar buttons. setZoom clamps to minZoom/maxZoom and re-anchors on
        // the playhead, so holding the key walks to the end of the range and stops.
        if (id === "zoomIn") {
            if (timelinePanel.visible)
                timelinePanel.setZoom(timelinePanel.zoom * 1.5)
            return
        }
        if (id === "zoomOut") {
            if (timelinePanel.visible)
                timelinePanel.setZoom(timelinePanel.zoom / 1.5)
            return
        }
        EditorState.triggerAction(id)
    }

    // Shortcut is not an Item, so wrap each binding in a zero-size host.
    Repeater {
        model: EditorState.actions
        Item {
            required property var modelData
            width: 0
            height: 0
            Shortcut {
                sequence: Theme.nativeShortcutSequence(modelData.shortcut)
                context: Qt.ApplicationShortcut
                // ApplicationShortcut fires regardless of what is on screen, so without
                // this a key like M (toggleBookmark) still edited the document hidden
                // behind the start screen. The editor Column being disabled blocks mouse
                // input the same way, but Shortcut is not an Item and does not inherit
                // that — it needs its own guard.
                //
                // New Project and Open stay live even here: both end up in
                // window.requestNewProject()/requestOpenProjectDialog() (via EditorHeader's
                // triggerAction Connections below), which already gate on a pending load
                // and unsaved changes — the same functions the start screen's own tiles
                // call — so there is nothing editing-shaped about letting them through.
                enabled: (modelData.id === "newProject" || modelData.id === "open"
                         || !window.showStartScreen)
                         && !Theme.shortcutSequenceUsesArrowKey(modelData.shortcut)
                         // Escape belongs to the open dialog: this shortcut ran first and no dialog ever closed with it.
                         && !(modelData.id === "clearSelection" && window.overlayModalCount > 0
                              && window.openPopups.length === 0)
                onActivated: window.dispatchAction(modelData.id)
            }
        }
    }

    // There is no menu bar and no help overlay, so the only route to the shortcut
    // list was an unlabelled icon in a vertical rail that can itself be scrolled out
    // of view on a short window. F1 is the conventional way in and reuses the tab
    // that already exists.
    Shortcut {
        sequence: "F1"
        context: Qt.ApplicationShortcut
        enabled: !window.showStartScreen
        onActivated: {
            if (window.previewFullscreen)
                window.togglePreviewFullscreen()
            assetsPanel.showTab("shortcuts")
        }
    }

    // Arrow-key actions (frame step, 1s/10s jump, Alt-nudge, Alt cut-point)
    // are handled here rather than as ApplicationShortcut. The focused item
    // sees the key first — text fields keep their cursor, overlay handles keep
    // their nudge — and only an unaccepted arrow bubbles up. ApplicationShortcut
    // matching for Left/Right is also a no-op on several Wayland compositors
    // (Hyprland / Omarchy), which is what made the keys look completely dead.
    FocusScope {
        id: editorScope
        anchors.fill: parent
        anchors.leftMargin: window._safeMargin("left")
        anchors.topMargin: window._safeMargin("top")
        anchors.rightMargin: window._safeMargin("right")
        anchors.bottomMargin: window._safeMargin("bottom")
        enabled: !window.showStartScreen
        focus: true
        Keys.onPressed: function(event) {
            // Enter on a picked layer renames it, as in After Effects (0.30). Only an Enter no field
            // took gets here.
            // A field that confirms its text on Enter but lets the key go on (the colour's hex) is no
            // layer to rename (0.30 tests).
            const fieldFocused = !!window.activeFocusItem && window.activeFocusItem.cursorPosition !== undefined
            // Nor while a menu or popup is open: Enter is its item's (0.30 Academy: Enter on «Extrusion» in
            // Add layer opened Rename clip instead).
            let popupOpen = false
            const overlay = editorScope.Overlay.overlay
            for (let i = 0; overlay && i < overlay.children.length && !popupOpen; ++i)
                popupOpen = overlay.children[i].visible && overlay.children[i].width > 0
            if ((event.key === Qt.Key_Return || event.key === Qt.Key_Enter) && !fieldFocused && !popupOpen
                    && (event.modifiers & ~Qt.KeypadModifier) === Qt.NoModifier
                    && timelinePanel.visible && EditorState.selectedTrack >= 0 && EditorState.selectedClip >= 0) {
                timelinePanel.requestRenameClip(EditorState.selectedTrack, EditorState.selectedClip)
                event.accepted = true
                return
            }
            const id = EditorState.actionForArrowChord(event.key, event.modifiers)
            if (id === "")
                return
            window.dispatchAction(id)
            event.accepted = true
        }

    Column {
        anchors.fill: parent
        spacing: 0
        // The start screen sits on top of this document rather than replacing it (see
        // the StartScreen instance below), so without this the editor underneath was
        // still fully live — clickable through any gap and, worse, still reachable by
        // keyboard even though nothing of it is visible. Disabling blocks mouse input
        // and keyboard focus for the whole subtree, not just the pointer.
        enabled: !window.showStartScreen

        EditorHeader {
            id: editorHeader
            width: parent.width
            visible: !window.previewFullscreen
            onDownloadsRequested: downloadsWindowLoader.ensure().show()
            onStockRequested: window.showAssetsTab("market")
            onAccountRequested: window.openAccount()
            stockActive: assetsPanel.currentTabId === "market"
        }

        Item {
            width: parent.width
            // Clamped so the editor body never takes a negative height while the
            // window is being resized toward its minimum.
            height: Math.max(0, parent.height
                                - (window.previewFullscreen ? 0 : Theme.headerHeight))

            // The workspace (0.26): the panels laid out as the chosen workspace's tree says. The
            // panels themselves live below, in a hidden stash, and are only re-parented.
            WorkspaceView {
                id: workspaceView
                anchors.fill: parent
                anchors.margins: Theme.pagePadding
                anchors.topMargin: 0
                visible: !window.previewFullscreen
                arranging: window.arrangingPanels
                tree: window.workspaceTree
                panels: ({ "assets": assetsPanel, "preview": previewPanel, "properties": propertiesPanel,
                           "timeline": timelinePanel })
                onLayoutEdited: tree => workspaces.edit(window.workspaceLayout, tree)
            }

            // Fullscreen preview: the preview alone, edge to edge.
            Item {
                id: fullscreenHost
                anchors.fill: parent
                visible: window.previewFullscreen
            }
            Connections {
                target: window
                function onPreviewFullscreenChanged() {
                    if (window.previewFullscreen) {
                        previewPanel.parent = fullscreenHost
                        previewPanel.anchors.fill = fullscreenHost
                    } else {
                        workspaceView.build()
                    }
                }
            }

            Item {
                id: panelStash
                visible: false

                AssetsPanel {
                    id: assetsPanel
                }

                PreviewPanel {
                    id: previewPanel
                    previewFullscreen: window.previewFullscreen
                    onFullscreenRequested: window.togglePreviewFullscreen()
                }

                PropertiesPanel {
                    id: propertiesPanel
                    // Empty-state browse CTAs jump the assets panel to the
                    // matching library tab.
                    onBrowseEffectsRequested: assetsPanel.showTab("effects")
                    onBrowseAudioEffectsRequested: assetsPanel.showTab("sounds")
                }

                TimelinePanel {
                    id: timelinePanel
                    keyframesTab: propertiesPanel.keyframesTab
                }
            }
        }
    }
    }

    // Startup only: replaces a fresh empty project when "Reopen last project on
    // startup" is off, so the choice of what to work on is the user's rather than
    // defaulting to blank. Declared last (after the editor Column) so it draws over
    // the already-empty document sitting underneath it.
    Loader {
        anchors.fill: parent
        anchors.leftMargin: window._safeMargin("left")
        anchors.topMargin: window._safeMargin("top")
        anchors.rightMargin: window._safeMargin("right")
        anchors.bottomMargin: window._safeMargin("bottom")
        active: window.showStartScreen
        sourceComponent: Component {
            StartScreen {
                samplesForced: window.samplesForced
                onSamplesHidden: window.samplesForced = false
                // Delegate to the same functions Ctrl+N / Ctrl+O / the header's Projects menu
                // use, so there is exactly one place that gates on unsaved changes and decides
                // when the screen is allowed to disappear.
                onNewProjectRequested: window.requestNewProjectWithSetup(0, 0, "")
                onNewProjectWithSetupRequested: (w, h, tabId) => window.requestNewProjectWithSetup(w, h, tabId)
                onOpenProjectRequested: window.requestOpenProjectDialog()
                onOpenRecentRequested: (path) => window.requestOpenRecentProject(path)
                onSampleRequested: (id) => window.requestOpenSample(id)
                onCreateWithClaudeRequested: createWithClaudeLoader.ensure().openDialog()
            }
        }
    }

    // The example's three steps (0.27): shown when "Try an example" opens it, closed with Got it.
    property bool sampleGuideVisible: false
    property var sampleGuideSteps: []
    Connections {
        target: EditorState.projectFile
        function onSampleOpened(steps) {
            window.sampleGuideSteps = steps && steps.length > 0 ? steps
                : [qsTr("Click a clip on the timeline to change it on the right."),
                   qsTr("Move the playhead and press S to split a clip."),
                   qsTr("Press Export (top right) to save your video.")]
            window.sampleGuideVisible = true
        }
    }
    Rectangle {
        id: sampleGuide
        visible: window.sampleGuideVisible && !window.showStartScreen
        z: 50
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.margins: 24
        width: 320
        height: guideColumn.implicitHeight + 32
        radius: Theme.radiusLg
        color: Theme.panelBackground
        border.width: 2
        border.color: Theme.primary

        Column {
            id: guideColumn
            x: 16
            y: 16
            width: parent.width - 32
            spacing: 10
            Text {
                width: parent.width
                text: qsTr("Your example is ready. Try this:")
                color: Theme.panelForeground
                font.family: Theme.fontFamily
                font.pixelSize: 15
                font.weight: Font.DemiBold
                wrapMode: Text.WordWrap
            }
            Repeater {
                model: window.sampleGuideSteps
                Row {
                    required property int index
                    required property string modelData
                    width: guideColumn.width
                    spacing: 10
                    Rectangle {
                        width: 24
                        height: 24
                        radius: 12
                        color: Theme.primary
                        Text {
                            anchors.centerIn: parent
                            text: index + 1
                            color: Theme.primaryForeground
                            font.family: Theme.fontFamily
                            font.pixelSize: 13
                            font.weight: Font.Bold
                        }
                    }
                    Text {
                        width: parent.width - 34
                        anchors.verticalCenter: parent.verticalCenter
                        text: modelData
                        wrapMode: Text.WordWrap
                        color: Theme.panelForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeSm
                    }
                }
            }
            ThemedButton {
                anchors.right: parent.right
                text: qsTr("Got it")
                variant: "primary"
                onClicked: window.sampleGuideVisible = false
            }
        }
    }

    // Android's stand-in for MediaPreviewWindow: filling the window, over the editor.
    Item {
        anchors.fill: parent
        z: 10
        visible: window.mediaPreviewPage !== null

        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
        }

        Loader {
            id: androidMediaPreviewLoader
            anchors.fill: parent
            active: false
            sourceComponent: Component {
                AndroidMediaPreview {
                    onClosed: {
                        window.mediaPreviewPage = null
                        Qt.callLater(function () { androidMediaPreviewLoader.active = false })
                    }
                }
            }
        }
    }

    // Under the Overlay, over the page. Overlay popups stay interactive; the editor cannot.
    MouseArea {
        id: overlayInputGuard
        anchors.fill: parent
        z: 11
        visible: Theme.touchInput && window.overlayModalCount > 0
        acceptedButtons: Qt.AllButtons
        hoverEnabled: true
        preventStealing: true
        onPressed: (mouse) => { mouse.accepted = true }
        onWheel: (wheel) => { wheel.accepted = true }

        readonly property int _stealHandlers: PointerHandler.CanTakeOverFromHandlersOfSameType
                                            | PointerHandler.CanTakeOverFromHandlersOfDifferentType

        TapHandler {
            acceptedButtons: Qt.AllButtons
            grabPermissions: overlayInputGuard._stealHandlers
        }

        PinchHandler {
            target: null
            grabPermissions: overlayInputGuard._stealHandlers
        }

        DragHandler {
            target: null
            grabPermissions: overlayInputGuard._stealHandlers
        }
    }

    // Desktop has no sheet to step aside, so the drop target is live from the lift.
    Connections {
        target: TouchDrag
        function onActiveChanged() {
            if (TouchDrag.active)
                TouchDrag.clearOfSource = true
        }
    }

    TouchDragGhost {
        visible: TouchDrag.active
        z: 10000
    }

    // A lower third going into an empty timeline (0.30, Jorge): the video's shape is chosen here, Short or a
    // normal video, and the lower third is fitted to it.
    ThemedDialog {
        id: templateFormatDialog
        property string templateId: ""
        title: qsTr("What is the video for?")
        preferredWidth: 420
        showAccept: false
        rejectText: qsTr("Cancel")
        contentItem: Column {
            spacing: Theme.spacingMd
            width: templateFormatDialog.availableWidth
            ThemedLabel {
                width: parent.width
                wrapMode: Text.WordWrap
                text: qsTr("The template is fitted to the shape of your video.")
            }
            Row {
                spacing: Theme.spacingMd
                width: parent.width
                ThemedButton {
                    width: (parent.width - Theme.spacingMd) / 2
                    text: qsTr("Short (vertical 9:16)")
                    glyph: Theme.icons.smartphone
                    variant: "primary"
                    onClicked: {
                        const id = templateFormatDialog.templateId
                        templateFormatDialog.close()
                        EditorState.insertSceneTemplateAs(id, "short")
                    }
                }
                ThemedButton {
                    width: (parent.width - Theme.spacingMd) / 2
                    text: qsTr("Video (horizontal 16:9)")
                    glyph: Theme.icons.monitor
                    variant: "secondary"
                    onClicked: {
                        const id = templateFormatDialog.templateId
                        templateFormatDialog.close()
                        EditorState.insertSceneTemplateAs(id, "video")
                    }
                }
            }
        }
    }
    Connections {
        target: EditorState
        function onTemplateFormatRequested(templateId, name) {
            templateFormatDialog.templateId = templateId
            templateFormatDialog.open()
        }
    }

    // Notification host — above all panels, so any message lands in one place.
    ToastHost { lift: agentStrip.visible ? agentStrip.height + Theme.spacingLg : 0 }
}
