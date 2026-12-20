#!/usr/bin/env python3
"""Prepara/verifica kit LOCAL. Sem rede, upload, instalação ou autorização implícita."""
from pathlib import Path
import argparse
import hashlib
import io
import json
import re
import subprocess
import tempfile
import zipfile
from release_preflight import ROOT, SD_PATH, HELPER_SD_PATH, verify, embedded_icon
from validate_nro import validate
from version import read_version

MAX_MEMBER = 64 * 1024 * 1024
MAX_TOTAL = 128 * 1024 * 1024
RECEIPT = 'RECIBO_PRIVADO.json'
GUIDE = 'INSTALACAO_PRIVADA.txt'
CHECKLIST = 'CHECKLIST_HOMOLOGACAO_MACRO_59.txt'
BASE = {SD_PATH, HELPER_SD_PATH, 'LEIA-ME.txt', 'LICENSE', 'THIRD_PARTY_LICENSES.md', 'manifest.json'}
MEMBERS = BASE | {RECEIPT, GUIDE, CHECKLIST, 'SHA256SUMS'}


def require(value, message):
    if not value:
        raise ValueError(message)


def digest(data):
    return hashlib.sha256(data).hexdigest()


def sums(files):
    return ''.join(f'{digest(files[name])}  {name}\n' for name in sorted(files)).encode()


def read_zip(data, expected):
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        names = archive.namelist()
        require(len(names) == len(set(names)) and set(names) == expected,
                'Membros inesperados, ausentes ou duplicados no kit')
        require(all(0 <= item.file_size <= MAX_MEMBER and not item.flag_bits & 1
                    and item.compress_type in (zipfile.ZIP_STORED, zipfile.ZIP_DEFLATED)
                    and (item.external_attr >> 16) & 0o170000 != 0o120000
                    for item in archive.infolist()), 'Membro excessivo, criptografado ou link')
        require(sum(item.file_size for item in archive.infolist()) <= MAX_TOTAL, 'Kit excessivo')
        return {name: archive.read(name) for name in names}


def verify_kit(path, expected_commit, expected_sha256):
    require(bool(re.fullmatch('[0-9a-f]{40}', expected_commit)) and expected_commit != '0' * 40, 'Commit esperado inválido')
    require(bool(re.fullmatch('[0-9a-f]{64}', expected_sha256)), 'Hash esperado inválido')
    with Path(path).open('rb') as stream:
        data = stream.read(MAX_TOTAL + 1)
    require(len(data) <= MAX_TOTAL and digest(data) == expected_sha256,
            'SHA-256 do kit diverge da fonte confiável')
    files = read_zip(data, MEMBERS)
    require(files['SHA256SUMS'] == sums({k: v for k, v in files.items() if k != 'SHA256SUMS'}),
            'Manifesto SHA256SUMS do kit inválido')
    receipt = json.loads(files[RECEIPT])
    require(receipt.get('format') == 'sfm-private-homologation-1'
            and receipt.get('commit') == expected_commit
            and receipt.get('version') == read_version()
            and isinstance(receipt.get('build'), str)
            and bool(re.fullmatch(r'v[0-9]+\.[0-9]+\.[0-9]+-[0-9a-f]{12}', receipt.get('build', '')))
            and receipt.get('channel') == 'experimental'
            and receipt.get('physical_validation') == 'pending'
            and receipt.get('public_publication') is False, 'Recibo incompatível')
    manifest = json.loads(files['manifest.json'])
    require(manifest.get('versao') == receipt.get('version')
            and manifest.get('build') == receipt.get('build')
            and manifest.get('canal') == 'experimental'
            and manifest.get('validacao_console') == 'pendente'
            and manifest.get('caminho_instalacao') == SD_PATH, 'Manifesto interno incompatível')
    with tempfile.TemporaryDirectory(prefix='sfm-private-verify-') as temp:
        for name, title, field, manifest_field in [
            (SD_PATH, 'Switch File Manager', 'app', 'nro_sha256'),
            (HELPER_SD_PATH, 'Atualizador do Switch File Manager', 'helper', 'helper_sha256')
        ]:
            binary = files[name]
            info = receipt.get(field, {})
            require(info.get('sha256') == digest(binary) == manifest.get(manifest_field)
                    and info.get('size') == len(binary), 'Binário diverge do recibo')
            file = Path(temp) / Path(name).name
            file.write_bytes(binary)
            validate(file, receipt['version'], receipt['build'], title)
            require(embedded_icon(binary) == (ROOT / 'assets/icon.jpg').read_bytes(),
                    'Ícone oficial incompatível')
    return receipt


