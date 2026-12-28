"""Conferir NSP/NSZ/XCI antes de instalar (0.16.0): hash de cada NCA contra o ID no nome."""
from pathlib import Path
import hashlib
import shutil
import struct
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


def nca(seed, size):
    data = bytes((i * 7 + seed * 13 + (i >> 8)) & 0xFF for i in range(size))
    return hashlib.sha256(data).hexdigest()[:32] + ".nca", data


def partition(entries, hfs=False):
    names = b""
    offsets = []
    for name, _ in entries:
        offsets.append(len(names))
        names += name.encode() + b"\0"
    header = (b"HFS0" if hfs else b"PFS0") + struct.pack("<II", len(entries), len(names)) + b"\0" * 4
    table = b""
    pos = 0
    for (name, data), name_offset in zip(entries, offsets):
        if hfs:
            table += struct.pack("<QQII", pos, len(data), name_offset, 0x200) + b"\0" * 8 + b"\0" * 32
        else:
            table += struct.pack("<QQII", pos, len(data), name_offset, 0)
        pos += len(data)
    return header + table + names + b"".join(data for _, data in entries)


class PackageVerifyTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm_verify_")
        cls.dir = Path(cls.tmp.name)
        cls.binary = cls.dir / "verify"
        subprocess.run([shutil.which("g++"), "-std=c++17", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                        str(ROOT / "tests/host/verify_main.cpp"), str(ROOT / "src/install/package_verify.cpp"),
                        "-o", str(cls.binary)], check=True, capture_output=True, text=True)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def run_on(self, data, name, *extra):
        path = self.dir / name
        path.write_bytes(data)
        out = subprocess.run([str(self.binary), str(path), *extra], capture_output=True, text=True, timeout=120)
        self.assertEqual(out.returncode, 0, out.stderr)
        return out.stdout

    def test_nsp_integro(self):
        entries = [nca(1, 300000), nca(2, 5000), ("x.cnmt.xml", b"<x/>"), ("0100abcd123400000000000000000005.tik", b"t" * 64)]
        out = self.run_on(partition(entries), "bom.nsp")
        self.assertIn("ok=1 cancelled=0 checked=2 structural=0 problems=0", out)

    def test_nsp_corrompido(self):
        name, data = nca(3, 70000)
        bad = bytearray(data)
        bad[1234] ^= 0xFF
        out = self.run_on(partition([nca(4, 1000), (name, bytes(bad))]), "ruim.nsp")
        self.assertIn("ok=0", out)
        self.assertIn("checked=1", out)
        self.assertIn("corrompido", out)

    def test_nsp_cortado(self):
        data = partition([nca(5, 100000)])
        out = self.run_on(data[:-500], "cortado.nsp")
        self.assertIn("ok=0", out)
        self.assertIn("incompleto", out)

    def test_nsz_so_estrutura(self):
        out = self.run_on(partition([nca(6, 2000), ("0123456789abcdef0123456789abcdef.ncz", b"z" * 900)]), "a.nsz")
        self.assertIn("ok=1 cancelled=0 checked=1 structural=1", out)

    def test_xci(self):
        secure = partition([nca(7, 40000), nca(8, 3000)], hfs=True)
        root_header_size = len(partition([("secure", b"")], hfs=True))
        root = partition([("secure", secure)], hfs=True)
        head = bytearray(0x200)
        head[0x100:0x104] = b"HEAD"
        struct.pack_into("<QQ", head, 0x130, 0x200, root_header_size)
        out = self.run_on(bytes(head) + root, "c.xci")
        self.assertIn("ok=1 cancelled=0 checked=2", out)

    def test_cancelar_e_lixo(self):
        out = self.run_on(partition([nca(9, 400000), nca(10, 400000)]), "grande.nsp", "cancelar")
        self.assertIn("cancelled=1", out)
        out = self.run_on(b"nada disso" * 50, "lixo.nsp")
        self.assertIn("ok=0", out)
        self.assertIn("cabeçalho", out)


if __name__ == "__main__":
    unittest.main()
