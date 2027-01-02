"""Compila e roda os testes de host da seleção de partes da desinstalação granular (SFM)."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class TitleManagePartsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-titleparts-build-")
        cls.binary = Path(cls.build.name) / "titleparts"
        subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra",
                        "-I" + str(ROOT / "include"),
                        str(ROOT / "tests/host/title_manage_parts.cpp"), "-o", str(cls.binary)],
                       check=True, capture_output=True, cwd=str(ROOT))

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def test_parts_for_scope(self):
        result = subprocess.run([str(self.binary)], capture_output=True, text=True, timeout=30, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stderr + "\n" + result.stdout[-2000:])
        self.assertIn("title manage parts ok", result.stdout)


if __name__ == "__main__":
    unittest.main()