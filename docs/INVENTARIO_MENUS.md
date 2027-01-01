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
| 25 | src/app/main.cpp:1217 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1238 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1284 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1303 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1308 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1404 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1426 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1430 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1438 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1461 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1466 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1471 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1473 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1502 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1503 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1505 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1507 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1510 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1511 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1514 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1518 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1523 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1534 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1538 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1544 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1573 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1577 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1580 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1581 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1583 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1585 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1589 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1591 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1602 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1604 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1616 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1655 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1812 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1817 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1826 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1829 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1837 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1860 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1871 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1873 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1879 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1899 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1902 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1911 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1914 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1921 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1925 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1928 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1950 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1957 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1962 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1988 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:1995 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:1998 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:2007 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:2016 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:2017 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2050 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2063 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2064 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2071 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2093 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2104 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2106 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2108 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2110 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2112 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2114 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2116 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2118 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2188 | doProperties | message | title |
| 101 | src/app/main.cpp:2190 | doProperties | message | title |
| 102 | src/app/main.cpp:2202 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2206 | doProperties | message | title |
| 104 | src/app/main.cpp:2211 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2218 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2224 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2228 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2232 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2235 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2243 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2261 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2266 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2270 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2288 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2295 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2310 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2376 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2380 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2382 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2407 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2408 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2413 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2416 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2419 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2430 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2443 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2446 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2447 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2449 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2451 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2465 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2467 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2469 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2471 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2485 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2493 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2507 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2511 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2537 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2547 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2552 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2554 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2556 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2559 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2561 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2572 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2588 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2589 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2594 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2598 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2600 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2601 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2606 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2617 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2625 | openCur | message | e.name |
| 156 | src/app/main.cpp:2627 | openCur | message | e.name |
| 157 | src/app/main.cpp:2674 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2687 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2697 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2713 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2718 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2722 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2771 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2778 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2785 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2787 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2792 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2814 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2817 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2820 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2825 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2827 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2836 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2851 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2856 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2862 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2868 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2874 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2878 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2886 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2899 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2905 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2912 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2931 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2938 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2942 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2947 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2965 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2991 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:3013 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3054 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3061 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3065 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3067 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3070 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3078 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3082 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3111 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3113 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3129 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3143 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3152 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3155 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3158 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3165 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3167 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3178 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3189 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3196 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3201 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3207 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3227 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3235 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3244 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3253 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3258 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3283 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3287 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3340 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3346 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3352 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3376 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3380 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3384 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3394 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3400 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3412 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3424 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3470 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3476 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3486 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3488 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3492 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3499 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3502 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3504 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3505 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3511 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3525 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3534 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3536 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3541 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3551 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3569 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3573 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3647 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3697 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3762 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3798 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3801 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3810 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3820 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3824 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3832 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3838 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3848 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3852 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3904 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3910 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3918 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3919 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3928 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3932 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3938 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3957 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3965 | pickGames | modal | title |
| 267 | src/app/main.cpp:3973 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3986 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3991 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3992 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3993 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:4018 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4063 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4094 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4103 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4146 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4150 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4164 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4178 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4181 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4182 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4234 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4237 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4255 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4260 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4286 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4331 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4334 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4362 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4365 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4390 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4396 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4399 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4412 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4413 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4420 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4436 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4439 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4442 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4446 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4491 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4499 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4500 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4506 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4513 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4532 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4542 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4547 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4578 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4585 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4587 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4593 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4596 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4621 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4629 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4639 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4642 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4649 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4652 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4665 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4671 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4684 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4699 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4726 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4735 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4752 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4758 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4764 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4767 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4772 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4833 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4845 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4854 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4888 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4894 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4923 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4932 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4939 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4950 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4977 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:5016 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5043 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5096 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5102 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5108 | drawTiles | drawText | tiles\[i\].badge |
| 346 | src/app/main.cpp:5124 | drawScreenHeader | drawText | title |
| 347 | src/app/main.cpp:5125 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 348 | src/app/main.cpp:5130 | drawScreenHeader | drawText | "microSD" |
| 349 | src/app/main.cpp:5131 | drawScreenHeader | drawText | t |
| 350 | src/app/main.cpp:5145 | drawCoffeeButton | drawText | kCoffee.label |
| 351 | src/app/main.cpp:5148 | drawCoffeeButton | drawText | "Y" |
| 352 | src/app/main.cpp:5226 | tileScreen | drawText | g_hint |
| 353 | src/app/main.cpp:5274 | phoneWait | modal | "Parar o envio?" |
| 354 | src/app/main.cpp:5297 | phoneWait | drawWrapped | fXS |
| 355 | src/app/main.cpp:5299 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 356 | src/app/main.cpp:5300 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 357 | src/app/main.cpp:5301 | phoneWait | drawText | "ou digite no navegador:" |
| 358 | src/app/main.cpp:5303 | phoneWait | drawText | status.address |
| 359 | src/app/main.cpp:5304 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 360 | src/app/main.cpp:5305 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 361 | src/app/main.cpp:5307 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 362 | src/app/main.cpp:5311 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 363 | src/app/main.cpp:5319 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 364 | src/app/main.cpp:5320 | phoneWait | drawText | "Último: " + status.received.back() |
| 365 | src/app/main.cpp:5322 | phoneWait | drawText | "Esperando o celular..." |
| 366 | src/app/main.cpp:5325 | phoneWait | drawText | "B  Concluir" |
| 367 | src/app/main.cpp:5348 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5361 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5365 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5374 | addLinkUrl | message | "Link inválido" |
| 371 | src/app/main.cpp:5378 | addLinkUrl | modal | "Esse link é de um jogo" |
| 372 | src/app/main.cpp:5399 | addFromLink | modal | "Por link da internet" |
| 373 | src/app/main.cpp:5421 | addFromTorrent | message | "Torrente inválida" |
| 374 | src/app/main.cpp:5432 | addFromTorrent | message | "Torrente inválida" |
| 375 | src/app/main.cpp:5441 | addFromTorrent | message | "Torrente inválida" |
| 376 | src/app/main.cpp:5453 | addFromTorrent | message | "Espaço insuficiente" |
| 377 | src/app/main.cpp:5490 | addFromTorrent | message | "Torrente" |
| 378 | src/app/main.cpp:5495 | addFromTorrent | modal | "Torrente concluída" |
| 379 | src/app/main.cpp:5501 | addFromTorrent | message | "Torrente concluída" |
| 380 | src/app/main.cpp:5537 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 381 | src/app/main.cpp:5540 | addFilesWizard | message | "Apagar do cartão" |
| 382 | src/app/main.cpp:5556 | themeSaved | message | "Tema aplicado" |
| 383 | src/app/main.cpp:5558 | themeSaved | message | "Tema aplicado" |
| 384 | src/app/main.cpp:5604 | themePicker | drawText | "Tema" |
| 385 | src/app/main.cpp:5605 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 386 | src/app/main.cpp:5622 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 387 | src/app/main.cpp:5623 | themePicker | drawText | "em uso" |
| 388 | src/app/main.cpp:5641 | languagePicker | modal | "Idioma" |
| 389 | src/app/main.cpp:5718 | welcomeTour | drawText | pages\[page\].title |
| 390 | src/app/main.cpp:5719 | welcomeTour | drawWrapped | fM |
| 391 | src/app/main.cpp:5723 | welcomeTour | drawText | "Pular" |
| 392 | src/app/main.cpp:5725 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 393 | src/app/main.cpp:5737 | settingsMenu | modal | "Configurações" |
| 394 | src/app/main.cpp:5795 | homeScreen | message | "Operação em andamento" |
| 395 | src/app/main.cpp:5799 | homeScreen | message | "Operação em andamento" |
| 396 | src/app/main.cpp:5823 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 397 | src/app/main.cpp:5861 | clipCopy | message | "Movimentação protegida" |
| 398 | src/app/main.cpp:5883 | clipPaste | message | "Colar" |
| 399 | src/app/main.cpp:5956 | actionsMenu | modal | "Ações" |
| 400 | src/app/main.cpp:5965 | actionsMenu | modal | "Índice do microSD" |
| 401 | src/app/main.cpp:5981 | actionsMenu | message | "Seleção alterada" |
| 402 | src/app/main.cpp:5997 | actionsMenu | modal | "Compactar em ZIP" |
| 403 | src/app/main.cpp:6122 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 404 | src/app/main.cpp:6124 | initializeLocalUi | message | "Detalhes técnicos" |
| 405 | src/app/main.cpp:6262 | main | message | "Atualização não iniciada" |
| 406 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 407 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 408 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 409 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 410 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 411 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 412 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 413 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 414 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 415 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 416 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 417 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 418 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 419 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 420 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 421 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 422 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 423 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 424 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 425 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 426 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 427 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 428 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 429 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 430 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 431 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 432 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 433 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 434 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 435 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 436 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 437 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 438 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 439 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 440 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 441 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 442 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 443 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 444 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 445 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 446 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 447 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 448 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 449 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 450 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 451 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 452 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 453 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 454 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 455 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 456 | src/ui/operation_panel.cpp:148 | OperationPanel::draw | drawText | text |
| 457 | src/ui/operation_panel.cpp:155 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 458 | src/ui/operation_panel.cpp:159 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 459 | src/ui/renderer.cpp:426 | drawIcon | drawText | "?" |
| 460 | src/ui/renderer.cpp:497 | drawKeyHint | drawText | key |
| 461 | src/ui/renderer.cpp:499 | drawKeyHint | drawText | label |
| 462 | src/ui/renderer.cpp:577 | drawWrapped | drawText | lines\[i\] |
| 463 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 464 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 465 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 466 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 467 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
