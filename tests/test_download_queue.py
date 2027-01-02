"""Compila e roda os testes de host da fila de downloads da loja (SFM)."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class DownloadQueueHostTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-dlqueue-build-")
        cls.binary = Path(cls.build.name) / "dlqueue"
        files = ["tests/host/download_queue.cpp", "src/store/download_queue.cpp"]
        subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra",
                        "-DHOST_TEST", "-I" + str(ROOT / "include"),
                        *[str(ROOT / p) for p in files], "-o", str(cls.binary)],
                       check=True, capture_output=True, cwd=str(ROOT))

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def test_queue_states_and_persistence(self):
        result = subprocess.run([str(self.binary)], capture_output=True, text=True, timeout=60, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stderr + "\n" + result.stdout[-3000:])
        for marker in ["fila ok", "pause/resume ok", "estados ok", "pauseAll/resumeAll ok",
                       "remover ok", "persistência ok", "escape ok", "arquivo inválido ok",
                       "download queue host tests OK"]:
            self.assertIn(marker, result.stdout)


if __name__ == "__main__":
    unittest.main()