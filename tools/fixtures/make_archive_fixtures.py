#!/usr/bin/env python3
"""Gera os arquivos 7z e ZIP de teste (tests/fixtures/archives).

Precisa de py7zr e pyzipper (fora do projeto: python3 -m venv /tmp/v &&
/tmp/v/bin/pip install py7zr pyzipper) e do Info-ZIP (`zip`). Os arquivos
gerados ficam no repositório; rodar de novo só quando o conteúdo mudar.
"""
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

import os

import py7zr
import pyzipper

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tests'))
from archive_fixture_data import EMPTY_DIRS, PASSWORD, SMALL, tree  # noqa: E402

OUT = ROOT / 'tests/fixtures/archives'


def source_dir(base):
    src = Path(base) / 'src'
    for rel, data in tree().items():
        p = src / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(data)
    for d in EMPTY_DIRS:
        (src / d).mkdir(parents=True, exist_ok=True)
    return src


def seven(name, filters, password=None, header_encryption=False, files=None):
    with tempfile.TemporaryDirectory() as tmp:
        src = source_dir(tmp)
        target = OUT / name
        target.unlink(missing_ok=True)
        with py7zr.SevenZipFile(target, 'w', filters=filters, password=password,
                                header_encryption=header_encryption) as z:
            for item in sorted(src.rglob('*')):
                rel = item.relative_to(src).as_posix()
                if files is not None and rel not in files:
                    continue
                z.write(item, rel)


def official(name, *switches):
    """Arquivo feito pelo 7-Zip oficial (7za/7z; caminho em SEVENZIP)."""
    exe = os.environ.get('SEVENZIP', '7za')
    with tempfile.TemporaryDirectory() as tmp:
        src = source_dir(tmp)
        for old in OUT.glob(name + '*'):
            old.unlink()
        subprocess.run([exe, 'a', '-bd', '-y', *switches, str(OUT / name), '.'], cwd=src, check=True,
                       stdout=subprocess.DEVNULL)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    seven('lzma2.7z', [{'id': py7zr.FILTER_LZMA2, 'preset': 6}])
    seven('lzma1.7z', [{'id': py7zr.FILTER_LZMA, 'preset': 6}])
    seven('copy.7z', [{'id': py7zr.FILTER_COPY}], files=set(SMALL) | {'pasta', 'ação ç'})
    seven('bcj-lzma2.7z', [{'id': py7zr.FILTER_X86}, {'id': py7zr.FILTER_LZMA2, 'preset': 6}])
    seven('arm-lzma2.7z', [{'id': py7zr.FILTER_ARM}, {'id': py7zr.FILTER_LZMA2, 'preset': 6}])
    seven('delta-lzma2.7z', [{'id': py7zr.FILTER_DELTA, 'dist': 4}, {'id': py7zr.FILTER_LZMA2, 'preset': 6}])
    seven('senha.7z', [{'id': py7zr.FILTER_LZMA2, 'preset': 6}, {'id': py7zr.FILTER_CRYPTO_AES256_SHA256}],
          password=PASSWORD)
    seven('senha-cabecalho.7z', [{'id': py7zr.FILTER_LZMA2, 'preset': 6}, {'id': py7zr.FILTER_CRYPTO_AES256_SHA256}],
          password=PASSWORD, header_encryption=True)
    seven('ppmd.7z', [{'id': py7zr.FILTER_PPMD}], files={'leia-me.txt'})
    seven('bzip2.7z', [{'id': py7zr.FILTER_BZIP2}], files={'leia-me.txt'})
    # 7-Zip oficial: PPMd, BZip2 (multitarefa, vários fluxos) e 7z dividido em partes.
    official('ppmd-7zip.7z', '-m0=PPMd:mem=16m:o=6')
    official('bzip2-7zip.7z', '-m0=BZip2', '-mmt=2')
    official('partes.7z', '-m0=LZMA2', '-mx=1', '-v40k')
    official('deflate.7z', '-m0=Deflate')  # método que o app ainda não lê
    # Danificado: um byte trocado no meio dos dados compactados.
    data = bytearray((OUT / 'lzma2.7z').read_bytes())
    data[len(data) // 3] ^= 0x55
    (OUT / 'danificado.7z').write_bytes(bytes(data))

    with tempfile.TemporaryDirectory() as tmp:
        src = source_dir(tmp)
        files = sorted(p.relative_to(src).as_posix() for p in src.rglob('*') if p.is_file())
        for name, method, bits in (('aes256.zip', pyzipper.ZIP_DEFLATED, 256), ('aes128-stored.zip', pyzipper.ZIP_STORED, 128)):
            target = OUT / name
            target.unlink(missing_ok=True)
            with pyzipper.AESZipFile(target, 'w', compression=method, encryption=pyzipper.WZ_AES) as z:
                z.setpassword(PASSWORD.encode())
                z.setencryption(pyzipper.WZ_AES, nbits=bits)
                for rel in files:
                    if method == pyzipper.ZIP_STORED and rel not in SMALL:
                        continue
                    z.write(src / rel, rel)
        target = OUT / 'zipcrypto.zip'
        target.unlink(missing_ok=True)
        subprocess.run(['zip', '-q', '-r', '-P', PASSWORD, str(target), '.'], cwd=src, check=True)
    print('ok')


if __name__ == '__main__':
    main()
