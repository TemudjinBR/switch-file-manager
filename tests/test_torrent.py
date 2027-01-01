"""Compila e roda os testes de host do cliente BitTorrent do SFM."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class TorrentHostTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-torrent-build-")
        cls.binary = Path(cls.build.name) / "torrent"
        files = ["tests/host/torrent.cpp", "src/network/torrent.cpp",
                 "src/network/torrent_net.cpp", "src/storage/big_file.cpp",
                 "src/network/socket_runtime.cpp", "src/diagnostics/logger.cpp"]
        subprocess.run(["g++", "-std=c++17", "-O2", "-Wall", "-Wextra", "-pthread",
                        "-DHOST_TEST", "-I" + str(ROOT / "include"), "-I" + str(ROOT / "tests/stubs"),
                        *[str(ROOT / p) for p in files], "-o", str(cls.binary)],
                       check=True, capture_output=True)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def test_engine_and_sessions(self):
        result = subprocess.run([str(self.binary)], capture_output=True, text=True, timeout=180)
        self.assertEqual(result.returncode, 0, result.stderr + "\n" + result.stdout[-3000:])
        for marker in ["sha1 ok", "bencode ok", "parse torrent ok", "parse multi-file ok",
                       "parse magnet ok", "messages ok", "scheduler ok",
                       "metadata exchange ok", "announce trackers ok", "download single ok", "download magnet ok",
                       "download multi-file ok", "download corrupt-piece ok",
                       "download swarm ok", "peers hostis ok", "falhas com código ok",
                       "sessão tcp ok", "posse de rede ok",
                       "torrent host tests OK"]:
            self.assertIn(marker, result.stdout)


if __name__ == "__main__":
    unittest.main()