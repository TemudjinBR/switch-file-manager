#!/usr/bin/env python3
"""Prévia SOMENTE LEITURA de uma futura distribuição pública só de binários.

Não possui operações de rede, escrita, alteração de repositórios ou publicação.
A prévia não demonstra que os NROs atuais sabem consultar o novo destino.
"""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import re
import stat
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "scripts"))
from package import HELPER_SD_PATH, NRO_NAME, SD_PATH  # noqa: E402
from release_policy import asset_names  # noqa: E402

SOURCE_REPOSITORY = "TemudjinBR/switch-file-manager"
HELPER_NAME = "SfmUpdateHelper.nro"
EXPECTED_ZIP = {SD_PATH, HELPER_SD_PATH, "LEIA-ME.txt", "LICENSE", "THIRD_PARTY_LICENSES.md", "manifest.json", "SHA256SUMS"}
VERSION_RE = re.compile(r"(?:0|[1-9][0-9]*)\.(?:0|[1-9][0-9]*)\.(?:0|[1-9][0-9]*)")
HASH_RE = re.compile(r"[0-9a-f]{64}")
COMMIT_RE = re.compile(r"[0-9a-f]{40}")
OWNER_RE = re.compile(r"[A-Za-z0-9](?:[A-Za-z0-9-]{0,37}[A-Za-z0-9])?")
NAME_RE = re.compile(r"[A-Za-z0-9_.-]{1,100}")
MAX_NRO = 64 * 1024 * 1024
MAX_ZIP_ENTRY = 64 * 1024 * 1024


def require(condition: bool, reason: str) -> None:
    if not condition:
        raise ValueError(reason)


def destination_repo(value: str) -> str:
    require(isinstance(value, str) and value == value.strip(), "Destino inválido")
    parts = value.split("/")
    require(
        len(parts) == 2 and OWNER_RE.fullmatch(parts[0]) is not None
        and NAME_RE.fullmatch(parts[1]) is not None
        and parts[1] not in (".", "..")
        and value.casefold() != SOURCE_REPOSITORY.casefold(),
        "Destino deve ser um repositório GitHub distinto e válido",
    )
    return value


def sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as handle:
        for block in iter(lambda: handle.read(65536), b""):
            digest.update(block)
    return digest.hexdigest()


def load_json(payload: bytes, description: str) -> dict:
    try:
        item = json.loads(payload)
    except (ValueError, UnicodeDecodeError) as exc:
        raise ValueError("JSON inválido: " + description) from exc
    require(isinstance(item, dict), "Objeto JSON obrigatório: " + description)
    return item


