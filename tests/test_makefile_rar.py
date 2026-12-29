"""O RAR nativo precisa chegar ao código C++ (0.17.0).

CXXFLAGS é copiado de CFLAGS com := antes do bloco do UnRAR; sem repetir a
flag em CXXFLAGS, main.cpp compilava sem SFM_WITH_RAR e o .nro saía sem RAR.
"""
import subprocess
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


class MakefileRarTests(unittest.TestCase):
    def test_cxxflags_recebe_sfm_with_rar(self):
        out = subprocess.run(
            ["make", "-n", "-p", "-f", "Makefile", "SFM_UNRAR_DIR=/tmp/x", "DEVKITPRO=/nao-existe", "--no-print-directory",
             "-q", "nada"],
            cwd=ROOT, capture_output=True, text=True).stdout
        cxx = [l for l in out.splitlines() if l.startswith("CXXFLAGS :=") or l.startswith("CXXFLAGS =")]
        if not cxx:  # make sem devkitPro pode parar antes; confere o texto
            text = (ROOT / "Makefile").read_text()
            block = text.split("ifneq ($(strip $(SFM_UNRAR_DIR)),)", 1)[1].split("endif", 1)[0]
            self.assertIn("CXXFLAGS += -DSFM_WITH_RAR", block)
            return
        self.assertTrue(any("-DSFM_WITH_RAR" in l for l in cxx), cxx)


if __name__ == "__main__":
    unittest.main()
