# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:387 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:388 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:395 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:412 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:419 | drawPane | drawText | db |
| 6 | src/app/main.cpp:422 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:424 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:441 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:442 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:448 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:458 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:461 | drawMain | drawText | t |
| 13 | src/app/main.cpp:472 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:595 | requestExit | modal | "Sair do aplicativo?" |
| 15 | src/app/main.cpp:609 | message | modal | title |
| 16 | src/app/main.cpp:649 | drawProgressOverlay | drawText | g_pTitle |
| 17 | src/app/main.cpp:650 | drawProgressOverlay | drawText | g_pName |
| 18 | src/app/main.cpp:659 | drawProgressOverlay | drawText | pc |
| 19 | src/app/main.cpp:660 | drawProgressOverlay | drawText | fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) |
| 20 | src/app/main.cpp:664 | drawProgressOverlay | drawText | files |
| 21 | src/app/main.cpp:676 | drawProgressOverlay | drawText | stats |
| 22 | src/app/main.cpp:683 | drawProgressOverlay | drawText | state |
| 23 | src/app/main.cpp:684 | drawProgressOverlay | drawText | g_dlStatus.reason.empty() ? "Rede: " + fmtSize(g_dlStatus.networkBytes) : g_dlStatus.reason |
| 24 | src/app/main.cpp:687 | drawProgressOverlay | drawText | g_dlPaused ? "X  Continuar" : "X  Pausar" |
| 25 | src/app/main.cpp:688 | drawProgressOverlay | drawText | "B  Cancelar" |
| 26 | src/app/main.cpp:689 | drawProgressOverlay | drawText | "B: solicitar cancelamento" |
| 27 | src/app/main.cpp:690 | drawProgressOverlay | drawText | std::string("Y: ") + (wifi::running() ? "parar FTP \| " + wifi::url() : "iniciar FTP") |
| 28 | src/app/main.cpp:691 | drawProgressOverlay | drawText | "ZR Detalhes \| + Menu após operação \| − Sair" |
| 29 | src/app/main.cpp:702 | tickProgress | message | "Detalhes da transferência" |
| 30 | src/app/main.cpp:719 | tickProgress | drawProgressOverlay |  |
| 31 | src/app/main.cpp:749 | showBusy | drawText | text |
| 32 | src/app/main.cpp:750 | showBusy | drawText | std::string("B: cancelar \| Y: ") + (wifi::running() ? "parar FTP" : "iniciar FTP") |
| 33 | src/app/main.cpp:757 | manageFtpDuringDrive | modal | "Servidor FTP" |
| 34 | src/app/main.cpp:761 | manageFtpDuringDrive | message | "FTP indisponivel" |
| 35 | src/app/main.cpp:774 | driveNetworkPump | message | "Detalhes da operação" |
| 36 | src/app/main.cpp:778 | driveNetworkPump | showBusy | g_driveBusyText |
| 37 | src/app/main.cpp:832 | reloadBoth | modal | "Retomada indisponivel" |
| 38 | src/app/main.cpp:852 | driveLoad | showBusy | "Carregando o Google Drive..." |
| 39 | src/app/main.cpp:857 | driveLoad | message | "Google Drive" |
| 40 | src/app/main.cpp:888 | ensureDriveLogin | message | "Sem rede" |
| 41 | src/app/main.cpp:892 | ensureDriveLogin | showBusy | "Conectando ao Google Drive..." |
| 42 | src/app/main.cpp:899 | ensureDriveLogin | message | "Erro" |
| 43 | src/app/main.cpp:914 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 44 | src/app/main.cpp:926 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 45 | src/app/main.cpp:927 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 46 | src/app/main.cpp:929 | ensureDriveLogin | drawText | url |
| 47 | src/app/main.cpp:930 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 48 | src/app/main.cpp:931 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 49 | src/app/main.cpp:932 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 50 | src/app/main.cpp:934 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 51 | src/app/main.cpp:936 | ensureDriveLogin | drawText | "B  Cancelar" |
| 52 | src/app/main.cpp:1082 | doExtractZip | message | "ZIP" |
| 53 | src/app/main.cpp:1084 | doExtractZip | modal | "ZIP com senha" |
| 54 | src/app/main.cpp:1099 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 55 | src/app/main.cpp:1101 | doExtractZip | message | "Concluído" |
| 56 | src/app/main.cpp:1106 | doCompressZip | message | "ZIP" |
| 57 | src/app/main.cpp:1125 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 58 | src/app/main.cpp:1130 | showZipInfo | message | "ZIP" |
| 59 | src/app/main.cpp:1131 | showZipInfo | message | baseName(zipPath) |
| 60 | src/app/main.cpp:1196 | doProperties | message | title |
| 61 | src/app/main.cpp:1198 | doProperties | message | title |
| 62 | src/app/main.cpp:1210 | doProperties | message | "Cancelado" |
| 63 | src/app/main.cpp:1214 | doProperties | message | title |
| 64 | src/app/main.cpp:1219 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 65 | src/app/main.cpp:1231 | doSpaceAnalyzer | message | "Cancelado" |
| 66 | src/app/main.cpp:1237 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 67 | src/app/main.cpp:1245 | std::sort | modal | "Maiores itens" |
| 68 | src/app/main.cpp:1253 | propsMenu | modal | "Propriedades e espaço" |
| 69 | src/app/main.cpp:1266 | doCopyMove | message | "Aviso" |
| 70 | src/app/main.cpp:1270 | doCopyMove | message | "Movimentação protegida" |
| 71 | src/app/main.cpp:1274 | doCopyMove | message | "Aviso" |
| 72 | src/app/main.cpp:1283 | doCopyMove | showBusy | "Analisando pastas e arquivos do Drive..." |
| 73 | src/app/main.cpp:1290 | doCopyMove | message | "Google Drive" |
| 74 | src/app/main.cpp:1361 | doCopyMove | message | "Cancelado" |
| 75 | src/app/main.cpp:1365 | doCopyMove | message | "Atenção" |
| 76 | src/app/main.cpp:1367 | doCopyMove | message | "Concluído" |
| 77 | src/app/main.cpp:1376 | doDelete | modal | "Apagar" |
| 78 | src/app/main.cpp:1377 | doDelete | showBusy | "Apagando..." |
| 79 | src/app/main.cpp:1382 | doDelete | message | "Atenção" |
| 80 | src/app/main.cpp:1385 | doDelete | modal | "Apagar" |
| 81 | src/app/main.cpp:1388 | doDelete | modal | "Pasta importante" |
| 82 | src/app/main.cpp:1399 | doDelete | message | "Exclusão incompleta" |
| 83 | src/app/main.cpp:1410 | doRename | message | "Nome inválido" |
| 84 | src/app/main.cpp:1413 | doRename | showBusy | "Renomeando..." |
| 85 | src/app/main.cpp:1414 | doRename | message | "Erro" |
| 86 | src/app/main.cpp:1416 | doRename | message | "Já existe" |
| 87 | src/app/main.cpp:1418 | doRename | message | "Erro" |
| 88 | src/app/main.cpp:1430 | doMkdir | message | "Nome inválido" |
| 89 | src/app/main.cpp:1432 | doMkdir | showBusy | "Criando a pasta..." |
| 90 | src/app/main.cpp:1434 | doMkdir | message | "Erro" |
| 91 | src/app/main.cpp:1436 | doMkdir | message | "Erro" |
| 92 | src/app/main.cpp:1450 | launchNro | message | "Não disponível" |
| 93 | src/app/main.cpp:1458 | launchNro | message | "Não foi possível abrir" |
| 94 | src/app/main.cpp:1480 | openCur | modal | "Arquivo ZIP" |
| 95 | src/app/main.cpp:1484 | openCur | message | "ZIP" |
| 96 | src/app/main.cpp:1488 | openCur | modal | "Abrir programa" |
| 97 | src/app/main.cpp:1491 | openCur | message | e.name |
| 98 | src/app/main.cpp:1493 | openCur | message | e.name |
| 99 | src/app/main.cpp:1542 | logoutAll | message | "Google Drive" |
| 100 | src/app/main.cpp:1555 | cloudMenu | modal | "Google Drive e conta" |
| 101 | src/app/main.cpp:1560 | cloudMenu | message | "Google Drive" |
| 102 | src/app/main.cpp:1563 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 103 | src/app/main.cpp:1565 | cloudMenu | message | "Google Drive" |
| 104 | src/app/main.cpp:1567 | cloudMenu | message | "Google Drive" |
| 105 | src/app/main.cpp:1570 | cloudMenu | modal | "Desconectar conta" |
| 106 | src/app/main.cpp:1572 | cloudMenu | modal | "Trocar de conta" |
| 107 | src/app/main.cpp:1576 | cloudMenu | modal | "Esquecer esta conta" |
| 108 | src/app/main.cpp:1578 | cloudMenu | message | "Google Drive" |
| 109 | src/app/main.cpp:1586 | goToPath | message | "Pasta não encontrada" |
| 110 | src/app/main.cpp:1604 | favoritesList | message | "Favoritos" |
| 111 | src/app/main.cpp:1608 | favoritesList | modal | "Favoritos" |
| 112 | src/app/main.cpp:1612 | favoritesList | modal | baseName(g_favs[r]) |
| 113 | src/app/main.cpp:1625 | historyList | message | "Pastas recentes" |
| 114 | src/app/main.cpp:1630 | historyList | modal | "Pastas recentes" |
| 115 | src/app/main.cpp:1637 | historyList | modal | "Limpar o histórico" |
| 116 | src/app/main.cpp:1655 | favMenu | modal | "Favoritos e histórico" |
| 117 | src/app/main.cpp:1662 | favMenu | message | "Favoritos" |
| 118 | src/app/main.cpp:1666 | favMenu | message | "Favoritos" |
| 119 | src/app/main.cpp:1671 | favMenu | message | "Favoritos" |
| 120 | src/app/main.cpp:1687 | sortMenu | modal | "Ordenar e buscar" |
| 121 | src/app/main.cpp:1715 | sortMenu | message | "Diagnóstico de tamanhos" |
| 122 | src/app/main.cpp:1737 | selectionMenu | modal | "Seleção múltipla" |
| 123 | src/app/main.cpp:1780 | enqueueTransfer | message | "Fila local" |
| 124 | src/app/main.cpp:1784 | enqueueTransfer | message | "Fila" |
| 125 | src/app/main.cpp:1786 | enqueueTransfer | message | "Fila" |
| 126 | src/app/main.cpp:1789 | enqueueTransfer | message | "Fila cheia" |
| 127 | src/app/main.cpp:1797 | enqueueTransfer | message | "Adicionado à fila" |
| 128 | src/app/main.cpp:1801 | runTransferQueue | message | "Fila vazia" |
| 129 | src/app/main.cpp:1830 | runTransferQueue | message | "Fila interrompida" |
| 130 | src/app/main.cpp:1832 | runTransferQueue | message | "Fila concluída" |
| 131 | src/app/main.cpp:1842 | transferQueueMenu | modal | "Fila de transferências" |
| 132 | src/app/main.cpp:1856 | transferQueueMenu | message | "Fila vazia" |
| 133 | src/app/main.cpp:1863 | transferQueueMenu | modal | "Tarefas pendentes" |
| 134 | src/app/main.cpp:1866 | transferQueueMenu | modal | "Limpar fila" |
| 135 | src/app/main.cpp:1869 | transferQueueMenu | message | "Fila limpa" |
| 136 | src/app/main.cpp:1876 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 137 | src/app/main.cpp:1883 | wifiMenu | modal | "Servidor FTP" |
| 138 | src/app/main.cpp:1894 | wifiMenu | modal | "Autorizar FTP" |
| 139 | src/app/main.cpp:1902 | wifiMenu | message | "FTP indisponível" |
| 140 | src/app/main.cpp:1905 | wifiMenu | modal | "Servidor FTP ativo" |
| 141 | src/app/main.cpp:1924 | downloadsMenu | message | "Downloads do Drive" |
| 142 | src/app/main.cpp:1932 | downloadsMenu | message | "Downloads do Drive" |
| 143 | src/app/main.cpp:1941 | downloadsMenu | modal | "Downloads do Drive" |
| 144 | src/app/main.cpp:1950 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 145 | src/app/main.cpp:1954 | downloadsMenu | modal | "Download interrompido" |
| 146 | src/app/main.cpp:1974 | downloadsMenu | message | "Downloads do Drive" |
| 147 | src/app/main.cpp:1978 | downloadsMenu | message | "Downloads do Drive" |
| 148 | src/app/main.cpp:1984 | executablePath | message | "Caminho do NRO em execução" |
| 149 | src/app/main.cpp:1988 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 150 | src/app/main.cpp:1999 | buildMenu | showBusy | "Conferindo migração segura..." |
| 151 | src/app/main.cpp:2007 | buildMenu | message | "Migração e logs" |
| 152 | src/app/main.cpp:2017 | buildMenu | showBusy | "Conferindo NROs, somente leitura..." |
| 153 | src/app/main.cpp:2023 | buildMenu | message | "Copias do aplicativo" |
| 154 | src/app/main.cpp:2035 | buildMenu | modal | "Copias do aplicativo" |
| 155 | src/app/main.cpp:2047 | buildMenu | message | "Metadados da copia" |
| 156 | src/app/main.cpp:2089 | updatesMenu | modal | "Atualizações" |
| 157 | src/app/main.cpp:2102 | updatesMenu | message | "Atualizações" |
| 158 | src/app/main.cpp:2106 | updatesMenu | message | "Notas da versão" |
| 159 | src/app/main.cpp:2109 | updatesMenu | modal | "Baixar atualizacao" |
| 160 | src/app/main.cpp:2113 | updatesMenu | message | "Atualizações" |
| 161 | src/app/main.cpp:2120 | updatesMenu | message | "Instalacao bloqueada" |
| 162 | src/app/main.cpp:2124 | updatesMenu | message | "Atualizações" |
| 163 | src/app/main.cpp:2126 | updatesMenu | message | "Canal diferente" |
| 164 | src/app/main.cpp:2127 | updatesMenu | modal | choice == 4 ? "Recuperar versao anterior" : "Instalar atualizacao" |
| 165 | src/app/main.cpp:2134 | updatesMenu | message | "Auxiliar invalido" |
| 166 | src/app/main.cpp:2148 | updatesMenu | message | "Rollback" |
| 167 | src/app/main.cpp:2157 | updatesMenu | message | "Atualizações" |
| 168 | src/app/main.cpp:2159 | updatesMenu | modal | "Canal de atualizacao" |
| 169 | src/app/main.cpp:2165 | updatesMenu | message | "Atualizações" |
| 170 | src/app/main.cpp:2185 | extractSelectedZips | message | "ZIP" |
| 171 | src/app/main.cpp:2191 | extractSelectedZips | message | "ZIP" |
| 172 | src/app/main.cpp:2196 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 173 | src/app/main.cpp:2201 | extractSelectedZips | message | "ZIP" |
| 174 | src/app/main.cpp:2225 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 175 | src/app/main.cpp:2236 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 176 | src/app/main.cpp:2242 | filesAndFoldersMenu | message | "Pasta atual" |
| 177 | src/app/main.cpp:2259 | transfersMenu | modal | "Transferências" |
| 178 | src/app/main.cpp:2280 | organizationMenu | modal | "Organização" |
| 179 | src/app/main.cpp:2308 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 180 | src/app/main.cpp:2316 | systemMenu | modal | "Sistema" |
| 181 | src/app/main.cpp:2332 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 182 | src/app/main.cpp:2382 | actionsMenu | modal | "Ações — seleção" |
| 183 | src/app/main.cpp:2388 | actionsMenu | message | "Seleção alterada" |
| 184 | src/app/main.cpp:2402 | actionsMenu | modal | "Compactar em ZIP" |
| 185 | src/app/main.cpp:2513 | main | showBusy | "Verificando migração segura; originais preservados..." |
| 186 | src/app/main.cpp:2520 | main | showBusy | "Validando dados: " + fmtSize(bytes) + "; originais preservados..." |
| 187 | src/app/main.cpp:2532 | main | message | "Instalação / cópias preservadas" |
| 188 | src/app/main.cpp:2534 | main | message | "Migração suspensa" |
| 189 | src/app/main.cpp:2549 | main | showBusy | "Restaurando conta Google Drive..." |
| 190 | src/app/main.cpp:2582 | main | message | "Auxiliar nao iniciado" |
| 191 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 192 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 193 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 194 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 195 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 196 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 197 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 198 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 199 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 200 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 201 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 202 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 203 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 204 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 205 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 206 | src/ui/dialog.cpp:151 | Dialog::touch | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 207 | src/ui/dialog.cpp:152 | Dialog::touch | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 208 | src/ui/dialog.cpp:160 | Dialog::touch | drawText | row.text |
| 209 | src/ui/dialog.cpp:162 | Dialog::touch | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 210 | src/ui/dialog.cpp:164 | Dialog::touch | drawText | "B  Voltar" |
| 211 | src/ui/dialog.cpp:166 | Dialog::touch | drawText | "← Anterior" |
| 212 | src/ui/dialog.cpp:168 | Dialog::touch | drawText | "Próxima →" |
| 213 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer[i].key |
| 214 | src/ui/menu_view.cpp:14 | drawFooter | drawText | navigation::footer[i].label |
