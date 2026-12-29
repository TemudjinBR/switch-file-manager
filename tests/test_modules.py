from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parent))
import os
import struct
import subprocess
import tempfile
import unittest
import zipfile

ROOT = Path(__file__).resolve().parents[1]


class ModuleTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.build = tempfile.TemporaryDirectory(prefix='sfm-host-')
        cls.binary = Path(cls.build.name) / 'modules'
        subprocess.run(['gcc', '-O2', '-c', str(ROOT / 'third_party/miniz/miniz.c'),
                        '-o', str(Path(cls.build.name) / 'miniz.o')], check=True, capture_output=True)
        import archive_build
        lzma = archive_build.lzma_objects(cls.build.name)
        sources = ['src/archives/sevenz.cpp', 'tests/host/modules.cpp', 'src/core/paths.cpp', 'src/storage/filesystem.cpp',
                   'src/security/path_policy.cpp', 'src/storage/operations.cpp', 'src/storage/big_file.cpp', 'src/diagnostics/logger.cpp', 'src/archives/zipx.cpp', 'tests/host/archive_faults.cpp']
        subprocess.run(['g++', '-std=c++17', '-Wall', '-Wextra', '-O2', '-pthread', '-I' + str(ROOT / 'include'),
                        '-I' + str(ROOT / 'third_party/miniz'), *archive_build.INCLUDES, *[str(ROOT / p) for p in sources],
                        str(Path(cls.build.name) / 'miniz.o'), *lzma, '-Wl,--wrap=fflush,--wrap=fclose,--wrap=readdir,--wrap=closedir,--wrap=mkdir,--wrap=fstat,--wrap=fsync', '-o', str(cls.binary)], check=True, capture_output=True)

    @classmethod
    def tearDownClass(cls):
        cls.build.cleanup()

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(prefix='sfm-data-')
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        (self.root / 'sdmc:').mkdir()

    def run_module(self, *args, success=True):
        p = subprocess.run([str(self.binary), *map(str, args)], cwd=self.root, capture_output=True, text=True, timeout=20)
        if success:
            self.assertEqual(p.returncode, 0, p.stderr)
        else:
            self.assertNotEqual(p.returncode, 0)
        return p

    def test_paths_and_legacy_config(self):
        p = self.run_module('paths')
        self.assertIn('sdmc:/switch/switch-manager', p.stdout)
        self.assertIn('sdmc:/switch/SwitchFileManager/logs/sfm.log', p.stdout)

    def log_path(self):
        return self.root / 'sdmc:/switch/SwitchFileManager/logs/sfm.log'

    def test_log_creation_append_and_line_safety(self):
        self.run_module('log')
        self.run_module('log')
        lines = self.log_path().read_text().splitlines()
        self.assertEqual(sum("[TESTE]" in x for x in lines), 2)
        self.assertIn(r'mensagem\nsem linha falsa', '\n'.join(lines))

    def test_log_concurrent_writes(self):
        self.run_module('parallel')
        lines = self.log_path().read_text().splitlines()
        lines=[x for x in lines if "[THREAD]" in x]
        self.assertEqual(len(lines), 400)
        self.assertEqual(len({x.split('[THREAD] ')[1] for x in lines}), 400)

    def test_log_rotation(self):
        self.run_module('rotate')
        self.assertLess(self.log_path().stat().st_size, 1024 * 1024)
        previous = Path(str(self.log_path()) + '.1')
        self.assertGreaterEqual(previous.stat().st_size, 1024 * 1024-8192)
        self.assertLess(previous.stat().st_size, 1024 * 1024 + 8192)

    def test_log_directory_error(self):
        (self.root / 'sdmc:/switch').write_text('preservar')
        p = self.run_module('log', success=False)
        self.assertIn('errno=', p.stderr)
        self.assertEqual((self.root / 'sdmc:/switch').read_text(), 'preservar')

    @unittest.skipUnless(Path('/dev/full').exists(), 'Requer /dev/full para simular disco cheio')
    def test_log_flush_error(self):
        self.log_path().parent.mkdir(parents=True)
        self.log_path().symlink_to('/dev/full')
        self.run_module('log', success=False)

    def test_zip_roundtrip(self):
        source = self.root / 'origem'
        source.mkdir()
        (source / 'vazio').mkdir()
        data = bytes(range(256)) * 4000
        (source / 'conteúdo.bin').write_bytes(data)
        archive = self.root / 'roundtrip.zip'
        self.run_module('compress', source, archive)
        with zipfile.ZipFile(archive) as z:
            self.assertEqual(z.read('origem/conteúdo.bin'), data)
        self.run_module('inspect', archive)
        dest = self.root / 'extraido'
        self.run_module('extract', archive, dest)
        self.assertEqual((dest / 'origem/conteúdo.bin').read_bytes(), data)
        self.assertTrue((dest / 'origem/vazio').is_dir())

    def test_zip_stale_part_does_not_block_and_is_preserved(self):
        # Um .sfm-part que sobrou de uma queda de energia não pode travar o ZIP
        # para sempre: o app usa o próximo nome livre e preserva o antigo.
        source = self.root / 'fonte'; source.mkdir()
        (source / 'a.txt').write_bytes(b'conteudo')
        archive = self.root / 'novo.zip'
        stale = self.root / 'novo.zip.sfm-part'; stale.write_bytes(b'antigo')
        self.run_module('compress', source, archive)
        with zipfile.ZipFile(archive) as z:
            self.assertEqual(z.read('fonte/a.txt'), b'conteudo')
            self.assertFalse(any(n.endswith('.sfm-part') for n in z.namelist()))
        self.assertEqual(stale.read_bytes(), b'antigo')
        self.assertFalse((self.root / 'novo.zip.2.sfm-part').exists())

    def test_zip_blocks_traversal(self):
        archive = self.root / 'traversal.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            for name in ('../fora', '/absoluto', 'C:\\arquivo', 'pasta\\..\\fora'):
                z.writestr(name, b'proibido')
            z.writestr('permitido.txt', b'ok')
        dest = self.root / 'destino'
        result = self.run_module('extract', archive, dest)
        self.assertEqual(result.stdout.strip(), '4')
        self.assertEqual(list(dest.iterdir()), [dest / 'permitido.txt'])
        self.assertFalse((self.root / 'fora').exists())

    def test_zip_invalid_and_cancellation(self):
        archive = self.root / 'bad.zip'
        archive.write_bytes(b'invalido')
        self.run_module('inspect', archive, success=False)
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('large.bin', b'x' * 600000)
        dest = self.root / 'cancelado'
        self.run_module('cancel-extract', archive, dest, success=False)
        self.assertFalse((dest / 'large.bin').exists())

    @unittest.skipUnless(Path('/dev/full').exists(), 'Requer /dev/full')
    def test_zip_reports_final_flush_failure(self):
        archive = self.root / 'flush.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('arquivo.txt', b'pequeno')
        dest = self.root / 'flush'
        dest.mkdir()
        (dest / 'arquivo.txt').symlink_to('/dev/full')
        self.run_module('extract', archive, dest, success=False)

    def test_local_copy_verify_and_remove_tree(self):
        source = self.root / 'original'
        (source / 'vazio').mkdir(parents=True)
        data = bytes(range(256)) * 10000
        (source / 'arquivo.bin').write_bytes(data)
        destination = self.root / 'copia'
        self.run_module('copy', source, destination)
        self.run_module('verify', source, destination)
        self.assertEqual((destination / 'arquivo.bin').read_bytes(), data)
        (destination / 'arquivo.bin').write_bytes(b'alterado')
        self.run_module('verify', source, destination, success=False)
        self.assertEqual((source / 'arquivo.bin').read_bytes(), data)
        self.run_module('remove', destination)
        self.assertFalse(destination.exists())
        self.assertTrue(source.exists())

    def test_local_copy_preserves_existing_destination(self):
        source = self.root / 'origem.bin'; source.write_bytes(b'origem')
        dest = self.root / 'destino.bin'; dest.write_bytes(b'preservar')
        self.run_module('copy', source, dest, success=False)
        self.assertEqual(dest.read_bytes(), b'preservar')
        self.assertEqual(source.read_bytes(), b'origem')

    def test_local_copy_cancellation_cleans_only_partial(self):
        source = self.root / 'original'
        source.mkdir()
        (source / 'grande.bin').write_bytes(b'x' * 3000000)
        dest = self.root / 'parcial'
        self.run_module('cancel-copy', source, dest, success=False)
        self.assertFalse(dest.exists())
        self.assertEqual((source / 'grande.bin').stat().st_size, 3000000)


    def test_local_copy_cleanup_preserves_foreign_content(self):
        source = self.root / 'original'
        source.mkdir()
        (source / 'grande.bin').write_bytes(b'x' * 3000000)
        dest = self.root / 'destino'
        self.run_module('foreign-copy', source, dest, success=False)
        # O que o FTP publicou durante a cópia não é apagado pela limpeza;
        # o parcial da própria cópia, sim.
        self.assertEqual((dest / 'do-ftp.txt').read_bytes(), b'conteudo-ftp')
        self.assertFalse((dest / 'grande.bin').exists())

    def test_rar_stage_fsync_failure_does_not_publish(self):
        env = os.environ.copy(); env['SFM_ARCHIVE_FAULT'] = 'fsync'
        result = subprocess.run([str(self.binary), 'rar-stage', str(self.root)],
                                cwd=self.root, env=env, capture_output=True, text=True, timeout=20)
        self.assertEqual(result.returncode, 3, result.stderr)
        self.assertFalse((self.root / 'Saida').exists())
        self.run_module('rar-stage', self.root)
        self.assertEqual((self.root / 'Saida/a.txt').read_bytes(), b'A')

    def test_zip_item_over_4gib_not_blocked_by_backend(self):
        archive = self.root / 'grande.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('grande.bin', b'pequeno')
        data = bytearray(archive.read_bytes())
        central = data.find(b'PK\x01\x02')
        self.assertGreaterEqual(central, 0)
        # Tamanho descompactado no diretorio central: 5 GiB declarados.
        struct.pack_into('<I', data, central + 24, 0xFFFFFFFF)
        extra = struct.pack('<HHQQ', 0x0001, 16, 5 * 1024 ** 3, 7)
        name_len, extra_len, comment_len = struct.unpack_from('<HHH', data, central + 28)
        insert_at = central + 46 + name_len + extra_len
        data[insert_at:insert_at] = extra
        struct.pack_into('<H', data, central + 30, extra_len + len(extra))
        end = data.rfind(b'PK\x05\x06')
        cd_size, = struct.unpack_from('<I', data, end + 12)
        struct.pack_into('<I', data, end + 12, cd_size + len(extra))
        archive.write_bytes(bytes(data))
        dest = self.root / 'extraido'
        # Sem bloqueio de backend (a UI avisa antes): a extracao tenta,
        # falha na conferencia e limpa o parcial.
        result = self.run_module('extract', archive, dest, success=False)
        self.assertNotIn('FAT32', result.stderr)
        self.assertFalse((dest / 'grande.bin').exists())

    def test_zip_existing_extraction_root_preserves_personal_files(self):
        archive = self.root / 'dados.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('arquivo.txt', b'novo')
        dest = self.root / 'existente'
        dest.mkdir()
        (dest / 'arquivo.txt').write_bytes(b'pessoal')
        self.run_module('extract', archive, dest, success=False)
        self.assertEqual((dest / 'arquivo.txt').read_bytes(), b'pessoal')

    def test_zip_compression_preserves_existing_archive(self):
        source = self.root / 'origem.txt'; source.write_bytes(b'dados')
        archive = self.root / 'existente.zip'; archive.write_bytes(b'arquivo-pessoal')
        self.run_module('compress', source, archive, success=False)
        self.assertEqual(archive.read_bytes(), b'arquivo-pessoal')

    def test_zip_duplicate_members_do_not_overwrite_completed_entry(self):
        archive = self.root / 'duplicado.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('arquivo:a.txt', b'primeiro')
            z.writestr('arquivo?a.txt', b'segundo')
        dest = self.root / 'extraido'
        self.run_module('extract', archive, dest, success=False)
        self.assertEqual((dest / 'arquivo_a.txt').read_bytes(), b'primeiro')

    def test_zip_compression_rejects_readdir_failure(self):
        self.compression_fault('readdir')

    def test_zip_compression_rejects_closedir_failure(self):
        self.compression_fault('closedir')

    def test_zip_compression_rejects_flush_failure(self):
        self.compression_fault('flush')

    def test_zip_compression_rejects_close_failure(self):
        self.compression_fault('close')

    def compression_fault(self, fault):
        source = self.root / 'origem'; source.mkdir()
        (source / 'dados.txt').write_bytes(b'origem-intacta')
        archive = self.root / 'novo.zip'
        env = os.environ.copy(); env['SFM_ARCHIVE_FAULT'] = fault
        result = subprocess.run([str(self.binary), 'compress', str(source), str(archive)],
                                cwd=self.root, env=env, capture_output=True, text=True, timeout=20)
        self.assertNotEqual(result.returncode, 0, result.stdout)
        self.assertFalse(archive.exists())
        self.assertEqual((source / 'dados.txt').read_bytes(), b'origem-intacta')


    def test_zip_extraction_below_sd_root_keeps_device_slash(self):
        archive = self.root / 'raiz.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('dado.txt', b'na-raiz')
        env = os.environ.copy(); env['SFM_ARCHIVE_FAULT'] = 'fsdev-root'
        result = subprocess.run([str(self.binary), 'extract', str(archive), 'sdmc:/extraido'],
                                cwd=self.root, env=env, capture_output=True, text=True, timeout=20)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual((self.root / 'sdmc:/extraido/dado.txt').read_bytes(), b'na-raiz')


    def test_zip_cancel_compress_preserves_replaced_destination(self):
        source = self.root / 'origem.bin'; source.write_bytes(b'x' * 600000)
        archive = self.root / 'cancelado.zip'
        self.run_module('swap-compress', source, archive, success=False)
        self.assertEqual(archive.read_bytes(), b'pessoal-substituto')
        self.assertEqual(source.read_bytes(), b'x' * 600000)

    def test_zip_cancel_extract_preserves_replaced_destination(self):
        archive = self.root / 'dados.zip'
        with zipfile.ZipFile(archive, 'w') as z:
            z.writestr('large.bin', b'x' * 600000)
        dest = self.root / 'extraido'
        self.run_module('swap-extract', archive, dest, success=False)
        self.assertEqual((dest / 'large.bin').read_bytes(), b'pessoal-substituto')

    def test_zip_unknown_fsdev_identity_preserves_partial_on_cancel(self):
        source = self.root / 'origem.bin'; source.write_bytes(b'x' * 600000)
        archive = self.root / 'parcial.zip'
        env = os.environ.copy(); env['SFM_ARCHIVE_FAULT'] = 'identity-unavailable'
        result = subprocess.run([str(self.binary), 'cancel-compress', str(source), str(archive)],
                                cwd=self.root, env=env, capture_output=True, text=True, timeout=20)
        self.assertNotEqual(result.returncode, 0)
        # 0.17.0: o ZIP é gravado como .sfm-part e só ganha o nome no fim;
        # cancelado, nada fica com o nome final e o parcial é apagado mesmo
        # sem identidade de arquivo (caso do fsdev no Switch).
        self.assertFalse(archive.exists())
        self.assertFalse((self.root / 'parcial.zip.sfm-part').exists())
