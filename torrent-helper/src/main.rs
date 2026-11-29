mod bridge;
mod client;
#[path = "../../src/secrets.rs"]
mod secrets;
use cxx_qt_lib::{QQmlApplicationEngine, QString, QUrl};
fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    if args.iter().any(|s| s == "--help") {
        println!("grove-torrent [--configure] [FILE.torrent ...]\nUploads torrents to the configured qBittorrent Web UI.\nWithout files, opens settings. Passwords are saved in the desktop keyring.");
        return;
    }
    if args.iter().any(|s| s == "--password-stdin") {
        use std::io::Read;
        let result = (|| {
            let c = client::load()?;
            let mut password = String::new();
            std::io::stdin()
                .take(65536)
                .read_to_string(&mut password)
                .map_err(|e| e.to_string())?;
            secrets::store(&c.secret_key()?, password.trim_end_matches(['\r', '\n']))
        })();
        if let Err(e) = result {
            eprintln!("{e}");
            std::process::exit(1);
        }
        return;
    }
    let mut paths = Vec::new();
    for arg in args.iter().filter(|s| s.as_str() != "--configure") {
        if arg.trim_start().to_lowercase().starts_with("magnet:") {
            paths.push(arg.trim().to_string());
            continue;
        }
        let path = if arg.starts_with("file:") {
            QUrl::from(arg.as_str())
                .to_local_file()
                .unwrap_or_default()
                .to_string()
        } else {
            arg.clone()
        };
        paths.push(
            std::env::current_dir()
                .unwrap_or_default()
                .join(path)
                .to_string_lossy()
                .into_owned(),
        );
    }
    bridge::PATHS.set(paths).unwrap();
    bridge::CONFIGURE
        .set(args.iter().any(|s| s == "--configure"))
        .unwrap();
    if let Some(p) = option_env!("TORRENT_PLUGINS") {
        std::env::set_var("QT_PLUGIN_PATH", p);
    }
    bridge::ffi::create_app();
    let mut engine = QQmlApplicationEngine::new();
    let mut e = engine.as_mut().unwrap();
    if let Some(p) = option_env!("TORRENT_QML") {
        e.as_mut().add_import_path(&QString::from(p));
    }
    e.load(&QUrl::from("qrc:/qt/qml/GroveTorrent/qml/Main.qml"));
    std::process::exit(bridge::ffi::exec_app());
}
