#!/usr/bin/env python3
"""Contrato v2 de identidade da distribuição, sem rede ou publicação.

Somente auditoria de metadados: NÃO liga o atualizador ao espelho.
A identidade do commit da tag deve ser obtida por uma consulta independente
à API oficial durante futura homologação, não inferida do manifesto.
"""
from __future__ import annotations

import re
from typing import Any

SOURCE_REPOSITORY = "TemudjinBR/switch-file-manager"
HEX40 = re.compile(r"[0-9a-f]{40}")
HEX64 = re.compile(r"[0-9a-f]{64}")
VERSION = re.compile(r"(?:0|[1-9][0-9]*)\.(?:0|[1-9][0-9]*)\.(?:0|[1-9][0-9]*)")
REPO = re.compile(r"[A-Za-z0-9-]{1,39}/[A-Za-z0-9_.-]{1,100}")
MAX_NRO = 32 * 1024 * 1024
APP_NAME = "SwitchFileManager.nro"
HELPER_NAME = "SfmUpdateHelper.nro"


def require(condition: bool, message: str) -> None:
    if not condition:
        raise ValueError(message)


def valid_sha(value: Any) -> bool:
    return (
        isinstance(value, str)
        and HEX40.fullmatch(value) is not None
        and value != "0" * 40
    )


def validate_contract(
    manifest: dict,
    release: dict,
    *,
    approved_repository: str,
    expected_source_commit: str,
    expected_build: str,
    verified_distribution_tag_commit: str,
    trusted_binaries: dict,
    public_repository_confirmed: bool = False,
) -> dict:
    """Validação offline; nenhum resultado deste método autoriza uma Release."""
    require(isinstance(manifest, dict) and isinstance(release, dict), "Objetos JSON obrigatórios")
    require(
        public_repository_confirmed is True,
        "Espelho público ainda não confirmado; verificação recusada",
    )
    require(
        isinstance(approved_repository, str)
        and REPO.fullmatch(approved_repository) is not None
        and approved_repository.casefold() != SOURCE_REPOSITORY.casefold(),
        "Repositório aprovado inválido ou igual à fonte privada",
    )
    require(valid_sha(expected_source_commit), "SHA do commit de origem confiável inválido")
    require(valid_sha(verified_distribution_tag_commit), "SHA do commit de tag verificado inválido")
    require(
        manifest.get("schema") == 2 and manifest.get("min_updater") == 3,
        "Novo protocolo exige schema=2 e min_updater=3",
    )
    version = manifest.get("version")
    require(
        isinstance(version, str) and VERSION.fullmatch(version) is not None,
        "Versão inválida",
    )
    tag = "v" + version
    require(manifest.get("tag") == tag, "Tag inconsistente")
    channel = manifest.get("channel")
    require(channel in ("stable", "experimental"), "Canal inválido")
    require(
        manifest.get("source_repository") == SOURCE_REPOSITORY
        and manifest.get("distribution_repository") == approved_repository,
        "Identidade dos repositórios divergente",
    )
    source = manifest.get("source_commit")
    distribution = manifest.get("distribution_commit")
    require(
        valid_sha(source)
        and valid_sha(distribution)
        and source == expected_source_commit
        and distribution == verified_distribution_tag_commit
        and source != distribution,
        "SHA de fonte ou distribuição não corresponde à evidência independente",
    )
    require(
        isinstance(expected_build, str)
        and re.fullmatch(re.escape(tag) + r"-[0-9a-f]{12}", expected_build) is not None
        and manifest.get("build") == expected_build,
        "Build local conferido não corresponde ao manifesto",
    )
    require(
        isinstance(manifest.get("notes"), str)
        and len(manifest["notes"]) <= 4000,
        "Notas inválidas",
    )

    require(
        isinstance(trusted_binaries, dict)
        and set(trusted_binaries) == {APP_NAME, HELPER_NAME},
        "Evidência local independente dos dois NROs obrigatória",
    )
    download = f"https://github.com/{approved_repository}/releases/download/{tag}/"
    assets = {}
    for field, name in (("app", APP_NAME), ("helper", HELPER_NAME)):
        item = manifest.get(field)
        require(isinstance(item, dict), f"Asset {field} ausente")
        require(
            item.get("url") == download + name
            and type(item.get("size")) is int
            and 0x4000 <= item["size"] <= MAX_NRO
            and isinstance(item.get("sha256"), str)
            and HEX64.fullmatch(item["sha256"]) is not None,
            f"Asset com URL, tamanho ou SHA-256 inválido para {field}",
        )
        local = trusted_binaries.get(name)
        require(
            isinstance(local, dict)
            and type(local.get("size")) is int
            and local["size"] == item["size"]
            and local.get("sha256") == item["sha256"],
            "Hash ou tamanho do NRO local diverge do manifesto: " + name,
        )
        assets[name] = item

    require(
        release.get("tag_name") == tag
        and release.get("draft") is False
        and release.get("prerelease") is (channel == "experimental"),
        "Release não publicada, tag ou canal divergente",
    )
    # O GitHub permite branch em target_commitish; este contrato exige
    # SHA literal para que uma branch móvel nunca seja tomada como prova.
    require(
        release.get("target_commitish") == distribution
        and release.get("target_commitish") == verified_distribution_tag_commit,
        "Release não aponta para commit fixo de distribuição",
    )
    require(
        release.get("html_url") == f"https://github.com/{approved_repository}/releases/tag/{tag}",
        "URL da Release diverge do repositório aprovado",
    )
    api_prefix = f"https://api.github.com/repos/{approved_repository}/releases/"
    api_url = release.get("url")
    require(
        isinstance(api_url, str)
        and api_url.startswith(api_prefix)
        and api_url[len(api_prefix):].isdigit()
        and int(api_url[len(api_prefix):]) > 0,
        "Resposta não corresponde à API oficial de Releases aprovada",
    )

    declared = release.get("assets")
    require(isinstance(declared, list), "Lista de assets ausente")
    names = [x.get("name") for x in declared if isinstance(x, dict)]
    expected_names = {
        APP_NAME, APP_NAME + ".sha256",
        HELPER_NAME, HELPER_NAME + ".sha256",
        "update.json",
        f"SwitchFileManager-{tag}.zip",
        f"SwitchFileManager-{tag}.zip.sha256",
    }
    require(len(names) == len(declared) == len(expected_names)
            and set(names) == expected_names, "Release contém assets ausentes/duplicados/extras")
    for item in declared:
        name = item["name"]
        require(
            item.get("browser_download_url") == download + name
            and type(item.get("size")) is int and item["size"] > 0,
            "URL ou tamanho do asset da Release inválido: " + name,
        )
        if name in assets:
            require(item["size"] == assets[name]["size"], "Tamanho diferente para " + name)
            if item.get("digest") is not None:
                require(
                    item["digest"] == "sha256:" + assets[name]["sha256"],
                    "Digest da Release diverge: " + name,
                )
    return {
        "status": "VALIDADO_SOMENTE_OFFLINE",
        "publication_authorized": False,
        "legacy_updater_compatible": False,
        "source_commit": source,
        "distribution_commit": distribution,
        "distribution_repository": approved_repository,
        "channel": channel,
        "version": version,
    }
