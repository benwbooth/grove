import QtQuick
import QtTest
TestCase {
    name: "ListColumns"
    width: 1000; height: 500; visible: true
    when: windowShown
    QtObject {
        id: backend
        property string saved: ""
        function setSetting(k, v) { saved = v }
    }
    QtObject {
        id: testApp
        property var settings: ({list_columns: ["modified", "size", "kind", "tags"]})
        property var grove: backend
    }
    ListModel {
        id: testModel
        property string sortKey: "name"
        property bool descending: false
        function durationAt(i) { return "1:23" }
    }
    QtObject {
        id: testPane
        property var model: testModel
        property var app: testApp
        property bool searching: false
        property bool inTrash: false
        property bool inArchive: false
        property bool previewsOn: false
        property bool usageOn: false
        property bool selectionMode: false
        property string path: "/test"
        property string groupBy: ""
        property int renamingRow: -1
        function itemAt(i) { return testModel.get(i) }
        function usageTip(p) { return "" }
        property int testTip: -1
        property bool special: false
        property bool active: true
        function sortBy(k) { testModel.sortKey = k }
    }
    DetailList { id: view; anchors.fill: parent; pane: testPane }
    function test_resizeAndFit() {
        // Exercise real pointer events on both header edges before populating the model.
        let header = view.children.find(c => c.height === Math.round(26 * Theme.pt))
        verify(header !== undefined)
        let row = header.children[0]
        let name = row.children[0]
        let original = view.wName
        mouseDrag(name, name.width - 3, 12, 110, 0)
        verify(view.wName > original + 90)
        verify(backend.saved.length > 0)
        let date = row.children[1]
        let before = view.colW("modified")
        mouseDrag(date, date.width - 3, 12, 80, 0)
        verify(view.colW("modified") > before + 60)
        compare(testModel.sortKey, "name")
        compare(JSON.parse(backend.saved).modified, view.widths.modified)
        mouseDoubleClickSequence(name, name.width - 3, 12)
        tryVerify(() => view.wName < original)
        verify(view.wName >= 100 * Theme.pt)
        // Longest content is outside the delegate cache, beyond the first fitting batch.
        let entry = {name: "", path: "", isDir: false, isArchive: false, isLink: false, selected: false, expanded: false, depth: 0, iconName: "", dateText: "", createdText: "", addedText: "", openedText: "", sizeText: "", kind: "", tags: "", tagColors: "", note: "", git: "", cloud: "", cut: false, hidden: false, thumb: false, mtime: 0, rating: 0, permissions: "", owner: "", group: "", fullPath: "", dims: ""}
        entry.name = "short.txt"
        entry.dateText = "November 29, 2026 at 12:34 PM"
        for (let i = 0; i < 260; i++) testModel.append(entry)
        testModel.setProperty(259, "name", "An offscreen filename that is much longer than the initial Name column and must be measured completely.txt")
        testModel.setProperty(259, "depth", 3)
        view.autoSize("name")
        tryVerify(() => view.wName > 700)
        view.autoSize("modified")
        tryVerify(() => view.colW("modified") > 200)
        // Widths exceeding the viewport remain reachable by scrolling.
        view.setColumnWidth("name", 1400)
        verify(view.tableWidth > view.width)
        let list = view.children.find(c => c.contentX !== undefined)
        verify(list !== undefined)
        list.contentX = 200
        compare(row.x, -190)
        testModel.sortKey = "kind"
        mouseClick(name, 250, 12)
        compare(testModel.sortKey, "name")
        mouseWheel(view, 500, 200, 0, -120, Qt.NoButton, Qt.ShiftModifier)
        tryVerify(() => list.contentX > 200)
    }
}
