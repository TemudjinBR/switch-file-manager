"""Compila e roda os testes de host do ecossistema de loja/conteúdo do SFM."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class StoreHostTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-store-build-")
        cls.binary = Path(cls.build.name) / "store"
        files = ["tests/host/store.cpp", "src/store/catalog.cpp", "src/store/catalog_net.cpp",
                     "src/store/images.cpp", "src/store/library.cpp",
                     "src/store/cover_queue.cpp", "src/network/socket_runtime.cpp",
                     "src/diagnostics/logger.cpp"]
        subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-pthread",
                        "-DHOST_TEST", "-I" + str(ROOT / "include"), "-I" + str(ROOT / "tests/stubs"),
                        "-I" + str(ROOT / "third_party/stb"),
                        *[str(ROOT / p) for p in files], "-o", str(cls.binary)],
                       check=True, capture_output=True, cwd=str(ROOT))

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def test_catalog_parsing_and_state(self):
        result = subprocess.run([str(self.binary)], capture_output=True, text=True, timeout=90, cwd=str(ROOT))
        self.assertEqual(result.returncode, 0, result.stderr + "\n" + result.stdout[-3000:])
        for marker in ["parse catálogo ok", "parse tamanho ok", "parse manifest ok",
                       "consulta ok", "consulta estendida ok", "índice ok",
                       "categorias ok", "chaves de capa ok", "formato/acentos ok",
                       "coleções ok", "favoritos ok", "registro ok",
                       "espelhos ok", "imagens ok", "biblioteca ok",
                       "carregador ok", "fila de capas ok", "loja rede ok", "store host tests OK"]:
            self.assertIn(marker, result.stdout)


if __name__ == "__main__":
    unittest.main()