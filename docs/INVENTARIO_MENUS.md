# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:467 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:468 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:475 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:492 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:499 | drawPane | drawText | db |
| 6 | src/app/main.cpp:502 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:504 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:521 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:522 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:528 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:548 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:551 | drawMain | drawText | t |
| 13 | src/app/main.cpp:562 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:565 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:740 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:752 | message | modal | title |
| 17 | src/app/main.cpp:874 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:888 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:941 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:960 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:965 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:1033 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:1054 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:1058 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:1066 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1088 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:1092 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:1097 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:1104 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1123 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1135 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1136 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1138 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1139 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1140 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1141 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1143 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1145 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1292 | doExtractZip | message | "ZIP" |
| 40 | src/app/main.cpp:1295 | doExtractZip | message | "Espaço insuficiente" |
| 41 | src/app/main.cpp:1300 | doExtractZip | modal | "ZIP com senha" |
| 42 | src/app/main.cpp:1316 | doExtractZip | drawProgressOverlay |  |
| 43 | src/app/main.cpp:1327 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 44 | src/app/main.cpp:1329 | doExtractZip | message | "Concluído" |
| 45 | src/app/main.cpp:1335 | doCompressZip | message | "ZIP" |
| 46 | src/app/main.cpp:1354 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 47 | src/app/main.cpp:1359 | showZipInfo | message | "ZIP" |
| 48 | src/app/main.cpp:1360 | showZipInfo | message | baseName(zipPath) |
| 49 | src/app/main.cpp:1402 | openLocalRar | message | "RAR" |
| 50 | src/app/main.cpp:1410 | openLocalRar | modal | "Arquivo RAR" |
| 51 | src/app/main.cpp:1415 | openLocalRar | message | "RAR" |
| 52 | src/app/main.cpp:1437 | openLocalRar | drawProgressOverlay |  |
| 53 | src/app/main.cpp:1448 | openLocalRar | message | "Extração concluída" |
| 54 | src/app/main.cpp:1450 | openLocalRar | message | "Cancelado" |
| 55 | src/app/main.cpp:1452 | openLocalRar | message | "Senha não aceita" |
| 56 | src/app/main.cpp:1454 | openLocalRar | message | "RAR não compatível" |
| 57 | src/app/main.cpp:1456 | openLocalRar | message | "Destino já existe" |
| 58 | src/app/main.cpp:1458 | openLocalRar | message | "Erro ao gravar" |
| 59 | src/app/main.cpp:1460 | openLocalRar | message | "Erro ao extrair" |
| 60 | src/app/main.cpp:1530 | doProperties | message | title |
| 61 | src/app/main.cpp:1532 | doProperties | message | title |
| 62 | src/app/main.cpp:1544 | doProperties | message | "Cálculo não concluído" |
| 63 | src/app/main.cpp:1548 | doProperties | message | title |
| 64 | src/app/main.cpp:1553 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 65 | src/app/main.cpp:1560 | doSpaceAnalyzer | message | "Índice não concluído" |
| 66 | src/app/main.cpp:1566 | doSpaceAnalyzer | message | "Análise não concluída" |
| 67 | src/app/main.cpp:1570 | doSpaceAnalyzer | message | "Análise não concluída" |
| 68 | src/app/main.cpp:1574 | doSpaceAnalyzer | message | "Erro" |
| 69 | src/app/main.cpp:1577 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 70 | src/app/main.cpp:1585 | std::sort | modal | "Maiores itens" |
| 71 | src/app/main.cpp:1593 | propsMenu | modal | "Propriedades e espaço" |
| 72 | src/app/main.cpp:1608 | doCopyMove | message | "Aviso" |
| 73 | src/app/main.cpp:1612 | doCopyMove | message | "Movimentação protegida" |
| 74 | src/app/main.cpp:1616 | doCopyMove | message | "Aviso" |
| 75 | src/app/main.cpp:1632 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 76 | src/app/main.cpp:1639 | doCopyMove | message | "Google Drive" |
| 77 | src/app/main.cpp:1710 | doCopyMove | message | "Cancelado" |
| 78 | src/app/main.cpp:1714 | doCopyMove | message | "Atenção" |
| 79 | src/app/main.cpp:1716 | doCopyMove | message | "Concluído" |
| 80 | src/app/main.cpp:1741 | doDelete | modal | "Apagar" |
| 81 | src/app/main.cpp:1742 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 82 | src/app/main.cpp:1747 | doDelete | message | "Atenção" |
| 83 | src/app/main.cpp:1750 | doDelete | modal | "Apagar" |
| 84 | src/app/main.cpp:1753 | doDelete | modal | "Pasta importante" |
| 85 | src/app/main.cpp:1764 | doDelete | message | "Exclusão incompleta" |
| 86 | src/app/main.cpp:1777 | doRename | message | "Nome inválido" |
| 87 | src/app/main.cpp:1780 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 88 | src/app/main.cpp:1781 | doRename | message | "Erro" |
| 89 | src/app/main.cpp:1783 | doRename | message | "Já existe" |
| 90 | src/app/main.cpp:1785 | doRename | message | "Erro" |
| 91 | src/app/main.cpp:1799 | doMkdir | message | "Nome inválido" |
| 92 | src/app/main.cpp:1801 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 93 | src/app/main.cpp:1803 | doMkdir | message | "Erro" |
| 94 | src/app/main.cpp:1805 | doMkdir | message | "Erro" |
| 95 | src/app/main.cpp:1819 | launchNro | message | "Não disponível" |
| 96 | src/app/main.cpp:1827 | launchNro | message | "Não foi possível abrir" |
| 97 | src/app/main.cpp:1841 | installNroFromSd | message | "Nome inválido" |
| 98 | src/app/main.cpp:1845 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 99 | src/app/main.cpp:1871 | installNroFromSd | drawProgressOverlay |  |
| 100 | src/app/main.cpp:1881 | installNroFromSd | message | "Homebrew instalado" |
| 101 | src/app/main.cpp:1886 | installNroFromSd | message | "Instalação cancelada" |
| 102 | src/app/main.cpp:1888 | installNroFromSd | message | "Nome em uso" |
| 103 | src/app/main.cpp:1890 | installNroFromSd | message | "NRO inválido" |
| 104 | src/app/main.cpp:1893 | installNroFromSd | message | "Falha de leitura" |
| 105 | src/app/main.cpp:1895 | installNroFromSd | message | "Não foi possível instalar" |
| 106 | src/app/main.cpp:1906 | openCur | message | "Limite da navegação" |
| 107 | src/app/main.cpp:1922 | openCur | modal | "Arquivo ZIP" |
| 108 | src/app/main.cpp:1926 | openCur | message | "ZIP" |
| 109 | src/app/main.cpp:1935 | openCur | modal | "Homebrew (.nro)" |
| 110 | src/app/main.cpp:1941 | openCur | message | e.name |
| 111 | src/app/main.cpp:1943 | openCur | message | e.name |
| 112 | src/app/main.cpp:1998 | logoutAll | message | "Google Drive" |
| 113 | src/app/main.cpp:2008 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 114 | src/app/main.cpp:2031 | cloudMenu | modal | "Google Drive e conta" |
| 115 | src/app/main.cpp:2037 | cloudMenu | message | "Conta preservada" |
| 116 | src/app/main.cpp:2046 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 117 | src/app/main.cpp:2048 | cloudMenu | message | "Google Drive" |
| 118 | src/app/main.cpp:2052 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 119 | src/app/main.cpp:2054 | cloudMenu | message | "Google Drive" |
| 120 | src/app/main.cpp:2056 | cloudMenu | message | "Google Drive" |
| 121 | src/app/main.cpp:2059 | cloudMenu | modal | "Desconectar conta" |
| 122 | src/app/main.cpp:2061 | cloudMenu | modal | "Trocar de conta" |
| 123 | src/app/main.cpp:2065 | cloudMenu | modal | "Esquecer esta conta" |
| 124 | src/app/main.cpp:2067 | cloudMenu | message | "Google Drive" |
| 125 | src/app/main.cpp:2075 | goToPath | message | "Pasta não encontrada" |
| 126 | src/app/main.cpp:2090 | clearFavorites | modal | "Limpar favoritos" |
| 127 | src/app/main.cpp:2095 | clearFavorites | message | "Favoritos preservados" |
| 128 | src/app/main.cpp:2101 | clearFavorites | message | "Favoritos preservados" |
| 129 | src/app/main.cpp:2107 | clearFavorites | message | "Favoritos" |
| 130 | src/app/main.cpp:2113 | favoritesList | message | "Favoritos" |
| 131 | src/app/main.cpp:2117 | favoritesList | modal | "Favoritos" |
| 132 | src/app/main.cpp:2121 | favoritesList | modal | baseName(g_favs\[r\]) |
| 133 | src/app/main.cpp:2134 | historyList | message | "Pastas recentes" |
| 134 | src/app/main.cpp:2139 | historyList | modal | "Pastas recentes" |
| 135 | src/app/main.cpp:2146 | historyList | modal | "Limpar o histórico" |
| 136 | src/app/main.cpp:2164 | favMenu | modal | "Favoritos e histórico" |
| 137 | src/app/main.cpp:2171 | favMenu | message | "Favoritos" |
| 138 | src/app/main.cpp:2175 | favMenu | message | "Favoritos" |
| 139 | src/app/main.cpp:2180 | favMenu | message | "Favoritos" |
| 140 | src/app/main.cpp:2198 | sortMenu | modal | "Ordenar e buscar" |
| 141 | src/app/main.cpp:2226 | sortMenu | message | "Diagnóstico de tamanhos" |
| 142 | src/app/main.cpp:2248 | selectionMenu | modal | "Seleção múltipla" |
| 143 | src/app/main.cpp:2291 | enqueueTransfer | message | "Fila local" |
| 144 | src/app/main.cpp:2295 | enqueueTransfer | message | "Fila" |
| 145 | src/app/main.cpp:2297 | enqueueTransfer | message | "Fila" |
| 146 | src/app/main.cpp:2300 | enqueueTransfer | message | "Fila cheia" |
| 147 | src/app/main.cpp:2308 | enqueueTransfer | message | "Adicionado à fila" |
| 148 | src/app/main.cpp:2312 | runTransferQueue | message | "Fila vazia" |
| 149 | src/app/main.cpp:2341 | runTransferQueue | message | "Fila interrompida" |
| 150 | src/app/main.cpp:2343 | runTransferQueue | message | "Fila concluída" |
| 151 | src/app/main.cpp:2353 | transferQueueMenu | modal | "Fila de transferências" |
| 152 | src/app/main.cpp:2367 | transferQueueMenu | message | "Fila vazia" |
| 153 | src/app/main.cpp:2376 | transferQueueMenu | modal | "Tarefas pendentes" |
| 154 | src/app/main.cpp:2379 | transferQueueMenu | modal | "Limpar fila" |
| 155 | src/app/main.cpp:2382 | transferQueueMenu | message | "Fila limpa" |
| 156 | src/app/main.cpp:2389 | networkDiagnostic | message | "Diagnóstico de rede" |
| 157 | src/app/main.cpp:2391 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 158 | src/app/main.cpp:2400 | wifiMenu | modal | "Servidor FTP" |
| 159 | src/app/main.cpp:2411 | wifiMenu | modal | "Autorizar FTP" |
| 160 | src/app/main.cpp:2418 | wifiMenu | message | "FTP indisponível" |
| 161 | src/app/main.cpp:2421 | wifiMenu | modal | "Servidor FTP ativo" |
| 162 | src/app/main.cpp:2427 | wifiMenu | modal | "Parar servidor FTP" |
| 163 | src/app/main.cpp:2446 | downloadsMenu | message | "Downloads do Drive" |
| 164 | src/app/main.cpp:2454 | downloadsMenu | message | "Downloads do Drive" |
| 165 | src/app/main.cpp:2463 | downloadsMenu | modal | "Downloads do Drive" |
| 166 | src/app/main.cpp:2472 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 167 | src/app/main.cpp:2477 | downloadsMenu | modal | "Download do Google Drive" |
| 168 | src/app/main.cpp:2500 | downloadsMenu | message | "Downloads do Drive" |
| 169 | src/app/main.cpp:2504 | downloadsMenu | message | "Downloads do Drive" |
| 170 | src/app/main.cpp:2557 | logsMenu | modal | "Migração e logs" |
| 171 | src/app/main.cpp:2563 | logsMenu | message | "Dados da sessão" |
| 172 | src/app/main.cpp:2565 | logsMenu | message | "Detalhes técnicos" |
| 173 | src/app/main.cpp:2571 | logsMenu | message | "Verificação adiada" |
| 174 | src/app/main.cpp:2595 | logsMenu | message | "Verificação da migração" |
| 175 | src/app/main.cpp:2599 | executablePath | message | "Caminho do NRO em execução" |
| 176 | src/app/main.cpp:2603 | buildMenu | modal | "Versao e diagnostico do NRO" |
| 177 | src/app/main.cpp:2618 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 178 | src/app/main.cpp:2624 | buildMenu | message | "Copias do aplicativo" |
| 179 | src/app/main.cpp:2636 | buildMenu | modal | "Copias do aplicativo" |
| 180 | src/app/main.cpp:2648 | buildMenu | message | "Metadados da copia" |
| 181 | src/app/main.cpp:2694 | performUpdateAction | message | "Consulta não executada" |
| 182 | src/app/main.cpp:2700 | performUpdateAction | modal | "Verificar atualizações" |
| 183 | src/app/main.cpp:2705 | performUpdateAction | message | "Informações técnicas" |
| 184 | src/app/main.cpp:2712 | performUpdateAction | message | "Notas da versão" |
| 185 | src/app/main.cpp:2714 | performUpdateAction | modal | "Baixar atualização" |
| 186 | src/app/main.cpp:2718 | performUpdateAction | message | "Atualizações" |
| 187 | src/app/main.cpp:2725 | performUpdateAction | message | "Instalação bloqueada" |
| 188 | src/app/main.cpp:2728 | performUpdateAction | message | "Atualizações" |
| 189 | src/app/main.cpp:2730 | performUpdateAction | message | "Canal diferente" |
| 190 | src/app/main.cpp:2731 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 191 | src/app/main.cpp:2738 | performUpdateAction | message | "Auxiliar inválido" |
| 192 | src/app/main.cpp:2752 | performUpdateAction | message | "Rollback" |
| 193 | src/app/main.cpp:2761 | performUpdateAction | message | "Atualizações" |
| 194 | src/app/main.cpp:2763 | performUpdateAction | modal | "Canal de atualização" |
| 195 | src/app/main.cpp:2769 | performUpdateAction | message | "Atualizações" |
| 196 | src/app/main.cpp:2779 | updatesMenu | modal | "Atualizações" |
| 197 | src/app/main.cpp:2796 | updatesMenu | message | "Informações técnicas" |
| 198 | src/app/main.cpp:2800 | updatesMenu | modal | "Download e instalação" |
| 199 | src/app/main.cpp:2826 | extractSelectedZips | message | "ZIP" |
| 200 | src/app/main.cpp:2832 | extractSelectedZips | message | "ZIP" |
| 201 | src/app/main.cpp:2837 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 202 | src/app/main.cpp:2842 | extractSelectedZips | message | "ZIP" |
| 203 | src/app/main.cpp:2866 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 204 | src/app/main.cpp:2877 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 205 | src/app/main.cpp:2883 | filesAndFoldersMenu | message | "Pasta atual" |
| 206 | src/app/main.cpp:2900 | transfersMenu | modal | "Transferências" |
| 207 | src/app/main.cpp:2916 | transfersMenu | message | "Atividades e direções" |
| 208 | src/app/main.cpp:2961 | ~Reset | modal | "Menu rápido" |
| 209 | src/app/main.cpp:2973 | ~Reset | message | "Operação em andamento" |
| 210 | src/app/main.cpp:2988 | organizationMenu | modal | "Organização" |
| 211 | src/app/main.cpp:3020 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 212 | src/app/main.cpp:3028 | systemMenu | modal | "Sistema" |
| 213 | src/app/main.cpp:3044 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 214 | src/app/main.cpp:3105 | actionsMenu | modal | "Ações — seleção" |
| 215 | src/app/main.cpp:3108 | actionsMenu | modal | "Índice do microSD" |
| 216 | src/app/main.cpp:3128 | actionsMenu | message | "Seleção alterada" |
| 217 | src/app/main.cpp:3142 | actionsMenu | modal | "Compactar em ZIP" |
| 218 | src/app/main.cpp:3257 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 219 | src/app/main.cpp:3259 | initializeLocalUi | message | "Detalhes técnicos" |
| 220 | src/app/main.cpp:3342 | main | message | "Auxiliar nao iniciado" |
| 221 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 222 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 223 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 224 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 225 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 226 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 227 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 228 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 229 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 230 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 231 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 232 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 233 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 234 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 235 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 236 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 237 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 238 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 239 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 240 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 241 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 242 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 243 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 244 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 245 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 246 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 247 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 248 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 249 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 250 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 251 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 252 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 253 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 254 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 255 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 256 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 257 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 258 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 259 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 260 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 261 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 262 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 263 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 264 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 265 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 266 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 267 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 268 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 269 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 270 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
