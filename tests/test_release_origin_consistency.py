from pathlib import Path
import unittest


ROOT = Path(__file__).resolve().parents[1]


class ReleaseOriginConsistencyTests(unittest.TestCase):
    """Regressoes de configuracao da origem; nao acessa a rede nem publica."""

    def setUp(self):
        self.header = (ROOT / "src/updates/release_origin.h").read_text(encoding="utf-8")
        self.core = (ROOT / "src/updates/update_core.cpp").read_text(encoding="utf-8")
        self.service = (ROOT / "src/updates/update_service.cpp").read_text(encoding="utf-8")

    def test_manifest_and_api_use_same_repository(self):
        repo = "TemudjinBR/switch-file-manager"
        self.assertIn("https://api.github.com/repos/" + repo + "/releases", self.header)
        self.assertIn("https://github.com/" + repo + "/releases/download/", self.header)
        self.assertIn("kGithubReleasesApi", self.header)
        self.assertIn("kGithubDownloadsBase", self.header)

    def test_update_service_uses_shared_origin_not_duplicate_literal(self):
        self.assertIn('#include "updates/release_origin.h"', self.service)
        self.assertIn("std::string(kGithubReleasesApi)", self.service)
        self.assertNotIn(
            '"https://api.github.com/repos/TemudjinBR/switch-file-manager/releases"',
            self.service,
        )

    def test_manifest_asset_origin_remains_strict(self):
        self.assertIn('#include "updates/release_origin.h"', self.core)
        self.assertIn(
            'return url == std::string(kGithubDownloadsBase) + tag + "/" + name;',
            self.core,
        )
        self.assertIn(
            'if (!officialUrl(m.app.url, m.tag, "SwitchFileManager.nro")',
            self.core,
        )
        self.assertIn(
            'if (!officialUrl(m.helper.url, m.tag, "SfmUpdateHelper.nro"))',
            self.core,
        )
        self.assertNotIn(
            '"https://github.com/TemudjinBR/switch-file-manager/releases/download/"',
            self.core,
        )

    def test_publication_workflows_remain_disabled(self):
        for name in ("experimental.yml", "release.yml"):
            with self.subTest(workflow=name):
                body = (ROOT / ".github/workflows" / name).read_text(encoding="utf-8")
                self.assertIn("contents: read", body)
                self.assertIn("exit 1", body)
                self.assertNotIn("contents: write", body)


if __name__ == "__main__":
    unittest.main()
