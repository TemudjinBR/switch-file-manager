# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:498 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:499 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:505 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:507 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:516 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:523 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:525 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:545 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:552 | drawPane | drawText | db |
| 10 | src/app/main.cpp:555 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:557 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:574 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:575 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:581 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:601 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:604 | drawMain | drawText | t |
| 17 | src/app/main.cpp:615 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:618 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:804 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:816 | message | modal | title |
| 21 | src/app/main.cpp:842 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1021 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1042 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1102 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1121 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1126 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1195 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1216 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1220 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1228 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1251 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1256 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1261 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1263 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1292 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1293 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1295 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1297 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1300 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1301 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1304 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1308 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1313 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1324 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1328 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1334 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1363 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1364 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1367 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1368 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1370 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1372 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1376 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1378 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1389 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1391 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1403 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1442 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1576 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1579 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1586 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1602 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1613 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1615 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1621 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1640 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1645 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1646 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1688 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1696 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1703 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1725 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1736 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1738 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1740 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1742 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1744 | openLocalRar | message | "Destino já existe" |
| 78 | src/app/main.cpp:1746 | openLocalRar | message | "Erro ao gravar" |
| 79 | src/app/main.cpp:1748 | openLocalRar | message | "Erro ao extrair" |
| 80 | src/app/main.cpp:1818 | doProperties | message | title |
| 81 | src/app/main.cpp:1820 | doProperties | message | title |
| 82 | src/app/main.cpp:1832 | doProperties | message | "Cálculo não concluído" |
| 83 | src/app/main.cpp:1836 | doProperties | message | title |
| 84 | src/app/main.cpp:1841 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 85 | src/app/main.cpp:1848 | doSpaceAnalyzer | message | "Índice não concluído" |
| 86 | src/app/main.cpp:1854 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1858 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1862 | doSpaceAnalyzer | message | "Erro" |
| 89 | src/app/main.cpp:1865 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 90 | src/app/main.cpp:1873 | std::sort | modal | "Maiores itens" |
| 91 | src/app/main.cpp:1890 | doCopyMove | message | "Aviso" |
| 92 | src/app/main.cpp:1894 | doCopyMove | message | "Movimentação protegida" |
| 93 | src/app/main.cpp:1898 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1915 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 95 | src/app/main.cpp:1922 | doCopyMove | message | "Google Drive" |
| 96 | src/app/main.cpp:1937 | doCopyMove | message | "Cancelado" |
| 97 | src/app/main.cpp:2002 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:2006 | doCopyMove | message | "Atenção" |
| 99 | src/app/main.cpp:2008 | doCopyMove | message | "Concluído" |
| 100 | src/app/main.cpp:2033 | doDelete | modal | "Apagar" |
| 101 | src/app/main.cpp:2034 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 102 | src/app/main.cpp:2039 | doDelete | message | "Atenção" |
| 103 | src/app/main.cpp:2042 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2045 | doDelete | modal | "Pasta importante" |
| 105 | src/app/main.cpp:2056 | doDelete | message | "Exclusão incompleta" |
| 106 | src/app/main.cpp:2069 | doRename | message | "Nome inválido" |
| 107 | src/app/main.cpp:2072 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 108 | src/app/main.cpp:2073 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:2075 | doRename | message | "Já existe" |
| 110 | src/app/main.cpp:2077 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2091 | doMkdir | message | "Nome inválido" |
| 112 | src/app/main.cpp:2093 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 113 | src/app/main.cpp:2095 | doMkdir | message | "Erro" |
| 114 | src/app/main.cpp:2097 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2111 | launchNro | message | "Não disponível" |
| 116 | src/app/main.cpp:2119 | launchNro | message | "Não foi possível abrir" |
| 117 | src/app/main.cpp:2133 | installNroFromSd | message | "Nome inválido" |
| 118 | src/app/main.cpp:2137 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 119 | src/app/main.cpp:2163 | installNroFromSd | drawProgressOverlay |  |
| 120 | src/app/main.cpp:2173 | installNroFromSd | message | "Homebrew instalado" |
| 121 | src/app/main.cpp:2178 | installNroFromSd | message | "Instalação cancelada" |
| 122 | src/app/main.cpp:2180 | installNroFromSd | message | "Nome em uso" |
| 123 | src/app/main.cpp:2182 | installNroFromSd | message | "NRO inválido" |
| 124 | src/app/main.cpp:2185 | installNroFromSd | message | "Falha de leitura" |
| 125 | src/app/main.cpp:2187 | installNroFromSd | message | "Não foi possível instalar" |
| 126 | src/app/main.cpp:2198 | openCur | message | "Limite da navegação" |
| 127 | src/app/main.cpp:2214 | openCur | modal | "Arquivo ZIP" |
| 128 | src/app/main.cpp:2218 | openCur | message | "ZIP" |
| 129 | src/app/main.cpp:2229 | openCur | modal | "Homebrew (.nro)" |
| 130 | src/app/main.cpp:2237 | openCur | message | e.name |
| 131 | src/app/main.cpp:2239 | openCur | message | e.name |
| 132 | src/app/main.cpp:2285 | openFreshDrivePanel | message | "Google Drive" |
| 133 | src/app/main.cpp:2298 | logoutAll | message | "Google Drive" |
| 134 | src/app/main.cpp:2308 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 135 | src/app/main.cpp:2360 | cloudMenu | modal | "Google Drive e conta" |
| 136 | src/app/main.cpp:2367 | cloudMenu | message | "Conta preservada" |
| 137 | src/app/main.cpp:2374 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 138 | src/app/main.cpp:2376 | cloudMenu | message | "Google Drive" |
| 139 | src/app/main.cpp:2381 | cloudMenu | modal | "Conectar" |
| 140 | src/app/main.cpp:2400 | cloudMenu | modal | "Remover da lista de liberados" |
| 141 | src/app/main.cpp:2406 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2414 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2417 | cloudMenu | modal | "Desconectar conta" |
| 144 | src/app/main.cpp:2420 | cloudMenu | modal | "Trocar de conta" |
| 145 | src/app/main.cpp:2425 | cloudMenu | modal | "Esquecer esta conta" |
| 146 | src/app/main.cpp:2427 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2436 | goToPath | message | "Pasta não encontrada" |
| 148 | src/app/main.cpp:2451 | clearFavorites | modal | "Limpar favoritos" |
| 149 | src/app/main.cpp:2456 | clearFavorites | message | "Favoritos preservados" |
| 150 | src/app/main.cpp:2462 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2468 | clearFavorites | message | "Favoritos" |
| 152 | src/app/main.cpp:2474 | favoritesList | message | "Favoritos" |
| 153 | src/app/main.cpp:2478 | favoritesList | modal | "Favoritos" |
| 154 | src/app/main.cpp:2482 | favoritesList | modal | baseName(g_favs\[r\]) |
| 155 | src/app/main.cpp:2495 | historyList | message | "Pastas recentes" |
| 156 | src/app/main.cpp:2500 | historyList | modal | "Pastas recentes" |
| 157 | src/app/main.cpp:2507 | historyList | modal | "Limpar o histórico" |
| 158 | src/app/main.cpp:2526 | favMenu | modal | "Favoritos e histórico" |
| 159 | src/app/main.cpp:2533 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2537 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2542 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2560 | sortMenu | modal | "Ordenar e buscar" |
| 163 | src/app/main.cpp:2586 | sortMenu | message | "Diagnóstico de tamanhos" |
| 164 | src/app/main.cpp:2608 | selectionMenu | modal | "Opções de seleção" |
| 165 | src/app/main.cpp:2651 | enqueueTransfer | message | "Fila local" |
| 166 | src/app/main.cpp:2655 | enqueueTransfer | message | "Fila" |
| 167 | src/app/main.cpp:2657 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2660 | enqueueTransfer | message | "Fila cheia" |
| 169 | src/app/main.cpp:2668 | enqueueTransfer | message | "Adicionado à fila" |
| 170 | src/app/main.cpp:2672 | runTransferQueue | message | "Fila vazia" |
| 171 | src/app/main.cpp:2701 | runTransferQueue | message | "Fila interrompida" |
| 172 | src/app/main.cpp:2703 | runTransferQueue | message | "Fila concluída" |
| 173 | src/app/main.cpp:2713 | transferQueueMenu | modal | "Fila de transferências" |
| 174 | src/app/main.cpp:2727 | transferQueueMenu | message | "Fila vazia" |
| 175 | src/app/main.cpp:2736 | transferQueueMenu | modal | "Tarefas pendentes" |
| 176 | src/app/main.cpp:2739 | transferQueueMenu | modal | "Limpar fila" |
| 177 | src/app/main.cpp:2742 | transferQueueMenu | message | "Fila limpa" |
| 178 | src/app/main.cpp:2749 | networkDiagnostic | message | "Diagnóstico de rede" |
| 179 | src/app/main.cpp:2751 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 180 | src/app/main.cpp:2762 | wifiMenu | modal | "Servidor FTP" |
| 181 | src/app/main.cpp:2773 | wifiMenu | modal | "Autorizar FTP" |
| 182 | src/app/main.cpp:2780 | wifiMenu | message | "FTP indisponível" |
| 183 | src/app/main.cpp:2785 | wifiMenu | modal | "Servidor FTP ativo" |
| 184 | src/app/main.cpp:2791 | wifiMenu | modal | "Parar servidor FTP" |
| 185 | src/app/main.cpp:2811 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2819 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2828 | downloadsMenu | modal | "Downloads do Drive" |
| 188 | src/app/main.cpp:2837 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 189 | src/app/main.cpp:2842 | downloadsMenu | modal | "Download do Google Drive" |
| 190 | src/app/main.cpp:2867 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2871 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2924 | logsMenu | modal | "Migração e logs" |
| 193 | src/app/main.cpp:2930 | logsMenu | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2936 | logsMenu | message | "Verificação adiada" |
| 195 | src/app/main.cpp:2960 | logsMenu | message | "Verificação da migração" |
| 196 | src/app/main.cpp:2964 | executablePath | message | "Caminho do NRO em execução" |
| 197 | src/app/main.cpp:2968 | buildMenu | modal | "Versão e diagnósticos" |
| 198 | src/app/main.cpp:2978 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 199 | src/app/main.cpp:2984 | buildMenu | message | "Cópias do aplicativo" |
| 200 | src/app/main.cpp:2996 | buildMenu | modal | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:3008 | buildMenu | message | "Metadados da cópia" |
| 202 | src/app/main.cpp:3054 | performUpdateAction | message | "Consulta não executada" |
| 203 | src/app/main.cpp:3060 | performUpdateAction | modal | "Verificar atualizações" |
| 204 | src/app/main.cpp:3070 | performUpdateAction | message | "Notas da versão" |
| 205 | src/app/main.cpp:3072 | performUpdateAction | modal | "Baixar atualização" |
| 206 | src/app/main.cpp:3076 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:3083 | performUpdateAction | message | "Instalação bloqueada" |
| 208 | src/app/main.cpp:3086 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:3088 | performUpdateAction | message | "Canal diferente" |
| 210 | src/app/main.cpp:3089 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 211 | src/app/main.cpp:3096 | performUpdateAction | message | "Auxiliar inválido" |
| 212 | src/app/main.cpp:3110 | performUpdateAction | message | "Rollback" |
| 213 | src/app/main.cpp:3119 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:3121 | performUpdateAction | modal | "Canal de atualização" |
| 215 | src/app/main.cpp:3127 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:3137 | updatesMenu | modal | "Atualizações" |
| 217 | src/app/main.cpp:3155 | updatesMenu | message | "Informações técnicas" |
| 218 | src/app/main.cpp:3159 | updatesMenu | modal | "Download e instalação" |
| 219 | src/app/main.cpp:3196 | installJobs | modal | "Instalar jogo" |
| 220 | src/app/main.cpp:3232 | installJobs | modal | "Assinatura não confere" |
| 221 | src/app/main.cpp:3287 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 222 | src/app/main.cpp:3322 | installFromLink | message | "Link inválido" |
| 223 | src/app/main.cpp:3337 | installSelectedGames | message | "Instalar jogo" |
| 224 | src/app/main.cpp:3354 | extractSelectedZips | message | "ZIP" |
| 225 | src/app/main.cpp:3360 | extractSelectedZips | message | "ZIP" |
| 226 | src/app/main.cpp:3365 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 227 | src/app/main.cpp:3370 | extractSelectedZips | message | "ZIP" |
| 228 | src/app/main.cpp:3395 | filesAndFoldersMenu | modal | "Painel atual" |
| 229 | src/app/main.cpp:3406 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 230 | src/app/main.cpp:3410 | filesAndFoldersMenu | message | "Pasta atual" |
| 231 | src/app/main.cpp:3425 | transfersMenu | modal | "Transferências" |
| 232 | src/app/main.cpp:3479 | ~Reset | modal | "Conexões" |
| 233 | src/app/main.cpp:3491 | ~Reset | message | "Operação em andamento" |
| 234 | src/app/main.cpp:3500 | ~Reset | message | "Operação em andamento" |
| 235 | src/app/main.cpp:3510 | organizationMenu | modal | "Organização" |
| 236 | src/app/main.cpp:3546 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 237 | src/app/main.cpp:3558 | systemMenu | modal | "Sistema" |
| 238 | src/app/main.cpp:3582 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 239 | src/app/main.cpp:3662 | actionsMenu | modal | "Ações" |
| 240 | src/app/main.cpp:3665 | actionsMenu | modal | "Índice do microSD" |
| 241 | src/app/main.cpp:3681 | actionsMenu | message | "Seleção alterada" |
| 242 | src/app/main.cpp:3697 | actionsMenu | modal | "Compactar em ZIP" |
| 243 | src/app/main.cpp:3815 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 244 | src/app/main.cpp:3817 | initializeLocalUi | message | "Detalhes técnicos" |
| 245 | src/app/main.cpp:3901 | main | message | "Auxiliar nao iniciado" |
| 246 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 247 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 248 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 249 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 250 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 251 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 252 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 253 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 254 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 255 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 256 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 257 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 258 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 259 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 260 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 261 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 262 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 263 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 264 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 265 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 266 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 267 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 268 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 269 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 270 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 271 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 272 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 273 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 274 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 275 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 276 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 277 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 278 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 279 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 280 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 281 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 282 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 283 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 284 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 285 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 286 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 287 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 288 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 289 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 290 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 291 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 292 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 293 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 294 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 295 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 296 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
