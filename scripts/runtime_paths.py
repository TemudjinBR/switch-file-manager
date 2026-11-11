"""Caminhos do pacote derivados da única definição de execução C++."""

from pathlib import Path
import re

_HEADER = Path(__file__).resolve().parents[1] / "include/core/paths.h"


def runtime_path(name):
    match = re.search(
        r"inline constexpr char " + re.escape(name) + r'\[\] = "([^"\n]+)";',
        _HEADER.read_text(),
    )
    if not match or not match[1].startswith("sdmc:/switch/"):
        raise ValueError("Caminho de execução ausente/inválido: " + name)
    return match[1]


SD_DIRECTORY = runtime_path("kAppRoot").removeprefix("sdmc:/")
