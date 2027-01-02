# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:625 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:630 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:636 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:638 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:646 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:647 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:656 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:657 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:683 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:690 | drawPane | drawText | db |
| 11 | src/app/main.cpp:693 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:695 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:718 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:725 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:733 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:738 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:739 | drawMain | drawText | t |
| 18 | src/app/main.cpp:759 | drawMain | drawText | text |
| 19 | src/app/main.cpp:785 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:979 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:991 | message | modal | title |
| 22 | src/app/main.cpp:1017 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1139 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1141 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1216 | drawTransferScreen | drawText | i == 1 && title.size() > 2 ? title\[i\] + "…" : title\[i\] |
| 26 | src/app/main.cpp:1219 | drawTransferScreen | drawText | g_transfer.stage |
| 27 | src/app/main.cpp:1221 | drawTransferScreen | drawText | line == std::string::npos ? g_transfer.note : g_pName.substr(line + 1) |
| 28 | src/app/main.cpp:1223 | drawTransferScreen | drawText | known ? std::to_string(int(ratio * 100)) + "%" : "—" |
| 29 | src/app/main.cpp:1224 | drawTransferScreen | drawText | known ? fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) : g_pDone ? fmtSize(g_pDone) : "Tamanho ainda desconhecido" |
| 30 | src/app/main.cpp:1244 | drawTransferScreen | drawText | metrics\[i\].first |
| 31 | src/app/main.cpp:1245 | drawTransferScreen | drawText | metrics\[i\].second |
| 32 | src/app/main.cpp:1264 | drawTransferScreen | drawText | std::to_string(i + 1) |
| 33 | src/app/main.cpp:1265 | drawTransferScreen | drawText | steps\[i\] |
| 34 | src/app/main.cpp:1365 | tickProgress | message | "Detalhes da transferência" |
| 35 | src/app/main.cpp:1389 | tickProgress | drawProgressOverlay |  |
| 36 | src/app/main.cpp:1433 | drawStateScreen | drawText | view.title |
| 37 | src/app/main.cpp:1434 | drawStateScreen | drawWrapped | fS |
| 38 | src/app/main.cpp:1444 | drawStateScreen | drawText | std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%" |
| 39 | src/app/main.cpp:1445 | drawStateScreen | drawText | view.detail |
| 40 | src/app/main.cpp:1449 | drawStateScreen | drawText | view.keys\[0\].second |
| 41 | src/app/main.cpp:1451 | drawStateScreen | drawText | view.detail |
| 42 | src/app/main.cpp:1538 | driveNetworkPump | message | "Detalhes da operação" |
| 43 | src/app/main.cpp:1557 | awaitDrivePreparation | message | "Configuração protegida" |
| 44 | src/app/main.cpp:1562 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 45 | src/app/main.cpp:1658 | reloadBoth | modal | "Não dá para continuar" |
| 46 | src/app/main.cpp:1680 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 47 | src/app/main.cpp:1684 | driveLoad | message | "Google Drive" |
| 48 | src/app/main.cpp:1692 | driveLoad | message | "Google Drive" |
| 49 | src/app/main.cpp:1715 | ensureDriveLoginSimple | message | "Sem rede" |
| 50 | src/app/main.cpp:1720 | ensureDriveLoginSimple | message | "Conectar" |
| 51 | src/app/main.cpp:1725 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 52 | src/app/main.cpp:1727 | ensureDriveLoginSimple | message | "Conectar" |
| 53 | src/app/main.cpp:1756 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 54 | src/app/main.cpp:1757 | ensureDriveLoginSimple | drawWrapped | fM |
| 55 | src/app/main.cpp:1759 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 56 | src/app/main.cpp:1761 | ensureDriveLoginSimple | drawWrapped | fM |
| 57 | src/app/main.cpp:1764 | ensureDriveLoginSimple | drawText | info.userCode |
| 58 | src/app/main.cpp:1765 | ensureDriveLoginSimple | drawWrapped | fS |
| 59 | src/app/main.cpp:1768 | ensureDriveLoginSimple | drawWrapped | fS |
| 60 | src/app/main.cpp:1772 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 61 | src/app/main.cpp:1777 | ensureDriveLoginSimple | message | "Conectar" |
| 62 | src/app/main.cpp:1788 | addPickedFiles | message | "Sem rede" |
| 63 | src/app/main.cpp:1792 | addPickedFiles | message | "Liberar arquivos" |
| 64 | src/app/main.cpp:1798 | addPickedFiles | message | "Liberar arquivos" |
| 65 | src/app/main.cpp:1827 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 66 | src/app/main.cpp:1831 | addPickedFiles | drawWrapped | fM |
| 67 | src/app/main.cpp:1834 | addPickedFiles | drawText | url |
| 68 | src/app/main.cpp:1835 | addPickedFiles | drawWrapped | fM |
| 69 | src/app/main.cpp:1837 | addPickedFiles | drawWrapped | fS |
| 70 | src/app/main.cpp:1839 | addPickedFiles | drawWrapped | fS |
| 71 | src/app/main.cpp:1843 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 72 | src/app/main.cpp:1845 | addPickedFiles | drawText | "B  Cancelar" |
| 73 | src/app/main.cpp:1856 | addPickedFiles | message | "Liberar arquivos" |
| 74 | src/app/main.cpp:1858 | addPickedFiles | message | "Liberar arquivos" |
| 75 | src/app/main.cpp:1870 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 76 | src/app/main.cpp:1909 | toggleDrive | message | "Google Drive" |
| 77 | src/app/main.cpp:2066 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 78 | src/app/main.cpp:2071 | askArchivePassword | modal | "Senha incorreta" |
| 79 | src/app/main.cpp:2080 | doExtractZip | message | "ZIP" |
| 80 | src/app/main.cpp:2083 | doExtractZip | message | "Espaço insuficiente" |
| 81 | src/app/main.cpp:2091 | doExtractZip | modal | "ZIP com senha" |
| 82 | src/app/main.cpp:2114 | doExtractZip | drawProgressOverlay |  |
| 83 | src/app/main.cpp:2125 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 84 | src/app/main.cpp:2127 | doExtractZip | message | "Concluído" |
| 85 | src/app/main.cpp:2133 | doCompressZip | message | "ZIP" |
| 86 | src/app/main.cpp:2153 | doCompressZip | message | "Cancelado" |
| 87 | src/app/main.cpp:2156 | doCompressZip | message | "Erro ao compactar" |
| 88 | src/app/main.cpp:2165 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 89 | src/app/main.cpp:2168 | open7z | modal | "7z com senha" |
| 90 | src/app/main.cpp:2175 | open7z | message | "7z" |
| 91 | src/app/main.cpp:2179 | open7z | message | "7z" |
| 92 | src/app/main.cpp:2182 | open7z | message | "7z" |
| 93 | src/app/main.cpp:2204 | doExtract7z | message | "Espaço insuficiente" |
| 94 | src/app/main.cpp:2211 | doExtract7z | modal | "7z com senha" |
| 95 | src/app/main.cpp:2216 | doExtract7z | message | "7z" |
| 96 | src/app/main.cpp:2242 | doExtract7z | drawProgressOverlay |  |
| 97 | src/app/main.cpp:2249 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 98 | src/app/main.cpp:2252 | doExtract7z | message | "Concluído" |
| 99 | src/app/main.cpp:2261 | show7zInfo | message | baseName(path) |
| 100 | src/app/main.cpp:2270 | showZipInfo | message | "ZIP" |
| 101 | src/app/main.cpp:2271 | showZipInfo | message | baseName(zipPath) |
| 102 | src/app/main.cpp:2304 | openLocalRar | message | "RAR" |
| 103 | src/app/main.cpp:2317 | openLocalRar | modal | "Arquivo RAR" |
| 104 | src/app/main.cpp:2318 | openLocalRar | modal | "Arquivo RAR" |
| 105 | src/app/main.cpp:2325 | openLocalRar | message | "RAR" |
| 106 | src/app/main.cpp:2347 | openLocalRar | drawProgressOverlay |  |
| 107 | src/app/main.cpp:2358 | openLocalRar | message | "Extração concluída" |
| 108 | src/app/main.cpp:2360 | openLocalRar | message | "Cancelado" |
| 109 | src/app/main.cpp:2362 | openLocalRar | message | "Senha não aceita" |
| 110 | src/app/main.cpp:2364 | openLocalRar | message | "RAR não compatível" |
| 111 | src/app/main.cpp:2366 | openLocalRar | message | "Falta uma parte" |
| 112 | src/app/main.cpp:2368 | openLocalRar | message | "Destino já existe" |
| 113 | src/app/main.cpp:2370 | openLocalRar | message | "Erro ao gravar" |
| 114 | src/app/main.cpp:2372 | openLocalRar | message | "Erro ao extrair" |
| 115 | src/app/main.cpp:2442 | doProperties | message | title |
| 116 | src/app/main.cpp:2444 | doProperties | message | title |
| 117 | src/app/main.cpp:2456 | doProperties | message | "Cálculo não concluído" |
| 118 | src/app/main.cpp:2460 | doProperties | message | title |
| 119 | src/app/main.cpp:2465 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 120 | src/app/main.cpp:2472 | doSpaceAnalyzer | message | "Índice não concluído" |
| 121 | src/app/main.cpp:2478 | doSpaceAnalyzer | message | "Análise não concluída" |
| 122 | src/app/main.cpp:2482 | doSpaceAnalyzer | message | "Análise não concluída" |
| 123 | src/app/main.cpp:2486 | doSpaceAnalyzer | message | "Erro" |
| 124 | src/app/main.cpp:2489 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 125 | src/app/main.cpp:2497 | std::sort | modal | "Maiores itens" |
| 126 | src/app/main.cpp:2515 | doCopyMove | message | "Aviso" |
| 127 | src/app/main.cpp:2520 | doCopyMove | message | "Movimentação protegida" |
| 128 | src/app/main.cpp:2524 | doCopyMove | message | "Aviso" |
| 129 | src/app/main.cpp:2542 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 130 | src/app/main.cpp:2549 | doCopyMove | message | "Google Drive" |
| 131 | src/app/main.cpp:2564 | doCopyMove | message | "Cancelado" |
| 132 | src/app/main.cpp:2630 | doCopyMove | message | "Cancelado" |
| 133 | src/app/main.cpp:2634 | doCopyMove | message | "Atenção" |
| 134 | src/app/main.cpp:2636 | doCopyMove | message | "Concluído" |
| 135 | src/app/main.cpp:2661 | doDelete | modal | "Apagar" |
| 136 | src/app/main.cpp:2662 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 137 | src/app/main.cpp:2667 | doDelete | message | "Atenção" |
| 138 | src/app/main.cpp:2670 | doDelete | modal | "Apagar" |
| 139 | src/app/main.cpp:2673 | doDelete | modal | "Pasta importante" |
| 140 | src/app/main.cpp:2684 | doDelete | message | "Exclusão incompleta" |
| 141 | src/app/main.cpp:2697 | doRename | message | "Nome inválido" |
| 142 | src/app/main.cpp:2700 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 143 | src/app/main.cpp:2701 | doRename | message | "Erro" |
| 144 | src/app/main.cpp:2703 | doRename | message | "Já existe" |
| 145 | src/app/main.cpp:2705 | doRename | message | "Erro" |
| 146 | src/app/main.cpp:2719 | doMkdir | message | "Nome inválido" |
| 147 | src/app/main.cpp:2721 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 148 | src/app/main.cpp:2723 | doMkdir | message | "Erro" |
| 149 | src/app/main.cpp:2725 | doMkdir | message | "Erro" |
| 150 | src/app/main.cpp:2739 | launchNro | message | "Não disponível" |
| 151 | src/app/main.cpp:2747 | launchNro | message | "Não foi possível abrir" |
| 152 | src/app/main.cpp:2761 | installNroFromSd | message | "Nome inválido" |
| 153 | src/app/main.cpp:2765 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 154 | src/app/main.cpp:2791 | installNroFromSd | drawProgressOverlay |  |
| 155 | src/app/main.cpp:2801 | installNroFromSd | message | "Homebrew instalado" |
| 156 | src/app/main.cpp:2806 | installNroFromSd | message | "Instalação cancelada" |
| 157 | src/app/main.cpp:2808 | installNroFromSd | message | "Nome em uso" |
| 158 | src/app/main.cpp:2810 | installNroFromSd | message | "NRO inválido" |
| 159 | src/app/main.cpp:2813 | installNroFromSd | message | "Falha de leitura" |
| 160 | src/app/main.cpp:2815 | installNroFromSd | message | "Não foi possível instalar" |
| 161 | src/app/main.cpp:2826 | openCur | message | "Limite da navegação" |
| 162 | src/app/main.cpp:2842 | openCur | modal | "Arquivo ZIP" |
| 163 | src/app/main.cpp:2843 | openCur | modal | "Arquivo ZIP" |
| 164 | src/app/main.cpp:2848 | openCur | message | "ZIP" |
| 165 | src/app/main.cpp:2852 | openCur | message | "7z dividido" |
| 166 | src/app/main.cpp:2854 | openCur | modal | "Arquivo 7z" |
| 167 | src/app/main.cpp:2855 | openCur | modal | "Arquivo 7z" |
| 168 | src/app/main.cpp:2860 | openCur | message | "7z" |
| 169 | src/app/main.cpp:2871 | openCur | modal | "Homebrew (.nro)" |
| 170 | src/app/main.cpp:2879 | openCur | message | e.name |
| 171 | src/app/main.cpp:2881 | openCur | message | e.name |
| 172 | src/app/main.cpp:2937 | openFreshDrivePanel | message | "Google Drive" |
| 173 | src/app/main.cpp:2950 | logoutAll | message | "Google Drive" |
| 174 | src/app/main.cpp:2960 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 175 | src/app/main.cpp:2976 | removePickedFlow | message | "Tirar do aplicativo" |
| 176 | src/app/main.cpp:2981 | removePickedFlow | modal | "Tirar do aplicativo" |
| 177 | src/app/main.cpp:2985 | removePickedFlow | message | "Google Drive" |
| 178 | src/app/main.cpp:3034 | cloudMenu | modal | "Google Drive e conta" |
| 179 | src/app/main.cpp:3041 | cloudMenu | message | "Conta preservada" |
| 180 | src/app/main.cpp:3048 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 181 | src/app/main.cpp:3050 | cloudMenu | message | "Google Drive" |
| 182 | src/app/main.cpp:3055 | cloudMenu | modal | "Conectar" |
| 183 | src/app/main.cpp:3077 | cloudMenu | message | "Google Drive" |
| 184 | src/app/main.cpp:3080 | cloudMenu | modal | "Desconectar conta" |
| 185 | src/app/main.cpp:3083 | cloudMenu | modal | "Trocar de conta" |
| 186 | src/app/main.cpp:3088 | cloudMenu | modal | "Esquecer esta conta" |
| 187 | src/app/main.cpp:3090 | cloudMenu | message | "Google Drive" |
| 188 | src/app/main.cpp:3099 | goToPath | message | "Pasta não encontrada" |
| 189 | src/app/main.cpp:3114 | clearFavorites | modal | "Limpar favoritos" |
| 190 | src/app/main.cpp:3119 | clearFavorites | message | "Favoritos preservados" |
| 191 | src/app/main.cpp:3125 | clearFavorites | message | "Favoritos preservados" |
| 192 | src/app/main.cpp:3131 | clearFavorites | message | "Favoritos" |
| 193 | src/app/main.cpp:3137 | favoritesList | message | "Favoritos" |
| 194 | src/app/main.cpp:3141 | favoritesList | modal | "Favoritos" |
| 195 | src/app/main.cpp:3149 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 196 | src/app/main.cpp:3162 | historyList | message | "Pastas recentes" |
| 197 | src/app/main.cpp:3168 | historyList | modal | "Pastas recentes" |
| 198 | src/app/main.cpp:3175 | historyList | modal | "Limpar o histórico" |
| 199 | src/app/main.cpp:3194 | favMenu | modal | "Favoritos e histórico" |
| 200 | src/app/main.cpp:3201 | favMenu | message | "Favoritos" |
| 201 | src/app/main.cpp:3205 | favMenu | message | "Favoritos" |
| 202 | src/app/main.cpp:3210 | favMenu | message | "Favoritos" |
| 203 | src/app/main.cpp:3228 | sortMenu | modal | "Ordenar e buscar" |
| 204 | src/app/main.cpp:3254 | sortMenu | message | "Diagnóstico de tamanhos" |
| 205 | src/app/main.cpp:3276 | selectionMenu | modal | "Opções de seleção" |
| 206 | src/app/main.cpp:3317 | enqueueTransfer | message | "Fila local" |
| 207 | src/app/main.cpp:3324 | enqueueTransfer | message | "Fila local" |
| 208 | src/app/main.cpp:3328 | enqueueTransfer | message | "Fila" |
| 209 | src/app/main.cpp:3330 | enqueueTransfer | message | "Fila" |
| 210 | src/app/main.cpp:3333 | enqueueTransfer | message | "Fila cheia" |
| 211 | src/app/main.cpp:3341 | enqueueTransfer | message | "Adicionado à fila" |
| 212 | src/app/main.cpp:3345 | runTransferQueue | message | "Fila vazia" |
| 213 | src/app/main.cpp:3374 | runTransferQueue | message | "Fila interrompida" |
| 214 | src/app/main.cpp:3376 | runTransferQueue | message | "Fila concluída" |
| 215 | src/app/main.cpp:3392 | transferQueueMenu | modal | "Fila de transferências" |
| 216 | src/app/main.cpp:3406 | transferQueueMenu | message | "Fila vazia" |
| 217 | src/app/main.cpp:3415 | transferQueueMenu | modal | "Tarefas pendentes" |
| 218 | src/app/main.cpp:3418 | transferQueueMenu | modal | "Limpar fila" |
| 219 | src/app/main.cpp:3421 | transferQueueMenu | message | "Fila limpa" |
| 220 | src/app/main.cpp:3428 | networkDiagnostic | message | "Diagnóstico de rede" |
| 221 | src/app/main.cpp:3430 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 222 | src/app/main.cpp:3441 | wifiMenu | modal | "Servidor FTP" |
| 223 | src/app/main.cpp:3452 | wifiMenu | modal | "Autorizar FTP" |
| 224 | src/app/main.cpp:3459 | wifiMenu | message | "FTP indisponível" |
| 225 | src/app/main.cpp:3464 | wifiMenu | modal | "Servidor FTP ativo" |
| 226 | src/app/main.cpp:3470 | wifiMenu | modal | "Parar servidor FTP" |
| 227 | src/app/main.cpp:3490 | downloadsMenu | message | "Downloads do Drive" |
| 228 | src/app/main.cpp:3507 | downloadsMenu | modal | "Downloads do Drive" |
| 229 | src/app/main.cpp:3516 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 230 | src/app/main.cpp:3521 | downloadsMenu | modal | "Download do Google Drive" |
| 231 | src/app/main.cpp:3546 | downloadsMenu | message | "Downloads do Drive" |
| 232 | src/app/main.cpp:3550 | downloadsMenu | message | "Downloads do Drive" |
| 233 | src/app/main.cpp:3603 | logsMenu | modal | "Migração e logs" |
| 234 | src/app/main.cpp:3609 | logsMenu | message | "Detalhes técnicos" |
| 235 | src/app/main.cpp:3615 | logsMenu | message | "Verificação adiada" |
| 236 | src/app/main.cpp:3639 | logsMenu | message | "Verificação da migração" |
| 237 | src/app/main.cpp:3643 | executablePath | message | "Caminho do NRO em execução" |
| 238 | src/app/main.cpp:3647 | buildMenu | modal | "Versão e diagnósticos" |
| 239 | src/app/main.cpp:3657 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 240 | src/app/main.cpp:3663 | buildMenu | message | "Cópias do aplicativo" |
| 241 | src/app/main.cpp:3675 | buildMenu | modal | "Cópias do aplicativo" |
| 242 | src/app/main.cpp:3687 | buildMenu | message | "Metadados da cópia" |
| 243 | src/app/main.cpp:3733 | performUpdateAction | message | "Consulta não executada" |
| 244 | src/app/main.cpp:3739 | performUpdateAction | modal | "Verificar atualizações" |
| 245 | src/app/main.cpp:3749 | performUpdateAction | message | "Notas da versão" |
| 246 | src/app/main.cpp:3751 | performUpdateAction | modal | "Baixar atualização" |
| 247 | src/app/main.cpp:3755 | performUpdateAction | message | "Atualizações" |
| 248 | src/app/main.cpp:3762 | performUpdateAction | message | "Instalação bloqueada" |
| 249 | src/app/main.cpp:3765 | performUpdateAction | message | "Atualizações" |
| 250 | src/app/main.cpp:3767 | performUpdateAction | message | "Canal diferente" |
| 251 | src/app/main.cpp:3768 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 252 | src/app/main.cpp:3774 | performUpdateAction | message | "Auxiliar inválido" |
| 253 | src/app/main.cpp:3788 | performUpdateAction | message | "Recuperar versão anterior" |
| 254 | src/app/main.cpp:3797 | performUpdateAction | message | "Atualizações" |
| 255 | src/app/main.cpp:3799 | performUpdateAction | modal | "Canal de atualização" |
| 256 | src/app/main.cpp:3804 | performUpdateAction | message | "Atualizações" |
| 257 | src/app/main.cpp:3814 | updatesMenu | modal | "Atualizações" |
| 258 | src/app/main.cpp:3832 | updatesMenu | message | "Informações técnicas" |
| 259 | src/app/main.cpp:3836 | updatesMenu | modal | "Download e instalação" |
| 260 | src/app/main.cpp:3910 | installJobs | modal | "Instalar jogo" |
| 261 | src/app/main.cpp:3967 | installJobs | modal | "Assinatura não confere" |
| 262 | src/app/main.cpp:4073 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 263 | src/app/main.cpp:4076 | downloadLinkToCard | message | "Link não aceito" |
| 264 | src/app/main.cpp:4080 | downloadLinkToCard | message | "Downloads" |
| 265 | src/app/main.cpp:4084 | downloadLinkToCard | message | "Arquivo já existe" |
| 266 | src/app/main.cpp:4094 | downloadLinkToCard | message | "Download diferente" |
| 267 | src/app/main.cpp:4098 | downloadLinkToCard | modal | "Continuar download" |
| 268 | src/app/main.cpp:4106 | downloadLinkToCard | message | "Espaço insuficiente" |
| 269 | src/app/main.cpp:4112 | downloadLinkToCard | message | "Erro" |
| 270 | src/app/main.cpp:4122 | downloadLinkToCard | message | "Erro" |
| 271 | src/app/main.cpp:4126 | downloadLinkToCard | message | "Erro" |
| 272 | src/app/main.cpp:4185 | downloadLinkToCard | message | "Erro" |
| 273 | src/app/main.cpp:4221 | installWait | showBusy | {title, status, ""} |
| 274 | src/app/main.cpp:4229 | pickGames | modal | title |
| 275 | src/app/main.cpp:4237 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 276 | src/app/main.cpp:4250 | installFromLocalNetwork | message | "Rede local" |
| 277 | src/app/main.cpp:4254 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 278 | src/app/main.cpp:4255 | installFromLocalNetwork | message | "Rede local" |
| 279 | src/app/main.cpp:4280 | installFromUsbCable | message | "Cabo USB" |
| 280 | src/app/main.cpp:4325 | queueJobs | message | "Fila de instalação" |
| 281 | src/app/main.cpp:4356 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 282 | src/app/main.cpp:4365 | installOrQueue | modal | "Instalar jogo" |
| 283 | src/app/main.cpp:4412 | installQueueMenu | modal | "Fila de instalação" |
| 284 | src/app/main.cpp:4416 | installQueueMenu | modal | "Esvaziar a fila" |
| 285 | src/app/main.cpp:4430 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 286 | src/app/main.cpp:4444 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 287 | src/app/main.cpp:4447 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 288 | src/app/main.cpp:4448 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 289 | src/app/main.cpp:4500 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 290 | src/app/main.cpp:4503 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 291 | src/app/main.cpp:4521 | installFromUsbDrive | message | "HD ou pendrive" |
| 292 | src/app/main.cpp:4526 | installFromUsbDrive | modal | "HD ou pendrive" |
| 293 | src/app/main.cpp:4552 | installFromUsbDrive | modal | drives\[which\].label |
| 294 | src/app/main.cpp:4597 | installFromPhoneBrowser | message | "Navegador do celular" |
| 295 | src/app/main.cpp:4600 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 296 | src/app/main.cpp:4628 | moveInstalledGame | message | "Mover jogo" |
| 297 | src/app/main.cpp:4631 | moveInstalledGame | modal | "Mover jogo" |
| 298 | src/app/main.cpp:4656 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 299 | src/app/main.cpp:4697 | backupSaveToCard | message | "Backup do save" |
| 300 | src/app/main.cpp:4705 | backupSaveToCard | message | "Backup do save" |
| 301 | src/app/main.cpp:4706 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4712 | restoreSaveFrom | modal | "Restaurar save" |
| 303 | src/app/main.cpp:4719 | restoreSaveFrom | message | "Restaurar save" |
| 304 | src/app/main.cpp:4738 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 305 | src/app/main.cpp:4748 | driveSavesFolder | message | "Google Drive" |
| 306 | src/app/main.cpp:4753 | driveSavesFolder | message | "Google Drive" |
| 307 | src/app/main.cpp:4784 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 308 | src/app/main.cpp:4791 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 309 | src/app/main.cpp:4793 | restoreFromDrive | message | "Google Drive" |
| 310 | src/app/main.cpp:4799 | std::sort | message | "Saves no Google Drive" |
| 311 | src/app/main.cpp:4802 | std::sort | modal | "Restaurar do Google Drive" |
| 312 | src/app/main.cpp:4827 | std::sort | message | "Google Drive" |
| 313 | src/app/main.cpp:4835 | saveActions | modal | "Save: " + gameName |
| 314 | src/app/main.cpp:4845 | saveActions | message | "Restaurar save" |
| 315 | src/app/main.cpp:4848 | saveActions | modal | "Restaurar do cartão" |
| 316 | src/app/main.cpp:4855 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 317 | src/app/main.cpp:4858 | savesMenuFiltered | message | "Saves" |
| 318 | src/app/main.cpp:4871 | std::sort | message | "Saves" |
| 319 | src/app/main.cpp:4877 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 320 | src/app/main.cpp:4890 | installMenu | modal | "Instalar jogos" |
| 321 | src/app/main.cpp:4905 | installMenu | message | "Atualizações e DLCs" |
| 322 | src/app/main.cpp:4932 | queueSelectedGames | message | "Fila de instalação" |
| 323 | src/app/main.cpp:4941 | installSelectedGames | message | "Instalar jogo" |
| 324 | src/app/main.cpp:4958 | extractSelectedZips | message | "ZIP" |
| 325 | src/app/main.cpp:4964 | extractSelectedZips | message | "ZIP" |
| 326 | src/app/main.cpp:4970 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 327 | src/app/main.cpp:4973 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 328 | src/app/main.cpp:4978 | extractSelectedZips | message | "ZIP" |
| 329 | src/app/main.cpp:5039 | ~Reset | modal | "Durante a operação" |
| 330 | src/app/main.cpp:5051 | ~Reset | message | "Operação em andamento" |
| 331 | src/app/main.cpp:5060 | ~Reset | message | "Operação em andamento" |
| 332 | src/app/main.cpp:5094 | freeSpaceMenu | modal | "Liberar espaço" |
| 333 | src/app/main.cpp:5100 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 334 | src/app/main.cpp:5129 | freeSpaceMenu | message | "Restos" |
| 335 | src/app/main.cpp:5138 | freeSpaceMenu | modal | "Apagar os restos?" |
| 336 | src/app/main.cpp:5145 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 337 | src/app/main.cpp:5156 | freeSpaceMenu | message | "Liberar espaço" |
| 338 | src/app/main.cpp:5183 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 339 | src/app/main.cpp:5222 | systemMenu | modal | "Sistema" |
| 340 | src/app/main.cpp:5249 | systemMenu | message | "Conferir jogos" |
| 341 | src/app/main.cpp:5302 | drawTiles | drawText | tiles\[i\].title |
| 342 | src/app/main.cpp:5308 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 343 | src/app/main.cpp:5314 | drawTiles | drawText | tiles\[i\].badge |
| 344 | src/app/main.cpp:5330 | drawScreenHeader | drawText | title |
| 345 | src/app/main.cpp:5331 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 346 | src/app/main.cpp:5336 | drawScreenHeader | drawText | "microSD" |
| 347 | src/app/main.cpp:5337 | drawScreenHeader | drawText | t |
| 348 | src/app/main.cpp:5358 | drawCoffeeButton | drawText | kCoffee.label |
| 349 | src/app/main.cpp:5361 | drawCoffeeButton | drawText | "Y" |
| 350 | src/app/main.cpp:5370 | drawHomeExitButton | drawText | kHomeExit.label |
| 351 | src/app/main.cpp:5462 | tileScreen | drawText | g_hint |
| 352 | src/app/main.cpp:5510 | phoneWait | modal | "Parar o envio?" |
| 353 | src/app/main.cpp:5533 | phoneWait | drawWrapped | fXS |
| 354 | src/app/main.cpp:5535 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 355 | src/app/main.cpp:5536 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 356 | src/app/main.cpp:5537 | phoneWait | drawText | "ou digite no navegador:" |
| 357 | src/app/main.cpp:5539 | phoneWait | drawText | status.address |
| 358 | src/app/main.cpp:5540 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 359 | src/app/main.cpp:5541 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 360 | src/app/main.cpp:5543 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 361 | src/app/main.cpp:5547 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 362 | src/app/main.cpp:5555 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 363 | src/app/main.cpp:5556 | phoneWait | drawText | "Último: " + status.received.back() |
| 364 | src/app/main.cpp:5558 | phoneWait | drawText | "Esperando o celular..." |
| 365 | src/app/main.cpp:5561 | phoneWait | drawText | "B  Desligar" |
| 366 | src/app/main.cpp:5576 | receiveServerAddress | message | "Rede local" |
| 367 | src/app/main.cpp:5599 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5619 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5623 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5767 | downloadTorrentMeta | message | "Downloads" |
| 371 | src/app/main.cpp:5862 | downloadTorrentMeta | message | "Downloads" |
| 372 | src/app/main.cpp:5935 | addLinkUrl | message | "Downloads" |
| 373 | src/app/main.cpp:5940 | addLinkUrl | message | "Downloads" |
| 374 | src/app/main.cpp:5954 | openTorrentFile | message | "Downloads" |
| 375 | src/app/main.cpp:5961 | openTorrentFile | message | "Downloads" |
| 376 | src/app/main.cpp:5978 | addFromTorrent | modal | "Downloads" |
| 377 | src/app/main.cpp:6017 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 378 | src/app/main.cpp:6020 | addFilesWizard | message | "Apagar do cartão" |
| 379 | src/app/main.cpp:6036 | themeSaved | message | "Tema aplicado" |
| 380 | src/app/main.cpp:6038 | themeSaved | message | "Tema aplicado" |
| 381 | src/app/main.cpp:6084 | themePicker | drawText | "Tema" |
| 382 | src/app/main.cpp:6085 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 383 | src/app/main.cpp:6102 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 384 | src/app/main.cpp:6103 | themePicker | drawText | "em uso" |
| 385 | src/app/main.cpp:6121 | languagePicker | modal | "Idioma" |
| 386 | src/app/main.cpp:6210 | welcomeTour | drawText | pages\[page\].title |
| 387 | src/app/main.cpp:6211 | welcomeTour | drawWrapped | fM |
| 388 | src/app/main.cpp:6215 | welcomeTour | drawText | "Pular" |
| 389 | src/app/main.cpp:6217 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 390 | src/app/main.cpp:6229 | settingsMenu | modal | "Configurações" |
| 391 | src/app/main.cpp:6264 | settingsMenu | message | "Luz do botão Home nas telas de espera" |
| 392 | src/app/main.cpp:6778 | drawPaneHeading | drawText | text |
| 393 | src/app/main.cpp:6792 | drawStoreCover | drawText | "Sem capa" |
| 394 | src/app/main.cpp:6796 | drawStoreCover | drawText | "Carregando a capa" |
| 395 | src/app/main.cpp:6887 | storePanel | drawText | group.second |
| 396 | src/app/main.cpp:6901 | storePanel | drawText | rows\[size_t(i)\].title |
| 397 | src/app/main.cpp:6902 | storePanel | drawText | rows\[size_t(i)\].subtitle |
| 398 | src/app/main.cpp:6905 | storePanel | drawText | rows\[size_t(i)\].title |
| 399 | src/app/main.cpp:6906 | storePanel | drawText | rows\[size_t(i)\].badge |
| 400 | src/app/main.cpp:6921 | storePanel | drawText | pill |
| 401 | src/app/main.cpp:6923 | storePanel | drawText | row.title |
| 402 | src/app/main.cpp:6924 | storePanel | drawWrapped | fXS |
| 403 | src/app/main.cpp:6928 | storePanel | drawText | "A" |
| 404 | src/app/main.cpp:6929 | storePanel | drawText | panel.open |
| 405 | src/app/main.cpp:6935 | storePanel | drawText | text.first |
| 406 | src/app/main.cpp:6936 | storePanel | drawWrapped | fS |
| 407 | src/app/main.cpp:6946 | storePanel | drawText | game.title |
| 408 | src/app/main.cpp:6947 | storePanel | drawText | game.size |
| 409 | src/app/main.cpp:6967 | storePanel | drawText | badge |
| 410 | src/app/main.cpp:6970 | storePanel | drawText | cards\[size_t(i)\].title |
| 411 | src/app/main.cpp:6971 | storePanel | drawWrapped | fXS |
| 412 | src/app/main.cpp:7002 | storeQueuePanel | modal | "Fila de downloads" |
| 413 | src/app/main.cpp:7045 | storeQueuePanel | message | "Fila de downloads" |
| 414 | src/app/main.cpp:7319 | storeScreen | modal | "Exibição" |
| 415 | src/app/main.cpp:7432 | storeScreen | message | "Detalhe indisponível" |
| 416 | src/app/main.cpp:7605 | storeScreen | drawText | l == 2 && lines.size() > 3 ? lines\[l\] + "…" : lines\[l\] |
| 417 | src/app/main.cpp:7606 | storeScreen | drawText | g.genre |
| 418 | src/app/main.cpp:7611 | storeScreen | drawText | g.imageFormat |
| 419 | src/app/main.cpp:7614 | storeScreen | drawText | g.size |
| 420 | src/app/main.cpp:7615 | storeScreen | drawText | g.year |
| 421 | src/app/main.cpp:7629 | storeScreen | drawText | "Baixar torrente" |
| 422 | src/app/main.cpp:7635 | storeScreen | drawText | state == UpdateStatus::UpToDate ? "ATUALIZADO" : state == UpdateStatus::UpdateAvailable ? "ATUALIZAR"                          : state == UpdateStatus::NoVersion ? "SEM VERSÃO" : "Não instalado" |
| 423 | src/app/main.cpp:7645 | storeScreen | drawText | line |
| 424 | src/app/main.cpp:7657 | storeScreen | drawText | text |
| 425 | src/app/main.cpp:7688 | storeScreen | drawText | facts\[i\].first |
| 426 | src/app/main.cpp:7689 | storeScreen | drawText | facts\[i\].second |
| 427 | src/app/main.cpp:7713 | storeScreen | drawText | line |
| 428 | src/app/main.cpp:7722 | storeScreen | drawText | title.titleId + (title.version.empty() ? "" : "  ·  v" + title.version) |
| 429 | src/app/main.cpp:7752 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 430 | src/app/main.cpp:7755 | installedGamesMenu | message | "Jogos instalados" |
| 431 | src/app/main.cpp:7829 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 432 | src/app/main.cpp:7847 | std::sort | modal | "Jogo instalado" |
| 433 | src/app/main.cpp:7851 | std::sort | modal | "Desinstalar tudo" |
| 434 | src/app/main.cpp:7854 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 435 | src/app/main.cpp:7858 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 436 | src/app/main.cpp:7863 | std::sort | message | "Desinstalar uma DLC" |
| 437 | src/app/main.cpp:7867 | std::sort | modal | "Desinstalar uma DLC" |
| 438 | src/app/main.cpp:7874 | std::sort | modal | "Desinstalar DLC" |
| 439 | src/app/main.cpp:7877 | std::sort | showBusy | {"Desinstalar DLC", name, ""} |
| 440 | src/app/main.cpp:7882 | std::sort | message | ok ? "DLC desinstalada" : "Desinstalar DLC" |
| 441 | src/app/main.cpp:7889 | std::sort | message | "Desinstalar atualização" |
| 442 | src/app/main.cpp:7890 | std::sort | modal | "Desinstalar atualização" |
| 443 | src/app/main.cpp:7893 | std::sort | showBusy | {"Desinstalar atualização", name, ""} |
| 444 | src/app/main.cpp:7897 | std::sort | message | ok ? "Atualização desinstalada" : "Desinstalar atualização" |
| 445 | src/app/main.cpp:7965 | homeScreen | message | "Operação em andamento" |
| 446 | src/app/main.cpp:7969 | homeScreen | message | "Operação em andamento" |
| 447 | src/app/main.cpp:7993 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 448 | src/app/main.cpp:8031 | clipCopy | message | "Movimentação protegida" |
| 449 | src/app/main.cpp:8053 | clipPaste | message | "Colar" |
| 450 | src/app/main.cpp:8126 | actionsMenu | modal | "Ações" |
| 451 | src/app/main.cpp:8135 | actionsMenu | modal | "Índice do microSD" |
| 452 | src/app/main.cpp:8151 | actionsMenu | message | "Seleção alterada" |
| 453 | src/app/main.cpp:8167 | actionsMenu | modal | "Compactar em ZIP" |
| 454 | src/app/main.cpp:8292 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 455 | src/app/main.cpp:8294 | initializeLocalUi | message | "Detalhes técnicos" |
| 456 | src/app/main.cpp:8434 | main | message | "Atualização não iniciada" |
| 457 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 458 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 459 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 460 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 461 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 462 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 463 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 464 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 465 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 466 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 467 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 468 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 469 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 470 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 471 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 472 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 473 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 474 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 475 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 476 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 477 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 478 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 479 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 480 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 481 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 482 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 483 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 484 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 485 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 486 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 487 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 488 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 489 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 490 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 491 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 492 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 493 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 494 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 495 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 496 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 497 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 498 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 499 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 500 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 501 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 502 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 503 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 504 | src/ui/operation_panel.cpp:115 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 505 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 506 | src/ui/operation_panel.cpp:128 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 507 | src/ui/operation_panel.cpp:159 | OperationPanel::draw | drawText | text |
| 508 | src/ui/operation_panel.cpp:166 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 509 | src/ui/operation_panel.cpp:170 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 510 | src/ui/renderer.cpp:478 | drawKeyHint | drawText | key |
| 511 | src/ui/renderer.cpp:480 | drawKeyHint | drawText | label |
| 512 | src/ui/renderer.cpp:558 | drawWrapped | drawText | lines\[i\] |
| 513 | src/ui/splash_view.cpp:11 | drawSplash | drawText | "Switch File Manager" |
| 514 | src/ui/splash_view.cpp:12 | drawSplash | drawWrapped | fM |
| 515 | src/ui/splash_view.cpp:15 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 516 | src/ui/splash_view.cpp:16 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 517 | src/ui/splash_view.cpp:17 | drawSplash | drawWrapped | fM |
