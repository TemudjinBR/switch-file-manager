# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:414 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:415 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:422 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:439 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:446 | drawPane | drawText | db |
| 6 | src/app/main.cpp:449 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:451 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:468 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:469 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:475 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:485 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:488 | drawMain | drawText | t |
| 13 | src/app/main.cpp:499 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:502 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:668 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:680 | message | modal | title |
| 17 | src/app/main.cpp:770 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:784 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:837 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:856 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:861 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:928 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:949 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:953 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:961 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:983 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:987 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:992 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:999 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1018 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1030 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1031 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1033 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1034 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1035 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1036 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1038 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1040 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1186 | doExtractZip | message | "ZIP" |
| 40 | src/app/main.cpp:1188 | doExtractZip | modal | "ZIP com senha" |
| 41 | src/app/main.cpp:1209 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 42 | src/app/main.cpp:1211 | doExtractZip | message | "Concluído" |
| 43 | src/app/main.cpp:1216 | doCompressZip | message | "ZIP" |
| 44 | src/app/main.cpp:1235 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 45 | src/app/main.cpp:1240 | showZipInfo | message | "ZIP" |
| 46 | src/app/main.cpp:1241 | showZipInfo | message | baseName(zipPath) |
| 47 | src/app/main.cpp:1306 | doProperties | message | title |
| 48 | src/app/main.cpp:1308 | doProperties | message | title |
| 49 | src/app/main.cpp:1320 | doProperties | message | "Cancelado" |
| 50 | src/app/main.cpp:1324 | doProperties | message | title |
| 51 | src/app/main.cpp:1329 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 52 | src/app/main.cpp:1341 | doSpaceAnalyzer | message | "Cancelado" |
| 53 | src/app/main.cpp:1347 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 54 | src/app/main.cpp:1355 | std::sort | modal | "Maiores itens" |
| 55 | src/app/main.cpp:1363 | propsMenu | modal | "Propriedades e espaço" |
| 56 | src/app/main.cpp:1377 | doCopyMove | message | "Aviso" |
| 57 | src/app/main.cpp:1381 | doCopyMove | message | "Movimentação protegida" |
| 58 | src/app/main.cpp:1385 | doCopyMove | message | "Aviso" |
| 59 | src/app/main.cpp:1401 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 60 | src/app/main.cpp:1408 | doCopyMove | message | "Google Drive" |
| 61 | src/app/main.cpp:1479 | doCopyMove | message | "Cancelado" |
| 62 | src/app/main.cpp:1483 | doCopyMove | message | "Atenção" |
| 63 | src/app/main.cpp:1485 | doCopyMove | message | "Concluído" |
| 64 | src/app/main.cpp:1495 | doDelete | modal | "Apagar" |
| 65 | src/app/main.cpp:1496 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 66 | src/app/main.cpp:1501 | doDelete | message | "Atenção" |
| 67 | src/app/main.cpp:1504 | doDelete | modal | "Apagar" |
| 68 | src/app/main.cpp:1507 | doDelete | modal | "Pasta importante" |
| 69 | src/app/main.cpp:1518 | doDelete | message | "Exclusão incompleta" |
| 70 | src/app/main.cpp:1530 | doRename | message | "Nome inválido" |
| 71 | src/app/main.cpp:1533 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 72 | src/app/main.cpp:1534 | doRename | message | "Erro" |
| 73 | src/app/main.cpp:1536 | doRename | message | "Já existe" |
| 74 | src/app/main.cpp:1538 | doRename | message | "Erro" |
| 75 | src/app/main.cpp:1551 | doMkdir | message | "Nome inválido" |
| 76 | src/app/main.cpp:1553 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 77 | src/app/main.cpp:1555 | doMkdir | message | "Erro" |
| 78 | src/app/main.cpp:1557 | doMkdir | message | "Erro" |
| 79 | src/app/main.cpp:1571 | launchNro | message | "Não disponível" |
| 80 | src/app/main.cpp:1579 | launchNro | message | "Não foi possível abrir" |
| 81 | src/app/main.cpp:1592 | openCur | message | "Limite da navegação" |
| 82 | src/app/main.cpp:1608 | openCur | modal | "Arquivo ZIP" |
| 83 | src/app/main.cpp:1612 | openCur | message | "ZIP" |
| 84 | src/app/main.cpp:1616 | openCur | modal | "Abrir programa" |
| 85 | src/app/main.cpp:1619 | openCur | message | e.name |
| 86 | src/app/main.cpp:1621 | openCur | message | e.name |
| 87 | src/app/main.cpp:1676 | logoutAll | message | "Google Drive" |
| 88 | src/app/main.cpp:1686 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 89 | src/app/main.cpp:1709 | cloudMenu | modal | "Google Drive e conta" |
| 90 | src/app/main.cpp:1715 | cloudMenu | message | "Conta preservada" |
| 91 | src/app/main.cpp:1724 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 92 | src/app/main.cpp:1726 | cloudMenu | message | "Google Drive" |
| 93 | src/app/main.cpp:1730 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 94 | src/app/main.cpp:1732 | cloudMenu | message | "Google Drive" |
| 95 | src/app/main.cpp:1734 | cloudMenu | message | "Google Drive" |
| 96 | src/app/main.cpp:1737 | cloudMenu | modal | "Desconectar conta" |
| 97 | src/app/main.cpp:1739 | cloudMenu | modal | "Trocar de conta" |
| 98 | src/app/main.cpp:1743 | cloudMenu | modal | "Esquecer esta conta" |
| 99 | src/app/main.cpp:1745 | cloudMenu | message | "Google Drive" |
| 100 | src/app/main.cpp:1753 | goToPath | message | "Pasta não encontrada" |
| 101 | src/app/main.cpp:1768 | clearFavorites | modal | "Limpar favoritos" |
| 102 | src/app/main.cpp:1773 | clearFavorites | message | "Favoritos preservados" |
| 103 | src/app/main.cpp:1779 | clearFavorites | message | "Favoritos preservados" |
| 104 | src/app/main.cpp:1785 | clearFavorites | message | "Favoritos" |
| 105 | src/app/main.cpp:1791 | favoritesList | message | "Favoritos" |
| 106 | src/app/main.cpp:1795 | favoritesList | modal | "Favoritos" |
| 107 | src/app/main.cpp:1799 | favoritesList | modal | baseName(g_favs\[r\]) |
| 108 | src/app/main.cpp:1812 | historyList | message | "Pastas recentes" |
| 109 | src/app/main.cpp:1817 | historyList | modal | "Pastas recentes" |
| 110 | src/app/main.cpp:1824 | historyList | modal | "Limpar o histórico" |
| 111 | src/app/main.cpp:1842 | favMenu | modal | "Favoritos e histórico" |
| 112 | src/app/main.cpp:1849 | favMenu | message | "Favoritos" |
| 113 | src/app/main.cpp:1853 | favMenu | message | "Favoritos" |
| 114 | src/app/main.cpp:1858 | favMenu | message | "Favoritos" |
| 115 | src/app/main.cpp:1876 | sortMenu | modal | "Ordenar e buscar" |
| 116 | src/app/main.cpp:1904 | sortMenu | message | "Diagnóstico de tamanhos" |
| 117 | src/app/main.cpp:1926 | selectionMenu | modal | "Seleção múltipla" |
| 118 | src/app/main.cpp:1969 | enqueueTransfer | message | "Fila local" |
| 119 | src/app/main.cpp:1973 | enqueueTransfer | message | "Fila" |
| 120 | src/app/main.cpp:1975 | enqueueTransfer | message | "Fila" |
| 121 | src/app/main.cpp:1978 | enqueueTransfer | message | "Fila cheia" |
| 122 | src/app/main.cpp:1986 | enqueueTransfer | message | "Adicionado à fila" |
| 123 | src/app/main.cpp:1990 | runTransferQueue | message | "Fila vazia" |
| 124 | src/app/main.cpp:2019 | runTransferQueue | message | "Fila interrompida" |
| 125 | src/app/main.cpp:2021 | runTransferQueue | message | "Fila concluída" |
| 126 | src/app/main.cpp:2031 | transferQueueMenu | modal | "Fila de transferências" |
| 127 | src/app/main.cpp:2045 | transferQueueMenu | message | "Fila vazia" |
| 128 | src/app/main.cpp:2054 | transferQueueMenu | modal | "Tarefas pendentes" |
| 129 | src/app/main.cpp:2057 | transferQueueMenu | modal | "Limpar fila" |
| 130 | src/app/main.cpp:2060 | transferQueueMenu | message | "Fila limpa" |
| 131 | src/app/main.cpp:2067 | networkDiagnostic | message | "Diagnóstico de rede" |
| 132 | src/app/main.cpp:2069 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 133 | src/app/main.cpp:2076 | wifiMenu | modal | "Servidor FTP" |
| 134 | src/app/main.cpp:2087 | wifiMenu | modal | "Autorizar FTP" |
| 135 | src/app/main.cpp:2094 | wifiMenu | message | "FTP indisponível" |
| 136 | src/app/main.cpp:2097 | wifiMenu | modal | "Servidor FTP ativo" |
| 137 | src/app/main.cpp:2103 | wifiMenu | modal | "Parar servidor FTP" |
| 138 | src/app/main.cpp:2122 | downloadsMenu | message | "Downloads do Drive" |
| 139 | src/app/main.cpp:2130 | downloadsMenu | message | "Downloads do Drive" |
| 140 | src/app/main.cpp:2139 | downloadsMenu | modal | "Downloads do Drive" |
| 141 | src/app/main.cpp:2148 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 142 | src/app/main.cpp:2153 | downloadsMenu | modal | "Download do Google Drive" |
| 143 | src/app/main.cpp:2176 | downloadsMenu | message | "Downloads do Drive" |
| 144 | src/app/main.cpp:2180 | downloadsMenu | message | "Downloads do Drive" |
| 145 | src/app/main.cpp:2232 | logsMenu | modal | "Migração e logs" |
| 146 | src/app/main.cpp:2238 | logsMenu | message | "Dados da sessão" |
| 147 | src/app/main.cpp:2240 | logsMenu | message | "Detalhes técnicos" |
| 148 | src/app/main.cpp:2246 | logsMenu | message | "Verificação adiada" |
| 149 | src/app/main.cpp:2257 | logsMenu | message | "Verificação da migração" |
| 150 | src/app/main.cpp:2261 | executablePath | message | "Caminho do NRO em execução" |
| 151 | src/app/main.cpp:2265 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 152 | src/app/main.cpp:2280 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 153 | src/app/main.cpp:2286 | buildMenu | message | "Copias do aplicativo" |
| 154 | src/app/main.cpp:2298 | buildMenu | modal | "Copias do aplicativo" |
| 155 | src/app/main.cpp:2310 | buildMenu | message | "Metadados da copia" |
| 156 | src/app/main.cpp:2356 | performUpdateAction | message | "Consulta não executada" |
| 157 | src/app/main.cpp:2362 | performUpdateAction | modal | "Verificar atualizações" |
| 158 | src/app/main.cpp:2367 | performUpdateAction | message | "Informações técnicas" |
| 159 | src/app/main.cpp:2374 | performUpdateAction | message | "Notas da versão" |
| 160 | src/app/main.cpp:2376 | performUpdateAction | modal | "Baixar atualização" |
| 161 | src/app/main.cpp:2380 | performUpdateAction | message | "Atualizações" |
| 162 | src/app/main.cpp:2387 | performUpdateAction | message | "Instalação bloqueada" |
| 163 | src/app/main.cpp:2390 | performUpdateAction | message | "Atualizações" |
| 164 | src/app/main.cpp:2392 | performUpdateAction | message | "Canal diferente" |
| 165 | src/app/main.cpp:2393 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 166 | src/app/main.cpp:2400 | performUpdateAction | message | "Auxiliar inválido" |
| 167 | src/app/main.cpp:2414 | performUpdateAction | message | "Rollback" |
| 168 | src/app/main.cpp:2423 | performUpdateAction | message | "Atualizações" |
| 169 | src/app/main.cpp:2425 | performUpdateAction | modal | "Canal de atualização" |
| 170 | src/app/main.cpp:2431 | performUpdateAction | message | "Atualizações" |
| 171 | src/app/main.cpp:2441 | updatesMenu | modal | "Atualizações" |
| 172 | src/app/main.cpp:2458 | updatesMenu | message | "Informações técnicas" |
| 173 | src/app/main.cpp:2462 | updatesMenu | modal | "Download e instalação" |
| 174 | src/app/main.cpp:2488 | extractSelectedZips | message | "ZIP" |
| 175 | src/app/main.cpp:2494 | extractSelectedZips | message | "ZIP" |
| 176 | src/app/main.cpp:2499 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 177 | src/app/main.cpp:2504 | extractSelectedZips | message | "ZIP" |
| 178 | src/app/main.cpp:2528 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 179 | src/app/main.cpp:2539 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 180 | src/app/main.cpp:2545 | filesAndFoldersMenu | message | "Pasta atual" |
| 181 | src/app/main.cpp:2562 | transfersMenu | modal | "Transferências" |
| 182 | src/app/main.cpp:2578 | transfersMenu | message | "Atividades e direções" |
| 183 | src/app/main.cpp:2623 | ~Reset | modal | "Menu rápido" |
| 184 | src/app/main.cpp:2635 | ~Reset | message | "Operação em andamento" |
| 185 | src/app/main.cpp:2650 | organizationMenu | modal | "Organização" |
| 186 | src/app/main.cpp:2682 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 187 | src/app/main.cpp:2690 | systemMenu | modal | "Sistema" |
| 188 | src/app/main.cpp:2706 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 189 | src/app/main.cpp:2758 | actionsMenu | modal | "Ações — seleção" |
| 190 | src/app/main.cpp:2764 | actionsMenu | message | "Seleção alterada" |
| 191 | src/app/main.cpp:2778 | actionsMenu | modal | "Compactar em ZIP" |
| 192 | src/app/main.cpp:2893 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 193 | src/app/main.cpp:2895 | initializeLocalUi | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2963 | main | message | "Auxiliar nao iniciado" |
| 195 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 196 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 197 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 198 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 199 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 200 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 201 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 202 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 203 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 204 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 205 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 206 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 207 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 208 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 209 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 210 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 211 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 212 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 213 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 214 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 215 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 216 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 217 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 218 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 219 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 220 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 221 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 222 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 223 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 224 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 225 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 226 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 227 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 228 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 229 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 230 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 231 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 232 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 233 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 234 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 235 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 236 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(int(ratio * 100)) + "%" |
| 237 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 238 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 239 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 240 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 241 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
