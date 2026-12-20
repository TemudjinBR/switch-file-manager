#!/usr/bin/env python3
"""Prepara apenas arquivos gerados. Repetições não alteram fontes ou timestamps."""
from pathlib import Path
import hashlib
import os
from version import ROOT, read_version


def build_identity(root=ROOT):
    root = Path(root)
    paths = [root / 'VERSION', root / 'Makefile', root / 'assets/icon.jpg']
    for directory, patterns in [('src', ('*.cpp', '*.c')), ('include', ('*.h',)),
                                ('third_party', ('*.h', '*.c')), ('scripts', ('*.py', '*.sh')), ('tools', ('*.cpp',)), ('patches', ('*.patch',))]:
        for pattern in patterns:
            paths.extend((root / directory).rglob(pattern))
    digest = hashlib.sha256(b'SFM_BUILD_SCHEMA_1')
    for path in sorted(set(paths)):
        if path.is_file():
            digest.update(path.relative_to(root).as_posix().encode() + b'\0')
            digest.update(hashlib.sha256(path.read_bytes()).digest())
    # Credencial embutida do modo simples: só o resumo entra na identidade,
    # nunca os valores (eles são públicos na prática, mas não vão para logs).
    for name in ("SFM_DRIVE_CLIENT_ID", "SFM_DRIVE_CLIENT_SECRET",
                 "SFM_DRIVE_PICKER_CLIENT_ID", "SFM_DRIVE_PICKER_CLIENT_SECRET"):
        digest.update(b"\0" + name.encode() + b"=" +
                      hashlib.sha256(os.environ.get(name, "").strip().encode()).digest())
    lib_dir = os.environ.get("SFM_UNRAR_DIR", "").strip()
    digest.update(b"\0rar=on" if lib_dir else b"\0rar=off")
    if lib_dir:
        lib = Path(lib_dir) / "libunrar.a"
        digest.update(hashlib.sha256(lib.read_bytes()).digest())
    return 'v' + read_version(root) + '-' + digest.hexdigest()[:12]


def prepare(root=ROOT):
    version = read_version(root)
    generated = root / 'build' / 'generated'
    generated.mkdir(parents=True, exist_ok=True)
    target = generated / 'version.h'
    content = f'#pragma once\n#define SFM_VERSION "{version}"\n#define SFM_BUILD_ID "{build_identity(root)}"\n'
    if not target.exists() or target.read_text(encoding='utf-8') != content:
        temporary = target.with_suffix('.tmp')
        temporary.write_text(content, encoding='utf-8')
        temporary.replace(target)
    # Credencial OAuth embutida do modo simples (cliente "TVs and Limited
    # Input devices" do projeto). Vazia por padrão: a build compila e o
    # modo simples apenas fica indisponível. Nunca versionar valores reais.
    import json
    client_id = os.environ.get("SFM_DRIVE_CLIENT_ID", "").strip()
    picker_id = os.environ.get("SFM_DRIVE_PICKER_CLIENT_ID", "").strip()
    picker_secret = os.environ.get("SFM_DRIVE_PICKER_CLIENT_SECRET", "").strip()
    client_secret = os.environ.get("SFM_DRIVE_CLIENT_SECRET", "").strip()
    embedded = generated / 'drive_embedded.h'
    embedded_content = (
        '#pragma once\n'
        '// Gerado por scripts/prepare.py a partir de SFM_DRIVE_CLIENT_ID/'
        'SFM_DRIVE_CLIENT_SECRET.\n'
        f'#define SFM_DRIVE_EMBEDDED_ID {json.dumps(client_id)}\n'
        f'#define SFM_DRIVE_EMBEDDED_SECRET {json.dumps(client_secret)}\n'
        '// Cliente Desktop do mesmo projeto, só para o Google Picker.\n'
        f'#define SFM_DRIVE_PICKER_ID {json.dumps(picker_id)}\n'
        f'#define SFM_DRIVE_PICKER_SECRET {json.dumps(picker_secret)}\n')
    if not embedded.exists() or embedded.read_text(encoding='utf-8') != embedded_content:
        temporary = embedded.with_suffix('.tmp')
        temporary.write_text(embedded_content, encoding='utf-8')
        temporary.replace(embedded)
    return target


if __name__ == '__main__':
    print('Preparação concluída:', prepare())
