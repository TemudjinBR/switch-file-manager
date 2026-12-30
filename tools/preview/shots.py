#!/usr/bin/env python3
"""Gera prints das telas no computador (sem console) usando o main.cpp real.

Uso: python3 tools/preview/shots.py PASTA_DE_SAIDA
Compila o mesmo binário de host dos testes de interface e roda o modo
"shots" com arquivos de exemplo. Converte PPM em PNG quando o Pillow existe.
"""
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tests"))
sys.path.insert(0, str(ROOT / "scripts"))
import test_frontend  # noqa: E402


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else "shots").resolve()
    out.mkdir(parents=True, exist_ok=True)
    test_frontend.FrontendTests.setUpClass()
    binary = test_frontend.FrontendTests.binary
    try:
        with tempfile.TemporaryDirectory(prefix="sfm-shots-") as data:
            folder = Path(data) / "sdmc:/fixtures"
            (folder / "folder space").mkdir(parents=True)
            (folder / "Jogos").mkdir()
            for name, size in [("Zelda Tears of the Kingdom.nsp", 9000), ("Mario Kart 8.xci", 7000),
                               ("Pacote de temas.zip", 1200), ("Homebrew Menu.nro", 400),
                               ("Captura 2026.jpg", 300), ("Trailer.mp4", 2500), ("Leia-me.txt", 20),
                               ("Trilha.mp3", 800), ("backup.bin", 50)]:
                (folder / name).write_bytes(b"a" * size)
            for name in ["Super Mario Odyssey.nsz", "Metroid Dread.xcz", "Atualizacao v1.2.nsp"]:
                (folder / "folder space" / name).write_bytes(b"b" * 3000)
            subprocess.run([str(binary), "shots", str(out)], cwd=data, check=True, timeout=60)
    finally:
        test_frontend.FrontendTests.tearDownClass()
    try:
        from PIL import Image
        for ppm in sorted(out.glob("*.ppm")):
            Image.open(ppm).save(ppm.with_suffix(".png"))
            ppm.unlink()
    except ImportError:
        pass
    print("\n".join(str(p) for p in sorted(out.iterdir())))


if __name__ == "__main__":
    main()
