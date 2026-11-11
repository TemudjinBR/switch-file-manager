# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:277 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:278 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:285 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:302 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:309 | drawPane | drawText | db |
| 6 | src/app/main.cpp:312 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:313 | drawPane | drawText | fmtSize(e.size) |
| 8 | src/app/main.cpp:330 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:331 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:337 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:347 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:350 | drawMain | drawText | t |
| 13 | src/app/main.cpp:361 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:484 | requestExit | modal | "Sair do aplicativo?" |
| 15 | src/app/main.cpp:498 | message | modal | title |
| 16 | src/app/main.cpp:538 | drawProgressOverlay | drawText | g_pTitle |
| 17 | src/app/main.cpp:539 | drawProgressOverlay | drawText | g_pName |
| 18 | src/app/main.cpp:548 | drawProgressOverlay | drawText | pc |
| 19 | src/app/main.cpp:549 | drawProgressOverlay | drawText | fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) |
| 20 | src/app/main.cpp:553 | drawProgressOverlay | drawText | files |
| 21 | src/app/main.cpp:565 | drawProgressOverlay | drawText | stats |
| 22 | src/app/main.cpp:572 | drawProgressOverlay | drawText | state |
| 23 | src/app/main.cpp:573 | drawProgressOverlay | drawText | g_dlStatus.reason.empty() ? "Rede: " + fmtSize(g_dlStatus.networkBytes) : g_dlStatus.reason |
| 24 | src/app/main.cpp:576 | drawProgressOverlay | drawText | g_dlPaused ? "X  Continuar" : "X  Pausar" |
| 25 | src/app/main.cpp:577 | drawProgressOverlay | drawText | "B  Cancelar" |
| 26 | src/app/main.cpp:578 | drawProgressOverlay | drawText | "B: solicitar cancelamento" |
| 27 | src/app/main.cpp:579 | drawProgressOverlay | drawText | std::string("Y: ") + (wifi::running() ? "parar FTP \| " + wifi::url() : "iniciar FTP") |
| 28 | src/app/main.cpp:580 | drawProgressOverlay | drawText | "ZR Detalhes \| + Menu após operação \| − Sair" |
| 29 | src/app/main.cpp:591 | tickProgress | message | "Detalhes da transferência" |
| 30 | src/app/main.cpp:608 | tickProgress | drawProgressOverlay |  |
| 31 | src/app/main.cpp:638 | showBusy | drawText | text |
| 32 | src/app/main.cpp:639 | showBusy | drawText | std::string("B: cancelar \| Y: ") + (wifi::running() ? "parar FTP" : "iniciar FTP") |
| 33 | src/app/main.cpp:646 | manageFtpDuringDrive | modal | "Servidor FTP" |
| 34 | src/app/main.cpp:650 | manageFtpDuringDrive | message | "FTP indisponivel" |
| 35 | src/app/main.cpp:663 | driveNetworkPump | message | "Detalhes da operação" |
| 36 | src/app/main.cpp:667 | driveNetworkPump | showBusy | g_driveBusyText |
| 37 | src/app/main.cpp:721 | reloadBoth | modal | "Retomada indisponivel" |
| 38 | src/app/main.cpp:741 | driveLoad | showBusy | "Carregando o Google Drive..." |
| 39 | src/app/main.cpp:746 | driveLoad | message | "Google Drive" |
| 40 | src/app/main.cpp:775 | ensureDriveLogin | message | "Sem rede" |
| 41 | src/app/main.cpp:779 | ensureDriveLogin | showBusy | "Conectando ao Google Drive..." |
| 42 | src/app/main.cpp:786 | ensureDriveLogin | message | "Erro" |
| 43 | src/app/main.cpp:801 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 44 | src/app/main.cpp:813 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 45 | src/app/main.cpp:814 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 46 | src/app/main.cpp:816 | ensureDriveLogin | drawText | url |
| 47 | src/app/main.cpp:817 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 48 | src/app/main.cpp:818 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 49 | src/app/main.cpp:819 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 50 | src/app/main.cpp:821 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 51 | src/app/main.cpp:823 | ensureDriveLogin | drawText | "B  Cancelar" |
| 52 | src/app/main.cpp:969 | doExtractZip | message | "ZIP" |
| 53 | src/app/main.cpp:971 | doExtractZip | modal | "ZIP com senha" |
| 54 | src/app/main.cpp:986 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 55 | src/app/main.cpp:988 | doExtractZip | message | "Concluído" |
| 56 | src/app/main.cpp:993 | doCompressZip | message | "ZIP" |
| 57 | src/app/main.cpp:1012 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 58 | src/app/main.cpp:1017 | showZipInfo | message | "ZIP" |
| 59 | src/app/main.cpp:1018 | showZipInfo | message | baseName(zipPath) |
| 60 | src/app/main.cpp:1083 | doProperties | message | title |
| 61 | src/app/main.cpp:1085 | doProperties | message | title |
| 62 | src/app/main.cpp:1097 | doProperties | message | "Cancelado" |
| 63 | src/app/main.cpp:1101 | doProperties | message | title |
| 64 | src/app/main.cpp:1106 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 65 | src/app/main.cpp:1118 | doSpaceAnalyzer | message | "Cancelado" |
| 66 | src/app/main.cpp:1124 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 67 | src/app/main.cpp:1132 | std::sort | modal | "Maiores itens" |
| 68 | src/app/main.cpp:1140 | propsMenu | modal | "Propriedades e espaço" |
| 69 | src/app/main.cpp:1153 | doCopyMove | message | "Aviso" |
| 70 | src/app/main.cpp:1157 | doCopyMove | message | "Movimentação protegida" |
| 71 | src/app/main.cpp:1161 | doCopyMove | message | "Aviso" |
| 72 | src/app/main.cpp:1170 | doCopyMove | showBusy | "Analisando pastas e arquivos do Drive..." |
| 73 | src/app/main.cpp:1177 | doCopyMove | message | "Google Drive" |
| 74 | src/app/main.cpp:1248 | doCopyMove | message | "Cancelado" |
| 75 | src/app/main.cpp:1252 | doCopyMove | message | "Atenção" |
| 76 | src/app/main.cpp:1254 | doCopyMove | message | "Concluído" |
| 77 | src/app/main.cpp:1263 | doDelete | modal | "Apagar" |
| 78 | src/app/main.cpp:1264 | doDelete | showBusy | "Apagando..." |
| 79 | src/app/main.cpp:1269 | doDelete | message | "Atenção" |
| 80 | src/app/main.cpp:1272 | doDelete | modal | "Apagar" |
| 81 | src/app/main.cpp:1275 | doDelete | modal | "Pasta importante" |
| 82 | src/app/main.cpp:1286 | doDelete | message | "Exclusão incompleta" |
| 83 | src/app/main.cpp:1297 | doRename | message | "Nome inválido" |
| 84 | src/app/main.cpp:1300 | doRename | showBusy | "Renomeando..." |
| 85 | src/app/main.cpp:1301 | doRename | message | "Erro" |
| 86 | src/app/main.cpp:1303 | doRename | message | "Já existe" |
| 87 | src/app/main.cpp:1305 | doRename | message | "Erro" |
| 88 | src/app/main.cpp:1317 | doMkdir | message | "Nome inválido" |
| 89 | src/app/main.cpp:1319 | doMkdir | showBusy | "Criando a pasta..." |
| 90 | src/app/main.cpp:1321 | doMkdir | message | "Erro" |
| 91 | src/app/main.cpp:1323 | doMkdir | message | "Erro" |
| 92 | src/app/main.cpp:1337 | launchNro | message | "Não disponível" |
| 93 | src/app/main.cpp:1345 | launchNro | message | "Não foi possível abrir" |
| 94 | src/app/main.cpp:1367 | openCur | modal | "Arquivo ZIP" |
| 95 | src/app/main.cpp:1371 | openCur | message | "ZIP" |
| 96 | src/app/main.cpp:1375 | openCur | modal | "Abrir programa" |
| 97 | src/app/main.cpp:1378 | openCur | message | e.name |
| 98 | src/app/main.cpp:1380 | openCur | message | e.name |
| 99 | src/app/main.cpp:1429 | logoutAll | message | "Google Drive" |
| 100 | src/app/main.cpp:1442 | cloudMenu | modal | "Google Drive e conta" |
| 101 | src/app/main.cpp:1447 | cloudMenu | message | "Google Drive" |
| 102 | src/app/main.cpp:1450 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 103 | src/app/main.cpp:1452 | cloudMenu | message | "Google Drive" |
| 104 | src/app/main.cpp:1454 | cloudMenu | message | "Google Drive" |
| 105 | src/app/main.cpp:1457 | cloudMenu | modal | "Desconectar conta" |
| 106 | src/app/main.cpp:1459 | cloudMenu | modal | "Trocar de conta" |
| 107 | src/app/main.cpp:1463 | cloudMenu | modal | "Esquecer esta conta" |
| 108 | src/app/main.cpp:1465 | cloudMenu | message | "Google Drive" |
| 109 | src/app/main.cpp:1473 | goToPath | message | "Pasta não encontrada" |
| 110 | src/app/main.cpp:1491 | favoritesList | message | "Favoritos" |
| 111 | src/app/main.cpp:1495 | favoritesList | modal | "Favoritos" |
| 112 | src/app/main.cpp:1499 | favoritesList | modal | baseName(g_favs[r]) |
| 113 | src/app/main.cpp:1512 | historyList | message | "Pastas recentes" |
| 114 | src/app/main.cpp:1517 | historyList | modal | "Pastas recentes" |
| 115 | src/app/main.cpp:1524 | historyList | modal | "Limpar o histórico" |
| 116 | src/app/main.cpp:1542 | favMenu | modal | "Favoritos e histórico" |
| 117 | src/app/main.cpp:1549 | favMenu | message | "Favoritos" |
| 118 | src/app/main.cpp:1553 | favMenu | message | "Favoritos" |
| 119 | src/app/main.cpp:1558 | favMenu | message | "Favoritos" |
| 120 | src/app/main.cpp:1573 | sortMenu | modal | "Ordenar e buscar" |
| 121 | src/app/main.cpp:1619 | selectionMenu | modal | "Seleção múltipla" |
| 122 | src/app/main.cpp:1662 | enqueueTransfer | message | "Fila local" |
| 123 | src/app/main.cpp:1666 | enqueueTransfer | message | "Fila" |
| 124 | src/app/main.cpp:1668 | enqueueTransfer | message | "Fila" |
| 125 | src/app/main.cpp:1671 | enqueueTransfer | message | "Fila cheia" |
| 126 | src/app/main.cpp:1679 | enqueueTransfer | message | "Adicionado à fila" |
| 127 | src/app/main.cpp:1683 | runTransferQueue | message | "Fila vazia" |
| 128 | src/app/main.cpp:1712 | runTransferQueue | message | "Fila interrompida" |
| 129 | src/app/main.cpp:1714 | runTransferQueue | message | "Fila concluída" |
| 130 | src/app/main.cpp:1724 | transferQueueMenu | modal | "Fila de transferências" |
| 131 | src/app/main.cpp:1738 | transferQueueMenu | message | "Fila vazia" |
| 132 | src/app/main.cpp:1745 | transferQueueMenu | modal | "Tarefas pendentes" |
| 133 | src/app/main.cpp:1748 | transferQueueMenu | modal | "Limpar fila" |
| 134 | src/app/main.cpp:1751 | transferQueueMenu | message | "Fila limpa" |
| 135 | src/app/main.cpp:1758 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 136 | src/app/main.cpp:1765 | wifiMenu | modal | "Servidor FTP" |
| 137 | src/app/main.cpp:1776 | wifiMenu | modal | "Autorizar FTP" |
| 138 | src/app/main.cpp:1784 | wifiMenu | message | "FTP indisponível" |
| 139 | src/app/main.cpp:1787 | wifiMenu | modal | "Servidor FTP ativo" |
| 140 | src/app/main.cpp:1806 | downloadsMenu | message | "Downloads do Drive" |
| 141 | src/app/main.cpp:1814 | downloadsMenu | message | "Downloads do Drive" |
| 142 | src/app/main.cpp:1823 | downloadsMenu | modal | "Downloads do Drive" |
| 143 | src/app/main.cpp:1832 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 144 | src/app/main.cpp:1836 | downloadsMenu | modal | "Download interrompido" |
| 145 | src/app/main.cpp:1856 | downloadsMenu | message | "Downloads do Drive" |
| 146 | src/app/main.cpp:1860 | downloadsMenu | message | "Downloads do Drive" |
| 147 | src/app/main.cpp:1866 | executablePath | message | "Caminho do NRO em execução" |
| 148 | src/app/main.cpp:1870 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 149 | src/app/main.cpp:1882 | buildMenu | showBusy | "Conferindo NROs, somente leitura..." |
| 150 | src/app/main.cpp:1888 | buildMenu | message | "Copias do aplicativo" |
| 151 | src/app/main.cpp:1900 | buildMenu | modal | "Copias do aplicativo" |
| 152 | src/app/main.cpp:1912 | buildMenu | message | "Metadados da copia" |
| 153 | src/app/main.cpp:1954 | updatesMenu | modal | "Atualizações" |
| 154 | src/app/main.cpp:1967 | updatesMenu | message | "Atualizações" |
| 155 | src/app/main.cpp:1971 | updatesMenu | message | "Notas da versão" |
| 156 | src/app/main.cpp:1974 | updatesMenu | modal | "Baixar atualizacao" |
| 157 | src/app/main.cpp:1978 | updatesMenu | message | "Atualizações" |
| 158 | src/app/main.cpp:1985 | updatesMenu | message | "Instalacao bloqueada" |
| 159 | src/app/main.cpp:1989 | updatesMenu | message | "Atualizações" |
| 160 | src/app/main.cpp:1991 | updatesMenu | message | "Canal diferente" |
| 161 | src/app/main.cpp:1992 | updatesMenu | modal | choice == 4 ? "Recuperar versao anterior" : "Instalar atualizacao" |
| 162 | src/app/main.cpp:1999 | updatesMenu | message | "Auxiliar invalido" |
| 163 | src/app/main.cpp:2013 | updatesMenu | message | "Rollback" |
| 164 | src/app/main.cpp:2022 | updatesMenu | message | "Atualizações" |
| 165 | src/app/main.cpp:2024 | updatesMenu | modal | "Canal de atualizacao" |
| 166 | src/app/main.cpp:2030 | updatesMenu | message | "Atualizações" |
| 167 | src/app/main.cpp:2050 | extractSelectedZips | message | "ZIP" |
| 168 | src/app/main.cpp:2056 | extractSelectedZips | message | "ZIP" |
| 169 | src/app/main.cpp:2061 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 170 | src/app/main.cpp:2066 | extractSelectedZips | message | "ZIP" |
| 171 | src/app/main.cpp:2090 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 172 | src/app/main.cpp:2101 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 173 | src/app/main.cpp:2107 | filesAndFoldersMenu | message | "Pasta atual" |
| 174 | src/app/main.cpp:2124 | transfersMenu | modal | "Transferências" |
| 175 | src/app/main.cpp:2145 | organizationMenu | modal | "Organização" |
| 176 | src/app/main.cpp:2173 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 177 | src/app/main.cpp:2181 | systemMenu | modal | "Sistema" |
| 178 | src/app/main.cpp:2197 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 179 | src/app/main.cpp:2247 | actionsMenu | modal | "Ações — seleção" |
| 180 | src/app/main.cpp:2253 | actionsMenu | message | "Seleção alterada" |
| 181 | src/app/main.cpp:2267 | actionsMenu | modal | "Compactar em ZIP" |
| 182 | src/app/main.cpp:2384 | main | showBusy | "Restaurando conta Google Drive..." |
| 183 | src/app/main.cpp:2418 | main | message | "Auxiliar nao iniciado" |
| 184 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 185 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 186 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 187 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 188 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 189 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 190 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 191 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 192 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 193 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 194 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 195 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 196 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 197 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 198 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 199 | src/ui/dialog.cpp:151 | Dialog::touch | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 200 | src/ui/dialog.cpp:152 | Dialog::touch | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 201 | src/ui/dialog.cpp:160 | Dialog::touch | drawText | row.text |
| 202 | src/ui/dialog.cpp:162 | Dialog::touch | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 203 | src/ui/dialog.cpp:164 | Dialog::touch | drawText | "B  Voltar" |
| 204 | src/ui/dialog.cpp:166 | Dialog::touch | drawText | "← Anterior" |
| 205 | src/ui/dialog.cpp:168 | Dialog::touch | drawText | "Próxima →" |
| 206 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer[i].key |
| 207 | src/ui/menu_view.cpp:14 | drawFooter | drawText | navigation::footer[i].label |
