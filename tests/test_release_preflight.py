"""Regressões do pré-voo offline, sem arquivos de distribuição reais."""
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "qa"))
from release_preflight import (  # noqa: E402
    EXPECTED_ZIP, check_digest_line, check_zip_names, sha256
)


class ReleasePreflightTests(unittest.TestCase):
    def test_expected_archive_members_only(self):
        check_zip_names(sorted(EXPECTED_ZIP))
        with self.assertRaises(ValueError):
            check_zip_names(sorted(EXPECTED_ZIP) + ["token.txt"])
        with self.assertRaises(ValueError):
            check_zip_names(sorted(EXPECTED_ZIP) + ["../google.json"])
        with self.assertRaises(ValueError):
            check_zip_names(sorted(EXPECTED_ZIP) + ["manifest.json"])

    def test_checksum_line_requires_exact_filename_and_format(self):
        digest = sha256(b"somente-um-teste")
        check_digest_line(f"{digest}  SwitchFileManager.nro\n", "SwitchFileManager.nro", digest)
        for value in (
            f"{digest}  SfmUpdateHelper.nro\n",
            f"{digest} SwitchFileManager.nro\n",
            f"{digest}  SwitchFileManager.nro",
            f"{'0' * 64}  SwitchFileManager.nro\n",
        ):
            with self.subTest(value=value), self.assertRaises(ValueError):
                check_digest_line(value, "SwitchFileManager.nro", digest)

    def test_release_preflight_channel_is_explicit_and_limited(self):
        import inspect
        from release_preflight import verify
        # Padrão continua experimental; estável só quando pedido; outro canal é recusado.
        self.assertEqual(inspect.signature(verify).parameters["channel"].default, "experimental")
        with self.assertRaisesRegex(ValueError, "Canal inválido"):
            verify(ROOT / "dist", channel="beta")
        source = (ROOT / "tools/qa/release_preflight.py").read_text()
        self.assertIn('"consultar_aprovacao_da_release"', source)
        workflow = (ROOT / ".github/workflows/build.yml").read_text()
        self.assertIn('--channel "$SFM_CHANNEL"', workflow)
        self.assertIn("default: experimental", workflow)


if __name__ == "__main__":
    unittest.main()
