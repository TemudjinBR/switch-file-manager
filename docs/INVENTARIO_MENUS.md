# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:622 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:627 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:633 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:635 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:643 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:644 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:653 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:654 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:680 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:687 | drawPane | drawText | db |
| 11 | src/app/main.cpp:690 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:692 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:715 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:722 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:730 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:735 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:736 | drawMain | drawText | t |
| 18 | src/app/main.cpp:756 | drawMain | drawText | text |
| 19 | src/app/main.cpp:782 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:976 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:988 | message | modal | title |
| 22 | src/app/main.cpp:1014 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1134 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1136 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1211 | drawTransferScreen | drawText | i == 1 && title.size() > 2 ? title\[i\] + "…" : title\[i\] |
| 26 | src/app/main.cpp:1214 | drawTransferScreen | drawText | g_transfer.stage |
| 27 | src/app/main.cpp:1216 | drawTransferScreen | drawText | line == std::string::npos ? g_transfer.note : g_pName.substr(line + 1) |
| 28 | src/app/main.cpp:1218 | drawTransferScreen | drawText | known ? std::to_string(int(ratio * 100)) + "%" : "—" |
| 29 | src/app/main.cpp:1219 | drawTransferScreen | drawText | known ? fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) : g_pDone ? fmtSize(g_pDone) : "Tamanho ainda desconhecido" |
| 30 | src/app/main.cpp:1239 | drawTransferScreen | drawText | metrics\[i\].first |
| 31 | src/app/main.cpp:1240 | drawTransferScreen | drawText | metrics\[i\].second |
| 32 | src/app/main.cpp:1259 | drawTransferScreen | drawText | std::to_string(i + 1) |
| 33 | src/app/main.cpp:1260 | drawTransferScreen | drawText | steps\[i\] |
| 34 | src/app/main.cpp:1360 | tickProgress | message | "Detalhes da transferência" |
| 35 | src/app/main.cpp:1383 | tickProgress | drawProgressOverlay |  |
| 36 | src/app/main.cpp:1426 | drawStateScreen | drawText | view.title |
| 37 | src/app/main.cpp:1427 | drawStateScreen | drawWrapped | fS |
| 38 | src/app/main.cpp:1437 | drawStateScreen | drawText | std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%" |
| 39 | src/app/main.cpp:1438 | drawStateScreen | drawText | view.detail |
| 40 | src/app/main.cpp:1442 | drawStateScreen | drawText | view.keys\[0\].second |
| 41 | src/app/main.cpp:1444 | drawStateScreen | drawText | view.detail |
| 42 | src/app/main.cpp:1531 | driveNetworkPump | message | "Detalhes da operação" |
| 43 | src/app/main.cpp:1550 | awaitDrivePreparation | message | "Configuração protegida" |
| 44 | src/app/main.cpp:1555 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 45 | src/app/main.cpp:1651 | reloadBoth | modal | "Não dá para continuar" |
| 46 | src/app/main.cpp:1673 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 47 | src/app/main.cpp:1677 | driveLoad | message | "Google Drive" |
| 48 | src/app/main.cpp:1685 | driveLoad | message | "Google Drive" |
| 49 | src/app/main.cpp:1708 | ensureDriveLoginSimple | message | "Sem rede" |
| 50 | src/app/main.cpp:1713 | ensureDriveLoginSimple | message | "Conectar" |
| 51 | src/app/main.cpp:1718 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 52 | src/app/main.cpp:1720 | ensureDriveLoginSimple | message | "Conectar" |
| 53 | src/app/main.cpp:1749 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 54 | src/app/main.cpp:1750 | ensureDriveLoginSimple | drawWrapped | fM |
| 55 | src/app/main.cpp:1752 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 56 | src/app/main.cpp:1754 | ensureDriveLoginSimple | drawWrapped | fM |
| 57 | src/app/main.cpp:1757 | ensureDriveLoginSimple | drawText | info.userCode |
| 58 | src/app/main.cpp:1758 | ensureDriveLoginSimple | drawWrapped | fS |
| 59 | src/app/main.cpp:1761 | ensureDriveLoginSimple | drawWrapped | fS |
| 60 | src/app/main.cpp:1765 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 61 | src/app/main.cpp:1770 | ensureDriveLoginSimple | message | "Conectar" |
| 62 | src/app/main.cpp:1781 | addPickedFiles | message | "Sem rede" |
| 63 | src/app/main.cpp:1785 | addPickedFiles | message | "Liberar arquivos" |
| 64 | src/app/main.cpp:1791 | addPickedFiles | message | "Liberar arquivos" |
| 65 | src/app/main.cpp:1820 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 66 | src/app/main.cpp:1824 | addPickedFiles | drawWrapped | fM |
| 67 | src/app/main.cpp:1827 | addPickedFiles | drawText | url |
| 68 | src/app/main.cpp:1828 | addPickedFiles | drawWrapped | fM |
| 69 | src/app/main.cpp:1830 | addPickedFiles | drawWrapped | fS |
| 70 | src/app/main.cpp:1832 | addPickedFiles | drawWrapped | fS |
| 71 | src/app/main.cpp:1836 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 72 | src/app/main.cpp:1838 | addPickedFiles | drawText | "B  Cancelar" |
| 73 | src/app/main.cpp:1849 | addPickedFiles | message | "Liberar arquivos" |
| 74 | src/app/main.cpp:1851 | addPickedFiles | message | "Liberar arquivos" |
| 75 | src/app/main.cpp:1863 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 76 | src/app/main.cpp:1902 | toggleDrive | message | "Google Drive" |
| 77 | src/app/main.cpp:2059 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 78 | src/app/main.cpp:2064 | askArchivePassword | modal | "Senha incorreta" |
| 79 | src/app/main.cpp:2073 | doExtractZip | message | "ZIP" |
| 80 | src/app/main.cpp:2076 | doExtractZip | message | "Espaço insuficiente" |
| 81 | src/app/main.cpp:2084 | doExtractZip | modal | "ZIP com senha" |
| 82 | src/app/main.cpp:2107 | doExtractZip | drawProgressOverlay |  |
| 83 | src/app/main.cpp:2118 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 84 | src/app/main.cpp:2120 | doExtractZip | message | "Concluído" |
| 85 | src/app/main.cpp:2126 | doCompressZip | message | "ZIP" |
| 86 | src/app/main.cpp:2146 | doCompressZip | message | "Cancelado" |
| 87 | src/app/main.cpp:2149 | doCompressZip | message | "Erro ao compactar" |
| 88 | src/app/main.cpp:2158 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 89 | src/app/main.cpp:2161 | open7z | modal | "7z com senha" |
| 90 | src/app/main.cpp:2168 | open7z | message | "7z" |
| 91 | src/app/main.cpp:2172 | open7z | message | "7z" |
| 92 | src/app/main.cpp:2175 | open7z | message | "7z" |
| 93 | src/app/main.cpp:2197 | doExtract7z | message | "Espaço insuficiente" |
| 94 | src/app/main.cpp:2204 | doExtract7z | modal | "7z com senha" |
| 95 | src/app/main.cpp:2209 | doExtract7z | message | "7z" |
| 96 | src/app/main.cpp:2235 | doExtract7z | drawProgressOverlay |  |
| 97 | src/app/main.cpp:2242 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 98 | src/app/main.cpp:2245 | doExtract7z | message | "Concluído" |
| 99 | src/app/main.cpp:2254 | show7zInfo | message | baseName(path) |
| 100 | src/app/main.cpp:2263 | showZipInfo | message | "ZIP" |
| 101 | src/app/main.cpp:2264 | showZipInfo | message | baseName(zipPath) |
| 102 | src/app/main.cpp:2297 | openLocalRar | message | "RAR" |
| 103 | src/app/main.cpp:2310 | openLocalRar | modal | "Arquivo RAR" |
| 104 | src/app/main.cpp:2311 | openLocalRar | modal | "Arquivo RAR" |
| 105 | src/app/main.cpp:2318 | openLocalRar | message | "RAR" |
| 106 | src/app/main.cpp:2340 | openLocalRar | drawProgressOverlay |  |
| 107 | src/app/main.cpp:2351 | openLocalRar | message | "Extração concluída" |
| 108 | src/app/main.cpp:2353 | openLocalRar | message | "Cancelado" |
| 109 | src/app/main.cpp:2355 | openLocalRar | message | "Senha não aceita" |
| 110 | src/app/main.cpp:2357 | openLocalRar | message | "RAR não compatível" |
| 111 | src/app/main.cpp:2359 | openLocalRar | message | "Falta uma parte" |
| 112 | src/app/main.cpp:2361 | openLocalRar | message | "Destino já existe" |
| 113 | src/app/main.cpp:2363 | openLocalRar | message | "Erro ao gravar" |
| 114 | src/app/main.cpp:2365 | openLocalRar | message | "Erro ao extrair" |
| 115 | src/app/main.cpp:2435 | doProperties | message | title |
| 116 | src/app/main.cpp:2437 | doProperties | message | title |
| 117 | src/app/main.cpp:2449 | doProperties | message | "Cálculo não concluído" |
| 118 | src/app/main.cpp:2453 | doProperties | message | title |
| 119 | src/app/main.cpp:2458 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 120 | src/app/main.cpp:2465 | doSpaceAnalyzer | message | "Índice não concluído" |
| 121 | src/app/main.cpp:2471 | doSpaceAnalyzer | message | "Análise não concluída" |
| 122 | src/app/main.cpp:2475 | doSpaceAnalyzer | message | "Análise não concluída" |
| 123 | src/app/main.cpp:2479 | doSpaceAnalyzer | message | "Erro" |
| 124 | src/app/main.cpp:2482 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 125 | src/app/main.cpp:2490 | std::sort | modal | "Maiores itens" |
| 126 | src/app/main.cpp:2508 | doCopyMove | message | "Aviso" |
| 127 | src/app/main.cpp:2513 | doCopyMove | message | "Movimentação protegida" |
| 128 | src/app/main.cpp:2517 | doCopyMove | message | "Aviso" |
| 129 | src/app/main.cpp:2535 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 130 | src/app/main.cpp:2542 | doCopyMove | message | "Google Drive" |
| 131 | src/app/main.cpp:2557 | doCopyMove | message | "Cancelado" |
| 132 | src/app/main.cpp:2623 | doCopyMove | message | "Cancelado" |
| 133 | src/app/main.cpp:2627 | doCopyMove | message | "Atenção" |
| 134 | src/app/main.cpp:2629 | doCopyMove | message | "Concluído" |
| 135 | src/app/main.cpp:2654 | doDelete | modal | "Apagar" |
| 136 | src/app/main.cpp:2655 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 137 | src/app/main.cpp:2660 | doDelete | message | "Atenção" |
| 138 | src/app/main.cpp:2663 | doDelete | modal | "Apagar" |
| 139 | src/app/main.cpp:2666 | doDelete | modal | "Pasta importante" |
| 140 | src/app/main.cpp:2677 | doDelete | message | "Exclusão incompleta" |
| 141 | src/app/main.cpp:2690 | doRename | message | "Nome inválido" |
| 142 | src/app/main.cpp:2693 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 143 | src/app/main.cpp:2694 | doRename | message | "Erro" |
| 144 | src/app/main.cpp:2696 | doRename | message | "Já existe" |
| 145 | src/app/main.cpp:2698 | doRename | message | "Erro" |
| 146 | src/app/main.cpp:2712 | doMkdir | message | "Nome inválido" |
| 147 | src/app/main.cpp:2714 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 148 | src/app/main.cpp:2716 | doMkdir | message | "Erro" |
| 149 | src/app/main.cpp:2718 | doMkdir | message | "Erro" |
| 150 | src/app/main.cpp:2732 | launchNro | message | "Não disponível" |
| 151 | src/app/main.cpp:2740 | launchNro | message | "Não foi possível abrir" |
| 152 | src/app/main.cpp:2754 | installNroFromSd | message | "Nome inválido" |
| 153 | src/app/main.cpp:2758 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 154 | src/app/main.cpp:2784 | installNroFromSd | drawProgressOverlay |  |
| 155 | src/app/main.cpp:2794 | installNroFromSd | message | "Homebrew instalado" |
| 156 | src/app/main.cpp:2799 | installNroFromSd | message | "Instalação cancelada" |
| 157 | src/app/main.cpp:2801 | installNroFromSd | message | "Nome em uso" |
| 158 | src/app/main.cpp:2803 | installNroFromSd | message | "NRO inválido" |
| 159 | src/app/main.cpp:2806 | installNroFromSd | message | "Falha de leitura" |
| 160 | src/app/main.cpp:2808 | installNroFromSd | message | "Não foi possível instalar" |
| 161 | src/app/main.cpp:2819 | openCur | message | "Limite da navegação" |
| 162 | src/app/main.cpp:2835 | openCur | modal | "Arquivo ZIP" |
| 163 | src/app/main.cpp:2836 | openCur | modal | "Arquivo ZIP" |
| 164 | src/app/main.cpp:2841 | openCur | message | "ZIP" |
| 165 | src/app/main.cpp:2845 | openCur | message | "7z dividido" |
| 166 | src/app/main.cpp:2847 | openCur | modal | "Arquivo 7z" |
| 167 | src/app/main.cpp:2848 | openCur | modal | "Arquivo 7z" |
| 168 | src/app/main.cpp:2853 | openCur | message | "7z" |
| 169 | src/app/main.cpp:2864 | openCur | modal | "Homebrew (.nro)" |
| 170 | src/app/main.cpp:2872 | openCur | message | e.name |
| 171 | src/app/main.cpp:2874 | openCur | message | e.name |
| 172 | src/app/main.cpp:2921 | openFreshDrivePanel | message | "Google Drive" |
| 173 | src/app/main.cpp:2934 | logoutAll | message | "Google Drive" |
| 174 | src/app/main.cpp:2944 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 175 | src/app/main.cpp:2960 | removePickedFlow | message | "Tirar do aplicativo" |
| 176 | src/app/main.cpp:2965 | removePickedFlow | modal | "Tirar do aplicativo" |
| 177 | src/app/main.cpp:2969 | removePickedFlow | message | "Google Drive" |
| 178 | src/app/main.cpp:3018 | cloudMenu | modal | "Google Drive e conta" |
| 179 | src/app/main.cpp:3025 | cloudMenu | message | "Conta preservada" |
| 180 | src/app/main.cpp:3032 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 181 | src/app/main.cpp:3034 | cloudMenu | message | "Google Drive" |
| 182 | src/app/main.cpp:3039 | cloudMenu | modal | "Conectar" |
| 183 | src/app/main.cpp:3061 | cloudMenu | message | "Google Drive" |
| 184 | src/app/main.cpp:3064 | cloudMenu | modal | "Desconectar conta" |
| 185 | src/app/main.cpp:3067 | cloudMenu | modal | "Trocar de conta" |
| 186 | src/app/main.cpp:3072 | cloudMenu | modal | "Esquecer esta conta" |
| 187 | src/app/main.cpp:3074 | cloudMenu | message | "Google Drive" |
| 188 | src/app/main.cpp:3083 | goToPath | message | "Pasta não encontrada" |
| 189 | src/app/main.cpp:3098 | clearFavorites | modal | "Limpar favoritos" |
| 190 | src/app/main.cpp:3103 | clearFavorites | message | "Favoritos preservados" |
| 191 | src/app/main.cpp:3109 | clearFavorites | message | "Favoritos preservados" |
| 192 | src/app/main.cpp:3115 | clearFavorites | message | "Favoritos" |
| 193 | src/app/main.cpp:3121 | favoritesList | message | "Favoritos" |
| 194 | src/app/main.cpp:3125 | favoritesList | modal | "Favoritos" |
| 195 | src/app/main.cpp:3133 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 196 | src/app/main.cpp:3146 | historyList | message | "Pastas recentes" |
| 197 | src/app/main.cpp:3152 | historyList | modal | "Pastas recentes" |
| 198 | src/app/main.cpp:3159 | historyList | modal | "Limpar o histórico" |
| 199 | src/app/main.cpp:3178 | favMenu | modal | "Favoritos e histórico" |
| 200 | src/app/main.cpp:3185 | favMenu | message | "Favoritos" |
| 201 | src/app/main.cpp:3189 | favMenu | message | "Favoritos" |
| 202 | src/app/main.cpp:3194 | favMenu | message | "Favoritos" |
| 203 | src/app/main.cpp:3212 | sortMenu | modal | "Ordenar e buscar" |
| 204 | src/app/main.cpp:3238 | sortMenu | message | "Diagnóstico de tamanhos" |
| 205 | src/app/main.cpp:3260 | selectionMenu | modal | "Opções de seleção" |
| 206 | src/app/main.cpp:3301 | enqueueTransfer | message | "Fila local" |
| 207 | src/app/main.cpp:3308 | enqueueTransfer | message | "Fila local" |
| 208 | src/app/main.cpp:3312 | enqueueTransfer | message | "Fila" |
| 209 | src/app/main.cpp:3314 | enqueueTransfer | message | "Fila" |
| 210 | src/app/main.cpp:3317 | enqueueTransfer | message | "Fila cheia" |
| 211 | src/app/main.cpp:3325 | enqueueTransfer | message | "Adicionado à fila" |
| 212 | src/app/main.cpp:3329 | runTransferQueue | message | "Fila vazia" |
| 213 | src/app/main.cpp:3358 | runTransferQueue | message | "Fila interrompida" |
| 214 | src/app/main.cpp:3360 | runTransferQueue | message | "Fila concluída" |
| 215 | src/app/main.cpp:3376 | transferQueueMenu | modal | "Fila de transferências" |
| 216 | src/app/main.cpp:3390 | transferQueueMenu | message | "Fila vazia" |
| 217 | src/app/main.cpp:3399 | transferQueueMenu | modal | "Tarefas pendentes" |
| 218 | src/app/main.cpp:3402 | transferQueueMenu | modal | "Limpar fila" |
| 219 | src/app/main.cpp:3405 | transferQueueMenu | message | "Fila limpa" |
| 220 | src/app/main.cpp:3412 | networkDiagnostic | message | "Diagnóstico de rede" |
| 221 | src/app/main.cpp:3414 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 222 | src/app/main.cpp:3425 | wifiMenu | modal | "Servidor FTP" |
| 223 | src/app/main.cpp:3436 | wifiMenu | modal | "Autorizar FTP" |
| 224 | src/app/main.cpp:3443 | wifiMenu | message | "FTP indisponível" |
| 225 | src/app/main.cpp:3448 | wifiMenu | modal | "Servidor FTP ativo" |
| 226 | src/app/main.cpp:3454 | wifiMenu | modal | "Parar servidor FTP" |
| 227 | src/app/main.cpp:3474 | downloadsMenu | message | "Downloads do Drive" |
| 228 | src/app/main.cpp:3491 | downloadsMenu | modal | "Downloads do Drive" |
| 229 | src/app/main.cpp:3500 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 230 | src/app/main.cpp:3505 | downloadsMenu | modal | "Download do Google Drive" |
| 231 | src/app/main.cpp:3530 | downloadsMenu | message | "Downloads do Drive" |
| 232 | src/app/main.cpp:3534 | downloadsMenu | message | "Downloads do Drive" |
| 233 | src/app/main.cpp:3587 | logsMenu | modal | "Migração e logs" |
| 234 | src/app/main.cpp:3593 | logsMenu | message | "Detalhes técnicos" |
| 235 | src/app/main.cpp:3599 | logsMenu | message | "Verificação adiada" |
| 236 | src/app/main.cpp:3623 | logsMenu | message | "Verificação da migração" |
| 237 | src/app/main.cpp:3627 | executablePath | message | "Caminho do NRO em execução" |
| 238 | src/app/main.cpp:3631 | buildMenu | modal | "Versão e diagnósticos" |
| 239 | src/app/main.cpp:3641 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 240 | src/app/main.cpp:3647 | buildMenu | message | "Cópias do aplicativo" |
| 241 | src/app/main.cpp:3659 | buildMenu | modal | "Cópias do aplicativo" |
| 242 | src/app/main.cpp:3671 | buildMenu | message | "Metadados da cópia" |
| 243 | src/app/main.cpp:3717 | performUpdateAction | message | "Consulta não executada" |
| 244 | src/app/main.cpp:3723 | performUpdateAction | modal | "Verificar atualizações" |
| 245 | src/app/main.cpp:3733 | performUpdateAction | message | "Notas da versão" |
| 246 | src/app/main.cpp:3735 | performUpdateAction | modal | "Baixar atualização" |
| 247 | src/app/main.cpp:3739 | performUpdateAction | message | "Atualizações" |
| 248 | src/app/main.cpp:3746 | performUpdateAction | message | "Instalação bloqueada" |
| 249 | src/app/main.cpp:3749 | performUpdateAction | message | "Atualizações" |
| 250 | src/app/main.cpp:3751 | performUpdateAction | message | "Canal diferente" |
| 251 | src/app/main.cpp:3752 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 252 | src/app/main.cpp:3758 | performUpdateAction | message | "Auxiliar inválido" |
| 253 | src/app/main.cpp:3772 | performUpdateAction | message | "Recuperar versão anterior" |
| 254 | src/app/main.cpp:3781 | performUpdateAction | message | "Atualizações" |
| 255 | src/app/main.cpp:3783 | performUpdateAction | modal | "Canal de atualização" |
| 256 | src/app/main.cpp:3788 | performUpdateAction | message | "Atualizações" |
| 257 | src/app/main.cpp:3798 | updatesMenu | modal | "Atualizações" |
| 258 | src/app/main.cpp:3816 | updatesMenu | message | "Informações técnicas" |
| 259 | src/app/main.cpp:3820 | updatesMenu | modal | "Download e instalação" |
| 260 | src/app/main.cpp:3894 | installJobs | modal | "Instalar jogo" |
| 261 | src/app/main.cpp:3951 | installJobs | modal | "Assinatura não confere" |
| 262 | src/app/main.cpp:4057 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 263 | src/app/main.cpp:4060 | downloadLinkToCard | message | "Link não aceito" |
| 264 | src/app/main.cpp:4064 | downloadLinkToCard | message | "Downloads" |
| 265 | src/app/main.cpp:4068 | downloadLinkToCard | message | "Arquivo já existe" |
| 266 | src/app/main.cpp:4078 | downloadLinkToCard | message | "Download diferente" |
| 267 | src/app/main.cpp:4082 | downloadLinkToCard | modal | "Continuar download" |
| 268 | src/app/main.cpp:4090 | downloadLinkToCard | message | "Espaço insuficiente" |
| 269 | src/app/main.cpp:4096 | downloadLinkToCard | message | "Erro" |
| 270 | src/app/main.cpp:4106 | downloadLinkToCard | message | "Erro" |
| 271 | src/app/main.cpp:4110 | downloadLinkToCard | message | "Erro" |
| 272 | src/app/main.cpp:4169 | downloadLinkToCard | message | "Erro" |
| 273 | src/app/main.cpp:4205 | installWait | showBusy | {title, status, ""} |
| 274 | src/app/main.cpp:4213 | pickGames | modal | title |
| 275 | src/app/main.cpp:4221 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 276 | src/app/main.cpp:4234 | installFromLocalNetwork | message | "Rede local" |
| 277 | src/app/main.cpp:4238 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 278 | src/app/main.cpp:4239 | installFromLocalNetwork | message | "Rede local" |
| 279 | src/app/main.cpp:4264 | installFromUsbCable | message | "Cabo USB" |
| 280 | src/app/main.cpp:4309 | queueJobs | message | "Fila de instalação" |
| 281 | src/app/main.cpp:4340 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 282 | src/app/main.cpp:4349 | installOrQueue | modal | "Instalar jogo" |
| 283 | src/app/main.cpp:4396 | installQueueMenu | modal | "Fila de instalação" |
| 284 | src/app/main.cpp:4400 | installQueueMenu | modal | "Esvaziar a fila" |
| 285 | src/app/main.cpp:4414 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 286 | src/app/main.cpp:4428 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 287 | src/app/main.cpp:4431 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 288 | src/app/main.cpp:4432 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 289 | src/app/main.cpp:4484 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 290 | src/app/main.cpp:4487 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 291 | src/app/main.cpp:4505 | installFromUsbDrive | message | "HD ou pendrive" |
| 292 | src/app/main.cpp:4510 | installFromUsbDrive | modal | "HD ou pendrive" |
| 293 | src/app/main.cpp:4536 | installFromUsbDrive | modal | drives\[which\].label |
| 294 | src/app/main.cpp:4581 | installFromPhoneBrowser | message | "Navegador do celular" |
| 295 | src/app/main.cpp:4584 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 296 | src/app/main.cpp:4612 | moveInstalledGame | message | "Mover jogo" |
| 297 | src/app/main.cpp:4615 | moveInstalledGame | modal | "Mover jogo" |
| 298 | src/app/main.cpp:4640 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 299 | src/app/main.cpp:4646 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 300 | src/app/main.cpp:4649 | installedGamesMenu | message | "Jogos instalados" |
| 301 | src/app/main.cpp:4662 | std::sort | message | "Jogos instalados" |
| 302 | src/app/main.cpp:4663 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 303 | src/app/main.cpp:4670 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 304 | src/app/main.cpp:4686 | std::sort | modal | "Jogo instalado" |
| 305 | src/app/main.cpp:4689 | std::sort | modal | "Desinstalar jogo" |
| 306 | src/app/main.cpp:4692 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 307 | src/app/main.cpp:4696 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 308 | src/app/main.cpp:4741 | backupSaveToCard | message | "Backup do save" |
| 309 | src/app/main.cpp:4749 | backupSaveToCard | message | "Backup do save" |
| 310 | src/app/main.cpp:4750 | backupSaveToCard | message | "Backup do save" |
| 311 | src/app/main.cpp:4756 | restoreSaveFrom | modal | "Restaurar save" |
| 312 | src/app/main.cpp:4763 | restoreSaveFrom | message | "Restaurar save" |
| 313 | src/app/main.cpp:4782 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 314 | src/app/main.cpp:4792 | driveSavesFolder | message | "Google Drive" |
| 315 | src/app/main.cpp:4797 | driveSavesFolder | message | "Google Drive" |
| 316 | src/app/main.cpp:4828 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 317 | src/app/main.cpp:4835 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 318 | src/app/main.cpp:4837 | restoreFromDrive | message | "Google Drive" |
| 319 | src/app/main.cpp:4843 | std::sort | message | "Saves no Google Drive" |
| 320 | src/app/main.cpp:4846 | std::sort | modal | "Restaurar do Google Drive" |
| 321 | src/app/main.cpp:4871 | std::sort | message | "Google Drive" |
| 322 | src/app/main.cpp:4879 | saveActions | modal | "Save: " + gameName |
| 323 | src/app/main.cpp:4889 | saveActions | message | "Restaurar save" |
| 324 | src/app/main.cpp:4892 | saveActions | modal | "Restaurar do cartão" |
| 325 | src/app/main.cpp:4899 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 326 | src/app/main.cpp:4902 | savesMenuFiltered | message | "Saves" |
| 327 | src/app/main.cpp:4915 | std::sort | message | "Saves" |
| 328 | src/app/main.cpp:4921 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 329 | src/app/main.cpp:4934 | installMenu | modal | "Instalar jogos" |
| 330 | src/app/main.cpp:4949 | installMenu | message | "Atualizações e DLCs" |
| 331 | src/app/main.cpp:4976 | queueSelectedGames | message | "Fila de instalação" |
| 332 | src/app/main.cpp:4985 | installSelectedGames | message | "Instalar jogo" |
| 333 | src/app/main.cpp:5002 | extractSelectedZips | message | "ZIP" |
| 334 | src/app/main.cpp:5008 | extractSelectedZips | message | "ZIP" |
| 335 | src/app/main.cpp:5014 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 336 | src/app/main.cpp:5017 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 337 | src/app/main.cpp:5022 | extractSelectedZips | message | "ZIP" |
| 338 | src/app/main.cpp:5083 | ~Reset | modal | "Durante a operação" |
| 339 | src/app/main.cpp:5095 | ~Reset | message | "Operação em andamento" |
| 340 | src/app/main.cpp:5104 | ~Reset | message | "Operação em andamento" |
| 341 | src/app/main.cpp:5138 | freeSpaceMenu | modal | "Liberar espaço" |
| 342 | src/app/main.cpp:5144 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 343 | src/app/main.cpp:5173 | freeSpaceMenu | message | "Restos" |
| 344 | src/app/main.cpp:5182 | freeSpaceMenu | modal | "Apagar os restos?" |
| 345 | src/app/main.cpp:5189 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 346 | src/app/main.cpp:5200 | freeSpaceMenu | message | "Liberar espaço" |
| 347 | src/app/main.cpp:5227 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 348 | src/app/main.cpp:5266 | systemMenu | modal | "Sistema" |
| 349 | src/app/main.cpp:5293 | systemMenu | message | "Conferir jogos" |
| 350 | src/app/main.cpp:5346 | drawTiles | drawText | tiles\[i\].title |
| 351 | src/app/main.cpp:5352 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 352 | src/app/main.cpp:5358 | drawTiles | drawText | tiles\[i\].badge |
| 353 | src/app/main.cpp:5374 | drawScreenHeader | drawText | title |
| 354 | src/app/main.cpp:5375 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 355 | src/app/main.cpp:5380 | drawScreenHeader | drawText | "microSD" |
| 356 | src/app/main.cpp:5381 | drawScreenHeader | drawText | t |
| 357 | src/app/main.cpp:5402 | drawCoffeeButton | drawText | kCoffee.label |
| 358 | src/app/main.cpp:5405 | drawCoffeeButton | drawText | "Y" |
| 359 | src/app/main.cpp:5486 | tileScreen | drawText | g_hint |
| 360 | src/app/main.cpp:5534 | phoneWait | modal | "Parar o envio?" |
| 361 | src/app/main.cpp:5557 | phoneWait | drawWrapped | fXS |
| 362 | src/app/main.cpp:5559 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 363 | src/app/main.cpp:5560 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 364 | src/app/main.cpp:5561 | phoneWait | drawText | "ou digite no navegador:" |
| 365 | src/app/main.cpp:5563 | phoneWait | drawText | status.address |
| 366 | src/app/main.cpp:5564 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 367 | src/app/main.cpp:5565 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 368 | src/app/main.cpp:5567 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 369 | src/app/main.cpp:5571 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 370 | src/app/main.cpp:5579 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 371 | src/app/main.cpp:5580 | phoneWait | drawText | "Último: " + status.received.back() |
| 372 | src/app/main.cpp:5582 | phoneWait | drawText | "Esperando o celular..." |
| 373 | src/app/main.cpp:5585 | phoneWait | drawText | "B  Desligar" |
| 374 | src/app/main.cpp:5600 | receiveServerAddress | message | "Rede local" |
| 375 | src/app/main.cpp:5623 | addFromPhone | message | "Adicionar do celular" |
| 376 | src/app/main.cpp:5643 | addFromPhone | message | "Arquivos recebidos" |
| 377 | src/app/main.cpp:5647 | addFromPhone | modal | "Arquivos recebidos" |
| 378 | src/app/main.cpp:5774 | downloadTorrentMeta | message | "Downloads" |
| 379 | src/app/main.cpp:5889 | addLinkUrl | message | "Downloads" |
| 380 | src/app/main.cpp:5894 | addLinkUrl | message | "Downloads" |
| 381 | src/app/main.cpp:5908 | openTorrentFile | message | "Downloads" |
| 382 | src/app/main.cpp:5915 | openTorrentFile | message | "Downloads" |
| 383 | src/app/main.cpp:5932 | addFromTorrent | modal | "Downloads" |
| 384 | src/app/main.cpp:5971 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 385 | src/app/main.cpp:5974 | addFilesWizard | message | "Apagar do cartão" |
| 386 | src/app/main.cpp:5990 | themeSaved | message | "Tema aplicado" |
| 387 | src/app/main.cpp:5992 | themeSaved | message | "Tema aplicado" |
| 388 | src/app/main.cpp:6038 | themePicker | drawText | "Tema" |
| 389 | src/app/main.cpp:6039 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 390 | src/app/main.cpp:6056 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 391 | src/app/main.cpp:6057 | themePicker | drawText | "em uso" |
| 392 | src/app/main.cpp:6075 | languagePicker | modal | "Idioma" |
| 393 | src/app/main.cpp:6152 | welcomeTour | drawText | pages\[page\].title |
| 394 | src/app/main.cpp:6153 | welcomeTour | drawWrapped | fM |
| 395 | src/app/main.cpp:6157 | welcomeTour | drawText | "Pular" |
| 396 | src/app/main.cpp:6159 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 397 | src/app/main.cpp:6171 | settingsMenu | modal | "Configurações" |
| 398 | src/app/main.cpp:6682 | drawPaneHeading | drawText | text |
| 399 | src/app/main.cpp:6696 | drawStoreCover | drawText | "Sem capa" |
| 400 | src/app/main.cpp:6700 | drawStoreCover | drawText | "Carregando a capa" |
| 401 | src/app/main.cpp:6791 | storePanel | drawText | group.second |
| 402 | src/app/main.cpp:6805 | storePanel | drawText | rows\[size_t(i)\].title |
| 403 | src/app/main.cpp:6806 | storePanel | drawText | rows\[size_t(i)\].subtitle |
| 404 | src/app/main.cpp:6809 | storePanel | drawText | rows\[size_t(i)\].title |
| 405 | src/app/main.cpp:6810 | storePanel | drawText | rows\[size_t(i)\].badge |
| 406 | src/app/main.cpp:6825 | storePanel | drawText | pill |
| 407 | src/app/main.cpp:6827 | storePanel | drawText | row.title |
| 408 | src/app/main.cpp:6828 | storePanel | drawWrapped | fXS |
| 409 | src/app/main.cpp:6832 | storePanel | drawText | "A" |
| 410 | src/app/main.cpp:6833 | storePanel | drawText | panel.open |
| 411 | src/app/main.cpp:6839 | storePanel | drawText | text.first |
| 412 | src/app/main.cpp:6840 | storePanel | drawWrapped | fS |
| 413 | src/app/main.cpp:6850 | storePanel | drawText | game.title |
| 414 | src/app/main.cpp:6851 | storePanel | drawText | game.size |
| 415 | src/app/main.cpp:6871 | storePanel | drawText | badge |
| 416 | src/app/main.cpp:6874 | storePanel | drawText | cards\[size_t(i)\].title |
| 417 | src/app/main.cpp:6875 | storePanel | drawWrapped | fXS |
| 418 | src/app/main.cpp:7202 | storeScreen | message | "Detalhe indisponível" |
| 419 | src/app/main.cpp:7375 | storeScreen | drawText | l == 2 && lines.size() > 3 ? lines\[l\] + "…" : lines\[l\] |
| 420 | src/app/main.cpp:7376 | storeScreen | drawText | g.genre |
| 421 | src/app/main.cpp:7381 | storeScreen | drawText | g.imageFormat |
| 422 | src/app/main.cpp:7384 | storeScreen | drawText | g.size |
| 423 | src/app/main.cpp:7385 | storeScreen | drawText | g.year |
| 424 | src/app/main.cpp:7399 | storeScreen | drawText | "Baixar torrente" |
| 425 | src/app/main.cpp:7405 | storeScreen | drawText | state == UpdateStatus::UpToDate ? "ATUALIZADO" : state == UpdateStatus::UpdateAvailable ? "ATUALIZAR"                          : state == UpdateStatus::NoVersion ? "SEM VERSÃO" : "Não instalado" |
| 426 | src/app/main.cpp:7415 | storeScreen | drawText | line |
| 427 | src/app/main.cpp:7427 | storeScreen | drawText | text |
| 428 | src/app/main.cpp:7458 | storeScreen | drawText | facts\[i\].first |
| 429 | src/app/main.cpp:7459 | storeScreen | drawText | facts\[i\].second |
| 430 | src/app/main.cpp:7483 | storeScreen | drawText | line |
| 431 | src/app/main.cpp:7492 | storeScreen | drawText | title.titleId + (title.version.empty() ? "" : "  ·  v" + title.version) |
| 432 | src/app/main.cpp:7563 | homeScreen | message | "Operação em andamento" |
| 433 | src/app/main.cpp:7567 | homeScreen | message | "Operação em andamento" |
| 434 | src/app/main.cpp:7591 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 435 | src/app/main.cpp:7629 | clipCopy | message | "Movimentação protegida" |
| 436 | src/app/main.cpp:7651 | clipPaste | message | "Colar" |
| 437 | src/app/main.cpp:7724 | actionsMenu | modal | "Ações" |
| 438 | src/app/main.cpp:7733 | actionsMenu | modal | "Índice do microSD" |
| 439 | src/app/main.cpp:7749 | actionsMenu | message | "Seleção alterada" |
| 440 | src/app/main.cpp:7765 | actionsMenu | modal | "Compactar em ZIP" |
| 441 | src/app/main.cpp:7890 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 442 | src/app/main.cpp:7892 | initializeLocalUi | message | "Detalhes técnicos" |
| 443 | src/app/main.cpp:8031 | main | message | "Atualização não iniciada" |
| 444 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 445 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 446 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 447 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 448 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 449 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 450 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 451 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 452 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 453 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 454 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 455 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 456 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 457 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 458 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 459 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 460 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 461 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 462 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 463 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 464 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 465 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 466 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 467 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 468 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 469 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 470 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 471 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 472 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 473 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 474 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 475 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 476 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 477 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 478 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 479 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 480 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 481 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 482 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 483 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 484 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 485 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 486 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 487 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 488 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 489 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 490 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 491 | src/ui/operation_panel.cpp:114 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 492 | src/ui/operation_panel.cpp:119 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 493 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 494 | src/ui/operation_panel.cpp:158 | OperationPanel::draw | drawText | text |
| 495 | src/ui/operation_panel.cpp:165 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 496 | src/ui/operation_panel.cpp:169 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 497 | src/ui/renderer.cpp:510 | drawIcon | drawText | "?" |
| 498 | src/ui/renderer.cpp:587 | drawKeyHint | drawText | key |
| 499 | src/ui/renderer.cpp:589 | drawKeyHint | drawText | label |
| 500 | src/ui/renderer.cpp:667 | drawWrapped | drawText | lines\[i\] |
| 501 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 502 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 503 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 504 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 505 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
