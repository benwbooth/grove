use serde::{Deserialize, Serialize};
use std::{path::PathBuf, time::Duration};
use ureq::ResponseExt;

/// Stable client identifiers, matching Remote Torrent Adder's `Client` enum
/// values (persisted in settings, so they must never change).
pub const CLIENT_QBITTORRENT: &str = "qbittorrent";
pub const CLIENT_RUTORRENT: &str = "rutorrent";
pub const CLIENT_TRANSMISSION: &str = "transmission";
pub const CLIENT_DELUGE: &str = "deluge";
pub const CLIENT_FLOOD: &str = "flood";
pub const CLIENT_BIGLYBT: &str = "biglybt";
pub const CLIENT_PORLA: &str = "porla";
pub const CLIENT_TIXATI: &str = "tixati";
pub const CLIENT_ELEMENTUM: &str = "elementum";
pub const CLIENT_RQBIT: &str = "rqbit";
pub const CLIENT_TTORRENT: &str = "ttorrent";
pub const CLIENT_QNAP: &str = "qnap-download-station";
pub const CLIENT_SYNOLOGY: &str = "synology-download-station";

/// (id, display name, supports label, supports directory, supports paused).
/// Mirrors RTA's per-client `isLabelSupported` / `isDirSupported` /
/// `isAddPausedSupported`.
pub const CLIENTS: &[(&str, &str, bool, bool, bool)] = &[
    (CLIENT_QBITTORRENT, "qBittorrent", true, true, true),
    (CLIENT_TRANSMISSION, "Transmission", true, true, true),
    (CLIENT_DELUGE, "Deluge", true, true, true),
    (CLIENT_RUTORRENT, "ruTorrent", true, true, true),
    (CLIENT_FLOOD, "flood", true, true, true),
    (CLIENT_BIGLYBT, "BiglyBT", true, false, true),
    (CLIENT_PORLA, "Porla", true, true, false),
    (CLIENT_TIXATI, "Tixati", false, false, true),
    (CLIENT_RQBIT, "rqbit", false, true, true),
    (CLIENT_QNAP, "QNAP Download Station", false, true, false),
    (
        CLIENT_SYNOLOGY,
        "Synology Download Station",
        false,
        true,
        false,
    ),
    (CLIENT_ELEMENTUM, "Elementum", false, false, false),
    (CLIENT_TTORRENT, "tTorrent", false, false, false),
];

pub fn client_display(id: &str) -> &str {
    CLIENTS
        .iter()
        .find(|c| c.0 == id)
        .map(|c| c.1)
        .unwrap_or("qBittorrent")
}

pub fn client_caps(id: &str) -> (bool, bool, bool) {
    CLIENTS
        .iter()
        .find(|c| c.0 == id)
        .map(|c| (c.2, c.3, c.4))
        .unwrap_or((true, true, true))
}

fn default_client() -> String {
    CLIENT_QBITTORRENT.into()
}

#[derive(Clone, Serialize, Deserialize)]
#[serde(default)]
pub struct Config {
    #[serde(default = "default_client")]
    pub client: String,
    pub url: String,
    pub username: String,
    pub save_path: String,
    #[serde(default)]
    pub label: String,
    pub paused: bool,
    /// qBittorrent "Force start" (WebAPI 2.11+; older servers ignore it).
    #[serde(default)]
    pub force_start: bool,
    /// ruTorrent "Don't add name path".
    #[serde(default)]
    pub dont_add_path: bool,
}
impl Default for Config {
    fn default() -> Self {
        Self {
            client: default_client(),
            url: "http://localhost:8080".into(),
            username: String::new(),
            save_path: String::new(),
            label: String::new(),
            paused: false,
            force_start: false,
            dont_add_path: false,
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
        if !CLIENTS.iter().any(|c| c.0 == self.client) {
            return Err("Unknown client. Pick one from the list.".into());
        }
        Ok(base.into())
    }
    pub fn normalized_client(&self) -> &str {
        if CLIENTS.iter().any(|c| c.0 == self.client) {
            &self.client
        } else {
            CLIENT_QBITTORRENT
        }
    }
    pub fn secret_key(&self) -> Result<String, String> {
        Ok(format!(
            "torrent:{}:{}:{}",
            self.normalized_client(),
            self.base()?,
            self.username
        ))
    }
    /// Key used by grove-torrent before per-client keys existed (qBittorrent).
    pub fn legacy_secret_key(&self) -> Result<String, String> {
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

// ---------- shared HTTP helpers ----------

fn agent() -> ureq::Agent {
    ureq::Agent::config_builder()
        .timeout_global(Some(Duration::from_secs(30)))
        .max_redirects(0)
        .build()
        .new_agent()
}

/// Agent that returns 4xx/5xx as responses instead of errors, for handshakes
/// (Transmission/BiglyBT session ids) where headers matter on failure codes.
fn raw_agent() -> ureq::Agent {
    ureq::Agent::config_builder()
        .timeout_global(Some(Duration::from_secs(30)))
        .max_redirects(0)
        .http_status_as_error(false)
        .build()
        .new_agent()
}

fn basic_auth_value(user: &str, password: &str) -> Option<String> {
    if user.is_empty() && password.is_empty() {
        return None;
    }
    use base64::Engine;
    Some(format!(
        "Basic {}",
        base64::engine::general_purpose::STANDARD.encode(format!("{user}:{password}"))
    ))
}

fn url_encode(s: &str) -> String {
    let mut o = String::new();
    for b in s.as_bytes() {
        match b {
            b'0'..=b'9' | b'A'..=b'Z' | b'a'..=b'z' | b'-' | b'_' | b'.' | b'~' => {
                o.push(*b as char)
            }
            _ => o.push_str(&format!("%{b:02X}")),
        }
    }
    o
}

fn extract_cookie(headers: &ureq::http::HeaderMap) -> String {
    headers
        .get_all("set-cookie")
        .iter()
        .filter_map(|h| h.to_str().ok())
        .filter_map(|h| h.split(';').next())
        .map(str::trim)
        .filter(|s| !s.is_empty())
        .collect::<Vec<_>>()
        .join("; ")
}

fn response_ok_qb(body: &str) -> bool {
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
            "Access refused. Set the username and password, then retry.".into()
        }
        ureq::Error::StatusCode(415) => "The server rejected this torrent file.".into(),
        // Don't echo URLs, credentials or server response bodies in errors.
        ureq::Error::StatusCode(n) => format!("The server returned HTTP {n}."),
        _ => "Couldn't reach the server. Check the URL and that its Web UI is enabled."
            .into(),
    }
}

fn is_magnet(s: &str) -> bool {
    s.len() > 7 && s.as_bytes()[..7].eq_ignore_ascii_case(b"magnet:")
}

fn file_name_of(path: &str) -> String {
    std::path::Path::new(path)
        .file_name()
        .map(|s| s.to_string_lossy().into_owned())
        .filter(|s| !s.is_empty())
        .unwrap_or_else(|| "upload.torrent".into())
}

fn read_torrent_bytes(path: &str) -> Result<Vec<u8>, String> {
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
    if data.is_empty() || data.len() > 16 * 1024 * 1024 {
        return Err("Empty torrent or upload too large (16 MiB per file).".into());
    }
    Ok(data)
}

struct Multipart {
    boundary: String,
    body: Vec<u8>,
}
impl Multipart {
    fn new() -> Self {
        Self {
            boundary: format!("grove-torrent-{:032x}", rand::random::<u128>()),
            body: Vec::new(),
        }
    }
    fn text(&mut self, name: &str, value: &str) {
        self.body.extend_from_slice(
            format!("--{}\r\nContent-Disposition: form-data; name=\"{name}\"\r\n\r\n{value}\r\n", self.boundary)
                .as_bytes(),
        );
    }
    fn file(&mut self, field: &str, filename: &str, content_type: &str, data: &[u8]) {
        let safe_name = filename.replace('"', "_");
        self.body.extend_from_slice(
            format!(
                "--{}\r\nContent-Disposition: form-data; name=\"{field}\"; filename=\"{safe_name}\"\r\nContent-Type: {content_type}\r\n\r\n",
                self.boundary
            )
            .as_bytes(),
        );
        self.body.extend_from_slice(data);
        self.body.extend_from_slice(b"\r\n");
    }
    fn finish(mut self) -> (String, Vec<u8>) {
        self.body
            .extend_from_slice(format!("--{}--\r\n", self.boundary).as_bytes());
        (
            format!("multipart/form-data; boundary={}", self.boundary),
            self.body,
        )
    }
}

/// Split CLI inputs into (filename, bytes) files and magnet URIs.
fn split_inputs(paths: &[String]) -> Result<(Vec<(String, Vec<u8>)>, Vec<String>), String> {
    if paths.is_empty() {
        return Err("Choose at least one .torrent file.".into());
    }
    let mut files = Vec::new();
    let mut magnets = Vec::new();
    let mut total = 0usize;
    for p in paths {
        if is_magnet(p.trim()) {
            let m = p.trim().to_string();
            if m.len() > 8192 {
                return Err("Magnet link too long.".into());
            }
            magnets.push(m);
        } else {
            let data = read_torrent_bytes(p)?;
            total += data.len();
            if total > 64 * 1024 * 1024 {
                return Err("Upload too large (64 MiB total).".into());
            }
            files.push((file_name_of(p), data));
        }
    }
    if files.is_empty() && magnets.is_empty() {
        return Err("Choose at least one .torrent file.".into());
    }
    Ok((files, magnets))
}

fn lookup_password(c: &Config, explicit: Option<&str>) -> Result<Option<String>, String> {
    if let Some(p) = explicit {
        if !p.is_empty() {
            return Ok(Some(p.to_string()));
        }
    }
    if c.username.is_empty() {
        // Some servers allow unauthenticated access; clients that need a
        // password will fail with an authentication error either way.
        if let Ok(key) = c.secret_key() {
            if let Some(pw) = crate::secrets::lookup(&key) {
                if !pw.is_empty() {
                    return Ok(Some(pw));
                }
            }
        }
        return Ok(None);
    }
    if let Ok(key) = c.secret_key() {
        if let Some(pw) = crate::secrets::lookup(&key) {
            if !pw.is_empty() {
                return Ok(Some(pw));
            }
        }
    }
    // Keyring entries saved before per-client keys existed (qBittorrent).
    if let Ok(legacy) = c.legacy_secret_key() {
        if let Some(pw) = crate::secrets::lookup(&legacy) {
            if !pw.is_empty() {
                return Ok(Some(pw));
            }
        }
    }
    if explicit.is_some() {
        return Ok(None);
    }
    Err("No saved password. Enter it in Settings and save before retrying.".into())
}

// ---------- info-hash (BiglyBT labels) ----------

/// Best-effort info-hash for BiglyBT labels: hex from magnet `xt`, or the
/// SHA-1 of the torrent's bencoded `info` dict. Returns lowercase hex or None
/// (RTA then skips the label and still reports success).
fn torrent_info_hash(data: &[u8]) -> Option<String> {
    let info = bencode_info_bytes(data)?;
    use sha1::{Digest, Sha1};
    let mut h = Sha1::new();
    h.update(&info);
    Some(format!("{:x}", h.finalize()))
}

fn magnet_info_hash(magnet: &str) -> Option<String> {
    let q = magnet.splitn(2, '?').nth(1)?;
    for param in q.split('&') {
        let (k, v) = param.split_once('=')?;
        if !k.eq_ignore_ascii_case("xt") {
            continue;
        }
        // Minimal percent-decoding for the xt value.
        let mut dec = String::new();
        let mut it = v.as_bytes().iter();
        while let Some(&b) = it.next() {
            if b == b'%' {
                let hi = *it.next()? as char;
                let lo = *it.next()? as char;
                let byte = u8::from_str_radix(&format!("{hi}{lo}"), 16).ok()?;
                dec.push(byte as char);
            } else if b == b'+' {
                dec.push(' ');
            } else {
                dec.push(b as char);
            }
        }
        let hex = dec
            .strip_prefix("urn:btih:")
            .or_else(|| dec.strip_prefix("urn:BTIH:"))?;
        if hex.len() == 40 && hex.bytes().all(|b| b.is_ascii_hexdigit()) {
            return Some(hex.to_lowercase());
        }
        if hex.len() == 32 && hex.bytes().all(|b| matches!(b, b'A'..=b'Z' | b'2'..=b'7')) {
            return Some(base32_to_hex(&hex.to_uppercase()));
        }
    }
    None
}

fn base32_to_hex(s: &str) -> String {
    let mut bits = String::new();
    for ch in s.chars() {
        let v = match ch {
            'A'..='Z' => ch as u8 - b'A',
            '2'..='7' => ch as u8 - b'2' + 26,
            _ => return String::new(),
        };
        bits.push_str(&format!("{v:05b}"));
    }
    bits.as_bytes()
        .chunks(4)
        .filter_map(|n| {
            std::str::from_utf8(n)
                .ok()
                .and_then(|s| u8::from_str_radix(s, 2).ok())
        })
        .map(|v| format!("{v:x}"))
        .collect()
}

/// Raw bytes of the top-level `info` value in a bencoded torrent.
fn bencode_info_bytes(data: &[u8]) -> Option<Vec<u8>> {
    if data.first() != Some(&b'd') {
        return None;
    }
    let mut pos = 1;
    while pos < data.len() {
        if data[pos] == b'e' {
            return None;
        }
        let key = bencode_str(data, &mut pos)?;
        if key == b"info" {
            let start = pos;
            bencode_skip(data, &mut pos)?;
            return Some(data[start..pos].to_vec());
        } else {
            bencode_skip(data, &mut pos)?;
        }
    }
    None
}

fn bencode_str<'a>(data: &'a [u8], pos: &mut usize) -> Option<&'a [u8]> {
    let colon = data[*pos..].iter().position(|&b| b == b':')? + *pos;
    let len: usize = std::str::from_utf8(&data[*pos..colon]).ok()?.parse().ok()?;
    *pos = colon + 1;
    let end = pos.checked_add(len)?;
    if end > data.len() {
        return None;
    }
    let s = &data[*pos..end];
    *pos = end;
    Some(s)
}

