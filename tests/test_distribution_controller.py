from pathlib import Path
import hashlib
import json
import os
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import github_distribution as controller
from release_policy import asset_names


class DistributionControllerTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.previous = Path.cwd()
        os.chdir(self.tmp.name)
        self.addCleanup(os.chdir, self.previous)
        self.sha = "a" * 40
        self.ref_patch = patch.dict(os.environ, {
            "GITHUB_REF_TYPE": "branch",
            "GITHUB_REF_NAME": "codex/experimental-validada",
        })
        self.ref_patch.start()
        self.addCleanup(self.ref_patch.stop)
        self.version = "1.2.3"
        self.directory = Path("dist")
        self.directory.mkdir()
        self.manifest = {
            "version": self.version,
            "tag": "v" + self.version,
            "channel": "experimental",
            "commit": self.sha,
            "app": {"size": 7, "sha256": hashlib.sha256(b"fixture").hexdigest()},
            "helper": {"size": 7, "sha256": hashlib.sha256(b"fixture").hexdigest()},
        }
        for name in asset_names(self.version):
            (self.directory / name).write_bytes(b"fixture")
        self.save_manifest()

    def save_manifest(self):
        (self.directory / "update.json").write_text(json.dumps(self.manifest))

    def api(self, release=None):
        class API:
            calls = []

            def call(inner, path, method="GET", payload=None, missing=False):
                inner.calls.append((path, method, payload))
                if path.startswith("releases/tags"):
                    return release
                if path.startswith("branches/"):
                    return {"commit": {"sha": self.sha}}
                if path.startswith("git/ref/"):
                    return None
                if path == "git/refs":
                    return {"ref": payload["ref"]}
                if path.startswith("pulls/"):
                    return {"merged": False}
                raise AssertionError(path)

        return API()

    def test_experimental_publish_never_merges_and_sets_prerelease(self):
        api = self.api()
        with patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(controller.subprocess, "run") as run:
            controller.publish(api, self.sha, "experimental")
            command = run.call_args.args[0]
            self.assertIn("--prerelease", command)
            self.assertIn("--verify-tag", command)
            self.assertNotIn("--clobber", command)
            self.assertFalse(any("merge" in c[0] for c in api.calls))

    def test_experimental_rejects_missing_or_main_branch_without_mutation(self):
        for ref_type, ref_name in [
            ("", ""),
            ("branch", "main"),
            ("tag", "codex/experimental-validada"),
            ("branch", "codex/../main"),
        ]:
            with self.subTest(ref_type=ref_type, ref_name=ref_name), patch.dict(
                os.environ,
                {"GITHUB_REF_TYPE": ref_type, "GITHUB_REF_NAME": ref_name},
            ), patch.object(
                controller, "read_version", return_value=self.version
            ), patch.object(controller.subprocess, "run") as run:
                api = self.api()
                with self.assertRaises(ValueError):
                    controller.publish(api, self.sha, "experimental")
                run.assert_not_called()
                self.assertFalse(any(path == "git/refs" for path, _, _ in api.calls))

    def test_experimental_rejects_branch_sha_mismatch_without_mutation(self):
        api = self.api()
        original_call = api.call

        def mismatch(path, method="GET", payload=None, missing=False):
            if path.startswith("branches/"):
                return {"commit": {"sha": "f" * 40}}
            return original_call(path, method, payload, missing)

        with patch.object(api, "call", side_effect=mismatch), patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(controller.subprocess, "run") as run:
            with self.assertRaisesRegex(ValueError, "SHA"):
                controller.publish(api, self.sha, "experimental")
            run.assert_not_called()

    def test_repeat_identical_release_is_read_only_noop(self):
        assets = [
            {
                "name": p.name,
                "digest": "sha256:" + hashlib.sha256(p.read_bytes()).hexdigest(),
            }
            for p in self.directory.iterdir()
        ]
        api = self.api(
            {
                "tag_name": "v1.2.3",
                "target_commitish": self.sha,
                "prerelease": True,
                "draft": False,
                "assets": assets,
            }
        )
        with patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(controller.subprocess, "run") as run:
            controller.publish(api, self.sha, "experimental")
            run.assert_not_called()
        self.assertTrue(all(method == "GET" for _, method, _ in api.calls))

    def test_bad_manifest_or_unexpected_file_blocks_before_any_mutation(self):
        (self.directory / "personal-secret.json").write_text("fictional-never-upload")
        api = self.api()
        with patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(controller.subprocess, "run") as run:
            with self.assertRaises(ValueError):
                controller.publish(api, self.sha, "experimental")
            run.assert_not_called()
        self.assertEqual(api.calls, [])

    def test_stable_gate_failure_has_no_merge_tag_or_release(self):
        self.manifest["channel"] = "stable"
        self.save_manifest()
        api = self.api()
        with patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(
            controller, "criteria", side_effect=ValueError("Sem homologacao")
        ), patch.object(
            controller.subprocess, "run"
        ) as run:
            with self.assertRaises(ValueError):
                controller.publish(api, self.sha, "stable", 1, 123)
            run.assert_not_called()
        self.assertTrue(all(method == "GET" for _, method, _ in api.calls))

    def test_network_failure_stops_publication(self):
        api = self.api()
        with patch.object(
            controller, "read_version", return_value=self.version
        ), patch.object(
            api, "call", side_effect=RuntimeError("HTTP 503")
        ), patch.object(
            controller.subprocess, "run"
        ) as run:
            with self.assertRaises(RuntimeError):
                controller.publish(api, self.sha, "experimental")
            run.assert_not_called()

    def test_promotion_does_not_count_its_own_in_progress_run_as_validation(self):
        sha = self.sha
        version = self.version
        record = {
            "commit": sha,
            "version": version,
            "nro_sha256": "b" * 64,
            "helper_sha256": "c" * 64,
            "reviewed": True,
            "physical": True,
            "authorize_merge_release": True,
        }

        class API:
            def call(inner, path, **kwargs):
                if path == "pulls/1":
                    return {
                        "state": "open",
                        "merged": False,
                        "draft": False,
                        "head": {
                            "sha": sha,
                            "repo": {"full_name": "TemudjinBR/switch-file-manager"},
                        },
                        "base": {"ref": "main"},
                    }
                if path == "branches/main":
                    return {
                        "protected": True,
                        "protection": {
                            "required_status_checks": {
                                "enforcement_level": "everyone",
                                "contexts": ["tests", "build"],
                            }
                        },
                    }
                if path == "issues/comments/999":
                    return {
                        "user": {"login": "TemudjinBR"},
                        "issue_url": "https://api.github.com/repos/TemudjinBR/switch-file-manager/issues/1",
                        "body": "HOMOLOGACAO_SFM_1\n" + json.dumps(record),
                    }
                if path.startswith("actions/runs?"):
                    return {
                        "workflow_runs": [
                            {
                                "id": 8,
                                "head_sha": sha,
                                "name": "SFM - CI segura 0.10.21",
                                "path": ".github/workflows/build.yml",
                                "event": "pull_request",
                                "status": "completed",
                                "conclusion": "success",
                            },
                            {
                                "id": 9,
                                "head_sha": sha,
                                "name": "SFM - CI segura 0.10.21",
                                "path": ".github/workflows/build.yml",
                                "event": "pull_request",
                                "status": "in_progress",
                                "conclusion": None,
                            },
                        ]
                    }
                return None

        report = (
            "Resultado: APROVADO\nDispositivo: Nintendo Switch Lite\nAtmosphere: fixture\nFormato SD: fixture\n"
            + "b" * 64
            + "\n"
            + "c" * 64
        )

        def git(*args):
            path = args[-1]
            if path.endswith(":VERSION"):
                return version
            if "validacao-console" in path:
                return report
            return "Canal estável: v" + version

        with patch.object(controller, "git", side_effect=git), patch.dict(
            os.environ, {"GITHUB_RUN_ID": "9"}
        ):
            self.assertEqual(controller.criteria(API(), 1, sha, 999), record)
