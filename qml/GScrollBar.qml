import QtQuick
import QtQuick.Controls.Basic

// macOS overlay scroll bar: a thin rounded thumb pinned to the right edge
// (vertical) or bottom edge (horizontal) of its Flickable that appears while
// scrolling and fades out ~1 s after it stops. Attach as `ScrollBar.vertical: GScrollBar {}`.
ScrollBar {
    id: sb
    property bool recent: false
    readonly property bool isVert: orientation !== Qt.Horizontal
    readonly property bool shown: size < 0.999 && (active || recent || hovered || pressed)

    policy: ScrollBar.AsNeeded
    minimumSize: 0.04
    padding: 0
    hoverEnabled: true
    z: 20

    // Pin to the Flickable's viewport edge (BenUI's Flickable does not auto-anchor
    // ScrollBar.vertical/horizontal children).
    x: isVert ? (parent ? Math.max(0, parent.width - width - 2) : 0) : 2
    y: isVert ? 2 : (parent ? Math.max(0, parent.height - height - 2) : 0)
    width: isVert ? (hovered || pressed ? 13 : 9) : (parent ? Math.max(0, parent.width - 4) : 100)
    height: isVert ? (parent ? Math.max(0, parent.height - 4) : 100) : (hovered || pressed ? 13 : 9)
    implicitWidth: isVert ? (hovered || pressed ? 13 : 9) : 100
    implicitHeight: isVert ? 100 : (hovered || pressed ? 13 : 9)

    opacity: shown ? 1 : 0
    Behavior on opacity { NumberAnimation { duration: sb.shown ? 80 : 320 } }
    visible: size < 0.999

    Timer { id: idle; interval: 1000; onTriggered: sb.recent = false }
    function poke() { recent = true; idle.restart() }
    onPositionChanged: if (!pressed) poke()
    onActiveChanged: if (active) poke()
    onPressedChanged: poke()

    background: Rectangle {
        anchors.fill: parent
        radius: Math.min(width, height) / 2
        color: Theme.dark ? Qt.rgba(1, 1, 1, 0.06) : Qt.rgba(0, 0, 0, 0.04)
        border.color: Theme.dark ? Qt.rgba(1, 1, 1, 0.08) : Qt.rgba(0, 0, 0, 0.06)
        border.width: 1
        opacity: sb.hovered || sb.pressed ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 120 } }
    }
    contentItem: Item {
        anchors.fill: parent
        Rectangle {
            readonly property real travel: Math.max(0.0001, 1.0 - sb.size)
            readonly property real frac: Math.max(0, Math.min(1, sb.position / travel))
            x: sb.isVert ? 1 : Math.round(frac * Math.max(0, parent.width - width))
            y: sb.isVert ? Math.round(frac * Math.max(0, parent.height - height)) : 1
            width: sb.isVert ? Math.max(5, parent.width - 2) : Math.max(28, Math.round(sb.size * parent.width))
            height: sb.isVert ? Math.max(28, Math.round(sb.size * parent.height)) : Math.max(5, parent.height - 2)
            radius: Math.min(width, height) / 2
            color: Theme.dark ? Qt.rgba(0.56, 0.56, 0.60, sb.pressed ? 0.88 : 0.72)
                              : Qt.rgba(0, 0, 0, sb.pressed ? 0.60 : 0.44)
            border.width: 1
            border.color: Theme.dark ? Qt.rgba(0, 0, 0, 0.35)
                                     : Qt.rgba(1, 1, 1, 0.45)
        }
    }
}
