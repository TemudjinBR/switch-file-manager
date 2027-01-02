"""Ícones próprios: todo valor de Icon tem arte, e a arte gerada está em dia."""
from pathlib import Path
import importlib.util
import re
import unittest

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

    @unittest.skipUnless(importlib.util.find_spec("PIL"), "Pillow ausente")
    def test_source_art_is_square_and_transparent(self):
        from PIL import Image
        for path in sorted((ROOT / "assets/icons").glob("*.png")):
            with self.subTest(path.name), Image.open(path) as image:
                self.assertEqual((image.size, image.mode), ((256, 256), "RGBA"))
                self.assertEqual(image.getpixel((0, 0))[3], 0)


if __name__ == "__main__":
    unittest.main()
