"""Executa main.cpp real com entrada/fonte de host e arquivos temporários."""
from pathlib import Path
import subprocess
import tempfile
import unittest

ROOT=Path(__file__).resolve().parents[1]


class FrontendTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmp=tempfile.TemporaryDirectory(prefix='sfm-frontend-build-')
        cls.binary=Path(cls.tmp.name)/'frontend'
        obj=Path(cls.tmp.name)/'miniz.o'
        subprocess.run(['gcc','-O2','-c',str(ROOT/'third_party/miniz/miniz.c'),'-o',str(obj)],check=True,capture_output=True)
        files=['tests/host/frontend.cpp','src/ui/renderer.cpp','src/ui/menu_view.cpp','src/ui/dialog.cpp','src/ui/about_view.cpp',
               'src/core/paths.cpp','src/storage/filesystem.cpp','src/storage/operations.cpp','src/security/path_policy.cpp',
               'src/security/oauth.cpp','src/archives/zipx.cpp','src/network/socket_runtime.cpp','src/network/wifi_transfer.cpp',
               'src/cloud/gdrive.cpp','src/cloud/download_manager.cpp','src/cloud/credential_store.cpp','src/diagnostics/logger.cpp',
               'src/diagnostics/build_info.cpp','src/updates/update_core.cpp','src/updates/update_service.cpp','src/network/update_http.cpp']
        subprocess.run(['python3',str(ROOT/'scripts/prepare.py')],check=True,capture_output=True)
        result=subprocess.run(['g++','-std=c++17','-O1','-pthread','-DHOST_TEST','-ffunction-sections','-fdata-sections',
                               *['-I'+str(ROOT/p) for p in ['include','tests/stubs','third_party/stb','third_party/miniz','build/generated']],
                               *[str(ROOT/p) for p in files],str(obj),'-Wl,--gc-sections','-o',str(cls.binary)],capture_output=True,text=True)
        if result.returncode: raise RuntimeError(result.stderr[-9000:])

    @classmethod
    def tearDownClass(cls):cls.tmp.cleanup()

    def run_case(self,case):
        with tempfile.TemporaryDirectory(prefix='sfm-frontend-data-') as directory:
            folder=Path(directory)/'sdmc:/fixtures';folder.mkdir(parents=True)
            (folder/'folder space').mkdir()
            for name,n in [('zebra.txt',700),('alpha.zip',20),('Beta.bin',300)]:
                (folder/name).write_bytes(b'a'*n)
            subprocess.run([str(self.binary),case],cwd=directory,check=True,timeout=20)

    def test_back_returns_one_level_in_actual_menu_chain(self):self.run_case('hierarchy')
    def test_long_menu_geometry_stays_inside_screen(self):self.run_case('layout-long')
    def test_real_zl_held_then_y_dispatch_selects_all(self):self.run_case('selection-combination')
    def test_real_sort_callback_changes_visible_file_order_without_marks(self):self.run_case('sort-size')
    def test_real_search_hides_and_clear_restores_entries(self):self.run_case('filter-clear')
