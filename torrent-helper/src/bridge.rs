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
        #[qproperty(QString, files)]
        type TorrentHelper = super::Helper;
        #[qinvokable]
        fn start(self: Pin<&mut TorrentHelper>);
        #[qinvokable]
        fn save(self: Pin<&mut TorrentHelper>, json: &QString, password: &QString);
        #[qinvokable]
        fn test(self: Pin<&mut TorrentHelper>, json: &QString, password: &QString);
        #[qinvokable]
        fn add_magnet(self: Pin<&mut TorrentHelper>, json: &QString, password: &QString, magnet: &QString);
        #[qsignal]
        fn saved(self: Pin<&mut TorrentHelper>);
        #[qsignal]
        fn uploaded(self: Pin<&mut TorrentHelper>);
        #[qsignal]
        fn tested(self: Pin<&mut TorrentHelper>, ok: bool);
    }
}
pub struct Helper {
    settings: QString,
    status: QString,
    busy: bool,
    has_files: bool,
    configure: bool,
    files: QString,
}
fn paths_json() -> String {
    let list: Vec<serde_json::Value> = PATHS
        .get()
        .map(|v| v.as_slice())
        .unwrap_or(&[])
        .iter()
        .map(|p| {
            let magnet = p.trim_start().to_lowercase().starts_with("magnet:");
            let name = if magnet {
                p.trim().to_string()
            } else {
                std::path::Path::new(p)
                    .file_name()
                    .map(|s| s.to_string_lossy().into_owned())
                    .unwrap_or_else(|| p.clone())
            };
            serde_json::json!({"path": p, "name": name, "magnet": magnet})
        })
        .collect();
    serde_json::to_string(&list).unwrap_or_else(|_| "[]".into())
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
            files: QString::from(paths_json()),
        }
    }
}
/// Stored password for a config: the per-client key, falling back to the
/// pre-multi-client key (qBittorrent) so existing users keep working.
fn stored_password(c: &Config) -> Result<Option<String>, String> {
    if let Ok(key) = c.secret_key() {
        if let Some(pw) = crate::secrets::lookup(&key) {
            if !pw.is_empty() {
                return Ok(Some(pw));
            }
        }
    }
    if let Ok(legacy) = c.legacy_secret_key() {
        if let Some(pw) = crate::secrets::lookup(&legacy) {
            if !pw.is_empty() {
                return Ok(Some(pw));
            }
        }
    }
    Ok(None)
}
fn client_name(c: &Config) -> String {
    crate::client::client_display(c.normalized_client()).to_string()
}
impl ffi::TorrentHelper {
    pub fn start(mut self: Pin<&mut Self>) {
        if self.rust().busy {
            return;
        }
        self.as_mut().set_busy(true);
        self.as_mut()
            .set_status(QString::from("Connecting…"));
        let qt = self.qt_thread();
        let configure = self.rust().configure;
        std::thread::spawn(move || {
            let result = client::load().and_then(|c| {
                let json = serde_json::to_string(&c).unwrap();
                let name = client_name(&c);
                let _ = qt.queue(move |mut g| g.as_mut().set_settings(QString::from(json)));
                if configure || PATHS.get().is_none_or(Vec::is_empty) {
                    return Ok((false, name));
                }
                let pw = if c.username.is_empty() {
                    // Servers without authentication still try a stored
                    // password (some clients use password-only auth).
                    stored_password(&c)?
                } else {
                    let pw = stored_password(&c)?;
                    if pw.is_none() {
                        return Err("No saved password. Enter it in Settings and save before retrying.".to_string());
                    }
                    pw
                };
                client::upload(&c, PATHS.get().unwrap(), pw.as_deref()).map(|_| (true, name))
            });
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok((true, name)) => {
                        g.as_mut().set_status(QString::from(format!("Added to {name}")));
                        g.as_mut().uploaded();
                    }
                    Ok((false, name)) => g.as_mut().set_status(QString::from(format!(
                        "Configure {name}, then save."
                    ))),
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
        self.as_mut().set_status(QString::from("Saving…"));
        let qt = self.qt_thread();
        std::thread::spawn(move || {
            let result: Result<String, String> = (|| {
                let c: Config = serde_json::from_str(&json).map_err(|e| e.to_string())?;
                c.base()?;
                if !password.is_empty() {
                    crate::secrets::store(&c.secret_key()?, &password)?;
                }
                client::save(&c)?;
                Ok(client_name(&c))
            })();
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok(name) => {
                        g.as_mut().set_settings(QString::from(json));
                        g.as_mut().set_configure(false);
                        g.as_mut().set_status(QString::from(format!("Settings saved ({name})")));
                        g.as_mut().saved();
                    }
                    Err(e) => g.as_mut().set_status(QString::from(e)),
                }
            });
        });
    }
    pub fn test(mut self: Pin<&mut Self>, json: &QString, password: &QString) {
        if self.rust().busy {
            return;
        }
        let json = json.to_string();
        let password = password.to_string();
        self.as_mut().set_busy(true);
        self.as_mut().set_status(QString::from("Testing connection…"));
        let qt = self.qt_thread();
        std::thread::spawn(move || {
            let result = (|| {
                let c: Config = serde_json::from_str(&json).map_err(|e| e.to_string())?;
                c.base()?;
                let pw: Option<String> = if password.is_empty() {
                    stored_password(&c)?
                } else {
                    Some(password.clone())
                };
                client::test_connection(&c, pw.as_deref())
            })();
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok(msg) => {
                        g.as_mut().set_status(QString::from(msg));
                        g.as_mut().tested(true);
                    }
                    Err(e) => {
                        g.as_mut().set_status(QString::from(e));
                        g.as_mut().tested(false);
                    }
                }
            });
        });
    }
    pub fn add_magnet(
        mut self: Pin<&mut Self>,
        json: &QString,
        password: &QString,
        magnet: &QString,
    ) {
        if self.rust().busy {
            return;
        }
        let json = json.to_string();
        let password = password.to_string();
        let magnet = magnet.to_string();
        self.as_mut().set_busy(true);
        self.as_mut().set_status(QString::from("Adding magnet…"));
        let qt = self.qt_thread();
        std::thread::spawn(move || {
            let result = (|| {
                let c: Config = serde_json::from_str(&json).map_err(|e| e.to_string())?;
                c.base()?;
                if magnet.trim().is_empty() || !magnet.trim().starts_with("magnet:") {
                    return Err("Paste a magnet link first.".to_string());
                }
                let pw: Option<String> = if password.is_empty() {
                    let pw = stored_password(&c)?;
                    if !c.username.is_empty() && pw.is_none() {
                        return Err("No saved password. Enter it in Settings and save before retrying.".to_string());
                    }
                    pw
                } else {
                    Some(password.clone())
                };
                client::upload(&c, &[magnet.trim().to_string()], pw.as_deref())?;
                Ok(client_name(&c))
            })();
            let _ = qt.queue(move |mut g| {
                g.as_mut().set_busy(false);
                match result {
                    Ok(name) => {
                        g.as_mut().set_status(QString::from(format!("Added to {name}")));
                        g.as_mut().uploaded();
                    }
                    Err(e) => g.as_mut().set_status(QString::from(e)),
                }
            });
        });
    }
}
