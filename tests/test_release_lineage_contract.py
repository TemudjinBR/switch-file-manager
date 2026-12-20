import copy
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "qa"))
from release_lineage_contract import validate_contract, SOURCE_REPOSITORY  # noqa: E402

SOURCE_SHA = "a" * 40
MIRROR_SHA = "b" * 40
VERSION = "0.10.22"
TAG = "v" + VERSION
BUILD = TAG + "-" + "d" * 12
DEST = "TemudjinBR/sfm-binaries"
BASE = f"https://github.com/{DEST}/releases/download/{TAG}/"
APP = "SwitchFileManager.nro"
HELPER = "SfmUpdateHelper.nro"


def fixture():
    items = {
        APP: {"url": BASE + APP, "size": 30000, "sha256": "c" * 64},
        HELPER: {"url": BASE + HELPER, "size": 32000, "sha256": "d" * 64},
    }
    manifest = {
        "schema": 2,
        "min_updater": 3,
        "channel": "experimental",
        "version": VERSION,
        "tag": TAG,
        "source_repository": SOURCE_REPOSITORY,
        "source_commit": SOURCE_SHA,
        "distribution_repository": DEST,
        "distribution_commit": MIRROR_SHA,
        "build": BUILD,
        "notes": "Candidata simulada",
        "app": items[APP],
        "helper": items[HELPER],
    }
    names = (
        APP, APP + ".sha256", HELPER, HELPER + ".sha256",
        "update.json", "SwitchFileManager-" + TAG + ".zip",
        "SwitchFileManager-" + TAG + ".zip.sha256",
    )
    release = {
        "tag_name": TAG,
        "draft": False,
        "prerelease": True,
        "target_commitish": MIRROR_SHA,
        "html_url": f"https://github.com/{DEST}/releases/tag/{TAG}",
        "url": f"https://api.github.com/repos/{DEST}/releases/1234",
        "assets": [
            {
                "name": name,
                "size": items[name]["size"] if name in items else 65536,
                "browser_download_url": BASE + name,
                "digest": "sha256:" + items[name]["sha256"] if name in items else None,
            }
            for name in names
        ],
    }
    return manifest, release


