# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:609 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:614 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:620 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:622 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:630 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:631 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:640 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:641 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:667 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:674 | drawPane | drawText | db |
| 11 | src/app/main.cpp:677 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:679 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:702 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:709 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:717 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:722 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:723 | drawMain | drawText | t |
| 18 | src/app/main.cpp:743 | drawMain | drawText | text |
| 19 | src/app/main.cpp:769 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:963 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:975 | message | modal | title |
| 22 | src/app/main.cpp:1001 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1120 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1122 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1197 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1218 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1264 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1283 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1288 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1384 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1406 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1410 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1418 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1441 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1446 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1451 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1453 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1482 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1483 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1485 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1487 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1490 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1491 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1494 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1498 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1503 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1514 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1518 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1524 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1553 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1557 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1560 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1561 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1563 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1565 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1569 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1571 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1582 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1584 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1596 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1635 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1792 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1797 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1806 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1809 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1817 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1840 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1851 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1853 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1859 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1879 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1882 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1891 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1894 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1901 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1905 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1908 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1930 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1937 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1942 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1968 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:1975 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:1978 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:1987 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:1996 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:1997 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2030 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2043 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2044 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2051 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2073 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2084 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2086 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2088 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2090 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2092 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2094 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2096 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2098 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2168 | doProperties | message | title |
| 101 | src/app/main.cpp:2170 | doProperties | message | title |
| 102 | src/app/main.cpp:2182 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2186 | doProperties | message | title |
| 104 | src/app/main.cpp:2191 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2198 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2204 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2208 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2212 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2215 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2223 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2241 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2246 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2250 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2268 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2275 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2290 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2356 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2360 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2362 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2387 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2388 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2393 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2396 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2399 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2410 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2423 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2426 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2427 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2429 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2431 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2445 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2447 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2449 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2451 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2465 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2473 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2487 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2491 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2517 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2527 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2532 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2534 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2536 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2539 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2541 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2552 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2568 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2569 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2574 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2578 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2580 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2581 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2586 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2597 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2605 | openCur | message | e.name |
| 156 | src/app/main.cpp:2607 | openCur | message | e.name |
| 157 | src/app/main.cpp:2654 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2667 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2677 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2693 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2698 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2702 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2751 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2758 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2765 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2767 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2772 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2794 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2797 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2800 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2805 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2807 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2816 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2831 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2836 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2842 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2848 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2854 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2858 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2866 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2879 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2885 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2892 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2911 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2918 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2922 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2927 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2945 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2971 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:2993 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3034 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3041 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3045 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3047 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3050 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3058 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3062 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3091 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3093 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3109 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3123 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3132 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3135 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3138 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3145 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3147 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3158 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3169 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3176 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3181 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3187 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3207 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3215 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3224 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3233 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3238 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3263 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3267 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3320 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3326 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3332 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3356 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3360 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3364 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3374 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3380 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3392 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3404 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3450 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3456 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3466 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3468 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3472 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3479 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3482 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3484 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3485 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3491 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3505 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3514 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3516 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3521 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3531 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3549 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3553 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3627 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3677 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3742 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3778 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3781 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3790 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3800 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3804 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3812 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3818 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3828 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3832 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3884 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3890 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3898 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3899 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3908 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3912 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3918 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3937 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3945 | pickGames | modal | title |
| 267 | src/app/main.cpp:3953 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3966 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3971 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3972 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3973 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:3998 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4043 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4074 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4083 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4126 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4130 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4144 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4158 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4161 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4162 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4214 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4217 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4235 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4240 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4266 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4311 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4314 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4342 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4345 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4370 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4376 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4379 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4392 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4393 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4400 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4416 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4419 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4422 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4426 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4471 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4479 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4480 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4486 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4493 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4512 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4522 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4527 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4558 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4565 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4567 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4573 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4576 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4601 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4609 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4619 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4622 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4629 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4632 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4645 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4651 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4664 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4679 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4706 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4715 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4732 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4738 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4744 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4747 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4752 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4813 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4825 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4834 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4868 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4874 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4903 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4912 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4919 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4930 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4954 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:4993 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5020 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5071 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5077 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5092 | drawScreenHeader | drawText | title |
| 346 | src/app/main.cpp:5093 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 347 | src/app/main.cpp:5098 | drawScreenHeader | drawText | "microSD" |
| 348 | src/app/main.cpp:5099 | drawScreenHeader | drawText | t |
| 349 | src/app/main.cpp:5113 | drawCoffeeButton | drawText | kCoffee.label |
| 350 | src/app/main.cpp:5116 | drawCoffeeButton | drawText | "Y" |
| 351 | src/app/main.cpp:5194 | tileScreen | drawText | g_hint |
| 352 | src/app/main.cpp:5242 | phoneWait | modal | "Parar o envio?" |
| 353 | src/app/main.cpp:5265 | phoneWait | drawWrapped | fXS |
| 354 | src/app/main.cpp:5267 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 355 | src/app/main.cpp:5268 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 356 | src/app/main.cpp:5269 | phoneWait | drawText | "ou digite no navegador:" |
| 357 | src/app/main.cpp:5271 | phoneWait | drawText | status.address |
| 358 | src/app/main.cpp:5272 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 359 | src/app/main.cpp:5273 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 360 | src/app/main.cpp:5275 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 361 | src/app/main.cpp:5279 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 362 | src/app/main.cpp:5287 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 363 | src/app/main.cpp:5288 | phoneWait | drawText | "Último: " + status.received.back() |
| 364 | src/app/main.cpp:5290 | phoneWait | drawText | "Esperando o celular..." |
| 365 | src/app/main.cpp:5293 | phoneWait | drawText | "B  Concluir" |
| 366 | src/app/main.cpp:5316 | addFromPhone | message | "Adicionar do celular" |
| 367 | src/app/main.cpp:5329 | addFromPhone | message | "Arquivos recebidos" |
| 368 | src/app/main.cpp:5333 | addFromPhone | modal | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5342 | addLinkUrl | message | "Link inválido" |
| 370 | src/app/main.cpp:5346 | addLinkUrl | modal | "Esse link é de um jogo" |
| 371 | src/app/main.cpp:5367 | addFromLink | modal | "Por link da internet" |
| 372 | src/app/main.cpp:5407 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 373 | src/app/main.cpp:5410 | addFilesWizard | message | "Apagar do cartão" |
| 374 | src/app/main.cpp:5426 | themeSaved | message | "Tema aplicado" |
| 375 | src/app/main.cpp:5428 | themeSaved | message | "Tema aplicado" |
| 376 | src/app/main.cpp:5474 | themePicker | drawText | "Tema" |
| 377 | src/app/main.cpp:5475 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 378 | src/app/main.cpp:5492 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 379 | src/app/main.cpp:5493 | themePicker | drawText | "em uso" |
| 380 | src/app/main.cpp:5511 | languagePicker | modal | "Idioma" |
| 381 | src/app/main.cpp:5588 | welcomeTour | drawText | pages\[page\].title |
| 382 | src/app/main.cpp:5589 | welcomeTour | drawWrapped | fM |
| 383 | src/app/main.cpp:5593 | welcomeTour | drawText | "Pular" |
| 384 | src/app/main.cpp:5595 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 385 | src/app/main.cpp:5607 | settingsMenu | modal | "Configurações" |
| 386 | src/app/main.cpp:5661 | homeScreen | message | "Operação em andamento" |
| 387 | src/app/main.cpp:5665 | homeScreen | message | "Operação em andamento" |
| 388 | src/app/main.cpp:5689 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 389 | src/app/main.cpp:5727 | clipCopy | message | "Movimentação protegida" |
| 390 | src/app/main.cpp:5749 | clipPaste | message | "Colar" |
| 391 | src/app/main.cpp:5822 | actionsMenu | modal | "Ações" |
| 392 | src/app/main.cpp:5831 | actionsMenu | modal | "Índice do microSD" |
| 393 | src/app/main.cpp:5847 | actionsMenu | message | "Seleção alterada" |
| 394 | src/app/main.cpp:5863 | actionsMenu | modal | "Compactar em ZIP" |
| 395 | src/app/main.cpp:5988 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 396 | src/app/main.cpp:5990 | initializeLocalUi | message | "Detalhes técnicos" |
| 397 | src/app/main.cpp:6128 | main | message | "Atualização não iniciada" |
| 398 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 399 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 400 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 401 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 402 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 403 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 404 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 405 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 406 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 407 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 408 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 409 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 410 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 411 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 412 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 413 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 414 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 415 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 416 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 417 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 418 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 419 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 420 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 421 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 422 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 423 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 424 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 425 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 426 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 427 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 428 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 429 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 430 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 431 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 432 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 433 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 434 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 435 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 436 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 437 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 438 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 439 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 440 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 441 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 442 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 443 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 444 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 445 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 446 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 447 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 448 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 449 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 450 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 451 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 452 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 453 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 454 | src/ui/renderer.cpp:564 | drawWrapped | drawText | lines\[i\] |
| 455 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 456 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 457 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 458 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 459 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
