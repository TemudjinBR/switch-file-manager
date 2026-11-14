"""Relatório compartilhável só é produzido com evidência de testes e hashes válidos."""

from pathlib import Path
import hashlib
import json
import os
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
from ci_report import report


class CIReportTests(unittest.TestCase):
    def fixture(self, root, log="Ran 3 tests in 1.234s\n\nOK\n"):
        commit = subprocess.check_output(
            ["git", "rev-parse", "HEAD"], cwd=ROOT, text=True
        ).strip()
        (root / "tests.log").write_text(log)
        (root / "update.json").write_text(
            json.dumps(
                {"version": "0.10.21", "build": "fixture-build", "commit": commit}
            )
        )
        for name in [
            "SwitchFileManager.nro",
            "SfmUpdateHelper.nro",
            "SwitchFileManager-v0.10.21.zip",
        ]:
            data = ("dados fictícios: " + name).encode()
            (root / name).write_bytes(data)
            (root / (name + ".sha256")).write_text(
                hashlib.sha256(data).hexdigest() + "  " + name + "\n"
            )
        return root / "out.txt"

    def test_report_records_real_checksums_run_link_and_hardware_limits(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            target = self.fixture(root)
            (root / "event.json").write_text(
                json.dumps({"pull_request": {"number": 9}})
            )
            commit = json.loads((root / "update.json").read_text())["commit"]
            with patch(
                "ci_report.subprocess.check_output",
                side_effect=[commit + "\n", "src/ui/operation_panel.cpp\n"],
            ), patch.dict(
                os.environ,
                {
                    "GITHUB_RUN_ID": "12345",
                    "GITHUB_EVENT_PATH": str(root / "event.json"),
                },
            ):
                report(root / "tests.log", target, root)
            text = target.read_text()
            self.assertIn("/actions/runs/12345", text)
            self.assertIn("/pull/9", text)
            self.assertIn("zero falhas e zero dispensas", text)
            self.assertIn("MACRO 59 — ÍNDICE E INICIALIZAÇÃO", text)
            self.assertIn("6/ordenação: AGUARDANDO NOVA HOMOLOGAÇÃO", text)
            self.assertIn("19/FTP: APROVADO pelo proprietário em build anterior", text)
            self.assertIn(
                hashlib.sha256(
                    (root / "SwitchFileManager.nro").read_bytes()
                ).hexdigest(),
                text,
            )
            self.assertNotIn("fixture-secret", text)

    def test_skips_failures_or_empty_suite_cannot_be_reported_as_pass(self):
        for log in [
            "Ran 3 tests in 1.0s\nOK (skipped=1)\n",
            "Ran 3 tests in 1.0s\nFAILED (failures=1)\n",
            "Ran 0 tests in 0.0s\nOK\n",
        ]:
            with self.subTest(log=log), tempfile.TemporaryDirectory() as directory:
                root = Path(directory)
                target = self.fixture(root, log)
                with self.assertRaises(ValueError):
                    report(root / "tests.log", target, root)
                self.assertFalse(target.exists())

    def test_mismatched_artifact_hash_preserves_absence_of_report(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            target = self.fixture(root)
            (root / "SwitchFileManager.nro").write_bytes(b"alterado")
            commit = json.loads((root / "update.json").read_text())["commit"]
            with patch(
                "ci_report.subprocess.check_output",
                side_effect=[commit + "\n", "src/ui/operation_panel.cpp\n"],
            ), self.assertRaises(ValueError):
                report(root / "tests.log", target, root)
            self.assertFalse(target.exists())
