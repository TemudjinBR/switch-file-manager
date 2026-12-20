# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:485 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:486 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:492 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:494 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:503 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui. Use Liberar novos arquivos no menu de conexão." |
| 6 | src/app/main.cpp:509 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:511 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui." |
| 8 | src/app/main.cpp:513 | drawPane | drawText | "Use Liberar novos arquivos no menu de conexão." |
| 9 | src/app/main.cpp:532 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:539 | drawPane | drawText | db |
| 11 | src/app/main.cpp:542 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:544 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:561 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 14 | src/app/main.cpp:562 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 15 | src/app/main.cpp:568 | drawMain | drawText | ftpStatus |
| 16 | src/app/main.cpp:588 | drawMain | drawText | selectionSummary |
| 17 | src/app/main.cpp:591 | drawMain | drawText | t |
| 18 | src/app/main.cpp:602 | drawMain | drawText | g_hint |
| 19 | src/app/main.cpp:605 | drawMain | drawText | notice |
| 20 | src/app/main.cpp:780 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:792 | message | modal | title |
| 22 | src/app/main.cpp:818 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:997 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1011 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1064 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1083 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1088 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1157 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1178 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1182 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1190 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1213 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1218 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1223 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1225 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1254 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1255 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 38 | src/app/main.cpp:1257 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1258 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 40 | src/app/main.cpp:1260 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1261 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 42 | src/app/main.cpp:1264 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 43 | src/app/main.cpp:1268 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1273 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1284 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1288 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1294 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1323 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1324 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 50 | src/app/main.cpp:1326 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1327 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 52 | src/app/main.cpp:1328 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 53 | src/app/main.cpp:1329 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 54 | src/app/main.cpp:1333 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 55 | src/app/main.cpp:1335 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1346 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1348 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1360 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1399 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1533 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1536 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1543 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1559 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1570 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1572 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1578 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1597 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 68 | src/app/main.cpp:1602 | showZipInfo | message | "ZIP" |
| 69 | src/app/main.cpp:1603 | showZipInfo | message | baseName(zipPath) |
| 70 | src/app/main.cpp:1645 | openLocalRar | message | "RAR" |
| 71 | src/app/main.cpp:1653 | openLocalRar | modal | "Arquivo RAR" |
| 72 | src/app/main.cpp:1660 | openLocalRar | message | "RAR" |
| 73 | src/app/main.cpp:1682 | openLocalRar | drawProgressOverlay |  |
| 74 | src/app/main.cpp:1693 | openLocalRar | message | "Extração concluída" |
| 75 | src/app/main.cpp:1695 | openLocalRar | message | "Cancelado" |
| 76 | src/app/main.cpp:1697 | openLocalRar | message | "Senha não aceita" |
| 77 | src/app/main.cpp:1699 | openLocalRar | message | "RAR não compatível" |
| 78 | src/app/main.cpp:1701 | openLocalRar | message | "Destino já existe" |
| 79 | src/app/main.cpp:1703 | openLocalRar | message | "Erro ao gravar" |
| 80 | src/app/main.cpp:1705 | openLocalRar | message | "Erro ao extrair" |
| 81 | src/app/main.cpp:1775 | doProperties | message | title |
| 82 | src/app/main.cpp:1777 | doProperties | message | title |
| 83 | src/app/main.cpp:1789 | doProperties | message | "Cálculo não concluído" |
| 84 | src/app/main.cpp:1793 | doProperties | message | title |
| 85 | src/app/main.cpp:1798 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1805 | doSpaceAnalyzer | message | "Índice não concluído" |
| 87 | src/app/main.cpp:1811 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1815 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1819 | doSpaceAnalyzer | message | "Erro" |
| 90 | src/app/main.cpp:1822 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 91 | src/app/main.cpp:1830 | std::sort | modal | "Maiores itens" |
| 92 | src/app/main.cpp:1847 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1851 | doCopyMove | message | "Movimentação protegida" |
| 94 | src/app/main.cpp:1855 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:1872 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 96 | src/app/main.cpp:1879 | doCopyMove | message | "Google Drive" |
| 97 | src/app/main.cpp:1894 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:1959 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:1963 | doCopyMove | message | "Atenção" |
| 100 | src/app/main.cpp:1965 | doCopyMove | message | "Concluído" |
| 101 | src/app/main.cpp:1990 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:1991 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 103 | src/app/main.cpp:1996 | doDelete | message | "Atenção" |
| 104 | src/app/main.cpp:1999 | doDelete | modal | "Apagar" |
| 105 | src/app/main.cpp:2002 | doDelete | modal | "Pasta importante" |
| 106 | src/app/main.cpp:2013 | doDelete | message | "Exclusão incompleta" |
| 107 | src/app/main.cpp:2026 | doRename | message | "Nome inválido" |
| 108 | src/app/main.cpp:2029 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 109 | src/app/main.cpp:2030 | doRename | message | "Erro" |
| 110 | src/app/main.cpp:2032 | doRename | message | "Já existe" |
| 111 | src/app/main.cpp:2034 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2048 | doMkdir | message | "Nome inválido" |
| 113 | src/app/main.cpp:2050 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 114 | src/app/main.cpp:2052 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2054 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2068 | launchNro | message | "Não disponível" |
| 117 | src/app/main.cpp:2076 | launchNro | message | "Não foi possível abrir" |
| 118 | src/app/main.cpp:2090 | installNroFromSd | message | "Nome inválido" |
| 119 | src/app/main.cpp:2094 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 120 | src/app/main.cpp:2120 | installNroFromSd | drawProgressOverlay |  |
| 121 | src/app/main.cpp:2130 | installNroFromSd | message | "Homebrew instalado" |
| 122 | src/app/main.cpp:2135 | installNroFromSd | message | "Instalação cancelada" |
| 123 | src/app/main.cpp:2137 | installNroFromSd | message | "Nome em uso" |
| 124 | src/app/main.cpp:2139 | installNroFromSd | message | "NRO inválido" |
| 125 | src/app/main.cpp:2142 | installNroFromSd | message | "Falha de leitura" |
| 126 | src/app/main.cpp:2144 | installNroFromSd | message | "Não foi possível instalar" |
| 127 | src/app/main.cpp:2155 | openCur | message | "Limite da navegação" |
| 128 | src/app/main.cpp:2171 | openCur | modal | "Arquivo ZIP" |
| 129 | src/app/main.cpp:2175 | openCur | message | "ZIP" |
| 130 | src/app/main.cpp:2184 | openCur | modal | "Homebrew (.nro)" |
| 131 | src/app/main.cpp:2190 | openCur | message | e.name |
| 132 | src/app/main.cpp:2192 | openCur | message | e.name |
| 133 | src/app/main.cpp:2238 | openFreshDrivePanel | message | "Google Drive" |
| 134 | src/app/main.cpp:2251 | logoutAll | message | "Google Drive" |
| 135 | src/app/main.cpp:2261 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 136 | src/app/main.cpp:2313 | cloudMenu | modal | "Google Drive e conta" |
| 137 | src/app/main.cpp:2320 | cloudMenu | message | "Conta preservada" |
| 138 | src/app/main.cpp:2327 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 139 | src/app/main.cpp:2329 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2334 | cloudMenu | modal | "Conectar" |
| 141 | src/app/main.cpp:2353 | cloudMenu | modal | "Remover da lista de liberados" |
| 142 | src/app/main.cpp:2359 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2367 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2370 | cloudMenu | modal | "Desconectar conta" |
| 145 | src/app/main.cpp:2373 | cloudMenu | modal | "Trocar de conta" |
| 146 | src/app/main.cpp:2378 | cloudMenu | modal | "Esquecer esta conta" |
| 147 | src/app/main.cpp:2380 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2389 | goToPath | message | "Pasta não encontrada" |
| 149 | src/app/main.cpp:2404 | clearFavorites | modal | "Limpar favoritos" |
| 150 | src/app/main.cpp:2409 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2415 | clearFavorites | message | "Favoritos preservados" |
| 152 | src/app/main.cpp:2421 | clearFavorites | message | "Favoritos" |
| 153 | src/app/main.cpp:2427 | favoritesList | message | "Favoritos" |
| 154 | src/app/main.cpp:2431 | favoritesList | modal | "Favoritos" |
| 155 | src/app/main.cpp:2435 | favoritesList | modal | baseName(g_favs\[r\]) |
| 156 | src/app/main.cpp:2448 | historyList | message | "Pastas recentes" |
| 157 | src/app/main.cpp:2453 | historyList | modal | "Pastas recentes" |
| 158 | src/app/main.cpp:2460 | historyList | modal | "Limpar o histórico" |
| 159 | src/app/main.cpp:2479 | favMenu | modal | "Favoritos e histórico" |
| 160 | src/app/main.cpp:2486 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2490 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2495 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2513 | sortMenu | modal | "Ordenar e buscar" |
| 164 | src/app/main.cpp:2539 | sortMenu | message | "Diagnóstico de tamanhos" |
| 165 | src/app/main.cpp:2561 | selectionMenu | modal | "Opções de seleção" |
| 166 | src/app/main.cpp:2604 | enqueueTransfer | message | "Fila local" |
| 167 | src/app/main.cpp:2608 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2610 | enqueueTransfer | message | "Fila" |
| 169 | src/app/main.cpp:2613 | enqueueTransfer | message | "Fila cheia" |
| 170 | src/app/main.cpp:2621 | enqueueTransfer | message | "Adicionado à fila" |
| 171 | src/app/main.cpp:2625 | runTransferQueue | message | "Fila vazia" |
| 172 | src/app/main.cpp:2654 | runTransferQueue | message | "Fila interrompida" |
| 173 | src/app/main.cpp:2656 | runTransferQueue | message | "Fila concluída" |
| 174 | src/app/main.cpp:2666 | transferQueueMenu | modal | "Fila de transferências" |
| 175 | src/app/main.cpp:2680 | transferQueueMenu | message | "Fila vazia" |
| 176 | src/app/main.cpp:2689 | transferQueueMenu | modal | "Tarefas pendentes" |
| 177 | src/app/main.cpp:2692 | transferQueueMenu | modal | "Limpar fila" |
| 178 | src/app/main.cpp:2695 | transferQueueMenu | message | "Fila limpa" |
| 179 | src/app/main.cpp:2702 | networkDiagnostic | message | "Diagnóstico de rede" |
| 180 | src/app/main.cpp:2704 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 181 | src/app/main.cpp:2715 | wifiMenu | modal | "Servidor FTP" |
| 182 | src/app/main.cpp:2726 | wifiMenu | modal | "Autorizar FTP" |
| 183 | src/app/main.cpp:2733 | wifiMenu | message | "FTP indisponível" |
| 184 | src/app/main.cpp:2738 | wifiMenu | modal | "Servidor FTP ativo" |
| 185 | src/app/main.cpp:2744 | wifiMenu | modal | "Parar servidor FTP" |
| 186 | src/app/main.cpp:2764 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2772 | downloadsMenu | message | "Downloads do Drive" |
| 188 | src/app/main.cpp:2781 | downloadsMenu | modal | "Downloads do Drive" |
| 189 | src/app/main.cpp:2790 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 190 | src/app/main.cpp:2795 | downloadsMenu | modal | "Download do Google Drive" |
| 191 | src/app/main.cpp:2820 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2824 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2877 | logsMenu | modal | "Migração e logs" |
| 194 | src/app/main.cpp:2883 | logsMenu | message | "Detalhes técnicos" |
| 195 | src/app/main.cpp:2889 | logsMenu | message | "Verificação adiada" |
| 196 | src/app/main.cpp:2913 | logsMenu | message | "Verificação da migração" |
| 197 | src/app/main.cpp:2917 | executablePath | message | "Caminho do NRO em execução" |
| 198 | src/app/main.cpp:2921 | buildMenu | modal | "Versão e diagnósticos" |
| 199 | src/app/main.cpp:2931 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 200 | src/app/main.cpp:2937 | buildMenu | message | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:2949 | buildMenu | modal | "Cópias do aplicativo" |
| 202 | src/app/main.cpp:2961 | buildMenu | message | "Metadados da cópia" |
| 203 | src/app/main.cpp:3007 | performUpdateAction | message | "Consulta não executada" |
| 204 | src/app/main.cpp:3013 | performUpdateAction | modal | "Verificar atualizações" |
| 205 | src/app/main.cpp:3023 | performUpdateAction | message | "Notas da versão" |
| 206 | src/app/main.cpp:3025 | performUpdateAction | modal | "Baixar atualização" |
| 207 | src/app/main.cpp:3029 | performUpdateAction | message | "Atualizações" |
| 208 | src/app/main.cpp:3036 | performUpdateAction | message | "Instalação bloqueada" |
| 209 | src/app/main.cpp:3039 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3041 | performUpdateAction | message | "Canal diferente" |
| 211 | src/app/main.cpp:3042 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 212 | src/app/main.cpp:3049 | performUpdateAction | message | "Auxiliar inválido" |
| 213 | src/app/main.cpp:3063 | performUpdateAction | message | "Rollback" |
| 214 | src/app/main.cpp:3072 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:3074 | performUpdateAction | modal | "Canal de atualização" |
| 216 | src/app/main.cpp:3080 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3090 | updatesMenu | modal | "Atualizações" |
| 218 | src/app/main.cpp:3108 | updatesMenu | message | "Informações técnicas" |
| 219 | src/app/main.cpp:3112 | updatesMenu | modal | "Download e instalação" |
| 220 | src/app/main.cpp:3138 | extractSelectedZips | message | "ZIP" |
| 221 | src/app/main.cpp:3144 | extractSelectedZips | message | "ZIP" |
| 222 | src/app/main.cpp:3149 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 223 | src/app/main.cpp:3154 | extractSelectedZips | message | "ZIP" |
| 224 | src/app/main.cpp:3178 | filesAndFoldersMenu | modal | "Painel atual" |
| 225 | src/app/main.cpp:3189 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 226 | src/app/main.cpp:3193 | filesAndFoldersMenu | message | "Pasta atual" |
| 227 | src/app/main.cpp:3208 | transfersMenu | modal | "Transferências" |
| 228 | src/app/main.cpp:3258 | ~Reset | modal | "Conexões" |
| 229 | src/app/main.cpp:3269 | ~Reset | message | "Operação em andamento" |
| 230 | src/app/main.cpp:3282 | organizationMenu | modal | "Organização" |
| 231 | src/app/main.cpp:3314 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 232 | src/app/main.cpp:3323 | systemMenu | modal | "Sistema" |
| 233 | src/app/main.cpp:3347 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 234 | src/app/main.cpp:3423 | actionsMenu | modal | "Ações" |
| 235 | src/app/main.cpp:3426 | actionsMenu | modal | "Índice do microSD" |
| 236 | src/app/main.cpp:3442 | actionsMenu | message | "Seleção alterada" |
| 237 | src/app/main.cpp:3458 | actionsMenu | modal | "Compactar em ZIP" |
| 238 | src/app/main.cpp:3575 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 239 | src/app/main.cpp:3577 | initializeLocalUi | message | "Detalhes técnicos" |
| 240 | src/app/main.cpp:3661 | main | message | "Auxiliar nao iniciado" |
| 241 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 242 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 243 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 244 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 245 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 246 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 247 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 248 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 249 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 250 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 251 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 252 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 253 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 254 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 255 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 256 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 257 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 258 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 259 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 260 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 261 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 262 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 263 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 264 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 265 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 266 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 267 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 268 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 269 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 270 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 271 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 272 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 273 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 274 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 275 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 276 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 277 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 278 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 279 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 280 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 281 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 282 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 283 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 284 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 285 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 286 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 287 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 288 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 289 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 290 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
