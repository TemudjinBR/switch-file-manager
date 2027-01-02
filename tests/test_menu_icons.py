"""Ícones próprios: todo valor de Icon tem arte, e a arte gerada está em dia."""
from pathlib import Path
import re
import struct
import unittest
import zlib

ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "include/ui/menu_icons.h"
# Desenhados à parte no renderer: gatinho (imagem própria), estrela e loja.
SPECIAL = {"Cat", "Star", "Store"}


class MenuIconTests(unittest.TestCase):
    def test_every_icon_has_own_art(self):
        enum = re.search(r"enum class Icon \{(.*?)\}", (ROOT / "include/ui/renderer.h").read_text(), re.S).group(1)
        names = set(re.findall(r"\w+", enum))
        art = set(re.findall(r"\{Icon::(\w+), k\1Palette, k\1Pixels\}", HEADER.read_text()))
        self.assertEqual(names - SPECIAL, art)
        self.assertEqual(len(art), len(list((ROOT / "assets/icons").glob("*.png"))))

    def test_source_art_is_square_and_transparent(self):
        # Só biblioteca padrão: o contêiner de build não tem Pillow e o CI não aceita teste pulado.
        for path in sorted((ROOT / "assets/icons").glob("*.png")):
            with self.subTest(path.name):
                data = path.read_bytes()
                self.assertEqual(data[:8], b"\x89PNG\r\n\x1a\n")
                chunks, at = [], 8
                while at < len(data):
                    size = struct.unpack(">I", data[at:at + 4])[0]
                    chunks.append((data[at + 4:at + 8], data[at + 8:at + 8 + size]))
                    at += size + 12
                # 256x256, 8 bits, RGBA (tipo 6), sem entrelaçamento.
                self.assertEqual(struct.unpack(">IIBBBBB", chunks[0][1]), (256, 256, 8, 6, 0, 0, 0))
                pixels = zlib.decompress(b"".join(body for kind, body in chunks if kind == b"IDAT"))
                # Byte 0 é o filtro da linha; no primeiro pixel todo filtro devolve o valor cru.
                self.assertEqual(pixels[4], 0, "canto precisa ser transparente")


if __name__ == "__main__":
    unittest.main()
