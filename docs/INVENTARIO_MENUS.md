# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:487 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:488 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:494 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:496 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:505 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:512 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:514 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:534 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:541 | drawPane | drawText | db |
| 10 | src/app/main.cpp:544 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:546 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:563 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:564 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:570 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:590 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:593 | drawMain | drawText | t |
| 17 | src/app/main.cpp:604 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:607 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:793 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:805 | message | modal | title |
| 21 | src/app/main.cpp:831 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1010 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1031 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1091 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1110 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1115 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1184 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1205 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1209 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1217 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1240 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1245 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1250 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1252 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1281 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1282 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1284 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1286 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1289 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1290 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1293 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1297 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1302 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1313 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1317 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1323 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1352 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1353 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1356 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1357 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1359 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1361 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1365 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1367 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1378 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1380 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1392 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1431 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1565 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1568 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1575 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1591 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1602 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1604 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1610 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1629 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1634 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1635 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1677 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1685 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1692 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1714 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1725 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1727 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1729 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1731 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1733 | openLocalRar | message | "Destino já existe" |
| 78 | src/app/main.cpp:1735 | openLocalRar | message | "Erro ao gravar" |
| 79 | src/app/main.cpp:1737 | openLocalRar | message | "Erro ao extrair" |
| 80 | src/app/main.cpp:1807 | doProperties | message | title |
| 81 | src/app/main.cpp:1809 | doProperties | message | title |
| 82 | src/app/main.cpp:1821 | doProperties | message | "Cálculo não concluído" |
| 83 | src/app/main.cpp:1825 | doProperties | message | title |
| 84 | src/app/main.cpp:1830 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 85 | src/app/main.cpp:1837 | doSpaceAnalyzer | message | "Índice não concluído" |
| 86 | src/app/main.cpp:1843 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1847 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1851 | doSpaceAnalyzer | message | "Erro" |
| 89 | src/app/main.cpp:1854 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 90 | src/app/main.cpp:1862 | std::sort | modal | "Maiores itens" |
| 91 | src/app/main.cpp:1879 | doCopyMove | message | "Aviso" |
| 92 | src/app/main.cpp:1883 | doCopyMove | message | "Movimentação protegida" |
| 93 | src/app/main.cpp:1887 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1904 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 95 | src/app/main.cpp:1911 | doCopyMove | message | "Google Drive" |
| 96 | src/app/main.cpp:1926 | doCopyMove | message | "Cancelado" |
| 97 | src/app/main.cpp:1991 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:1995 | doCopyMove | message | "Atenção" |
| 99 | src/app/main.cpp:1997 | doCopyMove | message | "Concluído" |
| 100 | src/app/main.cpp:2022 | doDelete | modal | "Apagar" |
| 101 | src/app/main.cpp:2023 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 102 | src/app/main.cpp:2028 | doDelete | message | "Atenção" |
| 103 | src/app/main.cpp:2031 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2034 | doDelete | modal | "Pasta importante" |
| 105 | src/app/main.cpp:2045 | doDelete | message | "Exclusão incompleta" |
| 106 | src/app/main.cpp:2058 | doRename | message | "Nome inválido" |
| 107 | src/app/main.cpp:2061 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 108 | src/app/main.cpp:2062 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:2064 | doRename | message | "Já existe" |
| 110 | src/app/main.cpp:2066 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2080 | doMkdir | message | "Nome inválido" |
| 112 | src/app/main.cpp:2082 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 113 | src/app/main.cpp:2084 | doMkdir | message | "Erro" |
| 114 | src/app/main.cpp:2086 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2100 | launchNro | message | "Não disponível" |
| 116 | src/app/main.cpp:2108 | launchNro | message | "Não foi possível abrir" |
| 117 | src/app/main.cpp:2122 | installNroFromSd | message | "Nome inválido" |
| 118 | src/app/main.cpp:2126 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 119 | src/app/main.cpp:2152 | installNroFromSd | drawProgressOverlay |  |
| 120 | src/app/main.cpp:2162 | installNroFromSd | message | "Homebrew instalado" |
| 121 | src/app/main.cpp:2167 | installNroFromSd | message | "Instalação cancelada" |
| 122 | src/app/main.cpp:2169 | installNroFromSd | message | "Nome em uso" |
| 123 | src/app/main.cpp:2171 | installNroFromSd | message | "NRO inválido" |
| 124 | src/app/main.cpp:2174 | installNroFromSd | message | "Falha de leitura" |
| 125 | src/app/main.cpp:2176 | installNroFromSd | message | "Não foi possível instalar" |
| 126 | src/app/main.cpp:2187 | openCur | message | "Limite da navegação" |
| 127 | src/app/main.cpp:2203 | openCur | modal | "Arquivo ZIP" |
| 128 | src/app/main.cpp:2207 | openCur | message | "ZIP" |
| 129 | src/app/main.cpp:2218 | openCur | modal | "Homebrew (.nro)" |
| 130 | src/app/main.cpp:2224 | openCur | message | e.name |
| 131 | src/app/main.cpp:2226 | openCur | message | e.name |
| 132 | src/app/main.cpp:2272 | openFreshDrivePanel | message | "Google Drive" |
| 133 | src/app/main.cpp:2285 | logoutAll | message | "Google Drive" |
| 134 | src/app/main.cpp:2295 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 135 | src/app/main.cpp:2347 | cloudMenu | modal | "Google Drive e conta" |
| 136 | src/app/main.cpp:2354 | cloudMenu | message | "Conta preservada" |
| 137 | src/app/main.cpp:2361 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 138 | src/app/main.cpp:2363 | cloudMenu | message | "Google Drive" |
| 139 | src/app/main.cpp:2368 | cloudMenu | modal | "Conectar" |
| 140 | src/app/main.cpp:2387 | cloudMenu | modal | "Remover da lista de liberados" |
| 141 | src/app/main.cpp:2393 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2401 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2404 | cloudMenu | modal | "Desconectar conta" |
| 144 | src/app/main.cpp:2407 | cloudMenu | modal | "Trocar de conta" |
| 145 | src/app/main.cpp:2412 | cloudMenu | modal | "Esquecer esta conta" |
| 146 | src/app/main.cpp:2414 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2423 | goToPath | message | "Pasta não encontrada" |
| 148 | src/app/main.cpp:2438 | clearFavorites | modal | "Limpar favoritos" |
| 149 | src/app/main.cpp:2443 | clearFavorites | message | "Favoritos preservados" |
| 150 | src/app/main.cpp:2449 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2455 | clearFavorites | message | "Favoritos" |
| 152 | src/app/main.cpp:2461 | favoritesList | message | "Favoritos" |
| 153 | src/app/main.cpp:2465 | favoritesList | modal | "Favoritos" |
| 154 | src/app/main.cpp:2469 | favoritesList | modal | baseName(g_favs\[r\]) |
| 155 | src/app/main.cpp:2482 | historyList | message | "Pastas recentes" |
| 156 | src/app/main.cpp:2487 | historyList | modal | "Pastas recentes" |
| 157 | src/app/main.cpp:2494 | historyList | modal | "Limpar o histórico" |
| 158 | src/app/main.cpp:2513 | favMenu | modal | "Favoritos e histórico" |
| 159 | src/app/main.cpp:2520 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2524 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2529 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2547 | sortMenu | modal | "Ordenar e buscar" |
| 163 | src/app/main.cpp:2573 | sortMenu | message | "Diagnóstico de tamanhos" |
| 164 | src/app/main.cpp:2595 | selectionMenu | modal | "Opções de seleção" |
| 165 | src/app/main.cpp:2638 | enqueueTransfer | message | "Fila local" |
| 166 | src/app/main.cpp:2642 | enqueueTransfer | message | "Fila" |
| 167 | src/app/main.cpp:2644 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2647 | enqueueTransfer | message | "Fila cheia" |
| 169 | src/app/main.cpp:2655 | enqueueTransfer | message | "Adicionado à fila" |
| 170 | src/app/main.cpp:2659 | runTransferQueue | message | "Fila vazia" |
| 171 | src/app/main.cpp:2688 | runTransferQueue | message | "Fila interrompida" |
| 172 | src/app/main.cpp:2690 | runTransferQueue | message | "Fila concluída" |
| 173 | src/app/main.cpp:2700 | transferQueueMenu | modal | "Fila de transferências" |
| 174 | src/app/main.cpp:2714 | transferQueueMenu | message | "Fila vazia" |
| 175 | src/app/main.cpp:2723 | transferQueueMenu | modal | "Tarefas pendentes" |
| 176 | src/app/main.cpp:2726 | transferQueueMenu | modal | "Limpar fila" |
| 177 | src/app/main.cpp:2729 | transferQueueMenu | message | "Fila limpa" |
| 178 | src/app/main.cpp:2736 | networkDiagnostic | message | "Diagnóstico de rede" |
| 179 | src/app/main.cpp:2738 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 180 | src/app/main.cpp:2749 | wifiMenu | modal | "Servidor FTP" |
| 181 | src/app/main.cpp:2760 | wifiMenu | modal | "Autorizar FTP" |
| 182 | src/app/main.cpp:2767 | wifiMenu | message | "FTP indisponível" |
| 183 | src/app/main.cpp:2772 | wifiMenu | modal | "Servidor FTP ativo" |
| 184 | src/app/main.cpp:2778 | wifiMenu | modal | "Parar servidor FTP" |
| 185 | src/app/main.cpp:2798 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2806 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2815 | downloadsMenu | modal | "Downloads do Drive" |
| 188 | src/app/main.cpp:2824 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 189 | src/app/main.cpp:2829 | downloadsMenu | modal | "Download do Google Drive" |
| 190 | src/app/main.cpp:2854 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2858 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2911 | logsMenu | modal | "Migração e logs" |
| 193 | src/app/main.cpp:2917 | logsMenu | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2923 | logsMenu | message | "Verificação adiada" |
| 195 | src/app/main.cpp:2947 | logsMenu | message | "Verificação da migração" |
| 196 | src/app/main.cpp:2951 | executablePath | message | "Caminho do NRO em execução" |
| 197 | src/app/main.cpp:2955 | buildMenu | modal | "Versão e diagnósticos" |
| 198 | src/app/main.cpp:2965 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 199 | src/app/main.cpp:2971 | buildMenu | message | "Cópias do aplicativo" |
| 200 | src/app/main.cpp:2983 | buildMenu | modal | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:2995 | buildMenu | message | "Metadados da cópia" |
| 202 | src/app/main.cpp:3041 | performUpdateAction | message | "Consulta não executada" |
| 203 | src/app/main.cpp:3047 | performUpdateAction | modal | "Verificar atualizações" |
| 204 | src/app/main.cpp:3057 | performUpdateAction | message | "Notas da versão" |
| 205 | src/app/main.cpp:3059 | performUpdateAction | modal | "Baixar atualização" |
| 206 | src/app/main.cpp:3063 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:3070 | performUpdateAction | message | "Instalação bloqueada" |
| 208 | src/app/main.cpp:3073 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:3075 | performUpdateAction | message | "Canal diferente" |
| 210 | src/app/main.cpp:3076 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 211 | src/app/main.cpp:3083 | performUpdateAction | message | "Auxiliar inválido" |
| 212 | src/app/main.cpp:3097 | performUpdateAction | message | "Rollback" |
| 213 | src/app/main.cpp:3106 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:3108 | performUpdateAction | modal | "Canal de atualização" |
| 215 | src/app/main.cpp:3114 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:3124 | updatesMenu | modal | "Atualizações" |
| 217 | src/app/main.cpp:3142 | updatesMenu | message | "Informações técnicas" |
| 218 | src/app/main.cpp:3146 | updatesMenu | modal | "Download e instalação" |
| 219 | src/app/main.cpp:3182 | installGames | modal | "Instalar jogo" |
| 220 | src/app/main.cpp:3217 | installGames | modal | "Assinatura não confere" |
| 221 | src/app/main.cpp:3246 | installGames | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 222 | src/app/main.cpp:3252 | installSelectedGames | message | "Instalar jogo" |
| 223 | src/app/main.cpp:3256 | installSelectedGames | message | "Instalar jogo" |
| 224 | src/app/main.cpp:3266 | extractSelectedZips | message | "ZIP" |
| 225 | src/app/main.cpp:3272 | extractSelectedZips | message | "ZIP" |
| 226 | src/app/main.cpp:3277 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 227 | src/app/main.cpp:3282 | extractSelectedZips | message | "ZIP" |
| 228 | src/app/main.cpp:3307 | filesAndFoldersMenu | modal | "Painel atual" |
| 229 | src/app/main.cpp:3318 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 230 | src/app/main.cpp:3322 | filesAndFoldersMenu | message | "Pasta atual" |
| 231 | src/app/main.cpp:3337 | transfersMenu | modal | "Transferências" |
| 232 | src/app/main.cpp:3391 | ~Reset | modal | "Conexões" |
| 233 | src/app/main.cpp:3402 | ~Reset | message | "Operação em andamento" |
| 234 | src/app/main.cpp:3415 | organizationMenu | modal | "Organização" |
| 235 | src/app/main.cpp:3451 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 236 | src/app/main.cpp:3463 | systemMenu | modal | "Sistema" |
| 237 | src/app/main.cpp:3487 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 238 | src/app/main.cpp:3567 | actionsMenu | modal | "Ações" |
| 239 | src/app/main.cpp:3570 | actionsMenu | modal | "Índice do microSD" |
| 240 | src/app/main.cpp:3586 | actionsMenu | message | "Seleção alterada" |
| 241 | src/app/main.cpp:3602 | actionsMenu | modal | "Compactar em ZIP" |
| 242 | src/app/main.cpp:3720 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 243 | src/app/main.cpp:3722 | initializeLocalUi | message | "Detalhes técnicos" |
| 244 | src/app/main.cpp:3806 | main | message | "Auxiliar nao iniciado" |
| 245 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 246 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 247 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 248 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 249 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 250 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 251 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 252 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 253 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 254 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 255 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 256 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 257 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 258 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 259 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 260 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 261 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 262 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 263 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 264 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 265 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 266 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 267 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 268 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 269 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 270 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 271 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 272 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 273 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 274 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 275 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 276 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 277 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 278 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 279 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 280 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 281 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 282 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 283 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 284 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 285 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 286 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 287 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 288 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 289 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 290 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 291 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 292 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 293 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 294 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 295 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
