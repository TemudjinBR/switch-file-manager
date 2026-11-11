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
BASE = "190b618d05accefc584b59035b2fb3299f3b052d"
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
ACABAMENTO VISUAL E ACESSOS
Gerado em {stamp} (America/Sao_Paulo).

Base: PR #8, commit {BASE}; build físico 0.10.19 aprovado pelo proprietário em 5/5 verificações de UX. Isso não homologa todas as funcionalidades do aplicativo.
Commit desta candidata: {commit}
Build incorporado: {update['build']}
PR: {pr or 'Não informado pelo evento.'}
Actions: {run}

CORREÇÕES
Ajuda e atalhos permanece somente na tela inicial. Guia em cartões, conteúdo e controles aprovados preservados; ajuda contextual mantida. Menu + tem seis entradas, com Sair no índice 5; menu rápido continua Drive, FTP e Sair.
O modal antigo fixava 1080x580 pixels, sete linhas e rodapé grande para qualquer mensagem. O novo cartão é centralizado, mede texto e conteúdo, usa altura variável, margens consistentes e hierarquia de título/mensagem/atividade/ação.
Listagem Drive: Google Drive / Preparando seus arquivos para exibição / Carregando informações do Google Drive... / B — Cancelar somente no callback cooperativo.
Não há Página 1/1 ou frase técnica de total desconhecido. Espera indeterminada usa pontos animados, sem porcentagem; total conhecido usa progresso real. Texto longo permanece integral por páginas somente quando necessário. Desenho e toque usam as mesmas áreas dos controles. Detalhes por ZR continuam separados quando suportados.
Títulos e mensagens de conexão, cópia, upload, download, exclusão, verificação e migração descrevem suas próprias operações; nenhum texto fixo do Drive é aplicado a outros serviços. Não foram alterados motores FTP/ZIP/Drive, autorização, credenciais, formatos de dados ou política de cancelamento.

VALIDAÇÃO DESTA ETAPA
Compilação real principal/auxiliar com devkitPro/libnx, validadores NRO/ASET/NACP/versão/build e ícone, testes e empacotamento concluídos antes de gerar este TXT.
Comando: python3 tests/run.py --nro SwitchFileManager.nro
Resultado: {result[1]} testes em {result[2]} s; OK, zero falhas e zero dispensas.
As etapas de teste e empacotamento passaram; consulte o Actions para a conclusão global do workflow e os artefatos. Este TXT é gerado antes do upload final, sem presumir seu resultado.
Testes host usam renderer real e fonte DejaVu de QA, entrada determinística, arquivos fictícios e servidores loopback. Não equivalem a teste físico do display, fonte, toque, SD ou serviços do Switch Lite.

ARQUIVOS COMPILADOS
{chr(10).join(rows)}
Ícone oficial preservado: SHA-256 858ebcb92444859e77ba2485a9532bedda25254ddc00d3fca72517eb5ff38cca.
O artefato SwitchFileManager-validado contém ZIP e ambos os NROs. O relatório TXT fica no artefato SwitchFileManager-relatorio; checklist e relato físico ficam em SwitchFileManager-checklist-UX. Downloads do Actions exigem sessão GitHub e estão sujeitos à retenção. Caminhos /workspace não são links públicos.

INSTALAÇÃO MANUAL, QUANDO DESEJADA
Preferir o ZIP do par. Com o aplicativo fechado, instalar SwitchFileManager.nro e SfmUpdateHelper.nro em sdmc:/switch/SwitchFileManager/, preservando dados, configurações, credenciais e versões anteriores. Se usar leitor SD, desligar o console antes de retirar o cartão. Não substituir NRO ativo pelo FTP do próprio aplicativo. Nada foi instalado no aparelho por esta missão.

CHECKLIST FÍSICO MÍNIMO — AINDA NÃO EXECUTADO
(a) Ajuda apenas na tela inicial, ausente de + e −; guia aprovado preservado.
(b) Janela Drive com textos aprovados, proporções compactas e atividade discreta, sem Página 1/1.
(c) Outra espera com texto da própria operação; progresso real somente com total conhecido.
(d) B/toque cancela de forma cooperativa quando indicado; voltar/paginar não encerra sessão nem altera arquivos por efeito colateral.
Testes físicos antigos 6/tamanho e 19/FTP: PENDENTES/SUSPENSOS, sem execução ou solicitação. Não repetir os 98 testes. Migração física de origens legadas continua sem aprovação; não fazer testes destrutivos.

RESTRIÇÕES E LIMITES
Sem merge na main, Release, exclusão de versões, reescrita de histórico, instalação ou mudança de canal. PRs anteriores, ícone, nome, dois painéis e recursos aprovados preservados. A diretriz futura de lançamento e limpeza de Releases não foi executada.
0.10.20 ainda exige validação física focada. Não se afirma homologação no Lite por compilação ou CI. Prévias são do host e não fotografias do console.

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
