"""Backup e restauração de saves (0.16.0): cópia de árvore, confirmação por arquivo, nomes."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class SaveBackupTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm_saves_")
        cls.dir = Path(cls.tmp.name)
        cls.binary = cls.dir / "saves"
        subprocess.run([shutil.which("g++"), "-std=c++17", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                        str(ROOT / "tests/host/save_backup_main.cpp"), str(ROOT / "src/install/save_backup.cpp"),
                        "-Wl,--wrap=opendir", "-o", str(cls.binary)], check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def run_tool(self, *args, fail_dir=""):
        env = dict(os.environ, TZ="UTC", SFM_FAIL_DIR=fail_dir)
        return subprocess.run([str(self.binary), *map(str, args)], capture_output=True, text=True, env=env, timeout=60).stdout

    def make_save(self, root):
        (root / "slot1").mkdir(parents=True)
        (root / "slot1" / "data.bin").write_bytes(os.urandom(300000))
        (root / "config.ini").write_text("idioma=pt\n")
        (root / "vazio").mkdir()
        return root

    def test_nomes(self):
        out = self.run_tool("names").splitlines()
        self.assertEqual(out, ["[Zelda  Tears of  Kingdom]", "[Mario Kart 8 [0100152000022000]]",
                               "[Jogo [0000000000000001]]", "[oculto]", "[1970-01-01_00-00-00]"])

    def test_backup_e_restauracao(self):
        save = self.make_save(self.dir / "save_console")
        backup = self.dir / "cartao" / "saves" / "Jogo [01]" / "Flavio" / "2026-12-28_10-00-00"
        out = self.run_tool("copy", save, backup)
        self.assertIn("ok=1 commits=2 ticks>0=1", out)
        self.assertEqual((backup / "slot1" / "data.bin").read_bytes(), (save / "slot1" / "data.bin").read_bytes())
        self.assertTrue((backup / "vazio").is_dir())
        # Restaurar: limpa o save e copia o backup de volta.
        (save / "lixo.tmp").write_text("x")
        self.assertIn("ok=1", self.run_tool("clear", save))
        self.assertEqual(list(save.iterdir()), [])
        self.assertIn("ok=1 commits=2", self.run_tool("copy", backup, save))
        self.assertEqual(sorted(p.name for p in save.iterdir()), ["config.ini", "slot1", "vazio"])

    def test_pasta_ilegivel_nunca_vira_backup_ok(self):
        # Achado do teste externo (0.16.0 a 0.17.4): uma subpasta que não pôde ser
        # lida passava por vazia; o backup dizia ok e ficava sem o arquivo.
        save = self.make_save(self.dir / "s_privada")
        (save / "privada").mkdir()
        (save / "privada" / "dado.txt").write_text("segredo")
        backup = self.dir / "d_privada"
        out = self.run_tool("copy", save, backup, fail_dir="privada")
        self.assertIn("ok=0", out)
        self.assertNotIn("ok=1", out)
        self.assertIn("Nada foi copiado", out)
        # Sem a falha, o mesmo save copia tudo, inclusive privada/dado.txt.
        out = self.run_tool("copy", save, self.dir / "d_privada_ok")
        self.assertIn("ok=1 commits=3", out)
        self.assertEqual((self.dir / "d_privada_ok" / "privada" / "dado.txt").read_text(), "segredo")
        # Restaurar não pode dizer que limpou uma pasta que não conseguiu ler.
        self.assertIn("ok=0", self.run_tool("clear", save, fail_dir="privada"))
        self.assertTrue((save / "privada" / "dado.txt").exists())

    def test_cancelar_e_recusa(self):
        save = self.make_save(self.dir / "s2")
        self.assertIn("ok=0 err=Cancelado.", self.run_tool("cancel", save, self.dir / "d2"))
        out = self.run_tool("refuse", save, self.dir / "d3")
        self.assertIn("ok=0", out)
        self.assertIn("recusou", out)

    def test_lista_mais_novo_primeiro(self):
        game = self.dir / "lista"
        for rel in ["Ana/2026-01-01_00-00-00", "Bia/2026-12-28_09-00-00", "Ana/2026-06-01_00-00-00"]:
            (game / rel).mkdir(parents=True)
        (game / "solto.txt").write_text("")
        self.assertEqual(self.run_tool("list", game).splitlines(),
                         ["Bia/2026-12-28_09-00-00", "Ana/2026-06-01_00-00-00", "Ana/2026-01-01_00-00-00"])


if __name__ == "__main__":
    unittest.main()
