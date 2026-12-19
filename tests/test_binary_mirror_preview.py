from pathlib import Path
import hashlib
import json
import sys
import tempfile
import unittest
from unittest.mock import patch
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "qa"))
from binary_mirror_preview import inspect, destination_repo, SOURCE_REPOSITORY  # noqa: E402

VERSION = "1.2.3"
TAG = "v" + VERSION
DESTINATION = "TemudjinBR/switch-file-manager-binaries"
SOURCE_BASE = f"https://github.com/{SOURCE_REPOSITORY}/releases/download/{TAG}/"
APP = "SwitchFileManager.nro"
HELPER = "SfmUpdateHelper.nro"
APP_SD = "switch/SwitchFileManager/SwitchFileManager.nro"
HELPER_SD = "switch/SwitchFileManager/SfmUpdateHelper.nro"
ZIP = f"SwitchFileManager-v{VERSION}.zip"


class BinaryMirrorPreviewTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.dist = Path(self.tmp.name)
        self.app = b"NRO1" * 4096
        self.helper = b"NRO2" * 4096
        self.hash_app = hashlib.sha256(self.app).hexdigest()
        self.hash_helper = hashlib.sha256(self.helper).hexdigest()
        self.build = TAG + "-" + "a" * 12
        self.commit = "b" * 40

        self.write(APP, self.app)
        self.write(HELPER, self.helper)
        self.zip_file = self.dist / ZIP
        with zipfile.ZipFile(self.zip_file, "w", zipfile.ZIP_DEFLATED) as out:
            out.writestr(APP_SD, self.app)
            out.writestr(HELPER_SD, self.helper)
            out.writestr("LEIA-ME.txt", "Pacote apenas de binários")
            out.writestr("LICENSE", "MIT")
            out.writestr("THIRD_PARTY_LICENSES.md", "avisos")
            out.writestr("manifest.json", json.dumps({
                "versao": VERSION,
                "build": self.build,
                "canal": "experimental",
                "nro_sha256": self.hash_app,
                "helper_sha256": self.hash_helper,
                "caminho_instalacao": APP_SD,
            }))
            out.writestr(
                "SHA256SUMS",
                f"{self.hash_app}  {APP_SD}\n{self.hash_helper}  {HELPER_SD}\n",
            )
        for name in (APP, HELPER, ZIP):
            payload = (self.dist / name).read_bytes()
            digest = hashlib.sha256(payload).hexdigest()
            self.write(name + ".sha256", f"{digest}  {name}\n".encode())
        self.manifest = {
            "schema": 1,
            "min_updater": 2,
            "channel": "experimental",
            "version": VERSION,
            "tag": TAG,
            "commit": self.commit,
            "build": self.build,
            "notes": "Teste sem upload",
            "app": {"url": SOURCE_BASE + APP, "size": len(self.app), "sha256": self.hash_app},
            "helper": {"url": SOURCE_BASE + HELPER, "size": len(self.helper), "sha256": self.hash_helper},
        }
        self.save_manifest()

    def write(self, name, payload):
        (self.dist / name).write_bytes(payload)

    def save_manifest(self):
        self.write("update.json", json.dumps(self.manifest).encode())

    def inspect(self, destination=DESTINATION, channel="experimental"):
        return inspect(self.dist, destination, VERSION, channel)

    def test_only_valid_binary_asset_set_is_accepted_and_still_blocked(self):
        before = {p.name: p.read_bytes() for p in self.dist.iterdir()}
        with patch.object(Path, "write_text", side_effect=AssertionError("escrita vedada")), patch.object(
            Path, "write_bytes", side_effect=AssertionError("escrita vedada")
        ):
            result = self.inspect()
        self.assertEqual(result["result"], "BLOQUEADO_PARA_PUBLICACAO")
        self.assertEqual(result["version"], VERSION)
        self.assertTrue(any("target_commitish" in blocker for blocker in result["blockers"]))
        self.assertEqual(len(result["files_checked"]), 7)
        self.assertEqual(result["proposed_manifest"]["app"]["url"],
                         f"https://github.com/{DESTINATION}/releases/download/{TAG}/{APP}")
        self.assertEqual(result["proposed_manifest"]["helper"]["sha256"], self.hash_helper)
        self.assertEqual(before, {p.name: p.read_bytes() for p in self.dist.iterdir()})

    def test_invalid_or_private_source_destination_refused(self):
        for name in (
            SOURCE_REPOSITORY, SOURCE_REPOSITORY.upper(),
            "https://github.com/TemudjinBR/binarios", "TemudjinBR/binarios/extra",
            "../binarios", "TemudjinBR/..", "TemudjinBR/binarios?download=1",
            "TemudjinBR/invalid path", "", "TemudjinBR/binarios ",
        ):
            with self.subTest(name=name), self.assertRaises(ValueError):
                destination_repo(name)

    def test_missing_or_extra_assets_refused(self):
        (self.dist / "unexpected.py").write_text("secret")
        with self.assertRaisesRegex(ValueError, "inesperado"):
            self.inspect()
        (self.dist / "unexpected.py").unlink()
        (self.dist / "SfmUpdateHelper.nro.sha256").unlink()
        with self.assertRaisesRegex(ValueError, "ausente"):
            self.inspect()

    def test_tampered_nro_or_checksum_refused(self):
        self.write(APP, self.app + b"bad")
        with self.assertRaisesRegex(ValueError, "SHA-256"):
            self.inspect()

    def test_tampered_update_url_or_hash_refused(self):
        self.manifest["helper"]["url"] = "https://malicious.example/helper.nro"
        self.save_manifest()
        with self.assertRaisesRegex(ValueError, "Asset"):
            self.inspect()
        self.manifest["helper"]["url"] = SOURCE_BASE + HELPER
        self.manifest["helper"]["sha256"] = "c" * 64
        self.save_manifest()
        with self.assertRaisesRegex(ValueError, "Asset"):
            self.inspect()

    def test_wrong_channel_build_or_version_refused(self):
        with self.assertRaisesRegex(ValueError, "canal"):
            self.inspect(channel="stable")
        self.manifest["build"] = "v1.2.3-invalid"
        self.save_manifest()
        with self.assertRaisesRegex(ValueError, "Identidade"):
            self.inspect()
        self.manifest["build"] = self.build
        self.manifest["version"] = "1.2.4"
        self.save_manifest()
        with self.assertRaisesRegex(ValueError, "Versão"):
            self.inspect()

    def test_zip_with_extra_source_is_rejected_even_with_new_checksum(self):
        with zipfile.ZipFile(self.zip_file, "a") as out:
            out.writestr("src/main.cpp", "do not publish")
        self.write(ZIP + ".sha256", (
            f"{hashlib.sha256(self.zip_file.read_bytes()).hexdigest()}  {ZIP}\n"
        ).encode())
        with self.assertRaisesRegex(ValueError, "ZIP contém arquivos extras"):
            self.inspect()

    def test_zip_with_swapped_executable_refused_even_with_new_checksum(self):
        self.zip_file.unlink()
        with zipfile.ZipFile(self.zip_file, "w") as out:
            out.writestr(APP_SD, self.helper)
            out.writestr(HELPER_SD, self.app)
            out.writestr("LEIA-ME.txt", "Teste")
            out.writestr("LICENSE", "MIT")
            out.writestr("THIRD_PARTY_LICENSES.md", "avisos")
            out.writestr("manifest.json", "{}")
            out.writestr("SHA256SUMS", "invalid")
        self.write(ZIP + ".sha256", (
            f"{hashlib.sha256(self.zip_file.read_bytes()).hexdigest()}  {ZIP}\n"
        ).encode())
        with self.assertRaisesRegex(ValueError, "mesmo binário"):
            self.inspect()

    def test_symlinks_are_never_accepted(self):
        target = self.dist / APP
        link = self.dist / "foo"
        link.symlink_to(target)
        with self.assertRaisesRegex(ValueError, "link simbólico"):
            self.inspect()

    def test_no_network_is_required_for_preview(self):
        with patch("socket.socket", side_effect=AssertionError("rede vedada")):
            self.assertEqual(self.inspect()["result"], "BLOQUEADO_PARA_PUBLICACAO")


if __name__ == "__main__":
    unittest.main()
