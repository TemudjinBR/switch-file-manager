# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:499 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:500 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:506 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:508 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:517 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:524 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:526 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:546 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:553 | drawPane | drawText | db |
| 10 | src/app/main.cpp:556 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:558 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:575 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:576 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:582 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:602 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:605 | drawMain | drawText | t |
| 17 | src/app/main.cpp:616 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:619 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:805 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:817 | message | modal | title |
| 21 | src/app/main.cpp:843 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1022 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1043 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1103 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1122 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1127 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1196 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1217 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1221 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1229 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1252 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1257 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1262 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1264 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1293 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1294 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1296 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1298 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1301 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1302 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1305 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1309 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1314 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1325 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1329 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1335 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1364 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1365 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1368 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1369 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1371 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1373 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1377 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1379 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1390 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1392 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1404 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1443 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1577 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1580 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1587 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1603 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1614 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1616 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1622 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1641 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1646 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1647 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1689 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1697 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1704 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1726 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1737 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1739 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1741 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1743 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1745 | openLocalRar | message | "Destino já existe" |
| 78 | src/app/main.cpp:1747 | openLocalRar | message | "Erro ao gravar" |
| 79 | src/app/main.cpp:1749 | openLocalRar | message | "Erro ao extrair" |
| 80 | src/app/main.cpp:1819 | doProperties | message | title |
| 81 | src/app/main.cpp:1821 | doProperties | message | title |
| 82 | src/app/main.cpp:1833 | doProperties | message | "Cálculo não concluído" |
| 83 | src/app/main.cpp:1837 | doProperties | message | title |
| 84 | src/app/main.cpp:1842 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 85 | src/app/main.cpp:1849 | doSpaceAnalyzer | message | "Índice não concluído" |
| 86 | src/app/main.cpp:1855 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1859 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1863 | doSpaceAnalyzer | message | "Erro" |
| 89 | src/app/main.cpp:1866 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 90 | src/app/main.cpp:1874 | std::sort | modal | "Maiores itens" |
| 91 | src/app/main.cpp:1891 | doCopyMove | message | "Aviso" |
| 92 | src/app/main.cpp:1895 | doCopyMove | message | "Movimentação protegida" |
| 93 | src/app/main.cpp:1899 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1916 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 95 | src/app/main.cpp:1923 | doCopyMove | message | "Google Drive" |
| 96 | src/app/main.cpp:1938 | doCopyMove | message | "Cancelado" |
| 97 | src/app/main.cpp:2003 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:2007 | doCopyMove | message | "Atenção" |
| 99 | src/app/main.cpp:2009 | doCopyMove | message | "Concluído" |
| 100 | src/app/main.cpp:2034 | doDelete | modal | "Apagar" |
| 101 | src/app/main.cpp:2035 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 102 | src/app/main.cpp:2040 | doDelete | message | "Atenção" |
| 103 | src/app/main.cpp:2043 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2046 | doDelete | modal | "Pasta importante" |
| 105 | src/app/main.cpp:2057 | doDelete | message | "Exclusão incompleta" |
| 106 | src/app/main.cpp:2070 | doRename | message | "Nome inválido" |
| 107 | src/app/main.cpp:2073 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 108 | src/app/main.cpp:2074 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:2076 | doRename | message | "Já existe" |
| 110 | src/app/main.cpp:2078 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2092 | doMkdir | message | "Nome inválido" |
| 112 | src/app/main.cpp:2094 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 113 | src/app/main.cpp:2096 | doMkdir | message | "Erro" |
| 114 | src/app/main.cpp:2098 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2112 | launchNro | message | "Não disponível" |
| 116 | src/app/main.cpp:2120 | launchNro | message | "Não foi possível abrir" |
| 117 | src/app/main.cpp:2134 | installNroFromSd | message | "Nome inválido" |
| 118 | src/app/main.cpp:2138 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 119 | src/app/main.cpp:2164 | installNroFromSd | drawProgressOverlay |  |
| 120 | src/app/main.cpp:2174 | installNroFromSd | message | "Homebrew instalado" |
| 121 | src/app/main.cpp:2179 | installNroFromSd | message | "Instalação cancelada" |
| 122 | src/app/main.cpp:2181 | installNroFromSd | message | "Nome em uso" |
| 123 | src/app/main.cpp:2183 | installNroFromSd | message | "NRO inválido" |
| 124 | src/app/main.cpp:2186 | installNroFromSd | message | "Falha de leitura" |
| 125 | src/app/main.cpp:2188 | installNroFromSd | message | "Não foi possível instalar" |
| 126 | src/app/main.cpp:2199 | openCur | message | "Limite da navegação" |
| 127 | src/app/main.cpp:2215 | openCur | modal | "Arquivo ZIP" |
| 128 | src/app/main.cpp:2219 | openCur | message | "ZIP" |
| 129 | src/app/main.cpp:2230 | openCur | modal | "Homebrew (.nro)" |
| 130 | src/app/main.cpp:2238 | openCur | message | e.name |
| 131 | src/app/main.cpp:2240 | openCur | message | e.name |
| 132 | src/app/main.cpp:2286 | openFreshDrivePanel | message | "Google Drive" |
| 133 | src/app/main.cpp:2299 | logoutAll | message | "Google Drive" |
| 134 | src/app/main.cpp:2309 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 135 | src/app/main.cpp:2361 | cloudMenu | modal | "Google Drive e conta" |
| 136 | src/app/main.cpp:2368 | cloudMenu | message | "Conta preservada" |
| 137 | src/app/main.cpp:2375 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 138 | src/app/main.cpp:2377 | cloudMenu | message | "Google Drive" |
| 139 | src/app/main.cpp:2382 | cloudMenu | modal | "Conectar" |
| 140 | src/app/main.cpp:2401 | cloudMenu | modal | "Remover da lista de liberados" |
| 141 | src/app/main.cpp:2407 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2415 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2418 | cloudMenu | modal | "Desconectar conta" |
| 144 | src/app/main.cpp:2421 | cloudMenu | modal | "Trocar de conta" |
| 145 | src/app/main.cpp:2426 | cloudMenu | modal | "Esquecer esta conta" |
| 146 | src/app/main.cpp:2428 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2437 | goToPath | message | "Pasta não encontrada" |
| 148 | src/app/main.cpp:2452 | clearFavorites | modal | "Limpar favoritos" |
| 149 | src/app/main.cpp:2457 | clearFavorites | message | "Favoritos preservados" |
| 150 | src/app/main.cpp:2463 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2469 | clearFavorites | message | "Favoritos" |
| 152 | src/app/main.cpp:2475 | favoritesList | message | "Favoritos" |
| 153 | src/app/main.cpp:2479 | favoritesList | modal | "Favoritos" |
| 154 | src/app/main.cpp:2483 | favoritesList | modal | baseName(g_favs\[r\]) |
| 155 | src/app/main.cpp:2496 | historyList | message | "Pastas recentes" |
| 156 | src/app/main.cpp:2501 | historyList | modal | "Pastas recentes" |
| 157 | src/app/main.cpp:2508 | historyList | modal | "Limpar o histórico" |
| 158 | src/app/main.cpp:2527 | favMenu | modal | "Favoritos e histórico" |
| 159 | src/app/main.cpp:2534 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2538 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2543 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2561 | sortMenu | modal | "Ordenar e buscar" |
| 163 | src/app/main.cpp:2587 | sortMenu | message | "Diagnóstico de tamanhos" |
| 164 | src/app/main.cpp:2609 | selectionMenu | modal | "Opções de seleção" |
| 165 | src/app/main.cpp:2652 | enqueueTransfer | message | "Fila local" |
| 166 | src/app/main.cpp:2656 | enqueueTransfer | message | "Fila" |
| 167 | src/app/main.cpp:2658 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2661 | enqueueTransfer | message | "Fila cheia" |
| 169 | src/app/main.cpp:2669 | enqueueTransfer | message | "Adicionado à fila" |
| 170 | src/app/main.cpp:2673 | runTransferQueue | message | "Fila vazia" |
| 171 | src/app/main.cpp:2702 | runTransferQueue | message | "Fila interrompida" |
| 172 | src/app/main.cpp:2704 | runTransferQueue | message | "Fila concluída" |
| 173 | src/app/main.cpp:2714 | transferQueueMenu | modal | "Fila de transferências" |
| 174 | src/app/main.cpp:2728 | transferQueueMenu | message | "Fila vazia" |
| 175 | src/app/main.cpp:2737 | transferQueueMenu | modal | "Tarefas pendentes" |
| 176 | src/app/main.cpp:2740 | transferQueueMenu | modal | "Limpar fila" |
| 177 | src/app/main.cpp:2743 | transferQueueMenu | message | "Fila limpa" |
| 178 | src/app/main.cpp:2750 | networkDiagnostic | message | "Diagnóstico de rede" |
| 179 | src/app/main.cpp:2752 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 180 | src/app/main.cpp:2763 | wifiMenu | modal | "Servidor FTP" |
| 181 | src/app/main.cpp:2774 | wifiMenu | modal | "Autorizar FTP" |
| 182 | src/app/main.cpp:2781 | wifiMenu | message | "FTP indisponível" |
| 183 | src/app/main.cpp:2786 | wifiMenu | modal | "Servidor FTP ativo" |
| 184 | src/app/main.cpp:2792 | wifiMenu | modal | "Parar servidor FTP" |
| 185 | src/app/main.cpp:2812 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2820 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2829 | downloadsMenu | modal | "Downloads do Drive" |
| 188 | src/app/main.cpp:2838 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 189 | src/app/main.cpp:2843 | downloadsMenu | modal | "Download do Google Drive" |
| 190 | src/app/main.cpp:2868 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2872 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2925 | logsMenu | modal | "Migração e logs" |
| 193 | src/app/main.cpp:2931 | logsMenu | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2937 | logsMenu | message | "Verificação adiada" |
| 195 | src/app/main.cpp:2961 | logsMenu | message | "Verificação da migração" |
| 196 | src/app/main.cpp:2965 | executablePath | message | "Caminho do NRO em execução" |
| 197 | src/app/main.cpp:2969 | buildMenu | modal | "Versão e diagnósticos" |
| 198 | src/app/main.cpp:2979 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 199 | src/app/main.cpp:2985 | buildMenu | message | "Cópias do aplicativo" |
| 200 | src/app/main.cpp:2997 | buildMenu | modal | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:3009 | buildMenu | message | "Metadados da cópia" |
| 202 | src/app/main.cpp:3055 | performUpdateAction | message | "Consulta não executada" |
| 203 | src/app/main.cpp:3061 | performUpdateAction | modal | "Verificar atualizações" |
| 204 | src/app/main.cpp:3071 | performUpdateAction | message | "Notas da versão" |
| 205 | src/app/main.cpp:3073 | performUpdateAction | modal | "Baixar atualização" |
| 206 | src/app/main.cpp:3077 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:3084 | performUpdateAction | message | "Instalação bloqueada" |
| 208 | src/app/main.cpp:3087 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:3089 | performUpdateAction | message | "Canal diferente" |
| 210 | src/app/main.cpp:3090 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 211 | src/app/main.cpp:3097 | performUpdateAction | message | "Auxiliar inválido" |
| 212 | src/app/main.cpp:3111 | performUpdateAction | message | "Rollback" |
| 213 | src/app/main.cpp:3120 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:3122 | performUpdateAction | modal | "Canal de atualização" |
| 215 | src/app/main.cpp:3128 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:3138 | updatesMenu | modal | "Atualizações" |
| 217 | src/app/main.cpp:3156 | updatesMenu | message | "Informações técnicas" |
| 218 | src/app/main.cpp:3160 | updatesMenu | modal | "Download e instalação" |
| 219 | src/app/main.cpp:3197 | installJobs | modal | "Instalar jogo" |
| 220 | src/app/main.cpp:3233 | installJobs | modal | "Assinatura não confere" |
| 221 | src/app/main.cpp:3294 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 222 | src/app/main.cpp:3329 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 223 | src/app/main.cpp:3332 | downloadLinkToCard | message | "Link não aceito" |
| 224 | src/app/main.cpp:3341 | downloadLinkToCard | message | "Arquivo já existe" |
| 225 | src/app/main.cpp:3351 | downloadLinkToCard | message | "Download diferente" |
| 226 | src/app/main.cpp:3355 | downloadLinkToCard | modal | "Continuar download" |
| 227 | src/app/main.cpp:3363 | downloadLinkToCard | message | "Espaço insuficiente" |
| 228 | src/app/main.cpp:3367 | downloadLinkToCard | message | "Erro" |
| 229 | src/app/main.cpp:3374 | downloadLinkToCard | message | "Erro" |
| 230 | src/app/main.cpp:3376 | downloadLinkToCard | message | "Erro" |
| 231 | src/app/main.cpp:3428 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3434 | downloadLinkToCard | message | "Download concluído" |
| 233 | src/app/main.cpp:3442 | downloadLinkToCard | message | "Download pausado" |
| 234 | src/app/main.cpp:3443 | downloadLinkToCard | message | "Download interrompido" |
| 235 | src/app/main.cpp:3452 | installFromLink | message | "Link inválido" |
| 236 | src/app/main.cpp:3456 | installFromLink | modal | "Instalar jogo por link" |
| 237 | src/app/main.cpp:3462 | installFromLink | message | "Só baixar" |
| 238 | src/app/main.cpp:3478 | installSelectedGames | message | "Instalar jogo" |
| 239 | src/app/main.cpp:3495 | extractSelectedZips | message | "ZIP" |
| 240 | src/app/main.cpp:3501 | extractSelectedZips | message | "ZIP" |
| 241 | src/app/main.cpp:3506 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 242 | src/app/main.cpp:3511 | extractSelectedZips | message | "ZIP" |
| 243 | src/app/main.cpp:3536 | filesAndFoldersMenu | modal | "Painel atual" |
| 244 | src/app/main.cpp:3547 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 245 | src/app/main.cpp:3551 | filesAndFoldersMenu | message | "Pasta atual" |
| 246 | src/app/main.cpp:3566 | transfersMenu | modal | "Transferências" |
| 247 | src/app/main.cpp:3620 | ~Reset | modal | "Conexões" |
| 248 | src/app/main.cpp:3632 | ~Reset | message | "Operação em andamento" |
| 249 | src/app/main.cpp:3641 | ~Reset | message | "Operação em andamento" |
| 250 | src/app/main.cpp:3651 | organizationMenu | modal | "Organização" |
| 251 | src/app/main.cpp:3687 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 252 | src/app/main.cpp:3699 | systemMenu | modal | "Sistema" |
| 253 | src/app/main.cpp:3723 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 254 | src/app/main.cpp:3803 | actionsMenu | modal | "Ações" |
| 255 | src/app/main.cpp:3806 | actionsMenu | modal | "Índice do microSD" |
| 256 | src/app/main.cpp:3822 | actionsMenu | message | "Seleção alterada" |
| 257 | src/app/main.cpp:3838 | actionsMenu | modal | "Compactar em ZIP" |
| 258 | src/app/main.cpp:3956 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 259 | src/app/main.cpp:3958 | initializeLocalUi | message | "Detalhes técnicos" |
| 260 | src/app/main.cpp:4042 | main | message | "Auxiliar nao iniciado" |
| 261 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 262 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 263 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 264 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 265 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 266 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 267 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 268 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 269 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 270 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 271 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 272 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 273 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 274 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 275 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 276 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 277 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 278 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 279 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 280 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 281 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 282 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 283 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 284 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 285 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 286 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 287 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 288 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 289 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 290 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 291 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 292 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 293 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 294 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 295 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 296 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 297 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 298 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 299 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 300 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 301 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 302 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 303 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 304 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 305 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 306 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 307 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 308 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 309 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 310 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 311 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
