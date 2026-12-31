"""Audita todos os pontos de UI com fontes e renderer reais do host."""

from pathlib import Path
from collections import Counter
import json
import struct
import subprocess
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from menu_inventory import inventory, markdown


class DialogInventoryTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-dialog-audit-")
        cls.binary = Path(cls.build.name) / "dialog"
        subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O2",
                "-DHOST_TEST",
                "-I" + str(ROOT / "include"),
                "-I" + str(ROOT / "third_party/stb"),
                str(ROOT / "tests/host/dialog_audit.cpp"),
                str(ROOT / "src/ui/renderer.cpp"),
                str(ROOT / "src/ui/dialog.cpp"),
                "-o",
                str(cls.binary),
            ],
            check=True,
            capture_output=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def run_dialogs(self, cases):
        def text(value):
            value = value.encode("utf-8")
            return struct.pack("<I", len(value)) + value

        payload = struct.pack("<I", len(cases))
        for title, body, options in cases:
            payload += (
                text(title)
                + text(body)
                + struct.pack("<I", len(options))
                + b"".join(map(text, options))
            )
        with tempfile.TemporaryDirectory() as directory:
            data = Path(directory) / "menus.bin"
            data.write_bytes(payload)
            result = subprocess.run(
                [
                    str(self.binary),
                    "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
                    str(data),
                ],
                capture_output=True,
                text=True,
                check=True,
                timeout=30,
            )
            self.assertIn("textos integrais", result.stdout)
            return result.stdout

    def test_all_source_call_sites_and_dynamic_long_names_are_lossless(self):
        entries = inventory()
        self.assertGreater(len(entries), 150)
        kinds = Counter(e["tipo"] for e in entries)
        self.assertGreater(kinds["modal"], 35)
        self.assertGreater(kinds["message"], 40)
        dynamic = "Árvore e arquivo com espaços 日本語 ação " * 10
        cases = []
        for entry in entries:
            title = (
                "".join(entry["textos_estaticos"][:1])
                or "Título dinâmico " + entry["funcao"]
            )
            body = (
                "\n".join(entry["textos_estaticos"]) + "\nFixture dinâmica: " + dynamic
            )
            options = entry["opcoes_estaticas"] or ["Voltar", "Detalhes de " + dynamic]
            cases.append((title, body, options))
        self.run_dialogs(cases)

    def test_long_error_notes_utf8_crlf_and_long_single_option(self):
        cases = [
            (
                "Erro Drive",
                "SD: etapa=examinar-descritor-parcial; errno=13\r\n"
                + "Caminho técnico: sdmc:/switch/switch-manager/downloads/fixture/partial-0\n"
                + ("Dados preservados; ação segura, sem credenciais. " * 60),
                ["OK"],
            ),
            (
                "Título longo: " + "ação 日本語 " * 50,
                "Notas da versão\r\n" + ("Melhorias reais, UTF-8 e espaços. " * 200),
                ["Voltar"],
            ),
            (
                "Opções longas",
                "Escolha uma tarefa preservada.",
                ["Cancelar", "Pasta " + ("Árvore com espaços " * 100)],
            ),
            (
                "Nenhuma nota",
                "Nenhuma nota disponível para esta versão/consulta",
                ["Voltar"],
            ),
        ]
        self.run_dialogs(cases)

    def test_inventory_is_current_and_covers_required_sections(self):
        entries = inventory()
        stored = json.loads((ROOT / "docs/validacao/inventario-menus.json").read_text())
        self.assertEqual(stored, entries)
        self.assertEqual(
            (ROOT / "docs/INVENTARIO_MENUS.md").read_text(), markdown(entries)
        )
        functions = {e["funcao"] for e in entries}
        for name in [
            "requestExit",
            "transferQueueMenu",
            "favMenu",
            "doExtract7z",
            "askArchivePassword",
            "systemMenu",
            "sortMenu",
            "selectionMenu",
            "updatesMenu",
            "downloadsMenu",
            "wifiMenu",
            "buildMenu",
            "OperationPanel::draw",
            "Guide::draw",
        ]:
            self.assertIn(name, functions)

    def test_physical_98_contract_counts_and_waivers_remain_unchanged(self):
        report = json.loads((ROOT / "docs/validacao/contrato-98.json").read_text())
        states = report["testes"]
        self.assertEqual(set(states), {str(i) for i in range(1, 99)})
        self.assertEqual(
            Counter(states.values()),
            Counter(
                {
                    "aprovado": 81,
                    "falhou": 10,
                    "bloqueado": 1,
                    "não executado": 4,
                    "dispensado": 2,
                }
            ),
        )
        self.assertEqual(
            {int(k) for k, v in states.items() if v == "falhou"},
            {26, 35, 37, 38, 48, 53, 56, 69, 75, 76},
        )
        self.assertEqual(
            [states[str(i)] for i in [83, 95]], ["dispensado", "dispensado"]
        )
        self.assertEqual(states["5"], "aprovado")
