#!/usr/bin/env python3
"""Pré-voo local da distribuição; não faz rede, upload, Release nem instalação."""
from __future__ import annotations

import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import subprocess
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts"))
from package import HELPER_SD_PATH, NRO_NAME, SD_PATH  # noqa: E402
from prepare import build_identity  # noqa: E402
from release_policy import asset_names  # noqa: E402
from validate_nro import validate  # noqa: E402
from version import read_version  # noqa: E402

EXPECTED_ZIP = frozenset({
    SD_PATH, HELPER_SD_PATH, "LEIA-ME.txt", "LICENSE", "THIRD_PARTY_LICENSES.md",
    "manifest.json", "SHA256SUMS"
})


def require(value: bool, message: str) -> None:
    if not value:
        raise ValueError(message)


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def check_digest_line(raw: str, filename: str, digest: str) -> None:
    require(raw == f"{digest}  {filename}\n", f"SHA-256 inválido: {filename}")


def check_zip_names(names: list[str]) -> None:
    require(len(names) == len(set(names)), "ZIP contém caminhos duplicados")
    require(set(names) == EXPECTED_ZIP, "ZIP contém arquivos ausentes ou inesperados")
    require(all(
        not name.startswith("/") and "\\" not in name and
        all(part not in ("", ".", "..") for part in name.split("/"))
        for name in names
    ), "ZIP contém caminho inseguro")


def embedded_icon(data: bytes) -> bytes:
    import struct
    executable_size = struct.unpack_from("<I", data, 0x18)[0]
    offset, size = struct.unpack_from("<QQ", data, executable_size + 8)
    return data[executable_size + offset:executable_size + offset + size]


