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
                        str(ROOT / "src/network/torrent.cpp"), str(ROOT / "src/storage/big_file.cpp"), "-o", str(cls.binary)],
                       check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def test_fila_magnet_e_url_atomica(self):
        subprocess.run([str(self.binary), "--queue"], check=True)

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
            hostport, base = addr.replace("http://", "").split("/", 1)
            base = "/" + base
            host, port = hostport.split(":")
            self.assertTrue(base.endswith("/") and len(base) > 8)
            # Sem a senha do endereço, nada passa (outra pessoa na mesma rede).
            for method, path in [("GET", "/"), ("PUT", "/upload?name=x.nsp")]:
                conn = http.client.HTTPConnection(host, int(port), timeout=10)
                conn.request(method, path, body=b"x" if method == "PUT" else None)
                r = conn.getresponse()
                self.assertEqual(r.status, 403)
                r.read()
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", base)
            page = conn.getresponse()
            body = page.read().decode()
            self.assertEqual(page.status, 200)
            self.assertIn("Enviar jogos para o Switch", body)
            payload = bytes(range(256)) * 4000
            for name in ["Meu Jogo.nsp", "Meu Jogo.nsp"]:
                conn = http.client.HTTPConnection(host, int(port), timeout=10)
                conn.request("PUT", base + "upload?name=" + urllib.parse.quote(name), body=payload)
                r = conn.getresponse()
                self.assertEqual((r.status, r.read()), (200, b'{"ok":true}'))
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("PUT", base + "upload?name=virus.exe", body=b"x")
            r = conn.getresponse()
            self.assertEqual(r.status, 400)
            r.read()
            # Envio cortado: conexão fecha antes do fim; nada fica na pasta.
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.putrequest("PUT", base + "upload?name=cortado.xci")
            conn.putheader("Content-Length", "100000")
            conn.endheaders()
            conn.send(b"y" * 5000)
            conn.close()
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", base + "nada")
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

    def test_modo_arquivos_aceita_qualquer_arquivo_e_links(self):
        folder = self.dir / "pasta-aberta"
        proc = subprocess.Popen([str(self.binary), str(folder), "arquivos"], stdout=subprocess.PIPE, text=True)
        try:
            addr = proc.stdout.readline().split()[1]
            hostport, base = addr.replace("http://", "").split("/", 1)
            base = "/" + base
            host, port = hostport.split(":")
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", base)
            body = conn.getresponse().read().decode()
            self.assertIn("Enviar arquivos para o Switch", body)
            self.assertIn("Enviar link", body)
            # Endereço sem a barra final redireciona para o certo (com o código).
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", base.rstrip("/"))
            r = conn.getresponse()
            self.assertEqual(r.status, 301)
            self.assertEqual(r.getheader("Location"), base)
            r.read()
            for name, status in [("foto.jpg", 200), ("x.sfm-part", 400), ("../fora.txt", 200),
                                 ("LEIAME", 200), ("LEIAME", 200)]:
                conn = http.client.HTTPConnection(host, int(port), timeout=10)
                conn.request("PUT", base + "upload?name=" + urllib.parse.quote(name), body=b"conteudo")
                r = conn.getresponse()
                self.assertEqual(r.status, status, name)
                r.read()
            for link, status in [("https://drive.google.com/file/d/abc/view", 200), ("javascript:alert(1)", 400),
                                 ("https://com espaco", 400), ("magnet:?xt=urn:btih:bad", 400),
                                 ("magnet:?xt=urn:btih:" + "ab"*20, 200)]:
                conn = http.client.HTTPConnection(host, int(port), timeout=10)
                conn.request("POST", base + "link", body=link.encode())
                r = conn.getresponse()
                self.assertEqual(r.status, status, link)
                r.read()
            (folder / "parar").write_text("")
            out, _ = proc.communicate(timeout=15)
        finally:
            if proc.poll() is None:
                proc.kill()
        self.assertIn("LINK https://drive.google.com/file/d/abc/view", out)
        self.assertIn("LINK magnet:?xt=urn:btih:" + "ab"*20, out)
        self.assertEqual(out.count("LINK "), 2)
        # Nome com pasta vira só o nome: nada sai da pasta escolhida.
        self.assertEqual(sorted(p.name for p in folder.iterdir()), ["LEIAME", "LEIAME (2)", "fora.txt", "foto.jpg", "parar"])


    def test_cliente_lento_nao_trava_o_servidor(self):
        """Um aparelho que manda o pedido aos poucos é desligado em ~5 s e não trava o B."""
        import socket, time
        folder = self.dir / "lento"
        proc = subprocess.Popen([str(self.binary), str(folder), "arquivos"], stdout=subprocess.PIPE, text=True)
        try:
            addr = proc.stdout.readline().split()[1]
            hostport, base = addr.replace("http://", "").split("/", 1)
            host, port = hostport.split(":")
            slow = socket.create_connection((host, int(port)), timeout=10)
            slow.sendall(b"GET /")  # nunca termina o cabeçalho
            start = time.monotonic()
            slow.settimeout(10)
            self.assertEqual(slow.recv(10), b"")  # o Switch fecha a conexão
            self.assertLess(time.monotonic() - start, 8)
            slow.close()
            # Outro cliente é atendido logo depois.
            conn = http.client.HTTPConnection(host, int(port), timeout=10)
            conn.request("GET", "/" + base)
            self.assertEqual(conn.getresponse().status, 200)
            # E o pedido para parar (B) é atendido mesmo com alguém conectado e mudo.
            mute = socket.create_connection((host, int(port)), timeout=10)
            folder.mkdir(parents=True, exist_ok=True)
            (folder / "parar").write_text("")
            start = time.monotonic()
            proc.communicate(timeout=10)
            self.assertLess(time.monotonic() - start, 3)
            mute.close()
        finally:
            if proc.poll() is None:
                proc.kill()

if __name__ == "__main__":
    unittest.main()
