use crate::client::{self, Config};
use cxx_qt::{CxxQtType, Threading};
use cxx_qt_lib::QString;
use std::{pin::Pin, sync::OnceLock};
pub static PATHS: OnceLock<Vec<String>> = OnceLock::new();
pub static CONFIGURE: OnceLock<bool> = OnceLock::new();
#[cxx_qt::bridge]
pub mod ffi {
    unsafe extern "C++" {
        include!("cxx-qt-lib/qstring.h");
        type QString = cxx_qt_lib::QString;
        include!("app.h");
        fn create_app();
        fn exec_app() -> i32;
    }
    impl cxx_qt::Threading for TorrentHelper {}
    extern "RustQt" {
        #[qobject]
        #[qml_element]
        #[qproperty(QString, settings)]
        #[qproperty(QString, status)]
        #[qproperty(bool, busy)]
        #[qproperty(bool, has_files, cxx_name = "hasFiles")]
        #[qproperty(bool, configure)]
        type TorrentHelper = super::Helper;
        #[qinvokable]
        fn start(self: Pin<&mut TorrentHelper>);
        #[qinvokable]
        fn save(self: Pin<&mut TorrentHelper>, json: &QString, password: &QString);
        #[qsignal]
        fn saved(self: Pin<&mut TorrentHelper>);
        #[qsignal]
        fn uploaded(self: Pin<&mut TorrentHelper>);
    }
}
pub struct Helper {
    settings: QString,
    status: QString,
    busy: bool,
    has_files: bool,
    configure: bool,
}
impl Default for Helper {
    fn default() -> Self {
        // Disk work happens in start/load below on the worker.
        Self {
            settings: QString::from(serde_json::to_string(&Config::default()).unwrap()),
            status: QString::from("Ready"),
            busy: false,
            has_files: !PATHS.get().is_none_or(Vec::is_empty),
            configure: *CONFIGURE.get().unwrap_or(&false),
        }
    }
}
impl ffi::TorrentHelper {
    pub fn start(mut self: Pin<&mut Self>) {
        if self.rust().busy {
            return;
        }
        self.as_mut().set_busy(true);
        self.as_mut()
            .set_status(QString::from("Connecting to qBittorrent…"));
        let qt = self.qt_thread();
        let configure = self.rust().configure;
        std::thread::spawn(move || {
            let result = client::load().and_then(|c| {
                let json = serde_json::to_string(&c).unwrap();
                let _ = qt.queue(move |mut g| g.as_mut().set_settings(QString::from(json)));
                if configure || PATHS.get().is_none_or(Vec::is_empty) {
                    return Ok(false);
                }
                let pw = if c.username.is_empty() {
                    None
                } else {
                    crate::secrets::lookup(&c.secret_key()?)
                };
                client::upload(&c, PATHS.get().unwrap(), pw.as_deref()).map(|_| true)
            });
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok(true) => {
                        g.as_mut().set_status(QString::from("Added to qBittorrent"));
                        g.as_mut().uploaded();
                    }
                    Ok(false) => g
                        .as_mut()
                        .set_status(QString::from("Configure qBittorrent, then save.")),
                    Err(e) => {
                        g.as_mut().set_configure(true);
                        g.as_mut().set_status(QString::from(e));
                    }
                }
            });
        });
    }
    pub fn save(mut self: Pin<&mut Self>, json: &QString, password: &QString) {
        if self.rust().busy {
            return;
        }
        let json = json.to_string();
        let password = password.to_string();
        self.as_mut().set_busy(true);
        let qt = self.qt_thread();
        std::thread::spawn(move || {
            let result = (|| {
                let c: Config = serde_json::from_str(&json).map_err(|e| e.to_string())?;
                c.base()?;
                if !password.is_empty() {
                    crate::secrets::store(&c.secret_key()?, &password)?;
                }
                client::save(&c)
            })();
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok(()) => {
                        g.as_mut().set_settings(QString::from(json));
                        g.as_mut().set_configure(false);
                        g.as_mut().set_status(QString::from("Settings saved"));
                        g.as_mut().saved();
                    }
                    Err(e) => g.as_mut().set_status(QString::from(e)),
                }
            });
        });
    }
}
