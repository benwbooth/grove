import QtQuick
import QtQuick.Controls.Basic

// Quick Look's PDF reader: the pages one under another, each drawn at the
// view's width by pdftoppm (image://pdfpage) only when it scrolls near,
// with text selection & copy, trackpad pinch zoom, and page controls.
Item {
    id: pp
    property var app: null
    property string src: ""
    property real mtime: 0
    property int pages: 0
    property var sizes: []          // [[w, h] points] per page (or just the first)

    // Text selection state ({ page, quads, text }).
    property var textSel: null
    readonly property bool hasSelection: !!(textSel && textSel.text !== "")
    property bool copiedFeedback: false
    Timer { id: copiedTimer; interval: 1200; onTriggered: pp.copiedFeedback = false }
    onSrcChanged: clearSelection()
    function clearSelection() { textSel = null; copiedFeedback = false }
    function copySelection() {
        if (!hasSelection || !app || !app.grove) return
        app.grove.copyText(textSel.text)
        copiedFeedback = true
        copiedTimer.restart()
    }
    function selectAll(pageIndex) {
        const pi = pageIndex !== undefined ? pageIndex : Math.max(0, current - 1)
        if (!app || !app.grove || !src || pi < 0 || pi >= pages) return
        const s0 = src
        Async.call(app.grove, k => app.grove.pvSelect(k, s0, "", pi, 0, 0, 0, 0, 3), r => {
            if (pp.src !== s0) return
            if (r && r.quads && r.quads.length > 0) pp.textSel = { page: pi, quads: r.quads, text: r.text || "" }
            else pp.textSel = null
        })
    }

    Keys.onPressed: (e) => {
        const mod = e.modifiers & (Qt.ControlModifier | Qt.MetaModifier)
        if (mod && e.key === Qt.Key_C && pp.hasSelection) { pp.copySelection(); e.accepted = true; return }
        if (mod && e.key === Qt.Key_A) { pp.selectAll(); e.accepted = true; return }
        if (e.key === Qt.Key_Escape && pp.hasSelection) { pp.clearSelection(); e.accepted = true; return }
    }

    // The session: the reader's place in the document.
    property var pendingView: null
    function viewState() { return { y: Math.round(list.contentY) } }
    function restoreView(s) { pendingView = s; Qt.callLater(tryRestore) }
    function tryRestore() {
        const s = pendingView
        if (!s) return
        const maxY = Math.max(0, list.contentHeight - list.height)
        if (s.y > maxY && maxY <= 0) return
        list.contentY = Math.min(s.y || 0, maxY)
        pendingView = null
    }
    Connections { target: list; function onContentHeightChanged() { if (pp.pendingView) pp.tryRestore() } }
    readonly property int current: Math.max(1, Math.min(pages, list.indexAt(list.width / 2, list.contentY + list.height / 3) + 1))
    // Width the pages are drawn at, in steps so resizing doesn't redraw
    // on every pixel.
    // Zoom (1 = the page fits the width); zoomed pages pan in every direction.
    property real zoom: 1
    readonly property real pageW: Math.max(120, Math.min(list.width - 48, 1400) * zoom)
    function zoomBy(f) {
        const cx = (list.contentX + list.width / 2) / Math.max(1, list.contentWidth)
        const cy = (list.contentY + list.height / 2) / Math.max(1, list.contentHeight)
        zoom = Math.max(0.25, Math.min(6, zoom * f))
        Qt.callLater(() => {
            list.contentX = Math.max(0, Math.min(Math.max(0, list.contentWidth - list.width), cx * list.contentWidth - list.width / 2))
            list.contentY = Math.max(0, Math.min(Math.max(0, list.contentHeight - list.height), cy * list.contentHeight - list.height / 2))
        })
    }
    readonly property int drawWidth: Math.ceil(Math.min(pageW, 4000) * Screen.devicePixelRatio / 160) * 160

    function pageSize(i) {
        const s = sizes.length ? sizes[Math.min(i, sizes.length - 1)] : [612, 792]
        return s
    }
    function go(n) { list.positionViewAtIndex(Math.max(0, Math.min(pages - 1, n - 1)), ListView.Beginning) }
    function next() { go(current + 1) }
    function prev() { go(current - 1) }

    PanWheel { flickable: list }
    // Trackpad pinch zooms smoothly.
    PinchHandler {
        target: null
        property real last: 1
        onActiveChanged: last = active && activeScale > 0 ? activeScale : 1
        onActiveScaleChanged: {
            if (!active || last <= 0) return
            const f = activeScale / last
            last = activeScale
            if (f > 0 && f < 100) pp.zoomBy(f)
        }
    }
    // Ctrl+wheel zooms.
    WheelHandler {
        acceptedModifiers: Qt.ControlModifier
        acceptedDevices: PointerDevice.AllDevices
        onWheel: (e) => pp.zoomBy(e.angleDelta.y > 0 || e.pixelDelta.y > 0 ? 1.15 : 1 / 1.15)
    }
    Shortcut { sequences: [StandardKey.ZoomIn, "Ctrl+="]; enabled: pp.visible; onActivated: pp.zoomBy(1.25) }
    Shortcut { sequence: StandardKey.ZoomOut; enabled: pp.visible; onActivated: pp.zoomBy(0.8) }
    Shortcut { sequence: "Ctrl+0"; enabled: pp.visible; onActivated: pp.zoom = 1 }
    ListView {
        id: list
        anchors.fill: parent
        anchors.bottomMargin: bar.height + 6
        clip: true
        model: pp.pages
        // Its own wheel scrolling off: the PanWheel glides (momentum).
        interactive: false
        spacing: 14
        cacheBuffer: height
        topMargin: 12
        bottomMargin: 12
        boundsBehavior: Flickable.StopAtBounds
        flickableDirection: Flickable.HorizontalAndVerticalFlick
        contentWidth: Math.max(width, pp.pageW + 48)
        ScrollBar.vertical: GScrollBar {}
        ScrollBar.horizontal: GScrollBar {}
        delegate: Item {
            id: pg
            required property int index
            readonly property var size: pp.pageSize(index)
            width: list.contentWidth
            height: Math.round(pp.pageW * size[1] / Math.max(1, size[0]))
            Rectangle {
                id: paper
                readonly property real k: width / Math.max(1, pg.size[0])
                anchors.horizontalCenter: parent.horizontalCenter
                width: pp.pageW
                height: parent.height
                color: "white"
                border.width: 1
                border.color: Theme.glassEdge
                Image {
                    id: img
                    anchors.fill: parent
                    asynchronous: true
                    fillMode: Image.PreserveAspectFit
                    sourceSize.width: pp.drawWidth
                    source: pp.src ? "image://pdfpage/" + encodeURIComponent(pp.src) + "?p=" + (pg.index + 1) + "&m=" + pp.mtime : ""
                    smooth: true
                    mipmap: true
                }
                PreviewSpinner { image: img; size: 20; anchors.centerIn: parent; backdrop: false; color: "#888888" }
                // Selected text highlights.
                Repeater {
                    model: pp.textSel && pp.textSel.page === pg.index ? pp.textSel.quads : []
                    Rectangle {
                        required property var modelData
                        readonly property var q: modelData
                        x: Math.min(q[0], q[4]) * paper.k
                        y: Math.min(q[1], q[3]) * paper.k
                        width: (Math.max(q[2], q[6]) - Math.min(q[0], q[4])) * paper.k
                        height: (Math.max(q[5], q[7]) - Math.min(q[1], q[3])) * paper.k
                        color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.30)
                    }
                }
                MouseArea {
                    id: selMouse
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton | Qt.RightButton
                    cursorShape: Qt.IBeamCursor
                    property real ax: 0
                    property real ay: 0
                    property int mode: 0
                    property int clicks: 0
                    property real lastClick: 0
                    property bool busy: false
                    property bool dragging: false
                    property var pending: null
                    function runSelect(bx, by) {
                        if (!pp.app || !pp.app.grove || !pp.src) return
                        const args = [ax, ay, bx, by, mode]
                        if (busy) { pending = args; return }
                        busy = true
                        const s0 = pp.src, pi = pg.index
                        Async.call(pp.app.grove, kk => pp.app.grove.pvSelect(kk, s0, "", pi, args[0], args[1], args[2], args[3], args[4]), r => {
                            busy = false
                            if (pp.src === s0) {
                                if (r && r.quads && r.quads.length > 0) pp.textSel = { page: pi, quads: r.quads, text: r.text || "" }
                                else if (pp.textSel && pp.textSel.page === pi) pp.textSel = null
                            }
                            if (pending) {
                                const p = pending; pending = null
                                ax = p[0]; ay = p[1]; mode = p[4]
                                runSelect(p[2], p[3])
                            }
                        })
                    }
                    onPressed: (m) => {
                        pp.forceActiveFocus()
                        if (m.button === Qt.RightButton) {
                            dragging = false
                            ctxMenu.pageIdx = pg.index
                            ctxMenu.popup()
                            return
                        }
                        dragging = true
                        const now = Date.now()
                        clicks = now - lastClick < 400 ? clicks + 1 : 1
                        lastClick = now
                        const px = m.x / Math.max(0.0001, paper.k)
                        const py = m.y / Math.max(0.0001, paper.k)
                        if ((m.modifiers & Qt.ShiftModifier) && clicks === 1 && pp.textSel && pp.textSel.page === pg.index) {
                            mode = 0
                            runSelect(px, py)
                            return
                        }
                        ax = px; ay = py
                        pending = null
                        mode = clicks >= 3 ? 2 : clicks === 2 ? 1 : 0
                        if (mode > 0) runSelect(px, py)
                        else pp.clearSelection()
                    }
                    onPositionChanged: (m) => {
                        if (!pressed || !dragging) return
                        const px = m.x / Math.max(0.0001, paper.k)
                        const py = m.y / Math.max(0.0001, paper.k)
                        runSelect(px, py)
                    }
                    onReleased: dragging = false
                }
            }
        }
    }

    GMenu {
        id: ctxMenu
        property int pageIdx: 0
        GMenuItem {
            text: "Copy"
            iconName: "edit-copy"
            shortcutText: "Ctrl+C"
            enabled: pp.hasSelection
            onTriggered: pp.copySelection()
        }
        GMenuItem {
            text: "Select All"
            iconName: "edit-select-all"
            shortcutText: "Ctrl+A"
            enabled: pp.pages > 0
            onTriggered: pp.selectAll(ctxMenu.pageIdx)
        }
    }

    // Page counter and buttons (Preview's page controls).
    Rectangle {
        id: bar
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        width: row.implicitWidth + 16
        height: Math.round(30 * Theme.pt)
        radius: height / 2
        color: Theme.glass
        border.width: 1
        border.color: Theme.glassEdge
        Row {
            id: row
            anchors.centerIn: parent
            spacing: 6
            GButton { iconName: Theme.glyph("go-up"); iconSize: 14; enabled: pp.current > 1; tip: "Previous page (Page Up)"; onClicked: pp.prev(); anchors.verticalCenter: parent.verticalCenter }
            GLabel {
                anchors.verticalCenter: parent.verticalCenter
                text: "Page " + pp.current + " of " + pp.pages
                color: Theme.fgSecondary
                font.pixelSize: Theme.small
            }
            GButton { iconName: Theme.glyph("go-down"); iconSize: 14; enabled: pp.current < pp.pages; tip: "Next page (Page Down)"; onClicked: pp.next(); anchors.verticalCenter: parent.verticalCenter }
            Rectangle { width: 1; height: 16; color: Theme.separator; anchors.verticalCenter: parent.verticalCenter }
            GButton { iconName: "zoom-out"; iconSize: 14; tip: "Zoom out (Ctrl+−, Ctrl+wheel)"; onClicked: pp.zoomBy(0.8); anchors.verticalCenter: parent.verticalCenter }
            GLabel { anchors.verticalCenter: parent.verticalCenter; text: Math.round(pp.zoom * 100) + "%"; color: Theme.fgSecondary; font.pixelSize: Theme.small
                MouseArea { anchors.fill: parent; onClicked: pp.zoom = 1 } }
            GButton { iconName: "zoom-in"; iconSize: 14; tip: "Zoom in (Ctrl+=, Ctrl+wheel); click the percentage to fit the width"; onClicked: pp.zoomBy(1.25); anchors.verticalCenter: parent.verticalCenter }
            Rectangle { visible: pp.hasSelection; width: 1; height: 16; color: Theme.separator; anchors.verticalCenter: parent.verticalCenter }
            GButton {
                visible: pp.hasSelection
                iconName: "edit-copy"
                iconSize: 14
                text: pp.copiedFeedback ? "Copied" : "Copy"
                tip: "Copy the selected text (Ctrl+C)"
                onClicked: pp.copySelection()
                anchors.verticalCenter: parent.verticalCenter
            }
        }
    }
}