fn bencode_skip(data: &[u8], pos: &mut usize) -> Option<()> {
    let c = *data.get(*pos)?;
    match c {
        b'i' => {
            *pos += 1;
            let e = data[*pos..].iter().position(|&b| b == b'e')? + *pos;
            *pos = e + 1;
            Some(())
        }
        b'l' | b'd' => {
            *pos += 1;
            while *data.get(*pos)? != b'e' {
                bencode_skip(data, pos)?;
            }
            *pos += 1;
            Some(())
        }
        b'0'..=b'9' => {
            bencode_str(data, pos)?;
            Some(())
        }
        _ => None,
    }
}

// ---------- public entry points ----------

pub fn upload(c: &Config, paths: &[String], password: Option<&str>) -> Result<(), String> {
    let base = c.base()?;
    let (files, magnets) = split_inputs(paths)?;
    let pw = lookup_password(c, password)?;
    let pw_ref = pw.as_deref();
    match c.normalized_client() {
        CLIENT_QBITTORRENT => upload_qb(&base, c, &files, &magnets, pw_ref),
        CLIENT_TRANSMISSION => upload_transmission(&base, c, &files, &magnets, pw_ref),
        CLIENT_DELUGE => upload_deluge(&base, c, &files, &magnets, pw_ref),
        CLIENT_RUTORRENT => upload_rutorrent(&base, c, &files, &magnets, pw_ref),
        CLIENT_FLOOD => upload_flood(&base, c, &files, &magnets, pw_ref),
        CLIENT_BIGLYBT => upload_biglybt(&base, c, &files, &magnets, pw_ref),
        CLIENT_PORLA => upload_porla(&base, c, &files, &magnets, pw_ref),
        CLIENT_TIXATI => upload_tixati(&base, c, &files, &magnets, pw_ref),
        CLIENT_ELEMENTUM => upload_elementum(&base, &files, &magnets, pw_ref, &c.username),
        CLIENT_RQBIT => upload_rqbit(&base, c, &files, &magnets, pw_ref),
        CLIENT_TTORRENT => upload_ttorrent(&base, &files, &magnets, pw_ref, &c.username),
        CLIENT_QNAP => upload_qnap(&base, c, &files, &magnets, pw_ref),
        CLIENT_SYNOLOGY => upload_synology(&base, c, &files, &magnets, pw_ref),
        _ => Err("Unknown client. Pick one from the list.".into()),
    }
}

