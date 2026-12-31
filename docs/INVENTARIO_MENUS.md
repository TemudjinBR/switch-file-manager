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
| 20 | src/app/main.cpp:967 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:979 | message | modal | title |
| 22 | src/app/main.cpp:1005 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1124 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1126 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1194 | plusDuringOperation | message | "Sair do aplicativo" |
| 26 | src/app/main.cpp:1207 | tickProgress | message | "Detalhes da transferência" |
| 27 | src/app/main.cpp:1228 | tickProgress | drawProgressOverlay |  |
| 28 | src/app/main.cpp:1274 | driveNetworkPump | message | "Detalhes da operação" |
| 29 | src/app/main.cpp:1293 | awaitDrivePreparation | message | "Configuração protegida" |
| 30 | src/app/main.cpp:1298 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 31 | src/app/main.cpp:1394 | reloadBoth | modal | "Não dá para continuar" |
| 32 | src/app/main.cpp:1416 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 33 | src/app/main.cpp:1420 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1428 | driveLoad | message | "Google Drive" |
| 35 | src/app/main.cpp:1451 | ensureDriveLoginSimple | message | "Sem rede" |
| 36 | src/app/main.cpp:1456 | ensureDriveLoginSimple | message | "Conectar" |
| 37 | src/app/main.cpp:1461 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 38 | src/app/main.cpp:1463 | ensureDriveLoginSimple | message | "Conectar" |
| 39 | src/app/main.cpp:1492 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 40 | src/app/main.cpp:1493 | ensureDriveLoginSimple | drawWrapped | fM |
| 41 | src/app/main.cpp:1495 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 42 | src/app/main.cpp:1497 | ensureDriveLoginSimple | drawWrapped | fM |
| 43 | src/app/main.cpp:1500 | ensureDriveLoginSimple | drawText | info.userCode |
| 44 | src/app/main.cpp:1501 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1504 | ensureDriveLoginSimple | drawWrapped | fS |
| 46 | src/app/main.cpp:1508 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 47 | src/app/main.cpp:1513 | ensureDriveLoginSimple | message | "Conectar" |
| 48 | src/app/main.cpp:1524 | addPickedFiles | message | "Sem rede" |
| 49 | src/app/main.cpp:1528 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1534 | addPickedFiles | message | "Liberar arquivos" |
| 51 | src/app/main.cpp:1563 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 52 | src/app/main.cpp:1567 | addPickedFiles | drawWrapped | fM |
| 53 | src/app/main.cpp:1570 | addPickedFiles | drawText | url |
| 54 | src/app/main.cpp:1571 | addPickedFiles | drawWrapped | fM |
| 55 | src/app/main.cpp:1573 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1575 | addPickedFiles | drawWrapped | fS |
| 57 | src/app/main.cpp:1579 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 58 | src/app/main.cpp:1581 | addPickedFiles | drawText | "B  Cancelar" |
| 59 | src/app/main.cpp:1592 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1594 | addPickedFiles | message | "Liberar arquivos" |
| 61 | src/app/main.cpp:1606 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 62 | src/app/main.cpp:1645 | toggleDrive | message | "Google Drive" |
| 63 | src/app/main.cpp:1802 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 64 | src/app/main.cpp:1807 | askArchivePassword | modal | "Senha incorreta" |
| 65 | src/app/main.cpp:1816 | doExtractZip | message | "ZIP" |
| 66 | src/app/main.cpp:1819 | doExtractZip | message | "Espaço insuficiente" |
| 67 | src/app/main.cpp:1827 | doExtractZip | modal | "ZIP com senha" |
| 68 | src/app/main.cpp:1850 | doExtractZip | drawProgressOverlay |  |
| 69 | src/app/main.cpp:1861 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 70 | src/app/main.cpp:1863 | doExtractZip | message | "Concluído" |
| 71 | src/app/main.cpp:1869 | doCompressZip | message | "ZIP" |
| 72 | src/app/main.cpp:1889 | doCompressZip | message | "Cancelado" |
| 73 | src/app/main.cpp:1892 | doCompressZip | message | "Erro ao compactar" |
| 74 | src/app/main.cpp:1901 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 75 | src/app/main.cpp:1904 | open7z | modal | "7z com senha" |
| 76 | src/app/main.cpp:1911 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1915 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1918 | open7z | message | "7z" |
| 79 | src/app/main.cpp:1940 | doExtract7z | message | "Espaço insuficiente" |
| 80 | src/app/main.cpp:1947 | doExtract7z | modal | "7z com senha" |
| 81 | src/app/main.cpp:1952 | doExtract7z | message | "7z" |
| 82 | src/app/main.cpp:1978 | doExtract7z | drawProgressOverlay |  |
| 83 | src/app/main.cpp:1985 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 84 | src/app/main.cpp:1988 | doExtract7z | message | "Concluído" |
| 85 | src/app/main.cpp:1997 | show7zInfo | message | baseName(path) |
| 86 | src/app/main.cpp:2006 | showZipInfo | message | "ZIP" |
| 87 | src/app/main.cpp:2007 | showZipInfo | message | baseName(zipPath) |
| 88 | src/app/main.cpp:2040 | openLocalRar | message | "RAR" |
| 89 | src/app/main.cpp:2053 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2054 | openLocalRar | modal | "Arquivo RAR" |
| 91 | src/app/main.cpp:2061 | openLocalRar | message | "RAR" |
| 92 | src/app/main.cpp:2083 | openLocalRar | drawProgressOverlay |  |
| 93 | src/app/main.cpp:2094 | openLocalRar | message | "Extração concluída" |
| 94 | src/app/main.cpp:2096 | openLocalRar | message | "Cancelado" |
| 95 | src/app/main.cpp:2098 | openLocalRar | message | "Senha não aceita" |
| 96 | src/app/main.cpp:2100 | openLocalRar | message | "RAR não compatível" |
| 97 | src/app/main.cpp:2102 | openLocalRar | message | "Falta uma parte" |
| 98 | src/app/main.cpp:2104 | openLocalRar | message | "Destino já existe" |
| 99 | src/app/main.cpp:2106 | openLocalRar | message | "Erro ao gravar" |
| 100 | src/app/main.cpp:2108 | openLocalRar | message | "Erro ao extrair" |
| 101 | src/app/main.cpp:2178 | doProperties | message | title |
| 102 | src/app/main.cpp:2180 | doProperties | message | title |
| 103 | src/app/main.cpp:2192 | doProperties | message | "Cálculo não concluído" |
| 104 | src/app/main.cpp:2196 | doProperties | message | title |
| 105 | src/app/main.cpp:2201 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 106 | src/app/main.cpp:2208 | doSpaceAnalyzer | message | "Índice não concluído" |
| 107 | src/app/main.cpp:2214 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2218 | doSpaceAnalyzer | message | "Análise não concluída" |
| 109 | src/app/main.cpp:2222 | doSpaceAnalyzer | message | "Erro" |
| 110 | src/app/main.cpp:2225 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 111 | src/app/main.cpp:2233 | std::sort | modal | "Maiores itens" |
| 112 | src/app/main.cpp:2251 | doCopyMove | message | "Aviso" |
| 113 | src/app/main.cpp:2256 | doCopyMove | message | "Movimentação protegida" |
| 114 | src/app/main.cpp:2260 | doCopyMove | message | "Aviso" |
| 115 | src/app/main.cpp:2278 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 116 | src/app/main.cpp:2285 | doCopyMove | message | "Google Drive" |
| 117 | src/app/main.cpp:2300 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2366 | doCopyMove | message | "Cancelado" |
| 119 | src/app/main.cpp:2370 | doCopyMove | message | "Atenção" |
| 120 | src/app/main.cpp:2372 | doCopyMove | message | "Concluído" |
| 121 | src/app/main.cpp:2397 | doDelete | modal | "Apagar" |
| 122 | src/app/main.cpp:2398 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 123 | src/app/main.cpp:2403 | doDelete | message | "Atenção" |
| 124 | src/app/main.cpp:2406 | doDelete | modal | "Apagar" |
| 125 | src/app/main.cpp:2409 | doDelete | modal | "Pasta importante" |
| 126 | src/app/main.cpp:2420 | doDelete | message | "Exclusão incompleta" |
| 127 | src/app/main.cpp:2433 | doRename | message | "Nome inválido" |
| 128 | src/app/main.cpp:2436 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 129 | src/app/main.cpp:2437 | doRename | message | "Erro" |
| 130 | src/app/main.cpp:2439 | doRename | message | "Já existe" |
| 131 | src/app/main.cpp:2441 | doRename | message | "Erro" |
| 132 | src/app/main.cpp:2455 | doMkdir | message | "Nome inválido" |
| 133 | src/app/main.cpp:2457 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 134 | src/app/main.cpp:2459 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2461 | doMkdir | message | "Erro" |
| 136 | src/app/main.cpp:2475 | launchNro | message | "Não disponível" |
| 137 | src/app/main.cpp:2483 | launchNro | message | "Não foi possível abrir" |
| 138 | src/app/main.cpp:2497 | installNroFromSd | message | "Nome inválido" |
| 139 | src/app/main.cpp:2501 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 140 | src/app/main.cpp:2527 | installNroFromSd | drawProgressOverlay |  |
| 141 | src/app/main.cpp:2537 | installNroFromSd | message | "Homebrew instalado" |
| 142 | src/app/main.cpp:2542 | installNroFromSd | message | "Instalação cancelada" |
| 143 | src/app/main.cpp:2544 | installNroFromSd | message | "Nome em uso" |
| 144 | src/app/main.cpp:2546 | installNroFromSd | message | "NRO inválido" |
| 145 | src/app/main.cpp:2549 | installNroFromSd | message | "Falha de leitura" |
| 146 | src/app/main.cpp:2551 | installNroFromSd | message | "Não foi possível instalar" |
| 147 | src/app/main.cpp:2562 | openCur | message | "Limite da navegação" |
| 148 | src/app/main.cpp:2578 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2579 | openCur | modal | "Arquivo ZIP" |
| 150 | src/app/main.cpp:2584 | openCur | message | "ZIP" |
| 151 | src/app/main.cpp:2588 | openCur | message | "7z dividido" |
| 152 | src/app/main.cpp:2590 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2591 | openCur | modal | "Arquivo 7z" |
| 154 | src/app/main.cpp:2596 | openCur | message | "7z" |
| 155 | src/app/main.cpp:2607 | openCur | modal | "Homebrew (.nro)" |
| 156 | src/app/main.cpp:2615 | openCur | message | e.name |
| 157 | src/app/main.cpp:2617 | openCur | message | e.name |
| 158 | src/app/main.cpp:2664 | openFreshDrivePanel | message | "Google Drive" |
| 159 | src/app/main.cpp:2677 | logoutAll | message | "Google Drive" |
| 160 | src/app/main.cpp:2687 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 161 | src/app/main.cpp:2703 | removePickedFlow | message | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2708 | removePickedFlow | modal | "Tirar do aplicativo" |
| 163 | src/app/main.cpp:2712 | removePickedFlow | message | "Google Drive" |
| 164 | src/app/main.cpp:2763 | cloudMenu | modal | "Google Drive e conta" |
| 165 | src/app/main.cpp:2770 | cloudMenu | message | "Conta preservada" |
| 166 | src/app/main.cpp:2777 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 167 | src/app/main.cpp:2779 | cloudMenu | message | "Google Drive" |
| 168 | src/app/main.cpp:2784 | cloudMenu | modal | "Conectar" |
| 169 | src/app/main.cpp:2809 | cloudMenu | message | "Google Drive" |
| 170 | src/app/main.cpp:2812 | cloudMenu | modal | "Desconectar conta" |
| 171 | src/app/main.cpp:2815 | cloudMenu | modal | "Trocar de conta" |
| 172 | src/app/main.cpp:2820 | cloudMenu | modal | "Esquecer esta conta" |
| 173 | src/app/main.cpp:2822 | cloudMenu | message | "Google Drive" |
| 174 | src/app/main.cpp:2831 | goToPath | message | "Pasta não encontrada" |
| 175 | src/app/main.cpp:2846 | clearFavorites | modal | "Limpar favoritos" |
| 176 | src/app/main.cpp:2851 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2857 | clearFavorites | message | "Favoritos preservados" |
| 178 | src/app/main.cpp:2863 | clearFavorites | message | "Favoritos" |
| 179 | src/app/main.cpp:2869 | favoritesList | message | "Favoritos" |
| 180 | src/app/main.cpp:2873 | favoritesList | modal | "Favoritos" |
| 181 | src/app/main.cpp:2881 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 182 | src/app/main.cpp:2894 | historyList | message | "Pastas recentes" |
| 183 | src/app/main.cpp:2900 | historyList | modal | "Pastas recentes" |
| 184 | src/app/main.cpp:2907 | historyList | modal | "Limpar o histórico" |
| 185 | src/app/main.cpp:2926 | favMenu | modal | "Favoritos e histórico" |
| 186 | src/app/main.cpp:2933 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2937 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2942 | favMenu | message | "Favoritos" |
| 189 | src/app/main.cpp:2960 | sortMenu | modal | "Ordenar e buscar" |
| 190 | src/app/main.cpp:2986 | sortMenu | message | "Diagnóstico de tamanhos" |
| 191 | src/app/main.cpp:3008 | selectionMenu | modal | "Opções de seleção" |
| 192 | src/app/main.cpp:3049 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3056 | enqueueTransfer | message | "Fila local" |
| 194 | src/app/main.cpp:3060 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3062 | enqueueTransfer | message | "Fila" |
| 196 | src/app/main.cpp:3065 | enqueueTransfer | message | "Fila cheia" |
| 197 | src/app/main.cpp:3073 | enqueueTransfer | message | "Adicionado à fila" |
| 198 | src/app/main.cpp:3077 | runTransferQueue | message | "Fila vazia" |
| 199 | src/app/main.cpp:3106 | runTransferQueue | message | "Fila interrompida" |
| 200 | src/app/main.cpp:3108 | runTransferQueue | message | "Fila concluída" |
| 201 | src/app/main.cpp:3124 | transferQueueMenu | modal | "Fila de transferências" |
| 202 | src/app/main.cpp:3138 | transferQueueMenu | message | "Fila vazia" |
| 203 | src/app/main.cpp:3147 | transferQueueMenu | modal | "Tarefas pendentes" |
| 204 | src/app/main.cpp:3150 | transferQueueMenu | modal | "Limpar fila" |
| 205 | src/app/main.cpp:3153 | transferQueueMenu | message | "Fila limpa" |
| 206 | src/app/main.cpp:3160 | networkDiagnostic | message | "Diagnóstico de rede" |
| 207 | src/app/main.cpp:3162 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 208 | src/app/main.cpp:3173 | wifiMenu | modal | "Servidor FTP" |
| 209 | src/app/main.cpp:3184 | wifiMenu | modal | "Autorizar FTP" |
| 210 | src/app/main.cpp:3191 | wifiMenu | message | "FTP indisponível" |
| 211 | src/app/main.cpp:3196 | wifiMenu | modal | "Servidor FTP ativo" |
| 212 | src/app/main.cpp:3202 | wifiMenu | modal | "Parar servidor FTP" |
| 213 | src/app/main.cpp:3222 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3230 | downloadsMenu | message | "Downloads do Drive" |
| 215 | src/app/main.cpp:3239 | downloadsMenu | modal | "Downloads do Drive" |
| 216 | src/app/main.cpp:3248 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 217 | src/app/main.cpp:3253 | downloadsMenu | modal | "Download do Google Drive" |
| 218 | src/app/main.cpp:3278 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3282 | downloadsMenu | message | "Downloads do Drive" |
| 220 | src/app/main.cpp:3335 | logsMenu | modal | "Migração e logs" |
| 221 | src/app/main.cpp:3341 | logsMenu | message | "Detalhes técnicos" |
| 222 | src/app/main.cpp:3347 | logsMenu | message | "Verificação adiada" |
| 223 | src/app/main.cpp:3371 | logsMenu | message | "Verificação da migração" |
| 224 | src/app/main.cpp:3375 | executablePath | message | "Caminho do NRO em execução" |
| 225 | src/app/main.cpp:3379 | buildMenu | modal | "Versão e diagnósticos" |
| 226 | src/app/main.cpp:3389 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 227 | src/app/main.cpp:3395 | buildMenu | message | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3407 | buildMenu | modal | "Cópias do aplicativo" |
| 229 | src/app/main.cpp:3419 | buildMenu | message | "Metadados da cópia" |
| 230 | src/app/main.cpp:3465 | performUpdateAction | message | "Consulta não executada" |
| 231 | src/app/main.cpp:3471 | performUpdateAction | modal | "Verificar atualizações" |
| 232 | src/app/main.cpp:3481 | performUpdateAction | message | "Notas da versão" |
| 233 | src/app/main.cpp:3483 | performUpdateAction | modal | "Baixar atualização" |
| 234 | src/app/main.cpp:3487 | performUpdateAction | message | "Atualizações" |
| 235 | src/app/main.cpp:3494 | performUpdateAction | message | "Instalação bloqueada" |
| 236 | src/app/main.cpp:3497 | performUpdateAction | message | "Atualizações" |
| 237 | src/app/main.cpp:3499 | performUpdateAction | message | "Canal diferente" |
| 238 | src/app/main.cpp:3500 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 239 | src/app/main.cpp:3506 | performUpdateAction | message | "Auxiliar inválido" |
| 240 | src/app/main.cpp:3520 | performUpdateAction | message | "Recuperar versão anterior" |
| 241 | src/app/main.cpp:3529 | performUpdateAction | message | "Atualizações" |
| 242 | src/app/main.cpp:3531 | performUpdateAction | modal | "Canal de atualização" |
| 243 | src/app/main.cpp:3536 | performUpdateAction | message | "Atualizações" |
| 244 | src/app/main.cpp:3546 | updatesMenu | modal | "Atualizações" |
| 245 | src/app/main.cpp:3564 | updatesMenu | message | "Informações técnicas" |
| 246 | src/app/main.cpp:3568 | updatesMenu | modal | "Download e instalação" |
| 247 | src/app/main.cpp:3642 | installJobs | modal | "Instalar jogo" |
| 248 | src/app/main.cpp:3692 | installJobs | modal | "Assinatura não confere" |
| 249 | src/app/main.cpp:3757 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 250 | src/app/main.cpp:3793 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 251 | src/app/main.cpp:3796 | downloadLinkToCard | message | "Link não aceito" |
| 252 | src/app/main.cpp:3805 | downloadLinkToCard | message | "Arquivo já existe" |
| 253 | src/app/main.cpp:3815 | downloadLinkToCard | message | "Download diferente" |
| 254 | src/app/main.cpp:3819 | downloadLinkToCard | modal | "Continuar download" |
| 255 | src/app/main.cpp:3827 | downloadLinkToCard | message | "Espaço insuficiente" |
| 256 | src/app/main.cpp:3833 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3843 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3847 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3899 | downloadLinkToCard | message | "Erro" |
| 260 | src/app/main.cpp:3905 | downloadLinkToCard | message | "Download concluído" |
| 261 | src/app/main.cpp:3913 | downloadLinkToCard | message | "Download pausado" |
| 262 | src/app/main.cpp:3914 | downloadLinkToCard | message | "Download interrompido" |
| 263 | src/app/main.cpp:3923 | installFromLink | message | "Link inválido" |
| 264 | src/app/main.cpp:3927 | installFromLink | modal | "Instalar jogo por link" |
| 265 | src/app/main.cpp:3933 | installFromLink | message | "Só baixar" |
| 266 | src/app/main.cpp:3952 | installWait | showBusy | {title, status, ""} |
| 267 | src/app/main.cpp:3960 | pickGames | modal | title |
| 268 | src/app/main.cpp:3968 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 269 | src/app/main.cpp:3981 | installFromLocalNetwork | message | "Rede local" |
| 270 | src/app/main.cpp:3986 | installFromLocalNetwork | message | "Endereço inválido" |
| 271 | src/app/main.cpp:3987 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 272 | src/app/main.cpp:3988 | installFromLocalNetwork | message | "Rede local" |
| 273 | src/app/main.cpp:4013 | installFromUsbCable | message | "Cabo USB" |
| 274 | src/app/main.cpp:4058 | queueJobs | message | "Fila de instalação" |
| 275 | src/app/main.cpp:4089 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 276 | src/app/main.cpp:4098 | installOrQueue | modal | "Instalar jogo" |
| 277 | src/app/main.cpp:4141 | installQueueMenu | modal | "Fila de instalação" |
| 278 | src/app/main.cpp:4145 | installQueueMenu | modal | "Esvaziar a fila" |
| 279 | src/app/main.cpp:4159 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 280 | src/app/main.cpp:4173 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 281 | src/app/main.cpp:4176 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 282 | src/app/main.cpp:4177 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4229 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4232 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 285 | src/app/main.cpp:4250 | installFromUsbDrive | message | "HD ou pendrive" |
| 286 | src/app/main.cpp:4255 | installFromUsbDrive | modal | "HD ou pendrive" |
| 287 | src/app/main.cpp:4281 | installFromUsbDrive | modal | drives\[which\].label |
| 288 | src/app/main.cpp:4326 | installFromPhoneBrowser | message | "Navegador do celular" |
| 289 | src/app/main.cpp:4329 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 290 | src/app/main.cpp:4357 | moveInstalledGame | message | "Mover jogo" |
| 291 | src/app/main.cpp:4360 | moveInstalledGame | modal | "Mover jogo" |
| 292 | src/app/main.cpp:4385 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 293 | src/app/main.cpp:4391 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 294 | src/app/main.cpp:4394 | installedGamesMenu | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4407 | std::sort | message | "Jogos instalados" |
| 296 | src/app/main.cpp:4408 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 297 | src/app/main.cpp:4415 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 298 | src/app/main.cpp:4431 | std::sort | modal | "Jogo instalado" |
| 299 | src/app/main.cpp:4434 | std::sort | modal | "Desinstalar jogo" |
| 300 | src/app/main.cpp:4437 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 301 | src/app/main.cpp:4441 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 302 | src/app/main.cpp:4486 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4494 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4495 | backupSaveToCard | message | "Backup do save" |
| 305 | src/app/main.cpp:4501 | restoreSaveFrom | modal | "Restaurar save" |
| 306 | src/app/main.cpp:4508 | restoreSaveFrom | message | "Restaurar save" |
| 307 | src/app/main.cpp:4527 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 308 | src/app/main.cpp:4537 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4542 | driveSavesFolder | message | "Google Drive" |
| 310 | src/app/main.cpp:4573 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 311 | src/app/main.cpp:4580 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 312 | src/app/main.cpp:4582 | restoreFromDrive | message | "Google Drive" |
| 313 | src/app/main.cpp:4588 | std::sort | message | "Saves no Google Drive" |
| 314 | src/app/main.cpp:4591 | std::sort | modal | "Restaurar do Google Drive" |
| 315 | src/app/main.cpp:4616 | std::sort | message | "Google Drive" |
| 316 | src/app/main.cpp:4624 | saveActions | modal | "Save: " + gameName |
| 317 | src/app/main.cpp:4634 | saveActions | message | "Restaurar save" |
| 318 | src/app/main.cpp:4637 | saveActions | modal | "Restaurar do cartão" |
| 319 | src/app/main.cpp:4644 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 320 | src/app/main.cpp:4647 | savesMenuFiltered | message | "Saves" |
| 321 | src/app/main.cpp:4660 | std::sort | message | "Saves" |
| 322 | src/app/main.cpp:4666 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 323 | src/app/main.cpp:4679 | installMenu | modal | "Instalar jogos" |
| 324 | src/app/main.cpp:4694 | installMenu | message | "Atualizações e DLCs" |
| 325 | src/app/main.cpp:4721 | queueSelectedGames | message | "Fila de instalação" |
| 326 | src/app/main.cpp:4730 | installSelectedGames | message | "Instalar jogo" |
| 327 | src/app/main.cpp:4747 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4753 | extractSelectedZips | message | "ZIP" |
| 329 | src/app/main.cpp:4759 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4762 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 331 | src/app/main.cpp:4767 | extractSelectedZips | message | "ZIP" |
| 332 | src/app/main.cpp:4828 | ~Reset | modal | "Durante a operação" |
| 333 | src/app/main.cpp:4840 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4849 | ~Reset | message | "Operação em andamento" |
| 335 | src/app/main.cpp:4883 | freeSpaceMenu | modal | "Liberar espaço" |
| 336 | src/app/main.cpp:4889 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 337 | src/app/main.cpp:4918 | freeSpaceMenu | message | "Restos" |
| 338 | src/app/main.cpp:4927 | freeSpaceMenu | modal | "Apagar os restos?" |
| 339 | src/app/main.cpp:4934 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 340 | src/app/main.cpp:4945 | freeSpaceMenu | message | "Liberar espaço" |
| 341 | src/app/main.cpp:4969 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 342 | src/app/main.cpp:5008 | systemMenu | modal | "Sistema" |
| 343 | src/app/main.cpp:5035 | systemMenu | message | "Conferir jogos" |
| 344 | src/app/main.cpp:5086 | drawTiles | drawText | tiles\[i\].title |
| 345 | src/app/main.cpp:5092 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 346 | src/app/main.cpp:5107 | drawScreenHeader | drawText | title |
| 347 | src/app/main.cpp:5108 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 348 | src/app/main.cpp:5113 | drawScreenHeader | drawText | "microSD" |
| 349 | src/app/main.cpp:5114 | drawScreenHeader | drawText | t |
| 350 | src/app/main.cpp:5128 | drawCoffeeButton | drawText | kCoffee.label |
| 351 | src/app/main.cpp:5131 | drawCoffeeButton | drawText | "Y" |
| 352 | src/app/main.cpp:5209 | tileScreen | drawText | g_hint |
| 353 | src/app/main.cpp:5257 | phoneWait | modal | "Parar o envio?" |
| 354 | src/app/main.cpp:5280 | phoneWait | drawWrapped | fXS |
| 355 | src/app/main.cpp:5282 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 356 | src/app/main.cpp:5283 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 357 | src/app/main.cpp:5284 | phoneWait | drawText | "ou digite no navegador:" |
| 358 | src/app/main.cpp:5286 | phoneWait | drawText | status.address |
| 359 | src/app/main.cpp:5287 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 360 | src/app/main.cpp:5288 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 361 | src/app/main.cpp:5290 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 362 | src/app/main.cpp:5294 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 363 | src/app/main.cpp:5302 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 364 | src/app/main.cpp:5303 | phoneWait | drawText | "Último: " + status.received.back() |
| 365 | src/app/main.cpp:5305 | phoneWait | drawText | "Esperando o celular..." |
| 366 | src/app/main.cpp:5308 | phoneWait | drawText | "B  Concluir" |
| 367 | src/app/main.cpp:5331 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5344 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5348 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5357 | addLinkUrl | message | "Link inválido" |
| 371 | src/app/main.cpp:5361 | addLinkUrl | modal | "Esse link é de um jogo" |
| 372 | src/app/main.cpp:5382 | addFromLink | modal | "Por link da internet" |
| 373 | src/app/main.cpp:5422 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 374 | src/app/main.cpp:5425 | addFilesWizard | message | "Apagar do cartão" |
| 375 | src/app/main.cpp:5441 | themeSaved | message | "Tema aplicado" |
| 376 | src/app/main.cpp:5443 | themeSaved | message | "Tema aplicado" |
| 377 | src/app/main.cpp:5489 | themePicker | drawText | "Tema" |
| 378 | src/app/main.cpp:5490 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 379 | src/app/main.cpp:5507 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 380 | src/app/main.cpp:5508 | themePicker | drawText | "em uso" |
| 381 | src/app/main.cpp:5526 | languagePicker | modal | "Idioma" |
| 382 | src/app/main.cpp:5603 | welcomeTour | drawText | pages\[page\].title |
| 383 | src/app/main.cpp:5604 | welcomeTour | drawWrapped | fM |
| 384 | src/app/main.cpp:5608 | welcomeTour | drawText | "Pular" |
| 385 | src/app/main.cpp:5610 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 386 | src/app/main.cpp:5622 | settingsMenu | modal | "Configurações" |
| 387 | src/app/main.cpp:5678 | homeScreen | message | "Operação em andamento" |
| 388 | src/app/main.cpp:5682 | homeScreen | message | "Operação em andamento" |
| 389 | src/app/main.cpp:5706 | clipCopy | message | "Movimentação protegida" |
| 390 | src/app/main.cpp:5728 | clipPaste | message | "Colar" |
| 391 | src/app/main.cpp:5808 | actionsMenu | modal | "Ações" |
| 392 | src/app/main.cpp:5820 | actionsMenu | modal | "Índice do microSD" |
| 393 | src/app/main.cpp:5836 | actionsMenu | message | "Seleção alterada" |
| 394 | src/app/main.cpp:5852 | actionsMenu | modal | "Compactar em ZIP" |
| 395 | src/app/main.cpp:5977 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 396 | src/app/main.cpp:5979 | initializeLocalUi | message | "Detalhes técnicos" |
| 397 | src/app/main.cpp:6117 | main | message | "Atualização não iniciada" |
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
