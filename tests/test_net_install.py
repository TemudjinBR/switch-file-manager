"""Instalação pela rede local (0.13.0): protocolo do Tinfoil na porta 2000, simulado no host."""
from pathlib import Path
import shutil
import socket
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


def port_free(port):
    with socket.socket() as probe:
        probe.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        try:
            probe.bind(("127.0.0.1", port))
            return True
        except OSError:
            return False


class NetInstallTests(unittest.TestCase):
    def test_receives_list_and_acknowledges(self):
        compiler = shutil.which("g++")
        self.assertIsNotNone(compiler)
        if not port_free(2000):
            self.fail("A porta 2000 está ocupada nesta máquina; o teste precisa dela livre.")
        with tempfile.TemporaryDirectory(prefix="sfm_net_") as directory:
            binary = Path(directory) / "net"
            subprocess.run([compiler, "-std=c++17", "-Wall", "-Wextra", "-Werror", "-pthread",
                            "-I", str(ROOT / "include"),
                            str(ROOT / "tests/host/net_install_main.cpp"), str(ROOT / "src/install/net_install.cpp"),
                            "-o", str(binary)], check=True, capture_output=True, text=True)
            result = subprocess.run([str(binary)], capture_output=True, text=True, timeout=60)
            self.assertEqual(result.returncode, 0, result.stderr)
            self.assertIn("ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
