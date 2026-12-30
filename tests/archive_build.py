"""Compila o LZMA SDK (third_party/lzma) para os testes no computador.

Usado pelos testes que montam o zipx (ZIP com senha usa AES/SHA-1 do SDK) ou o
leitor de 7z. O gancho SFM_7Z_FOLDER_HOOK fica sempre ligado, então o
src/archives/sevenz.cpp entra em todo binário que leva o SDK.
"""
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LZMA = ROOT / 'third_party/lzma'
BZIP2 = ROOT / 'third_party/bzip2'
SOURCES = ['src/archives/sevenz.cpp']
INCLUDES = ['-I' + str(LZMA), '-I' + str(BZIP2), '-I' + str(ROOT / 'include/archives')]


def lzma_objects(build_dir):
    build_dir = Path(build_dir)
    objects = []
    for c in sorted(LZMA.glob('*.c')):
        obj = build_dir / ('lzma_' + c.stem + '.o')
        subprocess.run(['gcc', '-O2', '-DSFM_7Z_FOLDER_HOOK', '-c', str(c), '-o', str(obj)],
                       check=True, capture_output=True)
        objects.append(str(obj))
    for c in sorted(BZIP2.glob('*.c')):
        obj = build_dir / ('bzip2_' + c.stem + '.o')
        subprocess.run(['gcc', '-O2', '-DBZ_NO_STDIO', '-c', str(c), '-o', str(obj)],
                       check=True, capture_output=True)
        objects.append(str(obj))
    return objects