pub fn test_connection(c: &Config, password: Option<&str>) -> Result<String, String> {
    let base = c.base()?;
    let pw = lookup_password(c, password)?;
    let pw_ref = pw.as_deref().unwrap_or("");
    match c.normalized_client() {
        CLIENT_QBITTORRENT => {
            let r = agent()
                .post(&format!("{base}/api/v2/auth/login"))
                .header("Referer", &base)
                .send_form([
                    ("username", c.username.as_str()),
                    ("password", pw_ref),
                ])
                .map_err(|e| match e {
                    ureq::Error::StatusCode(401 | 403) => {
                        "Reachable, but the username or password was refused.".into()
                    }
                    _ => http_error(e),
                })?;
            let mut r = r;
            let ok = r.status() == ureq::http::StatusCode::NO_CONTENT
                || r.body_mut().read_to_string().map_err(http_error)?.trim() == "Ok.";
            if ok {
                Ok("Reachable & signed in.".into())
            } else {
                Err("Reachable, but the username or password was refused.".into())
            }
        }
        CLIENT_RUTORRENT => probe_basic(&format!("{base}/"), &c.username, pw_ref),
        CLIENT_TRANSMISSION => probe_basic(&format!("{base}/transmission/rpc"), &c.username, pw_ref),
        CLIENT_BIGLYBT => probe_basic(&format!("{base}/transmission/rpc"), &c.username, pw_ref),
        CLIENT_TIXATI => probe_basic(&format!("{base}/home"), &c.username, pw_ref),
        CLIENT_RQBIT => probe_basic(&format!("{base}/torrents"), &c.username, pw_ref),
        CLIENT_ELEMENTUM | CLIENT_TTORRENT => probe_get(&base),
        CLIENT_DELUGE => {
            let mut r = agent()
                .post(&format!("{base}/json"))
                .header("Content-Type", "application/json")
                .send(
                    serde_json::json!({"method": "auth.login", "params": [pw_ref], "id": 1})
                        .to_string()
                        .as_bytes(),
                )
                .map_err(http_error)?;
            let ok = serde_json::from_str::<serde_json::Value>(
                &r.body_mut().read_to_string().map_err(http_error)?,
            )
            .ok()
            .and_then(|v| v["result"].as_bool())
            .unwrap_or(false);
            if ok {
                Ok("Reachable & signed in.".into())
            } else {
                Err("Reachable, but the password was refused.".into())
            }
        }
        CLIENT_FLOOD => {
            let mut r = agent()
                .post(&format!("{base}/api/auth/authenticate"))
                .header("Content-Type", "application/json; charset=UTF-8")
                .send(
                    serde_json::json!({"username": c.username, "password": pw_ref})
                        .to_string()
                        .as_bytes(),
                )
                .map_err(|e| match e {
                    ureq::Error::StatusCode(401 | 403) => {
                        "Reachable, but the username or password was refused.".into()
                    }
                    _ => http_error(e),
                })?;
            let ok = serde_json::from_str::<serde_json::Value>(
                &r.body_mut().read_to_string().map_err(http_error)?,
            )
            .ok()
            .and_then(|v| v["success"].as_bool())
            .unwrap_or(false);
            if ok {
                Ok("Reachable & signed in.".into())
            } else {
                Err("Reachable, but the username or password was refused.".into())
            }
        }
        CLIENT_PORLA => {
            let mut r = agent()
                .post(&format!("{base}/api/v1/jsonrpc"))
                .header("Content-Type", "application/json; charset=UTF-8")
                .send(
                    serde_json::json!({"jsonrpc": "2.0", "method": "auth.login", "id": 1,
                        "params": {"username": c.username, "password": pw_ref}})
                    .to_string()
                    .as_bytes(),
                )
                .map_err(http_error)?;
            let body = r.body_mut().read_to_string().map_err(http_error)?;
            let ok = serde_json::from_str::<serde_json::Value>(&body)
                .ok()
                .is_some_and(|v| v.get("error").is_none() && v["result"]["token"].is_string());
            if ok {
                Ok("Reachable & signed in.".into())
            } else {
                Err("Reachable, but the username or password was refused.".into())
            }
        }
        CLIENT_QNAP => {
            let mut mp = Multipart::new();
            mp.text("user", &c.username);
            use base64::Engine;
            mp.text(
                "pass",
                &base64::engine::general_purpose::STANDARD.encode(pw_ref),
            );
            let (ct, body) = mp.finish();
            let mut r = agent()
                .post(&format!("{base}/downloadstation/V4/Misc/Login"))
                .header("Content-Type", ct)
                .send(body.as_slice())
                .map_err(|e| match e {
                    ureq::Error::StatusCode(401 | 403) => {
                        "Reachable, but the username or password was refused.".into()
                    }
                    _ => http_error(e),
                })?;
            let ok = serde_json::from_str::<serde_json::Value>(
                &r.body_mut().read_to_string().map_err(http_error)?,
            )
            .ok()
            .and_then(|v| v["sid"].as_str().map(|s| !s.is_empty()))
            .unwrap_or(false);
            if ok {
                Ok("Reachable & signed in.".into())
            } else {
                Err("Reachable, but the username or password was refused.".into())
            }
        }
        CLIENT_SYNOLOGY => match synology_login(&base, &c.username, pw_ref) {
            Ok(_) => Ok("Reachable & signed in.".into()),
            Err(e) => Err(e),
        },
        _ => Err("Unknown client. Pick one from the list.".into()),
    }
}

fn probe_basic(url: &str, user: &str, password: &str) -> Result<String, String> {
    let mut req = raw_agent().get(url);
    if let Some(auth) = basic_auth_value(user, password) {
        req = req.header("Authorization", auth);
    }
    match req.call() {
        Ok(_) => Ok("Reachable & signed in.".into()),
        Err(ureq::Error::StatusCode(401 | 403)) => {
            Err("Reachable, but the username or password was refused.".into())
        }
        Err(ureq::Error::StatusCode(_)) => Ok("Reachable.".into()),
        Err(e) => Err(http_error(e)),
    }
}

fn probe_get(url: &str) -> Result<String, String> {
    match raw_agent().get(url).call() {
        Ok(_) => Ok("Reachable.".into()),
        Err(ureq::Error::StatusCode(401 | 403)) => {
            Err("Reachable, but authentication was refused.".into())
        }
        Err(ureq::Error::StatusCode(_)) => Ok("Reachable.".into()),
        Err(e) => Err(http_error(e)),
    }
}

// ---------- qBittorrent ----------

fn upload_qb(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let agent = agent();
    let mut cookie = String::new();
    if !c.username.is_empty() {
        let password =
            password.ok_or("No saved password. Enter it in Settings and save before retrying.")?;
        let mut r = agent
            .post(&format!("{base}/api/v2/auth/login"))
            .header("Referer", base)
            .send_form([("username", c.username.as_str()), ("password", password)])
            .map_err(http_error)?;
        cookie = extract_cookie(r.headers());
        let no_content = r.status() == ureq::http::StatusCode::NO_CONTENT;
        if (!no_content
            && r.body_mut().read_to_string().map_err(http_error)?.trim() != "Ok.")
            || cookie.is_empty()
        {
            return Err("qBittorrent login failed. Check the username and password.".into());
        }
    }
    let mut mp = Multipart::new();
    for (name, data) in files {
        mp.file("torrents", name, "application/x-bittorrent", data);
    }
    if !magnets.is_empty() {
        mp.text("urls", &magnets.join("\n"));
    }
    if !c.save_path.is_empty() {
        mp.text("savepath", &c.save_path);
    }
    if !c.label.is_empty() {
        mp.text("category", &c.label);
    }
    let paused = if c.paused { "true" } else { "false" };
    mp.text("stopped", paused);
    mp.text("paused", paused);
    if c.force_start {
        mp.text("forced", "true");
    }
    let (ct, body) = mp.finish();
    let mut req = agent
        .post(&format!("{base}/api/v2/torrents/add"))
        .header("Referer", base)
        .header("Content-Type", ct);
    if !cookie.is_empty() {
        req = req.header("Cookie", cookie.clone());
    }
    let add_rejected = match req.send(body.as_slice()) {
        Ok(mut r) => {
            if response_ok_qb(&r.body_mut().read_to_string().map_err(http_error)?) {
                return Ok(());
            }
            true
        }
        Err(ureq::Error::StatusCode(401 | 403)) => {
            return Err(
                "qBittorrent refused access. Set the Web UI username and password, then retry."
                    .into(),
            );
        }
        // qBittorrent answers 409 (Conflict, empty body) when nothing was
        // added — typically because every torrent is already in the session.
        Err(ureq::Error::StatusCode(409)) => true,
        Err(e) => return Err(http_error(e)),
    };
    if add_rejected && qb_all_present(&agent, base, &cookie, files, magnets)? {
        return Err("This torrent is already in qBittorrent.".into());
    }
    Err("qBittorrent did not accept the upload. Check whether the file is invalid before retrying.".into())
}

