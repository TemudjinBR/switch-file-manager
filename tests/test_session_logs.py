"""Sessões/segredos/rotação reais em diretórios temporários, sem logs do proprietário."""

from pathlib import Path
import os
import re
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class SessionLogTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-session-build-")
        cls.binary = Path(cls.build.name) / "log"
        subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O2",
                "-pthread",
                "-DHOST_TEST",
                "-I" + str(ROOT / "include"),
                str(ROOT / "tests/host/session_logs.cpp"),
                str(ROOT / "src/diagnostics/logger.cpp"),
                "-o",
                str(cls.binary),
            ],
            check=True,
            capture_output=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix="sfm-session-data-")
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        (self.root / "sdmc:").mkdir()

    def run_case(self, mode, expected=0):
        p = subprocess.run(
            [str(self.binary), mode], cwd=self.root, capture_output=True, text=True
        )
        self.assertEqual(p.returncode, expected, p.stderr)
        return p

    def logs(self):
        return "\n".join(
            p.read_text()
            for p in sorted((self.root / "sdmc:").rglob("*"))
            if p.is_file() and (".log" in p.name)
        )

    def test_complete_long_message_is_not_cut(self):
        self.run_case("long")
        self.assertIn("L" * 12000 + "FIM-INTEGRO", self.logs())

    def test_identical_events_keep_first_and_final_count(self):
        self.run_case("repeat")
        text = self.logs()
        self.assertLess(text.count("etapa=arquivo-ausente"), 10)
        self.assertIn("suprimidos=99", text)

    def test_different_io_errors_are_not_merged(self):
        self.run_case("distinct")
        text = self.logs()
        for i in range(4):
            self.assertIn("fixture-" + str(i), text)

    def test_secrets_are_masked(self):
        self.run_case("secrets")
        text = self.logs()
        for secret in (
            "segredo-ficticio-XYZ",
            "CLIENTE-SECRETO",
            "ACESSO-PRIVADO",
            "privado@example.test",
        ):
            self.assertNotIn(secret, text)

    def test_normal_sessions_have_unique_ids_start_end_and_duration(self):
        self.run_case("normal")
        self.run_case("normal")
        text = self.logs()
        self.assertEqual(text.count("sessao-inicio"), 2)
        self.assertEqual(text.count("sessao-fim"), 2)
        ids = set(re.findall(r"sid=([A-Za-z0-9-]+)", text))
        self.assertEqual(len(ids), 2)
        self.assertIn("duracao_ms=", text)
        self.assertIn("SFM_BUILD:v0.10.17-ficticio", text)

    def test_abrupt_session_is_reported_recovered_without_rewriting_history(self):
        self.run_case("crash", 77)
        before = self.logs()
        self.run_case("normal")
        text = self.logs()
        self.assertIn(before, text)
        self.assertIn("recuperacao=1", text)

    def test_rotation_preserves_all_old_evidence(self):
        self.run_case("rotate")
        text = self.logs()
        for i in range(12):
            self.assertIn("indice=" + str(i) + "x", text)

    def test_unknown_timezone_and_invalid_clock_are_explicit(self):
        self.run_case("unknown")
        self.assertIn("fuso-nao-identificado", self.logs())
        self.run_case("invalid")
        self.assertIn("relogio-invalido", self.logs())

    def test_actual_offset_is_used_instead_of_assuming_brasilia(self):
        self.run_case("offset")
        self.assertIn("offset=+01:00", self.logs())
        self.assertNotIn("offset=-03:00", self.logs())

    def test_concurrent_events_keep_session_and_record_boundaries(self):
        self.run_case("parallel")
        text = self.logs()
        rows = [l for l in text.splitlines() if "[THREAD]" in l]
        self.assertEqual(len(rows), 120)
        self.assertTrue(all("sid=" in line and "[INFO]" in line for line in rows))

    def test_periodic_summary_flushes_without_new_repeated_event(self):
        result=self.run_case('periodic')
        self.assertIn('suprimidos-antes-do-fim=5',result.stdout)
        self.assertEqual(sum(map(int,re.findall(r'suprimidos=(\d+)',self.logs()))),5)

    def test_io_failure_is_reported_and_later_write_can_recover(self):
        self.run_case("io-fail")
        self.assertIn("logger voltou", self.logs())

    def test_private_personal_path_is_masked(self):
        self.run_case("private")
        self.assertNotIn("Nome privado", self.logs())
        self.assertIn("[privado:", self.logs())

    def test_configurable_rotation_and_safe_total_budget(self):
        config = self.root / "sdmc:/switch/SwitchFileManager/config"
        config.mkdir(parents=True)
        (config / "logging.conf").write_text(
            "rotation_bytes=4096\nactive_files=1\ntotal_bytes=4096\nrepeat_ms=60000\n"
        )
        self.run_case("rotate", 3)
        text = self.logs()
        self.assertIn("Inicio v0.10.17", text)
        self.assertLessEqual(
            sum(
                p.stat().st_size
                for p in (self.root / "sdmc:").rglob("*")
                if p.is_file() and ".log" in p.name
            ),
            4096,
        )

    def test_session_snapshot_has_real_version_build_timestamps_and_id(self):
        self.run_case('session-info');self.assertIn('SFM_BUILD:v0.10.17-ficticio',self.logs())