def prepare(dist, output):
    dist = Path(dist).resolve()
    require(not any(p.is_symlink() for p in dist.iterdir()), 'Links não permitidos em dist')
    preflight = verify(dist)  # Contrato original: dois NROs, ZIP, update.json e hashes exatos.
    commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
    require(bool(re.fullmatch('[0-9a-f]{40}', commit)), 'Commit de origem inválido')
    version = read_version()
    source = dist / f'SwitchFileManager-v{version}.zip'
    original = read_zip(source.read_bytes(), BASE | {'SHA256SUMS'})
    files = {name: original[name] for name in BASE}
    manifest = json.loads(files['manifest.json'])
    receipt = {'format': 'sfm-private-homologation-1', 'commit': commit, 'version': version,
               'build': manifest['build'], 'channel': 'experimental',
               'physical_validation': 'pending', 'public_publication': False,
               'source_zip_sha256': digest(source.read_bytes()),
               'app': {'size': len(files[SD_PATH]), 'sha256': digest(files[SD_PATH])},
               'helper': {'size': len(files[HELPER_SD_PATH]), 'sha256': digest(files[HELPER_SD_PATH])}}
    files[RECEIPT] = (json.dumps(receipt, ensure_ascii=False, indent=2) + '\n').encode()
    files[GUIDE] = (
        f'Switch File Manager — homologação PRIVADA v{version}\nBuild: {manifest["build"]}\n'
        f'Commit compilado: {commit}\n\n'
        'KIT SOMENTE PREPARADO LOCALMENTE; distribuição depende de autorização específica.\n'
        'Confirme o SHA-256 externo por uma fonte confiável (CI autenticado), antes de abrir.\n'
        'O arquivo SHA256SUMS junto ao kit não prova sozinho a autenticidade da origem.\n'
        'Nenhum resultado de teste físico está aprovado antecipadamente.\n'
        'Quando a entrega privada for autorizada: extraia o kit, feche completamente o SFM,\n'
        'faça backup dos dois NROs anteriores e copie SOMENTE a pasta switch para o SD.\n'
        'Use o gerenciador Android/meio autorizado; não substitua NRO ativo pelo FTP do SFM.\n'
        'Não apague config, downloads, logs, backups, favoritos, históricos, google.json ou token.txt.\n'
        'Não inicie o auxiliar diretamente nem altere canais/checagem automática para instalar.\n'
        'Confira o build e o caminho em execução no menu Sobre/diagnósticos.\n'
        'Mantenha o repositório e o pacote privados. Não é Release nem autorização de merge.\n'
    ).encode()
    files[CHECKLIST] = (ROOT / 'docs' / CHECKLIST).read_bytes()
    files['SHA256SUMS'] = sums(files)
    output = Path(output)
    output.parent.mkdir(parents=True, exist_ok=True)
    output.mkdir(mode=0o700)  # Recusa qualquer destino anterior; não sobrescreve pacote/arquivos pessoais.
    target = output / f'SFM-homologacao-{commit[:12]}.zip'
    with target.open('xb') as stream:
        with zipfile.ZipFile(stream, 'w', compression=zipfile.ZIP_DEFLATED) as archive:
            for name in sorted(files):
                entry = zipfile.ZipInfo(name, date_time=(1980, 1, 1, 0, 0, 0))
                entry.compress_type = zipfile.ZIP_DEFLATED
                entry.external_attr = 0o100644 << 16
                archive.writestr(entry, files[name])
    expected = digest(target.read_bytes())
    verify_kit(target, commit, expected)
    target.with_suffix('.zip.sha256').write_text(f'{expected}  {target.name}\n')
    (output / 'VALIDACAO_PRIVADA.txt').write_text(
        preflight + f'Kit privado LOCAL conferido: {target.name}\nSHA-256: {expected}\n'
        'Distribuição NÃO executada. Exige autorização específica.\n')
    print(f'KIT_PRIVADO_LOCAL {expected}  {target.name}')
    return target


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest='command', required=True)
    p = sub.add_parser('prepare')
    p.add_argument('--dist', type=Path, default=ROOT / 'dist')
    p.add_argument('--output', type=Path, required=True)
    v = sub.add_parser('verify')
    v.add_argument('kit', type=Path)
    v.add_argument('--expected-commit', required=True)
    v.add_argument('--expected-sha256', required=True)
    args = parser.parse_args()
    if args.command == 'prepare':
        prepare(args.dist, args.output)
    else:
        print(json.dumps(verify_kit(args.kit, args.expected_commit, args.expected_sha256), indent=2))


if __name__ == '__main__':
    main()