/// Whether every given torrent/magnet is already in qBittorrent's session,
/// by info-hash. Used to turn a bare rejection (a 409, or a JSON result
/// with failures) into "already added" instead of a generic error.
fn qb_all_present(
    agent: &ureq::Agent,
    base: &str,
    cookie: &str,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
) -> Result<bool, String> {
    let mut hashes: Vec<String> = Vec::new();
    for (_, data) in files {
        if let Some(h) = torrent_info_hash(data) {
            hashes.push(h);
        }
    }
    for m in magnets {
        if let Some(h) = magnet_info_hash(m) {
            hashes.push(h);
        }
    }
    hashes.sort();
    hashes.dedup();
    if hashes.is_empty() {
        return Ok(false);
    }
    let mut req = agent
        .get(&format!("{base}/api/v2/torrents/info?hashes={}", hashes.join("|")))
        .header("Referer", base);
    if !cookie.is_empty() {
        req = req.header("Cookie", cookie.to_string());
    }
    let mut r = req.call().map_err(http_error)?;
    let list: Vec<serde_json::Value> = serde_json::from_str(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .map_err(|_| "qBittorrent returned an unexpected response.".to_string())?;
    let present: Vec<String> = list
        .iter()
        .filter_map(|t| t["hash"].as_str().map(|s| s.to_lowercase()))
        .collect();
    Ok(hashes.iter().all(|h| present.contains(h)))
}

// ---------- Transmission ----------

fn transmission_session(
    base: &str,
    user: &str,
    password: &str,
) -> Result<(ureq::Agent, String), String> {
    let agent = raw_agent();
    let mut req = agent.post(&format!("{base}/transmission/rpc"));
    if let Some(auth) = basic_auth_value(user, password) {
        req = req.header("Authorization", auth);
    }
    let r = req.send(b"").map_err(http_error)?;
    if r.status().as_u16() == 401 || r.status().as_u16() == 403 {
        return Err("Transmission refused access. Check the username and password.".into());
    }
    let sid = r
        .headers()
        .get("x-transmission-session-id")
        .and_then(|h| h.to_str().ok())
        .unwrap_or("")
        .to_string();
    if sid.is_empty() {
        return Err("Transmission did not return a session id.".into());
    }
    Ok((agent, sid))
}

fn upload_transmission(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    use base64::Engine;
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let (agent, sid) = transmission_session(base, &c.username, pw)?;
    let auth = basic_auth_value(&c.username, pw);
    let rpc = |payload: serde_json::Value| -> Result<serde_json::Value, String> {
        let mut req = agent
            .post(&format!("{base}/transmission/rpc"))
            .header("Content-Type", "application/json; charset=UTF-8")
            .header("X-Transmission-Session-Id", sid.clone());
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        let mut r = req
            .send(payload.to_string().as_bytes())
            .map_err(http_error)?;
        serde_json::from_str::<serde_json::Value>(
            &r.body_mut().read_to_string().map_err(http_error)?,
        )
        .map_err(|_| "Transmission returned an unexpected response.".to_string())
    };
    let mut jobs: Vec<serde_json::Value> = Vec::new();
    for (_, data) in files {
        let mut args = serde_json::Map::new();
        args.insert(
            "metainfo".into(),
            serde_json::Value::String(
                base64::engine::general_purpose::STANDARD.encode(data),
            ),
        );
        if !c.save_path.is_empty() {
            args.insert("download-dir".into(), serde_json::Value::String(c.save_path.clone()));
        }
        if c.paused {
            args.insert("paused".into(), serde_json::Value::Bool(true));
        }
        jobs.push(serde_json::json!({"method": "torrent-add", "arguments": args}));
    }
    for m in magnets {
        let mut args = serde_json::Map::new();
        args.insert("filename".into(), serde_json::Value::String(m.clone()));
        if !c.save_path.is_empty() {
            args.insert("download-dir".into(), serde_json::Value::String(c.save_path.clone()));
        }
        if c.paused {
            args.insert("paused".into(), serde_json::Value::Bool(true));
        }
        jobs.push(serde_json::json!({"method": "torrent-add", "arguments": args}));
    }
    let mut last_hash: Option<String> = None;
    for job in jobs {
        let v = rpc(job)?;
        if v["result"].as_str() != Some("success") {
            return Err("Transmission did not accept the upload.".into());
        }
        let args = &v["arguments"];
        last_hash = (args["torrent-added"]["hashString"].as_str())
            .or_else(|| args["torrent-duplicate"]["hashString"].as_str())
            .map(|s| s.to_string());
    }
    if !c.label.is_empty() {
        // Transmission applies labels per torrent; without a returned hash
        // (empty batch can't happen here) there is nothing to label.
        if let Some(hash) = last_hash {
            let v = rpc(serde_json::json!({"method": "torrent-set",
                "arguments": {"ids": [hash], "labels": [c.label]}}))?;
            if v["result"].as_str() != Some("success") {
                return Err("Added, but Transmission refused the label.".into());
            }
        }
    }
    Ok(())
}

// ---------- Deluge ----------

fn deluge_login(base: &str, agent: &ureq::Agent, password: &str) -> Result<String, String> {
    let mut r = agent
        .post(&format!("{base}/json"))
        .header("Content-Type", "application/json")
        .send(
            serde_json::json!({"method": "auth.login", "params": [password], "id": 1})
                .to_string()
                .as_bytes(),
        )
        .map_err(http_error)?;
    let cookie = extract_cookie(r.headers());
    let ok = serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .ok()
    .and_then(|v| v["result"].as_bool())
    .unwrap_or(false);
    if !ok {
        return Err("Deluge login failed. Check the password.".into());
    }
    if cookie.is_empty() {
        return Err("Deluge login failed.".into());
    }
    Ok(cookie)
}

fn deluge_call(
    agent: &ureq::Agent,
    base: &str,
    cookie: &str,
    payload: serde_json::Value,
) -> Result<serde_json::Value, String> {
    let mut r = agent
        .post(&format!("{base}/json"))
        .header("Content-Type", "application/json")
        .header("Cookie", cookie.to_string())
        .send(payload.to_string().as_bytes())
        .map_err(http_error)?;
    serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .map_err(|_| "Deluge returned an unexpected response.".to_string())
}

fn upload_deluge(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if password.is_none() && !pw.is_empty() {}
    if password.is_none() {
        // Deluge authenticates with a password only; an empty password is a
        // legitimate attempt when the daemon allows it.
        let _ = pw;
    }
    let agent = agent();
    let cookie = deluge_login(base, &agent, pw)?;
    // Upload each file to the daemon first; magnets skip this step (RTA).
    let mut paths: Vec<String> = Vec::new();
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.file("file", name, "application/x-bittorrent", data);
        let (ct, body) = mp.finish();
        let mut r = agent
            .post(&format!("{base}/upload"))
            .header("Cookie", cookie.clone())
            .header("Content-Type", ct)
            .send(body.as_slice())
            .map_err(http_error)?;
        let v = serde_json::from_str::<serde_json::Value>(
            &r.body_mut().read_to_string().map_err(http_error)?,
        )
        .map_err(|_| "Deluge returned an unexpected response.".to_string())?;
        if v["success"].as_bool() != Some(true) || v["files"].as_array().is_none_or(|a| a.is_empty()) {
            return Err("Deluge rejected the torrent file.".into());
        }
        paths.push(v["files"][0].as_str().unwrap_or("").to_string());
    }
    for m in magnets {
        paths.push(m.clone());
    }
    for path in paths {
        let mut options = serde_json::Map::new();
        options.insert("add_paused".into(), serde_json::Value::Bool(c.paused));
        if !c.save_path.is_empty() {
            options.insert(
                "download_location".into(),
                serde_json::Value::String(c.save_path.clone()),
            );
        }
        let v = deluge_call(
            &agent,
            base,
            &cookie,
            serde_json::json!({"method": "web.add_torrents",
                "params": [[{"path": path, "options": options}]], "id": 2}),
        )?;
        let ok = v["result"]
            .as_array()
            .is_some_and(|a| !a.is_empty() && a[0].as_array().is_some_and(|r| !r.is_empty() && r[0].as_bool() == Some(true)));
        if !ok {
            return Err("Deluge did not accept the upload.".into());
        }
        if !c.label.is_empty() {
            let torrent_id = v["result"][0][1].as_str().unwrap_or("").to_lowercase();
            if !torrent_id.is_empty() {
                let label = c.label.to_lowercase();
                let _ = deluge_call(
                    &agent,
                    base,
                    &cookie,
                    serde_json::json!({"method": "label.add", "params": [label], "id": 3}),
                );
                let r = deluge_call(
                    &agent,
                    base,
                    &cookie,
                    serde_json::json!({"method": "label.set_torrent",
                        "params": [torrent_id, label], "id": 4}),
                )?;
                if r.get("error").is_some_and(|e| !e.is_null()) {
                    return Err("Added, but Deluge refused the label.".into());
                }
            }
        }
    }
    Ok(())
}

