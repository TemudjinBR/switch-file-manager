"""Migração real em SD fictício, sem dados/credenciais do proprietário."""

from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]


class MigrationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory()
        cls.exe = Path(cls.build.name) / "migration"
        subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-DHOST_TEST",
                "-pthread",
                "-I" + str(ROOT / "include"),
                *[
                    str(ROOT / p)
                    for p in [
                        "tests/host/migration.cpp",
                        "src/storage/migration.cpp",
                        "tests/host/migration_fsdev.cpp",
                        "src/diagnostics/logger.cpp",
                    ]
                ],
                "-Wl,--wrap=open,--wrap=close",
                "-o",
                str(cls.exe),
            ],
            check=True,
            capture_output=True,
        )

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.base = Path(self.tmp.name)
        self.root = self.base / "sdmc:/switch/SwitchFileManager"
        self.root.mkdir(parents=True)
        self.legacy = self.base / "sdmc:/switch/switch-manager"
        self.spaced = self.base / "sdmc:/switch/Switch File Manager"

    def put(self, path, data):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(data)

    def run_migration(self, *args, code=0):
        r = subprocess.run(
            [str(self.exe), *args],
            cwd=self.base,
            capture_output=True,
            text=True,
            timeout=30,
        )
        self.assertEqual(r.returncode, code, r.stdout + r.stderr)
        return r

    def test_legacy_bundle_and_idempotency(self):
        self.put(self.legacy / "token.txt", b"token-FICTICIO")
        self.put(self.legacy / "drive-account.json", b"conta-A")
        self.put(self.legacy / "favoritos.txt", b"SD")
        self.run_migration()
        self.assertEqual(
            (self.root / "config/token.txt").read_bytes(), b"token-FICTICIO"
        )
        self.assertTrue((self.legacy / "token.txt").exists())
        before = set(self.root.rglob("*"))
        self.run_migration()
        self.assertEqual(
            before,
            set(self.root.rglob("*"))
            - {p for p in self.root.rglob(".session-*") if p not in before},
        )

    def test_no_account_mixture(self):
        self.put(self.legacy / "token.txt", b"conta-A")
        self.put(self.spaced / "google.json", b"conta-B")
        self.run_migration()
        self.assertFalse((self.root / "config/google.json").exists())
        self.assertEqual(
            (self.root / "backups/migration/origin-1/google.json").read_bytes(),
            b"conta-B",
        )

    def test_canonical_wins(self):
        self.put(self.root / "config/token.txt", b"new")
        self.put(self.legacy / "token.txt", b"old")
        self.run_migration()
        self.assertEqual((self.root / "config/token.txt").read_bytes(), b"new")
        self.assertEqual(
            (self.root / "backups/migration/origin-0/token.txt").read_bytes(), b"old"
        )

    def test_spaced_configuration_logs_and_preferences(self):
        self.put(self.spaced / "google.json", b"fixture")
        self.put(self.spaced / "logs/sfm.log.1", b"evidence")
        self.put(self.spaced / "update-settings.json", b"fixture-prefs")
        self.run_migration()
        self.assertEqual((self.root / "config/google.json").read_bytes(), b"fixture")
        self.assertEqual(
            (self.root / "config/update-settings.json").read_bytes(), b"fixture-prefs"
        )
        self.assertEqual(
            (self.root / "backups/migration/origin-1/logs/sfm.log.1").read_bytes(),
            b"evidence",
        )

    def test_flat_canonical_and_hidden_journals(self):
        self.put(self.root / "token.txt.sfm-old-001", b"fixture")
        self.run_migration()
        self.assertEqual(
            (self.root / "config/token.txt.sfm-old-001").read_bytes(), b"fixture"
        )
        self.assertTrue((self.root / "token.txt.sfm-old-001").exists())

    def test_downloads_preserve_whole_area(self):
        self.put(self.legacy / "token.txt", b"A")
        self.put(self.legacy / "downloads/.hidden", b"x")
        self.put(self.legacy / "downloads/job/part.bin", b"partial")
        self.run_migration()
        self.assertEqual(
            (self.root / "downloads/job/part.bin").read_bytes(), b"partial"
        )
        self.assertEqual((self.root / "downloads/.hidden").read_bytes(), b"x")

    def fault_case(self, stage, err):
        self.put(self.legacy / "token.txt", b"fixture" * 9000)
        self.run_migration(stage, str(err), code=1)
        self.assertFalse((self.root / "backups/migration/complete.txt").exists())
        self.assertEqual((self.legacy / "token.txt").read_bytes(), b"fixture" * 9000)
        self.run_migration()
        self.assertEqual(
            (self.root / "config/token.txt").read_bytes(), b"fixture" * 9000
        )

    def test_space_failure_recovers(self):
        self.fault_case("espaco", 28)

    def test_write_failure_recovers(self):
        self.fault_case("gravar-copia", 5)

    def test_sync_failure_recovers(self):
        self.fault_case("sincronizar-copia", 5)

    def test_publication_failure_recovers(self):
        self.fault_case("publicar-copia", 5)

    def test_activation_failure_recovers(self):
        self.fault_case("antes-ativar", 5)

    def test_existing_download_area_is_not_merged(self):
        self.put(self.root / "downloads/area.txt", b"existing-owner")
        self.put(self.legacy / "token.txt", b"fixture")
        self.put(self.legacy / "downloads/area.txt", b"other-owner")
        self.run_migration()
        self.assertEqual(
            (self.root / "downloads/area.txt").read_bytes(), b"existing-owner"
        )
        self.assertEqual(
            (self.root / "backups/migration/origin-0/downloads/area.txt").read_bytes(),
            b"other-owner",
        )

    def test_conflicting_preferences_preserve_both(self):
        self.put(self.root / "config/update-settings.json", b"canonical")
        self.put(self.spaced / "update-settings.json", b"legacy")
        self.run_migration()
        self.assertEqual(
            (self.root / "config/update-settings.json").read_bytes(), b"canonical"
        )
        self.assertEqual(
            (
                self.root / "backups/migration/origin-1/update-settings.json"
            ).read_bytes(),
            b"legacy",
        )

    def test_changed_temporary_is_never_activated(self):
        self.put(self.legacy / "token.txt", b"fixture" * 9000)
        self.run_migration("sincronizar-copia", "5", "crash", code=77)
        temporary = next((self.root / "cache").rglob("*.sfm-migrating-*"))
        temporary.write_bytes(b"corrupt")
        self.run_migration(code=1)
        self.assertFalse((self.root / "config/token.txt").exists())
        self.assertTrue((self.legacy / "token.txt").exists())

    def test_interruption_resumes(self):
        self.put(self.legacy / "token.txt", b"fixture" * 9000)
        self.run_migration("sincronizar-copia", "5", "crash", code=77)
        self.assertFalse((self.root / "config/token.txt").exists())
        self.run_migration()
        self.assertEqual(
            (self.root / "config/token.txt").read_bytes(), b"fixture" * 9000
        )

    def test_symlink_fails_without_reading_secret(self):
        self.legacy.mkdir()
        (self.legacy / "token.txt").symlink_to("/etc/passwd")
        r = self.run_migration(code=1)
        self.assertIn("link-ou-tipo", r.stdout)
        self.assertFalse((self.root / "config/token.txt").exists())

    def test_changed_source_after_interruption_uses_new_coherent_generation(self):
        self.put(self.legacy / "token.txt", b"account-A")
        self.put(self.legacy / "drive-account.json", b"account-A")
        self.run_migration("antes-ativar", "5", "crash", code=77)
        self.put(self.legacy / "token.txt", b"account-B")
        self.put(self.legacy / "drive-account.json", b"account-B")
        self.run_migration()
        self.assertEqual((self.root / "config/token.txt").read_bytes(), b"account-B")
        self.assertEqual(
            (self.root / "config/drive-account.json").read_bytes(), b"account-B"
        )

    def test_config_directory_swap_recovers_before_and_after_publication(self):
        self.put(self.root / "config/logging.conf", b"private_paths=1")
        self.put(self.root / "config/favoritos.txt", b"canonical-fav")
        self.put(self.legacy / "token.txt", b"account-A")
        self.put(self.legacy / "drive-account.json", b"account-A")
        self.run_migration("config-reservada", "5", "crash", code=77)
        self.assertFalse((self.root / "config").exists())
        self.run_migration("config-publicada", "5", "crash", code=77)
        self.run_migration()
        self.assertEqual((self.root / "config/token.txt").read_bytes(), b"account-A")
        self.assertEqual(
            (self.root / "config/favoritos.txt").read_bytes(), b"canonical-fav"
        )

    def test_retire_recognized_legacy_main_after_verified_backup(self):
        from test_updater import nro

        self.put(self.root / "SwitchFileManager.nro", nro())
        self.put(self.spaced / "SwitchFileManager.nro", nro("1.0.0"))
        self.run_migration("retire")
        self.assertFalse((self.spaced / "SwitchFileManager.nro").exists())
        self.assertEqual(
            next(self.spaced.glob("*.sfm-preserved-*")).read_bytes(), nro("1.0.0")
        )
        self.assertEqual(
            next((self.root / "backups/installations").glob("*.saved")).read_bytes(),
            nro("1.0.0"),
        )
        self.run_migration("retire")

    def test_running_legacy_nro_is_not_moved(self):
        from test_updater import nro

        self.put(self.spaced / "SwitchFileManager.nro", nro())
        self.run_migration(
            "retire", "sdmc:/switch/Switch File Manager/SwitchFileManager.nro", code=1
        )
        self.assertEqual((self.spaced / "SwitchFileManager.nro").read_bytes(), nro())

    def test_mid_file_crash_validates_prefix_and_resumes(self):
        data = b"fixture-data" * 10000
        self.put(self.legacy / "token.txt", data)
        self.run_migration("copia-meio", "5", "crash", code=77)
        temporary = next((self.root / "cache").rglob("*.sfm-migrating-*"))
        self.assertGreater(temporary.stat().st_size, 0)
        self.assertLess(temporary.stat().st_size, len(data))
        self.run_migration()
        self.assertEqual((self.root / "config/token.txt").read_bytes(), data)

    def test_partial_writes_produce_identical_published_bytes(self):
        data = b"fixture-data" * 1000
        self.put(self.legacy / "token.txt", data)
        self.run_migration("escrita-parcial")
        self.assertEqual((self.root / "config/token.txt").read_bytes(), data)

    def test_progress_has_honest_indeterminate_and_measured_phases(self):
        self.put(self.legacy/'token.txt',b'fixture')
        result=self.run_migration('phases');self.assertIn('Localizando dados e inventariando arquivos|0|0',result.stdout)
        self.assertIn('Migração concluída|1|1',result.stdout)
        measured=[line.split('|') for line in result.stdout.splitlines() if line.count('|')==2]
        self.assertTrue(any(int(total)>0 and name=='Copiando e conferindo arquivos' for name,done,total in measured))
        self.assertTrue(all(0<=int(done)<=int(total) for name,done,total in measured))

    def test_failed_progress_never_reports_success(self):
        self.put(self.legacy/'token.txt',b'fixture');result=self.run_migration('phases-fail',code=1)
        self.assertIn('Migração suspensa',result.stdout);self.assertNotIn('Migração concluída',result.stdout)
