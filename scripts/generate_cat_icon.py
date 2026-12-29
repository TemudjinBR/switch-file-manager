#!/usr/bin/env python3
"""Gera include/ui/cat_icon.h a partir de assets/branding/gatinho-cafezinho.png.

Imagem do botão "Me pague um cafezinho!", escolhida pelo autor. O fundo já é
transparente; aqui só recorta a área visível, centraliza num quadrado e reduz
para 128x128 RGBA (com alfa pré-multiplicado na redução, sem borda escura).
"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
SRC = ROOT / "assets/branding/gatinho-cafezinho.png"
OUT = ROOT / "include/ui/cat_icon.h"
SIZE = 128

im = Image.open(SRC).convert("RGBA")
box = im.getchannel("A").point(lambda a: 255 if a > 8 else 0).getbbox()
im = im.crop(box)
side = max(im.size)
square = Image.new("RGBA", (side, side), (0, 0, 0, 0))
square.paste(im, ((side - im.size[0]) // 2, (side - im.size[1]) // 2))
small = square.convert("RGBa").resize((SIZE, SIZE), Image.LANCZOS).convert("RGBA")
data = small.tobytes()
lines = []
for i in range(0, len(data), 32):
    lines.append("    " + ",".join(str(b) for b in data[i:i + 32]) + ",")
OUT.write_text(
    "#pragma once\n"
    "// Gerado por scripts/generate_cat_icon.py; não editar à mão.\n"
    "// Gatinho do botão \"Me pague um cafezinho!\" (assets/branding/gatinho-cafezinho.png), RGBA 128x128.\n"
    "#include <cstdint>\n"
    "namespace sfm::ui::cat {\n"
    f"inline constexpr int kSize = {SIZE};\n"
    "inline constexpr uint8_t kRgba[] = {\n" + "\n".join(lines) + "\n};\n"
    "} // namespace sfm::ui::cat\n")
print(OUT, len(data))
