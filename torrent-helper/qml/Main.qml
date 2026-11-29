import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import GroveTorrent

// Grove Torrent: send .torrent files and magnet links to a torrent client's
// Web UI, local or remote. The hearth/macOS 26 look from Grove, Cairn and
// Canopy: glass header, rounded fields, accent actions. Covers every client
// Remote Torrent Adder supports (qBittorrent, Transmission, Deluge,
// ruTorrent, flood, BiglyBT, Porla, Tixati, rqbit, QNAP and Synology Download
// Station, Elementum, tTorrent).
ApplicationWindow {
    id: win
    width: settingsMode ? 620 : 460
    height: settingsMode ? 700 : 250
    minimumWidth: 440
    minimumHeight: settingsMode ? 640 : 230
    visible: true
    title: "Grove Torrent"
    color: Theme.window

    property bool settingsMode: helper.configure || !helper.hasFiles
    property var config: {
        try { return JSON.parse(helper.settings || "{}") } catch (e) { return {} }
    }
    property var fileList: {
        try { return JSON.parse(helper.files || "[]") } catch (e) { return [] }
    }
    // (id, name, label?, dir?, paused?) — mirrors client.rs CLIENTS.
    property var clients: [
        { id: "qbittorrent", name: "qBittorrent", label: true, dir: true, paused: true },
        { id: "transmission", name: "Transmission", label: true, dir: true, paused: true },
        { id: "deluge", name: "Deluge", label: true, dir: true, paused: true },
        { id: "rutorrent", name: "ruTorrent", label: true, dir: true, paused: true },
        { id: "flood", name: "flood", label: true, dir: true, paused: true },
        { id: "biglybt", name: "BiglyBT", label: true, dir: false, paused: true },
        { id: "porla", name: "Porla", label: true, dir: true, paused: false },
        { id: "tixati", name: "Tixati", label: false, dir: false, paused: true },
        { id: "rqbit", name: "rqbit", label: false, dir: true, paused: true },
        { id: "qnap-download-station", name: "QNAP Download Station", label: false, dir: true, paused: false },
        { id: "synology-download-station", name: "Synology Download Station", label: false, dir: true, paused: false },
        { id: "elementum", name: "Elementum", label: false, dir: false, paused: false },
        { id: "ttorrent", name: "tTorrent", label: false, dir: false, paused: false }
    ]
    property var client: clients[0]
    property var examples: ({
        "qbittorrent": "http://localhost:8080",
        "transmission": "http://localhost:9091",
        "deluge": "http://localhost:8112",
        "rutorrent": "http://localhost/rutorrent",
        "flood": "http://localhost:3000",
        "biglybt": "http://localhost:9091",
        "porla": "http://localhost:1337",
        "tixati": "http://localhost:8888",
        "rqbit": "http://localhost:3030",
        "qnap-download-station": "http://nas:8080",
        "synology-download-station": "http://nas:5000",
        "elementum": "http://localhost:65220",
        "ttorrent": "http://phone:8080"
    })
    function pickClient(id) {
        for (const c of clients) if (c.id === id) return c
        return clients[0]
    }
    function currentJson() {
        return JSON.stringify({
            client: client.id,
            url: server.text.trim(),
            username: username.text,
            save_path: folder.text,
            label: labelField.text,
            paused: stopped.checked,
            force_start: forceStart.checked,
            dont_add_path: noNamePath.checked
        })
    }
    function syncFromConfig() {
        let cfg = {}
        try { cfg = JSON.parse(helper.settings || "{}") } catch (e) {}
        win.config = cfg
        client = pickClient(cfg.client || "qbittorrent")
        clientBox.currentIndex = Math.max(0, clients.findIndex(c => c.id === client.id))
        server.text = cfg.url || examples[client.id] || "http://localhost:8080"
        username.text = cfg.username || ""
        folder.text = cfg.save_path || ""
        labelField.text = cfg.label || ""
        stopped.checked = !!cfg.paused
        forceStart.checked = !!cfg.force_start
        noNamePath.checked = !!cfg.dont_add_path
    }

    TorrentHelper {
        id: helper
        onSettingsChanged: { syncFromConfig() }
        onSaved: { password.text = ""; if (hasFiles) start() }
        onUploaded: closeTimer.start()
        onTested: ok => {}
        Component.onCompleted: { syncFromConfig(); start() }
    }
    Timer { id: closeTimer; interval: 1400; onTriggered: if (!helper.configure) Qt.quit() }

    Item {
        anchors.fill: parent
        transform: Translate { x: 0.001; y: 0.001 }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            spacing: 12

            // ---- glass header ----
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 76
                radius: Theme.glassRadius
                color: Theme.glass
                border.width: 1
                border.color: Theme.glassEdge
                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 12
                    Rectangle {
                        width: 44; height: 44; radius: 11
                        gradient: Gradient {
                            GradientStop { position: 0; color: Qt.lighter(Theme.accent, 1.25) }
                            GradientStop { position: 1; color: Theme.accent }
                        }
                        Text {
                            anchors.centerIn: parent
                            text: "⇩"
                            font.pixelSize: 24
                            font.bold: true
                            color: Theme.accentText
                            renderType: Text.NativeRendering
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 1
                        Text {
                            text: "Grove Torrent"
                            font.family: Theme.family
                            font.pixelSize: Theme.title
                            font.bold: true
                            color: Theme.fg
                            renderType: Text.NativeRendering
                        }
                        Text {
                            text: client.name + " · " + (server.text || examples[client.id] || "")
                            font.family: Theme.family
                            font.pixelSize: Theme.caption
                            color: Theme.fgSecondary
                            elide: Text.ElideMiddle
                            Layout.fillWidth: true
                            renderType: Text.NativeRendering
                        }
                    }
                    Button {
                        text: Theme.mode === "dark" ? "☾" : Theme.mode === "light" ? "☀" : "◐"
                        font.pixelSize: 15
                        implicitWidth: Theme.controlHeight
                        implicitHeight: Theme.controlHeight
                        hoverEnabled: true
                        ToolTip.visible: hovered
                        ToolTip.text: "Appearance: " + Theme.mode + " (click to change)"
                        background: Rectangle {
                            radius: height / 2
                            color: parent.hovered ? Theme.hover : "transparent"
                        }
                        contentItem: Text {
                            text: parent.text
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            color: Theme.fgSecondary
                            renderType: Text.NativeRendering
                        }
                        onClicked: Theme.mode = Theme.mode === "auto" ? "dark" : Theme.mode === "dark" ? "light" : "auto"
                    }
                }
            }

            // ---- status ----
            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                BusyIndicator {
                    running: helper.busy
                    visible: running
                    Layout.preferredWidth: 22
                    Layout.preferredHeight: 22
                }
                Text {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: helper.status
                    font.family: Theme.family
                    font.pixelSize: Theme.body
                    color: Theme.fg
                    renderType: Text.NativeRendering
                }
            }

            // ---- files or magnet ----
            Rectangle {
                visible: helper.hasFiles
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(30 + fileList.length * 26, 134)
                radius: Theme.radius
                color: Theme.field
                ListView {
                    anchors.fill: parent
                    anchors.margins: 6
                    model: fileList
                    clip: true
                    delegate: RowLayout {
                        width: ListView.view.width - 12
                        spacing: 8
                        Text {
                            text: (modelData.magnet ? "🧲 " : "📄 ") + ("" + modelData.name).slice(0, 120)
                            font.family: Theme.family
                            font.pixelSize: Theme.body
                            color: Theme.fg
                            elide: Text.ElideMiddle
                            Layout.fillWidth: true
                            renderType: Text.NativeRendering
                        }
                    }
                }
            }
            ColumnLayout {
                visible: !helper.hasFiles
                Layout.fillWidth: true
                spacing: 6
                Text {
                    text: "Magnet link"
                    font.family: Theme.family
                    font.pixelSize: Theme.small
                    color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    TextField {
                        id: magnetField
                        Layout.fillWidth: true
                        placeholderText: "magnet:?xt=urn:btih:…"
                        placeholderTextColor: Theme.fgTertiary
                        font.family: Theme.family
                        font.pixelSize: Theme.body
                        color: Theme.fg
                        selectionColor: Theme.accent
                        renderType: Text.NativeRendering
                        enabled: !helper.busy
                        background: Rectangle {
                            radius: height / 2
                            color: Theme.field
                            border.width: activeFocus ? 2 : 0
                            border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                        }
                    }
                    Button {
                        text: "Add"
                        enabled: !helper.busy && magnetField.text.trim() !== ""
                        implicitHeight: Theme.controlHeight
                        background: Rectangle {
                            radius: height / 2
                            color: parent.enabled ? (parent.hovered ? Qt.darker(Theme.accent, 1.1) : Theme.accent) : Theme.field
                        }
                        contentItem: Text {
                            text: parent.text
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                            font.family: Theme.family
                            font.pixelSize: Theme.body
                            font.bold: true
                            color: parent.enabled ? Theme.accentText : Theme.fgDisabled
                            renderType: Text.NativeRendering
                        }
                        onClicked: helper.add_magnet(currentJson(), password.text, magnetField.text.trim())
                    }
                }
            }

            // ---- settings ----
            ColumnLayout {
                visible: settingsMode
                Layout.fillWidth: true
                spacing: 6
                enabled: !helper.busy

                Text {
                    text: "Client"
                    font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                ComboBox {
                    id: clientBox
                    Layout.fillWidth: true
                    model: clients.map(c => c.name)
                    font.family: Theme.family
                    font.pixelSize: Theme.body
                    background: Rectangle { radius: height / 2; color: Theme.field }
                    contentItem: Text {
                        leftPadding: 12
                        verticalAlignment: Text.AlignVCenter
                        text: parent.displayText
                        font.family: Theme.family
                        font.pixelSize: Theme.body
                        color: Theme.fg
                        elide: Text.ElideRight
                        renderType: Text.NativeRendering
                    }
                    popup: Popup {
                        width: parent.width
                        padding: 4
                        background: Rectangle { radius: Theme.radius; color: Theme.glassMenu; border.width: 1; border.color: Theme.glassEdge }
                        contentItem: ListView {
                            implicitHeight: Math.min(contentHeight, 300)
                            clip: true
                            model: parent.parent.model
                            delegate: ItemDelegate {
                                width: ListView.view.width
                                text: modelData
                                font.family: Theme.family
                                font.pixelSize: Theme.body
                                highlighted: ListView.view.currentIndex === index
                                background: Rectangle {
                                    radius: Theme.radius
                                    color: highlighted ? Theme.accent : (hovered ? Theme.hover : "transparent")
                                }
                                contentItem: Text {
                                    text: parent.text
                                    color: parent.highlighted ? Theme.accentText : Theme.fg
                                    renderType: Text.NativeRendering
                                }
                                onClicked: { clientBox.currentIndex = index; clientBox.popup.close() }
                            }
                        }
                    }
                    onCurrentIndexChanged: {
                        client = clients[currentIndex] || clients[0]
                        if (!server.text || Object.values(examples).includes(server.text))
                            server.text = examples[client.id] || server.text
                    }
                }
                Text {
                    visible: client.id === "deluge"
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: "Deluge logs in with the daemon password; the username is ignored."
                    font.family: Theme.family; font.pixelSize: Theme.caption; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                Text {
                    visible: client.id === "elementum" || client.id === "ttorrent"
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    text: "This client takes no label, folder or paused flag; leave the login blank if it needs none."
                    font.family: Theme.family; font.pixelSize: Theme.caption; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }

                Text {
                    text: "Server URL"
                    font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                TextField {
                    id: server
                    Layout.fillWidth: true
                    placeholderText: "http://localhost:8080"
                    placeholderTextColor: Theme.fgTertiary
                    font.family: Theme.family; font.pixelSize: Theme.body
                    color: Theme.fg; selectionColor: Theme.accent
                    renderType: Text.NativeRendering
                    ToolTip.visible: hovered; ToolTip.text: "Full Web UI address; reverse-proxy paths are supported."
                    background: Rectangle {
                        radius: height / 2; color: Theme.field
                        border.width: activeFocus ? 2 : 0
                        border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                    }
                }
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 6
                        Text {
                            text: "Username"
                            font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                            renderType: Text.NativeRendering
                        }
                        TextField {
                            id: username
                            Layout.fillWidth: true
                            placeholderText: "Empty only if the server allows it"
                            placeholderTextColor: Theme.fgTertiary
                            font.family: Theme.family; font.pixelSize: Theme.body
                            color: Theme.fg; selectionColor: Theme.accent
                            renderType: Text.NativeRendering
                            background: Rectangle {
                                radius: height / 2; color: Theme.field
                                border.width: activeFocus ? 2 : 0
                                border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                            }
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 6
                        Text {
                            text: "Password (keyring)"
                            font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                            renderType: Text.NativeRendering
                        }
                        TextField {
                            id: password
                            Layout.fillWidth: true
                            echoMode: TextInput.Password
                            placeholderText: "Leave blank to keep the saved one"
                            placeholderTextColor: Theme.fgTertiary
                            font.family: Theme.family; font.pixelSize: Theme.body
                            color: Theme.fg; selectionColor: Theme.accent
                            renderType: Text.NativeRendering
                            background: Rectangle {
                                radius: height / 2; color: Theme.field
                                border.width: activeFocus ? 2 : 0
                                border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                            }
                        }
                    }
                }
                Text {
                    visible: client.dir
                    text: "Download folder on the server"
                    font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                TextField {
                    id: folder
                    visible: client.dir
                    Layout.fillWidth: true
                    placeholderText: "Empty uses the client's default"
                    placeholderTextColor: Theme.fgTertiary
                    font.family: Theme.family; font.pixelSize: Theme.body
                    color: Theme.fg; selectionColor: Theme.accent
                    renderType: Text.NativeRendering
                    background: Rectangle {
                        radius: height / 2; color: Theme.field
                        border.width: activeFocus ? 2 : 0
                        border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                    }
                }
                Text {
                    visible: client.label
                    text: client.id === "qbittorrent" ? "Category" : client.id === "flood" ? "Tags" : "Label"
                    font.family: Theme.family; font.pixelSize: Theme.small; color: Theme.fgSecondary
                    renderType: Text.NativeRendering
                }
                TextField {
                    id: labelField
                    visible: client.label
                    Layout.fillWidth: true
                    placeholderText: "Optional"
                    placeholderTextColor: Theme.fgTertiary
                    font.family: Theme.family; font.pixelSize: Theme.body
                    color: Theme.fg; selectionColor: Theme.accent
                    renderType: Text.NativeRendering
                    background: Rectangle {
                        radius: height / 2; color: Theme.field
                        border.width: activeFocus ? 2 : 0
                        border.color: Qt.rgba(Theme.accent.r, Theme.accent.g, Theme.accent.b, 0.7)
                    }
                }
                CheckBox {
                    id: stopped
                    visible: client.paused
                    text: "Add torrents paused"
                    font.family: Theme.family; font.pixelSize: Theme.body
                    contentItem: Text {
                        text: parent.text; leftPadding: parent.indicator.width + parent.spacing
                        verticalAlignment: Text.AlignVCenter
                        color: Theme.fg; font.family: Theme.family; font.pixelSize: Theme.body
                        renderType: Text.NativeRendering
                    }
                }
                CheckBox {
                    id: forceStart
                    visible: client.id === "qbittorrent"
                    text: "Force start (bypass queueing)"
                    font.family: Theme.family; font.pixelSize: Theme.body
                    contentItem: Text {
                        text: parent.text; leftPadding: parent.indicator.width + parent.spacing
                        verticalAlignment: Text.AlignVCenter
                        color: Theme.fg; font.family: Theme.family; font.pixelSize: Theme.body
                        renderType: Text.NativeRendering
                    }
                }
                CheckBox {
                    id: noNamePath
                    visible: client.id === "rutorrent"
                    text: "Don't append the torrent's own folder name"
                    font.family: Theme.family; font.pixelSize: Theme.body
                    contentItem: Text {
                        text: parent.text; leftPadding: parent.indicator.width + parent.spacing
                        verticalAlignment: Text.AlignVCenter
                        color: Theme.fg; font.family: Theme.family; font.pixelSize: Theme.body
                        renderType: Text.NativeRendering
                    }
                }
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.alignment: Qt.AlignRight
                spacing: 8
                Button {
                    text: "Test"
                    visible: settingsMode
                    enabled: !helper.busy
                    implicitHeight: Theme.controlHeight
                    ToolTip.visible: hovered; ToolTip.text: "Check the server address and login."
                    background: Rectangle { radius: height / 2; color: parent.hovered ? Theme.hover : Theme.field }
                    contentItem: Text {
                        text: parent.text; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        font.family: Theme.family; font.pixelSize: Theme.body; color: Theme.fg
                        renderType: Text.NativeRendering
                    }
                    onClicked: helper.test(currentJson(), password.text)
                }
                Button {
                    text: "Settings"
                    visible: helper.hasFiles && !helper.configure
                    enabled: !helper.busy
                    implicitHeight: Theme.controlHeight
                    ToolTip.visible: hovered; ToolTip.text: "Change the client, server, login and download options."
                    background: Rectangle { radius: height / 2; color: parent.hovered ? Theme.hover : Theme.field }
                    contentItem: Text {
                        text: parent.text; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        font.family: Theme.family; font.pixelSize: Theme.body; color: Theme.fg
                        renderType: Text.NativeRendering
                    }
                    onClicked: helper.configure = true
                }
                Button {
                    text: "Close"
                    implicitHeight: Theme.controlHeight
                    background: Rectangle { radius: height / 2; color: parent.hovered ? Theme.hover : Theme.field }
                    contentItem: Text {
                        text: parent.text; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        font.family: Theme.family; font.pixelSize: Theme.body; color: Theme.fg
                        renderType: Text.NativeRendering
                    }
                    onClicked: Qt.quit()
                }
                Button {
                    text: helper.hasFiles ? "Save & Retry" : "Save"
                    visible: settingsMode
                    enabled: !helper.busy
                    implicitHeight: Theme.controlHeight
                    implicitWidth: 130
                    ToolTip.visible: hovered
                    ToolTip.text: helper.hasFiles ? "Save settings and retry this upload." : "Save settings for future torrent files."
                    background: Rectangle {
                        radius: height / 2
                        color: parent.enabled ? (parent.hovered ? Qt.darker(Theme.accent, 1.1) : Theme.accent) : Theme.field
                    }
                    contentItem: Text {
                        text: parent.text; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter
                        font.family: Theme.family; font.pixelSize: Theme.body; font.bold: true
                        color: parent.enabled ? Theme.accentText : Theme.fgDisabled
                        renderType: Text.NativeRendering
                    }
                    onClicked: helper.save(currentJson(), password.text)
                }
            }
        }
    }
}
