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
| 17 | src/app/main.cpp:753 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:767 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:820 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:882 | reloadBoth | modal | "Retomada indisponivel" |
| 21 | src/app/main.cpp:902 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 22 | src/app/main.cpp:907 | driveLoad | message | "Google Drive" |
| 23 | src/app/main.cpp:939 | ensureDriveLogin | message | "Sem rede" |
| 24 | src/app/main.cpp:943 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 25 | src/app/main.cpp:948 | ensureDriveLogin | message | "Conta preservada" |
| 26 | src/app/main.cpp:955 | ensureDriveLogin | message | "Erro" |
| 27 | src/app/main.cpp:974 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 28 | src/app/main.cpp:986 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 29 | src/app/main.cpp:987 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 30 | src/app/main.cpp:989 | ensureDriveLogin | drawText | url |
| 31 | src/app/main.cpp:990 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 32 | src/app/main.cpp:991 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 33 | src/app/main.cpp:992 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 34 | src/app/main.cpp:994 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 35 | src/app/main.cpp:996 | ensureDriveLogin | drawText | "B  Cancelar" |
| 36 | src/app/main.cpp:1142 | doExtractZip | message | "ZIP" |
| 37 | src/app/main.cpp:1144 | doExtractZip | modal | "ZIP com senha" |
| 38 | src/app/main.cpp:1159 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 39 | src/app/main.cpp:1161 | doExtractZip | message | "Concluído" |
| 40 | src/app/main.cpp:1166 | doCompressZip | message | "ZIP" |
| 41 | src/app/main.cpp:1185 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 42 | src/app/main.cpp:1190 | showZipInfo | message | "ZIP" |
| 43 | src/app/main.cpp:1191 | showZipInfo | message | baseName(zipPath) |
| 44 | src/app/main.cpp:1256 | doProperties | message | title |
| 45 | src/app/main.cpp:1258 | doProperties | message | title |
| 46 | src/app/main.cpp:1270 | doProperties | message | "Cancelado" |
| 47 | src/app/main.cpp:1274 | doProperties | message | title |
| 48 | src/app/main.cpp:1279 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 49 | src/app/main.cpp:1291 | doSpaceAnalyzer | message | "Cancelado" |
| 50 | src/app/main.cpp:1297 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 51 | src/app/main.cpp:1305 | std::sort | modal | "Maiores itens" |
| 52 | src/app/main.cpp:1313 | propsMenu | modal | "Propriedades e espaço" |
| 53 | src/app/main.cpp:1326 | doCopyMove | message | "Aviso" |
| 54 | src/app/main.cpp:1330 | doCopyMove | message | "Movimentação protegida" |
| 55 | src/app/main.cpp:1334 | doCopyMove | message | "Aviso" |
| 56 | src/app/main.cpp:1350 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 57 | src/app/main.cpp:1357 | doCopyMove | message | "Google Drive" |
| 58 | src/app/main.cpp:1428 | doCopyMove | message | "Cancelado" |
| 59 | src/app/main.cpp:1432 | doCopyMove | message | "Atenção" |
| 60 | src/app/main.cpp:1434 | doCopyMove | message | "Concluído" |
| 61 | src/app/main.cpp:1443 | doDelete | modal | "Apagar" |
| 62 | src/app/main.cpp:1444 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 63 | src/app/main.cpp:1449 | doDelete | message | "Atenção" |
| 64 | src/app/main.cpp:1452 | doDelete | modal | "Apagar" |
| 65 | src/app/main.cpp:1455 | doDelete | modal | "Pasta importante" |
| 66 | src/app/main.cpp:1466 | doDelete | message | "Exclusão incompleta" |
| 67 | src/app/main.cpp:1477 | doRename | message | "Nome inválido" |
| 68 | src/app/main.cpp:1480 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 69 | src/app/main.cpp:1481 | doRename | message | "Erro" |
| 70 | src/app/main.cpp:1483 | doRename | message | "Já existe" |
| 71 | src/app/main.cpp:1485 | doRename | message | "Erro" |
| 72 | src/app/main.cpp:1497 | doMkdir | message | "Nome inválido" |
| 73 | src/app/main.cpp:1499 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 74 | src/app/main.cpp:1501 | doMkdir | message | "Erro" |
| 75 | src/app/main.cpp:1503 | doMkdir | message | "Erro" |
| 76 | src/app/main.cpp:1517 | launchNro | message | "Não disponível" |
| 77 | src/app/main.cpp:1525 | launchNro | message | "Não foi possível abrir" |
| 78 | src/app/main.cpp:1547 | openCur | modal | "Arquivo ZIP" |
| 79 | src/app/main.cpp:1551 | openCur | message | "ZIP" |
| 80 | src/app/main.cpp:1555 | openCur | modal | "Abrir programa" |
| 81 | src/app/main.cpp:1558 | openCur | message | e.name |
| 82 | src/app/main.cpp:1560 | openCur | message | e.name |
| 83 | src/app/main.cpp:1609 | logoutAll | message | "Google Drive" |
| 84 | src/app/main.cpp:1618 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 85 | src/app/main.cpp:1637 | cloudMenu | modal | "Google Drive e conta" |
| 86 | src/app/main.cpp:1643 | cloudMenu | message | "Conta preservada" |
| 87 | src/app/main.cpp:1652 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 88 | src/app/main.cpp:1654 | cloudMenu | message | "Google Drive" |
| 89 | src/app/main.cpp:1658 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 90 | src/app/main.cpp:1660 | cloudMenu | message | "Google Drive" |
| 91 | src/app/main.cpp:1662 | cloudMenu | message | "Google Drive" |
| 92 | src/app/main.cpp:1665 | cloudMenu | modal | "Desconectar conta" |
| 93 | src/app/main.cpp:1667 | cloudMenu | modal | "Trocar de conta" |
| 94 | src/app/main.cpp:1671 | cloudMenu | modal | "Esquecer esta conta" |
| 95 | src/app/main.cpp:1673 | cloudMenu | message | "Google Drive" |
| 96 | src/app/main.cpp:1681 | goToPath | message | "Pasta não encontrada" |
| 97 | src/app/main.cpp:1696 | clearFavorites | modal | "Limpar favoritos" |
| 98 | src/app/main.cpp:1701 | clearFavorites | message | "Favoritos preservados" |
| 99 | src/app/main.cpp:1707 | clearFavorites | message | "Favoritos preservados" |
| 100 | src/app/main.cpp:1713 | clearFavorites | message | "Favoritos" |
| 101 | src/app/main.cpp:1719 | favoritesList | message | "Favoritos" |
| 102 | src/app/main.cpp:1723 | favoritesList | modal | "Favoritos" |
| 103 | src/app/main.cpp:1727 | favoritesList | modal | baseName(g_favs\[r\]) |
| 104 | src/app/main.cpp:1740 | historyList | message | "Pastas recentes" |
| 105 | src/app/main.cpp:1745 | historyList | modal | "Pastas recentes" |
| 106 | src/app/main.cpp:1752 | historyList | modal | "Limpar o histórico" |
| 107 | src/app/main.cpp:1770 | favMenu | modal | "Favoritos e histórico" |
| 108 | src/app/main.cpp:1777 | favMenu | message | "Favoritos" |
| 109 | src/app/main.cpp:1781 | favMenu | message | "Favoritos" |
| 110 | src/app/main.cpp:1786 | favMenu | message | "Favoritos" |
| 111 | src/app/main.cpp:1804 | sortMenu | modal | "Ordenar e buscar" |
| 112 | src/app/main.cpp:1832 | sortMenu | message | "Diagnóstico de tamanhos" |
| 113 | src/app/main.cpp:1854 | selectionMenu | modal | "Seleção múltipla" |
| 114 | src/app/main.cpp:1897 | enqueueTransfer | message | "Fila local" |
| 115 | src/app/main.cpp:1901 | enqueueTransfer | message | "Fila" |
| 116 | src/app/main.cpp:1903 | enqueueTransfer | message | "Fila" |
| 117 | src/app/main.cpp:1906 | enqueueTransfer | message | "Fila cheia" |
| 118 | src/app/main.cpp:1914 | enqueueTransfer | message | "Adicionado à fila" |
| 119 | src/app/main.cpp:1918 | runTransferQueue | message | "Fila vazia" |
| 120 | src/app/main.cpp:1947 | runTransferQueue | message | "Fila interrompida" |
| 121 | src/app/main.cpp:1949 | runTransferQueue | message | "Fila concluída" |
| 122 | src/app/main.cpp:1959 | transferQueueMenu | modal | "Fila de transferências" |
| 123 | src/app/main.cpp:1973 | transferQueueMenu | message | "Fila vazia" |
| 124 | src/app/main.cpp:1982 | transferQueueMenu | modal | "Tarefas pendentes" |
| 125 | src/app/main.cpp:1985 | transferQueueMenu | modal | "Limpar fila" |
| 126 | src/app/main.cpp:1988 | transferQueueMenu | message | "Fila limpa" |
| 127 | src/app/main.cpp:1995 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 128 | src/app/main.cpp:2002 | wifiMenu | modal | "Servidor FTP" |
| 129 | src/app/main.cpp:2013 | wifiMenu | modal | "Autorizar FTP" |
| 130 | src/app/main.cpp:2020 | wifiMenu | message | "FTP indisponível" |
| 131 | src/app/main.cpp:2023 | wifiMenu | modal | "Servidor FTP ativo" |
| 132 | src/app/main.cpp:2029 | wifiMenu | modal | "Parar servidor FTP" |
| 133 | src/app/main.cpp:2047 | downloadsMenu | message | "Downloads do Drive" |
| 134 | src/app/main.cpp:2055 | downloadsMenu | message | "Downloads do Drive" |
| 135 | src/app/main.cpp:2064 | downloadsMenu | modal | "Downloads do Drive" |
| 136 | src/app/main.cpp:2073 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 137 | src/app/main.cpp:2078 | downloadsMenu | modal | "Download do Google Drive" |
| 138 | src/app/main.cpp:2101 | downloadsMenu | message | "Downloads do Drive" |
| 139 | src/app/main.cpp:2105 | downloadsMenu | message | "Downloads do Drive" |
| 140 | src/app/main.cpp:2150 | logsMenu | modal | "Migração e logs" |
| 141 | src/app/main.cpp:2156 | logsMenu | message | "Dados da sessão" |
| 142 | src/app/main.cpp:2158 | logsMenu | message | "Detalhes técnicos" |
| 143 | src/app/main.cpp:2172 | logsMenu | message | "Verificação da migração" |
| 144 | src/app/main.cpp:2176 | executablePath | message | "Caminho do NRO em execução" |
| 145 | src/app/main.cpp:2180 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 146 | src/app/main.cpp:2195 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 147 | src/app/main.cpp:2201 | buildMenu | message | "Copias do aplicativo" |
| 148 | src/app/main.cpp:2213 | buildMenu | modal | "Copias do aplicativo" |
| 149 | src/app/main.cpp:2225 | buildMenu | message | "Metadados da copia" |
| 150 | src/app/main.cpp:2271 | performUpdateAction | message | "Consulta não executada" |
| 151 | src/app/main.cpp:2277 | performUpdateAction | modal | "Verificar atualizações" |
| 152 | src/app/main.cpp:2282 | performUpdateAction | message | "Informações técnicas" |
| 153 | src/app/main.cpp:2289 | performUpdateAction | message | "Notas da versão" |
| 154 | src/app/main.cpp:2291 | performUpdateAction | modal | "Baixar atualização" |
| 155 | src/app/main.cpp:2295 | performUpdateAction | message | "Atualizações" |
| 156 | src/app/main.cpp:2302 | performUpdateAction | message | "Instalação bloqueada" |
| 157 | src/app/main.cpp:2305 | performUpdateAction | message | "Atualizações" |
| 158 | src/app/main.cpp:2307 | performUpdateAction | message | "Canal diferente" |
| 159 | src/app/main.cpp:2308 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 160 | src/app/main.cpp:2315 | performUpdateAction | message | "Auxiliar inválido" |
| 161 | src/app/main.cpp:2329 | performUpdateAction | message | "Rollback" |
| 162 | src/app/main.cpp:2338 | performUpdateAction | message | "Atualizações" |
| 163 | src/app/main.cpp:2340 | performUpdateAction | modal | "Canal de atualização" |
| 164 | src/app/main.cpp:2346 | performUpdateAction | message | "Atualizações" |
| 165 | src/app/main.cpp:2356 | updatesMenu | modal | "Atualizações" |
| 166 | src/app/main.cpp:2373 | updatesMenu | message | "Informações técnicas" |
| 167 | src/app/main.cpp:2377 | updatesMenu | modal | "Download e instalação" |
| 168 | src/app/main.cpp:2403 | extractSelectedZips | message | "ZIP" |
| 169 | src/app/main.cpp:2409 | extractSelectedZips | message | "ZIP" |
| 170 | src/app/main.cpp:2414 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 171 | src/app/main.cpp:2419 | extractSelectedZips | message | "ZIP" |
| 172 | src/app/main.cpp:2443 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 173 | src/app/main.cpp:2454 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 174 | src/app/main.cpp:2460 | filesAndFoldersMenu | message | "Pasta atual" |
| 175 | src/app/main.cpp:2477 | transfersMenu | modal | "Transferências" |
| 176 | src/app/main.cpp:2493 | transfersMenu | message | "Atividades e direções" |
| 177 | src/app/main.cpp:2538 | ~Reset | modal | "Menu rápido" |
| 178 | src/app/main.cpp:2550 | ~Reset | message | "Operação em andamento" |
| 179 | src/app/main.cpp:2565 | organizationMenu | modal | "Organização" |
| 180 | src/app/main.cpp:2597 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 181 | src/app/main.cpp:2605 | systemMenu | modal | "Sistema" |
| 182 | src/app/main.cpp:2621 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 183 | src/app/main.cpp:2673 | actionsMenu | modal | "Ações — seleção" |
| 184 | src/app/main.cpp:2679 | actionsMenu | message | "Seleção alterada" |
| 185 | src/app/main.cpp:2693 | actionsMenu | modal | "Compactar em ZIP" |
| 186 | src/app/main.cpp:2818 | main | message | "Instalação / cópias preservadas" |
| 187 | src/app/main.cpp:2820 | main | message | "Verificação da migração" |
| 188 | src/app/main.cpp:2822 | main | modal | "Migração não concluída" |
| 189 | src/app/main.cpp:2825 | main | message | "Detalhes técnicos" |
| 190 | src/app/main.cpp:2874 | main | message | "Auxiliar nao iniciado" |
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
| 206 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 207 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 208 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 209 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 210 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 211 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 212 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 213 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 214 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 215 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 216 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 217 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 218 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 219 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 220 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 221 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 222 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 223 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 224 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 225 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 226 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 227 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 228 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 229 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 230 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 231 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 232 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(int(ratio * 100)) + "%" |
| 233 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 234 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 235 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
