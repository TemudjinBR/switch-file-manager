# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:602 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:607 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:613 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:615 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:623 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:624 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:633 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:634 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:660 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:667 | drawPane | drawText | db |
| 11 | src/app/main.cpp:670 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:672 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:695 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:702 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:707 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:712 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:713 | drawMain | drawText | t |
| 18 | src/app/main.cpp:733 | drawMain | drawText | text |
| 19 | src/app/main.cpp:758 | drawMain | drawText | line |
| 20 | src/app/main.cpp:952 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:964 | message | modal | title |
| 22 | src/app/main.cpp:990 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1168 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1189 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1235 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1254 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1259 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1329 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1350 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1354 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1362 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1385 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1390 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1395 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1397 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1426 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1427 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1429 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1431 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1434 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1435 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1438 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1442 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1447 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1458 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1462 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1468 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1497 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1501 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1504 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1505 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1507 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1509 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1513 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1515 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1526 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1528 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1540 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1579 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1733 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 61 | src/app/main.cpp:1738 | askArchivePassword | modal | "Senha incorreta" |
| 62 | src/app/main.cpp:1747 | doExtractZip | message | "ZIP" |
| 63 | src/app/main.cpp:1750 | doExtractZip | message | "Espaço insuficiente" |
| 64 | src/app/main.cpp:1758 | doExtractZip | modal | "ZIP com senha" |
| 65 | src/app/main.cpp:1781 | doExtractZip | drawProgressOverlay |  |
| 66 | src/app/main.cpp:1792 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 67 | src/app/main.cpp:1794 | doExtractZip | message | "Concluído" |
| 68 | src/app/main.cpp:1800 | doCompressZip | message | "ZIP" |
| 69 | src/app/main.cpp:1820 | doCompressZip | message | "Cancelado" |
| 70 | src/app/main.cpp:1823 | doCompressZip | message | "Erro ao compactar" |
| 71 | src/app/main.cpp:1832 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 72 | src/app/main.cpp:1835 | open7z | modal | "7z com senha" |
| 73 | src/app/main.cpp:1842 | open7z | message | "7z" |
| 74 | src/app/main.cpp:1846 | open7z | message | "7z" |
| 75 | src/app/main.cpp:1849 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1861 | doExtract7z | message | "Espaço insuficiente" |
| 77 | src/app/main.cpp:1868 | doExtract7z | modal | "7z com senha" |
| 78 | src/app/main.cpp:1873 | doExtract7z | message | "7z" |
| 79 | src/app/main.cpp:1893 | doExtract7z | drawProgressOverlay |  |
| 80 | src/app/main.cpp:1900 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 81 | src/app/main.cpp:1903 | doExtract7z | message | "Concluído" |
| 82 | src/app/main.cpp:1912 | show7zInfo | message | baseName(path) |
| 83 | src/app/main.cpp:1921 | showZipInfo | message | "ZIP" |
| 84 | src/app/main.cpp:1922 | showZipInfo | message | baseName(zipPath) |
| 85 | src/app/main.cpp:1955 | openLocalRar | message | "RAR" |
| 86 | src/app/main.cpp:1968 | openLocalRar | modal | "Arquivo RAR" |
| 87 | src/app/main.cpp:1969 | openLocalRar | modal | "Arquivo RAR" |
| 88 | src/app/main.cpp:1976 | openLocalRar | message | "RAR" |
| 89 | src/app/main.cpp:1998 | openLocalRar | drawProgressOverlay |  |
| 90 | src/app/main.cpp:2009 | openLocalRar | message | "Extração concluída" |
| 91 | src/app/main.cpp:2011 | openLocalRar | message | "Cancelado" |
| 92 | src/app/main.cpp:2013 | openLocalRar | message | "Senha não aceita" |
| 93 | src/app/main.cpp:2015 | openLocalRar | message | "RAR não compatível" |
| 94 | src/app/main.cpp:2017 | openLocalRar | message | "Falta uma parte" |
| 95 | src/app/main.cpp:2019 | openLocalRar | message | "Destino já existe" |
| 96 | src/app/main.cpp:2021 | openLocalRar | message | "Erro ao gravar" |
| 97 | src/app/main.cpp:2023 | openLocalRar | message | "Erro ao extrair" |
| 98 | src/app/main.cpp:2093 | doProperties | message | title |
| 99 | src/app/main.cpp:2095 | doProperties | message | title |
| 100 | src/app/main.cpp:2107 | doProperties | message | "Cálculo não concluído" |
| 101 | src/app/main.cpp:2111 | doProperties | message | title |
| 102 | src/app/main.cpp:2116 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 103 | src/app/main.cpp:2123 | doSpaceAnalyzer | message | "Índice não concluído" |
| 104 | src/app/main.cpp:2129 | doSpaceAnalyzer | message | "Análise não concluída" |
| 105 | src/app/main.cpp:2133 | doSpaceAnalyzer | message | "Análise não concluída" |
| 106 | src/app/main.cpp:2137 | doSpaceAnalyzer | message | "Erro" |
| 107 | src/app/main.cpp:2140 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 108 | src/app/main.cpp:2148 | std::sort | modal | "Maiores itens" |
| 109 | src/app/main.cpp:2165 | doCopyMove | message | "Aviso" |
| 110 | src/app/main.cpp:2170 | doCopyMove | message | "Movimentação protegida" |
| 111 | src/app/main.cpp:2174 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2192 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 113 | src/app/main.cpp:2199 | doCopyMove | message | "Google Drive" |
| 114 | src/app/main.cpp:2214 | doCopyMove | message | "Cancelado" |
| 115 | src/app/main.cpp:2279 | doCopyMove | message | "Cancelado" |
| 116 | src/app/main.cpp:2283 | doCopyMove | message | "Atenção" |
| 117 | src/app/main.cpp:2285 | doCopyMove | message | "Concluído" |
| 118 | src/app/main.cpp:2310 | doDelete | modal | "Apagar" |
| 119 | src/app/main.cpp:2311 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 120 | src/app/main.cpp:2316 | doDelete | message | "Atenção" |
| 121 | src/app/main.cpp:2319 | doDelete | modal | "Apagar" |
| 122 | src/app/main.cpp:2322 | doDelete | modal | "Pasta importante" |
| 123 | src/app/main.cpp:2333 | doDelete | message | "Exclusão incompleta" |
| 124 | src/app/main.cpp:2346 | doRename | message | "Nome inválido" |
| 125 | src/app/main.cpp:2349 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 126 | src/app/main.cpp:2350 | doRename | message | "Erro" |
| 127 | src/app/main.cpp:2352 | doRename | message | "Já existe" |
| 128 | src/app/main.cpp:2354 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2368 | doMkdir | message | "Nome inválido" |
| 130 | src/app/main.cpp:2370 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 131 | src/app/main.cpp:2372 | doMkdir | message | "Erro" |
| 132 | src/app/main.cpp:2374 | doMkdir | message | "Erro" |
| 133 | src/app/main.cpp:2388 | launchNro | message | "Não disponível" |
| 134 | src/app/main.cpp:2396 | launchNro | message | "Não foi possível abrir" |
| 135 | src/app/main.cpp:2410 | installNroFromSd | message | "Nome inválido" |
| 136 | src/app/main.cpp:2414 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 137 | src/app/main.cpp:2440 | installNroFromSd | drawProgressOverlay |  |
| 138 | src/app/main.cpp:2450 | installNroFromSd | message | "Homebrew instalado" |
| 139 | src/app/main.cpp:2455 | installNroFromSd | message | "Instalação cancelada" |
| 140 | src/app/main.cpp:2457 | installNroFromSd | message | "Nome em uso" |
| 141 | src/app/main.cpp:2459 | installNroFromSd | message | "NRO inválido" |
| 142 | src/app/main.cpp:2462 | installNroFromSd | message | "Falha de leitura" |
| 143 | src/app/main.cpp:2464 | installNroFromSd | message | "Não foi possível instalar" |
| 144 | src/app/main.cpp:2475 | openCur | message | "Limite da navegação" |
| 145 | src/app/main.cpp:2491 | openCur | modal | "Arquivo ZIP" |
| 146 | src/app/main.cpp:2492 | openCur | modal | "Arquivo ZIP" |
| 147 | src/app/main.cpp:2497 | openCur | message | "ZIP" |
| 148 | src/app/main.cpp:2501 | openCur | modal | "Arquivo 7z" |
| 149 | src/app/main.cpp:2502 | openCur | modal | "Arquivo 7z" |
| 150 | src/app/main.cpp:2507 | openCur | message | "7z" |
| 151 | src/app/main.cpp:2518 | openCur | modal | "Homebrew (.nro)" |
| 152 | src/app/main.cpp:2526 | openCur | message | e.name |
| 153 | src/app/main.cpp:2528 | openCur | message | e.name |
| 154 | src/app/main.cpp:2574 | openFreshDrivePanel | message | "Google Drive" |
| 155 | src/app/main.cpp:2587 | logoutAll | message | "Google Drive" |
| 156 | src/app/main.cpp:2597 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 157 | src/app/main.cpp:2613 | removePickedFlow | message | "Tirar do aplicativo" |
| 158 | src/app/main.cpp:2618 | removePickedFlow | modal | "Tirar do aplicativo" |
| 159 | src/app/main.cpp:2622 | removePickedFlow | message | "Google Drive" |
| 160 | src/app/main.cpp:2671 | cloudMenu | modal | "Google Drive e conta" |
| 161 | src/app/main.cpp:2678 | cloudMenu | message | "Conta preservada" |
| 162 | src/app/main.cpp:2685 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 163 | src/app/main.cpp:2687 | cloudMenu | message | "Google Drive" |
| 164 | src/app/main.cpp:2692 | cloudMenu | modal | "Conectar" |
| 165 | src/app/main.cpp:2714 | cloudMenu | message | "Google Drive" |
| 166 | src/app/main.cpp:2717 | cloudMenu | modal | "Desconectar conta" |
| 167 | src/app/main.cpp:2720 | cloudMenu | modal | "Trocar de conta" |
| 168 | src/app/main.cpp:2725 | cloudMenu | modal | "Esquecer esta conta" |
| 169 | src/app/main.cpp:2727 | cloudMenu | message | "Google Drive" |
| 170 | src/app/main.cpp:2736 | goToPath | message | "Pasta não encontrada" |
| 171 | src/app/main.cpp:2751 | clearFavorites | modal | "Limpar favoritos" |
| 172 | src/app/main.cpp:2756 | clearFavorites | message | "Favoritos preservados" |
| 173 | src/app/main.cpp:2762 | clearFavorites | message | "Favoritos preservados" |
| 174 | src/app/main.cpp:2768 | clearFavorites | message | "Favoritos" |
| 175 | src/app/main.cpp:2774 | favoritesList | message | "Favoritos" |
| 176 | src/app/main.cpp:2778 | favoritesList | modal | "Favoritos" |
| 177 | src/app/main.cpp:2786 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 178 | src/app/main.cpp:2799 | historyList | message | "Pastas recentes" |
| 179 | src/app/main.cpp:2805 | historyList | modal | "Pastas recentes" |
| 180 | src/app/main.cpp:2812 | historyList | modal | "Limpar o histórico" |
| 181 | src/app/main.cpp:2831 | favMenu | modal | "Favoritos e histórico" |
| 182 | src/app/main.cpp:2838 | favMenu | message | "Favoritos" |
| 183 | src/app/main.cpp:2842 | favMenu | message | "Favoritos" |
| 184 | src/app/main.cpp:2847 | favMenu | message | "Favoritos" |
| 185 | src/app/main.cpp:2865 | sortMenu | modal | "Ordenar e buscar" |
| 186 | src/app/main.cpp:2891 | sortMenu | message | "Diagnóstico de tamanhos" |
| 187 | src/app/main.cpp:2913 | selectionMenu | modal | "Opções de seleção" |
| 188 | src/app/main.cpp:2954 | enqueueTransfer | message | "Fila local" |
| 189 | src/app/main.cpp:2961 | enqueueTransfer | message | "Fila local" |
| 190 | src/app/main.cpp:2965 | enqueueTransfer | message | "Fila" |
| 191 | src/app/main.cpp:2967 | enqueueTransfer | message | "Fila" |
| 192 | src/app/main.cpp:2970 | enqueueTransfer | message | "Fila cheia" |
| 193 | src/app/main.cpp:2978 | enqueueTransfer | message | "Adicionado à fila" |
| 194 | src/app/main.cpp:2982 | runTransferQueue | message | "Fila vazia" |
| 195 | src/app/main.cpp:3011 | runTransferQueue | message | "Fila interrompida" |
| 196 | src/app/main.cpp:3013 | runTransferQueue | message | "Fila concluída" |
| 197 | src/app/main.cpp:3023 | transferQueueMenu | modal | "Fila de transferências" |
| 198 | src/app/main.cpp:3037 | transferQueueMenu | message | "Fila vazia" |
| 199 | src/app/main.cpp:3046 | transferQueueMenu | modal | "Tarefas pendentes" |
| 200 | src/app/main.cpp:3049 | transferQueueMenu | modal | "Limpar fila" |
| 201 | src/app/main.cpp:3052 | transferQueueMenu | message | "Fila limpa" |
| 202 | src/app/main.cpp:3059 | networkDiagnostic | message | "Diagnóstico de rede" |
| 203 | src/app/main.cpp:3061 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 204 | src/app/main.cpp:3072 | wifiMenu | modal | "Servidor FTP" |
| 205 | src/app/main.cpp:3083 | wifiMenu | modal | "Autorizar FTP" |
| 206 | src/app/main.cpp:3090 | wifiMenu | message | "FTP indisponível" |
| 207 | src/app/main.cpp:3095 | wifiMenu | modal | "Servidor FTP ativo" |
| 208 | src/app/main.cpp:3101 | wifiMenu | modal | "Parar servidor FTP" |
| 209 | src/app/main.cpp:3121 | downloadsMenu | message | "Downloads do Drive" |
| 210 | src/app/main.cpp:3129 | downloadsMenu | message | "Downloads do Drive" |
| 211 | src/app/main.cpp:3138 | downloadsMenu | modal | "Downloads do Drive" |
| 212 | src/app/main.cpp:3147 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 213 | src/app/main.cpp:3152 | downloadsMenu | modal | "Download do Google Drive" |
| 214 | src/app/main.cpp:3177 | downloadsMenu | message | "Downloads do Drive" |
| 215 | src/app/main.cpp:3181 | downloadsMenu | message | "Downloads do Drive" |
| 216 | src/app/main.cpp:3234 | logsMenu | modal | "Migração e logs" |
| 217 | src/app/main.cpp:3240 | logsMenu | message | "Detalhes técnicos" |
| 218 | src/app/main.cpp:3246 | logsMenu | message | "Verificação adiada" |
| 219 | src/app/main.cpp:3270 | logsMenu | message | "Verificação da migração" |
| 220 | src/app/main.cpp:3274 | executablePath | message | "Caminho do NRO em execução" |
| 221 | src/app/main.cpp:3278 | buildMenu | modal | "Versão e diagnósticos" |
| 222 | src/app/main.cpp:3288 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 223 | src/app/main.cpp:3294 | buildMenu | message | "Cópias do aplicativo" |
| 224 | src/app/main.cpp:3306 | buildMenu | modal | "Cópias do aplicativo" |
| 225 | src/app/main.cpp:3318 | buildMenu | message | "Metadados da cópia" |
| 226 | src/app/main.cpp:3364 | performUpdateAction | message | "Consulta não executada" |
| 227 | src/app/main.cpp:3370 | performUpdateAction | modal | "Verificar atualizações" |
| 228 | src/app/main.cpp:3380 | performUpdateAction | message | "Notas da versão" |
| 229 | src/app/main.cpp:3382 | performUpdateAction | modal | "Baixar atualização" |
| 230 | src/app/main.cpp:3386 | performUpdateAction | message | "Atualizações" |
| 231 | src/app/main.cpp:3393 | performUpdateAction | message | "Instalação bloqueada" |
| 232 | src/app/main.cpp:3396 | performUpdateAction | message | "Atualizações" |
| 233 | src/app/main.cpp:3398 | performUpdateAction | message | "Canal diferente" |
| 234 | src/app/main.cpp:3399 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 235 | src/app/main.cpp:3406 | performUpdateAction | message | "Auxiliar inválido" |
| 236 | src/app/main.cpp:3420 | performUpdateAction | message | "Rollback" |
| 237 | src/app/main.cpp:3429 | performUpdateAction | message | "Atualizações" |
| 238 | src/app/main.cpp:3431 | performUpdateAction | modal | "Canal de atualização" |
| 239 | src/app/main.cpp:3437 | performUpdateAction | message | "Atualizações" |
| 240 | src/app/main.cpp:3447 | updatesMenu | modal | "Atualizações" |
| 241 | src/app/main.cpp:3465 | updatesMenu | message | "Informações técnicas" |
| 242 | src/app/main.cpp:3469 | updatesMenu | modal | "Download e instalação" |
| 243 | src/app/main.cpp:3543 | installJobs | modal | "Instalar jogo" |
| 244 | src/app/main.cpp:3593 | installJobs | modal | "Assinatura não confere" |
| 245 | src/app/main.cpp:3658 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 246 | src/app/main.cpp:3694 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 247 | src/app/main.cpp:3697 | downloadLinkToCard | message | "Link não aceito" |
| 248 | src/app/main.cpp:3706 | downloadLinkToCard | message | "Arquivo já existe" |
| 249 | src/app/main.cpp:3716 | downloadLinkToCard | message | "Download diferente" |
| 250 | src/app/main.cpp:3720 | downloadLinkToCard | modal | "Continuar download" |
| 251 | src/app/main.cpp:3728 | downloadLinkToCard | message | "Espaço insuficiente" |
| 252 | src/app/main.cpp:3734 | downloadLinkToCard | message | "Erro" |
| 253 | src/app/main.cpp:3744 | downloadLinkToCard | message | "Erro" |
| 254 | src/app/main.cpp:3748 | downloadLinkToCard | message | "Erro" |
| 255 | src/app/main.cpp:3800 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3806 | downloadLinkToCard | message | "Download concluído" |
| 257 | src/app/main.cpp:3814 | downloadLinkToCard | message | "Download pausado" |
| 258 | src/app/main.cpp:3815 | downloadLinkToCard | message | "Download interrompido" |
| 259 | src/app/main.cpp:3824 | installFromLink | message | "Link inválido" |
| 260 | src/app/main.cpp:3828 | installFromLink | modal | "Instalar jogo por link" |
| 261 | src/app/main.cpp:3834 | installFromLink | message | "Só baixar" |
| 262 | src/app/main.cpp:3853 | installWait | showBusy | {title, status, ""} |
| 263 | src/app/main.cpp:3861 | pickGames | modal | title |
| 264 | src/app/main.cpp:3869 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 265 | src/app/main.cpp:3882 | installFromLocalNetwork | message | "Rede local" |
| 266 | src/app/main.cpp:3887 | installFromLocalNetwork | message | "Endereço inválido" |
| 267 | src/app/main.cpp:3888 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 268 | src/app/main.cpp:3889 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3914 | installFromUsbCable | message | "Cabo USB" |
| 270 | src/app/main.cpp:3959 | queueJobs | message | "Fila de instalação" |
| 271 | src/app/main.cpp:3990 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 272 | src/app/main.cpp:3999 | installOrQueue | modal | "Instalar jogo" |
| 273 | src/app/main.cpp:4042 | installQueueMenu | modal | "Fila de instalação" |
| 274 | src/app/main.cpp:4046 | installQueueMenu | modal | "Esvaziar a fila" |
| 275 | src/app/main.cpp:4060 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 276 | src/app/main.cpp:4074 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 277 | src/app/main.cpp:4077 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 278 | src/app/main.cpp:4078 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 279 | src/app/main.cpp:4130 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4133 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 281 | src/app/main.cpp:4151 | installFromUsbDrive | message | "HD ou pendrive" |
| 282 | src/app/main.cpp:4156 | installFromUsbDrive | modal | "HD ou pendrive" |
| 283 | src/app/main.cpp:4182 | installFromUsbDrive | modal | drives\[which\].label |
| 284 | src/app/main.cpp:4227 | installFromPhoneBrowser | message | "Navegador do celular" |
| 285 | src/app/main.cpp:4230 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 286 | src/app/main.cpp:4258 | moveInstalledGame | message | "Mover jogo" |
| 287 | src/app/main.cpp:4261 | moveInstalledGame | modal | "Mover jogo" |
| 288 | src/app/main.cpp:4286 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 289 | src/app/main.cpp:4292 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 290 | src/app/main.cpp:4295 | installedGamesMenu | message | "Jogos instalados" |
| 291 | src/app/main.cpp:4308 | std::sort | message | "Jogos instalados" |
| 292 | src/app/main.cpp:4309 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 293 | src/app/main.cpp:4316 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 294 | src/app/main.cpp:4332 | std::sort | modal | "Jogo instalado" |
| 295 | src/app/main.cpp:4335 | std::sort | modal | "Desinstalar jogo" |
| 296 | src/app/main.cpp:4338 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 297 | src/app/main.cpp:4342 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 298 | src/app/main.cpp:4387 | backupSaveToCard | message | "Backup do save" |
| 299 | src/app/main.cpp:4395 | backupSaveToCard | message | "Backup do save" |
| 300 | src/app/main.cpp:4396 | backupSaveToCard | message | "Backup do save" |
| 301 | src/app/main.cpp:4402 | restoreSaveFrom | modal | "Restaurar save" |
| 302 | src/app/main.cpp:4409 | restoreSaveFrom | message | "Restaurar save" |
| 303 | src/app/main.cpp:4428 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 304 | src/app/main.cpp:4438 | driveSavesFolder | message | "Google Drive" |
| 305 | src/app/main.cpp:4443 | driveSavesFolder | message | "Google Drive" |
| 306 | src/app/main.cpp:4474 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 307 | src/app/main.cpp:4481 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 308 | src/app/main.cpp:4483 | restoreFromDrive | message | "Google Drive" |
| 309 | src/app/main.cpp:4489 | std::sort | message | "Saves no Google Drive" |
| 310 | src/app/main.cpp:4492 | std::sort | modal | "Restaurar do Google Drive" |
| 311 | src/app/main.cpp:4517 | std::sort | message | "Google Drive" |
| 312 | src/app/main.cpp:4525 | saveActions | modal | "Save: " + gameName |
| 313 | src/app/main.cpp:4535 | saveActions | message | "Restaurar save" |
| 314 | src/app/main.cpp:4538 | saveActions | modal | "Restaurar do cartão" |
| 315 | src/app/main.cpp:4545 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 316 | src/app/main.cpp:4548 | savesMenuFiltered | message | "Saves" |
| 317 | src/app/main.cpp:4561 | std::sort | message | "Saves" |
| 318 | src/app/main.cpp:4567 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 319 | src/app/main.cpp:4580 | installMenu | modal | "Instalar jogos" |
| 320 | src/app/main.cpp:4595 | installMenu | message | "Atualizações e DLCs" |
| 321 | src/app/main.cpp:4622 | queueSelectedGames | message | "Fila de instalação" |
| 322 | src/app/main.cpp:4631 | installSelectedGames | message | "Instalar jogo" |
| 323 | src/app/main.cpp:4648 | extractSelectedZips | message | "ZIP" |
| 324 | src/app/main.cpp:4654 | extractSelectedZips | message | "ZIP" |
| 325 | src/app/main.cpp:4660 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 326 | src/app/main.cpp:4663 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 327 | src/app/main.cpp:4668 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4729 | ~Reset | modal | "Durante a operação" |
| 329 | src/app/main.cpp:4741 | ~Reset | message | "Operação em andamento" |
| 330 | src/app/main.cpp:4750 | ~Reset | message | "Operação em andamento" |
| 331 | src/app/main.cpp:4783 | freeSpaceMenu | modal | "Liberar espaço" |
| 332 | src/app/main.cpp:4789 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 333 | src/app/main.cpp:4796 | freeSpaceMenu | message | "Liberar espaço" |
| 334 | src/app/main.cpp:4806 | freeSpaceMenu | message | "Restos" |
| 335 | src/app/main.cpp:4815 | freeSpaceMenu | modal | "Apagar os restos?" |
| 336 | src/app/main.cpp:4822 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 337 | src/app/main.cpp:4833 | freeSpaceMenu | message | "Liberar espaço" |
| 338 | src/app/main.cpp:4857 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 339 | src/app/main.cpp:4896 | systemMenu | modal | "Sistema" |
| 340 | src/app/main.cpp:4923 | systemMenu | message | "Conferir jogos" |
| 341 | src/app/main.cpp:4974 | drawTiles | drawText | tiles\[i\].title |
| 342 | src/app/main.cpp:4980 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 343 | src/app/main.cpp:4995 | drawScreenHeader | drawText | title |
| 344 | src/app/main.cpp:4996 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 345 | src/app/main.cpp:5001 | drawScreenHeader | drawText | "microSD" |
| 346 | src/app/main.cpp:5002 | drawScreenHeader | drawText | t |
| 347 | src/app/main.cpp:5016 | drawCoffeeButton | drawText | kCoffee.label |
| 348 | src/app/main.cpp:5019 | drawCoffeeButton | drawText | "Y" |
| 349 | src/app/main.cpp:5097 | tileScreen | drawText | g_hint |
| 350 | src/app/main.cpp:5145 | phoneWait | modal | "Parar o envio?" |
| 351 | src/app/main.cpp:5168 | phoneWait | drawWrapped | fXS |
| 352 | src/app/main.cpp:5170 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 353 | src/app/main.cpp:5171 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 354 | src/app/main.cpp:5172 | phoneWait | drawText | "ou digite no navegador:" |
| 355 | src/app/main.cpp:5174 | phoneWait | drawText | status.address |
| 356 | src/app/main.cpp:5175 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 357 | src/app/main.cpp:5176 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 358 | src/app/main.cpp:5178 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 359 | src/app/main.cpp:5182 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 360 | src/app/main.cpp:5190 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 361 | src/app/main.cpp:5191 | phoneWait | drawText | "Último: " + status.received.back() |
| 362 | src/app/main.cpp:5193 | phoneWait | drawText | "Esperando o celular..." |
| 363 | src/app/main.cpp:5196 | phoneWait | drawText | "B  Concluir" |
| 364 | src/app/main.cpp:5219 | addFromPhone | message | "Adicionar do celular" |
| 365 | src/app/main.cpp:5232 | addFromPhone | message | "Arquivos recebidos" |
| 366 | src/app/main.cpp:5236 | addFromPhone | modal | "Arquivos recebidos" |
| 367 | src/app/main.cpp:5245 | addLinkUrl | message | "Link inválido" |
| 368 | src/app/main.cpp:5249 | addLinkUrl | modal | "Esse link é de um jogo" |
| 369 | src/app/main.cpp:5270 | addFromLink | modal | "Por link da internet" |
| 370 | src/app/main.cpp:5310 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 371 | src/app/main.cpp:5313 | addFilesWizard | message | "Apagar do cartão" |
| 372 | src/app/main.cpp:5329 | themeSaved | message | "Tema aplicado" |
| 373 | src/app/main.cpp:5331 | themeSaved | message | "Tema aplicado" |
| 374 | src/app/main.cpp:5377 | themePicker | drawText | "Tema" |
| 375 | src/app/main.cpp:5378 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 376 | src/app/main.cpp:5395 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 377 | src/app/main.cpp:5396 | themePicker | drawText | "em uso" |
| 378 | src/app/main.cpp:5414 | languagePicker | modal | "Idioma" |
| 379 | src/app/main.cpp:5491 | welcomeTour | drawText | pages\[page\].title |
| 380 | src/app/main.cpp:5492 | welcomeTour | drawWrapped | fM |
| 381 | src/app/main.cpp:5496 | welcomeTour | drawText | "Pular" |
| 382 | src/app/main.cpp:5498 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 383 | src/app/main.cpp:5510 | settingsMenu | modal | "Configurações" |
| 384 | src/app/main.cpp:5558 | homeScreen | message | "Operação em andamento" |
| 385 | src/app/main.cpp:5562 | homeScreen | message | "Operação em andamento" |
| 386 | src/app/main.cpp:5586 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 387 | src/app/main.cpp:5624 | clipCopy | message | "Movimentação protegida" |
| 388 | src/app/main.cpp:5711 | actionsMenu | modal | "Ações" |
| 389 | src/app/main.cpp:5720 | actionsMenu | modal | "Índice do microSD" |
| 390 | src/app/main.cpp:5736 | actionsMenu | message | "Seleção alterada" |
| 391 | src/app/main.cpp:5752 | actionsMenu | modal | "Compactar em ZIP" |
| 392 | src/app/main.cpp:5877 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 393 | src/app/main.cpp:5879 | initializeLocalUi | message | "Detalhes técnicos" |
| 394 | src/app/main.cpp:6017 | main | message | "Auxiliar nao iniciado" |
| 395 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 396 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 397 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 398 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 399 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 400 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 401 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 402 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 403 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 404 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 405 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 406 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 407 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 408 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 409 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 410 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 411 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 412 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 413 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 414 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 415 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 416 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 417 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 418 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 419 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 420 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 421 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 422 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 423 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 424 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 425 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 426 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 427 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 428 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 429 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 430 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 431 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 432 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 433 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 434 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 435 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 436 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 437 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 438 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 439 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 440 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 441 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 442 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 443 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 444 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 445 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 446 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 447 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 448 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 449 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 450 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 451 | src/ui/renderer.cpp:562 | drawWrapped | drawText | lines\[i\] |
| 452 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 453 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 454 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 455 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 456 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
