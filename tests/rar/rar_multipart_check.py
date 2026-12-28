"""RAR em várias partes com a UnRAR oficial (rodado à parte no CI, que baixa a UnRAR)."""
from pathlib import Path
import os
import shutil
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]


class RarMultipartTests(unittest.TestCase):
    def test_multipart(self):
        unrar = os.environ.get("SFM_UNRAR_HOST_DIR")
        self.assertTrue(unrar and (Path(unrar) / "libunrar.a").exists(), "defina SFM_UNRAR_HOST_DIR (make lib)")
        with tempfile.TemporaryDirectory(prefix="sfm_rar_") as directory:
            work = Path(directory)
            binary = work / "multipart"
            subprocess.run(["g++", "-std=c++17", "-D_UNIX", "-DRARDLL", "-I", str(ROOT / "include/archives"),
                            "-I", str(ROOT / "include"), "-I", unrar, str(ROOT / "tests/rar/multipart_main.cpp"),
                            str(ROOT / "src/archives/rar_preflight.cpp"), str(ROOT / "src/archives/rar_extract.cpp"),
                            str(Path(unrar) / "libunrar.a"), "-lpthread", "-o", str(binary)],
                           check=True, capture_output=True, text=True)
            parts = work / "partes"
            shutil.copytree(ROOT / "tests/rar/fixtures", parts)
            (parts / "falta").mkdir()
            for part in parts.glob("m5.part0*.rar"):
                if part.name != "m5.part05.rar":
                    shutil.copy(part, parts / "falta" / part.name)
            out = work / "saida"
            out.mkdir()
            result = subprocess.run([str(binary), str(parts), str(out)], capture_output=True, text=True, timeout=300)
            self.assertEqual(result.returncode, 0, result.stdout + result.stderr)
            self.assertIn("ok", result.stdout)


if __name__ == "__main__":
    unittest.main()
