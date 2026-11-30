use cxx_qt_build::{CxxQtBuilder, QmlFile, QmlModule};
fn main() {
    if std::env::var_os("QMAKE").is_none() {
        let local = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join("../.qt-env/bin/qmake");
        if local.exists() {
            std::env::set_var("QMAKE", local);
        }
    }
    let qmake = std::env::var("QMAKE").unwrap_or_else(|_| "qmake6".into());
    for (qt, var) in [
        ("QT_INSTALL_QML", "TORRENT_QML"),
        ("QT_INSTALL_PLUGINS", "TORRENT_PLUGINS"),
    ] {
        if let Ok(o) = std::process::Command::new(&qmake)
            .args(["-query", qt])
            .output()
        {
            println!(
                "cargo::rustc-env={var}={}",
                String::from_utf8_lossy(&o.stdout).trim()
            );
        }
    }
    CxxQtBuilder::new_qml_module(
        QmlModule::new("GroveTorrent").qml_files([
            QmlFile::from("qml/Main.qml"),
            QmlFile::from("qml/Theme.qml").singleton(true),
            QmlFile::from("qml/GCheck.qml"),
            QmlFile::from("qml/GCombo.qml"),
            QmlFile::from("qml/GField.qml"),
            QmlFile::from("qml/GLabel.qml"),
            QmlFile::from("qml/GlassPanel.qml"),
            QmlFile::from("qml/GTip.qml"),
            QmlFile::from("qml/MacComboItem.qml"),
            QmlFile::from("qml/MacComboPopup.qml"),
            QmlFile::from("qml/MacMenuBackground.qml"),
            QmlFile::from("qml/MacMenuStyle.qml"),
            QmlFile::from("qml/PushButton.qml"),
            QmlFile::from("qml/Segmented.qml"),
        ]),
    )
    .crate_include_root(None)
    .include_dir("include")
    .qt_module("Quick")
    .qt_module("QuickControls2")
    .cpp_file("cpp/app.cpp")
    .file("src/bridge.rs")
    .build();
}
