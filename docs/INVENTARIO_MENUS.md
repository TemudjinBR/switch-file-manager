# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:381 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:382 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:389 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:406 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:413 | drawPane | drawText | db |
| 6 | src/app/main.cpp:416 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:418 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:435 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:436 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:442 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:452 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:455 | drawMain | drawText | t |
| 13 | src/app/main.cpp:466 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:589 | requestExit | modal | "Sair do aplicativo?" |
| 15 | src/app/main.cpp:603 | message | modal | title |
| 16 | src/app/main.cpp:643 | drawProgressOverlay | drawText | g_pTitle |
| 17 | src/app/main.cpp:644 | drawProgressOverlay | drawText | g_pName |
| 18 | src/app/main.cpp:653 | drawProgressOverlay | drawText | pc |
| 19 | src/app/main.cpp:654 | drawProgressOverlay | drawText | fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) |
| 20 | src/app/main.cpp:658 | drawProgressOverlay | drawText | files |
| 21 | src/app/main.cpp:670 | drawProgressOverlay | drawText | stats |
| 22 | src/app/main.cpp:677 | drawProgressOverlay | drawText | state |
| 23 | src/app/main.cpp:678 | drawProgressOverlay | drawText | g_dlStatus.reason.empty() ? "Rede: " + fmtSize(g_dlStatus.networkBytes) : g_dlStatus.reason |
| 24 | src/app/main.cpp:681 | drawProgressOverlay | drawText | g_dlPaused ? "X  Continuar" : "X  Pausar" |
| 25 | src/app/main.cpp:682 | drawProgressOverlay | drawText | "B  Cancelar" |
| 26 | src/app/main.cpp:683 | drawProgressOverlay | drawText | "B: solicitar cancelamento" |
| 27 | src/app/main.cpp:684 | drawProgressOverlay | drawText | std::string("Y: ") + (wifi::running() ? "parar FTP \| " + wifi::url() : "iniciar FTP") |
| 28 | src/app/main.cpp:685 | drawProgressOverlay | drawText | "ZR Detalhes \| + Menu após operação \| − Sair" |
| 29 | src/app/main.cpp:696 | tickProgress | message | "Detalhes da transferência" |
| 30 | src/app/main.cpp:713 | tickProgress | drawProgressOverlay |  |
| 31 | src/app/main.cpp:743 | showBusy | drawText | text |
| 32 | src/app/main.cpp:744 | showBusy | drawText | std::string("B: cancelar \| Y: ") + (wifi::running() ? "parar FTP" : "iniciar FTP") |
| 33 | src/app/main.cpp:751 | manageFtpDuringDrive | modal | "Servidor FTP" |
| 34 | src/app/main.cpp:755 | manageFtpDuringDrive | message | "FTP indisponivel" |
| 35 | src/app/main.cpp:768 | driveNetworkPump | message | "Detalhes da operação" |
| 36 | src/app/main.cpp:772 | driveNetworkPump | showBusy | g_driveBusyText |
| 37 | src/app/main.cpp:826 | reloadBoth | modal | "Retomada indisponivel" |
| 38 | src/app/main.cpp:846 | driveLoad | showBusy | "Carregando o Google Drive..." |
| 39 | src/app/main.cpp:851 | driveLoad | message | "Google Drive" |
| 40 | src/app/main.cpp:882 | ensureDriveLogin | message | "Sem rede" |
| 41 | src/app/main.cpp:886 | ensureDriveLogin | showBusy | "Conectando ao Google Drive..." |
| 42 | src/app/main.cpp:893 | ensureDriveLogin | message | "Erro" |
| 43 | src/app/main.cpp:908 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 44 | src/app/main.cpp:920 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 45 | src/app/main.cpp:921 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 46 | src/app/main.cpp:923 | ensureDriveLogin | drawText | url |
| 47 | src/app/main.cpp:924 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 48 | src/app/main.cpp:925 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 49 | src/app/main.cpp:926 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 50 | src/app/main.cpp:928 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 51 | src/app/main.cpp:930 | ensureDriveLogin | drawText | "B  Cancelar" |
| 52 | src/app/main.cpp:1076 | doExtractZip | message | "ZIP" |
| 53 | src/app/main.cpp:1078 | doExtractZip | modal | "ZIP com senha" |
| 54 | src/app/main.cpp:1093 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 55 | src/app/main.cpp:1095 | doExtractZip | message | "Concluído" |
| 56 | src/app/main.cpp:1100 | doCompressZip | message | "ZIP" |
| 57 | src/app/main.cpp:1119 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 58 | src/app/main.cpp:1124 | showZipInfo | message | "ZIP" |
| 59 | src/app/main.cpp:1125 | showZipInfo | message | baseName(zipPath) |
| 60 | src/app/main.cpp:1190 | doProperties | message | title |
| 61 | src/app/main.cpp:1192 | doProperties | message | title |
| 62 | src/app/main.cpp:1204 | doProperties | message | "Cancelado" |
| 63 | src/app/main.cpp:1208 | doProperties | message | title |
| 64 | src/app/main.cpp:1213 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 65 | src/app/main.cpp:1225 | doSpaceAnalyzer | message | "Cancelado" |
| 66 | src/app/main.cpp:1231 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 67 | src/app/main.cpp:1239 | std::sort | modal | "Maiores itens" |
| 68 | src/app/main.cpp:1247 | propsMenu | modal | "Propriedades e espaço" |
| 69 | src/app/main.cpp:1260 | doCopyMove | message | "Aviso" |
| 70 | src/app/main.cpp:1264 | doCopyMove | message | "Movimentação protegida" |
| 71 | src/app/main.cpp:1268 | doCopyMove | message | "Aviso" |
| 72 | src/app/main.cpp:1277 | doCopyMove | showBusy | "Analisando pastas e arquivos do Drive..." |
| 73 | src/app/main.cpp:1284 | doCopyMove | message | "Google Drive" |
| 74 | src/app/main.cpp:1355 | doCopyMove | message | "Cancelado" |
| 75 | src/app/main.cpp:1359 | doCopyMove | message | "Atenção" |
| 76 | src/app/main.cpp:1361 | doCopyMove | message | "Concluído" |
| 77 | src/app/main.cpp:1370 | doDelete | modal | "Apagar" |
| 78 | src/app/main.cpp:1371 | doDelete | showBusy | "Apagando..." |
| 79 | src/app/main.cpp:1376 | doDelete | message | "Atenção" |
| 80 | src/app/main.cpp:1379 | doDelete | modal | "Apagar" |
| 81 | src/app/main.cpp:1382 | doDelete | modal | "Pasta importante" |
| 82 | src/app/main.cpp:1393 | doDelete | message | "Exclusão incompleta" |
| 83 | src/app/main.cpp:1404 | doRename | message | "Nome inválido" |
| 84 | src/app/main.cpp:1407 | doRename | showBusy | "Renomeando..." |
| 85 | src/app/main.cpp:1408 | doRename | message | "Erro" |
| 86 | src/app/main.cpp:1410 | doRename | message | "Já existe" |
| 87 | src/app/main.cpp:1412 | doRename | message | "Erro" |
| 88 | src/app/main.cpp:1424 | doMkdir | message | "Nome inválido" |
| 89 | src/app/main.cpp:1426 | doMkdir | showBusy | "Criando a pasta..." |
| 90 | src/app/main.cpp:1428 | doMkdir | message | "Erro" |
| 91 | src/app/main.cpp:1430 | doMkdir | message | "Erro" |
| 92 | src/app/main.cpp:1444 | launchNro | message | "Não disponível" |
| 93 | src/app/main.cpp:1452 | launchNro | message | "Não foi possível abrir" |
| 94 | src/app/main.cpp:1474 | openCur | modal | "Arquivo ZIP" |
| 95 | src/app/main.cpp:1478 | openCur | message | "ZIP" |
| 96 | src/app/main.cpp:1482 | openCur | modal | "Abrir programa" |
| 97 | src/app/main.cpp:1485 | openCur | message | e.name |
| 98 | src/app/main.cpp:1487 | openCur | message | e.name |
| 99 | src/app/main.cpp:1536 | logoutAll | message | "Google Drive" |
| 100 | src/app/main.cpp:1549 | cloudMenu | modal | "Google Drive e conta" |
| 101 | src/app/main.cpp:1554 | cloudMenu | message | "Google Drive" |
| 102 | src/app/main.cpp:1557 | cloudMenu | showBusy | "Reconectando conta salva..." |
| 103 | src/app/main.cpp:1559 | cloudMenu | message | "Google Drive" |
| 104 | src/app/main.cpp:1561 | cloudMenu | message | "Google Drive" |
| 105 | src/app/main.cpp:1564 | cloudMenu | modal | "Desconectar conta" |
| 106 | src/app/main.cpp:1566 | cloudMenu | modal | "Trocar de conta" |
| 107 | src/app/main.cpp:1570 | cloudMenu | modal | "Esquecer esta conta" |
| 108 | src/app/main.cpp:1572 | cloudMenu | message | "Google Drive" |
| 109 | src/app/main.cpp:1580 | goToPath | message | "Pasta não encontrada" |
| 110 | src/app/main.cpp:1598 | favoritesList | message | "Favoritos" |
| 111 | src/app/main.cpp:1602 | favoritesList | modal | "Favoritos" |
| 112 | src/app/main.cpp:1606 | favoritesList | modal | baseName(g_favs[r]) |
| 113 | src/app/main.cpp:1619 | historyList | message | "Pastas recentes" |
| 114 | src/app/main.cpp:1624 | historyList | modal | "Pastas recentes" |
| 115 | src/app/main.cpp:1631 | historyList | modal | "Limpar o histórico" |
| 116 | src/app/main.cpp:1649 | favMenu | modal | "Favoritos e histórico" |
| 117 | src/app/main.cpp:1656 | favMenu | message | "Favoritos" |
| 118 | src/app/main.cpp:1660 | favMenu | message | "Favoritos" |
| 119 | src/app/main.cpp:1665 | favMenu | message | "Favoritos" |
| 120 | src/app/main.cpp:1681 | sortMenu | modal | "Ordenar e buscar" |
| 121 | src/app/main.cpp:1709 | sortMenu | message | "Diagnóstico de tamanhos" |
| 122 | src/app/main.cpp:1731 | selectionMenu | modal | "Seleção múltipla" |
| 123 | src/app/main.cpp:1774 | enqueueTransfer | message | "Fila local" |
| 124 | src/app/main.cpp:1778 | enqueueTransfer | message | "Fila" |
| 125 | src/app/main.cpp:1780 | enqueueTransfer | message | "Fila" |
| 126 | src/app/main.cpp:1783 | enqueueTransfer | message | "Fila cheia" |
| 127 | src/app/main.cpp:1791 | enqueueTransfer | message | "Adicionado à fila" |
| 128 | src/app/main.cpp:1795 | runTransferQueue | message | "Fila vazia" |
| 129 | src/app/main.cpp:1824 | runTransferQueue | message | "Fila interrompida" |
| 130 | src/app/main.cpp:1826 | runTransferQueue | message | "Fila concluída" |
| 131 | src/app/main.cpp:1836 | transferQueueMenu | modal | "Fila de transferências" |
| 132 | src/app/main.cpp:1850 | transferQueueMenu | message | "Fila vazia" |
| 133 | src/app/main.cpp:1857 | transferQueueMenu | modal | "Tarefas pendentes" |
| 134 | src/app/main.cpp:1860 | transferQueueMenu | modal | "Limpar fila" |
| 135 | src/app/main.cpp:1863 | transferQueueMenu | message | "Fila limpa" |
| 136 | src/app/main.cpp:1870 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 137 | src/app/main.cpp:1877 | wifiMenu | modal | "Servidor FTP" |
| 138 | src/app/main.cpp:1888 | wifiMenu | modal | "Autorizar FTP" |
| 139 | src/app/main.cpp:1896 | wifiMenu | message | "FTP indisponível" |
| 140 | src/app/main.cpp:1899 | wifiMenu | modal | "Servidor FTP ativo" |
| 141 | src/app/main.cpp:1918 | downloadsMenu | message | "Downloads do Drive" |
| 142 | src/app/main.cpp:1926 | downloadsMenu | message | "Downloads do Drive" |
| 143 | src/app/main.cpp:1935 | downloadsMenu | modal | "Downloads do Drive" |
| 144 | src/app/main.cpp:1944 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 145 | src/app/main.cpp:1948 | downloadsMenu | modal | "Download interrompido" |
| 146 | src/app/main.cpp:1968 | downloadsMenu | message | "Downloads do Drive" |
| 147 | src/app/main.cpp:1972 | downloadsMenu | message | "Downloads do Drive" |
| 148 | src/app/main.cpp:1978 | executablePath | message | "Caminho do NRO em execução" |
| 149 | src/app/main.cpp:1982 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 150 | src/app/main.cpp:1994 | buildMenu | showBusy | "Conferindo NROs, somente leitura..." |
| 151 | src/app/main.cpp:2000 | buildMenu | message | "Copias do aplicativo" |
| 152 | src/app/main.cpp:2012 | buildMenu | modal | "Copias do aplicativo" |
| 153 | src/app/main.cpp:2024 | buildMenu | message | "Metadados da copia" |
| 154 | src/app/main.cpp:2066 | updatesMenu | modal | "Atualizações" |
| 155 | src/app/main.cpp:2079 | updatesMenu | message | "Atualizações" |
| 156 | src/app/main.cpp:2083 | updatesMenu | message | "Notas da versão" |
| 157 | src/app/main.cpp:2086 | updatesMenu | modal | "Baixar atualizacao" |
| 158 | src/app/main.cpp:2090 | updatesMenu | message | "Atualizações" |
| 159 | src/app/main.cpp:2097 | updatesMenu | message | "Instalacao bloqueada" |
| 160 | src/app/main.cpp:2101 | updatesMenu | message | "Atualizações" |
| 161 | src/app/main.cpp:2103 | updatesMenu | message | "Canal diferente" |
| 162 | src/app/main.cpp:2104 | updatesMenu | modal | choice == 4 ? "Recuperar versao anterior" : "Instalar atualizacao" |
| 163 | src/app/main.cpp:2111 | updatesMenu | message | "Auxiliar invalido" |
| 164 | src/app/main.cpp:2125 | updatesMenu | message | "Rollback" |
| 165 | src/app/main.cpp:2134 | updatesMenu | message | "Atualizações" |
| 166 | src/app/main.cpp:2136 | updatesMenu | modal | "Canal de atualizacao" |
| 167 | src/app/main.cpp:2142 | updatesMenu | message | "Atualizações" |
| 168 | src/app/main.cpp:2162 | extractSelectedZips | message | "ZIP" |
| 169 | src/app/main.cpp:2168 | extractSelectedZips | message | "ZIP" |
| 170 | src/app/main.cpp:2173 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 171 | src/app/main.cpp:2178 | extractSelectedZips | message | "ZIP" |
| 172 | src/app/main.cpp:2202 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 173 | src/app/main.cpp:2213 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 174 | src/app/main.cpp:2219 | filesAndFoldersMenu | message | "Pasta atual" |
| 175 | src/app/main.cpp:2236 | transfersMenu | modal | "Transferências" |
| 176 | src/app/main.cpp:2257 | organizationMenu | modal | "Organização" |
| 177 | src/app/main.cpp:2285 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 178 | src/app/main.cpp:2293 | systemMenu | modal | "Sistema" |
| 179 | src/app/main.cpp:2309 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 180 | src/app/main.cpp:2359 | actionsMenu | modal | "Ações — seleção" |
| 181 | src/app/main.cpp:2365 | actionsMenu | message | "Seleção alterada" |
| 182 | src/app/main.cpp:2379 | actionsMenu | modal | "Compactar em ZIP" |
| 183 | src/app/main.cpp:2496 | main | showBusy | "Restaurando conta Google Drive..." |
| 184 | src/app/main.cpp:2530 | main | message | "Auxiliar nao iniciado" |
| 185 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 186 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 187 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 188 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 189 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 190 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 191 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 192 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 193 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 194 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 195 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 196 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 197 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 198 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 199 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 200 | src/ui/dialog.cpp:151 | Dialog::touch | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 201 | src/ui/dialog.cpp:152 | Dialog::touch | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 202 | src/ui/dialog.cpp:160 | Dialog::touch | drawText | row.text |
| 203 | src/ui/dialog.cpp:162 | Dialog::touch | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 204 | src/ui/dialog.cpp:164 | Dialog::touch | drawText | "B  Voltar" |
| 205 | src/ui/dialog.cpp:166 | Dialog::touch | drawText | "← Anterior" |
| 206 | src/ui/dialog.cpp:168 | Dialog::touch | drawText | "Próxima →" |
| 207 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer[i].key |
| 208 | src/ui/menu_view.cpp:14 | drawFooter | drawText | navigation::footer[i].label |
