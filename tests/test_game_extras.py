"""Fila com ordem jogo → atualização → DLC, identificação por nome/ticket e "Liberar espaço" (0.15.0)."""
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class GameExtrasTests(unittest.TestCase):
    def test_title_info_and_cleanup(self):
        compiler = shutil.which("g++")
        self.assertIsNotNone(compiler)
        with tempfile.TemporaryDirectory(prefix="sfm_extras_") as directory:
            binary = Path(directory) / "extras"
            subprocess.run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror", "-I", str(ROOT / "include"),
                            str(ROOT / "tests/host/game_extras_main.cpp"), str(ROOT / "src/install/title_info.cpp"),
                            str(ROOT / "src/storage/space_cleanup.cpp"), "-o", str(binary)],
                           check=True, capture_output=True, text=True)
            work = Path(directory) / "work"
            work.mkdir()
            result = subprocess.run([str(binary), str(work)], capture_output=True, text=True, timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