class ReleaseLineageContractTests(unittest.TestCase):
    def setUp(self):
        self.manifest, self.release = fixture()
        self.trusted = {
            "approved_repository": DEST,
            "expected_source_commit": SOURCE_SHA,
            "expected_build": BUILD,
            "verified_distribution_tag_commit": MIRROR_SHA,
            "trusted_binaries": {
                APP: {"size": 30000, "sha256": "c" * 64},
                HELPER: {"size": 32000, "sha256": "d" * 64},
            },
            "public_repository_confirmed": True,
        }

    def check(self, **trust):
        settings = dict(self.trusted, **trust)
        return validate_contract(self.manifest, self.release, **settings)

    def test_distinct_source_and_distribution_commit_are_accepted_only_offline(self):
        result = self.check()
        self.assertEqual(result["status"], "VALIDADO_SOMENTE_OFFLINE")
        self.assertIs(result["publication_authorized"], False)
        self.assertIs(result["legacy_updater_compatible"], False)
        self.assertEqual(result["source_commit"], SOURCE_SHA)
        self.assertEqual(result["distribution_commit"], MIRROR_SHA)

    def test_default_requires_independent_public_repository_confirmation(self):
        settings = dict(self.trusted)
        settings.pop("public_repository_confirmed")
        with self.assertRaisesRegex(ValueError, "confirmado"):
            validate_contract(self.manifest, self.release, **settings)

    def test_private_source_repository_not_an_approved_mirror(self):
        for repo in (SOURCE_REPOSITORY, SOURCE_REPOSITORY.upper(), "http://evil.test", "owner/repo/sub", ""):
            with self.subTest(repo=repo), self.assertRaises(ValueError):
                self.check(approved_repository=repo)

    def test_source_sha_must_match_independent_build_evidence(self):
        for sha in ("f" * 40, "0" * 40, "HEAD", "A" * 40):
            with self.subTest(sha=sha), self.assertRaisesRegex(ValueError, "SHA"):
                self.check(expected_source_commit=sha)

    def test_distribution_sha_requires_independently_verified_tag(self):
        for sha in ("c" * 40, "main", "0" * 40):
            with self.subTest(sha=sha), self.assertRaisesRegex(ValueError, "SHA"):
                self.check(verified_distribution_tag_commit=sha)
        self.manifest["distribution_commit"] = SOURCE_SHA
        with self.assertRaisesRegex(ValueError, "SHA"):
            self.check()

    def test_local_binary_proof_must_be_independent_of_manifest(self):
        invalid = {
            APP: {"size": 30000, "sha256": "e" * 64},
            HELPER: {"size": 32000, "sha256": "d" * 64},
        }
        with self.assertRaisesRegex(ValueError, "NRO local"):
            self.check(trusted_binaries=invalid)
        with self.assertRaisesRegex(ValueError, "Evidência local"):
            self.check(trusted_binaries={APP: invalid[APP]})

    def test_v1_downgrade_or_v2_legacy_minimum_rejected(self):
        for schema, minimum in ((1, 2), (2, 2), (3, 3), (1, 3)):
            with self.subTest(schema=schema, minimum=minimum):
                self.manifest["schema"] = schema
                self.manifest["min_updater"] = minimum
                with self.assertRaisesRegex(ValueError, "protocolo"):
                    self.check()

    def test_release_target_commit_must_be_literal_not_moving_branch(self):
        for value in ("main", SOURCE_SHA, "c" * 40, ""):
            with self.subTest(value=value):
                self.release["target_commitish"] = value
                with self.assertRaisesRegex(ValueError, "commit fixo"):
                    self.check()

    def test_fake_api_and_release_urls_rejected(self):
        self.release["url"] = "https://api.github.com/repos/attacker/bin/releases/1234"
        with self.assertRaisesRegex(ValueError, "API oficial"):
            self.check()
        self.release["url"] = f"https://api.github.com/repos/{DEST}/releases/1234"
        self.release["html_url"] = "https://github.com/attacker/bin/releases/tag/" + TAG
        with self.assertRaisesRegex(ValueError, "URL da Release"):
            self.check()

    def test_other_channel_or_draft_rejected(self):
        self.release["draft"] = True
        with self.assertRaisesRegex(ValueError, "Release não publicada"):
            self.check()
        self.release["draft"] = False
        self.release["prerelease"] = False
        with self.assertRaisesRegex(ValueError, "Release não publicada"):
            self.check()

    def test_build_identity_must_match_checked_local_build(self):
        with self.assertRaisesRegex(ValueError, "Build"):
            self.check(expected_build=TAG + "-" + "e" * 12)
        self.manifest["build"] = TAG + "-" + "e" * 12
        with self.assertRaisesRegex(ValueError, "Build"):
            self.check()

    def test_manifest_repository_and_assets_must_match_trusted_destination(self):
        self.manifest["distribution_repository"] = SOURCE_REPOSITORY
        with self.assertRaisesRegex(ValueError, "repositórios"):
            self.check()
        self.manifest["distribution_repository"] = DEST
        self.manifest["app"]["url"] = "https://untrusted.invalid/file"
        with self.assertRaisesRegex(ValueError, "Asset"):
            self.check()
        self.manifest["app"]["url"] = BASE + APP
        self.manifest["helper"]["sha256"] = "A" * 64
        with self.assertRaisesRegex(ValueError, "Asset"):
            self.check()

    def test_missing_duplicate_extra_release_assets_rejected(self):
        for adjust in ("missing", "duplicate", "extra"):
            m, rel = fixture()
            self.manifest, self.release = m, rel
            if adjust == "missing":
                rel["assets"].pop()
            elif adjust == "duplicate":
                rel["assets"][1]["name"] = rel["assets"][0]["name"]
            else:
                rel["assets"].append({"name": "src.zip", "size": 123, "browser_download_url": BASE + "src.zip"})
            with self.subTest(adjust=adjust), self.assertRaisesRegex(ValueError, "assets"):
                self.check()

    def test_changed_release_asset_url_size_and_hash_rejected(self):
        for key, value, message in (
            ("browser_download_url", "https://evil.invalid/nro", "URL"),
            ("size", 17, "Tamanho"),
            ("digest", "sha256:" + "a" * 64, "Digest"),
        ):
            self.manifest, self.release = fixture()
            self.release["assets"][0][key] = value
            with self.subTest(key=key), self.assertRaisesRegex(ValueError, message):
                self.check()

    def test_stable_release_requires_non_prerelease(self):
        self.manifest["channel"] = "stable"
        self.release["prerelease"] = False
        result = self.check()
        self.assertEqual(result["channel"], "stable")
        self.assertIs(result["publication_authorized"], False)

    def test_legacy_client_and_publication_workflows_remain_untouched(self):
        current = (ROOT / "src/updates/update_service.cpp").read_text()
        self.assertIn("legacyReleaseIdentityMatches", current)
        self.assertNotIn("mirrorReleaseIdentityMatches(", current)
        current = (ROOT / "scripts/package.py").read_text()
        self.assertIn('"schema": 1', current)
        for name in ("release.yml", "experimental.yml"):
            with self.subTest(name=name):
                wf = (ROOT / ".github/workflows" / name).read_text()
                self.assertIn("contents: read", wf)
                self.assertIn("exit 1", wf)


if __name__ == "__main__":
    unittest.main()
