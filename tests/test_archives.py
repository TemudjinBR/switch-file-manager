"""7z (com e sem senha, BCJ/BCJ2, nomes protegidos) e ZIP com senha.

Os arquivos de teste estão em tests/fixtures/archives e foram gerados por
tools/fixtures/make_archive_fixtures.py (py7zr, pyzipper e Info-ZIP). O
conteúdo esperado vem de tests/archive_fixture_data.py.
"""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import archive_build  # noqa: E402
from archive_fixture_data import EMPTY_DIRS, PASSWORD, SMALL, tree  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
FIX = ROOT / 'tests/fixtures/archives'
OK, NEED, WRONG, UNSUPPORTED, NOMEM, CORRUPT, IOERR, CANCELLED = range(8)


class ArchiveTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix='sfm-archives-')
        b = Path(cls.build.name)
        miniz = b / 'miniz.o'
        subprocess.run(['gcc', '-O2', '-c', str(ROOT / 'third_party/miniz/miniz.c'), '-o', str(miniz)],
                       check=True, capture_output=True)
        lzma = archive_build.lzma_objects(b)
        cls.binary = b / 'archives'
        sources = ['tests/host/archives_main.cpp', 'src/archives/sevenz.cpp', 'src/archives/zipx.cpp',
                   'src/security/path_policy.cpp', 'src/storage/filesystem.cpp', 'src/diagnostics/logger.cpp',
                   'src/core/paths.cpp']
        r = subprocess.run(['g++', '-std=c++17', '-Wall', '-Wextra', '-O1', '-g', '-fsanitize=address,undefined',
                            '-pthread', '-I' + str(ROOT / 'include'), '-I' + str(ROOT / 'third_party/miniz'),
                            *archive_build.INCLUDES, *[str(ROOT / s) for s in sources], str(miniz), *lzma,
                            '-o', str(cls.binary)], capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError(r.stderr)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix='sfm-arq-')
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)

    def run_tool(self, *args):
        p = subprocess.run([str(self.binary), *map(str, args)], cwd=self.root, capture_output=True, text=True, timeout=120)
        self.assertNotIn('runtime error', p.stderr)
        self.assertNotIn('AddressSanitizer', p.stderr)
        return p

    def field(self, out, name):
        return int(re.search(name + r'=(-?\d+)', out).group(1))

    def assert_tree(self, dest, small=False, dirs=True):
        for rel, data in tree().items():
            if small and rel not in SMALL:
                continue
            self.assertEqual((dest / rel).read_bytes(), data, rel)
        if dirs:
            for d in EMPTY_DIRS:
                self.assertTrue((dest / d).is_dir(), d)
        self.assertEqual([p for p in dest.rglob('*.sfm-part')], [])

    # ------------------------------------------------------------ 7z

    def test_7z_methods_extract_exactly(self):
        for name in ['lzma2', 'lzma1', 'bcj-lzma2', 'arm-lzma2', 'delta-lzma2']:
            with self.subTest(name=name):
                dest = self.root / name
                p = self.run_tool('7z-extract', FIX / f'{name}.7z', dest)
                self.assertEqual(p.returncode, 0, p.stdout)
                self.assert_tree(dest)
        dest = self.root / 'copy'
        p = self.run_tool('7z-extract', FIX / 'copy.7z', dest)
        self.assertEqual(p.returncode, 0, p.stdout)
        self.assert_tree(dest, small=True, dirs=False)

    def test_7z_inspect_reports_sizes_and_memory(self):
        p = self.run_tool('7z-inspect', FIX / 'lzma2.7z')
        total = sum(len(v) for v in tree().values())
        self.assertEqual(self.field(p.stdout, 'status'), OK)
        self.assertEqual(self.field(p.stdout, 'total'), total)
        self.assertEqual(self.field(p.stdout, 'files'), len(tree()))
        self.assertEqual(self.field(p.stdout, 'max'), max(len(v) for v in tree().values()))
        self.assertGreater(self.field(p.stdout, 'dict'), 0)
        self.assertEqual(self.field(p.stdout, 'encrypted'), 0)

    def test_7z_password_data_only(self):
        p = self.run_tool('7z-inspect', FIX / 'senha.7z')
        self.assertEqual(self.field(p.stdout, 'status'), OK)  # nomes visíveis sem senha
        self.assertEqual(self.field(p.stdout, 'encrypted'), 1)
        self.assertEqual(self.field(p.stdout, 'header'), 0)
        self.assertEqual(self.field(self.run_tool('7z-check', FIX / 'senha.7z', PASSWORD).stdout, 'status'), OK)
        self.assertEqual(self.field(self.run_tool('7z-check', FIX / 'senha.7z', 'errada').stdout, 'status'), WRONG)
        p = self.run_tool('7z-extract', FIX / 'senha.7z', self.root / 'sem', '')
        self.assertEqual(self.field(p.stdout, 'status'), NEED)
        p = self.run_tool('7z-extract', FIX / 'senha.7z', self.root / 'errada', 'errada')
        self.assertEqual(self.field(p.stdout, 'status'), WRONG)
        dest = self.root / 'certa'
        p = self.run_tool('7z-extract', FIX / 'senha.7z', dest, PASSWORD)
        self.assertEqual(p.returncode, 0, p.stdout)
        self.assert_tree(dest)

    def test_7z_password_protects_names(self):
        p = self.run_tool('7z-inspect', FIX / 'senha-cabecalho.7z')
        self.assertEqual(self.field(p.stdout, 'status'), NEED)
        self.assertEqual(self.field(p.stdout, 'header'), 1)
        p = self.run_tool('7z-inspect', FIX / 'senha-cabecalho.7z', 'errada')
        self.assertEqual(self.field(p.stdout, 'status'), WRONG)
        p = self.run_tool('7z-inspect', FIX / 'senha-cabecalho.7z', PASSWORD)
        self.assertEqual(self.field(p.stdout, 'status'), OK)
        self.assertEqual(self.field(p.stdout, 'files'), len(tree()))
        dest = self.root / 'h'
        p = self.run_tool('7z-extract', FIX / 'senha-cabecalho.7z', dest, PASSWORD)
        self.assertEqual(p.returncode, 0, p.stdout)
        self.assert_tree(dest)

    def test_7z_ppmd_and_bzip2_extract_exactly(self):
        # Feitos pelo 7-Zip oficial (árvore inteira) e pelo py7zr (um arquivo).
        for name in ['ppmd-7zip', 'bzip2-7zip']:
            with self.subTest(name=name):
                dest = self.root / name
                p = self.run_tool('7z-extract', FIX / f'{name}.7z', dest)
                self.assertEqual(p.returncode, 0, p.stdout)
                self.assert_tree(dest)
        for name in ['ppmd', 'bzip2']:
            with self.subTest(name=name):
                dest = self.root / name
                p = self.run_tool('7z-extract', FIX / f'{name}.7z', dest)
                self.assertEqual(p.returncode, 0, p.stdout)
                self.assertEqual((dest / 'leia-me.txt').read_bytes(), tree()['leia-me.txt'])

    def test_7z_split_into_parts(self):
        dest = self.root / 'partes'
        p = self.run_tool('7z-extract', FIX / 'partes.7z.001', dest)
        self.assertEqual(p.returncode, 0, p.stdout)
        self.assert_tree(dest)
        # Falta a última parte: avisa, sem deixar arquivo pela metade.
        for part in ('001', '002'):
            shutil.copy(FIX / f'partes.7z.{part}', self.root / f'faltando.7z.{part}')
        dest = self.root / 'faltando'
        p = self.run_tool('7z-extract', self.root / 'faltando.7z.001', dest)
        self.assertNotEqual(self.field(p.stdout, 'status'), OK)
        self.assertEqual([x for x in dest.rglob('*.sfm-part')] if dest.exists() else [], [])
        # Falta uma parte do meio: o aviso diz qual.
        for part in ('001', '003'):
            shutil.copy(FIX / f'partes.7z.{part}', self.root / f'meio.7z.{part}')
        p = self.run_tool('7z-extract', self.root / 'meio.7z.001', self.root / 'meio')
        self.assertEqual(self.field(p.stdout, 'status'), IOERR)
        self.assertIn('.002', p.stdout)

    def test_7z_unsupported_methods_are_named(self):
        p = self.run_tool('7z-inspect', FIX / 'deflate.7z')
        self.assertEqual(self.field(p.stdout, 'supported'), 0)
        self.assertIn('method=Deflate', p.stdout)
        dest = self.root / 'deflate'
        p = self.run_tool('7z-extract', FIX / 'deflate.7z', dest)
        self.assertEqual(self.field(p.stdout, 'status'), UNSUPPORTED)
        self.assertFalse(dest.exists())  # nada criado antes de saber que não dá

    def test_7z_damaged_is_reported_and_keeps_no_partial(self):
        dest = self.root / 'd'
        p = self.run_tool('7z-extract', FIX / 'danificado.7z', dest)
        self.assertEqual(self.field(p.stdout, 'status'), CORRUPT)
        self.assertEqual([x for x in dest.rglob('*.sfm-part')], [])

    def test_7z_cancel_keeps_no_partial(self):
        dest = self.root / 'c'
        p = self.run_tool('7z-cancel', FIX / 'lzma2.7z', dest)
        self.assertEqual(self.field(p.stdout, 'status'), CANCELLED)
        self.assertEqual([x for x in dest.rglob('*.sfm-part')], [])

    def test_7z_refuses_existing_destination(self):
        dest = self.root / 'existe'
        dest.mkdir()
        (dest / 'meu.txt').write_text('pessoal')
        p = self.run_tool('7z-extract', FIX / 'lzma2.7z', dest)
        self.assertEqual(self.field(p.stdout, 'status'), IOERR)
        self.assertEqual(self.field(p.stdout, 'created'), 0)
        self.assertEqual((dest / 'meu.txt').read_text(), 'pessoal')

    def test_7z_not_an_archive(self):
        bogus = self.root / 'falso.7z'
        bogus.write_bytes(b'isto nao e um 7z' * 100)
        p = self.run_tool('7z-inspect', bogus)
        self.assertEqual(self.field(p.stdout, 'status'), CORRUPT)
        truncated = self.root / 'cortado.7z'
        truncated.write_bytes((FIX / 'lzma2.7z').read_bytes()[:5000])
        p = self.run_tool('7z-inspect', truncated)
        self.assertNotEqual(self.field(p.stdout, 'status'), OK)

    # ------------------------------------------------------------ ZIP com senha

    def test_zip_password_variants(self):
        for name, small in (('zipcrypto', False), ('aes256', False), ('aes128-stored', True)):
            with self.subTest(name=name):
                self.assertEqual(self.field(self.run_tool('zip-check', FIX / f'{name}.zip', PASSWORD).stdout, 'check'), 1)
                self.assertEqual(self.field(self.run_tool('zip-check', FIX / f'{name}.zip', 'outra').stdout, 'check'), 0)
                dest = self.root / name
                p = self.run_tool('zip-extract', FIX / f'{name}.zip', dest, PASSWORD)
                self.assertEqual(p.returncode, 0, p.stdout)
                self.assertEqual(self.field(p.stdout, 'skipped'), 0)
                self.assert_tree(dest, small=small, dirs=False)

    def test_zip_wrong_or_missing_password(self):
        p = self.run_tool('zip-extract', FIX / 'aes256.zip', self.root / 'w', 'errada')
        self.assertNotEqual(p.returncode, 0)
        self.assertEqual(self.field(p.stdout, 'wrong'), 1)
        self.assertEqual([x for x in (self.root / 'w').rglob('*.sfm-part')], [])
        p = self.run_tool('zip-extract', FIX / 'zipcrypto.zip', self.root / 'z', 'errada')
        self.assertNotEqual(p.returncode, 0)
        self.assertEqual(self.field(p.stdout, 'wrong'), 1)
        # Sem senha: comportamento antigo, os itens protegidos são pulados.
        p = self.run_tool('zip-extract', FIX / 'aes256.zip', self.root / 'n')
        self.assertEqual(p.returncode, 0)
        self.assertEqual(self.field(p.stdout, 'skipped'), len(tree()))

    def test_zip_aes_tampered_data_fails_authentication(self):
        data = bytearray((FIX / 'aes256.zip').read_bytes())
        data[len(data) // 2] ^= 0x01
        bad = self.root / 'mexido.zip'
        bad.write_bytes(bytes(data))
        p = self.run_tool('zip-extract', bad, self.root / 'm', PASSWORD)
        self.assertNotEqual(p.returncode, 0)
        self.assertEqual([x for x in (self.root / 'm').rglob('*.sfm-part')], [])


if __name__ == '__main__':
    unittest.main()
