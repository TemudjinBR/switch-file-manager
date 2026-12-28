"""Instalar pelo navegador do celular (0.16.0): servidor real em 127.0.0.1."""
from pathlib import Path
import http.client
import shutil
import subprocess
import tempfile
import unittest
import urllib.parse

ROOT = Path(__file__).resolve().parents[1]


class WebInstallTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm_web_")
        cls.dir = Path(cls.tmp.name)
        cls.binary = cls.dir / "web"
        subprocess.run([shutil.which("g++"), "-std=c++17", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                        str(ROOT / "tests/host/web_install_main.cpp"), str(ROOT / "src/network/web_install.cpp"),
                        str(ROOT / "src/storage/big_file.cpp"), "-o", str(cls.binary)],
                       check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_nomes(self):
        lines = ["jogo.nsp", "Super%20Jogo%20%5B0100%5D.xci", "../../atmosphere/x.nsp", "a.exe", ".oculto.nsp",
                 "c%3A.nsp", "ok.NSZ", "pasta%2Fsub%2Fj.xcz", "quebra%0A.nsp"]
        out = subprocess.run([str(self.binary)], input="\n".join(lines) + "\n", capture_output=True, text=True).stdout
        self.assertEqual(out.splitlines(), ["[jogo.nsp]", "[Super Jogo [0100].xci]", "[x.nsp]", "[]", "[]", "[]",
                                            "[ok.NSZ]", "[j.xcz]", "[]"])

    def test_pagina_e_envio(self):
        folder = self.dir / "recebidos"
        proc = subprocess.Popen([str(self.binary), str(folder)], stdout=subprocess.PIPE, text=True)
        try:
            addr = proc.stdout.readline().split()[1]
            host, port = addr.replace("http://", "").split(":")
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", "/")
            page = conn.getresponse()
            body = page.read().decode()
            self.assertEqual(page.status, 200)
            self.assertIn("Enviar jogos para o Switch", body)
            payload = bytes(range(256)) * 4000
            for name in ["Meu Jogo.nsp", "Meu Jogo.nsp"]:
                conn = http.client.HTTPConnection(host, int(port), timeout=10)
                conn.request("PUT", "/upload?name=" + urllib.parse.quote(name), body=payload)
                r = conn.getresponse()
                self.assertEqual((r.status, r.read()), (200, b'{"ok":true}'))
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("PUT", "/upload?name=virus.exe", body=b"x")
            r = conn.getresponse()
            self.assertEqual(r.status, 400)
            r.read()
            # Envio cortado: conexão fecha antes do fim; nada fica na pasta.
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.putrequest("PUT", "/upload?name=cortado.xci")
            conn.putheader("Content-Length", "100000")
            conn.endheaders()
            conn.send(b"y" * 5000)
            conn.close()
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", "/nada")
            r = conn.getresponse()
            self.assertEqual(r.status, 404)
            r.read()
            (folder / "parar").write_text("")
            out, _ = proc.communicate(timeout=15)
        finally:
            if proc.poll() is None:
                proc.kill()
        self.assertIn("OK 1", out)
        self.assertEqual((folder / "Meu Jogo.nsp").read_bytes(), payload)
        self.assertEqual((folder / "Meu Jogo (2).nsp").read_bytes(), payload)
        self.assertEqual(out.count("GOT "), 2)
        leftovers = sorted(p.name for p in folder.iterdir())
        self.assertEqual(leftovers, ["Meu Jogo (2).nsp", "Meu Jogo.nsp", "parar"])


if __name__ == "__main__":
    unittest.main()
