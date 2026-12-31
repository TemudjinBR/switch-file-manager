# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:610 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:615 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:621 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:623 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:631 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:632 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:641 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:642 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:668 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:675 | drawPane | drawText | db |
| 11 | src/app/main.cpp:678 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:680 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:703 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:710 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:718 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:723 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:724 | drawMain | drawText | t |
| 18 | src/app/main.cpp:744 | drawMain | drawText | text |
| 19 | src/app/main.cpp:770 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:964 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:976 | message | modal | title |
| 22 | src/app/main.cpp:1002 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1121 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1123 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1198 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1219 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1265 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1284 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1289 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1385 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1407 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1411 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1419 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1442 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1447 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1452 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1454 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1483 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1484 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1486 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1488 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1491 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1492 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1495 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1499 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1504 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1515 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1519 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1525 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1554 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1558 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1561 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1562 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1564 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1566 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1570 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1572 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1583 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1585 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1597 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1636 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1793 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1798 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1807 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1810 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1818 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1841 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1852 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1854 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1860 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1880 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1883 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1892 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1895 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1902 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1906 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1909 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1931 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1938 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1943 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1969 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:1976 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:1979 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:1988 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:1997 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:1998 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2031 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2044 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2045 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2052 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2074 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2085 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2087 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2089 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2091 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2093 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2095 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2097 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2099 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2169 | doProperties | message | title |
| 101 | src/app/main.cpp:2171 | doProperties | message | title |
| 102 | src/app/main.cpp:2183 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2187 | doProperties | message | title |
| 104 | src/app/main.cpp:2192 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2199 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2205 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2209 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2213 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2216 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2224 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2242 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2247 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2251 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2269 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2276 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2291 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2357 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2361 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2363 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2388 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2389 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2394 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2397 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2400 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2411 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2424 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2427 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2428 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2430 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2432 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2446 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2448 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2450 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2452 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2466 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2474 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2488 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2492 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2518 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2528 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2533 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2535 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2537 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2540 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2542 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2553 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2569 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2570 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2575 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2579 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2581 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2582 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2587 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2598 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2606 | openCur | message | e.name |
| 156 | src/app/main.cpp:2608 | openCur | message | e.name |
| 157 | src/app/main.cpp:2655 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2668 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2678 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2694 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2699 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2703 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2754 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2761 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2768 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2770 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2775 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2800 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2803 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2806 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2811 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2813 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2822 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2837 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2842 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2848 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2854 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2860 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2864 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2872 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2885 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2891 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2898 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2917 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2924 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2928 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2933 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2951 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2977 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:2999 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3040 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3047 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3051 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3053 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3056 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3064 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3068 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3097 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3099 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3115 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3129 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3138 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3141 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3144 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3151 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3153 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3164 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3175 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3182 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3187 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3193 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3213 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3221 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3230 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3239 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3244 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3269 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3273 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3326 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3332 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3338 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3362 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3366 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3370 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3380 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3386 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3398 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3410 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3456 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3462 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3472 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3474 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3478 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3485 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3488 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3490 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3491 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3497 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3511 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3520 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3522 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3527 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3537 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3555 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3559 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3633 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3683 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3748 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3784 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3787 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3796 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3806 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3810 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3818 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3824 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3834 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3838 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3890 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3896 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3904 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3905 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3914 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3918 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3924 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3943 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3951 | pickGames | modal | title |
| 267 | src/app/main.cpp:3959 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3972 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3977 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3978 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3979 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:4004 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4049 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4080 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4089 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4132 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4136 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4150 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4164 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4167 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4168 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4220 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4223 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4241 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4246 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4272 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4317 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4320 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4348 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4351 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4376 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4382 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4385 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4398 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4399 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4406 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4422 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4425 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4428 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4432 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4477 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4485 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4486 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4492 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4499 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4518 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4528 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4533 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4564 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4571 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4573 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4579 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4582 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4607 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4615 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4625 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4628 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4635 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4638 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4651 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4657 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4670 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4685 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4712 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4721 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4738 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4744 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4750 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4753 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4758 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4819 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4831 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4840 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4874 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4880 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4909 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4918 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4925 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4936 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4960 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:4999 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5026 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5077 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5083 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5098 | drawScreenHeader | drawText | title |
| 346 | src/app/main.cpp:5099 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 347 | src/app/main.cpp:5104 | drawScreenHeader | drawText | "microSD" |
| 348 | src/app/main.cpp:5105 | drawScreenHeader | drawText | t |
| 349 | src/app/main.cpp:5119 | drawCoffeeButton | drawText | kCoffee.label |
| 350 | src/app/main.cpp:5122 | drawCoffeeButton | drawText | "Y" |
| 351 | src/app/main.cpp:5200 | tileScreen | drawText | g_hint |
| 352 | src/app/main.cpp:5248 | phoneWait | modal | "Parar o envio?" |
| 353 | src/app/main.cpp:5271 | phoneWait | drawWrapped | fXS |
| 354 | src/app/main.cpp:5273 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 355 | src/app/main.cpp:5274 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 356 | src/app/main.cpp:5275 | phoneWait | drawText | "ou digite no navegador:" |
| 357 | src/app/main.cpp:5277 | phoneWait | drawText | status.address |
| 358 | src/app/main.cpp:5278 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 359 | src/app/main.cpp:5279 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 360 | src/app/main.cpp:5281 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 361 | src/app/main.cpp:5285 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 362 | src/app/main.cpp:5293 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 363 | src/app/main.cpp:5294 | phoneWait | drawText | "Último: " + status.received.back() |
| 364 | src/app/main.cpp:5296 | phoneWait | drawText | "Esperando o celular..." |
| 365 | src/app/main.cpp:5299 | phoneWait | drawText | "B  Concluir" |
| 366 | src/app/main.cpp:5322 | addFromPhone | message | "Adicionar do celular" |
| 367 | src/app/main.cpp:5335 | addFromPhone | message | "Arquivos recebidos" |
| 368 | src/app/main.cpp:5339 | addFromPhone | modal | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5348 | addLinkUrl | message | "Link inválido" |
| 370 | src/app/main.cpp:5352 | addLinkUrl | modal | "Esse link é de um jogo" |
| 371 | src/app/main.cpp:5373 | addFromLink | modal | "Por link da internet" |
| 372 | src/app/main.cpp:5413 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 373 | src/app/main.cpp:5416 | addFilesWizard | message | "Apagar do cartão" |
| 374 | src/app/main.cpp:5432 | themeSaved | message | "Tema aplicado" |
| 375 | src/app/main.cpp:5434 | themeSaved | message | "Tema aplicado" |
| 376 | src/app/main.cpp:5480 | themePicker | drawText | "Tema" |
| 377 | src/app/main.cpp:5481 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 378 | src/app/main.cpp:5498 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 379 | src/app/main.cpp:5499 | themePicker | drawText | "em uso" |
| 380 | src/app/main.cpp:5517 | languagePicker | modal | "Idioma" |
| 381 | src/app/main.cpp:5594 | welcomeTour | drawText | pages\[page\].title |
| 382 | src/app/main.cpp:5595 | welcomeTour | drawWrapped | fM |
| 383 | src/app/main.cpp:5599 | welcomeTour | drawText | "Pular" |
| 384 | src/app/main.cpp:5601 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 385 | src/app/main.cpp:5613 | settingsMenu | modal | "Configurações" |
| 386 | src/app/main.cpp:5669 | homeScreen | message | "Operação em andamento" |
| 387 | src/app/main.cpp:5673 | homeScreen | message | "Operação em andamento" |
| 388 | src/app/main.cpp:5697 | clipCopy | message | "Movimentação protegida" |
| 389 | src/app/main.cpp:5719 | clipPaste | message | "Colar" |
| 390 | src/app/main.cpp:5799 | actionsMenu | modal | "Ações" |
| 391 | src/app/main.cpp:5811 | actionsMenu | modal | "Índice do microSD" |
| 392 | src/app/main.cpp:5827 | actionsMenu | message | "Seleção alterada" |
| 393 | src/app/main.cpp:5843 | actionsMenu | modal | "Compactar em ZIP" |
| 394 | src/app/main.cpp:5968 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 395 | src/app/main.cpp:5970 | initializeLocalUi | message | "Detalhes técnicos" |
| 396 | src/app/main.cpp:6108 | main | message | "Atualização não iniciada" |
| 397 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 398 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 399 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 400 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 401 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 402 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 403 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 404 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 405 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 406 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 407 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 408 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 409 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 410 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 411 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 412 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 413 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 414 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 415 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 416 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 417 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 418 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 419 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 420 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 421 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 422 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 423 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 424 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 425 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 426 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 427 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 428 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 429 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 430 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 431 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 432 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 433 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 434 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 435 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 436 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 437 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 438 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 439 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 440 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 441 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 442 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 443 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 444 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 445 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 446 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 447 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 448 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 449 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 450 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 451 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 452 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 453 | src/ui/renderer.cpp:564 | drawWrapped | drawText | lines\[i\] |
| 454 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 455 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 456 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 457 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 458 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
