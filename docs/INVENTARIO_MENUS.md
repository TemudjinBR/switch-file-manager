# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:505 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:506 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:512 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:514 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:523 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:530 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:532 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:552 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:559 | drawPane | drawText | db |
| 10 | src/app/main.cpp:562 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:564 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:581 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:582 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:588 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:608 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:611 | drawMain | drawText | t |
| 17 | src/app/main.cpp:622 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:625 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:811 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:823 | message | modal | title |
| 21 | src/app/main.cpp:849 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1028 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1049 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1109 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1128 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1133 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1202 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1223 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1227 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1235 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1258 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1263 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1268 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1270 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1299 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1300 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1302 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1304 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1307 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1308 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1311 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1315 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1320 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1331 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1335 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1341 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1370 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1371 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1374 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1375 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1377 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1379 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1383 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1385 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1396 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1398 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1410 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1449 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1583 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1586 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1593 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1609 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1620 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1622 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1628 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1647 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1652 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1653 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1695 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1708 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1715 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1737 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1748 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1750 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1752 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1754 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1756 | openLocalRar | message | "Falta uma parte" |
| 78 | src/app/main.cpp:1758 | openLocalRar | message | "Destino já existe" |
| 79 | src/app/main.cpp:1760 | openLocalRar | message | "Erro ao gravar" |
| 80 | src/app/main.cpp:1762 | openLocalRar | message | "Erro ao extrair" |
| 81 | src/app/main.cpp:1832 | doProperties | message | title |
| 82 | src/app/main.cpp:1834 | doProperties | message | title |
| 83 | src/app/main.cpp:1846 | doProperties | message | "Cálculo não concluído" |
| 84 | src/app/main.cpp:1850 | doProperties | message | title |
| 85 | src/app/main.cpp:1855 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1862 | doSpaceAnalyzer | message | "Índice não concluído" |
| 87 | src/app/main.cpp:1868 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1872 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1876 | doSpaceAnalyzer | message | "Erro" |
| 90 | src/app/main.cpp:1879 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 91 | src/app/main.cpp:1887 | std::sort | modal | "Maiores itens" |
| 92 | src/app/main.cpp:1904 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1908 | doCopyMove | message | "Movimentação protegida" |
| 94 | src/app/main.cpp:1912 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:1929 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 96 | src/app/main.cpp:1936 | doCopyMove | message | "Google Drive" |
| 97 | src/app/main.cpp:1951 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:2016 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:2020 | doCopyMove | message | "Atenção" |
| 100 | src/app/main.cpp:2022 | doCopyMove | message | "Concluído" |
| 101 | src/app/main.cpp:2047 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:2048 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 103 | src/app/main.cpp:2053 | doDelete | message | "Atenção" |
| 104 | src/app/main.cpp:2056 | doDelete | modal | "Apagar" |
| 105 | src/app/main.cpp:2059 | doDelete | modal | "Pasta importante" |
| 106 | src/app/main.cpp:2070 | doDelete | message | "Exclusão incompleta" |
| 107 | src/app/main.cpp:2083 | doRename | message | "Nome inválido" |
| 108 | src/app/main.cpp:2086 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 109 | src/app/main.cpp:2087 | doRename | message | "Erro" |
| 110 | src/app/main.cpp:2089 | doRename | message | "Já existe" |
| 111 | src/app/main.cpp:2091 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2105 | doMkdir | message | "Nome inválido" |
| 113 | src/app/main.cpp:2107 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 114 | src/app/main.cpp:2109 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2111 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2125 | launchNro | message | "Não disponível" |
| 117 | src/app/main.cpp:2133 | launchNro | message | "Não foi possível abrir" |
| 118 | src/app/main.cpp:2147 | installNroFromSd | message | "Nome inválido" |
| 119 | src/app/main.cpp:2151 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 120 | src/app/main.cpp:2177 | installNroFromSd | drawProgressOverlay |  |
| 121 | src/app/main.cpp:2187 | installNroFromSd | message | "Homebrew instalado" |
| 122 | src/app/main.cpp:2192 | installNroFromSd | message | "Instalação cancelada" |
| 123 | src/app/main.cpp:2194 | installNroFromSd | message | "Nome em uso" |
| 124 | src/app/main.cpp:2196 | installNroFromSd | message | "NRO inválido" |
| 125 | src/app/main.cpp:2199 | installNroFromSd | message | "Falha de leitura" |
| 126 | src/app/main.cpp:2201 | installNroFromSd | message | "Não foi possível instalar" |
| 127 | src/app/main.cpp:2212 | openCur | message | "Limite da navegação" |
| 128 | src/app/main.cpp:2228 | openCur | modal | "Arquivo ZIP" |
| 129 | src/app/main.cpp:2232 | openCur | message | "ZIP" |
| 130 | src/app/main.cpp:2243 | openCur | modal | "Homebrew (.nro)" |
| 131 | src/app/main.cpp:2251 | openCur | message | e.name |
| 132 | src/app/main.cpp:2253 | openCur | message | e.name |
| 133 | src/app/main.cpp:2299 | openFreshDrivePanel | message | "Google Drive" |
| 134 | src/app/main.cpp:2312 | logoutAll | message | "Google Drive" |
| 135 | src/app/main.cpp:2322 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 136 | src/app/main.cpp:2374 | cloudMenu | modal | "Google Drive e conta" |
| 137 | src/app/main.cpp:2381 | cloudMenu | message | "Conta preservada" |
| 138 | src/app/main.cpp:2388 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 139 | src/app/main.cpp:2390 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2395 | cloudMenu | modal | "Conectar" |
| 141 | src/app/main.cpp:2414 | cloudMenu | modal | "Remover da lista de liberados" |
| 142 | src/app/main.cpp:2420 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2428 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2431 | cloudMenu | modal | "Desconectar conta" |
| 145 | src/app/main.cpp:2434 | cloudMenu | modal | "Trocar de conta" |
| 146 | src/app/main.cpp:2439 | cloudMenu | modal | "Esquecer esta conta" |
| 147 | src/app/main.cpp:2441 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2450 | goToPath | message | "Pasta não encontrada" |
| 149 | src/app/main.cpp:2465 | clearFavorites | modal | "Limpar favoritos" |
| 150 | src/app/main.cpp:2470 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2476 | clearFavorites | message | "Favoritos preservados" |
| 152 | src/app/main.cpp:2482 | clearFavorites | message | "Favoritos" |
| 153 | src/app/main.cpp:2488 | favoritesList | message | "Favoritos" |
| 154 | src/app/main.cpp:2492 | favoritesList | modal | "Favoritos" |
| 155 | src/app/main.cpp:2496 | favoritesList | modal | baseName(g_favs\[r\]) |
| 156 | src/app/main.cpp:2509 | historyList | message | "Pastas recentes" |
| 157 | src/app/main.cpp:2514 | historyList | modal | "Pastas recentes" |
| 158 | src/app/main.cpp:2521 | historyList | modal | "Limpar o histórico" |
| 159 | src/app/main.cpp:2540 | favMenu | modal | "Favoritos e histórico" |
| 160 | src/app/main.cpp:2547 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2551 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2556 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2574 | sortMenu | modal | "Ordenar e buscar" |
| 164 | src/app/main.cpp:2600 | sortMenu | message | "Diagnóstico de tamanhos" |
| 165 | src/app/main.cpp:2622 | selectionMenu | modal | "Opções de seleção" |
| 166 | src/app/main.cpp:2665 | enqueueTransfer | message | "Fila local" |
| 167 | src/app/main.cpp:2669 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2671 | enqueueTransfer | message | "Fila" |
| 169 | src/app/main.cpp:2674 | enqueueTransfer | message | "Fila cheia" |
| 170 | src/app/main.cpp:2682 | enqueueTransfer | message | "Adicionado à fila" |
| 171 | src/app/main.cpp:2686 | runTransferQueue | message | "Fila vazia" |
| 172 | src/app/main.cpp:2715 | runTransferQueue | message | "Fila interrompida" |
| 173 | src/app/main.cpp:2717 | runTransferQueue | message | "Fila concluída" |
| 174 | src/app/main.cpp:2727 | transferQueueMenu | modal | "Fila de transferências" |
| 175 | src/app/main.cpp:2741 | transferQueueMenu | message | "Fila vazia" |
| 176 | src/app/main.cpp:2750 | transferQueueMenu | modal | "Tarefas pendentes" |
| 177 | src/app/main.cpp:2753 | transferQueueMenu | modal | "Limpar fila" |
| 178 | src/app/main.cpp:2756 | transferQueueMenu | message | "Fila limpa" |
| 179 | src/app/main.cpp:2763 | networkDiagnostic | message | "Diagnóstico de rede" |
| 180 | src/app/main.cpp:2765 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 181 | src/app/main.cpp:2776 | wifiMenu | modal | "Servidor FTP" |
| 182 | src/app/main.cpp:2787 | wifiMenu | modal | "Autorizar FTP" |
| 183 | src/app/main.cpp:2794 | wifiMenu | message | "FTP indisponível" |
| 184 | src/app/main.cpp:2799 | wifiMenu | modal | "Servidor FTP ativo" |
| 185 | src/app/main.cpp:2805 | wifiMenu | modal | "Parar servidor FTP" |
| 186 | src/app/main.cpp:2825 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2833 | downloadsMenu | message | "Downloads do Drive" |
| 188 | src/app/main.cpp:2842 | downloadsMenu | modal | "Downloads do Drive" |
| 189 | src/app/main.cpp:2851 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 190 | src/app/main.cpp:2856 | downloadsMenu | modal | "Download do Google Drive" |
| 191 | src/app/main.cpp:2881 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2885 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2938 | logsMenu | modal | "Migração e logs" |
| 194 | src/app/main.cpp:2944 | logsMenu | message | "Detalhes técnicos" |
| 195 | src/app/main.cpp:2950 | logsMenu | message | "Verificação adiada" |
| 196 | src/app/main.cpp:2974 | logsMenu | message | "Verificação da migração" |
| 197 | src/app/main.cpp:2978 | executablePath | message | "Caminho do NRO em execução" |
| 198 | src/app/main.cpp:2982 | buildMenu | modal | "Versão e diagnósticos" |
| 199 | src/app/main.cpp:2992 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 200 | src/app/main.cpp:2998 | buildMenu | message | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:3010 | buildMenu | modal | "Cópias do aplicativo" |
| 202 | src/app/main.cpp:3022 | buildMenu | message | "Metadados da cópia" |
| 203 | src/app/main.cpp:3068 | performUpdateAction | message | "Consulta não executada" |
| 204 | src/app/main.cpp:3074 | performUpdateAction | modal | "Verificar atualizações" |
| 205 | src/app/main.cpp:3084 | performUpdateAction | message | "Notas da versão" |
| 206 | src/app/main.cpp:3086 | performUpdateAction | modal | "Baixar atualização" |
| 207 | src/app/main.cpp:3090 | performUpdateAction | message | "Atualizações" |
| 208 | src/app/main.cpp:3097 | performUpdateAction | message | "Instalação bloqueada" |
| 209 | src/app/main.cpp:3100 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3102 | performUpdateAction | message | "Canal diferente" |
| 211 | src/app/main.cpp:3103 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 212 | src/app/main.cpp:3110 | performUpdateAction | message | "Auxiliar inválido" |
| 213 | src/app/main.cpp:3124 | performUpdateAction | message | "Rollback" |
| 214 | src/app/main.cpp:3133 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:3135 | performUpdateAction | modal | "Canal de atualização" |
| 216 | src/app/main.cpp:3141 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3151 | updatesMenu | modal | "Atualizações" |
| 218 | src/app/main.cpp:3169 | updatesMenu | message | "Informações técnicas" |
| 219 | src/app/main.cpp:3173 | updatesMenu | modal | "Download e instalação" |
| 220 | src/app/main.cpp:3225 | installJobs | modal | "Instalar jogo" |
| 221 | src/app/main.cpp:3262 | installJobs | modal | "Assinatura não confere" |
| 222 | src/app/main.cpp:3327 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 223 | src/app/main.cpp:3363 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 224 | src/app/main.cpp:3366 | downloadLinkToCard | message | "Link não aceito" |
| 225 | src/app/main.cpp:3375 | downloadLinkToCard | message | "Arquivo já existe" |
| 226 | src/app/main.cpp:3385 | downloadLinkToCard | message | "Download diferente" |
| 227 | src/app/main.cpp:3389 | downloadLinkToCard | modal | "Continuar download" |
| 228 | src/app/main.cpp:3397 | downloadLinkToCard | message | "Espaço insuficiente" |
| 229 | src/app/main.cpp:3401 | downloadLinkToCard | message | "Erro" |
| 230 | src/app/main.cpp:3408 | downloadLinkToCard | message | "Erro" |
| 231 | src/app/main.cpp:3410 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3462 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3468 | downloadLinkToCard | message | "Download concluído" |
| 234 | src/app/main.cpp:3476 | downloadLinkToCard | message | "Download pausado" |
| 235 | src/app/main.cpp:3477 | downloadLinkToCard | message | "Download interrompido" |
| 236 | src/app/main.cpp:3486 | installFromLink | message | "Link inválido" |
| 237 | src/app/main.cpp:3490 | installFromLink | modal | "Instalar jogo por link" |
| 238 | src/app/main.cpp:3496 | installFromLink | message | "Só baixar" |
| 239 | src/app/main.cpp:3515 | installWait | showBusy | {title, status, ""} |
| 240 | src/app/main.cpp:3523 | pickGames | modal | title |
| 241 | src/app/main.cpp:3531 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 242 | src/app/main.cpp:3544 | installFromLocalNetwork | message | "Rede local" |
| 243 | src/app/main.cpp:3549 | installFromLocalNetwork | message | "Endereço inválido" |
| 244 | src/app/main.cpp:3550 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 245 | src/app/main.cpp:3551 | installFromLocalNetwork | message | "Rede local" |
| 246 | src/app/main.cpp:3576 | installFromUsbCable | message | "Cabo USB" |
| 247 | src/app/main.cpp:3621 | queueJobs | message | "Fila de instalação" |
| 248 | src/app/main.cpp:3628 | installOrQueue | modal | "Instalar jogo" |
| 249 | src/app/main.cpp:3669 | installQueueMenu | modal | "Fila de instalação" |
| 250 | src/app/main.cpp:3673 | installQueueMenu | modal | "Esvaziar a fila" |
| 251 | src/app/main.cpp:3687 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 252 | src/app/main.cpp:3701 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 253 | src/app/main.cpp:3704 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 254 | src/app/main.cpp:3705 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 255 | src/app/main.cpp:3757 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 256 | src/app/main.cpp:3760 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 257 | src/app/main.cpp:3778 | installFromUsbDrive | message | "HD ou pendrive" |
| 258 | src/app/main.cpp:3783 | installFromUsbDrive | modal | "HD ou pendrive" |
| 259 | src/app/main.cpp:3809 | installFromUsbDrive | modal | drives\[which\].label |
| 260 | src/app/main.cpp:3834 | installMenu | modal | "Instalar jogos" |
| 261 | src/app/main.cpp:3848 | installMenu | message | "Atualizações e DLCs" |
| 262 | src/app/main.cpp:3873 | queueSelectedGames | message | "Fila de instalação" |
| 263 | src/app/main.cpp:3882 | installSelectedGames | message | "Instalar jogo" |
| 264 | src/app/main.cpp:3899 | extractSelectedZips | message | "ZIP" |
| 265 | src/app/main.cpp:3905 | extractSelectedZips | message | "ZIP" |
| 266 | src/app/main.cpp:3910 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 267 | src/app/main.cpp:3915 | extractSelectedZips | message | "ZIP" |
| 268 | src/app/main.cpp:3941 | filesAndFoldersMenu | modal | "Painel atual" |
| 269 | src/app/main.cpp:3952 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 270 | src/app/main.cpp:3956 | filesAndFoldersMenu | message | "Pasta atual" |
| 271 | src/app/main.cpp:3971 | transfersMenu | modal | "Transferências" |
| 272 | src/app/main.cpp:4025 | ~Reset | modal | "Conexões" |
| 273 | src/app/main.cpp:4037 | ~Reset | message | "Operação em andamento" |
| 274 | src/app/main.cpp:4046 | ~Reset | message | "Operação em andamento" |
| 275 | src/app/main.cpp:4079 | freeSpaceMenu | modal | "Liberar espaço" |
| 276 | src/app/main.cpp:4085 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 277 | src/app/main.cpp:4092 | freeSpaceMenu | message | "Liberar espaço" |
| 278 | src/app/main.cpp:4102 | freeSpaceMenu | message | "Restos" |
| 279 | src/app/main.cpp:4111 | freeSpaceMenu | modal | "Apagar os restos?" |
| 280 | src/app/main.cpp:4118 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 281 | src/app/main.cpp:4129 | freeSpaceMenu | message | "Liberar espaço" |
| 282 | src/app/main.cpp:4138 | organizationMenu | modal | "Organização" |
| 283 | src/app/main.cpp:4176 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 284 | src/app/main.cpp:4191 | systemMenu | modal | "Sistema" |
| 285 | src/app/main.cpp:4212 | systemMenu | modal | "Tema" |
| 286 | src/app/main.cpp:4229 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 287 | src/app/main.cpp:4309 | actionsMenu | modal | "Ações" |
| 288 | src/app/main.cpp:4312 | actionsMenu | modal | "Índice do microSD" |
| 289 | src/app/main.cpp:4328 | actionsMenu | message | "Seleção alterada" |
| 290 | src/app/main.cpp:4344 | actionsMenu | modal | "Compactar em ZIP" |
| 291 | src/app/main.cpp:4463 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 292 | src/app/main.cpp:4465 | initializeLocalUi | message | "Detalhes técnicos" |
| 293 | src/app/main.cpp:4553 | main | message | "Auxiliar nao iniciado" |
| 294 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 295 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 296 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 297 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 298 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 299 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 300 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 301 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 302 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 303 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 304 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 305 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 306 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 307 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 308 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 309 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 310 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 311 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 312 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 313 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 314 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 315 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 316 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 317 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 318 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 319 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 320 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 321 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 322 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 323 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 324 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 325 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 326 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 327 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 328 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 329 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 330 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 331 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 332 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 333 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 334 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 335 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 336 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 337 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 338 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 339 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 340 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 341 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 342 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 343 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 344 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
