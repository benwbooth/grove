import QtQuick
import QtQuick.Controls.Basic

// One tab: a pane, or two side by side (F3, like Dolphin). The active pane
// is the one the toolbar and keyboard act on.
Item {
    id: tp
    property var win
    property string initialPath: ""
    property var initialSelect: []
    property var initialState: null      // from another window (tab drag) or the session
    property bool split: false
    property var second: null
    property var activePane: first
    readonly property string title: activePane ? activePane.title : ""

    Component {
        id: secondComp
        FolderPane {
            id: sp
            win: tp.win
            visible: tp.split
            SplitView.preferredWidth: tp.width / 2
            SplitView.minimumWidth: 200
            active: tp.activePane === sp && (tp.win ? tp.win.active : true)
            onActivated: tp.activePane = sp
        }
    }
    function ensureSecond() {
        if (!second) second = secondComp.createObject(splitView)
        return second
    }

    function toggleSplit() {
        split = !split
        if (split) {
            const s = ensureSecond()
            s.navigate(first.path)
            activePane = s
            s.forceActiveFocus()
        } else {
            activePane = first
            first.forceActiveFocus()
        }
    }
    function switchPane() {
        if (!split || !second) return
        activePane = activePane === first ? second : first
        activePane.forceActiveFocus()
    }
    function otherPane() { return split && second ? (activePane === first ? second : first) : null }

    SplitView {
        id: splitView
        anchors.fill: parent
        orientation: Qt.Horizontal
        handle: Rectangle {
            implicitWidth: 1
            color: Theme.separator
            Rectangle { anchors.centerIn: parent; width: 7; height: parent.height; color: "transparent" }
        }
        FolderPane {
            id: first
            win: tp.win
            SplitView.fillWidth: true
            SplitView.minimumWidth: 200
            active: tp.activePane === first && (tp.win ? tp.win.active : true)
            onActivated: tp.activePane = first
            focus: true
        }
    }
    // A tint on the inactive pane in split view.
    Rectangle {
        visible: tp.split && !!tp.second
        x: tp.activePane === first && tp.second ? tp.second.x : first.x
        width: tp.activePane === first && tp.second ? tp.second.width : first.width
        height: 2
        color: "transparent"
    }
    Rectangle {
        visible: tp.split
        x: tp.activePane.x
        width: tp.activePane.width
        height: 2
        color: Theme.accent
    }
    function tabState() {
        const t = first.tabState()
        if (split && second) t.split = second.tabState()
        t.activeSecond = split && !!second && activePane === second
        return t
    }
    Component.onCompleted: {
        if (initialState && initialState.path) {
            first.restoreTabState(initialState)
            if (initialState.split) {
                split = true
                const s = ensureSecond()
                s.restoreTabState(initialState.split)
                if (initialState.activeSecond) activePane = s
            }
        } else first.navigate(initialPath || win.app.grove.home(), { select: initialSelect })
    }
}