def verify(dist: Path, channel: str = "experimental") -> str:
    # Estável só quando pedido explicitamente (--channel stable, CI manual
    # com o canal escolhido); o padrão continua experimental.
    require(channel in ("experimental", "stable"), "Canal inválido: use experimental ou stable")
    console = "pendente" if channel == "experimental" else "consultar_aprovacao_da_release"
    dist = dist.resolve()
    require(dist.is_dir(), "Diretório dist não existe")
    # A versão vigente vem de VERSION (formato validado em read_version) e
    # todos os ativos/manifesto/update.json abaixo são conferidos contra ela;
    # não fixar número aqui, senão cada bump quebra o pré-voo.
    version = read_version()
    build = build_identity()
    names = set(asset_names(version))
    present = {p.name for p in dist.iterdir()}
    require(present == names and all(p.is_file() for p in dist.iterdir()),
            f"Conjunto de distribuição inesperado: {sorted(present ^ names)}")

    data = {}
    digests = {}
    for name in (NRO_NAME, "SfmUpdateHelper.nro", f"SwitchFileManager-v{version}.zip"):
        payload = (dist / name).read_bytes()
        data[name] = payload
        digests[name] = sha256(payload)
        check_digest_line((dist / (name + ".sha256")).read_text(encoding="utf-8"),
                          name, digests[name])
    app_meta = validate(dist / NRO_NAME, version, build)
    helper_meta = validate(dist / "SfmUpdateHelper.nro", version, build,
                           "Atualizador do Switch File Manager")
    official_icon = (ROOT / "assets" / "icon.jpg").read_bytes()
    require(embedded_icon(data[NRO_NAME]) == official_icon,
            "Ícone principal diferente do oficial")
    require(embedded_icon(data["SfmUpdateHelper.nro"]) == official_icon,
            "Ícone auxiliar diferente do oficial")

    zipname = f"SwitchFileManager-v{version}.zip"
    with zipfile.ZipFile(dist / zipname) as archive:
        entries = archive.namelist()
        check_zip_names(entries)
        require(archive.testzip() is None, "CRC do ZIP inválido")
        require(archive.read(SD_PATH) == data[NRO_NAME],
                "Executável principal no ZIP difere dos bytes externos")
        require(archive.read(HELPER_SD_PATH) == data["SfmUpdateHelper.nro"],
                "Auxiliar no ZIP difere dos bytes externos")
        manifest = json.loads(archive.read("manifest.json"))
        require(manifest.get("versao") == version and
                manifest.get("build") == build and
                manifest.get("canal") == channel and
                manifest.get("validacao_console") == console and
                manifest.get("caminho_instalacao") == SD_PATH and
                manifest.get("nro_sha256") == digests[NRO_NAME] and
                manifest.get("helper_sha256") == digests["SfmUpdateHelper.nro"],
                "Manifesto do ZIP incompatível com binários/versão/canal")
        sums = (
            f"{digests[NRO_NAME]}  {SD_PATH}\n"
            f"{digests['SfmUpdateHelper.nro']}  {HELPER_SD_PATH}\n"
        )
        require(archive.read("SHA256SUMS") == sums.encode(),
                "SHA256SUMS no ZIP não confere")
        readme = archive.read("LEIA-ME.txt").decode("utf-8")
        require(f"v{version}" in readme and SD_PATH in readme and build in readme,
                "Instruções de instalação não correspondem ao pacote")

    update = json.loads((dist / "update.json").read_text(encoding="utf-8"))
    commit = subprocess.check_output(
        ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True
    ).strip()
    require(bool(re.fullmatch(r"[0-9a-f]{40}", commit)), "Commit inválido")
    require(update.get("schema") == 1 and
            update.get("channel") == channel and
            update.get("version") == version and
            update.get("tag") == f"v{version}" and
            update.get("build") == build and
            update.get("commit") == commit, "Metadados de atualização incompatíveis")
    base_url = (
        "https://github.com/TemudjinBR/switch-file-manager/"
        f"releases/download/v{version}/"
    )
    for label, filename in (("app", NRO_NAME), ("helper", "SfmUpdateHelper.nro")):
        item = update.get(label)
        require(isinstance(item, dict) and
                item.get("sha256") == digests[filename] and
                item.get("size") == len(data[filename]) and
                item.get("url") == base_url + filename,
                f"Entrada de atualização inválida: {label}")

    report = (
        f"SWITCH FILE MANAGER — PRÉ-VOO {version} {channel.upper()}\n"
        "Resultado: APROVADO (SOMENTE EMPACOTAMENTO LOCAL, SEM PUBLICAÇÃO)\n"
        f"Commit validado: {commit}\n"
        f"Identidade binária: {build}\n"
        f"Versão: {version}; canal: {channel}; homologação física: PENDENTE\n"
        f"Principal: {app_meta['bytes']} bytes; SHA-256 {digests[NRO_NAME]}\n"
        f"Auxiliar: {helper_meta['bytes']} bytes; SHA-256 {digests['SfmUpdateHelper.nro']}\n"
        f"ZIP: {len(data[zipname])} bytes; SHA-256 {digests[zipname]}\n"
        "Conferido: cabeçalho NRO, segmentos, ASET, NACP, versão, build,\n"
        "ícone oficial em ambos, conteúdo ZIP, CRC, manifesto, SHA256SUMS,\n"
        "instruções, update.json e ausência de arquivos extras em dist.\n"
        "ATENÇÃO: URLs em update.json são apenas referências futuras;\n"
        "não foram consultadas nem publicadas. Nenhum artefato foi enviado.\n"
        "Teste físico 6: aguardando nova homologação. FTP/19: aprovado pelo dono no build base.\n"
        "Este relatório NÃO autoriza tag, Release, atualização, merge ou instalação.\n"
    )
    return report


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dist", type=Path, default=ROOT / "dist")
    parser.add_argument("--report", type=Path, default=None)
    parser.add_argument("--channel", choices=("experimental", "stable"), default="experimental")
    args = parser.parse_args()
    if args.report is None:
        args.report = ROOT / f"build/qa/PREFLIGHT_RELEASE_{read_version()}.txt"
    result = verify(args.dist, args.channel)
    args.report.parent.mkdir(parents=True, exist_ok=True)
    args.report.write_text(result, encoding="utf-8")
    print(result, end="")


if __name__ == "__main__":
    main()
