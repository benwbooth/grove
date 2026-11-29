# Grove

A Finder-style file manager with Dolphin's power, for Linux. Rust + Qt Quick
(cxx-qt), no KDE or GNOME libraries. Made for the arbor window manager and
the hearth shell (macOS 26 look), but it runs on any desktop.

See FEATURES.md for the Finder/Dolphin parity checklist, and press F1 in
grove for help and every shortcut.

## Build

    nix develop -c cargo build          # dev build (target/debug/grove)
    nix develop -c cargo test --workspace
    nix build                           # the package

## License

MIT

## What's in it

Finder's look and habits (glass sidebar, icon/list/column/gallery views,
Quick Look on Space, tags, Get Info, Smart Folders, previous versions from
snapshots, share to nearby devices over LocalSend) with Dolphin's power
(split view, filter bar, terminal/information/folders panels, tabs, git
actions, service menus, ratings, checksums, archives as folders, remote
places, undo for everything). FEATURES.md has the full checklist.

## Performance

A folder of 100 000 files (dev build, offscreen): listed, stat'ed, typed
and tagged in ~0.6 s on a background thread; the first items show after
~120 ms. UI-thread time per step (`GROVE_PERF=1`): batches 11–16 ms each,
the final sort + diff 54 ms, typing in the filter bar 26 ms. Views are
virtualized, so scrolling costs the same as in a small folder; thumbnails
are generated newest-request-first on a thread pool and dropped when they
scroll away before starting.

## Install (NixOS)

See docs/NIXOS.md.

Filename filters in open/save dialogs, the folder filter bar, archive windows,
search and Smart Folders share the same case-insensitive wildcard syntax:
`*`, `?`, `[abc]`, `[a-z]` and `[!abc]`. Patterns match the whole filename;
typed name filters keep their usual substring matching for plain words. Use
`[[]` and `[]]` to match
literal brackets, for example `[[]notes[]].txt` matches `[notes].txt`.

### Grove Torrent

`grove-torrent` is a small standalone Rust/cxx-qt app that sends `.torrent`
files and magnet links to a torrent client's Web UI, covering every client
Remote Torrent Adder supports: qBittorrent, Transmission, Deluge, ruTorrent,
flood, BiglyBT, Porla, Tixati, rqbit, QNAP and Synology Download Station,
Elementum and tTorrent. Run it without files (or with `--configure`) to pick
the client and set the server URL, username, server-side download folder,
label/category and whether new torrents start paused. The default server is
`http://localhost:8080` (qBittorrent). Passwords are saved in the desktop
keyring for the client, server and username, never in the JSON settings
(`~/.config/grove-torrent/settings.json`). Leave the password field blank to
keep the saved password. An empty username is only for servers configured to
allow unauthenticated access.

Build with `nix develop -c cargo build -p grove-torrent`. The Nix package
installs the helper and its desktop entry alongside Grove. Set **Grove
Torrent** as the default application for `application/x-bittorrent` to upload
files by opening them from any file manager or browser. Alternatively, use
`grove-torrent FILE.torrent ...` (magnet links work too). Successful uploads
close automatically; failures leave the settings window open for correction
and retry. Opening settings without files never uploads anything. To provision
a password without putting it in command arguments, pipe it to
`grove-torrent --password-stdin` after configuring the server and username.

Client integrations mirror Remote Torrent Adder's
(`src/webuis/`, MIT): qBittorrent's cookie-authenticated
[Web UI API](https://github.com/qbittorrent/qBittorrent/wiki/WebUI-API-(qBittorrent-5.0))
(4.1+ servers), Transmission/BiglyBT RPC with session ids, Deluge's
authenticated JSON API, ruTorrent's addtorrent endpoint, flood's and Porla's
token/session APIs, Tixati's and tTorrent's form endpoints, Elementum's
playuri endpoint, rqbit's REST API, and the QNAP/Synology Download Station
login + task APIs.
