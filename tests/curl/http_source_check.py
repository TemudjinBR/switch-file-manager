"""Origem HTTP da instalação por link (0.12.1) contra um servidor local.

Fora da descoberta automática (o contêiner devkitPro não tem libcurl de
desenvolvimento e a suíte nativa não aceita dispensas). Roda no job de
testes do CI, que instala libcurl4-openssl-dev: python3 tests/curl/http_source_check.py
"""
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import re
import shutil
import subprocess
import tempfile
import threading
import unittest

ROOT = Path(__file__).resolve().parents[2]
DATA = bytes(i % 251 for i in range(300000))
CURL_HEADER = any(Path(p).is_file() for p in ("/usr/include/curl/curl.h", "/usr/include/x86_64-linux-gnu/curl/curl.h"))


class Handler(BaseHTTPRequestHandler):
    protocol_version = "HTTP/1.1"

    def log_message(self, *args):
        pass

    def send(self, status, body, headers=()):
        self.send_response(status)
        for key, value in headers:
            self.send_header(key, value)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_range(self):
        match = re.fullmatch(r"bytes=(\d+)-(\d+)", self.headers.get("Range", ""))
        if not match:
            return self.send(200, DATA)
        first, last = int(match.group(1)), min(int(match.group(2)), len(DATA) - 1)
        return self.send(206, DATA[first:last + 1],
                         [("Content-Range", f"bytes {first}-{last}/{len(DATA)}"),
                          ("Content-Type", "application/octet-stream")])

    def do_GET(self):
        if self.path.startswith("/lista/"):
            page = (b'<html><body><a href="../">..</a><a href="Jogo%20A.nsp">Jogo A.nsp</a>'
                    b'<a href="foto.png">foto</a><a href="/range/b.xci">b</a></body></html>')
            return self.send(200, page, [("Content-Type", "text/html")])
        if self.path.startswith("/vazia/"):
            return self.send(200, b"<html><a href='x.txt'>x</a></html>", [("Content-Type", "text/html")])
        if self.path.startswith("/named"):
            match = re.fullmatch(r"bytes=(\d+)-(\d+)", self.headers.get("Range", ""))
            first, last = int(match.group(1)), min(int(match.group(2)), len(DATA) - 1)
            return self.send(206, DATA[first:last + 1],
                             [("Content-Range", f"bytes {first}-{last}/{len(DATA)}"),
                              ("Content-Disposition", "attachment; filename*=UTF-8''Jogo%20Teste%20%5Bv0%5D.nsp"),
                              ("Content-Type", "application/octet-stream")])
        if self.path.startswith("/range/"):
            match = re.fullmatch(r"bytes=(\d+)-(\d+)", self.headers.get("Range", ""))
            if not match:
                return self.send(200, DATA)
            first, last = int(match.group(1)), min(int(match.group(2)), len(DATA) - 1)
            return self.send(206, DATA[first:last + 1],
                             [("Content-Range", f"bytes {first}-{last}/{len(DATA)}"),
                              ("Content-Type", "application/octet-stream")])
        if self.path.startswith("/plain/"):
            return self.send(200, DATA, [("Content-Type", "application/octet-stream")])
        if self.path.startswith("/html/"):
            return self.send(200, b"<html>login</html>", [("Content-Type", "text/html; charset=utf-8")])
        if self.path.startswith("/drivewarn"):
            # Imitação da página de aviso de vírus do Google Drive (arquivo grande).
            if "confirm=t" in self.path and "uuid=abc-123" in self.path:
                return self.do_range()
            page = (b'<html><body><form id="download-form" action="/drivewarn/download" method="get">'
                    b'<input type="submit" value="Download anyway">'
                    b'<input type="hidden" name="id" value="1AbCdEfGhIjK">'
                    b'<input type="hidden" name="export" value="download">'
                    b'<input type="hidden" name="confirm" value="t">'
                    b'<input type="hidden" name="uuid" value="abc-123"></form></body></html>')
            return self.send(200, page, [("Content-Type", "text/html; charset=utf-8")])
        if self.path.startswith("/quota"):
            return self.send(200, b"<html>Quota exceeded for this file</html>", [("Content-Type", "text/html")])
        if self.path.startswith("/flaky/"):
            # Primeira leitura grande: manda metade e derruba a conexão (queda de rede).
            match = re.fullmatch(r"bytes=(\d+)-(\d+)", self.headers.get("Range", ""))
            first, last = int(match.group(1)), min(int(match.group(2)), len(DATA) - 1)
            length = last - first + 1
            if length > 1000 and not getattr(self.server, "dropped", False):
                self.server.dropped = True
                self.send_response(206)
                self.send_header("Content-Range", f"bytes {first}-{last}/{len(DATA)}")
                self.send_header("Content-Type", "application/octet-stream")
                self.send_header("Content-Length", str(length))
                self.end_headers()
                self.wfile.write(DATA[first:first + length // 2])
                self.wfile.flush()
                self.close_connection = True
                return
            return self.do_range()
        if self.path == "/redirect":
            return self.send(302, b"", [("Location", "/range/jogo.nsp")])
        return self.send(404, b"nao", [("Content-Type", "text/plain")])


class HttpSourceTests(unittest.TestCase):
    def test_http_source_against_local_server(self):
        self.assertTrue(CURL_HEADER, "instale libcurl4-openssl-dev")
        self.assertIsNotNone(shutil.which("g++"))
        subprocess.run(["python3", str(ROOT / "scripts/prepare.py")], check=True, capture_output=True)
        server = ThreadingHTTPServer(("127.0.0.1", 0), Handler)
        thread = threading.Thread(target=server.serve_forever, daemon=True)
        thread.start()
        try:
            with tempfile.TemporaryDirectory(prefix="sfm_http_") as directory:
                binary = Path(directory) / "http"
                subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-I", str(ROOT / "include"),
                                "-I", str(ROOT / "build/generated"),
                                str(ROOT / "tests/host/http_source_main.cpp"),
                                str(ROOT / "src/install/http_source.cpp"),
                    str(ROOT / "src/install/install_link.cpp"), "-lcurl", "-o", str(binary)],
                               check=True, capture_output=True, text=True)
                result = subprocess.run([str(binary), f"http://127.0.0.1:{server.server_address[1]}"],
                                        capture_output=True, text=True, timeout=60)
                self.assertEqual(result.returncode, 0, result.stderr)
        finally:
            server.shutdown()


if __name__ == "__main__":
    unittest.main()
