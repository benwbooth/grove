import QtQuick
import QtQuick.Controls.Basic

// List view (Finder's list, Dolphin's details): sortable, resizable,
// choosable columns (right-click the header); folders expand in place with
// their disclosure triangles (Right/Left keys too). Virtualized.
Item {
    clip: true
    id: root
    property var pane
    property var fm: pane ? pane.model : null
    readonly property bool showWhere: !!pane && (pane.searching || (pane.path || "").indexOf("recent:") === 0 || pane.inTrash || pane.inArchive)
    readonly property int rowH: Theme.rowHeight
    readonly property bool thumbs: !!(pane && pane.previewsOn)
    readonly property var allColumns: ({
        where: { label: (pane && pane.inTrash) ? "Original Location" : "Where", w: 200 },
        modified: { label: "Date Modified", w: 170, sort: "modified" },
        created: { label: "Date Created", w: 170, sort: "created" },
        added: { label: "Date Added", w: 170, sort: "added" },
        opened: { label: "Last Opened", w: 170, sort: "accessed" },
        size: { label: "Size", w: 80, sort: "size", right: true },
        kind: { label: "Kind", w: 130, sort: "kind" },
        tags: { label: "Tags", w: 70 },
        rating: { label: "Rating", w: 90 },
        permissions: { label: "Permissions", w: 110 },
        owner: { label: "Owner", w: 90 },
        group: { label: "Group", w: 90 },
        path: { label: "Path", w: 240 },
        dims: { label: "Dimensions", w: 110, right: true },
        duration: { label: "Duration", w: 80, right: true }
    })
    readonly property var columns: {
        let c = (pane && pane.app && pane.app.settings.list_columns) ? pane.app.settings.list_columns.slice() : ["modified", "size", "kind", "tags"]
        if (pane && pane.inTrash) c = c.map(k => k === "modified" ? "created" : k)
        if (showWhere && c.indexOf("where") < 0) c.unshift("where")
        return c.filter(k => allColumns[k] !== undefined)
    }
    property var widths: (pane && pane.app) ? Object.assign({}, pane.app.settings.list_column_widths || {}) : ({})
    // Durations come later (ffprobe, off the UI thread): re-read on changes.
    property int rev: 0
    function bump() { rev++ }
    Connections {
        target: root.fm
        enabled: root.columns.indexOf("duration") >= 0
        function onDataChanged() { Qt.callLater(root.bump) }
    }
    // (Disk usage mode: the Size column holds "12.4 GB · 3.1%", so it's wider.)
    function colW(k) { return Math.max(widths[k] || allColumns[k].w, k === "size" && pane && pane.usageOn ? 150 : 0) * Theme.pt }
    readonly property real fixedW: { let t = 0; for (const k of columns) t += colW(k); return t }
    readonly property real wName: widths.name ? widths.name * Theme.pt : Math.max(220 * Theme.pt, width - fixedW - 30)
    readonly property real tableWidth: Math.max(width, 30 + wName + fixedW)
    function setColumnWidth(k, w) {
        const next = Object.assign({}, widths)
        next[k] = Math.max(k === "name" ? 100 : 50, w / Theme.pt)
        widths = next
    }
    function saveWidths() {
        if (pane.app) pane.app.grove.setSetting("list_column_widths", JSON.stringify(widths))
    }
    TextMetrics { id: measure; font.family: Theme.family; font.pixelSize: Theme.body }
    // Work in batches so fitting a large folder keeps the event loop responsive.
    property int fitGeneration: 0
    function autoSize(k) {
        const generation = ++fitGeneration
        const model = fm
        const folder = pane.path
        measure.font.family = Theme.family
        measure.font.pixelSize = Theme.small
        measure.font.bold = true
        measure.text = k === "name" ? "Name" : allColumns[k].label
        let best = measure.advanceWidth + 32
        let row = 0
        function batch() {
            if (generation !== root.fitGeneration || model !== root.fm || folder !== root.pane.path) return
            measure.font.family = k === "permissions" ? Theme.mono : Theme.family
            measure.font.pixelSize = Theme.body
            measure.font.bold = false
            const end = Math.min(row + 128, model.count)
            for (; row < end; row++) {
                const it = root.pane.itemAt(row)
                let text = ""
                let padding = 20
                switch (k) {
                case "name": text = it.name + (it.isLink ? "  ↗" : ""); padding = 48 + it.depth * 16 + (root.pane.selectionMode ? 30 : 0); break
                case "where": text = it.note; break
                case "modified": text = it.dateText; break
                case "created": text = it.createdText; break
                case "added": text = it.addedText; break
                case "opened": text = it.openedText; break
                case "size": text = root.pane.usageOn && (root.pane.usageItem(it.path) || it.isDir) ? root.pane.usageLabel(it.path) : it.sizeText; break
                case "rating": text = root.stars(it.rating); break
                case "path": text = it.fullPath; break
                case "tags": best = Math.max(best, 20 + (it.tags.length ? 9 + (it.tags.length - 1) * 6 : 0)); continue
                case "duration": text = model.durationAt(row); break
                default: text = it[k] || ""
                }
                measure.text = text || ""
                best = Math.max(best, measure.advanceWidth + padding)
            }
            if (row < model.count) Qt.callLater(batch)
            else { root.setColumnWidth(k, Math.ceil(best)); root.saveWidths() }
        }
        batch()
    }

    function positionAt(row) { if (row >= 0) { list.forceLayout(); list.positionViewAtIndex(row, ListView.Contain) } }
    function handleKey(e) {
        const shift = (e.modifiers & Qt.ShiftModifier) !== 0
        if (e.key === Qt.Key_Down && !(e.modifiers & Qt.ControlModifier)) { pane.step(1, shift); return true }
        if (e.key === Qt.Key_Up && !(e.modifiers & Qt.ControlModifier)) { pane.step(-1, shift); return true }
        if (e.key === Qt.Key_Home) { pane.step(-fm.count, shift); return true }
        if (e.key === Qt.Key_End) { pane.step(fm.count, shift); return true }
        if (e.key === Qt.Key_PageDown) { pane.step(Math.floor(list.height / rowH), shift); return true }
        if (e.key === Qt.Key_PageUp) { pane.step(-Math.floor(list.height / rowH), shift); return true }
        if (e.key === Qt.Key_Right || e.key === Qt.Key_Left) {
            const r = fm.currentRow
            if (r < 0) return true
            const it = pane.itemAt(r)
            const opens = (it.isDir || it.isArchive) && (!pane.special || pane.path.indexOf("archive://") === 0)
            if (e.key === Qt.Key_Right && opens && !it.expanded) fm.toggleExpanded(r)
            else if (e.key === Qt.Key_Left && opens && it.expanded) fm.toggleExpanded(r)
            else if (e.key === Qt.Key_Left && it.depth > 0) {
                let parent = it.path.substring(0, it.path.lastIndexOf("/"))
                // An archive's own members: the archive is their parent.
                const h = it.path.indexOf("#")
                if (it.path.indexOf("archive://") === 0 && h > 0 && it.path.indexOf("/", h) < 0) parent = it.path.substring(10, h)
                const pr = fm.rowOf(parent)
                if (pr >= 0) { fm.select(pr, "set"); positionAt(pr) }
            }
            return true
        }
        return false
    }
    function stars(n) { let s = ""; for (let i = 0; i < 5; i++) s += (n >= (i + 1) * 2) ? "★" : (n === i * 2 + 1 ? "⯪" : "☆"); return n > 0 ? s : "" }

    component HeaderCell: Item {
        id: hc
        property string label: ""
        property string key: ""
        property string col: ""
        z: edge.pressed ? 2 : 0
        property string tip: ""
        property real w: 100
        width: w
        height: parent.height
        readonly property bool sorted: key !== "" && !!root.fm && root.fm.sortKey === key
        GLabel {
            x: 8
            width: parent.width - 24
            anchors.verticalCenter: parent.verticalCenter
            text: hc.label
            font.pixelSize: Theme.small
            font.bold: hc.sorted
            color: hc.sorted ? Theme.fg : Theme.fgSecondary
        }
        GLabel {
            visible: hc.sorted
            anchors.right: parent.right; anchors.rightMargin: 10
            anchors.verticalCenter: parent.verticalCenter
            text: (root.fm && root.fm.descending) ? "▾" : "▴"
            font.pixelSize: Theme.small
            color: Theme.fgSecondary
        }
        MouseArea {
            id: hm
            anchors.fill: parent
            hoverEnabled: true
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            onClicked: (m) => { if (m.button === Qt.RightButton) colMenu.popup(); else if (hc.key !== "") root.pane.sortBy(hc.key) }
        }
        GTip { visible: hm.containsMouse; text: (hc.key ? "Sort by " + hc.label.toLowerCase() + " (click again to reverse). " : "") + "Right-click to choose columns." }
        Rectangle { anchors.right: parent.right; width: 1; height: parent.height - 8; anchors.verticalCenter: parent.verticalCenter; color: Theme.separator }
        MouseArea {
            id: edge
            z: 3
            hoverEnabled: true
            width: 8; height: parent.height
            anchors.right: parent.right; anchors.rightMargin: 0
            cursorShape: Qt.SplitHCursor
            property real startX: 0
            property real startW: 0
            preventStealing: true
            onReleased: root.saveWidths()
            onDoubleClicked: root.autoSize(hc.col)
            GTip { visible: edge.containsMouse && !edge.pressed; text: "Drag to resize. Double-click to fit contents." }
            onPressed: (m) => { ++root.fitGeneration; startX = mapToItem(root, m.x, 0).x; startW = hc.w; if (!root.widths.name) root.setColumnWidth("name", root.wName) }
            onPositionChanged: (m) => {
                if (!pressed) return
                root.setColumnWidth(hc.col, startW + mapToItem(root, m.x, 0).x - startX)
            }
        }
    }

    Rectangle {
        id: header
        width: parent.width
        height: Math.round(26 * Theme.pt)
        color: Theme.content
        z: 3
        Row {
            x: 10 - list.contentX
            width: root.tableWidth - 30
            height: parent.height
            HeaderCell { label: "Name"; key: "name"; col: "name"; w: root.wName }
            Repeater {
                model: root.columns
                HeaderCell {
                    required property string modelData
                    col: modelData
                    label: root.allColumns[modelData] ? root.allColumns[modelData].label : ""
                    key: (root.allColumns[modelData] && root.allColumns[modelData].sort) || ""
                    w: root.colW(modelData)
                }
            }
        }
        Rectangle { anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.separator }
    }

    GMenu {
        id: colMenu
        Instantiator {
            onObjectAdded: (i, o) => colMenu.insertItem(i, o)
            onObjectRemoved: (i, o) => colMenu.removeItem(o)
            model: ["modified", "created", "added", "opened", "size", "kind", "tags", "rating", "permissions", "owner", "group", "path", "dims", "duration"]
            GMenuItem {
                required property string modelData
                text: root.allColumns[modelData] ? root.allColumns[modelData].label : ""
                iconName: "view-list-details|view-list"
                checkable: true
                checked: root.columns.indexOf(modelData) >= 0
                onTriggered: {
                    let c = (root.pane.app.settings.list_columns || ["modified", "size", "kind", "tags"]).slice()
                    const i = c.indexOf(modelData)
                    if (i >= 0) c.splice(i, 1); else c.push(modelData)
                    root.pane.app.grove.setSetting("list_columns", JSON.stringify(c))
                }
            }
        }
    }

    MouseArea {
        anchors.fill: list
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        onPressed: (m) => {
            root.pane.activated()
            root.pane.forceActiveFocus()
            if (m.button === Qt.RightButton) root.pane.showBackgroundMenu()
            else if (!(m.modifiers & (Qt.ControlModifier | Qt.ShiftModifier))) root.fm.clearSelection()
            root.pane.renamingRow = -1
        }
    }

    ListView {
        id: list
        anchors.top: header.bottom
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.topMargin: 2
        model: root.fm
        interactive: false
        clip: true
        reuseItems: true
        cacheBuffer: root.rowH * 20
        boundsBehavior: Flickable.StopAtBounds
        contentWidth: root.tableWidth
        ScrollBar.vertical: GScrollBar {}
        ScrollBar.horizontal: GScrollBar {}
        section.property: (root.pane && root.pane.groupBy !== "") ? "section" : ""
        section.criteria: ViewSection.FullString
        section.delegate: Item {
            required property string section
            width: root.tableWidth
            height: Math.round(30 * Theme.pt)
            GLabel { x: 14; anchors.bottom: parent.bottom; anchors.bottomMargin: 5; text: parent.section; font.bold: true; color: Theme.fgSecondary }
            Rectangle { x: 10; width: parent.width - 20; height: 1; anchors.bottom: parent.bottom; color: Theme.separator }
        }

        delegate: Item {
            id: rowItem
            // The name doesn't fit its column: hovering shows it in full.
            readonly property bool nameTruncated: nameLabel.truncated
            required property int index
            required property string name
            required property string path
            required property bool isDir
            required property bool isArchive
            // Folders and archives open in place (archives' members too).
            readonly property bool expandable: (isDir || isArchive) && (!root.pane.special || root.pane.path.indexOf("archive://") === 0)
            required property bool isLink
            required property bool selected
            required property bool expanded
            required property int depth
            required property string iconName
            required property string dateText
            required property string createdText
            required property string addedText
            required property string openedText
            required property string sizeText
            required property string kind
            required property string tags
            required property string tagColors
            required property string note
            required property string git
            required property string cloud
            required property bool cut
            required property bool hidden
            required property bool thumb
            required property real mtime
            required property int rating
            required property string permissions
            required property string owner
            required property string group
            required property string fullPath
            required property string dims
            width: root.tableWidth
            height: root.rowH
            readonly property bool renaming: root.pane.renamingRow === index
            function cell(k) {
                switch (k) {
                case "where": return note
                case "modified": return dateText
                case "created": return createdText
                case "added": return addedText
                case "opened": return openedText
                case "size": return root.pane.usageOn && (root.pane.usageItem(path) || isDir) ? root.pane.usageLabel(path) : sizeText
                case "kind": return kind
                case "rating": return root.stars(rating)
                case "permissions": return permissions
                case "owner": return owner
                case "group": return group
                case "path": return fullPath
                case "dims": return dims
                case "duration": root.rev; return root.fm.durationAt(index)
                }
                return ""
            }

            Rectangle {
                anchors.fill: parent
                anchors.leftMargin: 6
                anchors.rightMargin: 6
                radius: 5
                color: rowItem.selected ? (root.pane.active ? Theme.accent : Theme.selectedInactive)
                     : drop.hovering ? Theme.dropTarget
                     : rowItem.index % 2 ? Theme.rowAlt : "transparent"
            }
            readonly property color textColor: rowItem.selected && root.pane.active ? Theme.accentText : Theme.fg
            readonly property color dimColor: rowItem.selected && root.pane.active ? Qt.rgba(1, 1, 1, 0.8) : Theme.fgSecondary
            Row {
                x: 10
                // (Above the row's ItemMouse: the branch tag takes its own clicks;
                // labels and icons take none, so the row's still clicks through.)
                z: 1
                height: parent.height
                opacity: rowItem.cut || rowItem.hidden ? 0.55 : 1
                Item {
                    width: root.wName
                    height: parent.height
                    clip: true
                    // Disk usage mode: the item's share, behind its name.
                    UsageBar {
                        pane: root.pane
                        path: rowItem.path
                        x: disclosure.x + 18
                        width: parent.width - x - 4
                        height: parent.height - 6
                        anchors.verticalCenter: parent.verticalCenter
                    }
                    SelectCheck {
                        id: rowCheck
                        visible: root.pane.selectionMode
                        anchors.verticalCenter: parent.verticalCenter
                        pane: root.pane
                        row: rowItem.index
                        checked: rowItem.selected
                    }
                    Item {
                        id: disclosure
                        x: rowItem.depth * 16 + (root.pane.selectionMode ? rowCheck.width + 6 : 0)
                        width: 16; height: parent.height
                        // An unopened archive's arrow is a small button.
                        Rectangle {
                            visible: rowItem.isArchive && !rowItem.isDir && !rowItem.expanded
                            anchors.centerIn: parent
                            width: 18; height: 18; radius: 5
                            color: discMouse.pressed ? Qt.rgba(Theme.fg.r, Theme.fg.g, Theme.fg.b, 0.22)
                                 : discMouse.containsMouse ? Qt.rgba(Theme.fg.r, Theme.fg.g, Theme.fg.b, 0.14)
                                 : Qt.rgba(0, 0, 0, Theme.dark ? 0.18 : 0.05)
                            border.width: 1
                            border.color: discMouse.containsMouse ? Qt.rgba(Theme.fg.r, Theme.fg.g, Theme.fg.b, 0.35) : Qt.rgba(Theme.fg.r, Theme.fg.g, Theme.fg.b, 0.12)
                            Behavior on color { ColorAnimation { duration: 90 } }
                        }
                        GLabel {
                            anchors.centerIn: parent
                            visible: rowItem.expandable
                            text: "›"
                            rotation: rowItem.expanded ? 90 : 0
                            font.pixelSize: Theme.title
                            color: rowItem.dimColor
                            // An archive's: grey until it's opened.
                            opacity: rowItem.isArchive && !rowItem.isDir && !rowItem.expanded && !discMouse.containsMouse ? 0.6 : 1
                            Behavior on rotation { NumberAnimation { duration: 120 } }
                        }
                        MouseArea {
                            id: discMouse
                            anchors.fill: parent
                            enabled: rowItem.expandable
                            hoverEnabled: rowItem.isArchive && !rowItem.isDir
                            cursorShape: rowItem.isArchive && !rowItem.isDir ? Qt.PointingHandCursor : Qt.ArrowCursor
                            onClicked: root.fm.toggleExpanded(rowItem.index)
                            GTip { visible: parent.containsMouse && !rowItem.expanded; text: "Show what's inside “" + rowItem.name + "” (double-click opens it like a folder)" }
                        }
                    }
                    GIcon {
                        id: ic
                        anchors.left: disclosure.right
                        anchors.leftMargin: 2
                        anchors.verticalCenter: parent.verticalCenter
                        size: 18
                        name: rowItem.iconName
                        visible: th.status !== Image.Ready || th.implicitWidth <= 1
                    }
                    Image {
                        id: th
                        anchors.fill: ic
                        fillMode: Image.PreserveAspectFit
                        asynchronous: true
                        sourceSize.width: Math.ceil(18 * Screen.devicePixelRatio)
                        sourceSize.height: Math.ceil(18 * Screen.devicePixelRatio)
                        source: rowItem.thumb && root.thumbs && root.pane.app && root.pane.app.settings.list_thumbnails ? "image://thumb/" + encodeURIComponent(rowItem.path) + "?m=" + rowItem.mtime : ""
                    }
                    GitBadge { status: rowItem.git; anchors.right: ic.right; anchors.bottom: ic.bottom; anchors.margins: -4; scale: 0.8 }
                    CloudBadge { status: rowItem.cloud; anchors.left: ic.left; anchors.bottom: ic.bottom; anchors.margins: -4; scale: 0.8 }
                    GLabel {
                        id: nameLabel
                        anchors.left: ic.right
                        anchors.leftMargin: 6
                        width: Math.min(implicitWidth, parent.width - x - 6)
                        anchors.verticalCenter: parent.verticalCenter
                        visible: !rowItem.renaming
                        text: rowItem.name + (rowItem.isLink ? "  ↗" : "")
                        elide: Text.ElideMiddle
                        color: rowItem.textColor
                    }
                    BranchTag {
                        id: rowBranch
                        z: 5
                        visible: !rowItem.renaming && fits
                        room: parent.width - nameLabel.x - nameLabel.width - 12
                        anchors.left: nameLabel.right; anchors.leftMargin: 6
                        anchors.verticalCenter: parent.verticalCenter
                        status: rowItem.git; path: rowItem.path; pane: root.pane
                        onAccent: rowItem.selected && root.pane.active
                    }
                    Loader {
                        active: rowItem.renaming
                        anchors.left: ic.right
                        anchors.leftMargin: 4
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        sourceComponent: RenameField { pane: root.pane; row: rowItem.index; original: rowItem.name; isDir: rowItem.isDir }
                    }
                }
                Repeater {
                    model: root.columns
                    Item {
                        required property string modelData
                        width: root.colW(modelData)
                        height: rowItem.height
                        clip: true
                        GLabel {
                            visible: parent.modelData !== "tags"
                            anchors.fill: parent
                            leftPadding: 8
                            rightPadding: 12
                            horizontalAlignment: root.allColumns[parent.modelData].right ? Text.AlignRight : Text.AlignLeft
                            text: rowItem.cell(parent.modelData)
                            color: parent.modelData === "rating" ? Theme.accent : rowItem.dimColor
                            font.family: parent.modelData === "permissions" ? Theme.mono : Theme.family
                            elide: parent.modelData === "where" || parent.modelData === "path" ? Text.ElideMiddle : Text.ElideRight
                        }
                        TagDots { visible: parent.modelData === "tags" && rowItem.tags !== ""; x: 8; anchors.verticalCenter: parent.verticalCenter; tags: rowItem.tags; colors: rowItem.tagColors }
                        // Disk usage mode: working it out; the whole story on hover.
                        UsageSpinner {
                            running: parent.modelData === "size" && root.pane.usageOn && root.pane.usagePending(rowItem.path)
                            anchors.right: parent.right; anchors.rightMargin: 12
                            anchors.verticalCenter: parent.verticalCenter
                            color: rowItem.dimColor
                        }
                        HoverHandler { id: usageHover; enabled: parent.modelData === "size" && root.pane.usageOn }
                        GTip { visible: usageHover.hovered && root.pane.usageOn; text: root.pane.usageTip(rowItem.path) }
                    }
                }
            }
            ItemMouse {
                id: mouse
                anchors.fill: parent
                anchors.leftMargin: 10 + (rowItem.depth + 1) * 16
                pane: root.pane
                row: rowItem.index
                iconUrl: Theme.iconUrl(rowItem.iconName)
                enabled: !rowItem.renaming
            }
            FolderDrop {
                id: drop
                anchors.fill: parent
                pane: root.pane
                path: rowItem.path
                enabledFor: rowItem.isDir && !root.pane.special
            }
            PreviewTip {
                x: mouse.x + mouse.mouseX + 14
                y: rowItem.height + 2
                hovering: mouse.containsMouse && !mouse.pressed && !rowItem.renaming
                pane: root.pane
                row: rowItem.index
                path: rowItem.path
                name: rowItem.name
                truncated: rowItem.nameTruncated
                thumb: rowItem.thumb
                mtime: rowItem.mtime
            }
        }
    }

    // Test hook: n wheel notches down (negative: up).
    function testWheel(n) { kinetic.wheel({ pixelDelta: Qt.point(0, 0), angleDelta: Qt.point(0, -120 * n) }) }
    // Touchpad-like events that each claim to end the gesture (must still move).
    // A wheel event with only a pixel amount (as some Wayland wheels send).
    function testPixelWheel(n) { kinetic.wheel({ device: { type: PointerDevice.Mouse, name: "test" }, pixelDelta: Qt.point(0, -15 * n), angleDelta: Qt.point(0, 0) }) }
    function testSwipe(n) { for (let i = 0; i < n; i++) kinetic.wheel({ device: { type: PointerDevice.TouchPad, name: "test" }, isEndEvent: true, pixelDelta: Qt.point(0, -40), angleDelta: Qt.point(0, -320) }) }
    Kinetic { id: kinetic; target: list; notch: root.rowH * 3 }
    PanWheel { id: pan; flickable: list; notch: root.rowH * 3 }
    PointHandler { acceptedButtons: Qt.AllButtons; onActiveChanged: if (active) { kinetic.stop(); pan.stop() } }

    // The session: where the list was scrolled to.
    function scrollState() { return { y: Math.round(list.contentY) } }
    function restoreScroll(s) { list.contentY = Math.max(0, Math.min(s.y || 0, list.contentHeight - list.height)) }
}
