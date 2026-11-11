#!/usr/bin/env python3
"""Gera dados fictícios prontos para os testes físicos 6/19, fora da distribuição do app."""
from pathlib import Path
import argparse
import hashlib
import json
import re
import sys
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from version import read_version


def generate(output):
    version = read_version()
    header = (ROOT / "build/generated/version.h").read_text()
    build = re.search(r'#define SFM_BUILD_ID "([a-zA-Z0-9.-]+)"', header)[1]
    directory = "SFM_TESTE_" + build
    output = Path(output)
    output.mkdir(parents=True, exist_ok=True)
    target = output / f"SFM-testes-v{version}.zip"
    if target.exists():
        raise FileExistsError(
            "Pacote já existe; escolha uma pasta nova para não sobrescrever"
        )
    samples = {
        "ORDENACAO/a-1B.bin": 1,
        "ORDENACAO/b-9B.bin": 9,
        "ORDENACAO/c-10B.bin": 10,
        "ORDENACAO/d-1KiB.bin": 1024,
        "ORDENACAO/e-2MiB.bin": 2 << 20,
        "ORDENACAO/f-zero.bin": 0,
        "ORDENACAO/g-empate-9B.bin": 9,
        "FTP_ORIGEM/Teste FTP - Botânica.bin": 44678682,
        "FTP_EXISTENTE/Teste FTP - Botânica.bin": 12345,
    }
    records = {}
    block = bytes(range(251)) * 256
    with zipfile.ZipFile(target, "x", compression=zipfile.ZIP_DEFLATED) as z:
        for relative in ("FTP_NOVO/", "ORDENACAO/Pasta A/", "ORDENACAO/Pasta Z/"):
            entry = zipfile.ZipInfo(directory + "/" + relative)
            entry.external_attr = 0o40755 << 16
            z.writestr(entry, b"")
        for relative, size in samples.items():
            entry = zipfile.ZipInfo(directory + "/" + relative)
            entry.compress_type = zipfile.ZIP_DEFLATED
            entry.external_attr = 0o100644 << 16
            digest = hashlib.sha256()
            remaining = size
            with z.open(entry, "w") as file:
                while remaining:
                    data = block[: min(remaining, len(block))]
                    file.write(data)
                    digest.update(data)
                    remaining -= len(data)
            records[relative] = {"bytes": size, "sha256": digest.hexdigest()}
        guide = (
            f"DADOS FICTÍCIOS — TESTES 6/19 — {version} — {build}\n\n"
            "Nada deste pacote contém dados do proprietário ou configurações do app.\n"
            "Extraia pelo Android para uma pasta nova. Se o nome já existir, escolha outro; não substituir pasta pessoal.\n"
            "Guarde FTP_ORIGEM no celular. Copie a pasta de teste ao SD, conservando o nome único.\n"
            "Teste 6: abrir ORDENACAO no app, ordenar tamanho e inverter. Pastas primeiro por nome; arquivos por bytes.\n"
            "Descendente: 2 MiB, 1 KiB, 10 B, 9 B (b/g), 1 B, zero. Foco é preservado.\n"
            "Teste 19: no RS File Manager conectado ao Switch, confirmar a pasta remota FTP_NOVO por PWD/CWD.\n"
            "Enviar a amostra de FTP_ORIGEM, aguardar o resultado verificado, conferir listas local/FTP e baixar de volta.\n"
            "Repetir enviando a mesma amostra para FTP_EXISTENTE, que contém só um anterior fictício.\n"
            "Conferir que o backup guarda 12.345 bytes e o novo arquivo 44.678.682 bytes.\n"
            "O anterior é prefixo fictício diferente em tamanho; hashes completos estão no manifesto.\n"
            "Não enviar o PDF pessoal original, não limpar parciais/backups e não operar o mesmo arquivo em paralelo.\n"
            "Se 451/426, interromper e registrar somente diagnóstico, sem repetir nem apagar.\n"
            "Isso não testa os itens 16/20–25 nem homologa o app. Não desligar à força nem esgotar o SD.\n"
        )

        def document(name, content):
            entry = zipfile.ZipInfo(
                directory + "/" + name, date_time=(1980, 1, 1, 0, 0, 0)
            )
            entry.compress_type = zipfile.ZIP_DEFLATED
            entry.external_attr = 0o100644 << 16
            z.writestr(entry, content)

        document("LEIA-ME.txt", guide.encode())
        document(
            "manifesto-testes.json",
            json.dumps(
                {
                    "versao": version,
                    "build": build,
                    "dados_ficticios": True,
                    "arquivos": records,
                },
                ensure_ascii=False,
                indent=2,
            ).encode(),
        )
        document(
            "SHA256SUMS",
            "".join(
                record["sha256"] + "  " + name + "\n"
                for name, record in records.items()
            ).encode(),
        )
    # Valida o ZIP produzido por leitura independente; nunca extrai em SD ou dados pessoais.
    with zipfile.ZipFile(target) as z:
        for name, record in records.items():
            member = directory + "/" + name
            assert z.getinfo(member).file_size == record["bytes"]
            digest = hashlib.sha256()
            with z.open(member) as file:
                for data in iter(lambda: file.read(65536), b""):
                    digest.update(data)
            assert digest.hexdigest() == record["sha256"]
        assert z.testzip() is None
    checksum = hashlib.sha256(target.read_bytes()).hexdigest()
    target.with_suffix(target.suffix + ".sha256").write_text(
        checksum + "  " + target.name + "\n"
    )
    print(f"Kit fictício validado: {target}; SHA-256 {checksum}")
    return target


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    generate(parser.parse_args().output)
