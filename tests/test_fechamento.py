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
        # ZIP com senha (0.17.3): Cancelar primeiro; o foco vai para digitar a senha.
        self.assertIn('{"Cancelar", "Digitar a senha", "Extrair só os que não têm senha"}, 1', main)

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
        # Instalação de jogos (0.12.0): o estado precisa ser honesto até o teste no console.
        self.assertIn('ainda não testado no Switch', readme)
        self.assertIn('Não suportados', readme)  # 7z (RAR local suportado via UnRAR)
        self.assertNotIn('0.10.16 experimental', readme)
        self.assertNotIn('instalação de pacotes de jogos,', readme)

    def test_menus_without_duplicated_commands(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        # Conta do Drive: um rótulo por ação, sem itens repetidos na tela.
        self.assertEqual(main.count('"Reconectar conta salva"'), 1)
        self.assertEqual(main.count('"Abrir o Google Drive neste painel"'), 1)
        # Sem itens "Voltar" duplicando o B em menus de navegação.
        self.assertNotIn('"Manter ativo / Voltar"', main)
        self.assertNotIn('"Atividades e direções"', main)
        self.assertNotIn('propsMenu', main)
        # Rótulos únicos para a mesma tela.
        self.assertNotIn('Ordenar e pesquisar', main)
        self.assertNotIn('Seleção avançada', main)
        self.assertNotIn('Atualizar as listas', main)
        # Confirmação destrutiva força Cancelar; diálogo de escolha respeita
        # o foco pedido (extrair/compactar começam na ação, não em Cancelar).
        help_h = (ROOT / 'include/ui/help.h').read_text()
        self.assertIn('options.size() == 2 && options.front() == "Cancelar"', help_h)

    def test_pacote_missao1_rotulos_e_conexoes(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        nav = (ROOT / 'include/ui/navigation.h').read_text()
        # Drive: nomes novos com subtítulo nas descrições.
        self.assertIn('add("Conectar", Act::Simple)', main)
        self.assertNotIn('"Acesso simplificado"', main)
        self.assertNotIn('Adicionar arquivos do meu Drive', main)
        self.assertIn('"Liberar novos arquivos"', main)
        self.assertIn('Escolha seus arquivos', main)
        self.assertIn('drive-primeira-liberacao.txt', main)
        self.assertIn('appletSetMediaPlaybackState(true)', main)
        self.assertIn('appletSetMediaPlaybackState(false)', main)
        self.assertIn('const u64 pace = g_transfer.smooth ? 120 : 300;', main)
        self.assertIn('now - g_lastUI < pace', main)
        self.assertNotIn('"Acesso completo (avançado)"', main)
        self.assertNotIn('Entrar (modo simples)', main)
        help_h = (ROOT / 'include/ui/help.h').read_text()
        self.assertIn('Só pasta do app + arquivos liberados', help_h)
        # − abre a tela Início (Conexões segue existindo), sem Sair; sair continua no +.
        quick = main[main.index('static void quickMenu(bool operationActive) {'):main.index('static bool freeSpaceMenu')]
        self.assertIn('modal("Durante a operação"', quick)
        self.assertNotIn('Sair do aplicativo', quick)
        self.assertIn('"Sair do aplicativo"', nav)
        # Rodapé sem L/R; [L]/[R] no cabeçalho dos painéis.
        self.assertNotIn('"L/R", "Painel"', nav)
        self.assertIn('"−", "Início"', nav)
        self.assertIn('x < 640 ? "L" : "R"', main)
        # Rótulos ZL+Y e item do menu +.
        self.assertIn('modal("Opções de seleção"', main)
        self.assertIn('"Fila de cópias e movimentos"', nav)
        self.assertNotIn('"Painel atual"', nav)
        self.assertNotIn('"Arquivos e pastas"', main)



class PosMissao1Tests(unittest.TestCase):
    def test_index_technical_notice_only_in_log(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        self.assertNotIn('Índice incompleto; errno=', main)
        self.assertNotIn('"Índice incompleto', main)
        # O erro continua registrado no log do programa.
        self.assertIn('"INDEX","metadados"', main)

    def test_drive_only_simplified_access(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        gdrive = (ROOT / 'src/cloud/gdrive.cpp').read_text()
        header = (ROOT / 'include/gdrive.h').read_text()
        self.assertNotIn('Acesso completo', main)
        self.assertNotIn('loginServer', main + gdrive + header)
        self.assertNotIn('auth/drive"', gdrive)
        self.assertIn('legacyFullSessionInvalidated', gdrive)
        self.assertIn('sessao-acesso-completo-invalidada', gdrive)
        for doc in ('README.md', 'docs/GOOGLE_DRIVE.md', 'PRIVACY.md',
                    'release-notes/v0.11.0.md'):
            text = (ROOT / doc).read_text()
            self.assertNotIn('auth/drive`', text.replace('auth/drive.file`', ''), doc)

    def test_r3_toggles_drive_and_sd_preserving_view(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        self.assertIn('HidNpadButton_StickR', main)
        self.assertIn('"R3: Drive"', main)
        self.assertIn('"R3: microSD"', main)
        self.assertIn('driveView', main)
        self.assertIn('sdView', main)


if __name__ == '__main__':
    unittest.main()


class CorrecaoDriveFat32Tests(unittest.TestCase):
    def test_drive_panel_warns_manual_files_invisible(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        # 0.17: aviso curto no painel e caminho visível pelo assistente Adicionar.
        self.assertIn('Só aparecem aqui os arquivos que você liberou.', main)
        self.assertIn('Adicionar › Do meu Google Drive', main)
        self.assertIn('Escolha no celular quais arquivos do Drive vão aparecer aqui.', main)
        # Banner compacto só no painel Drive com itens; lista deslocada e toque alinhado.
        self.assertIn('int listTop() const { return LIST_TOP + (drive && !items.empty() ? ROW_H : 0); }', main)
        self.assertGreaterEqual(main.count('p.listTop()'), 2)  # desenho e toque usam a mesma conta


class LargeFileDialogTests(unittest.TestCase):
    def test_dialog_design_and_wiring(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        header = (ROOT / 'include/core/large_file.h').read_text()
        self.assertIn('Arquivo maior que 4 GiB', header)
        self.assertIn('seguro em cartões exFAT, mas', header)
        self.assertIn('pode falhar ou corromper dados em FAT32. Deseja continuar?', header)
        self.assertIn('Não mostrar este aviso novamente', main)
        self.assertIn('"Seguir mesmo assim"', main)
        # Cancelar primeiro = foco inicial; caixinha alterna e reabre.
        self.assertIn('{"Cancelar",', main)
        self.assertIn('aviso-arquivo-grande.txt', main)
        self.assertIn('Aviso de arquivo maior que 4 GiB: ', main)  # reativável em Sistema
        for context in ('download-drive', 'extracao-zip', 'extracao-rar', 'copia-local'):
            self.assertIn(context, main)
        # Log sempre, mesmo com aviso desativado.
        self.assertIn('"ARQUIVO-GRANDE"', main)
        # Backend não bloqueia mais: quem decide é o usuário no diálogo.
        for path in ('src/cloud/gdrive.cpp', 'src/archives/zipx.cpp',
                     'src/archives/rar_extract.cpp'):
            self.assertNotIn('limite-fat32', (ROOT / path).read_text(), path)
            self.assertNotIn('nao cabe no formato FAT32', (ROOT / path).read_text(), path)

    def test_large_file_logic_compiles_and_behaves(self):
        import subprocess, tempfile
        code = r'''
#include "core/large_file.h"
#include <cassert>
int main() {
    using namespace sfm::largefile;
    assert(!exceedsFat32(0xFFFFFFFFull));
    assert(exceedsFat32(0x100000000ull));
    assert(shouldWarn(0x100000000ull, false));
    assert(!shouldWarn(0x100000000ull, true));
    assert(!shouldWarn(1024, false));
    assert(parseSuppressed(serializeSuppressed(true)));
    assert(!parseSuppressed(serializeSuppressed(false)));
}
'''
        with tempfile.TemporaryDirectory() as d:
            src = Path(d) / 't.cpp'; src.write_text(code)
            subprocess.run(['g++', '-std=c++17', '-I', str(ROOT / 'include'),
                            str(src), '-o', str(Path(d) / 't')], check=True)
            subprocess.run([str(Path(d) / 't')], check=True)


class UserTextJargonTests(unittest.TestCase):
    def test_no_jargon_in_user_facing_strings(self):
        import re
        terms = re.compile(
            r'credencial|\btoken\b|escopo|\bPicker\b|\bgrant\b|\bcache\b|'
            r'\bbuffer\b|\bCWD\b|\bPWD\b|modo simples|modo completo|'
            r'acesso simplificado|acesso completo|conexão simples|'
            r'\bOAuth\b|\bAPI\b|client id|\berrno\b|\bHTTP\b|'
            r'refresh token|\bendpoint\b|\btimeout\b|\bpayload\b', re.I)
        # Telas de diagnóstico explícitas ("Detalhes técnicos", diagnóstico
        # de registros/propriedades) podem mostrar o detalhe técnico.
        diagnostic = ('Logger errno=', 'g_migrationState.code', 'issue.code',
                      'item.sizeError', 'item.sizeCatalog', 'migration.code', '"API Drive"',
                      'descritor fstat', 'catálogo stat')
        offenders = []
        # Telas/menus/ajuda: todos os literais são texto ao usuário.
        for rel in ('src/app/main.cpp', 'include/ui/help.h',
                    'include/ui/navigation.h', 'src/updates/update_service.cpp'):
            for i, line in enumerate((ROOT / rel).read_text().splitlines(), 1):
                if line.strip().startswith('//'):
                    continue
                if any(marker in line for marker in diagnostic):
                    continue
                for lit in re.findall(r'"(?:\\.|[^"\\])*"', line):
                    if terms.search(lit):
                        offenders.append(f'{rel}:{i}: {lit}')
        # Drive: só mensagens de erro ao usuário (setErr/storageError).
        for i, line in enumerate((ROOT / 'src/cloud/gdrive.cpp').read_text().splitlines(), 1):
            if 'setErr(' in line or 'storageError(' in line:
                for lit in re.findall(r'"(?:\\.|[^"\\])*"', line):
                    if terms.search(lit):
                        offenders.append(f'src/cloud/gdrive.cpp:{i}: {lit}')
        # ZIP/atualizador: mensagens de erro ao usuário (g_err/error=/fail().
        for rel, markers in (('src/archives/zipx.cpp', ('g_err =', 'g_err +=')),
                             ('src/network/update_http.cpp', ('error =', 'fail(')),
                             ('src/updates/update_core.cpp', ('fail(error',))):
            for i, line in enumerate((ROOT / rel).read_text().splitlines(), 1):
                if any(marker in line for marker in markers):
                    for lit in re.findall(r'"(?:\\.|[^"\\])*"', line):
                        if terms.search(lit):
                            offenders.append(f'{rel}:{i}: {lit}')
        self.assertEqual(offenders, [])
        gdrive = (ROOT / 'src/cloud/gdrive.cpp').read_text()
        self.assertIn('O Google recusou a conexão. Tente de novo mais tarde.', gdrive)


class ModalLayoutTests(unittest.TestCase):
    """Layout anti-corte/anti-oscilação de todos os modais (1280x720)."""

    def test_modal_widths_within_screen_margins(self):
        renderer = (ROOT / 'include/ui/renderer.h').read_text()
        self.assertIn('MODAL_MAX_W = W * 85 / 100', renderer)
        dialog = (ROOT / 'include/ui/dialog.h').read_text()
        self.assertIn('maxWidth = 1040', dialog)
        self.assertIn('static_assert(maxWidth <= 1280 * 85 / 100', dialog)
        about = (ROOT / 'src/ui/about_view.cpp').read_text()
        self.assertIn('fillRound(96, 22, MODAL_MAX_W, 676', about)
        self.assertNotIn('1160', about)
        main = (ROOT / 'src/app/main.cpp').read_text()
        # Login e Picker: mesma caixa estável, dentro da margem.
        self.assertEqual(main.count('const int bw = 880, bh = 520'), 2)
        self.assertNotIn('int bw = 900, bh = 500', main)

    def test_long_texts_wrap_instead_of_truncating(self):
        main = (ROOT / 'src/app/main.cpp').read_text()
        # Nota do login, nota/erro do Picker, banner e pasta vazia quebram.
        self.assertGreaterEqual(main.count('drawWrapped('), 8)
        self.assertNotIn('fitText(fS, "Último erro: "', main)
        renderer = (ROOT / 'src/ui/renderer.cpp').read_text()
        self.assertIn('int drawWrapped(', renderer)
        guide = (ROOT / 'src/ui/guide.cpp').read_text()
        self.assertIn('drawWrapped(fM, chapter < 0', guide)
        splash = (ROOT / 'src/ui/splash_view.cpp').read_text()
        self.assertIn('drawWrapped(fM, phase', splash)

    def test_stable_panel_and_redraw_only_on_change(self):
        panel = (ROOT / 'src/ui/operation_panel.cpp').read_text()
        self.assertIn('width_ = 880;', panel)
        self.assertIn('std::clamp(cursor + 24, 520, H - 80)', panel)
        main = (ROOT / 'src/app/main.cpp').read_text()
        self.assertIn('long lastRemaining = -1; // por sessão', main)
        self.assertNotIn('static long lastRemaining', main)
        self.assertIn('signature != lastDrawn', main)
        self.assertIn('signature == lastBusy', main)
        self.assertIn('signature == lastProgress', main)
