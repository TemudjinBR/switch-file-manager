"""Cabeçalhos NSP/XCI malformados são recusados antes de reservar memória (0.17.0)."""
import subprocess
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class HeaderCheckTests(unittest.TestCase):
    def test_validador_recusa_cabecalhos_malformados(self):
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "header_check"
            subprocess.run(["g++", "-std=c++17", "-Wall", "-Werror", "-fsanitize=address,undefined",
                            "-I", str(ROOT / "include/install_compat"),
                            str(ROOT / "tests/host/header_check_main.cpp"), "-o", str(binary)], check=True)
            out = subprocess.run([str(binary)], check=True, capture_output=True, text=True).stdout
            self.assertEqual(out.strip(), "ok")

    def test_nsp_e_xci_usam_o_validador(self):
        nsp = (ROOT / "third_party/tinwoo/source/install/nsp.cpp").read_text()
        xci = (ROOT / "third_party/tinwoo/source/install/xci.cpp").read_text()
        cnmt = (ROOT / "third_party/tinwoo/source/nx/content_meta.cpp").read_text()
        self.assertIn("check::remainingSize", nsp)
        self.assertIn("check::names", nsp)
        self.assertEqual(xci.count("check::remainingSize"), 2)
        self.assertEqual(xci.count("check::names"), 2)
        self.assertIn("CNMT inválido", cnmt)


if __name__ == "__main__":
    unittest.main()
