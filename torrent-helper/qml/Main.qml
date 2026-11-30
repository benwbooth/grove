import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import GroveTorrent

// Grove Torrent: send .torrent files and magnet links to a torrent client's
// Web UI, local or remote. The hearth/macOS 26 look from Grove, Cairn and
// Canopy, with autotakeout's controls (G*, PushButton, Segmented) and
// grouped field cards. Covers every client
// Remote Torrent Adder supports (qBittorrent, Transmission, Deluge,
// ruTorrent, flood, BiglyBT, Porla, Tixati, rqbit, QNAP and Synology Download
// Station, Elementum, tTorrent).
ApplicationWindow {
    id: win
    width: settingsMode ? 620 : 460
    height: settingsMode ? 640 : 250
    minimumWidth: 440
    minimumHeight: settingsMode ? 560 : 230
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
            spacing: 14

            // ---- glass header ----
            GlassPanel {
                Layout.fillWidth: true
                Layout.preferredHeight: 72
                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 12
                    Rectangle {
                        width: 42; height: 42; radius: 10
                        gradient: Gradient {
                            GradientStop { position: 0; color: Qt.lighter(Theme.accent, 1.25) }
                            GradientStop { position: 1; color: Theme.accent }
                        }
                        GLabel {
                            anchors.centerIn: parent
                            text: "⇩"
                            font.pixelSize: 22
                            font.bold: true
                            color: Theme.accentText
                        }
                    }
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 1
                        GLabel {
                            text: "Grove Torrent"
                            font.pixelSize: Theme.title
                            font.weight: Font.DemiBold
                        }
                        GLabel {
                            Layout.fillWidth: true
                            text: client.name + " · " + (server.text || examples[client.id] || "")
                            font.pixelSize: Theme.small
                            color: Theme.fgSecondary
                            elide: Text.ElideMiddle
                        }
                    }
                    Segmented {
                        id: appSeg
                        current: Theme.mode === "dark" ? 1 : Theme.mode === "light" ? 2 : 0
                        model: [
                            { text: "Auto", tip: "Match Hearth's current light/dark setting" },
                            { text: "Dark", tip: "Always dark" },
                            { text: "Light", tip: "Always light" }
                        ]
                        onPicked: i => Theme.mode = i === 1 ? "dark" : i === 2 ? "light" : "auto"
                    }
                }
            }

            // ---- status ----
            RowLayout {
                Layout.fillWidth: true
                visible: helper.status !== "" || helper.busy
                spacing: 8
                BusyIndicator {
                    running: helper.busy
                    visible: running
                    Layout.preferredWidth: 20
                    Layout.preferredHeight: 20
                }
                GLabel {
                    Layout.fillWidth: true
                    wrapMode: Text.Wrap
                    elide: Text.ElideNone
                    text: helper.status
                }
            }

            // ---- files or magnet ----
            Rectangle {
                visible: helper.hasFiles
                Layout.fillWidth: true
                Layout.preferredHeight: Math.min(16 + fileList.length * Theme.rowHeight, 140)
                radius: Theme.glassRadius
                color: Theme.field
                border.color: Theme.separator
                ListView {
                    anchors.fill: parent
                    anchors.margins: 8
                    model: fileList
                    clip: true
                    delegate: GLabel {
                        width: ListView.view.width
                        height: Theme.rowHeight
                        leftPadding: 6
                        text: (modelData.magnet ? "🧲  " : "📄  ") + ("" + modelData.name).slice(0, 120)
                        elide: Text.ElideMiddle
                    }
                }
            }
            Rectangle {
                visible: !helper.hasFiles
                Layout.fillWidth: true
                implicitHeight: magnetCol.implicitHeight + 24
                radius: Theme.glassRadius
                color: Theme.field
                border.color: Theme.separator
                ColumnLayout {
                    id: magnetCol
                    anchors.fill: parent; anchors.margins: 14; spacing: 8
                    GLabel { text: "Add a Magnet Link"; font.weight: Font.DemiBold }
                    RowLayout {
                        Layout.fillWidth: true
                        spacing: 8
                        GField {
                            id: magnetField
                            Layout.fillWidth: true
                            placeholderText: "magnet:?xt=urn:btih:…"
                            tip: "Paste a magnet link to send it to the client."
                            enabled: !helper.busy
                            onAccepted: if (addMagnet.enabled) addMagnet.clicked()
                        }
                        PushButton {
                            id: addMagnet
                            text: "Add"
                            primary: true
                            tip: "Send this magnet link with the settings below."
                            enabled: !helper.busy && magnetField.text.trim() !== ""
                            onClicked: helper.add_magnet(currentJson(), password.text, magnetField.text.trim())
                        }
                    }
                }
            }

            // ---- settings: connection ----
            Rectangle {
                visible: settingsMode
                Layout.fillWidth: true
                implicitHeight: connCol.implicitHeight + 24
                radius: Theme.glassRadius
                color: Theme.field
                border.color: Theme.separator
                enabled: !helper.busy
                ColumnLayout {
                    id: connCol
                    anchors.fill: parent; anchors.margins: 14; spacing: 10
                    GLabel { text: "Torrent Client"; font.weight: Font.DemiBold }
                    RowLayout {
                        Layout.fillWidth: true; spacing: 8
                        ColumnLayout {
                            Layout.preferredWidth: 1; Layout.fillWidth: true; spacing: 4
                            GLabel { text: "Client"; font.pixelSize: Theme.small; color: Theme.fgSecondary }
                            GCombo {
                                id: clientBox
                                Layout.fillWidth: true
                                model: clients.map(c => c.name)
                                tip: "Which torrent program's Web UI to send to."
                                onCurrentIndexChanged: {
                                    client = clients[currentIndex] || clients[0]
                                    if (!server.text || Object.values(examples).includes(server.text))
                                        server.text = examples[client.id] || server.text
                                }
                            }
                        }
                        ColumnLayout {
                            Layout.preferredWidth: 1.4; Layout.fillWidth: true; spacing: 4
                            GLabel { text: "Server URL"; font.pixelSize: Theme.small; color: Theme.fgSecondary }
                            GField {
                                id: server
                                Layout.fillWidth: true
                                placeholderText: "http://localhost:8080"
                                tip: "Full Web UI address; reverse-proxy paths are supported."
                            }
                        }
                    }
                    GLabel {
                        visible: client.id === "deluge"
                        Layout.fillWidth: true
                        wrapMode: Text.Wrap; elide: Text.ElideNone
                        text: "Deluge logs in with the daemon password; the username is ignored."
                        font.pixelSize: Theme.small; color: Theme.fgSecondary
                    }
                    GLabel {
                        visible: client.id === "elementum" || client.id === "ttorrent"
                        Layout.fillWidth: true
                        wrapMode: Text.Wrap; elide: Text.ElideNone
                        text: "This client takes no label, folder or paused flag; leave the login blank if it needs none."
                        font.pixelSize: Theme.small; color: Theme.fgSecondary
                    }
                    RowLayout {
                        Layout.fillWidth: true; spacing: 8
                        ColumnLayout {
                            Layout.preferredWidth: 1; Layout.fillWidth: true; spacing: 4
                            GLabel { text: "Username"; font.pixelSize: Theme.small; color: Theme.fgSecondary }
                            GField {
                                id: username
                                Layout.fillWidth: true
                                placeholderText: "Empty only if the server allows it"
                                tip: "Web UI login name."
                            }
                        }
                        ColumnLayout {
                            Layout.preferredWidth: 1; Layout.fillWidth: true; spacing: 4
                            GLabel { text: "Password (kept in the keyring)"; font.pixelSize: Theme.small; color: Theme.fgSecondary }
                            GField {
                                id: password
                                Layout.fillWidth: true
                                echoMode: TextInput.Password
                                placeholderText: "Leave blank to keep the saved one"
                                tip: "Stored in the system keyring, never in the settings file."
                            }
                        }
                    }
                }
            }

            // ---- settings: downloads ----
            Rectangle {
                visible: settingsMode && (client.dir || client.label || client.paused || client.id === "qbittorrent" || client.id === "rutorrent")
                Layout.fillWidth: true
                implicitHeight: dlCol.implicitHeight + 24
                radius: Theme.glassRadius
                color: Theme.field
                border.color: Theme.separator
                enabled: !helper.busy
                ColumnLayout {
                    id: dlCol
                    anchors.fill: parent; anchors.margins: 14; spacing: 10
                    GLabel { text: "New Torrents"; font.weight: Font.DemiBold }
                    RowLayout {
                        Layout.fillWidth: true; spacing: 8
                        visible: client.dir || client.label
                        ColumnLayout {
                            visible: client.dir
                            Layout.preferredWidth: 1.4; Layout.fillWidth: true; spacing: 4
                            GLabel { text: "Download folder on the server"; font.pixelSize: Theme.small; color: Theme.fgSecondary }
                            GField {
                                id: folder
                                Layout.fillWidth: true
                                placeholderText: "Empty uses the client's default"
                                tip: "Path as the torrent client sees it, on its own machine."
                            }
                        }
                        ColumnLayout {
                            visible: client.label
                            Layout.preferredWidth: 1; Layout.fillWidth: true; spacing: 4
                            GLabel {
                                text: client.id === "qbittorrent" ? "Category" : client.id === "flood" ? "Tags" : "Label"
                                font.pixelSize: Theme.small; color: Theme.fgSecondary
                            }
                            GField {
                                id: labelField
                                Layout.fillWidth: true
                                placeholderText: "Optional"
                                tip: "Filed under this in the client."
                            }
                        }
                    }
                    Rectangle {
                        visible: (client.dir || client.label) && (stopped.visible || forceStart.visible || noNamePath.visible)
                        Layout.fillWidth: true; height: 1; color: Theme.separator
                    }
                    GCheck {
                        id: stopped
                        visible: client.paused
                        Layout.fillWidth: true
                        text: "Add torrents paused"
                        tip: "Added stopped; start them yourself in the client."
                    }
                    GCheck {
                        id: forceStart
                        visible: client.id === "qbittorrent"
                        Layout.fillWidth: true
                        text: "Force start (bypass queueing)"
                        tip: "Start right away even when the queue is full."
                    }
                    GCheck {
                        id: noNamePath
                        visible: client.id === "rutorrent"
                        Layout.fillWidth: true
                        text: "Don't append the torrent's own folder name"
                        tip: "Save straight into the download folder."
                    }
                }
            }

            Item { Layout.fillHeight: true }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8
                PushButton {
                    text: "Test Connection"
                    visible: settingsMode
                    enabled: !helper.busy
                    tip: "Check the server address and login."
                    onClicked: helper.test(currentJson(), password.text)
                }
                Item { Layout.fillWidth: true }
                PushButton {
                    text: "Settings…"
                    visible: helper.hasFiles && !helper.configure
                    enabled: !helper.busy
                    tip: "Change the client, server, login and download options."
                    onClicked: helper.configure = true
                }
                PushButton {
                    text: "Close"
                    tip: "Close Grove Torrent."
                    onClicked: Qt.quit()
                }
                PushButton {
                    text: helper.hasFiles ? "Save & Retry" : "Save"
                    visible: settingsMode
                    primary: true
                    enabled: !helper.busy
                    tip: helper.hasFiles ? "Save settings and retry this upload." : "Save settings for future torrent files."
                    onClicked: helper.save(currentJson(), password.text)
                }
            }
        }
    }
}
