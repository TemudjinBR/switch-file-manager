#!/usr/bin/env python3
"""Inventário reproduzível de todos os pontos de UI; não executa operações do app."""
from pathlib import Path
import argparse
import ast
import json
import re

ROOT = Path(__file__).resolve().parents[1]
KINDS = r"modal|message|showBusy|drawText|drawWrapped|drawAbout|drawProgressOverlay"


def masked(text):
    chars = list(text)
    i = 0
    while i < len(text):
        start = i
        if text[i : i + 2] == "//":
            i = text.find("\n", i)
            if i < 0:
                i = len(text)
        elif text[i : i + 2] == "/*":
            end = text.find("*/", i + 2)
            i = len(text) if end < 0 else end + 2
        elif text[i] in ('"', "'"):
            quote = text[i]
            i += 1
            while i < len(text):
                if ord(text[i]) == 92:
                    i += 2
                elif text[i] == quote:
                    i += 1
                    break
                else:
                    i += 1
        else:
            i += 1
            continue
        for at in range(start, min(i, len(chars))):
            if chars[at] != "\n":
                chars[at] = " "
    return "".join(chars)


def arguments(text, code, start):
    stack = ["("]
    fields = []
    begin = start + 1
    i = begin
    while i < len(code) and stack:
        char = code[i]
        if char in "([{":
            stack.append(char)
        elif char in ")]}":
            stack.pop()
            if not stack:
                fields.append(text[begin:i].strip())
                return fields, i + 1
        elif char == "," and len(stack) == 1:
            fields.append(text[begin:i].strip())
            begin = i + 1
        i += 1
    raise ValueError("Chamada C++ sem fechamento no inventário")


def literals(expression):
    values = []
    for token in re.findall(r'"(?:\\.|[^"\\])*"', expression):
        try:
            values.append(ast.literal_eval(token))
        except (ValueError, SyntaxError):
            values.append(token[1:-1])
    return values


def inventory(root=ROOT):
    entries = []
    paths = [root / "src/app/main.cpp", *sorted((root / "src/ui").glob("*.cpp"))]
    for path in paths:
        text = path.read_text()
        code = masked(text)
        functions = list(
            re.finditer(
                r"^\s*(?:static\s+)?[\w:<>,&* ]+\s+([\w:~]+)\s*\([^;{}]*\)\s*(?:const\s*)?\{",
                code,
                re.M,
            )
        )
        for found in re.finditer(r"\b(" + KINDS + r")\s*\(", code):
            fields, end = arguments(text, code, code.index("(", found.start()))
            if code[end:].lstrip().startswith("{"):
                continue
            parent = [
                f
                for f in functions
                if f.start() < found.start()
                and f[1] not in ("if", "while", "switch", "for")
            ]
            function = parent[-1][1] if parent else "escopo"
            begin = parent[-1].end() if parent else 0
            kind = found[1]
            title = (
                fields[0]
                if kind != "drawText"
                else (fields[1] if len(fields) > 1 else "")
            )
            body = fields[1] if kind in ("modal", "message") else ""
            options = []
            if kind == "modal" and len(fields) > 2:
                option_expr = fields[2]
                options = literals(option_expr)
                if not options and re.fullmatch(r"\w+", option_expr):
                    declaration = re.search(
                        r"\b" + re.escape(option_expr) + r"\s*=\s*\{(.*?)\};",
                        text[begin : found.start()],
                        re.S,
                    )
                    if declaration:
                        options = literals(declaration[1])
                    elif option_expr == "sections":
                        navigation = (root / "include/ui/navigation.h").read_text()
                        sections = re.search(
                            r"\bsections\s*=\s*\{(.*?)\};", navigation, re.S
                        )
                        options = literals(sections[1]) if sections else []
            entries.append(
                {
                    "id": len(entries) + 1,
                    "arquivo": str(path.relative_to(root)),
                    "linha": text.count("\n", 0, found.start()) + 1,
                    "funcao": function,
                    "tipo": kind,
                    "titulo_expr": title,
                    "corpo_expr": body,
                    "textos_estaticos": literals(title) + literals(body),
                    "opcoes_estaticas": options,
                    "conteudo_dinamico": kind == "modal" and not options,
                }
            )
    return entries


def markdown(entries):
    rows = [
        "# Inventário automático de menus e mensagens",
        "",
        "Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.",
        "",
        "Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.",
        "",
        "| ID | Fonte | Função | Tipo | Título/expressão |",
        "| --- | --- | --- | --- | --- |",
    ]
    for entry in entries:
        label = (
            entry["titulo_expr"].replace("\n", " ").replace("|", "\\|").replace("`", "").replace("[", "\\[").replace("]", "\\]")
        )
        rows.append(
            f"| {entry['id']} | {entry['arquivo']}:{entry['linha']} | {entry['funcao']} | {entry['tipo']} | {label} |"
        )
    return "\n".join(rows) + "\n"


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    args = parser.parse_args()
    entries = inventory()
    outputs = {
        ROOT
        / "docs/validacao/inventario-menus.json": json.dumps(
            entries, ensure_ascii=False, indent=2
        )
        + "\n",
        ROOT / "docs/INVENTARIO_MENUS.md": markdown(entries),
    }
    for path, value in outputs.items():
        if args.check:
            if not path.exists() or path.read_text() != value:
                raise SystemExit("Inventário desatualizado: " + str(path))
        else:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(value)
    print(
        f'Inventário: {len(entries)} pontos de UI; {sum(e["tipo"] in ("modal", "message") for e in entries)} chamadas de diálogo/mensagem.'
    )
