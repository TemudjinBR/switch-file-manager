"""Testes offline do auditor de integração de leitura; nenhum acesso de rede."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import sfm_integration_audit as audit


def known_state():
    return {
        "main": {"commit": {"sha": audit.MAIN_SHA}, "protected": False},
        "rulesets": [],
        "pulls": [
            {"number": int(num), "head": {"sha": sha}, "draft": num == "2"}
            for num, sha in audit.PR_HEADS.items()
        ],
        "releases": [{"tag_name": "v0.10.7"}],
        "issue13": {"number": 13, "state": "open"},
        "issue14": {"number": 14, "state": "open"},
        "checklist": ("Os cinco cenários foram informados como FUNCIONOU\n"
                      "6/tamanho e 19/FTP: SUSPENSOS"),
    }


class AuditTests(unittest.TestCase):
    def test_baseline_is_blocked_not_ready(self):
        deviations, blockers = audit.evaluate(known_state())
        self.assertEqual(deviations, [])
        self.assertEqual(len(blockers), 4)

    def test_main_changed_is_detected(self):
        state = known_state()
        state["main"]["commit"]["sha"] = "f" * 40
        self.assertTrue(any("main mudou" in x for x in audit.evaluate(state)[0]))

    def test_admin_rule_change_requires_review(self):
        state = known_state()
        state["main"]["protected"] = True
        state["rulesets"] = [{"name": "nova"}]
        self.assertGreaterEqual(len(audit.evaluate(state)[0]), 2)

    def test_unexpected_release_detected(self):
        state = known_state()
        state["releases"].insert(0, {"tag_name": "v0.10.21"})
        self.assertTrue(any("Releases" in x for x in audit.evaluate(state)[0]))

    def test_mutated_pr_detected(self):
        state = known_state()
        state["pulls"][0]["head"]["sha"] = "f" * 40
        self.assertTrue(any("HEAD" in x for x in audit.evaluate(state)[0]))

    def test_missing_pr_detected(self):
        state = known_state()
        state["pulls"].pop()
        self.assertTrue(any("Conjunto" in x for x in audit.evaluate(state)[0]))

    def test_draft_change_detected(self):
        state = known_state()
        next(x for x in state["pulls"] if x["number"] == 2)["draft"] = False
        self.assertTrue(any("rascunho" in x for x in audit.evaluate(state)[0]))

    def test_closed_issue_detected(self):
        state = known_state()
        state["issue13"]["state"] = "closed"
        self.assertTrue(any("Issue" in x for x in audit.evaluate(state)[0]))

    def test_physical_suspension_not_invented(self):
        state = known_state()
        state["checklist"] = "Os cinco cenários foram informados como FUNCIONOU"
        self.assertTrue(any("suspenso" in x for x in audit.evaluate(state)[0]))

    def test_allowlisted_endpoints_are_read_only(self):
        import inspect
        source = inspect.getsource(audit.get_public_json)
        self.assertIn('method="GET"', source)
        self.assertIn("if endpoint not in allowed", source)


if __name__ == "__main__":
    unittest.main()
