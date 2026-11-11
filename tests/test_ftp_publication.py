"""Protocolo FTP real e pós-condições da publicação; somente dados fictícios."""

from pathlib import Path
from contextlib import contextmanager
import ftplib
import hashlib
import io
import os
import select
import subprocess
import tempfile
import unittest
from urllib.parse import urlsplit

ROOT = Path(__file__).resolve().parents[1]
NAME = "APOSTILA - Botânica.pdf"
PAYLOAD = (bytes(range(251)) * ((44678682 // 251) + 1))[:44678682]


class FtpPublicationTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix="sfm-ftp-publication-build-")
        cls.binary = Path(cls.build.name) / "ftp"
        sources = [
            "tests/host/ftp.cpp",
            "tests/host/ftp_storage_faults.cpp",
            "src/network/wifi_transfer.cpp",
            "src/network/socket_runtime.cpp",
            "src/diagnostics/logger.cpp",
        ]
        result = subprocess.run(
            [
                "g++",
                "-std=c++17",
                "-O2",
                "-pthread",
                "-DHOST_TEST",
                "-I" + str(ROOT / "include"),
                "-I" + str(ROOT / "tests/stubs"),
                *[str(ROOT / p) for p in sources],
                "-Wl,--wrap=syscall,--wrap=open,--wrap=fstat,--wrap=stat,--wrap=lstat,--wrap=read,--wrap=close",
                "-o",
                str(cls.binary),
            ],
            capture_output=True,
            text=True,
        )
        if result.returncode:
            raise RuntimeError(result.stderr)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix="sfm-ftp-publication-data-")
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.folder = self.root / "sdmc:/TEMPORARIO"
        self.folder.mkdir(parents=True)

    @contextmanager
    def server(self, fault="", stage=""):
        env = dict(os.environ, SFM_FTP_STORAGE_FAULT=fault,SFM_TEST_ACTIVE_NRO="1")
        p = subprocess.Popen(
            [str(self.binary), *([stage] if stage else [])],
            cwd=self.root,
            env=env,
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
        )
        try:
            self.assertTrue(select.select([p.stdout], [], [], 10)[0])
            url = urlsplit(p.stdout.readline().strip())
            self.assertIsNotNone(url.port)
            yield url
        finally:
            try:
                out, err = p.communicate("stop\n", timeout=15)
            except subprocess.TimeoutExpired:
                p.kill()
                p.communicate()
                self.fail("FTP não encerrou")
            self.assertEqual(p.returncode, 0, err)

    @contextmanager
    def connect(self, url):
        ftp = ftplib.FTP()
        ftp.connect(url.hostname, url.port, timeout=30)
        ftp.login()
        ftp.cwd("/TEMPORARIO")
        try:
            yield ftp
        finally:
            ftp.close()

    def test_ftp_blocks_active_nros_ancestors_and_private_credentials(self):
        active=self.root/'sdmc:/switch/SwitchFileManager';(active/'config').mkdir(parents=True)
        (active/'SwitchFileManager.nro').write_bytes(b'active-ficticio');(active/'SfmUpdateHelper.nro').write_bytes(b'helper-ficticio');(active/'config/token.txt').write_bytes(b'token-ficticio')
        with self.server() as url,self.connect(url) as ftp:
            for path in ['/switch/SwitchFileManager/SwitchFileManager.nro','/switch/SwitchFileManager/SfmUpdateHelper.nro','/switch/SwitchFileManager/config/token.txt','/SWITCH/switchfilemanager/SwitchFileManager.NRO']:
                with self.assertRaises(ftplib.error_perm):ftp.storbinary('STOR '+path,io.BytesIO(b'replace'))
                with self.assertRaises(ftplib.error_perm):ftp.delete(path)
            with self.assertRaises(ftplib.error_perm):ftp.rename('/switch/SwitchFileManager','/moved-app')
            with self.assertRaises(ftplib.error_perm):ftp.retrbinary('RETR /switch/SwitchFileManager/config/token.txt',lambda _:None)
        self.assertEqual((active/'SwitchFileManager.nro').read_bytes(),b'active-ficticio');self.assertEqual((active/'config/token.txt').read_bytes(),b'token-ficticio')

    def test_real_43_mib_new_and_overwrite_are_visible_listed_retrievable_and_persistent(
        self,
    ):
        target = self.folder / NAME
        with self.server() as url:
            for previous in (None, PAYLOAD[::-1]):
                if previous is not None:
                    target.write_bytes(previous)
                with self.connect(url) as ftp:
                    self.assertEqual(ftp.pwd(), "/TEMPORARIO")
                    ftp.voidcmd("ALLO " + str(len(PAYLOAD)))
                    self.assertTrue(
                        ftp.storbinary(
                            "STOR " + NAME, io.BytesIO(PAYLOAD), blocksize=131072
                        ).startswith("226")
                    )
                    self.assertIn(NAME, ftp.nlst())
                    rows = []
                    ftp.retrlines("LIST", rows.append)
                    self.assertTrue(any(NAME in row for row in rows))
                    self.assertEqual(dict(ftp.mlsd())[NAME]["size"], str(len(PAYLOAD)))
                    received = hashlib.sha256()
                    ftp.retrbinary("RETR " + NAME, received.update, blocksize=131072)
                    self.assertEqual(
                        received.hexdigest(), hashlib.sha256(PAYLOAD).hexdigest()
                    )
                    self.assertEqual(target.read_bytes(), PAYLOAD)
                if previous is not None:
                    self.assertEqual(
                        Path(str(target) + ".sfm-backup").read_bytes(), previous
                    )
        with self.server() as url, self.connect(url) as ftp:
            self.assertEqual(ftp.size(NAME), len(PAYLOAD))
            self.assertIn(NAME, ftp.nlst())

    def test_rename_success_without_publication_cannot_send_226(self):
        for previous in (None, b"original"):
            with self.subTest(previous=previous), self.server(
                "rename-noop"
            ) as url, self.connect(url) as ftp:
                target = self.folder / NAME
                if previous is not None:
                    target.write_bytes(previous)
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary("STOR " + NAME, io.BytesIO(b"novo-ficticio"))
                self.assertEqual(
                    Path(str(target) + ".sfm-part").read_bytes(), b"novo-ficticio"
                )
                if previous is not None:
                    self.assertIn(
                        previous,
                        [p.read_bytes() for p in self.folder.iterdir() if p.is_file()],
                    )
            # Somente fixtures criadas por este teste; a produção nunca faz essa limpeza.
            for p in self.folder.iterdir():
                p.unlink()

    def test_wrong_size_or_hash_after_rename_cannot_send_226(self):
        for fault in ("rename-short", "rename-corrupt"):
            with self.subTest(fault=fault), self.server(fault) as url, self.connect(
                url
            ) as ftp:
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary(
                        "STOR " + fault + ".bin", io.BytesIO(b"conteudo-ficticio")
                    )

    def test_backup_must_be_verified_before_replacing_destination(self):
        for fault in ("backup-noop", "backup-corrupt", "backup-error"):
            with self.subTest(fault=fault), self.server(fault) as url, self.connect(
                url
            ) as ftp:
                target = self.folder / (fault + ".bin")
                target.write_bytes(b"original-ficticio")
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary("STOR " + target.name, io.BytesIO(b"novo"))
                self.assertEqual(Path(str(target) + ".sfm-part").read_bytes(), b"novo")

    def test_verification_open_stat_read_close_and_path_failures_do_not_claim_success(
        self,
    ):
        for fault in (
            "post-open",
            "post-fstat",
            "post-read",
            "post-close",
            "path-hidden",
        ):
            with self.subTest(fault=fault), self.server(fault) as url, self.connect(
                url
            ) as ftp:
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary("STOR " + fault + ".bin", io.BytesIO(b"fixture"))

    def test_flush_sync_close_and_rename_failures_keep_previous_bytes(self):
        for stage in (
            "flush-upload",
            "sincronizar-upload",
            "fechar-upload",
            "renomear-upload",
        ):
            with self.subTest(stage=stage), self.server(
                stage=stage
            ) as url, self.connect(url) as ftp:
                target = self.folder / (stage + ".bin")
                target.write_bytes(b"original")
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary("STOR " + target.name, io.BytesIO(b"novo"))
                self.assertIn(
                    b"original",
                    [p.read_bytes() for p in self.folder.iterdir() if p.is_file()],
                )
                self.assertEqual(Path(str(target) + ".sfm-part").read_bytes(), b"novo")

    def test_rename_error_preserves_received_and_previous_files(self):
        target = self.folder / "rename-error.bin"
        target.write_bytes(b"original")
        with self.server("rename-error") as url, self.connect(url) as ftp:
            with self.assertRaises(ftplib.error_temp) as error:
                ftp.storbinary("STOR " + target.name, io.BytesIO(b"novo"))
            self.assertIn("publicar-upload", str(error.exception))
            self.assertEqual(Path(str(target) + ".sfm-part").read_bytes(), b"novo")
            self.assertEqual(
                Path(str(target) + ".sfm-backup").read_bytes(), b"original"
            )

    def test_reconnect_after_unconfirmed_publication_can_inspect_preserved_data(self):
        target = self.folder / "reconnect.bin"
        target.write_bytes(b"original")
        with self.server("post-read") as url:
            with self.connect(url) as ftp:
                with self.assertRaises(ftplib.error_temp):
                    ftp.storbinary("STOR " + target.name, io.BytesIO(b"novo"))
            with self.connect(url) as ftp:
                self.assertIn(target.name, ftp.nlst())
                got = io.BytesIO()
                ftp.retrbinary("RETR " + target.name, got.write)
                self.assertEqual(got.getvalue(), b"novo")
                self.assertEqual(
                    Path(str(target) + ".sfm-backup").read_bytes(), b"original"
                )

    def test_preexisting_backup_is_never_replaced(self):
        target = self.folder / "backup.bin"
        target.write_bytes(b"anterior")
        backup = Path(str(target) + ".sfm-backup")
        backup.write_bytes(b"backup-antigo")
        with self.server() as url, self.connect(url) as ftp:
            self.assertTrue(
                ftp.storbinary("STOR " + target.name, io.BytesIO(b"novo")).startswith(
                    "226"
                )
            )
        self.assertEqual(backup.read_bytes(), b"backup-antigo")
        self.assertEqual(Path(str(backup) + ".1").read_bytes(), b"anterior")

    def test_empty_file_is_published_and_verified(self):
        with self.server() as url, self.connect(url) as ftp:
            self.assertTrue(
                ftp.storbinary("STOR vazio.bin", io.BytesIO(b"")).startswith("226")
            )
            self.assertEqual(ftp.size("vazio.bin"), 0)
            self.assertIn("vazio.bin", ftp.nlst())
        self.assertEqual((self.folder / "vazio.bin").read_bytes(), b"")

    def test_announced_size_mismatch_keeps_partial_and_previous_destination(self):
        target = self.folder / "tamanho.bin"
        target.write_bytes(b"anterior")
        with self.server() as url, self.connect(url) as ftp:
            ftp.voidcmd("ALLO 100")
            with self.assertRaises(ftplib.error_temp) as error:
                ftp.storbinary("STOR tamanho.bin", io.BytesIO(b"novo"))
            self.assertTrue(str(error.exception).startswith("426"))
        self.assertEqual(target.read_bytes(), b"anterior")
        self.assertEqual(Path(str(target) + ".sfm-part").read_bytes(), b"novo")

    def test_later_rename_and_delete_commands_are_audited_after_success(self):
        with self.server() as url, self.connect(url) as ftp:
            self.assertTrue(
                ftp.storbinary("STOR trilha.bin", io.BytesIO(b"fixture")).startswith(
                    "226"
                )
            )
            ftp.rename("trilha.bin", "movido.bin")
            ftp.delete("movido.bin")
            ftp.nlst()
        log = (self.root / "sdmc:/switch/SwitchFileManager/logs/sfm.log").read_text()
        self.assertIn("ALTERACAO_FTP comando=RNTO codigo=250", log)
        self.assertIn("ALTERACAO_FTP comando=DELE codigo=250", log)
        self.assertIn("real=sdmc:/[privado:", log)
        self.assertNotIn("sdmc:/TEMPORARIO/movido.bin",log)
        self.assertFalse((self.folder / "trilha.bin").exists())
        self.assertFalse((self.folder / "movido.bin").exists())

    def test_physical_contract_015_keeps_16_approved_2_failed_7_not_tested(self):
        import json
        from collections import Counter

        report = json.loads(
            (ROOT / "docs/validacao/contrato-25-0.10.15.json").read_text()
        )
        states = {item["id"]: item["estado"] for item in report["resultados"]}
        self.assertEqual(
            Counter(states.values()), {"aprovado": 16, "falhou": 2, "nao_testado": 7}
        )
        self.assertEqual({i for i, s in states.items() if s == "falhou"}, {6, 19})
        self.assertEqual(
            {i for i, s in states.items() if s == "nao_testado"},
            {16, 20, 21, 22, 23, 24, 25},
        )

    def test_read_eintr_is_retried_during_verification(self):
        with self.server("read-eintr") as url, self.connect(url) as ftp:
            self.assertTrue(
                ftp.storbinary("STOR eintr.bin", io.BytesIO(b"fixture")).startswith(
                    "226"
                )
            )
            self.assertEqual((self.folder / "eintr.bin").read_bytes(), b"fixture")

    def test_success_diagnostic_distinguishes_publication_from_received_bytes(self):
        with self.server() as url, self.connect(url) as ftp:
            self.assertTrue(
                ftp.storbinary("STOR diag.bin", io.BytesIO(b"fixture")).startswith(
                    "226"
                )
            )
            self.assertIn("diag.bin", ftp.nlst())
        log = (self.root / "sdmc:/switch/SwitchFileManager/logs/sfm.log").read_text()
        for evidence in (
            "real=sdmc:/[privado:",
            "recebidos=7",
            "publicados=7",
            "integridade=SHA256-ok",
            "codigo=226",
            "parcial=ausente",
            "origem=",
            "resposta=enviada",
        ):
            self.assertIn(evidence, log)
