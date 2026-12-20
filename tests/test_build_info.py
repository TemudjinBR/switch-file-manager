from pathlib import Path
import os
import subprocess
import struct
import sys
import tempfile
import unittest
from unittest import mock

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'scripts'))
from prepare import build_identity, prepare
from test_distribution import minimal_nro
from validate_nro import validate


class BuildInfoTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build=tempfile.TemporaryDirectory(prefix='sfm-build-info-')
        cls.binary=Path(cls.build.name)/'build-info'
        prepare()
        subprocess.run(['g++','-std=c++17','-O2','-I'+str(ROOT/'include'),'-I'+str(ROOT/'build/generated'),
                        str(ROOT/'tests/host/build_info.cpp'),str(ROOT/'src/diagnostics/build_info.cpp'),
                        '-o',str(cls.binary)],check=True,capture_output=True)

    @classmethod
    def tearDownClass(cls): cls.build.cleanup()

    def test_compiled_identity_and_read_only_duplicate_scan(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory); current=root/'current.nro';current.write_bytes(minimal_nro())
            old=root/'old.nro';data=bytearray(minimal_nro())
            exe=struct.unpack_from('<I',data,0x18)[0];off=struct.unpack_from('<Q',data,exe+24)[0]
            data[exe+off+0x3060:exe+off+0x3070]=b'0.10.8'+b'\0'*10
            old.write_bytes(data)
            out=subprocess.check_output([self.binary,root],text=True)
            self.assertIn('SFM_BUILD:'+build_identity(),out)
            self.assertIn('|0.10.8|',out);self.assertIn('current.nro|',out)
            self.assertEqual(old.read_bytes(),bytes(data));self.assertEqual(current.read_bytes(),minimal_nro())

    def test_scan_ignores_symlinks_and_invalid_assets(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory)
            (root/'outside.nro').symlink_to(ROOT/'SwitchFileManager.nro')
            (root/'invalid.nro').write_bytes(b'NRO0invalid')
            out=subprocess.check_output([self.binary,root],text=True)
            self.assertNotIn('outside.nro|',out);self.assertNotIn('invalid.nro|',out)

    def test_scan_can_be_cancelled_without_mutation(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);(root/'test.nro').write_bytes(minimal_nro())
            before=(root/'test.nro').read_bytes()
            out=subprocess.check_output([self.binary,root,'cancel'],text=True)
            self.assertIn('cancelled=1',out)
            self.assertEqual((root/'test.nro').read_bytes(),before)

    def test_validator_rejects_other_build_with_same_version(self):
        with tempfile.TemporaryDirectory() as directory:
            path=Path(directory)/'test.nro';path.write_bytes(minimal_nro())
            with self.assertRaises(ValueError):validate(path,expected_build='v0.10.0-000000000000')

    def test_embedded_credential_digest_must_match_validator_environment(self):
        # Regressão CI 50521319943: compilação com os secrets SFM_DRIVE_*
        # embute o resumo da credencial na identidade; o pré-voo, sem as
        # variáveis, calculava outro esperado e rejeitava o próprio build.
        fake = {
            'SFM_DRIVE_CLIENT_ID': 'cliente-ficticio',
            'SFM_DRIVE_CLIENT_SECRET': 'segredo-ficticio',
            'SFM_DRIVE_PICKER_CLIENT_ID': 'picker-ficticio',
            'SFM_DRIVE_PICKER_CLIENT_SECRET': 'picker-segredo-ficticio',
        }
        empty = {name: '' for name in fake}
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / 'test.nro'
            with mock.patch.dict(os.environ, fake):
                os.environ.pop('SFM_UNRAR_DIR', None)
                path.write_bytes(minimal_nro())
                with_credential = build_identity()
                self.assertEqual(
                    validate(path, expected_build=with_credential)['build'],
                    with_credential)
            with mock.patch.dict(os.environ, empty):
                os.environ.pop('SFM_UNRAR_DIR', None)
                without_credential = build_identity()
                # Sem secrets o comportamento é o de antes, e um build com
                # credencial continua sendo rejeitado nesse ambiente.
                self.assertNotEqual(without_credential, with_credential)
                with self.assertRaises(ValueError):
                    validate(path, expected_build=without_credential)
                path.write_bytes(minimal_nro())
                self.assertEqual(
                    validate(path, expected_build=without_credential)['build'],
                    without_credential)

    def test_preflight_step_receives_same_secrets_as_build(self):
        workflow = (ROOT / '.github/workflows/build.yml').read_text(
            encoding='utf-8')
        preflight = workflow.split(
            'Conferir pacote ZIP, dois NROs e manifesto sem publicar', 1)[1]
        for name in ('SFM_DRIVE_CLIENT_ID', 'SFM_DRIVE_CLIENT_SECRET',
                     'SFM_DRIVE_PICKER_CLIENT_ID',
                     'SFM_DRIVE_PICKER_CLIENT_SECRET'):
            self.assertIn(f'{name}: ${{{{ secrets.{name} }}}}', preflight)
        ci_build = (ROOT / 'scripts/ci_build.sh').read_text(encoding='utf-8')
        self.assertIn('SFM_UNRAR_DIR=$SFM_UNRAR_DIR" >> "$GITHUB_ENV"',
                      ci_build)

    def test_homologation_artifact_regenerates_on_rerun(self):
        # Artefato de homologacao tem retencao curta (14 dias); reexecutar
        # o mesmo commit deve regenera-lo (overwrite), nao falhar porque
        # o anterior expirou/conflita.
        workflow = (ROOT / '.github/workflows/build.yml').read_text(
            encoding='utf-8')
        upload = workflow.split('Guardar artefato de homologacao', 1)[1]
        self.assertIn('overwrite: true', upload)
        self.assertIn('retention-days: 14', upload)
        # E o build regenera dist/kit do zero: residuo de execucao anterior
        # (workspace reusado ou artefato expirado) nao e entregue nem trava
        # a preparacao do kit, que recusa destino preexistente.
        ci_build = (ROOT / 'scripts/ci_build.sh').read_text(encoding='utf-8')
        cleanup = ci_build.index('rm -rf dist build/qa/homologacao-privada')
        self.assertLess(cleanup, ci_build.index('scripts/package.py'))
        self.assertLess(cleanup,
                        ci_build.index('tools/qa/private_homologation.py'))

    def test_official_build_requires_announced_features(self):
        ci_build = (ROOT / 'scripts/ci_build.sh').read_text(encoding='utf-8')
        self.assertIn('SFM_REQUIRE_FEATURES', ci_build)
        for workflow_name in ('build.yml', 'validate.yml'):
            workflow = (ROOT / '.github/workflows' / workflow_name).read_text(
                encoding='utf-8')
            self.assertIn('SFM_REQUIRE_FEATURES: "1"', workflow)
        # Sem as credenciais, o build oficial falha cedo e com erro claro;
        # nao chega a compilar binario sem modo simples/Picker.
        env = {k: v for k, v in os.environ.items()
               if not k.startswith('SFM_DRIVE_')}
        env['SFM_REQUIRE_FEATURES'] = '1'
        result = subprocess.run(['bash', 'scripts/ci_build.sh'], cwd=ROOT,
                                env=env, capture_output=True, text=True,
                                timeout=30)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn('build oficial exige', result.stderr)

    def test_unrar_patch_avoids_posix_time_and_symlink_on_switch(self):
        # libnx/newlib nao define UTIME_NOW/UTIME_OMIT nem implementa
        # utimensat/utime/symlink: sem estes guards a UnRAR nao compila
        # (file.cpp: UTIME_NOW) nem linka no devkitA64, e o build oficial
        # com SFM_REQUIRE_FEATURES falha em vez de sair sem RAR.
        patch = (ROOT / 'patches/unrar/switch-read-only.patch').read_text(
            encoding='utf-8')
        self.assertIn('&& !defined(__SWITCH__)', patch)  # UNIX_TIME_NS off
        self.assertIn('SetCloseFileTimeByName', patch)
        self.assertIn('UnixSymlink', patch)
        self.assertGreaterEqual(patch.count('#if defined(__SWITCH__)'), 4)
        # Auditoria de simbolos (nm -u da lib com defines do CI): alem de
        # utimensat/utime/symlink/geteuid/lchown ja neutralizados, faltam
        # flock (link do .elf falhou no CI) e dup (newlib so tem dup em
        # sysvi386); os demais externos vem de newlib/libsysbase/libnx.
        self.assertIn('#if defined(LOCK_EX) && !defined(__SWITCH__)', patch)
        self.assertIn('no dup()', patch)

    def test_build_id_changes_for_sources_and_ignores_documentation(self):
        with tempfile.TemporaryDirectory() as directory:
            root=Path(directory);(root/'VERSION').write_text('1.2.3')
            (root/'src').mkdir();source=root/'src/app.cpp';source.write_text('int a;')
            first=build_identity(root);(root/'README.md').write_text('documentation')
            self.assertEqual(build_identity(root),first)
            source.write_text('int b;');self.assertNotEqual(build_identity(root),first)
            prepare(root);self.assertIn(build_identity(root),(root/'build/generated/version.h').read_text())
