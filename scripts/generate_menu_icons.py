#!/usr/bin/env python3
"""Gera include/ui/menu_icons.h a partir de assets/icons/*.png.

Ícones próprios dos menus (ilustrados, um estilo só). Cada arte vira 128x128
com paleta de 256 cores RGBA: 17 KB por ícone no executável em vez de 64 KB.
O renderer abre a paleta uma vez e reduz para o tamanho pedido.
"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "assets/icons"
OUT = ROOT / "include/ui/menu_icons.h"
SIZE = 128
# arquivo em assets/icons -> valor de sfm::ui::Icon (include/ui/renderer.h)
ICONS = {
    "folder": "Folder", "game": "Game", "archive": "Archive", "app": "App", "image": "Image",
    "video": "Video", "audio": "Audio", "text": "Text", "cloud": "Cloud", "file": "File",
    "add": "Add", "install": "Install", "drive": "Drive", "clean": "Clean", "wifi": "Wifi",
    "settings": "Settings", "installed": "Installed", "help": "Help", "home": "Home",
    "phone": "Phone", "link": "Link", "torrent": "Torrent", "exit": "Exit",
    "drive-remove": "DriveRemove",
}


def numbers(data):
    return "\n".join("    " + ",".join(str(b) for b in data[i:i + 64]) + "," for i in range(0, len(data), 64))


parts, table = [], []
for name, icon in ICONS.items():
    art = Image.open(SRC / f"{name}.png").convert("RGBa").resize((SIZE, SIZE), Image.LANCZOS).convert("RGBA")
    indexed = art.quantize(256, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
    palette = indexed.getpalette("RGBA")
    palette += [0] * (1024 - len(palette))
    parts.append(f"inline constexpr uint8_t k{icon}Palette[1024] = {{\n{numbers(palette)}\n}};\n"
                 f"inline constexpr uint8_t k{icon}Pixels[kSize * kSize] = {{\n{numbers(indexed.tobytes())}\n}};\n")
    table.append(f"    {{Icon::{icon}, k{icon}Palette, k{icon}Pixels}},")
OUT.write_text(
    "#pragma once\n"
    "// Gerado por scripts/generate_menu_icons.py a partir de assets/icons; não editar à mão.\n"
    "#include \"ui/renderer.h\"\n"
    "#include <cstdint>\n"
    "namespace sfm::ui::menu_icons {\n"
    f"inline constexpr int kSize = {SIZE};\n"
    + "".join(parts) +
    "struct Art { Icon icon; const uint8_t* palette; const uint8_t* pixels; };\n"
    "inline constexpr Art kArt[] = {\n" + "\n".join(table) + "\n};\n"
    "} // namespace sfm::ui::menu_icons\n")
print(OUT, len(ICONS), "ícones")