def inspect(dist: Path, destination: str, expected_version: str, channel: str = "experimental") -> dict:
    """Confere pacote, propõe URLs públicas e retorna bloqueios, sem alterar nada."""
    destination = destination_repo(destination)
    require(channel in ("stable", "experimental"), "Canal inválido")
    require(VERSION_RE.fullmatch(expected_version) is not None, "Versão esperada inválida")
    require(dist.is_dir() and not dist.is_symlink(), "Pasta dist inválida ou simbólica")
    version = expected_version
    names = set(asset_names(version))
    files = list(dist.iterdir())
    require(
        {p.name for p in files} == names
        and all(p.is_file() and not p.is_symlink() for p in files),
        "A distribuição contém arquivo inesperado, ausente ou link simbólico",
    )
    tag = "v" + version
    archive_name = f"SwitchFileManager-v{version}.zip"
    binary_names = (NRO_NAME, HELPER_NAME)
    digests = {}
    sizes = {}
    for name in (*binary_names, archive_name):
        path = dist / name
        size = path.stat().st_size
        require(size > 0 and size <= (MAX_NRO if name in binary_names else MAX_NRO * 3),
                "Tamanho de arquivo fora do limite: " + name)
        if name in binary_names:
            require(size >= 0x4000, "NRO pequeno demais: " + name)
        sizes[name] = size
        digests[name] = sha256(path)
        checksum = (dist / (name + ".sha256")).read_text(encoding="utf-8")
        require(checksum == f"{digests[name]}  {name}\n", "SHA-256 divergente: " + name)

    manifest = load_json((dist / "update.json").read_bytes(), "update.json")
    require(
        manifest.get("schema") == 1 and manifest.get("min_updater") == 2
        and manifest.get("version") == version and manifest.get("tag") == tag
        and manifest.get("channel") == channel,
        "Versão/canal/protocolo do manifesto divergem",
    )
    commit = manifest.get("commit")
    build = manifest.get("build")
    require(
        isinstance(commit, str) and COMMIT_RE.fullmatch(commit) is not None
        and commit != "0" * 40
        and isinstance(build, str)
        and re.fullmatch(re.escape(tag) + r"-[0-9a-f]{12}", build) is not None,
        "Identidade da compilação inválida",
    )
    original_base = f"https://github.com/{SOURCE_REPOSITORY}/releases/download/{tag}/"
    public_base = f"https://github.com/{destination}/releases/download/{tag}/"
    proposed = dict(manifest)
    for label, filename in (("app", NRO_NAME), ("helper", HELPER_NAME)):
        original = manifest.get(label)
        require(
            isinstance(original, dict)
            and original.get("size") == sizes[filename]
            and original.get("sha256") == digests[filename]
            and original.get("url") == original_base + filename,
            "Asset do manifesto original não confere: " + label,
        )
        proposed[label] = dict(original, url=public_base + filename)

    with zipfile.ZipFile(dist / archive_name) as archive:
        infos = archive.infolist()
        require(
            len(infos) == len(EXPECTED_ZIP)
            and {info.filename for info in infos} == EXPECTED_ZIP,
            "ZIP contém arquivos extras, caminhos duplicados ou código inesperado",
        )
        for info in infos:
            require(
                not info.is_dir() and not stat.S_ISLNK(info.external_attr >> 16)
                and not info.filename.startswith("/") and "\\" not in info.filename
                and all(part not in ("", ".", "..") for part in info.filename.split("/"))
                and 0 <= info.file_size <= MAX_ZIP_ENTRY,
                "ZIP contém caminho, tipo ou tamanho inseguro",
            )
        require(archive.testzip() is None, "ZIP com falha de integridade")
        for entry, name in ((SD_PATH, NRO_NAME), (HELPER_SD_PATH, HELPER_NAME)):
            require(
                hashlib.sha256(archive.read(entry)).hexdigest() == digests[name]
                and archive.getinfo(entry).file_size == sizes[name],
                "ZIP não contém o mesmo binário: " + name,
            )
        sums = (
            f"{digests[NRO_NAME]}  {SD_PATH}\n"
            f"{digests[HELPER_NAME]}  {HELPER_SD_PATH}\n"
        ).encode()
        require(archive.read("SHA256SUMS") == sums, "SHA256SUMS interno inválido")
        internal = load_json(archive.read("manifest.json"), "manifest.json do ZIP")
        require(
            internal.get("versao") == version
            and internal.get("build") == build
            and internal.get("canal") == channel
            and internal.get("nro_sha256") == digests[NRO_NAME]
            and internal.get("helper_sha256") == digests[HELPER_NAME]
            and internal.get("caminho_instalacao") == SD_PATH,
            "Manifesto do ZIP não corresponde ao pacote",
        )

    return {
        "result": "BLOQUEADO_PARA_PUBLICACAO",
        "destination": destination,
        "version": version,
        "channel": channel,
        "commit": commit,
        "files_checked": sorted(names),
        "proposed_manifest": proposed,
        "blockers": [
            "A existência e visibilidade pública do destino não foram comprovadas.",
            "O aplicativo deve ser compilado para consultar e validar a origem pública.",
            "O verificador atual vincula target_commitish ao commit do código privado; o espelho público exige um contrato de identidade separado.",
            "Revisar homologação física, proteção da main e aprovação explícita antes de publicar.",
        ],
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--dist", type=Path, default=ROOT / "dist")
    parser.add_argument("--destination-repo", required=True)
    parser.add_argument("--channel", choices=("stable", "experimental"), default="experimental")
    args = parser.parse_args()
    version = (ROOT / "VERSION").read_text(encoding="utf-8").strip()
    result = inspect(args.dist, args.destination_repo, version, args.channel)
    print(json.dumps(result, ensure_ascii=False, indent=2))


if __name__ == "__main__":
    main()
