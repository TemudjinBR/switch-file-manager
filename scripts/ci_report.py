#!/usr/bin/env python3
"""Gera o TXT baixável a partir dos testes nativos e dos bytes empacotados."""
from pathlib import Path
from datetime import datetime
from zoneinfo import ZoneInfo
import argparse
import hashlib
import json
import os
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
BASE = "017d0b86fd512d2b41b57e531b7719535440c5a1"
REPO = "https://github.com/TemudjinBR/switch-file-manager"


def report(log_path, output, dist):
    log = log_path.read_text()
    result = re.search(r"^Ran (\d+) tests in ([0-9.]+)s$", log, re.M)
    if (
        not result
        or int(result[1]) < 1
        or not re.search(r"^OK$", log, re.M)
        or re.search(r"^(FAILED|ERROR:)", log, re.M)
    ):
        raise ValueError("Relatório exige suíte nativa aprovada sem dispensas.")
    update = json.loads((dist / "update.json").read_text())
    commit = subprocess.check_output(
        ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True
    ).strip()
    if update["commit"] != commit:
        raise ValueError("Commit do pacote diverge do checkout.")
    run_id = os.environ.get("GITHUB_RUN_ID", "")
    run = (
        REPO + "/actions/runs/" + run_id
        if run_id
        else "Execução local; não é evidência de CI."
    )
    pr = ""
    if os.environ.get("GITHUB_EVENT_PATH"):
        event = json.loads(Path(os.environ["GITHUB_EVENT_PATH"]).read_text())
        if "pull_request" in event:
            pr = REPO + "/pull/" + str(event["pull_request"]["number"])
    files = subprocess.check_output(
        ["git", "diff", "--name-only", BASE, commit], cwd=ROOT, text=True
    ).strip()
    rows = []
    for name in [
        "SwitchFileManager.nro",
        "SfmUpdateHelper.nro",
        f"SwitchFileManager-v{update['version']}.zip",
    ]:
        data = (dist / name).read_bytes()
        digest = hashlib.sha256(data).hexdigest()
        if (dist / (name + ".sha256")).read_text().split() != [digest, name]:
            raise ValueError("Hash divergente: " + name)
        rows.append(f"{name}: {len(data)} bytes; SHA-256 {digest}")
    stamp = datetime.now(ZoneInfo("America/Sao_Paulo")).strftime("%d/%m/%Y %H:%M:%S %Z")
    text = f"""SWITCH FILE MANAGER — {update['version']} EXPERIMENTAL
MACRO 57 — ORDENAÇÃO DE ARQUIVOS E SUBPASTAS
Gerado em {stamp} (America/Sao_Paulo).

Base: PR #27, commit {BASE}, build v0.10.21-7b87862c2817. Teste físico 6 reprovado no build base; FTP/19 aprovado pelo proprietário. Sem homologação física desta nova candidata.
Commit desta candidata: {commit}
Build incorporado: {update['build']}
PR: {pr or 'Não informado pelo evento.'}
Actions: {run}

CAUSAS E CORREÇÕES
O desempate por nome de subpastas ignorava o sentido nos critérios tamanho/data/tipo; nomes de pastas com ponto eram interpretados como extensão; datas ausentes eram tratadas como 1970. O fsdev_stat de diretórios consultado no libnx 4.12.0 retorna data zero. O shim modela essa condição, sem emular o SD completo.
Trinta regressões novas da UI real: dez falhas antes, todas aprovadas após corrigir direção do desempate, tipo de diretório e datas desconhecidas. Nome já passou antes no host: a falha física generalizada não foi reproduzida integralmente; exige reteste e evidência do console se reaparecer.
Pastas continuam primeiro, em grupo separado. Tamanho de pastas não é somado recursivamente: fallback por nome no sentido indicado, sem bloquear UI. Data disponível tem prioridade; ausente fica no fim do grupo. Arquivos mantêm bytes reais e desempates anteriores. Foco/chaves, marcações, rolagem, filtro e navegação são conferidos no renderer/menu reais.
FTP, ZIP, Google Drive, OAuth, atualizador, interface de dois painéis e ícone preservados. O protocolo de atualização não foi alterado. Preparação offline usa roteiro Macro57; nenhum novo binário foi distribuído.

VALIDAÇÃO DESTA ETAPA
Compilação real principal/auxiliar com devkitPro/libnx, validadores NRO/ASET/NACP/versão/build e ícone, testes e empacotamento concluídos antes de gerar este TXT.
Comando: python3 tests/run.py --nro SwitchFileManager.nro
Resultado: {result[1]} testes em {result[2]} s; OK, zero falhas e zero dispensas.
As etapas de teste e empacotamento passaram; consulte o Actions para a conclusão global do workflow. Este TXT não comprova upload, entrega ou teste físico.
Testes host usam renderer real e fonte DejaVu de QA, entrada determinística, arquivos fictícios e servidores loopback. Não equivalem a teste físico do display, fonte, toque, SD ou serviços do Switch Lite.

ARQUIVOS COMPILADOS
{chr(10).join(rows)}
Ícone oficial preservado: SHA-256 858ebcb92444859e77ba2485a9532bedda25254ddc00d3fca72517eb5ff38cca.
O script prepara ZIP, dois NROs, hashes e relatório no runner; não envia artifacts. A validação desta missão não oferece download binário. Uma futura entrega privada exige autorização específica e registro do artifact/expiração reais; a autorização anterior do PR27 foi consumida. Caminhos /workspace não são links públicos.

INSTALAÇÃO MANUAL, QUANDO DESEJADA
Preferir o ZIP do par. Com o aplicativo fechado, instalar SwitchFileManager.nro e SfmUpdateHelper.nro em sdmc:/switch/SwitchFileManager/, preservando dados, configurações, credenciais e versões anteriores. Se usar leitor SD, desligar o console antes de retirar o cartão. Não substituir NRO ativo pelo FTP do próprio aplicativo. Nada foi instalado no aparelho por esta missão.

CHECKLIST FÍSICO MÍNIMO — MACRO 57
Usar docs/CHECKLIST_HOMOLOGACAO_MACRO_57.txt, somente após entrega privada autorizada.
Teste 6/ordenação: AGUARDANDO NOVA HOMOLOGAÇÃO após correção. Teste físico 19/FTP: APROVADO pelo proprietário no build base v0.10.21-7b87862c2817; não repetido nesta missão.
Listas de arquivos, subpastas e mistos: Nome/Tamanho/Data/Tipo e inversão, foco, rolagem, busca, atualização e navegação. Pastas primeiro; sem totais/datas inventados.
As cinco verificações antigas de inicialização/Drive já foram aprovadas no relato histórico; isso não homologa este novo build. ZIP Macro55/56 continua pendente. Não repetir os 98 testes ou fazer testes destrutivos.

RESTRIÇÕES E LIMITES
Sem merge na main, Release, exclusão de versões, reescrita de histórico, instalação ou mudança de canal. PRs anteriores, ícone, nome, dois painéis e funções aprovadas preservados.
DNS e chamadas síncronas do sistema podem atrasar cancelamento/join na saída; thread não é abandonada com estado compartilhado ativo. Migração essencial continua antecedendo acesso à configuração. SSL/thread no libnx, SD, fonte/display, modo applet/memória completa e suspensão exigem hardware. Fonte oficial disponível apenas 256x256, sem ampliação.
A Macro57 exige novo reteste físico 6; a aprovação do FTP/19 é a do build base. Não se afirma correção/homologação no Lite por compilação ou CI. Prévias são do host e não fotografias do console.

ARQUIVOS MODIFICADOS DESDE A BASE
{files}
"""
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(text, encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--log", type=Path, required=True)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--dist", type=Path, default=ROOT / "dist")
    args = parser.parse_args()
    report(args.log, args.output, args.dist)
