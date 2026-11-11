"""Política de entrada e descrições com renderer real; não simula um Switch físico."""

from pathlib import Path
import subprocess
import tempfile
import unittest
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from menu_inventory import inventory


class UXTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp = tempfile.TemporaryDirectory(prefix="sfm-ux-")
        cls.binary = Path(cls.tmp.name) / "ux"
        files = ["tests/host/ux.cpp", "src/ui/dialog.cpp", "src/ui/renderer.cpp", "src/ui/guide.cpp", "src/ui/operation_panel.cpp", "src/ui/splash_view.cpp"]
        r = subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O2",
                "-DHOST_TEST",
                "-I" + str(ROOT / "include"),
                "-I" + str(ROOT / "third_party/stb"),
                *[str(ROOT / p) for p in files],
                "-o",
                str(cls.binary),
            ],
            capture_output=True,
            text=True,
        )
        if r.returncode:
            raise RuntimeError(r.stderr)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def run_mode(self, mode, data=""):
        p = subprocess.run(
            [str(self.binary), mode],
            input=data,
            capture_output=True,
            text=True,
            timeout=20,
        )
        self.assertEqual(p.returncode, 0, p.stderr)
        return p.stdout

    def test_both_sticks_deadzone_priority_and_timed_repeat(self):
        self.run_mode("directions")

    def test_actions_and_focused_description_visible_before_long_status(self):
        self.run_mode("layout")

    def test_context_catalog_fits_without_cutting_relevant_options(self):
        cases = []
        for entry in inventory():
            for option in entry["opcoes_estaticas"]:
                if option and len(option) > 3:
                    cases.append((entry["funcao"], option))
        data = "".join(
            title + "\t" + label.replace("\n", " ") + "\n" for title, label in cases
        )
        rows = self.run_mode("catalog", data).splitlines()
        self.assertEqual(len(rows), len(cases))
        relevant = [
            "Sair do aplicativo",
            "Excluir",
            "Limpar favoritos",
            "Verificar atualizações",
            "Canal de atualização",
            "Histórico e novidades",
            "Gerenciar download e instalação",
            "Servidor FTP",
            "Google Drive",
            "Fila local",
            "Compactar em ZIP",
            "Selecionar tudo",
        ]
        descriptions = self.run_mode(
            "catalog", "".join("menu\t" + s + "\n" for s in relevant)
        ).splitlines()
        self.assertTrue(
            all("Mostra as opções desta função" not in d for d in descriptions)
        )

    def test_guide_is_internal_and_does_not_announce_unified_queue_or_resumable_upload(
        self,
    ):
        text = self.run_mode("guide")
        self.assertIn("Não há promessa de retomada de upload", text)
        self.assertIn("FTP e uploads não fazem parte", text)

    def test_context_font_and_real_palette_contrast_on_focus_and_panels(self):
        self.run_mode("contrast")

    def test_structured_help_cards_touch_back_and_all_pages_preserve_content(self):
        self.run_mode("guide-cards")

    def test_operation_scenarios_paginate_without_truncation_or_fake_percent(self):
        self.run_mode("operation-pages")

    def test_compact_drive_copy_and_optional_cancel_use_measured_card(self):
        self.run_mode("compact-loading")

    def test_indeterminate_animation_changes_only_discrete_activity_indicator(self):
        self.run_mode("activity")

    def test_known_unknown_and_variable_height_controls_never_overlap(self):
        self.run_mode("controls-geometry")

    def test_splash_uses_exact_native_icon_no_confirmation_or_fake_percent(self):
        self.run_mode("splash")
