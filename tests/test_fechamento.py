"""Regressões do fechamento v0.11.0: confiabilidade, interface e página."""
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]


class FechamentoTests(unittest.TestCase):
    def test_copy_and_extract_sync_before_success(self):
        operations = (ROOT / 'src/storage/operations.cpp').read_text()
        zipx = (ROOT / 'src/archives/zipx.cpp').read_text()
        self.assertIn('fsync(fileno(out))', operations)
        self.assertIn('fsync(fileno(f))', zipx)

    def test_delete_confirmation_lists_items_and_total(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        self.assertIn('e mais ', main)
        self.assertIn('Total: " + fmtSize(totalBytes)', main)
        # Foco inicial em Cancelar nas confirmações destrutivas.
        self.assertIn('{"Cancelar", "Apagar"}, 0', main)
        self.assertIn('{"Cancelar", "Continuar"}, 0', main)

    def test_selection_summary_shows_total_size(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        self.assertIn('markedBytes', main)
        self.assertIn('Espaço insuficiente', main)

    def test_license_and_third_party(self):
        license_text = (ROOT / 'LICENSE').read_text()
        self.assertIn('MIT License', license_text)
        self.assertIn('TemudjinBR', license_text)
        third = (ROOT / 'THIRD_PARTY_LICENSES.md').read_text()
        for name in ('miniz', 'stb_truetype', 'libnx'):
            self.assertIn(name, third)

    def test_readme_honest_scope(self):
        readme = (ROOT / 'README.md').read_text()
        self.assertIn('Fora de escopo', readme)
        self.assertIn('Não suportados', readme)  # 7z (RAR local suportado via UnRAR)
        self.assertNotIn('0.10.16 experimental', readme)
        self.assertNotIn('instalação de pacotes de jogos,', readme)


if __name__ == '__main__':
    unittest.main()