// ---------- ruTorrent ----------

fn upload_rutorrent(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let auth = basic_auth_value(&c.username, pw);
    let agent = agent();
    let mut query = String::new();
    if !c.save_path.is_empty() {
        query.push_str(&format!("dir_edit={}&", url_encode(&c.save_path)));
    }
    if !c.label.is_empty() {
        query.push_str(&format!("label={}&", url_encode(&c.label)));
    }
    if c.paused {
        query.push_str("torrents_start_stopped=1&");
    }
    if c.dont_add_path {
        query.push_str("not_add_path=1&");
    }
    let url = format!("{base}/php/addtorrent.php?{query}");
    let send_one = |magnet: Option<&str>, file: Option<(&str, &[u8])>| -> Result<(), String> {
        let (ct, body, is_magnet) = if let Some(m) = magnet {
            (
                "application/x-www-form-urlencoded".to_string(),
                format!("url={}", url_encode(m)).into_bytes(),
                true,
            )
        } else {
            let (name, data) = file.unwrap();
            let mut mp = Multipart::new();
            if !c.save_path.is_empty() {
                mp.text("dir_edit", &c.save_path);
            }
            if !c.label.is_empty() {
                mp.text("label", &c.label);
            }
            mp.file("torrent_file", name, "application/x-bittorrent", data);
            let (ct, body) = mp.finish();
            (ct, body, false)
        };
        let _ = is_magnet;
        let mut req = agent
            .post(&url)
            .header("Content-Type", ct)
            .header("Referer", base);
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        let r = req.send(body.as_slice()).map_err(http_error)?;
        let final_url = r.get_uri().to_string();
        let mut r = r;
        let body = r.body_mut().read_to_string().map_err(http_error)?;
        if final_url.contains("result[]=Success") || body.contains("addTorrentSuccess") {
            Ok(())
        } else {
            Err("ruTorrent did not accept the upload.".into())
        }
    };
    for (name, data) in files {
        send_one(None, Some((name, data)))?;
    }
    for m in magnets {
        send_one(Some(m), None)?;
    }
    Ok(())
}

// ---------- flood ----------

fn flood_login(base: &str, agent: &ureq::Agent, user: &str, pw: &str) -> Result<String, String> {
    let mut r = agent
        .post(&format!("{base}/api/auth/authenticate"))
        .header("Content-Type", "application/json; charset=UTF-8")
        .send(
            serde_json::json!({"username": user, "password": pw})
                .to_string()
                .as_bytes(),
        )
        .map_err(|e| match e {
            ureq::Error::StatusCode(401 | 403) => {
                "flood refused access. Check the username and password.".into()
            }
            _ => http_error(e),
        })?;
    let cookie = extract_cookie(r.headers());
    let ok = serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .ok()
    .and_then(|v| v["success"].as_bool())
    .unwrap_or(false);
    if !ok {
        return Err("flood login failed. Check the username and password.".into());
    }
    if cookie.is_empty() {
        return Err("flood login failed.".into());
    }
    Ok(cookie)
}

fn upload_flood(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    use base64::Engine;
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let agent = agent();
    let cookie = flood_login(base, &agent, &c.username, pw)?;
    let tags: Vec<String> = if c.label.is_empty() {
        vec![]
    } else {
        vec![c.label.clone()]
    };
    let post = |url: &str, payload: serde_json::Value| -> Result<(), String> {
        let mut r = agent
            .post(url)
            .header("Content-Type", "application/json; charset=UTF-8")
            .header("Cookie", cookie.clone())
            .send(payload.to_string().as_bytes())
            .map_err(http_error)?;
        if r.status().as_u16() == 200 || r.status().as_u16() == 202 {
            Ok(())
        } else {
            let _ = r.body_mut().read_to_string();
            Err("flood did not accept the upload.".into())
        }
    };
    for m in magnets {
        post(
            &format!("{base}/api/torrents/add-urls"),
            serde_json::json!({"urls": [m], "start": !c.paused,
                "destination": c.save_path, "tags": tags,
                "isBasePath": false, "isCompleted": false}),
        )?;
    }
    for (_, data) in files {
        post(
            &format!("{base}/api/torrents/add-files"),
            serde_json::json!({"files": [base64::engine::general_purpose::STANDARD.encode(data)],
                "start": !c.paused, "destination": c.save_path, "tags": tags,
                "isBasePath": false, "isCompleted": false}),
        )?;
    }
    Ok(())
}

// ---------- BiglyBT ----------

fn biglybt_session(base: &str, user: &str, pw: &str) -> Result<(ureq::Agent, String), String> {
    let agent = raw_agent();
    let mut req = agent.get(&format!("{base}/transmission/rpc"));
    if let Some(auth) = basic_auth_value(user, pw) {
        req = req.header("Authorization", auth);
    }
    let r = req.call().map_err(http_error)?;
    if r.status().as_u16() == 401 || r.status().as_u16() == 403 {
        return Err("BiglyBT refused access. Check the username and password.".into());
    }
    let sid = r
        .headers()
        .get("x-transmission-session-id")
        .and_then(|h| h.to_str().ok())
        .unwrap_or("")
        .to_string();
    if sid.is_empty() {
        return Err("BiglyBT did not return a session id.".into());
    }
    Ok((agent, sid))
}

fn upload_biglybt(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let (agent, sid) = biglybt_session(base, &c.username, pw)?;
    let auth = basic_auth_value(&c.username, pw);
    let rpc = |url: &str, body: &[u8], ct: &str| -> Result<(u16, String), String> {
        let mut req = agent
            .post(url)
            .header("Content-Type", ct.to_string())
            .header("X-Transmission-Session-Id", sid.clone());
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        let mut r = req.send(body).map_err(http_error)?;
        let status = r.status().as_u16();
        let text = r.body_mut().read_to_string().map_err(http_error)?;
        Ok((status, text))
    };
    let ok_body = |text: &str| {
        text.contains("<h1>200: OK</h1>")
            || serde_json::from_str::<serde_json::Value>(text)
                .ok()
                .and_then(|v| v["result"].as_str().map(|s| s.to_string()))
                == Some("success".into())
    };
    // Magnets go through the RPC endpoint (RTA).
    for m in magnets {
        let payload = serde_json::json!({"method": "torrent-add",
            "arguments": {"paused": format!("{}", c.paused), "filename": m}}).to_string();
        let (_, text) = rpc(
            &format!("{base}/transmission/rpc"),
            payload.as_bytes(),
            "application/json; charset=UTF-8",
        )?;
        if !ok_body(&text) {
            return Err("BiglyBT did not accept the upload.".into());
        }
        if !c.label.is_empty() {
            if let Some(hash) = magnet_info_hash(m) {
                let payload = serde_json::json!({"method": "torrent-set",
                    "arguments": {"ids": [hash.to_uppercase()], "labels": [c.label]}}).to_string();
                let (_, text) = rpc(
                    &format!("{base}/transmission/rpc"),
                    payload.as_bytes(),
                    "application/json; charset=UTF-8",
                )?;
                if !ok_body(&text) {
                    return Err("Added, but BiglyBT refused the label.".into());
                }
            }
        }
    }
    for (name, data) in files {
        let mut q = String::new();
        if c.paused {
            q.push_str("?paused=true");
        }
        let mut mp = Multipart::new();
        mp.file("torrent_files[]", name, "application/x-bittorrent", data);
        let (ct, body) = mp.finish();
        let (_, text) = rpc(&format!("{base}/transmission/upload{q}"), &body, &ct)?;
        if !ok_body(&text) {
            return Err("BiglyBT did not accept the upload.".into());
        }
        if !c.label.is_empty() {
            if let Some(hash) = torrent_info_hash(data) {
                let payload = serde_json::json!({"method": "torrent-set",
                    "arguments": {"ids": [hash.to_uppercase()], "labels": [c.label]}}).to_string();
                let (_, text) = rpc(
                    &format!("{base}/transmission/rpc"),
                    payload.as_bytes(),
                    "application/json; charset=UTF-8",
                )?;
                if !ok_body(&text) {
                    return Err("Added, but BiglyBT refused the label.".into());
                }
            }
        }
    }
    Ok(())
}

// ---------- Porla ----------

