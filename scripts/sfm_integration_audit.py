#!/usr/bin/env python3
"""Auditoria somente GET do estado de integração, sem conceder autorização de publicação."""
from pathlib import Path
from urllib.request import Request, urlopen
import argparse
import json
import os
import sys

REPO = "TemudjinBR/switch-file-manager"
MAIN_SHA = "db81e91ff73852a933f8c93a5d4177c3a98de2f0"
PR_HEADS = {"1":"c1f792366eb2e80907b762547b25d8ac2e5ab971","2":"9d307b6dc226c6aba005de7ff98b86123fa8672c","3":"0344a855f9c6044ffbded3485c9bf90ff6374582","4":"083d58affd2d23dafd413ae87722810afc69ab14","5":"cebb33c9279756b3e1263995e5dd9c055967c0db","6":"efdfbb4e9690bbd5bee54198901f56ae064c8ca2","7":"ca2a53985341194773c392610267b8b8b08ac338","8":"4f62c6efaa9fc613d586399331c96f2a032fc796","9":"d99022dd65e550a6a10c927226cbcb941aa55b0f","11":"99c553f15bedc45685606c2ae5537a018059b06d","12":"9f0fe2c28b3dbb9849dfea7d6f136530d5e22806"}
LAST_RELEASE = ["v0.10.7"]
CHECKLIST = Path(__file__).resolve().parents[1] / "docs/CHECKLIST_UX_0_10_21.md"


def get_public_json(endpoint):
    """Apenas GET de recursos predeterminados do próprio repositório."""
    allowed = {
        "branches/main", "rulesets", "pulls?state=open&per_page=100",
        "releases?per_page=100", "issues/13", "issues/14",
    }
    if endpoint not in allowed:
        raise ValueError("Endpoint não autorizado para auditoria: " + endpoint)
    headers = {
        "Accept": "application/vnd.github+json",
        "X-GitHub-Api-Version": "2022-11-28",
        "User-Agent": "SFM-Auditoria-Somente-Leitura",
    }
    token = os.getenv("GITHUB_TOKEN", "")
    if token:
        headers["Authorization"] = "Bearer " + token
    request = Request("https://api.github.com/repos/" + REPO + "/" + endpoint,
                      headers=headers, method="GET")
    with urlopen(request, timeout=30) as response:
        return json.load(response)


def observe():
    return {
        "main": get_public_json("branches/main"),
        "rulesets": get_public_json("rulesets"),
        "pulls": get_public_json("pulls?state=open&per_page=100"),
        "releases": get_public_json("releases?per_page=100"),
        "issue13": get_public_json("issues/13"),
        "issue14": get_public_json("issues/14"),
        "checklist": CHECKLIST.read_text(encoding="utf-8"),
    }


def evaluate(state):
    """Devolve desvios do snapshot e bloqueios de integração/publicação; nunca autoriza merge."""
    deviations = []
    main = state["main"]
    if main.get("commit", {}).get("sha") != MAIN_SHA:
        deviations.append("O commit da main mudou; interromper até nova auditoria")
    if main.get("protected") is not False:
        deviations.append("A proteção da main mudou; revisar configuração real")
    if state["rulesets"]:
        deviations.append("Rulesets alterados; exigir conferência administrativa")
    actual = {str(pr["number"]): pr for pr in state["pulls"]}
    if set(actual) != set(PR_HEADS):
        deviations.append("Conjunto de PRs abertos diferente do snapshot autorizado")
    for number, sha in PR_HEADS.items():
        pr = actual.get(number)
        if not pr or pr.get("head", {}).get("sha") != sha:
            deviations.append("HEAD alterado ou PR ausente: #" + number)
        elif bool(pr.get("draft")) != (number == "2"):
            deviations.append("Estado de rascunho alterado: #" + number)
    if [r.get("tag_name") for r in state["releases"]] != LAST_RELEASE:
        deviations.append("Releases alteradas: não inferir autorização")
    for num in (13, 14):
        issue = state["issue" + str(num)]
        if issue.get("number") != num or issue.get("state") != "open":
            deviations.append("Issue de bloqueio mudou: #" + str(num))
    checklist = state["checklist"]
    if "Os cinco cenários foram informados como FUNCIONOU" not in checklist:
        deviations.append("Registro dos 5 testes físicos mudou")
    if "6/tamanho e 19/FTP: SUSPENSOS" not in checklist:
        deviations.append("Estado suspenso dos testes 6 e 19 mudou")
    blockers = [
        "Proteção administrativa da main ausente (Issue #13)",
        "PRs empilhados reais ainda divergentes; ensaio não equivale a rebase (Issue #14)",
        "Testes físicos 6 e 19 suspensos; não solicitar repetição",
        "Nenhum merge ou Release autorizado pelo proprietário",
    ]
    return deviations, blockers


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--expect-snapshot", action="store_true",
                        help="Exigir snapshot de segurança conhecido; não liberar integração")
    args = parser.parse_args()
    if os.getenv("GITHUB_REPOSITORY", REPO) != REPO:
        print("Repositório incorreto; auditoria recusada", file=sys.stderr)
        return 2
    try:
        deviations, blockers = evaluate(observe())
    except Exception as exc:
        print("ERRO: auditoria incompleta, não inferir prontidão:", str(exc), file=sys.stderr)
        return 2
    print("SFM | AUDITORIA SOMENTE LEITURA | PRONTIDAO: BLOQUEADA")
    print("Essa auditoria não aplica proteção nem autoriza merge, tag ou Release.")
    for line in blockers:
        print("BLOQUEIO:", line)
    for line in deviations:
        print("DESVIO:", line)
    if args.expect_snapshot and deviations:
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
