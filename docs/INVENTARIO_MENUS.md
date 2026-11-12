# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:455 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:456 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:463 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:480 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:487 | drawPane | drawText | db |
| 6 | src/app/main.cpp:490 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:492 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:509 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:510 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:516 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:526 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:529 | drawMain | drawText | t |
| 13 | src/app/main.cpp:540 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:543 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:709 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:721 | message | modal | title |
| 17 | src/app/main.cpp:811 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:825 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:878 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:897 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:902 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:970 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:991 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:995 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:1003 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1025 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:1029 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:1034 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:1041 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1060 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1072 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1073 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1075 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1076 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1077 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1078 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1080 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1082 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1229 | doExtractZip | message | "ZIP" |
| 40 | src/app/main.cpp:1231 | doExtractZip | modal | "ZIP com senha" |
| 41 | src/app/main.cpp:1252 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 42 | src/app/main.cpp:1254 | doExtractZip | message | "Concluído" |
| 43 | src/app/main.cpp:1260 | doCompressZip | message | "ZIP" |
| 44 | src/app/main.cpp:1279 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 45 | src/app/main.cpp:1284 | showZipInfo | message | "ZIP" |
| 46 | src/app/main.cpp:1285 | showZipInfo | message | baseName(zipPath) |
| 47 | src/app/main.cpp:1350 | doProperties | message | title |
| 48 | src/app/main.cpp:1352 | doProperties | message | title |
| 49 | src/app/main.cpp:1364 | doProperties | message | "Cálculo não concluído" |
| 50 | src/app/main.cpp:1368 | doProperties | message | title |
| 51 | src/app/main.cpp:1373 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 52 | src/app/main.cpp:1380 | doSpaceAnalyzer | message | "Índice não concluído" |
| 53 | src/app/main.cpp:1386 | doSpaceAnalyzer | message | "Análise não concluída" |
| 54 | src/app/main.cpp:1390 | doSpaceAnalyzer | message | "Análise não concluída" |
| 55 | src/app/main.cpp:1394 | doSpaceAnalyzer | message | "Erro" |
| 56 | src/app/main.cpp:1397 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 57 | src/app/main.cpp:1405 | std::sort | modal | "Maiores itens" |
| 58 | src/app/main.cpp:1413 | propsMenu | modal | "Propriedades e espaço" |
| 59 | src/app/main.cpp:1428 | doCopyMove | message | "Aviso" |
| 60 | src/app/main.cpp:1432 | doCopyMove | message | "Movimentação protegida" |
| 61 | src/app/main.cpp:1436 | doCopyMove | message | "Aviso" |
| 62 | src/app/main.cpp:1452 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 63 | src/app/main.cpp:1459 | doCopyMove | message | "Google Drive" |
| 64 | src/app/main.cpp:1530 | doCopyMove | message | "Cancelado" |
| 65 | src/app/main.cpp:1534 | doCopyMove | message | "Atenção" |
| 66 | src/app/main.cpp:1536 | doCopyMove | message | "Concluído" |
| 67 | src/app/main.cpp:1547 | doDelete | modal | "Apagar" |
| 68 | src/app/main.cpp:1548 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 69 | src/app/main.cpp:1553 | doDelete | message | "Atenção" |
| 70 | src/app/main.cpp:1556 | doDelete | modal | "Apagar" |
| 71 | src/app/main.cpp:1559 | doDelete | modal | "Pasta importante" |
| 72 | src/app/main.cpp:1570 | doDelete | message | "Exclusão incompleta" |
| 73 | src/app/main.cpp:1583 | doRename | message | "Nome inválido" |
| 74 | src/app/main.cpp:1586 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 75 | src/app/main.cpp:1587 | doRename | message | "Erro" |
| 76 | src/app/main.cpp:1589 | doRename | message | "Já existe" |
| 77 | src/app/main.cpp:1591 | doRename | message | "Erro" |
| 78 | src/app/main.cpp:1605 | doMkdir | message | "Nome inválido" |
| 79 | src/app/main.cpp:1607 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 80 | src/app/main.cpp:1609 | doMkdir | message | "Erro" |
| 81 | src/app/main.cpp:1611 | doMkdir | message | "Erro" |
| 82 | src/app/main.cpp:1625 | launchNro | message | "Não disponível" |
| 83 | src/app/main.cpp:1633 | launchNro | message | "Não foi possível abrir" |
| 84 | src/app/main.cpp:1647 | openCur | message | "Limite da navegação" |
| 85 | src/app/main.cpp:1663 | openCur | modal | "Arquivo ZIP" |
| 86 | src/app/main.cpp:1667 | openCur | message | "ZIP" |
| 87 | src/app/main.cpp:1671 | openCur | modal | "Abrir programa" |
| 88 | src/app/main.cpp:1674 | openCur | message | e.name |
| 89 | src/app/main.cpp:1676 | openCur | message | e.name |
| 90 | src/app/main.cpp:1732 | logoutAll | message | "Google Drive" |
| 91 | src/app/main.cpp:1742 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 92 | src/app/main.cpp:1765 | cloudMenu | modal | "Google Drive e conta" |
| 93 | src/app/main.cpp:1771 | cloudMenu | message | "Conta preservada" |
| 94 | src/app/main.cpp:1780 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 95 | src/app/main.cpp:1782 | cloudMenu | message | "Google Drive" |
| 96 | src/app/main.cpp:1786 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 97 | src/app/main.cpp:1788 | cloudMenu | message | "Google Drive" |
| 98 | src/app/main.cpp:1790 | cloudMenu | message | "Google Drive" |
| 99 | src/app/main.cpp:1793 | cloudMenu | modal | "Desconectar conta" |
| 100 | src/app/main.cpp:1795 | cloudMenu | modal | "Trocar de conta" |
| 101 | src/app/main.cpp:1799 | cloudMenu | modal | "Esquecer esta conta" |
| 102 | src/app/main.cpp:1801 | cloudMenu | message | "Google Drive" |
| 103 | src/app/main.cpp:1809 | goToPath | message | "Pasta não encontrada" |
| 104 | src/app/main.cpp:1824 | clearFavorites | modal | "Limpar favoritos" |
| 105 | src/app/main.cpp:1829 | clearFavorites | message | "Favoritos preservados" |
| 106 | src/app/main.cpp:1835 | clearFavorites | message | "Favoritos preservados" |
| 107 | src/app/main.cpp:1841 | clearFavorites | message | "Favoritos" |
| 108 | src/app/main.cpp:1847 | favoritesList | message | "Favoritos" |
| 109 | src/app/main.cpp:1851 | favoritesList | modal | "Favoritos" |
| 110 | src/app/main.cpp:1855 | favoritesList | modal | baseName(g_favs\[r\]) |
| 111 | src/app/main.cpp:1868 | historyList | message | "Pastas recentes" |
| 112 | src/app/main.cpp:1873 | historyList | modal | "Pastas recentes" |
| 113 | src/app/main.cpp:1880 | historyList | modal | "Limpar o histórico" |
| 114 | src/app/main.cpp:1898 | favMenu | modal | "Favoritos e histórico" |
| 115 | src/app/main.cpp:1905 | favMenu | message | "Favoritos" |
| 116 | src/app/main.cpp:1909 | favMenu | message | "Favoritos" |
| 117 | src/app/main.cpp:1914 | favMenu | message | "Favoritos" |
| 118 | src/app/main.cpp:1932 | sortMenu | modal | "Ordenar e buscar" |
| 119 | src/app/main.cpp:1960 | sortMenu | message | "Diagnóstico de tamanhos" |
| 120 | src/app/main.cpp:1982 | selectionMenu | modal | "Seleção múltipla" |
| 121 | src/app/main.cpp:2025 | enqueueTransfer | message | "Fila local" |
| 122 | src/app/main.cpp:2029 | enqueueTransfer | message | "Fila" |
| 123 | src/app/main.cpp:2031 | enqueueTransfer | message | "Fila" |
| 124 | src/app/main.cpp:2034 | enqueueTransfer | message | "Fila cheia" |
| 125 | src/app/main.cpp:2042 | enqueueTransfer | message | "Adicionado à fila" |
| 126 | src/app/main.cpp:2046 | runTransferQueue | message | "Fila vazia" |
| 127 | src/app/main.cpp:2075 | runTransferQueue | message | "Fila interrompida" |
| 128 | src/app/main.cpp:2077 | runTransferQueue | message | "Fila concluída" |
| 129 | src/app/main.cpp:2087 | transferQueueMenu | modal | "Fila de transferências" |
| 130 | src/app/main.cpp:2101 | transferQueueMenu | message | "Fila vazia" |
| 131 | src/app/main.cpp:2110 | transferQueueMenu | modal | "Tarefas pendentes" |
| 132 | src/app/main.cpp:2113 | transferQueueMenu | modal | "Limpar fila" |
| 133 | src/app/main.cpp:2116 | transferQueueMenu | message | "Fila limpa" |
| 134 | src/app/main.cpp:2123 | networkDiagnostic | message | "Diagnóstico de rede" |
| 135 | src/app/main.cpp:2125 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 136 | src/app/main.cpp:2134 | wifiMenu | modal | "Servidor FTP" |
| 137 | src/app/main.cpp:2145 | wifiMenu | modal | "Autorizar FTP" |
| 138 | src/app/main.cpp:2152 | wifiMenu | message | "FTP indisponível" |
| 139 | src/app/main.cpp:2155 | wifiMenu | modal | "Servidor FTP ativo" |
| 140 | src/app/main.cpp:2161 | wifiMenu | modal | "Parar servidor FTP" |
| 141 | src/app/main.cpp:2180 | downloadsMenu | message | "Downloads do Drive" |
| 142 | src/app/main.cpp:2188 | downloadsMenu | message | "Downloads do Drive" |
| 143 | src/app/main.cpp:2197 | downloadsMenu | modal | "Downloads do Drive" |
| 144 | src/app/main.cpp:2206 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 145 | src/app/main.cpp:2211 | downloadsMenu | modal | "Download do Google Drive" |
| 146 | src/app/main.cpp:2234 | downloadsMenu | message | "Downloads do Drive" |
| 147 | src/app/main.cpp:2238 | downloadsMenu | message | "Downloads do Drive" |
| 148 | src/app/main.cpp:2290 | logsMenu | modal | "Migração e logs" |
| 149 | src/app/main.cpp:2296 | logsMenu | message | "Dados da sessão" |
| 150 | src/app/main.cpp:2298 | logsMenu | message | "Detalhes técnicos" |
| 151 | src/app/main.cpp:2304 | logsMenu | message | "Verificação adiada" |
| 152 | src/app/main.cpp:2315 | logsMenu | message | "Verificação da migração" |
| 153 | src/app/main.cpp:2319 | executablePath | message | "Caminho do NRO em execução" |
| 154 | src/app/main.cpp:2323 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 155 | src/app/main.cpp:2338 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 156 | src/app/main.cpp:2344 | buildMenu | message | "Copias do aplicativo" |
| 157 | src/app/main.cpp:2356 | buildMenu | modal | "Copias do aplicativo" |
| 158 | src/app/main.cpp:2368 | buildMenu | message | "Metadados da copia" |
| 159 | src/app/main.cpp:2414 | performUpdateAction | message | "Consulta não executada" |
| 160 | src/app/main.cpp:2420 | performUpdateAction | modal | "Verificar atualizações" |
| 161 | src/app/main.cpp:2425 | performUpdateAction | message | "Informações técnicas" |
| 162 | src/app/main.cpp:2432 | performUpdateAction | message | "Notas da versão" |
| 163 | src/app/main.cpp:2434 | performUpdateAction | modal | "Baixar atualização" |
| 164 | src/app/main.cpp:2438 | performUpdateAction | message | "Atualizações" |
| 165 | src/app/main.cpp:2445 | performUpdateAction | message | "Instalação bloqueada" |
| 166 | src/app/main.cpp:2448 | performUpdateAction | message | "Atualizações" |
| 167 | src/app/main.cpp:2450 | performUpdateAction | message | "Canal diferente" |
| 168 | src/app/main.cpp:2451 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 169 | src/app/main.cpp:2458 | performUpdateAction | message | "Auxiliar inválido" |
| 170 | src/app/main.cpp:2472 | performUpdateAction | message | "Rollback" |
| 171 | src/app/main.cpp:2481 | performUpdateAction | message | "Atualizações" |
| 172 | src/app/main.cpp:2483 | performUpdateAction | modal | "Canal de atualização" |
| 173 | src/app/main.cpp:2489 | performUpdateAction | message | "Atualizações" |
| 174 | src/app/main.cpp:2499 | updatesMenu | modal | "Atualizações" |
| 175 | src/app/main.cpp:2516 | updatesMenu | message | "Informações técnicas" |
| 176 | src/app/main.cpp:2520 | updatesMenu | modal | "Download e instalação" |
| 177 | src/app/main.cpp:2546 | extractSelectedZips | message | "ZIP" |
| 178 | src/app/main.cpp:2552 | extractSelectedZips | message | "ZIP" |
| 179 | src/app/main.cpp:2557 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 180 | src/app/main.cpp:2562 | extractSelectedZips | message | "ZIP" |
| 181 | src/app/main.cpp:2586 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 182 | src/app/main.cpp:2597 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 183 | src/app/main.cpp:2603 | filesAndFoldersMenu | message | "Pasta atual" |
| 184 | src/app/main.cpp:2620 | transfersMenu | modal | "Transferências" |
| 185 | src/app/main.cpp:2636 | transfersMenu | message | "Atividades e direções" |
| 186 | src/app/main.cpp:2681 | ~Reset | modal | "Menu rápido" |
| 187 | src/app/main.cpp:2693 | ~Reset | message | "Operação em andamento" |
| 188 | src/app/main.cpp:2708 | organizationMenu | modal | "Organização" |
| 189 | src/app/main.cpp:2740 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 190 | src/app/main.cpp:2748 | systemMenu | modal | "Sistema" |
| 191 | src/app/main.cpp:2764 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 192 | src/app/main.cpp:2823 | actionsMenu | modal | "Ações — seleção" |
| 193 | src/app/main.cpp:2845 | actionsMenu | message | "Seleção alterada" |
| 194 | src/app/main.cpp:2859 | actionsMenu | modal | "Compactar em ZIP" |
| 195 | src/app/main.cpp:2974 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 196 | src/app/main.cpp:2976 | initializeLocalUi | message | "Detalhes técnicos" |
| 197 | src/app/main.cpp:3044 | main | message | "Auxiliar nao iniciado" |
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
| 237 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 238 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 239 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(int(ratio * 100)) + "%" |
| 240 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 241 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 242 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 243 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 244 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
