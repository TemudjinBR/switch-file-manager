# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:404 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:405 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:412 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:429 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:436 | drawPane | drawText | db |
| 6 | src/app/main.cpp:439 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:441 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:458 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:459 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:465 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:475 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:478 | drawMain | drawText | t |
| 13 | src/app/main.cpp:489 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:492 | drawMain | drawText | g_updateNotice |
| 15 | src/app/main.cpp:651 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:663 | message | modal | title |
| 17 | src/app/main.cpp:739 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:762 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:810 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:822 | driveNetworkPump | showBusy | g_driveBusyText |
| 21 | src/app/main.cpp:876 | reloadBoth | modal | "Retomada indisponivel" |
| 22 | src/app/main.cpp:896 | driveLoad | showBusy | "Carregando o Google Drive..." |
| 23 | src/app/main.cpp:901 | driveLoad | message | "Google Drive" |
| 24 | src/app/main.cpp:933 | ensureDriveLogin | message | "Sem rede" |
| 25 | src/app/main.cpp:937 | ensureDriveLogin | showBusy | "Conectando ao Google Drive..." |
| 26 | src/app/main.cpp:942 | ensureDriveLogin | message | "Conta preservada" |
| 27 | src/app/main.cpp:949 | ensureDriveLogin | message | "Erro" |
| 28 | src/app/main.cpp:968 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 29 | src/app/main.cpp:980 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 30 | src/app/main.cpp:981 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 31 | src/app/main.cpp:983 | ensureDriveLogin | drawText | url |
| 32 | src/app/main.cpp:984 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 33 | src/app/main.cpp:985 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 34 | src/app/main.cpp:986 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 35 | src/app/main.cpp:988 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 36 | src/app/main.cpp:990 | ensureDriveLogin | drawText | "B  Cancelar" |
| 37 | src/app/main.cpp:1136 | doExtractZip | message | "ZIP" |
| 38 | src/app/main.cpp:1138 | doExtractZip | modal | "ZIP com senha" |
| 39 | src/app/main.cpp:1153 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 40 | src/app/main.cpp:1155 | doExtractZip | message | "Concluído" |
| 41 | src/app/main.cpp:1160 | doCompressZip | message | "ZIP" |
| 42 | src/app/main.cpp:1179 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 43 | src/app/main.cpp:1184 | showZipInfo | message | "ZIP" |
| 44 | src/app/main.cpp:1185 | showZipInfo | message | baseName(zipPath) |
| 45 | src/app/main.cpp:1250 | doProperties | message | title |
| 46 | src/app/main.cpp:1252 | doProperties | message | title |
| 47 | src/app/main.cpp:1264 | doProperties | message | "Cancelado" |
| 48 | src/app/main.cpp:1268 | doProperties | message | title |
| 49 | src/app/main.cpp:1273 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 50 | src/app/main.cpp:1285 | doSpaceAnalyzer | message | "Cancelado" |
| 51 | src/app/main.cpp:1291 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 52 | src/app/main.cpp:1299 | std::sort | modal | "Maiores itens" |
| 53 | src/app/main.cpp:1307 | propsMenu | modal | "Propriedades e espaço" |
| 54 | src/app/main.cpp:1320 | doCopyMove | message | "Aviso" |
| 55 | src/app/main.cpp:1324 | doCopyMove | message | "Movimentação protegida" |
| 56 | src/app/main.cpp:1328 | doCopyMove | message | "Aviso" |
| 57 | src/app/main.cpp:1344 | doCopyMove | showBusy | "Analisando pastas e arquivos do Drive..." |
| 58 | src/app/main.cpp:1351 | doCopyMove | message | "Google Drive" |
| 59 | src/app/main.cpp:1422 | doCopyMove | message | "Cancelado" |
| 60 | src/app/main.cpp:1426 | doCopyMove | message | "Atenção" |
| 61 | src/app/main.cpp:1428 | doCopyMove | message | "Concluído" |
| 62 | src/app/main.cpp:1437 | doDelete | modal | "Apagar" |
| 63 | src/app/main.cpp:1438 | doDelete | showBusy | "Apagando..." |
| 64 | src/app/main.cpp:1443 | doDelete | message | "Atenção" |
| 65 | src/app/main.cpp:1446 | doDelete | modal | "Apagar" |
| 66 | src/app/main.cpp:1449 | doDelete | modal | "Pasta importante" |
| 67 | src/app/main.cpp:1460 | doDelete | message | "Exclusão incompleta" |
| 68 | src/app/main.cpp:1471 | doRename | message | "Nome inválido" |
| 69 | src/app/main.cpp:1474 | doRename | showBusy | "Renomeando..." |
| 70 | src/app/main.cpp:1475 | doRename | message | "Erro" |
| 71 | src/app/main.cpp:1477 | doRename | message | "Já existe" |
| 72 | src/app/main.cpp:1479 | doRename | message | "Erro" |
| 73 | src/app/main.cpp:1491 | doMkdir | message | "Nome inválido" |
| 74 | src/app/main.cpp:1493 | doMkdir | showBusy | "Criando a pasta..." |
| 75 | src/app/main.cpp:1495 | doMkdir | message | "Erro" |
| 76 | src/app/main.cpp:1497 | doMkdir | message | "Erro" |
| 77 | src/app/main.cpp:1511 | launchNro | message | "Não disponível" |
| 78 | src/app/main.cpp:1519 | launchNro | message | "Não foi possível abrir" |
| 79 | src/app/main.cpp:1541 | openCur | modal | "Arquivo ZIP" |
| 80 | src/app/main.cpp:1545 | openCur | message | "ZIP" |
| 81 | src/app/main.cpp:1549 | openCur | modal | "Abrir programa" |
| 82 | src/app/main.cpp:1552 | openCur | message | e.name |
| 83 | src/app/main.cpp:1554 | openCur | message | e.name |
| 84 | src/app/main.cpp:1603 | logoutAll | message | "Google Drive" |
| 85 | src/app/main.cpp:1612 | restoreDriveForMenu | showBusy | "Restaurando conta Google Drive..." |
| 86 | src/app/main.cpp:1631 | cloudMenu | modal | "Google Drive e conta" |
| 87 | src/app/main.cpp:1637 | cloudMenu | message | "Conta preservada" |
| 88 | src/app/main.cpp:1646 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 89 | src/app/main.cpp:1648 | cloudMenu | message | "Google Drive" |
| 90 | src/app/main.cpp:1652 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 91 | src/app/main.cpp:1654 | cloudMenu | message | "Google Drive" |
| 92 | src/app/main.cpp:1656 | cloudMenu | message | "Google Drive" |
| 93 | src/app/main.cpp:1659 | cloudMenu | modal | "Desconectar conta" |
| 94 | src/app/main.cpp:1661 | cloudMenu | modal | "Trocar de conta" |
| 95 | src/app/main.cpp:1665 | cloudMenu | modal | "Esquecer esta conta" |
| 96 | src/app/main.cpp:1667 | cloudMenu | message | "Google Drive" |
| 97 | src/app/main.cpp:1675 | goToPath | message | "Pasta não encontrada" |
| 98 | src/app/main.cpp:1690 | clearFavorites | modal | "Limpar favoritos" |
| 99 | src/app/main.cpp:1695 | clearFavorites | message | "Favoritos preservados" |
| 100 | src/app/main.cpp:1701 | clearFavorites | message | "Favoritos preservados" |
| 101 | src/app/main.cpp:1707 | clearFavorites | message | "Favoritos" |
| 102 | src/app/main.cpp:1713 | favoritesList | message | "Favoritos" |
| 103 | src/app/main.cpp:1717 | favoritesList | modal | "Favoritos" |
| 104 | src/app/main.cpp:1721 | favoritesList | modal | baseName(g_favs\[r\]) |
| 105 | src/app/main.cpp:1734 | historyList | message | "Pastas recentes" |
| 106 | src/app/main.cpp:1739 | historyList | modal | "Pastas recentes" |
| 107 | src/app/main.cpp:1746 | historyList | modal | "Limpar o histórico" |
| 108 | src/app/main.cpp:1764 | favMenu | modal | "Favoritos e histórico" |
| 109 | src/app/main.cpp:1771 | favMenu | message | "Favoritos" |
| 110 | src/app/main.cpp:1775 | favMenu | message | "Favoritos" |
| 111 | src/app/main.cpp:1780 | favMenu | message | "Favoritos" |
| 112 | src/app/main.cpp:1798 | sortMenu | modal | "Ordenar e buscar" |
| 113 | src/app/main.cpp:1826 | sortMenu | message | "Diagnóstico de tamanhos" |
| 114 | src/app/main.cpp:1848 | selectionMenu | modal | "Seleção múltipla" |
| 115 | src/app/main.cpp:1891 | enqueueTransfer | message | "Fila local" |
| 116 | src/app/main.cpp:1895 | enqueueTransfer | message | "Fila" |
| 117 | src/app/main.cpp:1897 | enqueueTransfer | message | "Fila" |
| 118 | src/app/main.cpp:1900 | enqueueTransfer | message | "Fila cheia" |
| 119 | src/app/main.cpp:1908 | enqueueTransfer | message | "Adicionado à fila" |
| 120 | src/app/main.cpp:1912 | runTransferQueue | message | "Fila vazia" |
| 121 | src/app/main.cpp:1941 | runTransferQueue | message | "Fila interrompida" |
| 122 | src/app/main.cpp:1943 | runTransferQueue | message | "Fila concluída" |
| 123 | src/app/main.cpp:1953 | transferQueueMenu | modal | "Fila de transferências" |
| 124 | src/app/main.cpp:1967 | transferQueueMenu | message | "Fila vazia" |
| 125 | src/app/main.cpp:1976 | transferQueueMenu | modal | "Tarefas pendentes" |
| 126 | src/app/main.cpp:1979 | transferQueueMenu | modal | "Limpar fila" |
| 127 | src/app/main.cpp:1982 | transferQueueMenu | message | "Fila limpa" |
| 128 | src/app/main.cpp:1989 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 129 | src/app/main.cpp:1996 | wifiMenu | modal | "Servidor FTP" |
| 130 | src/app/main.cpp:2007 | wifiMenu | modal | "Autorizar FTP" |
| 131 | src/app/main.cpp:2014 | wifiMenu | message | "FTP indisponível" |
| 132 | src/app/main.cpp:2017 | wifiMenu | modal | "Servidor FTP ativo" |
| 133 | src/app/main.cpp:2023 | wifiMenu | modal | "Parar servidor FTP" |
| 134 | src/app/main.cpp:2041 | downloadsMenu | message | "Downloads do Drive" |
| 135 | src/app/main.cpp:2049 | downloadsMenu | message | "Downloads do Drive" |
| 136 | src/app/main.cpp:2058 | downloadsMenu | modal | "Downloads do Drive" |
| 137 | src/app/main.cpp:2067 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 138 | src/app/main.cpp:2072 | downloadsMenu | modal | "Download do Google Drive" |
| 139 | src/app/main.cpp:2095 | downloadsMenu | message | "Downloads do Drive" |
| 140 | src/app/main.cpp:2099 | downloadsMenu | message | "Downloads do Drive" |
| 141 | src/app/main.cpp:2119 | sfm::migration::run | drawText | "Verificando a organização dos dados" |
| 142 | src/app/main.cpp:2120 | sfm::migration::run | drawText | phase.name |
| 143 | src/app/main.cpp:2122 | sfm::migration::run | drawText | "Verificação finalizada — 100%" |
| 144 | src/app/main.cpp:2127 | sfm::migration::run | drawText | std::to_string(count) + " / " + std::to_string(phase.total) +                              " arquivos conferidos — " + std::to_string(percent) + "%" |
| 145 | src/app/main.cpp:2135 | sfm::migration::run | drawText | "Em andamento " + std::string((now / 250) % 4 + 1, '.') + "" |
| 146 | src/app/main.cpp:2137 | sfm::migration::run | drawText | "Aguarde. Os dados anteriores permanecem preservados." |
| 147 | src/app/main.cpp:2157 | logsMenu | modal | "Migração e logs" |
| 148 | src/app/main.cpp:2163 | logsMenu | message | "Dados da sessão" |
| 149 | src/app/main.cpp:2165 | logsMenu | message | "Detalhes técnicos" |
| 150 | src/app/main.cpp:2179 | logsMenu | message | "Verificação da migração" |
| 151 | src/app/main.cpp:2183 | executablePath | message | "Caminho do NRO em execução" |
| 152 | src/app/main.cpp:2187 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 153 | src/app/main.cpp:2202 | buildMenu | showBusy | "Conferindo NROs, somente leitura..." |
| 154 | src/app/main.cpp:2208 | buildMenu | message | "Copias do aplicativo" |
| 155 | src/app/main.cpp:2220 | buildMenu | modal | "Copias do aplicativo" |
| 156 | src/app/main.cpp:2232 | buildMenu | message | "Metadados da copia" |
| 157 | src/app/main.cpp:2278 | performUpdateAction | message | "Consulta não executada" |
| 158 | src/app/main.cpp:2284 | performUpdateAction | modal | "Verificar atualizações" |
| 159 | src/app/main.cpp:2289 | performUpdateAction | message | "Informações técnicas" |
| 160 | src/app/main.cpp:2296 | performUpdateAction | message | "Notas da versão" |
| 161 | src/app/main.cpp:2298 | performUpdateAction | modal | "Baixar atualização" |
| 162 | src/app/main.cpp:2302 | performUpdateAction | message | "Atualizações" |
| 163 | src/app/main.cpp:2309 | performUpdateAction | message | "Instalação bloqueada" |
| 164 | src/app/main.cpp:2312 | performUpdateAction | message | "Atualizações" |
| 165 | src/app/main.cpp:2314 | performUpdateAction | message | "Canal diferente" |
| 166 | src/app/main.cpp:2315 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 167 | src/app/main.cpp:2322 | performUpdateAction | message | "Auxiliar inválido" |
| 168 | src/app/main.cpp:2336 | performUpdateAction | message | "Rollback" |
| 169 | src/app/main.cpp:2345 | performUpdateAction | message | "Atualizações" |
| 170 | src/app/main.cpp:2347 | performUpdateAction | modal | "Canal de atualização" |
| 171 | src/app/main.cpp:2353 | performUpdateAction | message | "Atualizações" |
| 172 | src/app/main.cpp:2363 | updatesMenu | modal | "Atualizações" |
| 173 | src/app/main.cpp:2380 | updatesMenu | message | "Informações técnicas" |
| 174 | src/app/main.cpp:2384 | updatesMenu | modal | "Download e instalação" |
| 175 | src/app/main.cpp:2410 | extractSelectedZips | message | "ZIP" |
| 176 | src/app/main.cpp:2416 | extractSelectedZips | message | "ZIP" |
| 177 | src/app/main.cpp:2421 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 178 | src/app/main.cpp:2426 | extractSelectedZips | message | "ZIP" |
| 179 | src/app/main.cpp:2450 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 180 | src/app/main.cpp:2461 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 181 | src/app/main.cpp:2467 | filesAndFoldersMenu | message | "Pasta atual" |
| 182 | src/app/main.cpp:2484 | transfersMenu | modal | "Transferências" |
| 183 | src/app/main.cpp:2500 | transfersMenu | message | "Atividades e direções" |
| 184 | src/app/main.cpp:2545 | ~Reset | modal | "Menu rápido" |
| 185 | src/app/main.cpp:2557 | ~Reset | message | "Operação em andamento" |
| 186 | src/app/main.cpp:2572 | organizationMenu | modal | "Organização" |
| 187 | src/app/main.cpp:2604 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 188 | src/app/main.cpp:2612 | systemMenu | modal | "Sistema" |
| 189 | src/app/main.cpp:2628 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 190 | src/app/main.cpp:2682 | actionsMenu | modal | "Ações — seleção" |
| 191 | src/app/main.cpp:2688 | actionsMenu | message | "Seleção alterada" |
| 192 | src/app/main.cpp:2702 | actionsMenu | modal | "Compactar em ZIP" |
| 193 | src/app/main.cpp:2827 | main | message | "Instalação / cópias preservadas" |
| 194 | src/app/main.cpp:2829 | main | message | "Verificação da migração" |
| 195 | src/app/main.cpp:2831 | main | modal | "Migração não concluída" |
| 196 | src/app/main.cpp:2834 | main | message | "Detalhes técnicos" |
| 197 | src/app/main.cpp:2883 | main | message | "Auxiliar nao iniciado" |
| 198 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 199 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 200 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 201 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 202 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 203 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 204 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 205 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 206 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 207 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 208 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 209 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 210 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 211 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 212 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 213 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 214 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 215 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 216 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 217 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 218 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 219 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 220 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 221 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 222 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 223 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 224 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 225 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 226 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 227 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 228 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 229 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 230 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 231 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 232 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 233 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 234 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 235 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 236 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 237 | src/ui/operation_panel.cpp:29 | OperationPanel::draw | drawText | headings\[i\] |
| 238 | src/ui/operation_panel.cpp:30 | OperationPanel::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 239 | src/ui/operation_panel.cpp:33 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 240 | src/ui/operation_panel.cpp:39 | OperationPanel::draw | drawText | std::to_string(int(ratio * 100)) + "%" |
| 241 | src/ui/operation_panel.cpp:41 | OperationPanel::draw | drawText | "Em andamento — total ainda desconhecido" |
| 242 | src/ui/operation_panel.cpp:42 | OperationPanel::draw | drawText | quick ? "− Menu rápido  \|  + Menu após operação  \|  ZR Detalhes"                    : "Aguarde a conclusão desta etapa." |
| 243 | src/ui/operation_panel.cpp:48 | OperationPanel::draw | drawText | "B  Cancelar" |
| 244 | src/ui/operation_panel.cpp:52 | OperationPanel::draw | drawText | paused ? "X  Continuar" : "X  Pausar" |
| 245 | src/ui/operation_panel.cpp:57 | OperationPanel::draw | drawText | "←" |
| 246 | src/ui/operation_panel.cpp:58 | OperationPanel::draw | drawText | "→" |