fn porla_token(base: &str, agent: &ureq::Agent, user: &str, pw: &str) -> Result<String, String> {
    let mut r = agent
        .post(&format!("{base}/api/v1/jsonrpc"))
        .header("Content-Type", "application/json; charset=UTF-8")
        .send(
            serde_json::json!({"jsonrpc": "2.0", "method": "auth.login", "id": 1,
                "params": {"username": user, "password": pw}})
            .to_string()
            .as_bytes(),
        )
        .map_err(http_error)?;
    let v = serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .map_err(|_| "Porla returned an unexpected response.".to_string())?;
    if v.get("error").is_some_and(|e| !e.is_null()) {
        return Err("Porla login failed. Check the username and password.".into());
    }
    v["result"]["token"]
        .as_str()
        .map(|s| s.to_string())
        .filter(|s| !s.is_empty())
        .ok_or_else(|| "Porla login failed. Check the username and password.".to_string())
}

fn upload_porla(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    use base64::Engine;
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let agent = agent();
    let token = porla_token(base, &agent, &c.username, pw)?;
    let save_path = if c.save_path.is_empty() {
        "./".to_string()
    } else {
        c.save_path.clone()
    };
    let add = |payload: serde_json::Value| -> Result<(), String> {
        let mut r = agent
            .post(&format!("{base}/api/v1/jsonrpc"))
            .header("Content-Type", "application/json; charset=UTF-8")
            .header("Authorization", format!("Bearer {token}"))
            .send(payload.to_string().as_bytes())
            .map_err(http_error)?;
        let text = r.body_mut().read_to_string().map_err(http_error)?;
        let v = serde_json::from_str::<serde_json::Value>(&text)
            .map_err(|_| "Porla returned an unexpected response.".to_string())?;
        if v.get("error").is_some_and(|e| !e.is_null()) {
            return Err("Porla did not accept the upload.".into());
        }
        Ok(())
    };
    let mut params = serde_json::Map::new();
    params.insert("save_path".into(), serde_json::Value::String(save_path.clone()));
    if !c.label.is_empty() {
        params.insert("category".into(), serde_json::Value::String(c.label.clone()));
    }
    for m in magnets {
        let mut p = params.clone();
        p.insert("magnet_uri".into(), serde_json::Value::String(m.clone()));
        add(serde_json::json!({"jsonrpc": "2.0", "method": "torrents.add",
            "id": 1, "params": p}))?;
    }
    for (_, data) in files {
        let mut p = params.clone();
        p.insert(
            "ti".into(),
            serde_json::Value::String(base64::engine::general_purpose::STANDARD.encode(data)),
        );
        add(serde_json::json!({"jsonrpc": "2.0", "method": "torrents.add",
            "id": 1, "params": p}))?;
    }
    Ok(())
}

// ---------- Tixati ----------

fn upload_tixati(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let auth = basic_auth_value(&c.username, pw);
    let agent = agent();
    let send_mp = |mp: Multipart| -> Result<(), String> {
        let (ct, body) = mp.finish();
        let mut req = agent.post(&format!("{base}/transfers/action"));
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        req.header("Content-Type", ct)
            .send(body.as_slice())
            .map_err(http_error)?;
        Ok(())
    };
    for m in magnets {
        let mut mp = Multipart::new();
        mp.text("addlink", "Add");
        mp.text("addlinktext", m);
        // RTA sends an empty file part alongside magnet links.
        mp.body.extend_from_slice(
            format!(
                "--{}\r\nContent-Disposition: form-data; name=\"metafile\"; filename=\"\"\r\nContent-Type: application/octet-stream\r\n\r\n\r\n",
                mp.boundary
            )
            .as_bytes(),
        );
        mp.text("noautostart", if c.paused { "1" } else { "0" });
        send_mp(mp)?;
    }
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.text("addlinktext", "");
        mp.file("metafile", name, "application/octet-stream", data);
        mp.text("addmetafile", "Add");
        mp.text("noautostart", if c.paused { "1" } else { "0" });
        send_mp(mp)?;
    }
    Ok(())
}

// ---------- Elementum / tTorrent (simple multipart, optional Basic) ----------

fn upload_elementum(
    base: &str,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
    user: &str,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    let auth = basic_auth_value(user, pw);
    let agent = agent();
    let send_mp = |mp: Multipart| -> Result<(), String> {
        let (ct, body) = mp.finish();
        let mut req = agent.post(&format!("{base}/playuri"));
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        req.header("Content-Type", ct)
            .send(body.as_slice())
            .map_err(http_error)?;
        Ok(())
    };
    for m in magnets {
        let mut mp = Multipart::new();
        mp.text("uri", m);
        send_mp(mp)?;
    }
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.file("file", name, "application/x-bittorrent", data);
        send_mp(mp)?;
    }
    Ok(())
}

fn upload_ttorrent(
    base: &str,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
    user: &str,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    let auth = basic_auth_value(user, pw);
    let agent = agent();
    let send_mp = |path: &str, mp: Multipart| -> Result<(), String> {
        let (ct, body) = mp.finish();
        let mut req = agent.post(&format!("{base}{path}"));
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        req.header("Content-Type", ct)
            .send(body.as_slice())
            .map_err(http_error)?;
        Ok(())
    };
    for m in magnets {
        let mut mp = Multipart::new();
        mp.text("url", m);
        send_mp("/cmd/downloadFromUrl", mp)?;
    }
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.file("torrentfile", name, "application/x-bittorrent", data);
        send_mp("/cmd/downloadTorrent", mp)?;
    }
    Ok(())
}

// ---------- rqbit ----------

fn upload_rqbit(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if !c.username.is_empty() && password.is_none() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let auth = basic_auth_value(&c.username, pw);
    let agent = agent();
    let mut url = format!("{base}/torrents");
    if !c.save_path.is_empty() {
        url.push_str(&format!("?output_folder={}", url_encode(&c.save_path)));
    }
    let add = |body: &[u8], ct: &str| -> Result<(), String> {
        let mut req = agent.post(&url).header("Content-Type", ct.to_string());
        if let Some(a) = &auth {
            req = req.header("Authorization", a.clone());
        }
        let mut r = req.send(body).map_err(http_error)?;
        let text = r.body_mut().read_to_string().map_err(http_error)?;
        let id = serde_json::from_str::<serde_json::Value>(&text)
            .ok()
            .and_then(|v| v["id"].as_u64());
        if c.paused {
            if let Some(id) = id {
                let mut req = agent.post(&format!("{base}/torrents/{id}/pause"));
                if let Some(a) = &auth {
                    req = req.header("Authorization", a.clone());
                }
                req.send(b"").map_err(http_error)?;
            }
        }
        Ok(())
    };
    for m in magnets {
        add(m.as_bytes(), "text/plain")?;
    }
    for (_, data) in files {
        add(data, "application/x-bittorrent")?;
    }
    Ok(())
}

// ---------- QNAP Download Station ----------

fn qnap_sid(base: &str, agent: &ureq::Agent, user: &str, pw: &str) -> Result<String, String> {
    use base64::Engine;
    let mut mp = Multipart::new();
    mp.text("user", user);
    mp.text("pass", &base64::engine::general_purpose::STANDARD.encode(pw));
    let (ct, body) = mp.finish();
    let mut r = agent
        .post(&format!("{base}/downloadstation/V4/Misc/Login"))
        .header("Content-Type", ct)
        .send(body.as_slice())
        .map_err(|e| match e {
            ureq::Error::StatusCode(401 | 403) => {
                "QNAP refused access. Check the username and password.".into()
            }
            _ => http_error(e),
        })?;
    serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .ok()
    .and_then(|v| v["sid"].as_str().map(|s| s.to_string()))
    .filter(|s| !s.is_empty())
    .ok_or_else(|| "QNAP login failed. Check the username and password.".to_string())
}

fn upload_qnap(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if password.is_none() && !c.username.is_empty() {
        // Fall through to login, which fails loudly with bad credentials.
    }
    if password.is_none() && pw.is_empty() && !c.username.is_empty() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let agent = agent();
    let sid = qnap_sid(base, &agent, &c.username, pw)?;
    let send_mp = |path: &str, mut mp: Multipart| -> Result<(), String> {
        mp.text("sid", &sid);
        if !c.save_path.is_empty() {
            mp.text("temp", &c.save_path);
            mp.text("move", &c.save_path);
        }
        let (ct, body) = mp.finish();
        let mut r = agent
            .post(&format!("{base}/downloadstation/V4{path}"))
            .header("Content-Type", ct)
            .send(body.as_slice())
            .map_err(http_error)?;
        let text = r.body_mut().read_to_string().map_err(http_error)?;
        let code = serde_json::from_str::<serde_json::Value>(&text)
            .ok()
            .and_then(|v| v["error"].as_u64());
        if code == Some(0) || code == Some(8196) {
            Ok(())
        } else {
            Err("QNAP did not accept the upload.".into())
        }
    };
    for m in magnets {
        let mut mp = Multipart::new();
        mp.text("url", m);
        send_mp("/Task/AddUrl", mp)?;
    }
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.file("file", name, "application/octet-stream", data);
        send_mp("/Task/AddTorrent", mp)?;
    }
    Ok(())
}

