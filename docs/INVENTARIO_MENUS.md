# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:402 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:403 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:410 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:427 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:434 | drawPane | drawText | db |
| 6 | src/app/main.cpp:437 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:439 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:456 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:457 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:463 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:473 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:476 | drawMain | drawText | t |
| 13 | src/app/main.cpp:487 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:490 | drawMain | drawText | g_updateNotice |
| 15 | src/app/main.cpp:649 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:661 | message | modal | title |
| 17 | src/app/main.cpp:703 | drawProgressOverlay | drawText | g_pTitle |
| 18 | src/app/main.cpp:704 | drawProgressOverlay | drawText | g_pName |
| 19 | src/app/main.cpp:713 | drawProgressOverlay | drawText | pc |
| 20 | src/app/main.cpp:714 | drawProgressOverlay | drawText | fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) |
| 21 | src/app/main.cpp:718 | drawProgressOverlay | drawText | files |
| 22 | src/app/main.cpp:730 | drawProgressOverlay | drawText | stats |
| 23 | src/app/main.cpp:737 | drawProgressOverlay | drawText | state |
| 24 | src/app/main.cpp:738 | drawProgressOverlay | drawText | g_dlStatus.reason.empty() ? "Rede: " + fmtSize(g_dlStatus.networkBytes) : g_dlStatus.reason |
| 25 | src/app/main.cpp:741 | drawProgressOverlay | drawText | g_dlPaused ? "X  Continuar" : "X  Pausar" |
| 26 | src/app/main.cpp:742 | drawProgressOverlay | drawText | "B  Cancelar" |
| 27 | src/app/main.cpp:743 | drawProgressOverlay | drawText | "B: solicitar cancelamento" |
| 28 | src/app/main.cpp:744 | drawProgressOverlay | drawText | std::string("Y: ") + (wifi::running() ? "parar FTP \| " + wifi::url() : "iniciar FTP") |
| 29 | src/app/main.cpp:745 | drawProgressOverlay | drawText | "ZR Detalhes \| + Menu após operação \| − Menu rápido" |
| 30 | src/app/main.cpp:758 | tickProgress | message | "Detalhes da transferência" |
| 31 | src/app/main.cpp:777 | tickProgress | drawProgressOverlay |  |
| 32 | src/app/main.cpp:807 | showBusy | drawText | text |
| 33 | src/app/main.cpp:808 | showBusy | drawText | std::string("B: cancelar \| Y: ") + (wifi::running() ? "parar FTP" : "iniciar FTP") |
| 34 | src/app/main.cpp:815 | manageFtpDuringDrive | modal | "Servidor FTP" |
| 35 | src/app/main.cpp:819 | manageFtpDuringDrive | message | "FTP indisponivel" |
| 36 | src/app/main.cpp:834 | driveNetworkPump | message | "Detalhes da operação" |
| 37 | src/app/main.cpp:838 | driveNetworkPump | showBusy | g_driveBusyText |
| 38 | src/app/main.cpp:892 | reloadBoth | modal | "Retomada indisponivel" |
| 39 | src/app/main.cpp:912 | driveLoad | showBusy | "Carregando o Google Drive..." |
| 40 | src/app/main.cpp:917 | driveLoad | message | "Google Drive" |
| 41 | src/app/main.cpp:949 | ensureDriveLogin | message | "Sem rede" |
| 42 | src/app/main.cpp:953 | ensureDriveLogin | showBusy | "Conectando ao Google Drive..." |
| 43 | src/app/main.cpp:960 | ensureDriveLogin | message | "Erro" |
| 44 | src/app/main.cpp:979 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 45 | src/app/main.cpp:991 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 46 | src/app/main.cpp:992 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 47 | src/app/main.cpp:994 | ensureDriveLogin | drawText | url |
| 48 | src/app/main.cpp:995 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 49 | src/app/main.cpp:996 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 50 | src/app/main.cpp:997 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 51 | src/app/main.cpp:999 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 52 | src/app/main.cpp:1001 | ensureDriveLogin | drawText | "B  Cancelar" |
| 53 | src/app/main.cpp:1147 | doExtractZip | message | "ZIP" |
| 54 | src/app/main.cpp:1149 | doExtractZip | modal | "ZIP com senha" |
| 55 | src/app/main.cpp:1164 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 56 | src/app/main.cpp:1166 | doExtractZip | message | "Concluído" |
| 57 | src/app/main.cpp:1171 | doCompressZip | message | "ZIP" |
| 58 | src/app/main.cpp:1190 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 59 | src/app/main.cpp:1195 | showZipInfo | message | "ZIP" |
| 60 | src/app/main.cpp:1196 | showZipInfo | message | baseName(zipPath) |
| 61 | src/app/main.cpp:1261 | doProperties | message | title |
| 62 | src/app/main.cpp:1263 | doProperties | message | title |
| 63 | src/app/main.cpp:1275 | doProperties | message | "Cancelado" |
| 64 | src/app/main.cpp:1279 | doProperties | message | title |
| 65 | src/app/main.cpp:1284 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 66 | src/app/main.cpp:1296 | doSpaceAnalyzer | message | "Cancelado" |
| 67 | src/app/main.cpp:1302 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 68 | src/app/main.cpp:1310 | std::sort | modal | "Maiores itens" |
| 69 | src/app/main.cpp:1318 | propsMenu | modal | "Propriedades e espaço" |
| 70 | src/app/main.cpp:1331 | doCopyMove | message | "Aviso" |
| 71 | src/app/main.cpp:1335 | doCopyMove | message | "Movimentação protegida" |
| 72 | src/app/main.cpp:1339 | doCopyMove | message | "Aviso" |
| 73 | src/app/main.cpp:1355 | doCopyMove | showBusy | "Analisando pastas e arquivos do Drive..." |
| 74 | src/app/main.cpp:1362 | doCopyMove | message | "Google Drive" |
| 75 | src/app/main.cpp:1433 | doCopyMove | message | "Cancelado" |
| 76 | src/app/main.cpp:1437 | doCopyMove | message | "Atenção" |
| 77 | src/app/main.cpp:1439 | doCopyMove | message | "Concluído" |
| 78 | src/app/main.cpp:1448 | doDelete | modal | "Apagar" |
| 79 | src/app/main.cpp:1449 | doDelete | showBusy | "Apagando..." |
| 80 | src/app/main.cpp:1454 | doDelete | message | "Atenção" |
| 81 | src/app/main.cpp:1457 | doDelete | modal | "Apagar" |
| 82 | src/app/main.cpp:1460 | doDelete | modal | "Pasta importante" |
| 83 | src/app/main.cpp:1471 | doDelete | message | "Exclusão incompleta" |
| 84 | src/app/main.cpp:1482 | doRename | message | "Nome inválido" |
| 85 | src/app/main.cpp:1485 | doRename | showBusy | "Renomeando..." |
| 86 | src/app/main.cpp:1486 | doRename | message | "Erro" |
| 87 | src/app/main.cpp:1488 | doRename | message | "Já existe" |
| 88 | src/app/main.cpp:1490 | doRename | message | "Erro" |
| 89 | src/app/main.cpp:1502 | doMkdir | message | "Nome inválido" |
| 90 | src/app/main.cpp:1504 | doMkdir | showBusy | "Criando a pasta..." |
| 91 | src/app/main.cpp:1506 | doMkdir | message | "Erro" |
| 92 | src/app/main.cpp:1508 | doMkdir | message | "Erro" |
| 93 | src/app/main.cpp:1522 | launchNro | message | "Não disponível" |
| 94 | src/app/main.cpp:1530 | launchNro | message | "Não foi possível abrir" |
| 95 | src/app/main.cpp:1552 | openCur | modal | "Arquivo ZIP" |
| 96 | src/app/main.cpp:1556 | openCur | message | "ZIP" |
| 97 | src/app/main.cpp:1560 | openCur | modal | "Abrir programa" |
| 98 | src/app/main.cpp:1563 | openCur | message | e.name |
| 99 | src/app/main.cpp:1565 | openCur | message | e.name |
| 100 | src/app/main.cpp:1614 | logoutAll | message | "Google Drive" |
| 101 | src/app/main.cpp:1627 | cloudMenu | modal | "Google Drive e conta" |
| 102 | src/app/main.cpp:1632 | cloudMenu | message | "Google Drive" |
| 103 | src/app/main.cpp:1635 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 104 | src/app/main.cpp:1637 | cloudMenu | message | "Google Drive" |
| 105 | src/app/main.cpp:1639 | cloudMenu | message | "Google Drive" |
| 106 | src/app/main.cpp:1642 | cloudMenu | modal | "Desconectar conta" |
| 107 | src/app/main.cpp:1644 | cloudMenu | modal | "Trocar de conta" |
| 108 | src/app/main.cpp:1648 | cloudMenu | modal | "Esquecer esta conta" |
| 109 | src/app/main.cpp:1650 | cloudMenu | message | "Google Drive" |
| 110 | src/app/main.cpp:1658 | goToPath | message | "Pasta não encontrada" |
| 111 | src/app/main.cpp:1673 | clearFavorites | modal | "Limpar favoritos" |
| 112 | src/app/main.cpp:1678 | clearFavorites | message | "Favoritos preservados" |
| 113 | src/app/main.cpp:1684 | clearFavorites | message | "Favoritos preservados" |
| 114 | src/app/main.cpp:1690 | clearFavorites | message | "Favoritos" |
| 115 | src/app/main.cpp:1696 | favoritesList | message | "Favoritos" |
| 116 | src/app/main.cpp:1700 | favoritesList | modal | "Favoritos" |
| 117 | src/app/main.cpp:1704 | favoritesList | modal | baseName(g_favs[r]) |
| 118 | src/app/main.cpp:1717 | historyList | message | "Pastas recentes" |
| 119 | src/app/main.cpp:1722 | historyList | modal | "Pastas recentes" |
| 120 | src/app/main.cpp:1729 | historyList | modal | "Limpar o histórico" |
| 121 | src/app/main.cpp:1747 | favMenu | modal | "Favoritos e histórico" |
| 122 | src/app/main.cpp:1754 | favMenu | message | "Favoritos" |
| 123 | src/app/main.cpp:1758 | favMenu | message | "Favoritos" |
| 124 | src/app/main.cpp:1763 | favMenu | message | "Favoritos" |
| 125 | src/app/main.cpp:1781 | sortMenu | modal | "Ordenar e buscar" |
| 126 | src/app/main.cpp:1809 | sortMenu | message | "Diagnóstico de tamanhos" |
| 127 | src/app/main.cpp:1831 | selectionMenu | modal | "Seleção múltipla" |
| 128 | src/app/main.cpp:1874 | enqueueTransfer | message | "Fila local" |
| 129 | src/app/main.cpp:1878 | enqueueTransfer | message | "Fila" |
| 130 | src/app/main.cpp:1880 | enqueueTransfer | message | "Fila" |
| 131 | src/app/main.cpp:1883 | enqueueTransfer | message | "Fila cheia" |
| 132 | src/app/main.cpp:1891 | enqueueTransfer | message | "Adicionado à fila" |
| 133 | src/app/main.cpp:1895 | runTransferQueue | message | "Fila vazia" |
| 134 | src/app/main.cpp:1924 | runTransferQueue | message | "Fila interrompida" |
| 135 | src/app/main.cpp:1926 | runTransferQueue | message | "Fila concluída" |
| 136 | src/app/main.cpp:1936 | transferQueueMenu | modal | "Fila de transferências" |
| 137 | src/app/main.cpp:1950 | transferQueueMenu | message | "Fila vazia" |
| 138 | src/app/main.cpp:1959 | transferQueueMenu | modal | "Tarefas pendentes" |
| 139 | src/app/main.cpp:1962 | transferQueueMenu | modal | "Limpar fila" |
| 140 | src/app/main.cpp:1965 | transferQueueMenu | message | "Fila limpa" |
| 141 | src/app/main.cpp:1972 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 142 | src/app/main.cpp:1979 | wifiMenu | modal | "Servidor FTP" |
| 143 | src/app/main.cpp:1990 | wifiMenu | modal | "Autorizar FTP" |
| 144 | src/app/main.cpp:1998 | wifiMenu | message | "FTP indisponível" |
| 145 | src/app/main.cpp:2001 | wifiMenu | modal | "Servidor FTP ativo" |
| 146 | src/app/main.cpp:2007 | wifiMenu | modal | "Parar servidor FTP" |
| 147 | src/app/main.cpp:2025 | downloadsMenu | message | "Downloads do Drive" |
| 148 | src/app/main.cpp:2033 | downloadsMenu | message | "Downloads do Drive" |
| 149 | src/app/main.cpp:2042 | downloadsMenu | modal | "Downloads do Drive" |
| 150 | src/app/main.cpp:2051 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 151 | src/app/main.cpp:2056 | downloadsMenu | modal | "Download do Google Drive" |
| 152 | src/app/main.cpp:2079 | downloadsMenu | message | "Downloads do Drive" |
| 153 | src/app/main.cpp:2083 | downloadsMenu | message | "Downloads do Drive" |
| 154 | src/app/main.cpp:2103 | sfm::migration::run | drawText | "Verificando a organização dos dados" |
| 155 | src/app/main.cpp:2104 | sfm::migration::run | drawText | phase.name |
| 156 | src/app/main.cpp:2106 | sfm::migration::run | drawText | "Verificação finalizada — 100%" |
| 157 | src/app/main.cpp:2111 | sfm::migration::run | drawText | std::to_string(count) + " / " + std::to_string(phase.total) +                              " arquivos conferidos — " + std::to_string(percent) + "%" |
| 158 | src/app/main.cpp:2119 | sfm::migration::run | drawText | "Em andamento " + std::string((now / 250) % 4 + 1, '.') + "" |
| 159 | src/app/main.cpp:2121 | sfm::migration::run | drawText | "Aguarde. Os dados anteriores permanecem preservados." |
| 160 | src/app/main.cpp:2141 | logsMenu | modal | "Migração e logs" |
| 161 | src/app/main.cpp:2147 | logsMenu | message | "Dados da sessão" |
| 162 | src/app/main.cpp:2149 | logsMenu | message | "Detalhes técnicos" |
| 163 | src/app/main.cpp:2163 | logsMenu | message | "Verificação da migração" |
| 164 | src/app/main.cpp:2167 | executablePath | message | "Caminho do NRO em execução" |
| 165 | src/app/main.cpp:2171 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 166 | src/app/main.cpp:2186 | buildMenu | showBusy | "Conferindo NROs, somente leitura..." |
| 167 | src/app/main.cpp:2192 | buildMenu | message | "Copias do aplicativo" |
| 168 | src/app/main.cpp:2204 | buildMenu | modal | "Copias do aplicativo" |
| 169 | src/app/main.cpp:2216 | buildMenu | message | "Metadados da copia" |
| 170 | src/app/main.cpp:2262 | performUpdateAction | message | "Consulta não executada" |
| 171 | src/app/main.cpp:2268 | performUpdateAction | modal | "Verificar atualizações" |
| 172 | src/app/main.cpp:2273 | performUpdateAction | message | "Informações técnicas" |
| 173 | src/app/main.cpp:2280 | performUpdateAction | message | "Notas da versão" |
| 174 | src/app/main.cpp:2282 | performUpdateAction | modal | "Baixar atualização" |
| 175 | src/app/main.cpp:2286 | performUpdateAction | message | "Atualizações" |
| 176 | src/app/main.cpp:2293 | performUpdateAction | message | "Instalação bloqueada" |
| 177 | src/app/main.cpp:2296 | performUpdateAction | message | "Atualizações" |
| 178 | src/app/main.cpp:2298 | performUpdateAction | message | "Canal diferente" |
| 179 | src/app/main.cpp:2299 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 180 | src/app/main.cpp:2306 | performUpdateAction | message | "Auxiliar inválido" |
| 181 | src/app/main.cpp:2320 | performUpdateAction | message | "Rollback" |
| 182 | src/app/main.cpp:2329 | performUpdateAction | message | "Atualizações" |
| 183 | src/app/main.cpp:2331 | performUpdateAction | modal | "Canal de atualização" |
| 184 | src/app/main.cpp:2337 | performUpdateAction | message | "Atualizações" |
| 185 | src/app/main.cpp:2347 | updatesMenu | modal | "Atualizações" |
| 186 | src/app/main.cpp:2364 | updatesMenu | message | "Informações técnicas" |
| 187 | src/app/main.cpp:2368 | updatesMenu | modal | "Download e instalação" |
| 188 | src/app/main.cpp:2394 | extractSelectedZips | message | "ZIP" |
| 189 | src/app/main.cpp:2400 | extractSelectedZips | message | "ZIP" |
| 190 | src/app/main.cpp:2405 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 191 | src/app/main.cpp:2410 | extractSelectedZips | message | "ZIP" |
| 192 | src/app/main.cpp:2434 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 193 | src/app/main.cpp:2445 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 194 | src/app/main.cpp:2451 | filesAndFoldersMenu | message | "Pasta atual" |
| 195 | src/app/main.cpp:2468 | transfersMenu | modal | "Transferências" |
| 196 | src/app/main.cpp:2484 | transfersMenu | message | "Atividades e direções" |
| 197 | src/app/main.cpp:2503 | helpMenu | modal | "Ajuda e atalhos" |
| 198 | src/app/main.cpp:2509 | helpMenu | message | chapters[choice].first |
| 199 | src/app/main.cpp:2522 | ~Reset | modal | "Menu rápido" |
| 200 | src/app/main.cpp:2534 | ~Reset | message | "Operação em andamento" |
| 201 | src/app/main.cpp:2549 | organizationMenu | modal | "Organização" |
| 202 | src/app/main.cpp:2581 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 203 | src/app/main.cpp:2589 | systemMenu | modal | "Sistema" |
| 204 | src/app/main.cpp:2605 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 205 | src/app/main.cpp:2659 | actionsMenu | modal | "Ações — seleção" |
| 206 | src/app/main.cpp:2665 | actionsMenu | message | "Seleção alterada" |
| 207 | src/app/main.cpp:2679 | actionsMenu | modal | "Compactar em ZIP" |
| 208 | src/app/main.cpp:2804 | main | message | "Instalação / cópias preservadas" |
| 209 | src/app/main.cpp:2806 | main | message | "Verificação da migração" |
| 210 | src/app/main.cpp:2808 | main | modal | "Migração não concluída" |
| 211 | src/app/main.cpp:2811 | main | message | "Detalhes técnicos" |
| 212 | src/app/main.cpp:2829 | main | showBusy | "Restaurando conta Google Drive..." |
| 213 | src/app/main.cpp:2863 | main | message | "Auxiliar nao iniciado" |
| 214 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 215 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 216 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 217 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 218 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 219 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 220 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 221 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 222 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 223 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 224 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 225 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 226 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 227 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 228 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 229 | src/ui/dialog.cpp:166 | Dialog::touch | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 230 | src/ui/dialog.cpp:167 | Dialog::touch | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 231 | src/ui/dialog.cpp:175 | Dialog::touch | drawText | row.text |
| 232 | src/ui/dialog.cpp:183 | Dialog::touch | drawText | lines[i] |
| 233 | src/ui/dialog.cpp:185 | Dialog::touch | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 234 | src/ui/dialog.cpp:187 | Dialog::touch | drawText | "B  Voltar" |
| 235 | src/ui/dialog.cpp:189 | Dialog::touch | drawText | "← Anterior" |
| 236 | src/ui/dialog.cpp:191 | Dialog::touch | drawText | "Próxima →" |
| 237 | src/ui/menu_view.cpp:8 | drawFooter | drawText | "Toque: Ajuda e atalhos" |
| 238 | src/ui/menu_view.cpp:14 | drawFooter | drawText | navigation::footer[i].key |
| 239 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer[i].label |
