"""Kit offline com fixtures de formato; não simula compilação nem entrega de NRO."""
from pathlib import Path
import io
from contextlib import redirect_stdout
import json
import os
import struct
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch
import zipfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools/qa'))
from private_homologation import prepare, verify_kit, digest, sums, MEMBERS, RECEIPT
from test_distribution import minimal_nro
from package import package


def format_fixture(title):
    raw = minimal_nro(title_name=title)
    size = struct.unpack_from('<I', raw, 0x18)[0]
    icon = (ROOT / 'assets/icon.jpg').read_bytes()
    aset = bytearray(0x38); aset[:4] = b'ASET'
    nacp = raw[size + 0x38 + 4:]
    struct.pack_into('<QQQQ', aset, 8, len(aset), len(icon), len(aset) + len(icon), len(nacp))
    return raw[:size] + aset + icon + nacp


class PrivateHomologationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='sfm-private-fixture-')
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.app = self.root / 'SwitchFileManager.nro'
        self.app.write_bytes(format_fixture('Switch File Manager'))
        self.app.with_name('SfmUpdateHelper.nro').write_bytes(format_fixture('Atualizador do Switch File Manager'))
        self.commit = subprocess.check_output(['git', 'rev-parse', 'HEAD'], cwd=ROOT, text=True).strip()
        self.dist = self.root / 'dist'
        with patch.dict(os.environ, {'SFM_SOURCE_COMMIT': self.commit}):
            package(self.app, self.dist)

    def make(self, name='kit'):
        # Só silencia recibos das fixtures; erros e resultados unittest são preservados.
        with redirect_stdout(io.StringIO()):
            return prepare(self.dist, self.root / name)

    def rewrite(self, path, transform):
        with zipfile.ZipFile(path) as z:
            files = {name: z.read(name) for name in z.namelist()}
        transform(files)
        target = self.root / 'alterado.zip'
        with zipfile.ZipFile(target, 'w') as z:
            for name, value in files.items(): z.writestr(name, value)
        return target

    def test_private_kit_roundtrip_identity_hashes_and_no_credentials(self):
        kit = self.make()
        receipt = verify_kit(kit, self.commit, digest(kit.read_bytes()))
        self.assertEqual(receipt['physical_validation'], 'pending')
        self.assertFalse(receipt['public_publication'])
        with zipfile.ZipFile(kit) as z:
            self.assertEqual(set(z.namelist()), MEMBERS)
            self.assertNotIn('google.json', z.namelist())
            self.assertNotIn('update.json', z.namelist())

    def test_preparation_is_byte_deterministic_without_overwriting_output(self):
        first = self.make('um'); second = self.make('dois')
        self.assertEqual(first.read_bytes(), second.read_bytes())
        with self.assertRaises(FileExistsError): self.make('um')
        self.assertEqual(first.read_bytes(), second.read_bytes())

    def test_verifier_requires_trusted_outer_hash_and_exact_commit(self):
        kit = self.make()
        with self.assertRaises(ValueError): verify_kit(kit, self.commit, 'f' * 64)
        with self.assertRaises(ValueError): verify_kit(kit, 'f' * 40, digest(kit.read_bytes()))
        with self.assertRaises(ValueError): verify_kit(kit, '0' * 40, digest(kit.read_bytes()))

    def test_no_partial_kit_when_source_binary_corrupt_or_extra_secret_present(self):
        (self.dist / 'token.txt').write_text('fixture-nao-enviar')
        with self.assertRaises(ValueError): self.make()
        self.assertFalse((self.root / 'kit').exists())
        (self.dist / 'token.txt').unlink()
        (self.dist / 'SwitchFileManager.nro').write_bytes(b'corrompido')
        with self.assertRaises(ValueError): self.make()
        self.assertFalse((self.root / 'kit').exists())

    def test_rejects_extra_archive_paths_even_with_matching_outer_hash(self):
        kit = self.make()
        forged = self.rewrite(kit, lambda files: files.update({'../google.json': b'fixture'}))
        with self.assertRaises(ValueError): verify_kit(forged, self.commit, digest(forged.read_bytes()))

    def test_rejects_tampered_payload_when_outer_hash_is_recomputed(self):
        kit = self.make()
        forged = self.rewrite(kit, lambda files: files.update({'manifest.json': b'{}'}))
        with self.assertRaises(ValueError): verify_kit(forged, self.commit, digest(forged.read_bytes()))

    def test_rejects_wrong_receipt_even_when_all_checksums_are_recomputed(self):
        kit = self.make()
        def change(files):
            receipt = json.loads(files[RECEIPT]); receipt['channel'] = 'stable'
            files[RECEIPT] = json.dumps(receipt).encode()
            files['SHA256SUMS'] = sums({k:v for k,v in files.items() if k != 'SHA256SUMS'})
        forged = self.rewrite(kit, change)
        with self.assertRaises(ValueError): verify_kit(forged, self.commit, digest(forged.read_bytes()))

    def test_cli_prepare_never_uploads_and_cli_verify_checks_actual_file(self):
        script = ROOT / 'tools/qa/private_homologation.py'
        result = subprocess.run([sys.executable, str(script), 'prepare', '--dist', str(self.dist),
                                 '--output', str(self.root/'cli')], capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        kit = next((self.root/'cli').glob('*.zip'))
        result = subprocess.run([sys.executable, str(script), 'verify', str(kit),
                                 '--expected-commit', self.commit, '--expected-sha256', digest(kit.read_bytes())],
                                capture_output=True, text=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(json.loads(result.stdout)['commit'], self.commit)


    def test_duplicate_zip_entries_are_rejected(self):
        import warnings
        kit = self.make(); forged = self.root / 'duplicado.zip'
        with zipfile.ZipFile(kit) as src, zipfile.ZipFile(forged, 'w') as dest:
            for name in src.namelist(): dest.writestr(name, src.read(name))
            with warnings.catch_warnings(record=True):
                dest.writestr(RECEIPT, src.read(RECEIPT))
        with self.assertRaises(ValueError): verify_kit(forged, self.commit, digest(forged.read_bytes()))

    def test_null_build_cannot_disable_binary_identity_validation(self):
        kit = self.make()
        def change(files):
            receipt = json.loads(files[RECEIPT]); receipt['build'] = None
            files[RECEIPT] = json.dumps(receipt).encode()
            files['SHA256SUMS'] = sums({k:v for k,v in files.items() if k != 'SHA256SUMS'})
        forged = self.rewrite(kit, change)
        with self.assertRaises(ValueError): verify_kit(forged, self.commit, digest(forged.read_bytes()))
