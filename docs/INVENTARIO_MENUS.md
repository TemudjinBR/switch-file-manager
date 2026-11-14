# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:459 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:460 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:467 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:484 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:491 | drawPane | drawText | db |
| 6 | src/app/main.cpp:494 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:496 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:513 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:514 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:520 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:530 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:533 | drawMain | drawText | t |
| 13 | src/app/main.cpp:544 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:547 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:717 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:729 | message | modal | title |
| 17 | src/app/main.cpp:819 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:833 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:886 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:905 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:910 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:978 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:999 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:1003 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:1011 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1033 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:1037 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:1042 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:1049 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1068 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1080 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1081 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1083 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1084 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1085 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1086 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1088 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1090 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1237 | doExtractZip | message | "ZIP" |
| 40 | src/app/main.cpp:1239 | doExtractZip | modal | "ZIP com senha" |
| 41 | src/app/main.cpp:1260 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 42 | src/app/main.cpp:1262 | doExtractZip | message | "Concluído" |
| 43 | src/app/main.cpp:1268 | doCompressZip | message | "ZIP" |
| 44 | src/app/main.cpp:1287 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 45 | src/app/main.cpp:1292 | showZipInfo | message | "ZIP" |
| 46 | src/app/main.cpp:1293 | showZipInfo | message | baseName(zipPath) |
| 47 | src/app/main.cpp:1363 | doProperties | message | title |
| 48 | src/app/main.cpp:1365 | doProperties | message | title |
| 49 | src/app/main.cpp:1377 | doProperties | message | "Cálculo não concluído" |
| 50 | src/app/main.cpp:1381 | doProperties | message | title |
| 51 | src/app/main.cpp:1386 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 52 | src/app/main.cpp:1393 | doSpaceAnalyzer | message | "Índice não concluído" |
| 53 | src/app/main.cpp:1399 | doSpaceAnalyzer | message | "Análise não concluída" |
| 54 | src/app/main.cpp:1403 | doSpaceAnalyzer | message | "Análise não concluída" |
| 55 | src/app/main.cpp:1407 | doSpaceAnalyzer | message | "Erro" |
| 56 | src/app/main.cpp:1410 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 57 | src/app/main.cpp:1418 | std::sort | modal | "Maiores itens" |
| 58 | src/app/main.cpp:1426 | propsMenu | modal | "Propriedades e espaço" |
| 59 | src/app/main.cpp:1441 | doCopyMove | message | "Aviso" |
| 60 | src/app/main.cpp:1445 | doCopyMove | message | "Movimentação protegida" |
| 61 | src/app/main.cpp:1449 | doCopyMove | message | "Aviso" |
| 62 | src/app/main.cpp:1465 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 63 | src/app/main.cpp:1472 | doCopyMove | message | "Google Drive" |
| 64 | src/app/main.cpp:1543 | doCopyMove | message | "Cancelado" |
| 65 | src/app/main.cpp:1547 | doCopyMove | message | "Atenção" |
| 66 | src/app/main.cpp:1549 | doCopyMove | message | "Concluído" |
| 67 | src/app/main.cpp:1560 | doDelete | modal | "Apagar" |
| 68 | src/app/main.cpp:1561 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 69 | src/app/main.cpp:1566 | doDelete | message | "Atenção" |
| 70 | src/app/main.cpp:1569 | doDelete | modal | "Apagar" |
| 71 | src/app/main.cpp:1572 | doDelete | modal | "Pasta importante" |
| 72 | src/app/main.cpp:1583 | doDelete | message | "Exclusão incompleta" |
| 73 | src/app/main.cpp:1596 | doRename | message | "Nome inválido" |
| 74 | src/app/main.cpp:1599 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 75 | src/app/main.cpp:1600 | doRename | message | "Erro" |
| 76 | src/app/main.cpp:1602 | doRename | message | "Já existe" |
| 77 | src/app/main.cpp:1604 | doRename | message | "Erro" |
| 78 | src/app/main.cpp:1618 | doMkdir | message | "Nome inválido" |
| 79 | src/app/main.cpp:1620 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 80 | src/app/main.cpp:1622 | doMkdir | message | "Erro" |
| 81 | src/app/main.cpp:1624 | doMkdir | message | "Erro" |
| 82 | src/app/main.cpp:1638 | launchNro | message | "Não disponível" |
| 83 | src/app/main.cpp:1646 | launchNro | message | "Não foi possível abrir" |
| 84 | src/app/main.cpp:1659 | openCur | message | "Limite da navegação" |
| 85 | src/app/main.cpp:1675 | openCur | modal | "Arquivo ZIP" |
| 86 | src/app/main.cpp:1679 | openCur | message | "ZIP" |
| 87 | src/app/main.cpp:1683 | openCur | modal | "Abrir programa" |
| 88 | src/app/main.cpp:1686 | openCur | message | e.name |
| 89 | src/app/main.cpp:1688 | openCur | message | e.name |
| 90 | src/app/main.cpp:1743 | logoutAll | message | "Google Drive" |
| 91 | src/app/main.cpp:1753 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 92 | src/app/main.cpp:1776 | cloudMenu | modal | "Google Drive e conta" |
| 93 | src/app/main.cpp:1782 | cloudMenu | message | "Conta preservada" |
| 94 | src/app/main.cpp:1791 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 95 | src/app/main.cpp:1793 | cloudMenu | message | "Google Drive" |
| 96 | src/app/main.cpp:1797 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 97 | src/app/main.cpp:1799 | cloudMenu | message | "Google Drive" |
| 98 | src/app/main.cpp:1801 | cloudMenu | message | "Google Drive" |
| 99 | src/app/main.cpp:1804 | cloudMenu | modal | "Desconectar conta" |
| 100 | src/app/main.cpp:1806 | cloudMenu | modal | "Trocar de conta" |
| 101 | src/app/main.cpp:1810 | cloudMenu | modal | "Esquecer esta conta" |
| 102 | src/app/main.cpp:1812 | cloudMenu | message | "Google Drive" |
| 103 | src/app/main.cpp:1820 | goToPath | message | "Pasta não encontrada" |
| 104 | src/app/main.cpp:1835 | clearFavorites | modal | "Limpar favoritos" |
| 105 | src/app/main.cpp:1840 | clearFavorites | message | "Favoritos preservados" |
| 106 | src/app/main.cpp:1846 | clearFavorites | message | "Favoritos preservados" |
| 107 | src/app/main.cpp:1852 | clearFavorites | message | "Favoritos" |
| 108 | src/app/main.cpp:1858 | favoritesList | message | "Favoritos" |
| 109 | src/app/main.cpp:1862 | favoritesList | modal | "Favoritos" |
| 110 | src/app/main.cpp:1866 | favoritesList | modal | baseName(g_favs\[r\]) |
| 111 | src/app/main.cpp:1879 | historyList | message | "Pastas recentes" |
| 112 | src/app/main.cpp:1884 | historyList | modal | "Pastas recentes" |
| 113 | src/app/main.cpp:1891 | historyList | modal | "Limpar o histórico" |
| 114 | src/app/main.cpp:1909 | favMenu | modal | "Favoritos e histórico" |
| 115 | src/app/main.cpp:1916 | favMenu | message | "Favoritos" |
| 116 | src/app/main.cpp:1920 | favMenu | message | "Favoritos" |
| 117 | src/app/main.cpp:1925 | favMenu | message | "Favoritos" |
| 118 | src/app/main.cpp:1943 | sortMenu | modal | "Ordenar e buscar" |
| 119 | src/app/main.cpp:1971 | sortMenu | message | "Diagnóstico de tamanhos" |
| 120 | src/app/main.cpp:1993 | selectionMenu | modal | "Seleção múltipla" |
| 121 | src/app/main.cpp:2036 | enqueueTransfer | message | "Fila local" |
| 122 | src/app/main.cpp:2040 | enqueueTransfer | message | "Fila" |
| 123 | src/app/main.cpp:2042 | enqueueTransfer | message | "Fila" |
| 124 | src/app/main.cpp:2045 | enqueueTransfer | message | "Fila cheia" |
| 125 | src/app/main.cpp:2053 | enqueueTransfer | message | "Adicionado à fila" |
| 126 | src/app/main.cpp:2057 | runTransferQueue | message | "Fila vazia" |
| 127 | src/app/main.cpp:2086 | runTransferQueue | message | "Fila interrompida" |
| 128 | src/app/main.cpp:2088 | runTransferQueue | message | "Fila concluída" |
| 129 | src/app/main.cpp:2098 | transferQueueMenu | modal | "Fila de transferências" |
| 130 | src/app/main.cpp:2112 | transferQueueMenu | message | "Fila vazia" |
| 131 | src/app/main.cpp:2121 | transferQueueMenu | modal | "Tarefas pendentes" |
| 132 | src/app/main.cpp:2124 | transferQueueMenu | modal | "Limpar fila" |
| 133 | src/app/main.cpp:2127 | transferQueueMenu | message | "Fila limpa" |
| 134 | src/app/main.cpp:2134 | networkDiagnostic | message | "Diagnóstico de rede" |
| 135 | src/app/main.cpp:2136 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 136 | src/app/main.cpp:2145 | wifiMenu | modal | "Servidor FTP" |
| 137 | src/app/main.cpp:2156 | wifiMenu | modal | "Autorizar FTP" |
| 138 | src/app/main.cpp:2163 | wifiMenu | message | "FTP indisponível" |
| 139 | src/app/main.cpp:2166 | wifiMenu | modal | "Servidor FTP ativo" |
| 140 | src/app/main.cpp:2172 | wifiMenu | modal | "Parar servidor FTP" |
| 141 | src/app/main.cpp:2191 | downloadsMenu | message | "Downloads do Drive" |
| 142 | src/app/main.cpp:2199 | downloadsMenu | message | "Downloads do Drive" |
| 143 | src/app/main.cpp:2208 | downloadsMenu | modal | "Downloads do Drive" |
| 144 | src/app/main.cpp:2217 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 145 | src/app/main.cpp:2222 | downloadsMenu | modal | "Download do Google Drive" |
| 146 | src/app/main.cpp:2245 | downloadsMenu | message | "Downloads do Drive" |
| 147 | src/app/main.cpp:2249 | downloadsMenu | message | "Downloads do Drive" |
| 148 | src/app/main.cpp:2302 | logsMenu | modal | "Migração e logs" |
| 149 | src/app/main.cpp:2308 | logsMenu | message | "Dados da sessão" |
| 150 | src/app/main.cpp:2310 | logsMenu | message | "Detalhes técnicos" |
| 151 | src/app/main.cpp:2316 | logsMenu | message | "Verificação adiada" |
| 152 | src/app/main.cpp:2340 | logsMenu | message | "Verificação da migração" |
| 153 | src/app/main.cpp:2344 | executablePath | message | "Caminho do NRO em execução" |
| 154 | src/app/main.cpp:2348 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 155 | src/app/main.cpp:2363 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 156 | src/app/main.cpp:2369 | buildMenu | message | "Copias do aplicativo" |
| 157 | src/app/main.cpp:2381 | buildMenu | modal | "Copias do aplicativo" |
| 158 | src/app/main.cpp:2393 | buildMenu | message | "Metadados da copia" |
| 159 | src/app/main.cpp:2439 | performUpdateAction | message | "Consulta não executada" |
| 160 | src/app/main.cpp:2445 | performUpdateAction | modal | "Verificar atualizações" |
| 161 | src/app/main.cpp:2450 | performUpdateAction | message | "Informações técnicas" |
| 162 | src/app/main.cpp:2457 | performUpdateAction | message | "Notas da versão" |
| 163 | src/app/main.cpp:2459 | performUpdateAction | modal | "Baixar atualização" |
| 164 | src/app/main.cpp:2463 | performUpdateAction | message | "Atualizações" |
| 165 | src/app/main.cpp:2470 | performUpdateAction | message | "Instalação bloqueada" |
| 166 | src/app/main.cpp:2473 | performUpdateAction | message | "Atualizações" |
| 167 | src/app/main.cpp:2475 | performUpdateAction | message | "Canal diferente" |
| 168 | src/app/main.cpp:2476 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 169 | src/app/main.cpp:2483 | performUpdateAction | message | "Auxiliar inválido" |
| 170 | src/app/main.cpp:2497 | performUpdateAction | message | "Rollback" |
| 171 | src/app/main.cpp:2506 | performUpdateAction | message | "Atualizações" |
| 172 | src/app/main.cpp:2508 | performUpdateAction | modal | "Canal de atualização" |
| 173 | src/app/main.cpp:2514 | performUpdateAction | message | "Atualizações" |
| 174 | src/app/main.cpp:2524 | updatesMenu | modal | "Atualizações" |
| 175 | src/app/main.cpp:2541 | updatesMenu | message | "Informações técnicas" |
| 176 | src/app/main.cpp:2545 | updatesMenu | modal | "Download e instalação" |
| 177 | src/app/main.cpp:2571 | extractSelectedZips | message | "ZIP" |
| 178 | src/app/main.cpp:2577 | extractSelectedZips | message | "ZIP" |
| 179 | src/app/main.cpp:2582 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 180 | src/app/main.cpp:2587 | extractSelectedZips | message | "ZIP" |
| 181 | src/app/main.cpp:2611 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 182 | src/app/main.cpp:2622 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 183 | src/app/main.cpp:2628 | filesAndFoldersMenu | message | "Pasta atual" |
| 184 | src/app/main.cpp:2645 | transfersMenu | modal | "Transferências" |
| 185 | src/app/main.cpp:2661 | transfersMenu | message | "Atividades e direções" |
| 186 | src/app/main.cpp:2706 | ~Reset | modal | "Menu rápido" |
| 187 | src/app/main.cpp:2718 | ~Reset | message | "Operação em andamento" |
| 188 | src/app/main.cpp:2733 | organizationMenu | modal | "Organização" |
| 189 | src/app/main.cpp:2765 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 190 | src/app/main.cpp:2773 | systemMenu | modal | "Sistema" |
| 191 | src/app/main.cpp:2789 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 192 | src/app/main.cpp:2850 | actionsMenu | modal | "Ações — seleção" |
| 193 | src/app/main.cpp:2853 | actionsMenu | modal | "Índice do microSD" |
| 194 | src/app/main.cpp:2873 | actionsMenu | message | "Seleção alterada" |
| 195 | src/app/main.cpp:2887 | actionsMenu | modal | "Compactar em ZIP" |
| 196 | src/app/main.cpp:3002 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 197 | src/app/main.cpp:3004 | initializeLocalUi | message | "Detalhes técnicos" |
| 198 | src/app/main.cpp:3087 | main | message | "Auxiliar nao iniciado" |
| 199 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 200 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 201 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 202 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 203 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 204 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 205 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 206 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 207 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 208 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 209 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 210 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 211 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 212 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 213 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 214 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 215 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 216 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 217 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 218 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 219 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 220 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 221 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 222 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 223 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 224 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 225 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 226 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 227 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 228 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 229 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 230 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 231 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 232 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 233 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 234 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 235 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 236 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 237 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 238 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 239 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 240 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(int(ratio * 100)) + "%" |
| 241 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 242 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 243 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 244 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 245 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 246 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 247 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 248 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
