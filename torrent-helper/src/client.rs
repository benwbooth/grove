use serde::{Deserialize, Serialize};
use std::{path::PathBuf, time::Duration};

#[derive(Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct Config {
    pub url: String,
    pub username: String,
    pub save_path: String,
    pub paused: bool,
}
impl Default for Config {
    fn default() -> Self {
        Self {
            url: "http://localhost:8080".into(),
            username: String::new(),
            save_path: String::new(),
            paused: false,
        }
    }
}
impl Config {
    pub fn base(&self) -> Result<String, String> {
        let base = self.url.trim().trim_end_matches('/');
        let uri: ureq::http::Uri = base
            .parse()
            .map_err(|_| "Enter a full http:// or https:// server URL.")?;
        if !matches!(uri.scheme_str(), Some("http" | "https"))
            || uri.host().is_none()
            || uri.authority().is_some_and(|a| a.as_str().contains('@'))
            || base.contains(['?', '#'])
        {
            return Err(
                "Enter an http:// or https:// URL without a username, password, query or fragment."
                    .into(),
            );
        }
        Ok(base.into())
    }
    pub fn secret_key(&self) -> Result<String, String> {
        Ok(format!("torrent:{}:{}", self.base()?, self.username))
    }
}
pub fn config_path() -> PathBuf {
    std::env::var_os("XDG_CONFIG_HOME")
        .map(PathBuf::from)
        .unwrap_or_else(|| {
            PathBuf::from(std::env::var_os("HOME").unwrap_or_default()).join(".config")
        })
        .join("grove-torrent/settings.json")
}
pub fn load() -> Result<Config, String> {
    match std::fs::read(config_path()) {
        Ok(b) => serde_json::from_slice(&b).map_err(|e| format!("Couldn't read settings: {e}")),
        Err(e) if e.kind() == std::io::ErrorKind::NotFound => Ok(Config::default()),
        Err(e) => Err(format!("Couldn't read settings: {e}")),
    }
}
pub fn save(c: &Config) -> Result<(), String> {
    c.base()?;
    let path = config_path();
    std::fs::create_dir_all(path.parent().unwrap()).map_err(|e| e.to_string())?;
    let tmp = path.with_extension(format!("{}.tmp", std::process::id()));
    std::fs::write(&tmp, serde_json::to_vec_pretty(c).unwrap()).map_err(|e| e.to_string())?;
    std::fs::rename(tmp, path).map_err(|e| e.to_string())
}
fn response_ok(body: &str) -> bool {
    if body.trim() == "Ok." {
        return true;
    }
    // Newer Web API versions return structured add results.
    serde_json::from_str::<serde_json::Value>(body)
        .ok()
        .is_some_and(|v| {
            v["failure_count"].as_u64() == Some(0)
                && v["success_count"].as_u64().unwrap_or(0)
                    + v["pending_count"].as_u64().unwrap_or(0)
                    > 0
        })
}
fn http_error(e: ureq::Error) -> String {
    match e {
        ureq::Error::StatusCode(401 | 403) => {
            "qBittorrent refused access. Set the Web UI username and password, then retry.".into()
        }
        ureq::Error::StatusCode(415) => "qBittorrent rejected this torrent file.".into(),
        // Don't echo URLs, credentials or server response bodies in errors.
        ureq::Error::StatusCode(n) => format!("qBittorrent returned HTTP {n}."),
        _ => "Couldn't reach qBittorrent. Check the server URL and that its Web UI is enabled."
            .into(),
    }
}
pub fn upload(c: &Config, paths: &[String], password: Option<&str>) -> Result<(), String> {
    let base = c.base()?;
    if paths.is_empty() {
        return Err("Choose at least one .torrent file.".into());
    }
    // Prepare every file before login or upload, preserving binary metainfo.
    let boundary = format!("grove-torrent-{:032x}", rand::random::<u128>());
    let mut body = Vec::new();
    for path in paths {
        let p = std::path::Path::new(path);
        if !p
            .extension()
            .is_some_and(|e| e.eq_ignore_ascii_case("torrent"))
        {
            return Err("Only .torrent files can be uploaded.".into());
        }
        let mut f = std::fs::File::open(p).map_err(|e| format!("Couldn't open torrent: {e}"))?;
        use std::io::Read;
        let mut data = Vec::new();
        (&mut f)
            .take(16 * 1024 * 1024 + 1)
            .read_to_end(&mut data)
            .map_err(|e| e.to_string())?;
        if data.is_empty()
            || data.len() > 16 * 1024 * 1024
            || body.len() + data.len() > 64 * 1024 * 1024
        {
            return Err(
                "Empty torrent or upload too large (16 MiB per file, 64 MiB total).".into(),
            );
        }
        body.extend_from_slice(format!("--{boundary}\r\nContent-Disposition: form-data; name=\"torrents\"; filename=\"upload.torrent\"\r\nContent-Type: application/x-bittorrent\r\n\r\n").as_bytes());
        body.extend_from_slice(&data);
        body.extend_from_slice(b"\r\n");
    }
    for (name, value) in [
        ("savepath", c.save_path.as_str()),
        ("paused", if c.paused { "true" } else { "false" }),
        ("stopped", if c.paused { "true" } else { "false" }),
    ] {
        if !value.is_empty() {
            body.extend_from_slice(format!("--{boundary}\r\nContent-Disposition: form-data; name=\"{name}\"\r\n\r\n{value}\r\n").as_bytes());
        }
    }
    body.extend_from_slice(format!("--{boundary}--\r\n").as_bytes());
    let agent = ureq::Agent::config_builder()
        .timeout_global(Some(Duration::from_secs(30)))
        .max_redirects(0)
        .build()
        .new_agent();
    let mut cookie = String::new();
    if !c.username.is_empty() {
        let password =
            password.ok_or("No saved password. Enter it in Settings and save before retrying.")?;
        let mut r = agent
            .post(&format!("{base}/api/v2/auth/login"))
            .header("Referer", &base)
            .send_form([("username", c.username.as_str()), ("password", password)])
            .map_err(http_error)?;
        cookie = r
            .headers()
            .get_all("set-cookie")
            .iter()
            .filter_map(|h| h.to_str().ok())
            .filter_map(|h| h.split(';').next())
            .collect::<Vec<_>>()
            .join("; ");
        let no_content = r.status() == ureq::http::StatusCode::NO_CONTENT;
        if (!no_content && r.body_mut().read_to_string().map_err(http_error)?.trim() != "Ok.")
            || cookie.is_empty()
        {
            return Err("qBittorrent login failed. Check the username and password.".into());
        }
    }
    let mut req = agent
        .post(&format!("{base}/api/v2/torrents/add"))
        .header("Referer", &base)
        .header(
            "Content-Type",
            format!("multipart/form-data; boundary={boundary}"),
        );
    if !cookie.is_empty() {
        req = req.header("Cookie", cookie);
    }
    let mut r = req.send(body.as_slice()).map_err(http_error)?;
    if !response_ok(&r.body_mut().read_to_string().map_err(http_error)?) {
        return Err("qBittorrent did not accept the upload. Check whether it is already present or invalid before retrying.".into());
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::{
        io::{Read, Write},
        net::TcpListener,
    };
    #[test]
    fn validates_server_and_add_responses() {
        for url in [
            "ftp://localhost",
            "http://user:pass@localhost",
            "http://localhost/#x",
            "http://localhost/?x",
            "localhost:8080",
        ] {
            assert!(
                Config {
                    url: url.into(),
                    ..Config::default()
                }
                .base()
                .is_err(),
                "{url}"
            );
        }
        assert_eq!(
            Config {
                url: "https://example.org/qbt/".into(),
                ..Config::default()
            }
            .base()
            .unwrap(),
            "https://example.org/qbt"
        );
        assert!(response_ok("Ok."));
        assert!(response_ok(r#"{"success_count":1,"failure_count":0}"#));
        assert!(!response_ok("Fails."));
        assert!(!response_ok("<html>Login</html>"));
        assert!(!response_ok(r#"{"success_count":1,"failure_count":1}"#));
    }
    fn mock_upload(reply: &'static str, expected_ok: bool, modern_login: bool) {
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let url = format!("http://{}", listener.local_addr().unwrap());
        let server = std::thread::spawn(move || {
            for step in 0..2 {
                let (mut socket, _) = listener.accept().unwrap();
                socket
                    .set_read_timeout(Some(Duration::from_secs(5)))
                    .unwrap();
                let mut bytes = Vec::new();
                let split = loop {
                    let mut b = [0; 1024];
                    let n = socket.read(&mut b).unwrap();
                    assert!(n > 0);
                    bytes.extend_from_slice(&b[..n]);
                    if let Some(i) = bytes.windows(4).position(|w| w == b"\r\n\r\n") {
                        break i + 4;
                    }
                };
                let headers = String::from_utf8_lossy(&bytes[..split]).to_lowercase();
                let size: usize = headers
                    .lines()
                    .find_map(|l| l.strip_prefix("content-length:"))
                    .unwrap()
                    .trim()
                    .parse()
                    .unwrap();
                while bytes.len() < split + size {
                    let mut b = [0; 1024];
                    let n = socket.read(&mut b).unwrap();
                    assert!(n > 0);
                    bytes.extend_from_slice(&b[..n]);
                }
                if step == 0 {
                    assert!(headers.starts_with("post /api/v2/auth/login "));
                    assert_eq!(&bytes[split..], b"username=test&password=p%26ss");
                    if modern_login {
                        socket.write_all(b"HTTP/1.1 204 No Content\r\nSet-Cookie: QBT_SID_8080=test-session; path=/\r\nConnection: close\r\n\r\n").unwrap();
                    } else {
                        socket.write_all(b"HTTP/1.1 200 OK\r\nSet-Cookie: QBT_SID_8080=test-session; path=/\r\nContent-Length: 3\r\nConnection: close\r\n\r\nOk.").unwrap();
                    }
                } else {
                    assert!(headers.starts_with("post /api/v2/torrents/add "));
                    assert!(headers.contains("cookie: qbt_sid_8080=test-session"));
                    assert!(headers.contains("referer: http://127.0.0.1:"));
                    let body = &bytes[split..];
                    assert!(body.windows(4).any(|w| w == b"d\x00\xffe"));
                    let text = String::from_utf8_lossy(body);
                    assert!(text.contains("name=\"stopped\"\r\n\r\ntrue"));
                    assert!(text.contains("name=\"savepath\"\r\n\r\n/server/downloads"));
                    write!(
                        socket,
                        "HTTP/1.1 200 OK\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{reply}",
                        reply.len()
                    )
                    .unwrap();
                }
            }
        });
        let dir =
            std::env::temp_dir().join(format!("grove-torrent-test-{:x}", rand::random::<u128>()));
        std::fs::create_dir(&dir).unwrap();
        let path = dir.join("日本語.TORRENT");
        std::fs::write(&path, b"d\x00\xffe").unwrap();
        let c = Config {
            url,
            username: "test".into(),
            paused: true,
            save_path: "/server/downloads".into(),
        };
        let result = upload(&c, &[path.to_string_lossy().into_owned()], Some("p&ss"));
        std::fs::remove_dir_all(dir).unwrap();
        server.join().unwrap();
        assert_eq!(result.is_ok(), expected_ok, "{result:?}");
    }
    #[test]
    fn uploads_binary_metainfo_with_login_and_cookie() {
        mock_upload("Ok.", true, false);
    }
    #[test]
    fn supports_modern_login_and_add_response() {
        mock_upload(
            r#"{"success_count":1,"failure_count":0,"pending_count":0}"#,
            true,
            true,
        );
    }
    #[test]
    fn reports_http_200_upload_rejection() {
        mock_upload("Fails.", false, false);
    }
}
