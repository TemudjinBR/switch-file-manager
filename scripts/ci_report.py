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
BASE = "33ae8958616436fdb1135db49a0f64e5e34fe028"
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
INICIALIZAÇÃO E RAIZ DO GOOGLE DRIVE
Gerado em {stamp} (America/Sao_Paulo).

Base: PR #9, commit {BASE}, 0.10.20/build v0.10.20-99ac33cf871a. Aprovações anteriores preservadas, sem homologação integral ou física desta candidata.
Commit desta candidata: {commit}
Build incorporado: {update['build']}
PR: {pr or 'Não informado pelo evento.'}
Actions: {run}

CAUSAS E CORREÇÕES
O código anterior já bloqueava B quando a pilha estava vazia. O defeito físico da primeira abertura foi relatado pelo proprietário, sem log/captura de rede nesta missão para provar sua causa exclusiva no Lite.
Defeitos comprovados no código: pilha alterada e itens limpos antes da listagem; resposta files ausente/inválida aceita como vazio; raiz apenas por alias, sem identidade explícita; cancelamento antigo podia persistir em nova navegação. Inicialização mostrava sucesso de migração incondicional e restaurava Drive sincronamente na UI.
A raiz visível é validada e fixada por painel; pilha só contém descendentes. B na raiz não emite rede. Navegação publica um candidato somente após resposta integral válida, conservando pasta/seleção/conta em erro. Vazio legítimo continua válido. Pasta compartilhada explícita mantém seu ID; nenhum ancestral ou escopo OAuth adicional é solicitado. Logs registram etapas e profundidade, sem IDs remotos/tokens.
Splash reutiliza os pixels do ícone oficial 256x256, em tamanho nativo, nome oficial e indicador inferior; contadores reais por fase, indeterminado sem métrica, sem porcentagem inventada ou espera artificial. Sucesso de migração segue automaticamente e permanece nos logs. Falha crítica protege configuração e informa motivo; falha não crítica fica discreta em Sistema/logs.
Drive restaura/revalida sessão salva em thread exclusiva, com estado atômico e join antes de devolver APIs mutáveis à UI. Sem OAuth, painel ou modal automático. Uso local permanece independente de rede; ações Drive aguardam cooperativamente, com B/toque para cancelar a espera. Retomada após intervalo entre frames agenda nova preparação segura. Credenciais, persistência, motores FTP/ZIP, atualizador, menus e dois painéis preservados.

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
Usar docs/CHECKLIST_UX_0_10_21.md: cada item oferece Funcionou / Não funcionou, comentários e imagem de erro.
1. Splash com ícone oficial, sem A/B obrigatório.
2. Chegada direta aos painéis locais, sem modal normal de migração ou abertura automática do Drive.
3. Uso local sem rede.
4. Primeiro acesso Drive, subpastas e B extra na raiz sem tela vazia inacessível.
5. Reabertura Drive, painéis e estabilidade/retomada de suspensão.
Testes físicos antigos 6/tamanho e 19/FTP: PENDENTES/SUSPENSOS, sem execução ou solicitação. Não repetir os 98 testes ou fazer testes destrutivos.

RESTRIÇÕES E LIMITES
Sem merge na main, Release, exclusão de versões, reescrita de histórico, instalação ou mudança de canal. PRs anteriores, ícone, nome, dois painéis e funções aprovadas preservados.
DNS e chamadas síncronas do sistema podem atrasar cancelamento/join na saída; thread não é abandonada com estado compartilhado ativo. Migração essencial continua antecedendo acesso à configuração. SSL/thread no libnx, SD, fonte/display, modo applet/memória completa e suspensão exigem hardware. Fonte oficial disponível apenas 256x256, sem ampliação.
0.10.21 exige as cinco verificações físicas focadas. Não se afirma correção/homologação no Lite por compilação ou CI. Prévias são do host e não fotografias do console.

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
