"""Run with an isolated grove-torrent binary and a loopback-only qBittorrent stand-in."""

from http.server import BaseHTTPRequestHandler, HTTPServer
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import threading


class Receiver(BaseHTTPRequestHandler):
    def do_POST(self):
        body = self.rfile.read(int(self.headers["Content-Length"]))
        self.server.requests.append((self.path, body))
        self.send_response(200)
        self.end_headers()
        self.wfile.write(b"Ok.")


with tempfile.TemporaryDirectory() as tmp, HTTPServer(("127.0.0.1", 0), Receiver) as server:
    helper = Path(sys.argv[1]).resolve()
    config = Path(tmp)
    env = dict(os.environ, HOME=tmp, XDG_CONFIG_HOME=tmp, NO_PROXY="*", no_proxy="*")
    endpoint = f"http://127.0.0.1:{server.server_port}"
    subprocess.run([helper, "--configure", "--url", endpoint + "/", "--username", "sample"],
                   check=True, env=env)
    settings = json.loads((config / "grove/torrent.json").read_text())
    assert settings["url"] == endpoint and settings["username"] == "sample"
    torrent = config / "test [file].torrent"
    content = b"dummy\x00binary\xff"
    torrent.write_bytes(content)
    server.requests = []
    worker = threading.Thread(target=server.serve_forever, daemon=True)
    worker.start()
    try:
        subprocess.run([helper, torrent.as_uri()], env=env, check=True, timeout=10)
        assert len(server.requests) == 1
        route, body = server.requests[0]
        assert route == "/api/v2/torrents/add"
        assert b'filename="test [file].torrent"' in body
        assert content in body
        assert subprocess.run([helper, config / "missing.torrent"], env=env).returncode == 1
    finally:
        server.shutdown()
        worker.join()
