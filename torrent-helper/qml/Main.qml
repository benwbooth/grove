import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import GroveTorrent

ApplicationWindow {
    id: win
    width: 560; height: helper.configure || !helper.hasFiles ? 580 : 200
    minimumWidth: 460; minimumHeight: helper.configure || !helper.hasFiles ? 580 : 200
    visible: true
    title: "Grove Torrent"
    palette.window: "#1e1e20"
    palette.windowText: "#f5f5f7"
    palette.base: "#29292c"
    palette.text: "#f5f5f7"
    palette.button: "#3a3a3c"
    palette.buttonText: "#f5f5f7"
    palette.highlight: "#0a84ff"
    palette.placeholderText: "#8e8e93"
    color: palette.window
    property var config: JSON.parse(helper.settings || "{}")
    TorrentHelper {
        id: helper
        onSettingsChanged: {
            win.config = JSON.parse(settings)
            server.text = win.config.url || ""
            username.text = win.config.username || ""
            folder.text = win.config.save_path || ""
            stopped.checked = !!win.config.paused
        }
        onSaved: { password.text = ""; if (hasFiles) start() }
        onUploaded: closeTimer.start()
        Component.onCompleted: start()
    }
    Timer { id: closeTimer; interval: 1400; onTriggered: if (!helper.configure) Qt.quit() }
    ColumnLayout {
        anchors.fill: parent; anchors.margins: 24
        spacing: 12
        transform: Translate { x: 0.001; y: 0.001 }
        Label { text: "qBittorrent Web UI"; font.pixelSize: 22; font.bold: true; renderType: Text.NativeRendering }
        Label { text: helper.status; Layout.fillWidth: true; wrapMode: Text.Wrap; renderType: Text.NativeRendering }
        BusyIndicator { running: helper.busy; visible: running; Layout.preferredHeight: 36 }
        ColumnLayout {
            visible: helper.configure || !helper.hasFiles
            enabled: !helper.busy
            Layout.fillWidth: true; spacing: 8
            Label { text: "Server URL"; renderType: Text.NativeRendering }
            TextField { id: server; Layout.fillWidth: true; text: win.config.url || "http://localhost:8080"; renderType: Text.NativeRendering; ToolTip.visible: hovered; ToolTip.text: "Full Web UI address; reverse proxy paths are supported." }
            Label { text: "Username"; renderType: Text.NativeRendering }
            TextField { id: username; Layout.fillWidth: true; text: win.config.username || ""; placeholderText: "Empty only if the server allows unauthenticated access"; renderType: Text.NativeRendering; ToolTip.visible: hovered; ToolTip.text: "Your qBittorrent Web UI login name." }
            Label { text: "Password (saved in the desktop keyring)"; renderType: Text.NativeRendering }
            TextField { id: password; Layout.fillWidth: true; echoMode: TextInput.Password; placeholderText: "Leave blank to keep the saved password"; renderType: Text.NativeRendering; ToolTip.visible: hovered; ToolTip.text: "Stored securely for this server and username, never in the settings file." }
            Label { text: "Download folder on the server"; renderType: Text.NativeRendering }
            TextField { id: folder; Layout.fillWidth: true; text: win.config.save_path || ""; placeholderText: "Empty uses qBittorrent’s default"; renderType: Text.NativeRendering; ToolTip.visible: hovered; ToolTip.text: "A path on the qBittorrent server, which may differ from this computer." }
            CheckBox {
                id: stopped; text: "Add torrents paused"; checked: !!win.config.paused
                contentItem: Text { text: stopped.text; leftPadding: stopped.indicator.width + stopped.spacing; verticalAlignment: Text.AlignVCenter; color: win.palette.text; renderType: Text.NativeRendering }
                ToolTip.visible: hovered; ToolTip.text: "Add torrents without starting downloads."
            }
        }
        Item { Layout.fillHeight: true }
        RowLayout {
            Layout.alignment: Qt.AlignRight
            Button { text: "Settings"; visible: helper.hasFiles && !helper.configure; enabled: !helper.busy; onClicked: helper.configure = true; ToolTip.visible: hovered; ToolTip.text: "Change the server, login and download options." }
            Button { text: "Close"; onClicked: Qt.quit(); ToolTip.visible: hovered; ToolTip.text: "Close Grove Torrent." }
            Button { text: "Save"; visible: helper.configure || !helper.hasFiles; enabled: !helper.busy; onClicked: helper.save(JSON.stringify({url: server.text, username: username.text, save_path: folder.text, paused: stopped.checked}), password.text); ToolTip.visible: hovered; ToolTip.text: helper.hasFiles ? "Save settings and retry this upload." : "Save settings for future torrent files." }
        }
    }
}
