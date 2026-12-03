import QtQuick
import QtQuick.Controls.Basic
import QtMultimedia
import Drift
import ".."

// Stock footage, photos and audio for the active Market type. The query comes from the
// Market field above; Enter there calls submitQuery(). Sources are a quiet line of names
// rather than a dropdown, led by "All" (every source with no download limit, searched
// together). Results take the shape of the medium: 16:9 tiles for video, justified rows at
// each photo's own aspect for photos, and a list with inline playback for audio.
Item {
    id: root

    property string query: ""
    property bool compact: Theme.compact
    property var filterValues: ({})
    property bool filtersExpanded: false
    property bool lastRequestWasResolve: false
    // What was actually sent, so "No results for X" only speaks for a query that ran.
    property string submittedQuery: ""
    property var detailItem: ({})
    property bool detailShown: false
    // Another category or filter picked while an item was open: the list it asked for, not the old item's page
    // (window QA, 0.32.3: VFX › Tercios showed «Letras azules» until the back arrow). A new type already closes it.
    onFilterValuesChanged: detailShown = false
    // Our own kinds as [{id, label}], in the chips' order: past the end of one, the wheel opens
    // the next (CategoryScrollOn).
    property var categories: []

    signal categoryActivated(string categoryId)

    // On the desktop the panel's tree lists the active kind's categories under it (0.30, Jorge: the chips
    // row had to be slid sideways to see them all); the row then stays hidden.
    property bool chipsInTree: false
    readonly property var categoryChips: root.categoryFilter && Market.canSearch && !root.allTypes
                                         ? [{ id: "", label: qsTr("All") }].concat(root.categoryFilter.options) : []
    readonly property string activeCategoryChip: root.filterValues.category || ""
    function chooseCategoryChip(id) {
        root.setFilter("category", id)
    }

    readonly property real sidePadding: compact ? Theme.androidPagePadding : Theme.pagePadding
    readonly property int activeFilterCount: Object.keys(filterValues).length
    // What the grids show: Market.items, copied here so a next page can be appended without the
    // view jumping back to the top (a bound model is reset on every change, and loading more at
    // the bottom of the list then threw the user back to its start).
    property var shownItems: []

    // Stock › Templates › My templates (0.32.2, Jorge): the templates this account used can be deleted, one by one
    // (trash on hover, right-click), several (Select) or all, after a confirmation. Only in this list, nowhere else
    // in Stock. EditorState.deleteSceneTemplates deletes them from this computer and takes them off the list.
    readonly property bool mineTemplates: root.templates && (root.filterValues.category || "") === "mine"
    property bool selecting: false
    property var selectedIds: []
    property var pendingDeleteIds: []
    onMineTemplatesChanged: {
        if (!root.mineTemplates)
            root.selecting = false
        root.showItems()
    }
    // The templates saved here with «Save as my template» are the user's too: first in My templates, as cards of
    // the same shape as Stock's ("local:template:<id>"), used and deleted from here like them.
    function localMine() {
        return EditorState.sceneTemplates().filter(t => t.mine === true).map(t => ({
            "id": "local:template:" + t.id, "local": true, "type": "template", "title": t.name,
            "thumb_url": t.thumbnail || "", "preview_url": t.preview || "",
            "width": t.width, "height": t.height, "duration_ms": Math.round((t.durationSec || 0) * 1000)
        }))
    }
    function templateIdOf(itemId) {
        const local = "local:template:"
        return itemId.indexOf(local) === 0 ? itemId.substring(local.length) : Market.sceneTemplateIdForItem(itemId)
    }
    Connections {
        target: EditorState
        function onSceneTemplatesChanged() {
            if (root.mineTemplates)
                root.showItems()
        }
    }
    onSelectingChanged: if (!root.selecting) root.selectedIds = []
    function isSelected(itemId) { return root.selectedIds.indexOf(itemId) >= 0 }
    function toggleSelected(itemId) {
        const next = root.selectedIds.slice()
        const at = next.indexOf(itemId)
        if (at >= 0)
            next.splice(at, 1)
        else
            next.push(itemId)
        root.selectedIds = next
    }
    function askDelete(itemIds) {
        if (itemIds.length === 0)
            return
        root.pendingDeleteIds = itemIds
        confirmDelete.open()
    }

    ThemedDialog {
        id: confirmDelete
        title: root.pendingDeleteIds.length === 1 ? qsTranslate("SceneTemplateBrowser", "Delete this template?")
                                                  : qsTranslate("SceneTemplateBrowser", "Delete %n templates?", "",
                                                                root.pendingDeleteIds.length)
        acceptText: qsTranslate("SceneTemplateBrowser", "Delete")
        acceptVariant: "destructive"
        preferredWidth: Theme.dialogWidthSm
        // Enter must not commit a destructive action.
        acceptOnReturn: false

        contentItem: ThemedLabel {
            width: parent ? parent.width : Theme.dialogWidthSm
            wrapMode: Text.WordWrap
            size: "sm"
            text: qsTranslate("SceneTemplateBrowser", "%n template(s) will be deleted from this computer. This cannot be undone. The ones from Stock can be downloaded again from Stock.",
                              "", root.pendingDeleteIds.length)
        }

        onAccepted: {
            EditorState.deleteSceneTemplates(root.pendingDeleteIds.map(id => root.templateIdOf(id)))
            root.pendingDeleteIds = []
            root.selecting = false
        }
        onRejected: root.pendingDeleteIds = []
    }
    function showItems() {
        const before = root.shownItems
        const next = root.mineTemplates ? root.localMine().concat(Market.items) : Market.items
        // A longer page of the same list, or the same list read again (a favourite, a use count): stay put.
        const appended = before.length > 0 && next.length >= before.length && next[0].id === before[0].id
        const view = !appended ? null
                   : audioList.visible ? audioList : justified.visible ? justified : grid.visible ? grid : null
        const y = view ? view.contentY : 0
        root.shownItems = next
        if (view) {
            view.forceLayout()
            view.contentY = y
        } else {
            // A new list (another category, from the tree or the wheel) starts at its top (0.30.1: the
            // wheel landed it part way down, the first cards' names showing above).
            // Hidden while the page loads, so every view, and once it has laid the new cards out.
            const toTop = () => {
                for (const v of [audioList, justified, grid]) {
                    if (!v)
                        continue
                    // A wheel flick still running from the list before carried the new one down (0.30.1).
                    v.cancelFlick()
                    v.forceLayout()
                    v.positionViewAtBeginning()
                    v.contentY = v.originY - v.topMargin
                }
            }
            toTop()
            Qt.callLater(toTop)
        }
    }
    // Our own catalogues sort by category; it is shown as a row of chips, not only behind Filters.
    readonly property var categoryFilter: {
        const f = Market.filters.find(f => f.id === "category" && f.type === "enum")
        return f && (f.options || []).length > 1 ? f : null
    }
    // Text styles open on Trending, the titles people are using now (Jorge, 2026-10-21).
    function applyDefaultCategory() {
        if (Market.activeTypeId !== "text-style" || root.filterValues.category || !root.categoryFilter)
            return
        if (root.categoryFilter.options.some(o => o.id === "tendencias"))
            root.filterValues = Object.assign({}, root.filterValues, { category: "tendencias" })
    }
    readonly property string mediaKind: {
        const types = Market.types
        for (let i = 0; i < types.length; ++i) {
            if (types[i].id === Market.activeTypeId)
                return types[i].media_kind || types[i].id
        }
        return ""
    }
    // Stock › Templates: phone-shaped cards, and "Use" instead of a download.
    readonly property bool templates: mediaKind === "template"
    // Stock › Animaciones: our own Lottie stickers, square cards.
    readonly property bool animations: mediaKind === "animation"
    // Stock › All: every kind of our own at once. With nothing searched it shows the home
    // shelves instead of a grid.
    readonly property bool allTypes: Market.activeTypeId === "all"
    readonly property bool showHome: allTypes && query.trim().length === 0 && submittedQuery.trim().length === 0
    // The tile height over its width for one item, from its own size: 9:16 stories, 16:9
    // overlays, square stickers and sounds.
    function aspectOf(item) {
        const kind = item.media_kind || item.type || ""
        if (kind === "audio" || kind === "music" || kind === "sound")
            return 1
        const w = Number(item.width || 0), h = Number(item.height || 0)
        if (w > 0 && h > 0)
            return Math.max(0.5, Math.min(2, h / w))
        if (item.orientation === "vertical") return 16 / 9
        if (item.orientation === "horizontal") return 9 / 16
        if (item.orientation === "square") return 1
        return templates ? 16 / 9 : (animations ? 1 : 9 / 16)
    }
    // The grid's cell: the shape most results share; the others are fitted into it at their own
    // shape. (The tallest shape left the wide cards of the YouTube kit, mostly 16:9 with a few
    // Shorts, at the bottom of tall empty boxes.)
    readonly property real tileAspect: {
        const items = Market.items
        if (items.length === 0)
            return templates ? 16 / 9 : (animations ? 1 : 9 / 16)
        const counts = {}
        let best = 0, bestCount = 0
        for (let i = 0; i < items.length; ++i) {
            const a = Math.round(aspectOf(items[i]) * 100) / 100
            counts[a] = (counts[a] || 0) + 1
            if (counts[a] > bestCount || (counts[a] === bestCount && a > best)) {
                best = a
                bestCount = counts[a]
            }
        }
        return Math.min(best, 16 / 9)
    }
    function usesText(n) {
        n = Number(n || 0)
        if (n <= 0)
            return ""
        return n === 1 ? qsTr("Used once") : qsTr("Used %1 times").arg(Market.compactCount(n))
    }
    readonly property bool queryIsLink: Market.canResolve && /^(https?:\/\/|www\.)\S+$/i.test(query)
    readonly property var linkSource: {
        const q = query.toLowerCase()
        if (/youtu\.?be/.test(q)) return { label: "YouTube", glyph: Theme.icons.brandYoutube }
        if (q.indexOf("instagram.") >= 0) return { label: "Instagram", glyph: Theme.icons.brandInstagram }
        if (q.indexOf("facebook.") >= 0 || q.indexOf("fb.watch") >= 0) return { label: "Facebook", glyph: Theme.icons.brandFacebook }
        if (q.indexOf("tiktok.") >= 0) return { label: "TikTok", glyph: Theme.icons.brandTiktok }
        if (/(^|\/\/|\.)(x|twitter)\.com/.test(q)) return { label: "X", glyph: Theme.icons.brandX }
        return { label: "", glyph: Theme.icons.linkTwo }
    }

    function runSearch() {
        if (!Market.configured || !Market.activeTypeId || !Market.activeProviderId || !Market.canSearch)
            return
        // All, with nothing typed: the home shelves, not a grid of everything.
        if (allTypes && query.trim().length === 0) {
            submittedQuery = ""
            if (Market.home.length === 0 && !Market.homeLoading)
                Market.refreshHome()
            return
        }
        lastRequestWasResolve = false
        submittedQuery = query
        Market.search(query, filterValues)
    }

    function runResolve() {
        if (!query)
            return
        lastRequestWasResolve = true
        submittedQuery = query
        Market.resolveUrl(query)
    }

    function submitQuery() {
        if (queryIsLink)
            runResolve()
        else if (Market.canSearch)
            runSearch()
    }

    function setFilter(id, value, rerun) {
        const next = Object.assign({}, filterValues)
        if (value === undefined || value === null || value === "" || value === false)
            delete next[id]
        else
            next[id] = value === true ? "1" : String(value)
        filterValues = next
        if (rerun !== false)
            searchDebounce.restart()
    }

    function openDetail(item) {
        detailItem = item
        detailShown = true
    }

    function handleBack() {
        if (detailShown) {
            detailShown = false
            return true
        }
        return false
    }

    // Asks for a folder once, then keeps using it; the detail view offers "Change".
    function download(item) {
        if (!item.id || item.downloadable === false)
            return
        if (Market.sceneTemplateIdForItem(item.id) !== "") {
            Market.useSceneTemplate(item.id, item.title || "")
            return
        }
        const title = item.title || ""
        const kind = item.media_kind || item.type || ""
        // A LUT, look, text style or animation, transition, effect or shape installs where the editor
        // keeps it: no folder to ask for.
        const delivery = Market.deliveryForItem(item)
        if (["lut", "effect-preset", "text-style", "text-animation", "transition", "shape", "effect"].indexOf(delivery) >= 0) {
            Market.download(item.id, "", "", title, kind)
            return
        }
        if (!FileDialogs.supportsDirectoryPicker()) {
            Market.download(item.id, "", "", title, kind)
            return
        }
        let dir = Market.lastDownloadDir
        if (!dir || dir.toString() === "") {
            dir = FileDialogs.openDirectory(qsTr("Save downloads to"), "")
            if (!dir || dir.toString() === "")
                return
            Market.lastDownloadDir = dir
        }
        Market.download(item.id, "", dir, title, kind)
    }

    function changeFolder() {
        const dir = FileDialogs.openDirectory(qsTr("Save downloads to"), Market.lastDownloadDir)
        if (dir && dir.toString() !== "")
            Market.lastDownloadDir = dir
    }

    onVisibleChanged: ensureResults()
    Component.onCompleted: {
        shownItems = Market.items
        ensureResults()
    }
    function ensureResults() {
        if (!visible || !Market.configured || !Market.consented)
            return
        if (Market.types.length === 0 && !Market.catalogLoading)
            Market.refreshCatalog()
        else if (Market.canSearch && Market.items.length === 0 && !Market.searching)
            searchDebounce.restart()
    }

    // Clearing the field on All goes back to the home shelves.
    onQueryChanged: {
        if (allTypes && query.trim().length === 0)
            submittedQuery = ""
    }

    StockRequestsDialog {
        id: requestsDialog
    }

    Connections {
        target: Market
        function onActiveProviderIdChanged() {
            root.filterValues = ({})
            root.applyDefaultCategory()
            root.filtersExpanded = false
            root.detailShown = false
            if (Market.canSearch && Market.items.length === 0)
                searchDebounce.restart()
        }
        function onActiveTypeIdChanged() {
            root.detailShown = false
            audioPlayer.stop()
            audioPlayer.hoverStarted = false
        }
        function onCatalogChanged() {
            if (root.visible && Market.canSearch && Market.items.length === 0 && !Market.searching)
                searchDebounce.restart()
        }
        // A link resolves to one item; open it straight away rather than showing a grid of one.
        function onItemsChanged() {
            root.showItems()
            if (root.lastRequestWasResolve && Market.items.length === 1)
                root.openDetail(Market.items[0])
        }
    }

    // Defers the one-shot search that a source switch, filter click or first showing kicks off,
    // so several landing together cost one request.
    Timer {
        id: searchDebounce
        interval: 280
        onTriggered: root.runSearch()
    }

    MediaPlayer {
        id: audioPlayer
        property string itemId: ""
        // Started by hovering a row rather than by its play button: leaving the row stops it.
        property bool hoverStarted: false
        audioOutput: AudioOutput {}
    }

    // Hovering an audio row plays its preview after a moment, like a video tile does.
    Timer {
        id: hoverPreview
        property var item: null
        interval: 350
        onTriggered: {
            if (!item || !item.preview_url || root.compact)
                return
            if (audioPlayer.itemId === item.id && audioPlayer.playbackState === MediaPlayer.PlayingState)
                return
            audioPlayer.itemId = item.id
            audioPlayer.source = item.preview_url
            audioPlayer.hoverStarted = true
            audioPlayer.play()
        }
    }

    Column {
        id: header
        width: parent.width
        spacing: Theme.spacingMd
        topPadding: Theme.spacingSm

        // Sources. "All" first when there is more than one unmetered source.
        Item {
            x: root.sidePadding
            width: parent.width - root.sidePadding * 2
            readonly property bool showSources: !root.templates && (Market.canSearchAll || Market.providers.length > 1)
            readonly property bool showFilters: Market.filters.length > 0 && Market.canSearch
            height: Math.max(showSources ? sourceFlick.height : 0,
                             root.templates ? templateButtons.height : 0, showFilters ? filterButton.height : 0)
            // The one source's name («Flip Studio») said nothing and took a row (Jorge, 0.30). Not from the
            // children's `visible`: a child of a hidden item reads hidden, so the row never came back.
            visible: showSources || root.templates || showFilters

            // Templates: «Use with my photos» and «Ask for a template» on one line, beside the filters, where
            // the source's name was; what each does is in its tooltip (Jorge, 0.30: the notes took the room).
            Row {
                id: templateButtons
                visible: root.templates
                anchors.left: parent.left
                anchors.right: parent.showFilters ? filterButton.left : parent.right
                anchors.rightMargin: parent.showFilters ? Theme.spacingSm : 0
                anchors.verticalCenter: parent.verticalCenter
                spacing: Theme.spacingSm
                readonly property real half: (width - spacing) / 2

                ThemedButton {
                    width: Math.min(implicitWidth, templateButtons.half)
                    leftPadding: Theme.spacingMd
                    rightPadding: Theme.spacingMd
                    variant: "secondary"
                    glyph: Theme.icons.image
                    text: qsTr("Use with my photos…")
                    tooltip: qsTr("Have your photos already? Choose them and Flip suggests the templates that fit.")
                    onClicked: {
                        const urls = FileDialogs.openFiles(qsTr("Choose photos and videos"), [AssetLibrary.mediaNameFilter()])
                        const chosen = urls.filter(u => u.toString().length > 0)
                        if (chosen.length > 0)
                            EditorState.requestTemplatePicker("photos", "", chosen)
                    }
                }
                ThemedButton {
                    width: Math.min(implicitWidth, templateButtons.half)
                    leftPadding: Theme.spacingMd
                    rightPadding: Theme.spacingMd
                    variant: "secondary"
                    glyph: Theme.icons.plus
                    text: qsTr("Ask for a template")
                    tooltip: qsTr("Missing a template? Ask for it, or vote for other people’s ideas.")
                    onClicked: requestsDialog.openFor(Market.activeTypeId)
                }
            }

            Flickable {
                id: sourceFlick
                visible: parent.showSources
                anchors.left: parent.left
                anchors.right: parent.showFilters ? filterButton.left : parent.right
                anchors.verticalCenter: parent.verticalCenter
                height: sourceRow.height
                contentWidth: sourceRow.width
                flickableDirection: Flickable.HorizontalFlick
                boundsBehavior: Flickable.StopAtBounds
                clip: true

                Row {
                    id: sourceRow
                    spacing: Theme.spacingXl

                    Repeater {
                        model: (Market.canSearchAll ? [{ id: "*", label: qsTr("All") }] : []).concat(Market.providers)
                        delegate: Text {
                            required property var modelData
                            readonly property bool active: Market.activeProviderId === modelData.id
                            readonly property var q: modelData.quota
                            height: Theme.touchUi ? Theme.androidMinTouchTarget : Theme.controlHeightSm
                            verticalAlignment: Text.AlignVCenter
                            text: q && q.remaining !== undefined
                                  ? qsTr("%1 (%2 left)").arg(modelData.label).arg(q.remaining)
                                  : modelData.label
                            color: active || sourceHover.hovered ? Theme.panelForeground : Theme.mutedForeground
                            font.family: Theme.fontFamily
                            font.pixelSize: Theme.fontSizeSm
                            font.weight: active ? Font.DemiBold : Font.Normal
                            Accessible.role: Accessible.RadioButton
                            Accessible.checked: active
                            Accessible.name: text
                            HoverHandler { id: sourceHover; cursorShape: Qt.PointingHandCursor }
                            TapHandler { onTapped: Market.activeProviderId = modelData.id }
                        }
                    }
                }
            }

            IconButton {
                id: filterButton
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                visible: parent.showFilters
                glyph: Theme.icons.sliders
                active: root.filtersExpanded
                tooltip: root.activeFilterCount > 0
                         ? qsTr("Filters — %n applied", "", root.activeFilterCount)
                         : qsTr("Filters")
                onClicked: root.filtersExpanded = !root.filtersExpanded

                // The row collapses, so an applied filter needs a mark that it is narrowing results.
                Rectangle {
                    visible: root.activeFilterCount > 0
                    anchors.right: parent.right
                    anchors.top: parent.top
                    width: Theme.spacingXl
                    height: width
                    radius: width / 2
                    color: Theme.primary
                    Text {
                        anchors.centerIn: parent
                        text: String(root.activeFilterCount)
                        color: Theme.primaryForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeXs
                    }
                }
            }
        }

        // Categories of our own catalogue: "All", then each one ("Trending", "Subtitles"…).
        Flickable {
            x: root.sidePadding
            width: parent.width - root.sidePadding * 2
            height: categoryRow.height
            visible: !!root.categoryFilter && Market.canSearch && !root.allTypes && !root.chipsInTree
            contentWidth: categoryRow.width
            flickableDirection: Flickable.HorizontalFlick
            boundsBehavior: Flickable.StopAtBounds
            clip: true

            Row {
                id: categoryRow
                spacing: Theme.spacingSm
                Repeater {
                    model: root.categoryFilter
                           ? [{ id: "", label: qsTr("All") }].concat(root.categoryFilter.options) : []
                    delegate: ThemedChip {
                        required property var modelData
                        text: modelData.label
                        variant: "outline"
                        selected: (root.filterValues.category || "") === modelData.id
                        onClicked: root.setFilter("category", modelData.id)
                    }
                }
            }
        }

        // My templates: Select, Delete selected (N), Delete all.
        Flow {
            x: root.sidePadding
            width: parent.width - root.sidePadding * 2
            spacing: Theme.spacingSm
            visible: root.mineTemplates && root.shownItems.length > 0

            ThemedButton {
                variant: "ghost"
                glyph: root.selecting ? Theme.icons.x : Theme.icons.check
                text: root.selecting ? qsTranslate("SceneTemplateBrowser", "Cancel")
                                     : qsTranslate("SceneTemplateBrowser", "Select")
                tooltip: qsTranslate("SceneTemplateBrowser", "Pick several templates to delete them")
                onClicked: root.selecting = !root.selecting
            }
            ThemedButton {
                visible: root.selecting
                enabled: root.selectedIds.length > 0
                variant: "destructive"
                glyph: Theme.icons.trash
                text: qsTranslate("SceneTemplateBrowser", "Delete selected (%1)").arg(root.selectedIds.length)
                onClicked: root.askDelete(root.selectedIds)
            }
            // Not while picking (0.32.3): in a narrow panel «Delete selected» pushed it onto a row of its own,
            // right where the first card had been, so the click meant for that card asked to delete them all.
            ThemedButton {
                visible: !root.selecting
                variant: "ghost"
                glyph: Theme.icons.trash
                text: qsTranslate("SceneTemplateBrowser", "Delete all")
                tooltip: qsTr("Delete every template of My templates from this computer and from the list")
                onClicked: root.askDelete(root.shownItems.map(item => item.id))
            }
        }

        Flow {
            x: root.sidePadding
            width: parent.width - root.sidePadding * 2
            spacing: Theme.spacingSm
            visible: Market.filters.length > 0 && Market.canSearch && root.filtersExpanded

            Repeater {
                model: Market.filters
                delegate: Item {
                    id: filterRoot
                    required property var modelData
                    width: filterLoader.width
                    height: filterLoader.height

                    Loader {
                        id: filterLoader
                        sourceComponent: filterRoot.modelData.type === "toggle" ? toggleFilter
                                         : (filterRoot.modelData.type === "text" ? textFilter : enumFilter)
                    }
                    Component {
                        id: enumFilter
                        ThemedComboBox {
                            readonly property var filter: filterRoot.modelData
                            textRole: "label"
                            valueRole: "id"
                            model: [{ id: "", label: filter.label }].concat(filter.options || [])
                            onActivated: {
                                if (currentIndex >= 0 && currentIndex < model.length)
                                    root.setFilter(filter.id, model[currentIndex].id)
                            }
                        }
                    }
                    Component {
                        id: toggleFilter
                        ThemedChip {
                            readonly property var filter: filterRoot.modelData
                            text: filter.label
                            selected: !!root.filterValues[filter.id]
                            variant: "outline"
                            onClicked: root.setFilter(filter.id, !selected)
                        }
                    }
                    Component {
                        id: textFilter
                        ThemedTextField {
                            readonly property var filter: filterRoot.modelData
                            width: 140
                            placeholderText: filter.label
                            onTextChanged: root.setFilter(filter.id, text.trim(), false)
                        }
                    }
                }
            }
        }

        // A pasted link becomes this card instead of a second button next to the field.
        Rectangle {
            x: root.sidePadding
            width: parent.width - root.sidePadding * 2
            height: Theme.touchUi ? Theme.androidMinTouchTarget + Theme.spacingLg : Theme.controlHeight * 1.6
            radius: Theme.radiusMd
            color: linkHover.hovered ? Theme.popoverHover : Theme.panelAccent
            visible: root.queryIsLink && !(root.lastRequestWasResolve && root.submittedQuery === root.query
                                           && (Market.searching || Market.items.length > 0))

            IconGlyph {
                id: linkGlyph
                anchors.left: parent.left
                anchors.leftMargin: Theme.spacingXl
                anchors.verticalCenter: parent.verticalCenter
                glyph: root.linkSource.glyph
                iconSize: Theme.iconSizeLg
                iconColor: Theme.panelForeground
            }
            Column {
                anchors.left: linkGlyph.right
                anchors.right: parent.right
                anchors.leftMargin: Theme.spacingLg
                anchors.rightMargin: Theme.spacingXl
                anchors.verticalCenter: parent.verticalCenter
                spacing: 2
                Text {
                    width: parent.width
                    text: root.linkSource.label.length > 0 ? qsTr("Get from %1").arg(root.linkSource.label)
                                                           : qsTr("Get from this link")
                    color: Theme.panelForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeSm
                    font.weight: Font.Medium
                    elide: Text.ElideRight
                }
                Text {
                    width: parent.width
                    text: root.query
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    elide: Text.ElideMiddle
                }
            }
            HoverHandler { id: linkHover; cursorShape: Qt.PointingHandCursor }
            TapHandler { onTapped: root.runResolve() }
        }
    }

    Item {
        id: results
        anchors.top: header.bottom
        anchors.topMargin: Theme.spacingMd
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom

        // Only once a kind has no more pages to load, and not over search results.
        CategoryScrollOn {
            anchors.fill: parent
            flickable: root.showHome ? home.flickable
                       : root.mediaKind === "audio" ? audioList
                       : root.mediaKind === "image" ? justified : grid
            // The open kind's own categories come first, one by one as their chips (0.31, Jorge: the
            // wheel jumped from Templates › Intros straight to Music); past the last, the next kind.
            readonly property bool stepsChips: root.categoryChips.length > 1
            categories: {
                const steps = []
                for (const kind of root.categories) {
                    if (stepsChips && kind.id === Market.activeTypeId) {
                        for (const chip of root.categoryChips)
                            steps.push({ id: "chip:" + chip.id, label: chip.label })
                    } else {
                        steps.push({ id: "kind:" + kind.id, label: kind.label })
                    }
                }
                return steps
            }
            activeCategory: stepsChips ? "chip:" + root.activeCategoryChip : "kind:" + Market.activeTypeId
            active: root.categories.length > 0 && !root.detailShown
                    && root.query.trim().length === 0 && root.submittedQuery.trim().length === 0
                    && (root.showHome || (!Market.hasMore && !Market.searching))
            onCategoryActivated: (categoryId) => {
                if (categoryId.startsWith("chip:"))
                    root.chooseCategoryChip(categoryId.slice(5))
                else
                    root.categoryActivated(categoryId.slice(5))
            }
        }

        StockHome {
            id: home
            anchors.fill: parent
            visible: root.showHome
            compact: root.compact
            onOpenRequested: (item) => root.openDetail(item)
            onAskRequested: requestsDialog.openFor("template")
        }

        EmptyState {
            anchors.centerIn: parent
            width: parent.width
            visible: Market.searching && Market.items.length === 0 && root.lastRequestWasResolve
            glyph: Theme.icons.spinner
            glyphSpinning: true
            compact: true
            title: qsTr("Looking up that link…")
        }

        Grid {
            anchors.fill: parent
            anchors.leftMargin: root.sidePadding
            visible: Market.searching && Market.items.length === 0 && !root.lastRequestWasResolve && !root.showHome
            columns: Math.max(1, Math.floor((width + Theme.assetCardGap) / (Theme.assetCardWidth + Theme.assetCardGap)))
            spacing: Theme.assetCardGap
            Repeater {
                model: 9
                delegate: SkeletonBox {
                    width: Theme.assetCardWidth
                    height: root.mediaKind === "audio" ? Theme.controlHeight : Theme.assetCardWidth * 9 / 16
                    animated: parent.visible
                }
            }
        }

        EmptyState {
            anchors.centerIn: parent
            width: parent.width
            visible: !Market.searching && Market.searchError.length > 0 && Market.items.length === 0 && !root.showHome
            glyph: Theme.icons.error
            compact: true
            title: root.lastRequestWasResolve ? qsTr("Couldn’t open that link") : qsTr("Search failed")
            hint: Market.searchError
            actionText: Market.searchErrorRetryable ? qsTr("Try again") : ""
            onActionTriggered: root.lastRequestWasResolve ? root.runResolve() : root.runSearch()
        }

        EmptyState {
            anchors.centerIn: parent
            width: parent.width
            visible: !Market.searching && Market.searchError.length === 0 && root.shownItems.length === 0
                     && !root.queryIsLink && !root.showHome
            // My templates with none left (all deleted, or none used yet): say what goes there, not «Search this source».
            readonly property bool emptyMine: root.mineTemplates && root.submittedQuery.length === 0
            glyph: emptyMine ? Theme.icons.layers : Market.canSearch ? Theme.icons.search : Theme.icons.linkTwo
            compact: true
            title: emptyMine ? qsTranslate("SceneTemplateBrowser", "No templates of yours yet")
                   : root.submittedQuery.length > 0
                   ? qsTr("No results for “%1”").arg(root.submittedQuery)
                   : (Market.canSearch ? qsTr("Search this source") : qsTr("Paste a link"))
            hint: emptyMine ? qsTranslate("SceneTemplateBrowser", "The Stock templates you use and the ones you save with «Save as my template» show up here.")
                  : root.submittedQuery.length > 0
                  ? qsTr("Try different words, another source, or clear a filter.")
                  : (Market.canSearch ? qsTr("Type above and press Enter.") : qsTr("Paste a page link above and press Enter."))
        }

        // Video and green screen: 16:9 tiles.
        GridView {
            id: grid
            readonly property int columnCount: Math.max(1, Math.round(width / (Theme.assetCardWidth * 1.3 + Theme.assetCardGap)))
            readonly property real tileWidth: Math.floor(width / columnCount) - Theme.assetCardGap
            anchors.fill: parent
            anchors.leftMargin: root.sidePadding
            anchors.rightMargin: root.sidePadding - Theme.assetCardGap
            visible: root.shownItems.length > 0 && root.mediaKind !== "audio" && root.mediaKind !== "image" && !root.showHome
            cellWidth: Math.floor(width / columnCount)
            cellHeight: tileWidth * root.tileAspect + Theme.fontSizeXs * 4 + Theme.assetCardGap
            cacheBuffer: Math.max(0, Math.round(height))
            clip: true
            model: visible ? root.shownItems : []
            ScrollBar.vertical: AppScrollBar { }
            activeFocusOnTab: true
            keyNavigationEnabled: true
            Keys.onReturnPressed: if (currentIndex >= 0) root.openDetail(Market.items[currentIndex])
            onAtYEndChanged: if (atYEnd && Market.hasMore && !Market.searching) Market.loadMore()

            delegate: Column {
                required property var modelData
                required property int index
                width: grid.tileWidth
                spacing: Theme.spacingXs

                // The cell's box, with the card at the item's own shape, bottom-aligned so the
                // titles of a row line up.
                Item {
                    width: parent.width
                    height: width * root.tileAspect

                    StockThumb {
                        readonly property real own: root.aspectOf(modelData)
                        readonly property real fit: Math.min(1, root.tileAspect / own)
                        width: Math.round(parent.width * fit)
                        height: Math.round(width * own)
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        item: modelData
                        compact: root.compact
                        current: grid.activeFocus && index === grid.currentIndex
                        // One saved here is not Stock's: no star, no flame (it is nobody's trend), and a click
                        // puts it on the timeline.
                        showFavorite: modelData.local !== true
                        showTrend: modelData.local !== true
                        onOpenRequested: {
                            grid.currentIndex = index
                            if (modelData.local === true)
                                EditorState.insertSceneTemplate(root.templateIdOf(modelData.id))
                            else
                                root.openDetail(modelData)
                        }

                        // My templates only: right-click, trash on hover, and the check of Select.
                        HoverHandler { id: mineHover; enabled: root.mineTemplates }
                        // A MouseArea for the right button only (above the card's own handlers): the left one
                        // still reaches the card.
                        MouseArea {
                            anchors.fill: parent
                            z: 3
                            enabled: root.mineTemplates
                            acceptedButtons: Qt.RightButton
                            onClicked: mineMenu.popup()
                        }
                        ThemedContextMenu {
                            id: mineMenu
                            ThemedMenuItem {
                                text: qsTranslate("SceneTemplateBrowser", "Delete template")
                                icon.name: Theme.icons.trash
                                onTriggered: root.askDelete([modelData.id])
                            }
                        }
                        // Select mode: a tap anywhere on the card picks it.
                        MouseArea {
                            anchors.fill: parent
                            z: 4
                            visible: root.mineTemplates && root.selecting
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.toggleSelected(modelData.id)
                        }
                        Rectangle {
                            anchors.left: parent.left
                            anchors.bottom: parent.bottom
                            anchors.margins: 6
                            z: 5
                            visible: root.mineTemplates && root.selecting
                            width: 26
                            height: 26
                            radius: 13
                            color: root.isSelected(modelData.id) ? Theme.primary : Qt.rgba(0, 0, 0, 0.6)
                            border.width: 2
                            border.color: "white"
                            IconGlyph {
                                anchors.centerIn: parent
                                visible: root.isSelected(modelData.id)
                                glyph: Theme.icons.check
                                iconSize: 15
                                iconColor: Theme.primaryForeground
                            }
                        }
                        Rectangle {
                            anchors.left: parent.left
                            anchors.bottom: parent.bottom
                            anchors.margins: 6
                            z: 5
                            visible: root.mineTemplates && !root.selecting
                                     && (mineHover.hovered || mineDelete.containsMouse)
                            width: 24
                            height: 24
                            radius: 12
                            color: mineDelete.containsMouse ? Theme.destructive : Qt.rgba(0, 0, 0, 0.62)
                            IconGlyph {
                                anchors.centerIn: parent
                                glyph: Theme.icons.trash
                                iconSize: 13
                                iconColor: "white"
                            }
                            ThemedToolTip {
                                visible: mineDelete.containsMouse
                                text: qsTranslate("SceneTemplateBrowser", "Delete template")
                            }
                            MouseArea {
                                id: mineDelete
                                anchors.fill: parent
                                hoverEnabled: true
                                cursorShape: Qt.PointingHandCursor
                                onClicked: root.askDelete([modelData.id])
                            }
                        }
                    }
                }
                Text {
                    width: parent.width
                    text: modelData.title || ""
                    color: Theme.panelForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    elide: Text.ElideRight
                    maximumLineCount: 1
                }
                Text {
                    width: parent.width
                    visible: text.length > 0
                    text: root.usesText(modelData.uses)
                    color: Theme.mutedForeground
                    font.family: Theme.fontFamily
                    font.pixelSize: Theme.fontSizeXs
                    elide: Text.ElideRight
                }
            }
        }

        // Photos: justified rows at each photo's own aspect, so a portrait shot is not cropped
        // to a landscape tile.
        ListView {
            id: justified
            readonly property real targetHeight: root.compact ? 120 : 96
            readonly property real gap: Theme.spacingSm
            readonly property var rows: {
                const items = root.shownItems
                const width = justified.width
                if (!visible || width <= 0)
                    return []
                const out = []
                let row = []
                let sum = 0
                for (let i = 0; i < items.length; ++i) {
                    const w = Number(items[i].width || 0), h = Number(items[i].height || 0)
                    const ar = w > 0 && h > 0 ? Math.min(3, Math.max(0.5, w / h)) : 1.5
                    row.push({ index: i, ar: ar })
                    sum += ar
                    if (sum * targetHeight + gap * (row.length - 1) >= width) {
                        const hh = (width - gap * (row.length - 1)) / sum
                        out.push({ h: hh, cells: row.map(c => ({ index: c.index, w: c.ar * hh })) })
                        row = []
                        sum = 0
                    }
                }
                // The last row keeps its natural size rather than being stretched to fill.
                if (row.length > 0)
                    out.push({ h: targetHeight, cells: row.map(c => ({ index: c.index, w: c.ar * targetHeight })) })
                return out
            }
            anchors.fill: parent
            anchors.leftMargin: root.sidePadding
            anchors.rightMargin: root.sidePadding
            visible: Market.items.length > 0 && root.mediaKind === "image" && !root.showHome
            model: rows
            spacing: gap
            clip: true
            cacheBuffer: Math.max(0, Math.round(height))
            ScrollBar.vertical: AppScrollBar { }
            onAtYEndChanged: if (atYEnd && Market.hasMore && !Market.searching) Market.loadMore()

            delegate: Row {
                required property var modelData
                spacing: justified.gap
                height: modelData.h

                Repeater {
                    model: modelData.cells
                    delegate: StockThumb {
                        required property var modelData
                        width: Math.floor(modelData.w)
                        height: parent.height
                        item: root.shownItems[modelData.index] || ({})
                        compact: root.compact
                        onOpenRequested: root.openDetail(item)
                    }
                }
            }
        }

        // Audio: rows with inline playback. A tile of a waveform-less thumbnail says nothing
        // about a sound.
        ListView {
            id: audioList
            anchors.fill: parent
            anchors.leftMargin: root.sidePadding
            anchors.rightMargin: root.sidePadding
            visible: Market.items.length > 0 && root.mediaKind === "audio" && !root.showHome
            model: visible ? root.shownItems : []
            clip: true
            ScrollBar.vertical: AppScrollBar { }
            onAtYEndChanged: if (atYEnd && Market.hasMore && !Market.searching) Market.loadMore()

            delegate: Rectangle {
                id: audioRow
                required property var modelData
                readonly property bool isPlaying: audioPlayer.itemId === modelData.id
                                                  && audioPlayer.playbackState === MediaPlayer.PlayingState
                readonly property var job: {
                    void Market.downloadsRevision
                    return Market.downloadInfo(modelData.id)
                }
                width: audioList.width
                height: Theme.touchUi ? Theme.androidMinTouchTarget + Theme.spacingLg : Theme.controlHeight + Theme.spacingLg
                radius: Theme.radiusSm
                color: rowHover.hovered ? Theme.popoverHover : "transparent"

                HoverHandler {
                    id: rowHover
                    cursorShape: Qt.PointingHandCursor
                    onHoveredChanged: {
                        if (hovered) {
                            hoverPreview.item = audioRow.modelData
                            hoverPreview.restart()
                            return
                        }
                        if (hoverPreview.item && hoverPreview.item.id === audioRow.modelData.id)
                            hoverPreview.stop()
                        if (audioPlayer.hoverStarted && audioPlayer.itemId === audioRow.modelData.id) {
                            audioPlayer.stop()
                            audioPlayer.hoverStarted = false
                        }
                    }
                }
                TapHandler { onTapped: root.openDetail(audioRow.modelData) }

                IconButton {
                    id: playButton
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    glyph: audioRow.isPlaying ? Theme.icons.pause : Theme.icons.play
                    enabled: !!audioRow.modelData.preview_url
                    tooltip: audioRow.isPlaying ? qsTr("Pause") : qsTr("Play preview")
                    onClicked: {
                        if (audioRow.isPlaying && !audioPlayer.hoverStarted) {
                            audioPlayer.pause()
                            return
                        }
                        // A click keeps playing what hovering started.
                        audioPlayer.hoverStarted = false
                        if (audioRow.isPlaying)
                            return
                        if (audioPlayer.itemId !== audioRow.modelData.id) {
                            audioPlayer.itemId = audioRow.modelData.id
                            audioPlayer.source = audioRow.modelData.preview_url
                        }
                        audioPlayer.play()
                    }
                }

                Column {
                    anchors.left: playButton.right
                    anchors.right: trailing.left
                    anchors.leftMargin: Theme.spacingMd
                    anchors.rightMargin: Theme.spacingMd
                    anchors.verticalCenter: parent.verticalCenter
                    spacing: 2
                    Text {
                        width: parent.width
                        text: audioRow.modelData.title || ""
                        color: Theme.panelForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeSm
                        elide: Text.ElideRight
                    }
                    Text {
                        width: parent.width
                        visible: text.length > 0
                        text: {
                            const parts = []
                            const by = audioRow.modelData.creator ? (audioRow.modelData.creator.name || "") : ""
                            if (by.length > 0)
                                parts.push(by)
                            const uses = root.usesText(audioRow.modelData.uses)
                            if (uses.length > 0)
                                parts.push(uses)
                            return parts.join(" · ")
                        }
                        color: Theme.mutedForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeXs
                        elide: Text.ElideRight
                    }
                    // Playback position of the row that is playing.
                    Rectangle {
                        width: parent.width
                        height: 2
                        radius: 1
                        color: Theme.panelMuted
                        visible: audioPlayer.itemId === audioRow.modelData.id && audioPlayer.duration > 0
                        Rectangle {
                            width: parent.width * Math.min(1, audioPlayer.position / Math.max(1, audioPlayer.duration))
                            height: parent.height
                            radius: 1
                            color: Theme.primary
                        }
                    }
                }

                Item {
                    id: trailing
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: Math.max(durationText.implicitWidth, ring.width)
                    height: parent.height

                    Text {
                        id: durationText
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        visible: !ring.visible
                        text: {
                            const n = Math.round(Number(audioRow.modelData.duration_ms || 0) / 1000)
                            return n > 0 ? Math.floor(n / 60) + ":" + (n % 60 < 10 ? "0" : "") + (n % 60) : ""
                        }
                        color: Theme.mutedForeground
                        font.family: Theme.fontFamily
                        font.pixelSize: Theme.fontSizeXs
                    }
                    CircularProgress {
                        id: ring
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        visible: ["waiting", "queued", "processing", "downloading", "importing"].indexOf(audioRow.job.status) >= 0
                        value: Number(audioRow.job.progress || 0)
                        indeterminate: Number(audioRow.job.progress || 0) <= 0
                        size: Theme.spacing2xl + Theme.spacingSm
                    }
                }
            }
        }
    }

    // --- Detail -------------------------------------------------------------------------------

    Rectangle {
        anchors.fill: parent
        color: Theme.scrimColor
        visible: root.compact && opacity > 0
        opacity: root.detailShown ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: Theme.durationSlow; easing.type: Theme.easing } }
        // A MouseArea rather than a TapHandler, so the tap stops here instead of also landing
        // on the card behind the scrim.
        MouseArea {
            anchors.fill: parent
            hoverEnabled: true
            onClicked: root.detailShown = false
        }
    }

    StockItemDetail {
        width: parent.width
        height: root.compact ? parent.height * 0.85 : parent.height
        x: root.compact ? 0 : (root.detailShown ? 0 : parent.width)
        y: root.compact ? (root.detailShown ? parent.height - height : parent.height) : 0
        visible: root.compact ? y < parent.height : x < parent.width
        radius: root.compact ? Theme.radiusLg : 0
        compact: root.compact
        shown: root.detailShown
        item: root.detailItem

        Behavior on x { NumberAnimation { duration: Theme.durationSlow; easing.type: Theme.easing } }
        Behavior on y { NumberAnimation { duration: Theme.durationSlow; easing.type: Theme.easing } }

        onBackRequested: root.detailShown = false
        onDownloadRequested: root.download(root.detailItem)
        onChangeFolderRequested: root.changeFolder()
    }
}
