# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:485 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:486 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:492 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:494 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:503 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:510 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:512 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:532 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:539 | drawPane | drawText | db |
| 10 | src/app/main.cpp:542 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:544 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:561 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:562 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:568 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:588 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:591 | drawMain | drawText | t |
| 17 | src/app/main.cpp:602 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:605 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:791 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:803 | message | modal | title |
| 21 | src/app/main.cpp:829 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1008 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1029 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1089 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1108 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1113 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1182 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1203 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1207 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1215 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1238 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1243 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1248 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1250 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1279 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1280 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1282 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1284 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1287 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1288 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1291 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1295 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1300 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1311 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1315 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1321 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1350 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1351 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1354 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1355 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1357 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1359 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1363 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1365 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1376 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1378 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1390 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1429 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1563 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1566 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1573 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1589 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1600 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1602 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1608 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1627 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1632 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1633 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1675 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1683 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1690 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1712 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1723 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1725 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1727 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1729 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1731 | openLocalRar | message | "Destino já existe" |
| 78 | src/app/main.cpp:1733 | openLocalRar | message | "Erro ao gravar" |
| 79 | src/app/main.cpp:1735 | openLocalRar | message | "Erro ao extrair" |
| 80 | src/app/main.cpp:1805 | doProperties | message | title |
| 81 | src/app/main.cpp:1807 | doProperties | message | title |
| 82 | src/app/main.cpp:1819 | doProperties | message | "Cálculo não concluído" |
| 83 | src/app/main.cpp:1823 | doProperties | message | title |
| 84 | src/app/main.cpp:1828 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 85 | src/app/main.cpp:1835 | doSpaceAnalyzer | message | "Índice não concluído" |
| 86 | src/app/main.cpp:1841 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1845 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1849 | doSpaceAnalyzer | message | "Erro" |
| 89 | src/app/main.cpp:1852 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 90 | src/app/main.cpp:1860 | std::sort | modal | "Maiores itens" |
| 91 | src/app/main.cpp:1877 | doCopyMove | message | "Aviso" |
| 92 | src/app/main.cpp:1881 | doCopyMove | message | "Movimentação protegida" |
| 93 | src/app/main.cpp:1885 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1902 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 95 | src/app/main.cpp:1909 | doCopyMove | message | "Google Drive" |
| 96 | src/app/main.cpp:1924 | doCopyMove | message | "Cancelado" |
| 97 | src/app/main.cpp:1989 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:1993 | doCopyMove | message | "Atenção" |
| 99 | src/app/main.cpp:1995 | doCopyMove | message | "Concluído" |
| 100 | src/app/main.cpp:2020 | doDelete | modal | "Apagar" |
| 101 | src/app/main.cpp:2021 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 102 | src/app/main.cpp:2026 | doDelete | message | "Atenção" |
| 103 | src/app/main.cpp:2029 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2032 | doDelete | modal | "Pasta importante" |
| 105 | src/app/main.cpp:2043 | doDelete | message | "Exclusão incompleta" |
| 106 | src/app/main.cpp:2056 | doRename | message | "Nome inválido" |
| 107 | src/app/main.cpp:2059 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 108 | src/app/main.cpp:2060 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:2062 | doRename | message | "Já existe" |
| 110 | src/app/main.cpp:2064 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2078 | doMkdir | message | "Nome inválido" |
| 112 | src/app/main.cpp:2080 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 113 | src/app/main.cpp:2082 | doMkdir | message | "Erro" |
| 114 | src/app/main.cpp:2084 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2098 | launchNro | message | "Não disponível" |
| 116 | src/app/main.cpp:2106 | launchNro | message | "Não foi possível abrir" |
| 117 | src/app/main.cpp:2120 | installNroFromSd | message | "Nome inválido" |
| 118 | src/app/main.cpp:2124 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 119 | src/app/main.cpp:2150 | installNroFromSd | drawProgressOverlay |  |
| 120 | src/app/main.cpp:2160 | installNroFromSd | message | "Homebrew instalado" |
| 121 | src/app/main.cpp:2165 | installNroFromSd | message | "Instalação cancelada" |
| 122 | src/app/main.cpp:2167 | installNroFromSd | message | "Nome em uso" |
| 123 | src/app/main.cpp:2169 | installNroFromSd | message | "NRO inválido" |
| 124 | src/app/main.cpp:2172 | installNroFromSd | message | "Falha de leitura" |
| 125 | src/app/main.cpp:2174 | installNroFromSd | message | "Não foi possível instalar" |
| 126 | src/app/main.cpp:2185 | openCur | message | "Limite da navegação" |
| 127 | src/app/main.cpp:2201 | openCur | modal | "Arquivo ZIP" |
| 128 | src/app/main.cpp:2205 | openCur | message | "ZIP" |
| 129 | src/app/main.cpp:2214 | openCur | modal | "Homebrew (.nro)" |
| 130 | src/app/main.cpp:2220 | openCur | message | e.name |
| 131 | src/app/main.cpp:2222 | openCur | message | e.name |
| 132 | src/app/main.cpp:2268 | openFreshDrivePanel | message | "Google Drive" |
| 133 | src/app/main.cpp:2281 | logoutAll | message | "Google Drive" |
| 134 | src/app/main.cpp:2291 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 135 | src/app/main.cpp:2343 | cloudMenu | modal | "Google Drive e conta" |
| 136 | src/app/main.cpp:2350 | cloudMenu | message | "Conta preservada" |
| 137 | src/app/main.cpp:2357 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 138 | src/app/main.cpp:2359 | cloudMenu | message | "Google Drive" |
| 139 | src/app/main.cpp:2364 | cloudMenu | modal | "Conectar" |
| 140 | src/app/main.cpp:2383 | cloudMenu | modal | "Remover da lista de liberados" |
| 141 | src/app/main.cpp:2389 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2397 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2400 | cloudMenu | modal | "Desconectar conta" |
| 144 | src/app/main.cpp:2403 | cloudMenu | modal | "Trocar de conta" |
| 145 | src/app/main.cpp:2408 | cloudMenu | modal | "Esquecer esta conta" |
| 146 | src/app/main.cpp:2410 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2419 | goToPath | message | "Pasta não encontrada" |
| 148 | src/app/main.cpp:2434 | clearFavorites | modal | "Limpar favoritos" |
| 149 | src/app/main.cpp:2439 | clearFavorites | message | "Favoritos preservados" |
| 150 | src/app/main.cpp:2445 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2451 | clearFavorites | message | "Favoritos" |
| 152 | src/app/main.cpp:2457 | favoritesList | message | "Favoritos" |
| 153 | src/app/main.cpp:2461 | favoritesList | modal | "Favoritos" |
| 154 | src/app/main.cpp:2465 | favoritesList | modal | baseName(g_favs\[r\]) |
| 155 | src/app/main.cpp:2478 | historyList | message | "Pastas recentes" |
| 156 | src/app/main.cpp:2483 | historyList | modal | "Pastas recentes" |
| 157 | src/app/main.cpp:2490 | historyList | modal | "Limpar o histórico" |
| 158 | src/app/main.cpp:2509 | favMenu | modal | "Favoritos e histórico" |
| 159 | src/app/main.cpp:2516 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2520 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2525 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2543 | sortMenu | modal | "Ordenar e buscar" |
| 163 | src/app/main.cpp:2569 | sortMenu | message | "Diagnóstico de tamanhos" |
| 164 | src/app/main.cpp:2591 | selectionMenu | modal | "Opções de seleção" |
| 165 | src/app/main.cpp:2634 | enqueueTransfer | message | "Fila local" |
| 166 | src/app/main.cpp:2638 | enqueueTransfer | message | "Fila" |
| 167 | src/app/main.cpp:2640 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2643 | enqueueTransfer | message | "Fila cheia" |
| 169 | src/app/main.cpp:2651 | enqueueTransfer | message | "Adicionado à fila" |
| 170 | src/app/main.cpp:2655 | runTransferQueue | message | "Fila vazia" |
| 171 | src/app/main.cpp:2684 | runTransferQueue | message | "Fila interrompida" |
| 172 | src/app/main.cpp:2686 | runTransferQueue | message | "Fila concluída" |
| 173 | src/app/main.cpp:2696 | transferQueueMenu | modal | "Fila de transferências" |
| 174 | src/app/main.cpp:2710 | transferQueueMenu | message | "Fila vazia" |
| 175 | src/app/main.cpp:2719 | transferQueueMenu | modal | "Tarefas pendentes" |
| 176 | src/app/main.cpp:2722 | transferQueueMenu | modal | "Limpar fila" |
| 177 | src/app/main.cpp:2725 | transferQueueMenu | message | "Fila limpa" |
| 178 | src/app/main.cpp:2732 | networkDiagnostic | message | "Diagnóstico de rede" |
| 179 | src/app/main.cpp:2734 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 180 | src/app/main.cpp:2745 | wifiMenu | modal | "Servidor FTP" |
| 181 | src/app/main.cpp:2756 | wifiMenu | modal | "Autorizar FTP" |
| 182 | src/app/main.cpp:2763 | wifiMenu | message | "FTP indisponível" |
| 183 | src/app/main.cpp:2768 | wifiMenu | modal | "Servidor FTP ativo" |
| 184 | src/app/main.cpp:2774 | wifiMenu | modal | "Parar servidor FTP" |
| 185 | src/app/main.cpp:2794 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2802 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2811 | downloadsMenu | modal | "Downloads do Drive" |
| 188 | src/app/main.cpp:2820 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 189 | src/app/main.cpp:2825 | downloadsMenu | modal | "Download do Google Drive" |
| 190 | src/app/main.cpp:2850 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2854 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2907 | logsMenu | modal | "Migração e logs" |
| 193 | src/app/main.cpp:2913 | logsMenu | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2919 | logsMenu | message | "Verificação adiada" |
| 195 | src/app/main.cpp:2943 | logsMenu | message | "Verificação da migração" |
| 196 | src/app/main.cpp:2947 | executablePath | message | "Caminho do NRO em execução" |
| 197 | src/app/main.cpp:2951 | buildMenu | modal | "Versão e diagnósticos" |
| 198 | src/app/main.cpp:2961 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 199 | src/app/main.cpp:2967 | buildMenu | message | "Cópias do aplicativo" |
| 200 | src/app/main.cpp:2979 | buildMenu | modal | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:2991 | buildMenu | message | "Metadados da cópia" |
| 202 | src/app/main.cpp:3037 | performUpdateAction | message | "Consulta não executada" |
| 203 | src/app/main.cpp:3043 | performUpdateAction | modal | "Verificar atualizações" |
| 204 | src/app/main.cpp:3053 | performUpdateAction | message | "Notas da versão" |
| 205 | src/app/main.cpp:3055 | performUpdateAction | modal | "Baixar atualização" |
| 206 | src/app/main.cpp:3059 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:3066 | performUpdateAction | message | "Instalação bloqueada" |
| 208 | src/app/main.cpp:3069 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:3071 | performUpdateAction | message | "Canal diferente" |
| 210 | src/app/main.cpp:3072 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 211 | src/app/main.cpp:3079 | performUpdateAction | message | "Auxiliar inválido" |
| 212 | src/app/main.cpp:3093 | performUpdateAction | message | "Rollback" |
| 213 | src/app/main.cpp:3102 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:3104 | performUpdateAction | modal | "Canal de atualização" |
| 215 | src/app/main.cpp:3110 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:3120 | updatesMenu | modal | "Atualizações" |
| 217 | src/app/main.cpp:3138 | updatesMenu | message | "Informações técnicas" |
| 218 | src/app/main.cpp:3142 | updatesMenu | modal | "Download e instalação" |
| 219 | src/app/main.cpp:3168 | extractSelectedZips | message | "ZIP" |
| 220 | src/app/main.cpp:3174 | extractSelectedZips | message | "ZIP" |
| 221 | src/app/main.cpp:3179 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 222 | src/app/main.cpp:3184 | extractSelectedZips | message | "ZIP" |
| 223 | src/app/main.cpp:3208 | filesAndFoldersMenu | modal | "Painel atual" |
| 224 | src/app/main.cpp:3219 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 225 | src/app/main.cpp:3223 | filesAndFoldersMenu | message | "Pasta atual" |
| 226 | src/app/main.cpp:3238 | transfersMenu | modal | "Transferências" |
| 227 | src/app/main.cpp:3292 | ~Reset | modal | "Conexões" |
| 228 | src/app/main.cpp:3303 | ~Reset | message | "Operação em andamento" |
| 229 | src/app/main.cpp:3316 | organizationMenu | modal | "Organização" |
| 230 | src/app/main.cpp:3352 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 231 | src/app/main.cpp:3364 | systemMenu | modal | "Sistema" |
| 232 | src/app/main.cpp:3388 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 233 | src/app/main.cpp:3464 | actionsMenu | modal | "Ações" |
| 234 | src/app/main.cpp:3467 | actionsMenu | modal | "Índice do microSD" |
| 235 | src/app/main.cpp:3483 | actionsMenu | message | "Seleção alterada" |
| 236 | src/app/main.cpp:3499 | actionsMenu | modal | "Compactar em ZIP" |
| 237 | src/app/main.cpp:3616 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 238 | src/app/main.cpp:3618 | initializeLocalUi | message | "Detalhes técnicos" |
| 239 | src/app/main.cpp:3702 | main | message | "Auxiliar nao iniciado" |
| 240 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 241 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 242 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 243 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 244 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 245 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 246 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 247 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 248 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 249 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 250 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 251 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 252 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 253 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 254 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 255 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 256 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 257 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 258 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 259 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 260 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 261 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 262 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 263 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 264 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 265 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 266 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 267 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 268 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 269 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 270 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 271 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 272 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 273 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 274 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 275 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 276 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 277 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 278 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 279 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 280 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 281 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 282 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 283 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 284 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 285 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 286 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 287 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 288 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 289 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 290 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
