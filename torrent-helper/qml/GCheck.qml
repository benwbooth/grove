import QtQuick
import QtQuick.Controls.Basic

// macOS check box (autotakeout's look): a 16 pt rounded square, accent-filled
// with a drawn white tick when on, a hairline field when off.
CheckBox {
    id: c
    property string tip: ""
    hoverEnabled: true
    spacing: 8
    padding: 2
    indicator: Rectangle {
        x: c.leftPadding
        y: c.topPadding + (c.availableHeight - height) / 2
        width: Math.round(14 * Theme.pt); height: width; radius: Math.round(4 * Theme.pt)
        color: c.checked ? (c.down ? Qt.darker(Theme.accent, 1.15) : Theme.accent)
             : c.down ? Theme.pressed : c.hovered ? Qt.rgba(Theme.field.r, Theme.field.g, Theme.field.b, Theme.field.a * 1.8) : Theme.field
        border.width: c.checked ? 0 : 1
        border.color: Theme.dark ? Qt.rgba(1, 1, 1, 0.22) : Qt.rgba(0, 0, 0, 0.22)
        Behavior on color { ColorAnimation { duration: 90 } }
        Canvas {
            id: tick
            anchors.fill: parent
            visible: c.checked
            antialiasing: true
            onPaint: {
                const g = getContext("2d")
                g.reset()
                g.strokeStyle = Theme.accentText
                g.lineWidth = Math.max(1.6, width * 0.13)
                g.lineCap = "round"
                g.lineJoin = "round"
                g.beginPath()
                g.moveTo(width * 0.25, height * 0.53)
                g.lineTo(width * 0.43, height * 0.71)
                g.lineTo(width * 0.76, height * 0.31)
                g.stroke()
            }
            onWidthChanged: requestPaint()
            onVisibleChanged: requestPaint()
        }
    }
    contentItem: GLabel {
        leftPadding: c.indicator.width + c.spacing
        text: c.text
        color: c.enabled ? Theme.fg : Theme.fgDisabled
        wrapMode: Text.Wrap
        elide: Text.ElideNone
    }
    GTip { visible: c.hovered && c.tip !== ""; text: c.tip }
}
