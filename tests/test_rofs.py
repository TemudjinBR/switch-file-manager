"""Leitores próprios de HD em EXT2/EXT3/EXT4 e NTFS, só leitura (0.14.0).

Imagens de verdade em tests/fixtures/rofs (geradas por
scripts/make_rofs_fixtures.sh com mke2fs e mkntfs/ntfs-3g): o leitor percorre
a árvore e cada arquivo é conferido por tamanho e CRC32. A imagem NTFS tem um
arquivo em mais de 500 pedaços, com a lista em três registros do MFT, e o
próprio MFT fragmentado."""
from pathlib import Path
import lzma
import shutil
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import rofs_fixture_tree  # noqa: E402


class RofsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        compiler = shutil.which("gcc")
        if compiler is None:
            raise AssertionError("gcc é necessário para o teste dos leitores EXT/NTFS")
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm_rofs_")
        cls.binary = Path(cls.tmp.name) / "rofs_dump"
        sources = sorted(str(p) for p in (ROOT / "src/storage/rofs").glob("rofs*.c") if p.name != "rofs_dev.c")
        subprocess.run([compiler, "-std=c11", "-D_GNU_SOURCE", "-Wall", "-Wextra", "-Werror", "-O1",
                        "-I", str(ROOT / "src"), str(ROOT / "tests/host/rofs_dump.c"), *sources,
                        "-o", str(cls.binary)], check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def image(self, name):
        target = Path(self.tmp.name) / f"{name}.img"
        if not target.exists():
            target.write_bytes(lzma.decompress((ROOT / f"tests/fixtures/rofs/{name}.img.xz").read_bytes()))
        return target

    def dump(self, name, kind, *queries):
        result = subprocess.run([str(self.binary), str(self.image(name)), kind, *queries],
                                capture_output=True, text=True, timeout=300)
        self.assertEqual(result.returncode, 0, result.stderr)
        return result.stdout.splitlines(), result.stderr

    def check_tree(self, name, kind, version):
        lines, info = self.dump(name, kind)
        lines = sorted(line for line in lines if "lost+found" not in line)
        self.assertEqual(lines, rofs_fixture_tree.manifest())
        self.assertIn(f"versao={version}", info)

    def test_ext2_blocos_indiretos(self):
        self.check_tree("ext2", "ext", 2)

    def test_ext3(self):
        self.check_tree("ext3", "ext", 3)

    def test_ext4_extents_64bit_dados_no_inode(self):
        self.check_tree("ext4", "ext", 4)

    def test_ntfs_fragmentado_com_lista_de_atributos(self):
        self.check_tree("ntfs", "ntfs", 0)

    def test_ntfs_nomes_sem_diferenciar_maiusculas(self):
        lines, _ = self.dump("ntfs", "ntfs", "/jogos/JOGO A [0100].NSP", "/ACENTUAÇÃO/ÇÃO.TXT", "/nada",
                             "/Jogos/Sub/b.xci/x")
        self.assertEqual(lines, ["STAT\t0\t307217\t/jogos/JOGO A [0100].NSP", "STAT\t0\t12\t/ACENTUAÇÃO/ÇÃO.TXT",
                                 "ERR\t2\t/nada", "ERR\t20\t/Jogos/Sub/b.xci/x"])

    def test_ext_diferencia_maiusculas(self):
        lines, _ = self.dump("ext4", "ext", "/jogos", "/Jogos/Sub/b.xci", "/")
        self.assertEqual(lines, ["ERR\t2\t/jogos", "STAT\t0\t5000\t/Jogos/Sub/b.xci", "STAT\t1\t0\t/"])

    def test_imagem_corrompida_nao_monta(self):
        data = bytearray(self.image("ntfs").read_bytes()[:1 << 20])
        data[3:11] = b"XXXXXXXX"
        bad = Path(self.tmp.name) / "ruim.img"
        bad.write_bytes(bytes(data))
        result = subprocess.run([str(self.binary), str(bad), "ntfs"], capture_output=True, text=True, timeout=60)
        self.assertNotEqual(result.returncode, 0)

    def test_codigo_sem_gpl(self):
        for path in (ROOT / "src/storage/rofs").glob("*"):
            text = path.read_text(encoding="utf-8")
            self.assertNotIn("GNU General Public", text, path.name)
            self.assertIn("MIT", text.split("\n", 6)[0] + "".join(text.split("\n", 6)[1:5]), path.name)


if __name__ == "__main__":
    unittest.main()