// ---------- Synology Download Station ----------

fn synology_api_info(
    base: &str,
    agent: &ureq::Agent,
) -> Result<serde_json::Value, String> {
    let query = "api=SYNO.API.Info&version=1&method=query&query=SYNO.API.Auth,SYNO.DownloadStation.Task,SYNO.DownloadStation2.Task";
    let mut r = agent
        .get(&format!("{base}/webapi/query.cgi?{query}"))
        .call()
        .map_err(http_error)?;
    let v = serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .map_err(|_| "Synology returned an unexpected response.".to_string())?;
    if v["success"].as_bool() != Some(true) {
        return Err("Could not query the Synology API list.".into());
    }
    Ok(v["data"].clone())
}

fn synology_login(base: &str, user: &str, pw: &str) -> Result<(String, serde_json::Value, String), String> {
    let agent = agent();
    let data = synology_api_info(base, &agent)?;
    let auth = data["SYNO.API.Auth"].as_object().ok_or_else(|| {
        "SYNO.API.Auth is not available on this Synology device.".to_string()
    })?;
    let path = auth["path"].as_str().unwrap_or("entry.cgi");
    let max_v = auth["maxVersion"].as_u64().unwrap_or(2);
    let version = if max_v >= 7 { "6" } else { "2" };
    let mut r = agent
        .post(&format!("{base}/webapi/{path}"))
        .header("Content-Type", "application/x-www-form-urlencoded; charset=utf-8")
        .send_form([
            ("api", "SYNO.API.Auth"),
            ("version", version),
            ("method", "login"),
            ("account", user),
            ("passwd", pw),
            ("session", "DownloadStation"),
            ("format", "sid"),
        ])
        .map_err(|e| match e {
            ureq::Error::StatusCode(401 | 403) => {
                "Synology refused access. Check the username and password.".into()
            }
            _ => http_error(e),
        })?;
    let v = serde_json::from_str::<serde_json::Value>(
        &r.body_mut().read_to_string().map_err(http_error)?,
    )
    .map_err(|_| "Synology returned an unexpected response.".to_string())?;
    let sid = v["data"]["sid"].as_str().unwrap_or("");
    if v["success"].as_bool() == Some(true) && !sid.is_empty() {
        Ok((sid.to_string(), data, base.to_string()))
    } else {
        Err("Synology login failed. Check the username and password.".into())
    }
}

