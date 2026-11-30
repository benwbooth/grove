import QtQuick
import QtQuick.Controls.Basic

// Text field: rounded, native text, accent focus ring.
TextField {
    id: f
    property string tip: ""
    implicitHeight: Theme.controlHeight
    font.family: Theme.family
    font.pixelSize: Theme.body
    renderType: Text.NativeRendering
    color: Theme.fg
    placeholderTextColor: Theme.fgTertiary
    selectionColor: Theme.accent
    selectedTextColor: Theme.accentText
    leftPadding: 10
    rightPadding: 10
    verticalAlignment: TextInput.AlignVCenter
    hoverEnabled: true
    background: Rectangle {
        radius: height / 2
        color: Theme.field
        border.width: f.activeFocus ? 2 : 0
        border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
    }
    GTip { visible: f.hovered && f.tip !== "" && !f.activeFocus; text: f.tip }
}
