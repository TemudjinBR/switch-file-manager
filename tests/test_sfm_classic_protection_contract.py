"""Contrato somente de testes: proteção clássica para o controlador estável.

Todos os dados de homologação neste teste são FICTÍCIOS, em memória.
Nenhum teste autoriza distribuição, altera GitHub ou acessa um console.
"""
import json
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
from release_policy import promotion_gate


class ClassicProtectionContract(unittest.TestCase):
    def setUp(self):
        self.sha = "a" * 40
        self.version = "1.2.3"
        self.approval = {
            "commit": self.sha,
            "version": self.version,
            "nro_sha256": "b" * 64,
            "helper_sha256": "c" * 64,
            "reviewed": True,
            "physical": True,
            "authorize_merge_release": True,
        }
        self.pr = {
            "state": "open", "merged": False, "draft": False,
            "head": {"sha": self.sha,
                     "repo": {"full_name": "TemudjinBR/switch-file-manager"}},
            "base": {"ref": "main"},
        }
        self.branch = {
            "protected": True,
            "protection": {"required_status_checks": {
                "enforcement_level": "everyone", "contexts": ["tests", "build"]
            }},
        }
        self.runs = [{
            "id": 123, "head_sha": self.sha,
            "name": "Compilar e testar Switch File Manager",
            "conclusion": "success"
        }]
        self.comment = {
            "user": {"login": "TemudjinBR"},
            "body": "HOMOLOGACAO_SFM_1\n" + json.dumps(self.approval),
        }
        self.report = (
            "Resultado: APROVADO\n"
            "Dispositivo: Nintendo Switch Lite\n"
            "Atmosphere: SIMULACAO\n"
            "Formato SD: SIMULACAO\n"
            + self.approval["nro_sha256"] + "\n"
            + self.approval["helper_sha256"]
        )

    def check(self):
        return promotion_gate(
            self.pr, self.branch, self.runs, self.comment,
            self.report, "TemudjinBR", self.sha, self.version
        )

    def test_fixture_classic_everyone_checks_both_passes(self):
        self.assertEqual(self.check(), self.approval)

    def test_ruleset_only_without_classic_protection_fails_even_if_protected(self):
        for protected in (False, True):
            with self.subTest(protected=protected):
                self.branch = {"protected": protected}
                with self.assertRaises(ValueError):
                    self.check()

    def test_ruleset_metadata_does_not_replace_branch_check_contexts(self):
        self.branch = {
            "protected": True,
            "rulesets": [{"name": "somente-ruleset", "enforcement": "active"}]
        }
        with self.assertRaises(ValueError):
            self.check()

    def test_classic_non_admin_enforcement_fails(self):
        self.branch["protection"]["required_status_checks"]["enforcement_level"] = "non_admins"
        with self.assertRaises(ValueError):
            self.check()

    def test_classic_missing_required_build_fails(self):
        self.branch["protection"]["required_status_checks"]["contexts"] = ["tests"]
        with self.assertRaises(ValueError):
            self.check()

    def test_classic_missing_required_tests_fails(self):
        self.branch["protection"]["required_status_checks"]["contexts"] = ["build"]
        with self.assertRaises(ValueError):
            self.check()

    def test_protected_flag_without_check_configuration_fails(self):
        self.branch = {"protected": True, "protection": {}}
        with self.assertRaises(ValueError):
            self.check()

    def test_ci_success_does_not_replace_explicit_owner_authorization(self):
        self.approval["authorize_merge_release"] = False
        self.comment["body"] = "HOMOLOGACAO_SFM_1\n" + json.dumps(self.approval)
        with self.assertRaises(ValueError):
            self.check()

    def test_incomplete_physical_report_fails(self):
        self.report += "\nPENDENTE"
        with self.assertRaises(ValueError):
            self.check()

    def test_draft_pr_remains_blocked(self):
        self.pr["draft"] = True
        with self.assertRaises(ValueError):
            self.check()

    def test_most_recent_failed_ci_blocks(self):
        self.runs.append(dict(self.runs[0], id=124, conclusion="failure"))
        with self.assertRaises(ValueError):
            self.check()


if __name__ == "__main__":
    unittest.main()