fn upload_synology(
    base: &str,
    c: &Config,
    files: &[(String, Vec<u8>)],
    magnets: &[String],
    password: Option<&str>,
) -> Result<(), String> {
    let pw = password.unwrap_or("");
    if password.is_none() && !c.username.is_empty() && pw.is_empty() {
        return Err("No saved password. Enter it in Settings and save before retrying.".into());
    }
    let (sid, apis, _) = synology_login(base, &c.username, pw)?;
    let agent = agent();
    let dest: Option<String> = if c.save_path.is_empty() {
        None
    } else {
        Some(c.save_path.trim_start_matches('/').to_string())
    };
    let finish = |mut r: ureq::http::Response<ureq::Body>| -> Result<(), String> {
        let text = r.body_mut().read_to_string().map_err(http_error)?;
        let v: serde_json::Value =
            serde_json::from_str(&text).map_err(|_| "Synology returned an unexpected response.".to_string())?;
        if v["success"].as_bool() == Some(true) {
            Ok(())
        } else {
            Err("Synology did not accept the upload.".into())
        }
    };
    if let Some(task2) = apis.get("SYNO.DownloadStation2.Task").and_then(|v| v.as_object()) {
        let path = task2["path"].as_str().unwrap_or("entry.cgi");
        let max_v = task2["maxVersion"].as_u64().unwrap_or(2).min(2).to_string();
        // Magnets via GET (RTA).
        for m in magnets {
            let mut q = format!(
                "{base}/webapi/{path}?_sid={}&api=SYNO.DownloadStation2.Task&version={}&method=create&type=url&create_list=false&url={}",
                url_encode(&sid),
                max_v,
                url_encode(m)
            );
            if let Some(d) = &dest {
                q.push_str(&format!("&destination={}", url_encode(&format!("\"{d}\""))));
            }
            finish(agent.get(&q).call().map_err(http_error)?)?;
        }
        for (name, data) in files {
            let mut mp = Multipart::new();
            mp.text("api", "SYNO.DownloadStation2.Task");
            mp.text("version", &max_v);
            mp.text("method", "create");
            mp.text("type", "\"file\"");
            mp.text("file", "[\"fileData\"]");
            mp.text("create_list", "false");
            if let Some(d) = &dest {
                mp.text("destination", &format!("\"{d}\""));
            }
            mp.file("fileData", name, "application/x-bittorrent", data);
            let (ct, body) = mp.finish();
            finish(
                agent
                    .post(&format!("{base}/webapi/{path}?_sid={}", url_encode(&sid)))
                    .header("Content-Type", ct)
                    .send(body.as_slice())
                    .map_err(http_error)?,
            )?;
        }
        return Ok(());
    }
    let task = apis.get("SYNO.DownloadStation.Task").and_then(|v| v.as_object()).ok_or_else(|| {
        "This Synology device has neither DownloadStation task API.".to_string()
    })?;
    let path = task["path"].as_str().unwrap_or("entry.cgi");
    let max_v = task["maxVersion"].as_u64().unwrap_or(2);
    for m in magnets {
        let mut form = vec![
            ("api", "SYNO.DownloadStation.Task".to_string()),
            ("version", max_v.min(3).to_string()),
            ("method", "create".to_string()),
            ("_sid", sid.clone()),
            ("uri", m.clone()),
        ];
        if let Some(d) = &dest {
            form.push(("destination", d.clone()));
        }
        let refs: Vec<(&str, &str)> = form.iter().map(|(k, v)| (*k, v.as_str())).collect();
        finish(
            agent
                .post(&format!("{base}/webapi/{path}"))
                .header("Content-Type", "application/x-www-form-urlencoded; charset=utf-8")
                .send_form(refs)
                .map_err(http_error)?,
        )?;
    }
    for (name, data) in files {
        let mut mp = Multipart::new();
        mp.text("api", "SYNO.DownloadStation.Task");
        mp.text("version", &max_v.min(2).to_string());
        mp.text("method", "create");
        mp.text("_sid", &sid);
        if let Some(d) = &dest {
            mp.text("destination", d);
        }
        mp.file("file", name, "application/x-bittorrent", data);
        let (ct, body) = mp.finish();
        finish(
            agent
                .post(&format!("{base}/webapi/{path}"))
                .header("Content-Type", ct)
                .send(body.as_slice())
                .map_err(http_error)?,
        )?;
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
        assert!(CLIENTS.iter().any(|c| c.0 == "transmission"));
        assert!(CLIENTS.iter().any(|c| c.0 == "synology-download-station"));
        assert_eq!(CLIENTS.len(), 13);
        assert!(response_ok_qb("Ok."));
        assert!(response_ok_qb(r#"{"success_count":1,"failure_count":0}"#));
        assert!(!response_ok_qb("Fails."));
        assert!(!response_ok_qb("<html>Login</html>"));
        assert!(!response_ok_qb(r#"{"success_count":1,"failure_count":1}"#));
    }
    #[test]
    fn parses_hashes_like_rta() {
        assert_eq!(
            magnet_info_hash("magnet:?xt=urn:btih:0123456789abcdef0123456789abcdef01234567"),
            Some("0123456789abcdef0123456789abcdef01234567".into())
        );
        assert_eq!(
            magnet_info_hash("magnet:?xt=urn:btih:MFRGGZDFMZTWQ2LKNNWG23TPOI&dn=x"),
            magnet_info_hash("magnet:?xt=urn%3Abtih%3AMFRGGZDFMZTWQ2LKNNWG23TPOI"),
        );
        // "abc" info dict: d3:foo3:bar4:infod4:name1:x6:lengthi1ee-e
        let torrent = b"d4:infod4:name1:x6:lengthi1eee";
        let h = torrent_info_hash(torrent).unwrap();
        assert_eq!(h.len(), 40);
        assert!(torrent_info_hash(b"not a torrent").is_none());
        let (label, dir, paused) = client_caps("tixati");
        assert!(!label && !dir && paused);
        let (label, dir, paused) = client_caps("synology-download-station");
        assert!(!label && dir && !paused);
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
                    assert!(text.contains("name=\"category\"\r\n\r\nmovies"));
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
            label: "movies".into(),
            ..Default::default()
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
    fn mock_transmission(expected_ok: bool) {
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let url = format!("http://{}", listener.local_addr().unwrap());
        let server = std::thread::spawn(move || {
            // 1. session handshake (empty POST -> 409 + session header).
            let (mut socket, _) = listener.accept().unwrap();
            socket
                .set_read_timeout(Some(Duration::from_secs(5)))
                .unwrap();
            let mut bytes = Vec::new();
            let split = loop {
                let mut b = [0; 1024];
                let n = socket.read(&mut b).unwrap();
                bytes.extend_from_slice(&b[..n]);
                if let Some(i) = bytes.windows(4).position(|w| w == b"\r\n\r\n") {
                    break i + 4;
                }
            };
            let headers = String::from_utf8_lossy(&bytes[..split]).to_lowercase();
            assert!(headers.starts_with("post /transmission/rpc "));
            socket
                .write_all(
                    b"HTTP/1.1 409 Conflict\r\nX-Transmission-Session-Id: test-session\r\nContent-Length: 0\r\nConnection: close\r\n\r\n",
                )
                .unwrap();
            // 2. torrent-add with metainfo + session header + basic auth.
            let (mut socket, _) = listener.accept().unwrap();
            socket
                .set_read_timeout(Some(Duration::from_secs(5)))
                .unwrap();
            let mut bytes = Vec::new();
            let split = loop {
                let mut b = [0; 1024];
                let n = socket.read(&mut b).unwrap();
                bytes.extend_from_slice(&b[..n]);
                if let Some(i) = bytes.windows(4).position(|w| w == b"\r\n\r\n") {
                    break i + 4;
                }
            };
            let headers = String::from_utf8_lossy(&bytes[..split]).to_lowercase();
            assert!(headers.contains("x-transmission-session-id: test-session"));
            assert!(headers.contains("authorization: basic "));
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
                bytes.extend_from_slice(&b[..n]);
            }
            let body = String::from_utf8_lossy(&bytes[split..]).into_owned();
            assert!(body.contains("torrent-add"));
            assert!(body.contains("download-dir"));
            let reply = if expected_ok {
                r#"{"result":"success","arguments":{"torrent-added":{"hashString":"ABC"}}}"#
            } else {
                r#"{"result":"failure"}"#
            };
            write!(
                socket,
                "HTTP/1.1 200 OK\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{reply}",
                reply.len()
            )
            .unwrap();
            if expected_ok {
                // 3. label via torrent-set.
                let (mut socket, _) = listener.accept().unwrap();
                socket
                    .set_read_timeout(Some(Duration::from_secs(5)))
                    .unwrap();
                let mut bytes = Vec::new();
                let split = loop {
                    let mut b = [0; 1024];
                    let n = socket.read(&mut b).unwrap();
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
                    bytes.extend_from_slice(&b[..n]);
                }
                let body = String::from_utf8_lossy(&bytes[split..]).into_owned();
                assert!(body.contains("torrent-set"));
                let reply = r#"{"result":"success"}"#;
                write!(
                    socket,
                    "HTTP/1.1 200 OK\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{reply}",
                    reply.len()
                )
                .unwrap();
            }
        });
        let dir =
            std::env::temp_dir().join(format!("grove-torrent-tr-{:x}", rand::random::<u128>()));
        std::fs::create_dir(&dir).unwrap();
        let path = dir.join("a.torrent");
        std::fs::write(&path, b"d4:infod4:name1:x6:lengthi1eee").unwrap();
        let c = Config {
            url,
            client: "transmission".into(),
            username: "u".into(),
            save_path: "/dl".into(),
            label: "tv".into(),
            paused: true,
            ..Default::default()
        };
        let result = upload(&c, &[path.to_string_lossy().into_owned()], Some("p"));
        std::fs::remove_dir_all(dir).unwrap();
        server.join().unwrap();
        assert_eq!(result.is_ok(), expected_ok, "{result:?}");
    }
    #[test]
    fn transmission_adds_with_session_and_label() {
        mock_transmission(true);
    }
    #[test]
    fn transmission_reports_add_failure() {
        mock_transmission(false);
    }
    /// qBittorrent answers a bare 409 when nothing was added; grove-torrent
    /// then asks /torrents/info by info-hash and reports a duplicate as one.
    fn mock_qb_conflict(info_hits: bool, want_already: bool) {
        let torrent = b"d4:infod4:name1:x6:lengthi1eee";
        let hash = torrent_info_hash(torrent).unwrap();
        let listener = TcpListener::bind("127.0.0.1:0").unwrap();
        let url = format!("http://{}", listener.local_addr().unwrap());
        let info_body = if info_hits {
            format!(r#"[{{"hash":"{hash}"}}]"#)
        } else {
            "[]".into()
        };
        let server = std::thread::spawn(move || {
            // 1. login.
            let (mut socket, _) = listener.accept().unwrap();
            socket
                .set_read_timeout(Some(Duration::from_secs(5)))
                .unwrap();
            let mut bytes = Vec::new();
            let split = loop {
                let mut b = [0; 1024];
                let n = socket.read(&mut b).unwrap();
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
                bytes.extend_from_slice(&b[..n]);
            }
            assert!(headers.starts_with("post /api/v2/auth/login "));
            socket.write_all(b"HTTP/1.1 200 OK\r\nSet-Cookie: QBT_SID_8080=test-session; path=/\r\nContent-Length: 3\r\nConnection: close\r\n\r\nOk.").unwrap();
            // 2. add -> bare 409, as for a duplicate.
            let (mut socket, _) = listener.accept().unwrap();
            socket
                .set_read_timeout(Some(Duration::from_secs(5)))
                .unwrap();
            let mut bytes = Vec::new();
            let split = loop {
                let mut b = [0; 1024];
                let n = socket.read(&mut b).unwrap();
                bytes.extend_from_slice(&b[..n]);
                if let Some(i) = bytes.windows(4).position(|w| w == b"\r\n\r\n") {
                    break i + 4;
                }
            };
            let headers = String::from_utf8_lossy(&bytes[..split]).to_lowercase();
            assert!(headers.starts_with("post /api/v2/torrents/add "));
            assert!(headers.contains("cookie: qbt_sid_8080=test-session"));
            socket
                .write_all(b"HTTP/1.1 409 Conflict\r\nContent-Length: 0\r\nConnection: close\r\n\r\n")
                .unwrap();
            // 3. info query by hash, with the session cookie.
            let (mut socket, _) = listener.accept().unwrap();
            socket
                .set_read_timeout(Some(Duration::from_secs(5)))
                .unwrap();
            let mut bytes = Vec::new();
            let split = loop {
                let mut b = [0; 1024];
                let n = socket.read(&mut b).unwrap();
                bytes.extend_from_slice(&b[..n]);
                if let Some(i) = bytes.windows(4).position(|w| w == b"\r\n\r\n") {
                    break i + 4;
                }
            };
            let head = String::from_utf8_lossy(&bytes[..split]).to_lowercase();
            assert!(head.starts_with("get /api/v2/torrents/info?hashes="));
            assert!(head.contains("cookie: qbt_sid_8080=test-session"));
            write!(
                socket,
                "HTTP/1.1 200 OK\r\nContent-Length: {}\r\nConnection: close\r\n\r\n{info_body}",
                info_body.len()
            )
            .unwrap();
        });
        let dir =
            std::env::temp_dir().join(format!("grove-torrent-dup-{:x}", rand::random::<u128>()));
        std::fs::create_dir(&dir).unwrap();
        let path = dir.join("a.torrent");
        std::fs::write(&path, torrent).unwrap();
        let c = Config {
            url,
            username: "test".into(),
            ..Default::default()
        };
        let result = upload(&c, &[path.to_string_lossy().into_owned()], Some("p"));
        std::fs::remove_dir_all(dir).unwrap();
        server.join().unwrap();
        assert!(result.is_err());
        let msg = result.unwrap_err();
        assert_eq!(msg.contains("already in qBittorrent"), want_already, "{msg}");
    }
    #[test]
    fn qb_conflict_reports_duplicate() {
        mock_qb_conflict(true, true);
    }
    #[test]
    fn qb_conflict_without_match_stays_generic() {
        mock_qb_conflict(false, false);
    }
}
