# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:624 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:629 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:635 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:637 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:645 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:646 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:655 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:656 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:682 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:689 | drawPane | drawText | db |
| 11 | src/app/main.cpp:692 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:694 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:717 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:724 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:732 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:737 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:738 | drawMain | drawText | t |
| 18 | src/app/main.cpp:758 | drawMain | drawText | text |
| 19 | src/app/main.cpp:784 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:978 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:990 | message | modal | title |
| 22 | src/app/main.cpp:1016 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1138 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1140 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1215 | drawTransferScreen | drawText | i == 1 && title.size() > 2 ? title\[i\] + "…" : title\[i\] |
| 26 | src/app/main.cpp:1218 | drawTransferScreen | drawText | g_transfer.stage |
| 27 | src/app/main.cpp:1220 | drawTransferScreen | drawText | line == std::string::npos ? g_transfer.note : g_pName.substr(line + 1) |
| 28 | src/app/main.cpp:1222 | drawTransferScreen | drawText | known ? std::to_string(int(ratio * 100)) + "%" : "—" |
| 29 | src/app/main.cpp:1223 | drawTransferScreen | drawText | known ? fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) : g_pDone ? fmtSize(g_pDone) : "Tamanho ainda desconhecido" |
| 30 | src/app/main.cpp:1243 | drawTransferScreen | drawText | metrics\[i\].first |
| 31 | src/app/main.cpp:1244 | drawTransferScreen | drawText | metrics\[i\].second |
| 32 | src/app/main.cpp:1263 | drawTransferScreen | drawText | std::to_string(i + 1) |
| 33 | src/app/main.cpp:1264 | drawTransferScreen | drawText | steps\[i\] |
| 34 | src/app/main.cpp:1364 | tickProgress | message | "Detalhes da transferência" |
| 35 | src/app/main.cpp:1388 | tickProgress | drawProgressOverlay |  |
| 36 | src/app/main.cpp:1431 | drawStateScreen | drawText | view.title |
| 37 | src/app/main.cpp:1432 | drawStateScreen | drawWrapped | fS |
| 38 | src/app/main.cpp:1442 | drawStateScreen | drawText | std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%" |
| 39 | src/app/main.cpp:1443 | drawStateScreen | drawText | view.detail |
| 40 | src/app/main.cpp:1447 | drawStateScreen | drawText | view.keys\[0\].second |
| 41 | src/app/main.cpp:1449 | drawStateScreen | drawText | view.detail |
| 42 | src/app/main.cpp:1536 | driveNetworkPump | message | "Detalhes da operação" |
| 43 | src/app/main.cpp:1555 | awaitDrivePreparation | message | "Configuração protegida" |
| 44 | src/app/main.cpp:1560 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 45 | src/app/main.cpp:1656 | reloadBoth | modal | "Não dá para continuar" |
| 46 | src/app/main.cpp:1678 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 47 | src/app/main.cpp:1682 | driveLoad | message | "Google Drive" |
| 48 | src/app/main.cpp:1690 | driveLoad | message | "Google Drive" |
| 49 | src/app/main.cpp:1713 | ensureDriveLoginSimple | message | "Sem rede" |
| 50 | src/app/main.cpp:1718 | ensureDriveLoginSimple | message | "Conectar" |
| 51 | src/app/main.cpp:1723 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 52 | src/app/main.cpp:1725 | ensureDriveLoginSimple | message | "Conectar" |
| 53 | src/app/main.cpp:1754 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 54 | src/app/main.cpp:1755 | ensureDriveLoginSimple | drawWrapped | fM |
| 55 | src/app/main.cpp:1757 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 56 | src/app/main.cpp:1759 | ensureDriveLoginSimple | drawWrapped | fM |
| 57 | src/app/main.cpp:1762 | ensureDriveLoginSimple | drawText | info.userCode |
| 58 | src/app/main.cpp:1763 | ensureDriveLoginSimple | drawWrapped | fS |
| 59 | src/app/main.cpp:1766 | ensureDriveLoginSimple | drawWrapped | fS |
| 60 | src/app/main.cpp:1770 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 61 | src/app/main.cpp:1775 | ensureDriveLoginSimple | message | "Conectar" |
| 62 | src/app/main.cpp:1786 | addPickedFiles | message | "Sem rede" |
| 63 | src/app/main.cpp:1790 | addPickedFiles | message | "Liberar arquivos" |
| 64 | src/app/main.cpp:1796 | addPickedFiles | message | "Liberar arquivos" |
| 65 | src/app/main.cpp:1825 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 66 | src/app/main.cpp:1829 | addPickedFiles | drawWrapped | fM |
| 67 | src/app/main.cpp:1832 | addPickedFiles | drawText | url |
| 68 | src/app/main.cpp:1833 | addPickedFiles | drawWrapped | fM |
| 69 | src/app/main.cpp:1835 | addPickedFiles | drawWrapped | fS |
| 70 | src/app/main.cpp:1837 | addPickedFiles | drawWrapped | fS |
| 71 | src/app/main.cpp:1841 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 72 | src/app/main.cpp:1843 | addPickedFiles | drawText | "B  Cancelar" |
| 73 | src/app/main.cpp:1854 | addPickedFiles | message | "Liberar arquivos" |
| 74 | src/app/main.cpp:1856 | addPickedFiles | message | "Liberar arquivos" |
| 75 | src/app/main.cpp:1868 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 76 | src/app/main.cpp:1907 | toggleDrive | message | "Google Drive" |
| 77 | src/app/main.cpp:2064 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 78 | src/app/main.cpp:2069 | askArchivePassword | modal | "Senha incorreta" |
| 79 | src/app/main.cpp:2078 | doExtractZip | message | "ZIP" |
| 80 | src/app/main.cpp:2081 | doExtractZip | message | "Espaço insuficiente" |
| 81 | src/app/main.cpp:2089 | doExtractZip | modal | "ZIP com senha" |
| 82 | src/app/main.cpp:2112 | doExtractZip | drawProgressOverlay |  |
| 83 | src/app/main.cpp:2123 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 84 | src/app/main.cpp:2125 | doExtractZip | message | "Concluído" |
| 85 | src/app/main.cpp:2131 | doCompressZip | message | "ZIP" |
| 86 | src/app/main.cpp:2151 | doCompressZip | message | "Cancelado" |
| 87 | src/app/main.cpp:2154 | doCompressZip | message | "Erro ao compactar" |
| 88 | src/app/main.cpp:2163 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 89 | src/app/main.cpp:2166 | open7z | modal | "7z com senha" |
| 90 | src/app/main.cpp:2173 | open7z | message | "7z" |
| 91 | src/app/main.cpp:2177 | open7z | message | "7z" |
| 92 | src/app/main.cpp:2180 | open7z | message | "7z" |
| 93 | src/app/main.cpp:2202 | doExtract7z | message | "Espaço insuficiente" |
| 94 | src/app/main.cpp:2209 | doExtract7z | modal | "7z com senha" |
| 95 | src/app/main.cpp:2214 | doExtract7z | message | "7z" |
| 96 | src/app/main.cpp:2240 | doExtract7z | drawProgressOverlay |  |
| 97 | src/app/main.cpp:2247 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 98 | src/app/main.cpp:2250 | doExtract7z | message | "Concluído" |
| 99 | src/app/main.cpp:2259 | show7zInfo | message | baseName(path) |
| 100 | src/app/main.cpp:2268 | showZipInfo | message | "ZIP" |
| 101 | src/app/main.cpp:2269 | showZipInfo | message | baseName(zipPath) |
| 102 | src/app/main.cpp:2302 | openLocalRar | message | "RAR" |
| 103 | src/app/main.cpp:2315 | openLocalRar | modal | "Arquivo RAR" |
| 104 | src/app/main.cpp:2316 | openLocalRar | modal | "Arquivo RAR" |
| 105 | src/app/main.cpp:2323 | openLocalRar | message | "RAR" |
| 106 | src/app/main.cpp:2345 | openLocalRar | drawProgressOverlay |  |
| 107 | src/app/main.cpp:2356 | openLocalRar | message | "Extração concluída" |
| 108 | src/app/main.cpp:2358 | openLocalRar | message | "Cancelado" |
| 109 | src/app/main.cpp:2360 | openLocalRar | message | "Senha não aceita" |
| 110 | src/app/main.cpp:2362 | openLocalRar | message | "RAR não compatível" |
| 111 | src/app/main.cpp:2364 | openLocalRar | message | "Falta uma parte" |
| 112 | src/app/main.cpp:2366 | openLocalRar | message | "Destino já existe" |
| 113 | src/app/main.cpp:2368 | openLocalRar | message | "Erro ao gravar" |
| 114 | src/app/main.cpp:2370 | openLocalRar | message | "Erro ao extrair" |
| 115 | src/app/main.cpp:2440 | doProperties | message | title |
| 116 | src/app/main.cpp:2442 | doProperties | message | title |
| 117 | src/app/main.cpp:2454 | doProperties | message | "Cálculo não concluído" |
| 118 | src/app/main.cpp:2458 | doProperties | message | title |
| 119 | src/app/main.cpp:2463 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 120 | src/app/main.cpp:2470 | doSpaceAnalyzer | message | "Índice não concluído" |
| 121 | src/app/main.cpp:2476 | doSpaceAnalyzer | message | "Análise não concluída" |
| 122 | src/app/main.cpp:2480 | doSpaceAnalyzer | message | "Análise não concluída" |
| 123 | src/app/main.cpp:2484 | doSpaceAnalyzer | message | "Erro" |
| 124 | src/app/main.cpp:2487 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 125 | src/app/main.cpp:2495 | std::sort | modal | "Maiores itens" |
| 126 | src/app/main.cpp:2513 | doCopyMove | message | "Aviso" |
| 127 | src/app/main.cpp:2518 | doCopyMove | message | "Movimentação protegida" |
| 128 | src/app/main.cpp:2522 | doCopyMove | message | "Aviso" |
| 129 | src/app/main.cpp:2540 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 130 | src/app/main.cpp:2547 | doCopyMove | message | "Google Drive" |
| 131 | src/app/main.cpp:2562 | doCopyMove | message | "Cancelado" |
| 132 | src/app/main.cpp:2628 | doCopyMove | message | "Cancelado" |
| 133 | src/app/main.cpp:2632 | doCopyMove | message | "Atenção" |
| 134 | src/app/main.cpp:2634 | doCopyMove | message | "Concluído" |
| 135 | src/app/main.cpp:2659 | doDelete | modal | "Apagar" |
| 136 | src/app/main.cpp:2660 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 137 | src/app/main.cpp:2665 | doDelete | message | "Atenção" |
| 138 | src/app/main.cpp:2668 | doDelete | modal | "Apagar" |
| 139 | src/app/main.cpp:2671 | doDelete | modal | "Pasta importante" |
| 140 | src/app/main.cpp:2682 | doDelete | message | "Exclusão incompleta" |
| 141 | src/app/main.cpp:2695 | doRename | message | "Nome inválido" |
| 142 | src/app/main.cpp:2698 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 143 | src/app/main.cpp:2699 | doRename | message | "Erro" |
| 144 | src/app/main.cpp:2701 | doRename | message | "Já existe" |
| 145 | src/app/main.cpp:2703 | doRename | message | "Erro" |
| 146 | src/app/main.cpp:2717 | doMkdir | message | "Nome inválido" |
| 147 | src/app/main.cpp:2719 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 148 | src/app/main.cpp:2721 | doMkdir | message | "Erro" |
| 149 | src/app/main.cpp:2723 | doMkdir | message | "Erro" |
| 150 | src/app/main.cpp:2737 | launchNro | message | "Não disponível" |
| 151 | src/app/main.cpp:2745 | launchNro | message | "Não foi possível abrir" |
| 152 | src/app/main.cpp:2759 | installNroFromSd | message | "Nome inválido" |
| 153 | src/app/main.cpp:2763 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 154 | src/app/main.cpp:2789 | installNroFromSd | drawProgressOverlay |  |
| 155 | src/app/main.cpp:2799 | installNroFromSd | message | "Homebrew instalado" |
| 156 | src/app/main.cpp:2804 | installNroFromSd | message | "Instalação cancelada" |
| 157 | src/app/main.cpp:2806 | installNroFromSd | message | "Nome em uso" |
| 158 | src/app/main.cpp:2808 | installNroFromSd | message | "NRO inválido" |
| 159 | src/app/main.cpp:2811 | installNroFromSd | message | "Falha de leitura" |
| 160 | src/app/main.cpp:2813 | installNroFromSd | message | "Não foi possível instalar" |
| 161 | src/app/main.cpp:2824 | openCur | message | "Limite da navegação" |
| 162 | src/app/main.cpp:2840 | openCur | modal | "Arquivo ZIP" |
| 163 | src/app/main.cpp:2841 | openCur | modal | "Arquivo ZIP" |
| 164 | src/app/main.cpp:2846 | openCur | message | "ZIP" |
| 165 | src/app/main.cpp:2850 | openCur | message | "7z dividido" |
| 166 | src/app/main.cpp:2852 | openCur | modal | "Arquivo 7z" |
| 167 | src/app/main.cpp:2853 | openCur | modal | "Arquivo 7z" |
| 168 | src/app/main.cpp:2858 | openCur | message | "7z" |
| 169 | src/app/main.cpp:2869 | openCur | modal | "Homebrew (.nro)" |
| 170 | src/app/main.cpp:2877 | openCur | message | e.name |
| 171 | src/app/main.cpp:2879 | openCur | message | e.name |
| 172 | src/app/main.cpp:2935 | openFreshDrivePanel | message | "Google Drive" |
| 173 | src/app/main.cpp:2948 | logoutAll | message | "Google Drive" |
| 174 | src/app/main.cpp:2958 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 175 | src/app/main.cpp:2974 | removePickedFlow | message | "Tirar do aplicativo" |
| 176 | src/app/main.cpp:2979 | removePickedFlow | modal | "Tirar do aplicativo" |
| 177 | src/app/main.cpp:2983 | removePickedFlow | message | "Google Drive" |
| 178 | src/app/main.cpp:3032 | cloudMenu | modal | "Google Drive e conta" |
| 179 | src/app/main.cpp:3039 | cloudMenu | message | "Conta preservada" |
| 180 | src/app/main.cpp:3046 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 181 | src/app/main.cpp:3048 | cloudMenu | message | "Google Drive" |
| 182 | src/app/main.cpp:3053 | cloudMenu | modal | "Conectar" |
| 183 | src/app/main.cpp:3075 | cloudMenu | message | "Google Drive" |
| 184 | src/app/main.cpp:3078 | cloudMenu | modal | "Desconectar conta" |
| 185 | src/app/main.cpp:3081 | cloudMenu | modal | "Trocar de conta" |
| 186 | src/app/main.cpp:3086 | cloudMenu | modal | "Esquecer esta conta" |
| 187 | src/app/main.cpp:3088 | cloudMenu | message | "Google Drive" |
| 188 | src/app/main.cpp:3097 | goToPath | message | "Pasta não encontrada" |
| 189 | src/app/main.cpp:3112 | clearFavorites | modal | "Limpar favoritos" |
| 190 | src/app/main.cpp:3117 | clearFavorites | message | "Favoritos preservados" |
| 191 | src/app/main.cpp:3123 | clearFavorites | message | "Favoritos preservados" |
| 192 | src/app/main.cpp:3129 | clearFavorites | message | "Favoritos" |
| 193 | src/app/main.cpp:3135 | favoritesList | message | "Favoritos" |
| 194 | src/app/main.cpp:3139 | favoritesList | modal | "Favoritos" |
| 195 | src/app/main.cpp:3147 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 196 | src/app/main.cpp:3160 | historyList | message | "Pastas recentes" |
| 197 | src/app/main.cpp:3166 | historyList | modal | "Pastas recentes" |
| 198 | src/app/main.cpp:3173 | historyList | modal | "Limpar o histórico" |
| 199 | src/app/main.cpp:3192 | favMenu | modal | "Favoritos e histórico" |
| 200 | src/app/main.cpp:3199 | favMenu | message | "Favoritos" |
| 201 | src/app/main.cpp:3203 | favMenu | message | "Favoritos" |
| 202 | src/app/main.cpp:3208 | favMenu | message | "Favoritos" |
| 203 | src/app/main.cpp:3226 | sortMenu | modal | "Ordenar e buscar" |
| 204 | src/app/main.cpp:3252 | sortMenu | message | "Diagnóstico de tamanhos" |
| 205 | src/app/main.cpp:3274 | selectionMenu | modal | "Opções de seleção" |
| 206 | src/app/main.cpp:3315 | enqueueTransfer | message | "Fila local" |
| 207 | src/app/main.cpp:3322 | enqueueTransfer | message | "Fila local" |
| 208 | src/app/main.cpp:3326 | enqueueTransfer | message | "Fila" |
| 209 | src/app/main.cpp:3328 | enqueueTransfer | message | "Fila" |
| 210 | src/app/main.cpp:3331 | enqueueTransfer | message | "Fila cheia" |
| 211 | src/app/main.cpp:3339 | enqueueTransfer | message | "Adicionado à fila" |
| 212 | src/app/main.cpp:3343 | runTransferQueue | message | "Fila vazia" |
| 213 | src/app/main.cpp:3372 | runTransferQueue | message | "Fila interrompida" |
| 214 | src/app/main.cpp:3374 | runTransferQueue | message | "Fila concluída" |
| 215 | src/app/main.cpp:3390 | transferQueueMenu | modal | "Fila de transferências" |
| 216 | src/app/main.cpp:3404 | transferQueueMenu | message | "Fila vazia" |
| 217 | src/app/main.cpp:3413 | transferQueueMenu | modal | "Tarefas pendentes" |
| 218 | src/app/main.cpp:3416 | transferQueueMenu | modal | "Limpar fila" |
| 219 | src/app/main.cpp:3419 | transferQueueMenu | message | "Fila limpa" |
| 220 | src/app/main.cpp:3426 | networkDiagnostic | message | "Diagnóstico de rede" |
| 221 | src/app/main.cpp:3428 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 222 | src/app/main.cpp:3439 | wifiMenu | modal | "Servidor FTP" |
| 223 | src/app/main.cpp:3450 | wifiMenu | modal | "Autorizar FTP" |
| 224 | src/app/main.cpp:3457 | wifiMenu | message | "FTP indisponível" |
| 225 | src/app/main.cpp:3462 | wifiMenu | modal | "Servidor FTP ativo" |
| 226 | src/app/main.cpp:3468 | wifiMenu | modal | "Parar servidor FTP" |
| 227 | src/app/main.cpp:3488 | downloadsMenu | message | "Downloads do Drive" |
| 228 | src/app/main.cpp:3505 | downloadsMenu | modal | "Downloads do Drive" |
| 229 | src/app/main.cpp:3514 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 230 | src/app/main.cpp:3519 | downloadsMenu | modal | "Download do Google Drive" |
| 231 | src/app/main.cpp:3544 | downloadsMenu | message | "Downloads do Drive" |
| 232 | src/app/main.cpp:3548 | downloadsMenu | message | "Downloads do Drive" |
| 233 | src/app/main.cpp:3601 | logsMenu | modal | "Migração e logs" |
| 234 | src/app/main.cpp:3607 | logsMenu | message | "Detalhes técnicos" |
| 235 | src/app/main.cpp:3613 | logsMenu | message | "Verificação adiada" |
| 236 | src/app/main.cpp:3637 | logsMenu | message | "Verificação da migração" |
| 237 | src/app/main.cpp:3641 | executablePath | message | "Caminho do NRO em execução" |
| 238 | src/app/main.cpp:3645 | buildMenu | modal | "Versão e diagnósticos" |
| 239 | src/app/main.cpp:3655 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 240 | src/app/main.cpp:3661 | buildMenu | message | "Cópias do aplicativo" |
| 241 | src/app/main.cpp:3673 | buildMenu | modal | "Cópias do aplicativo" |
| 242 | src/app/main.cpp:3685 | buildMenu | message | "Metadados da cópia" |
| 243 | src/app/main.cpp:3731 | performUpdateAction | message | "Consulta não executada" |
| 244 | src/app/main.cpp:3737 | performUpdateAction | modal | "Verificar atualizações" |
| 245 | src/app/main.cpp:3747 | performUpdateAction | message | "Notas da versão" |
| 246 | src/app/main.cpp:3749 | performUpdateAction | modal | "Baixar atualização" |
| 247 | src/app/main.cpp:3753 | performUpdateAction | message | "Atualizações" |
| 248 | src/app/main.cpp:3760 | performUpdateAction | message | "Instalação bloqueada" |
| 249 | src/app/main.cpp:3763 | performUpdateAction | message | "Atualizações" |
| 250 | src/app/main.cpp:3765 | performUpdateAction | message | "Canal diferente" |
| 251 | src/app/main.cpp:3766 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 252 | src/app/main.cpp:3772 | performUpdateAction | message | "Auxiliar inválido" |
| 253 | src/app/main.cpp:3786 | performUpdateAction | message | "Recuperar versão anterior" |
| 254 | src/app/main.cpp:3795 | performUpdateAction | message | "Atualizações" |
| 255 | src/app/main.cpp:3797 | performUpdateAction | modal | "Canal de atualização" |
| 256 | src/app/main.cpp:3802 | performUpdateAction | message | "Atualizações" |
| 257 | src/app/main.cpp:3812 | updatesMenu | modal | "Atualizações" |
| 258 | src/app/main.cpp:3830 | updatesMenu | message | "Informações técnicas" |
| 259 | src/app/main.cpp:3834 | updatesMenu | modal | "Download e instalação" |
| 260 | src/app/main.cpp:3908 | installJobs | modal | "Instalar jogo" |
| 261 | src/app/main.cpp:3965 | installJobs | modal | "Assinatura não confere" |
| 262 | src/app/main.cpp:4071 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 263 | src/app/main.cpp:4074 | downloadLinkToCard | message | "Link não aceito" |
| 264 | src/app/main.cpp:4078 | downloadLinkToCard | message | "Downloads" |
| 265 | src/app/main.cpp:4082 | downloadLinkToCard | message | "Arquivo já existe" |
| 266 | src/app/main.cpp:4092 | downloadLinkToCard | message | "Download diferente" |
| 267 | src/app/main.cpp:4096 | downloadLinkToCard | modal | "Continuar download" |
| 268 | src/app/main.cpp:4104 | downloadLinkToCard | message | "Espaço insuficiente" |
| 269 | src/app/main.cpp:4110 | downloadLinkToCard | message | "Erro" |
| 270 | src/app/main.cpp:4120 | downloadLinkToCard | message | "Erro" |
| 271 | src/app/main.cpp:4124 | downloadLinkToCard | message | "Erro" |
| 272 | src/app/main.cpp:4183 | downloadLinkToCard | message | "Erro" |
| 273 | src/app/main.cpp:4219 | installWait | showBusy | {title, status, ""} |
| 274 | src/app/main.cpp:4227 | pickGames | modal | title |
| 275 | src/app/main.cpp:4235 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 276 | src/app/main.cpp:4248 | installFromLocalNetwork | message | "Rede local" |
| 277 | src/app/main.cpp:4252 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 278 | src/app/main.cpp:4253 | installFromLocalNetwork | message | "Rede local" |
| 279 | src/app/main.cpp:4278 | installFromUsbCable | message | "Cabo USB" |
| 280 | src/app/main.cpp:4323 | queueJobs | message | "Fila de instalação" |
| 281 | src/app/main.cpp:4354 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 282 | src/app/main.cpp:4363 | installOrQueue | modal | "Instalar jogo" |
| 283 | src/app/main.cpp:4410 | installQueueMenu | modal | "Fila de instalação" |
| 284 | src/app/main.cpp:4414 | installQueueMenu | modal | "Esvaziar a fila" |
| 285 | src/app/main.cpp:4428 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 286 | src/app/main.cpp:4442 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 287 | src/app/main.cpp:4445 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 288 | src/app/main.cpp:4446 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 289 | src/app/main.cpp:4498 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 290 | src/app/main.cpp:4501 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 291 | src/app/main.cpp:4519 | installFromUsbDrive | message | "HD ou pendrive" |
| 292 | src/app/main.cpp:4524 | installFromUsbDrive | modal | "HD ou pendrive" |
| 293 | src/app/main.cpp:4550 | installFromUsbDrive | modal | drives\[which\].label |
| 294 | src/app/main.cpp:4595 | installFromPhoneBrowser | message | "Navegador do celular" |
| 295 | src/app/main.cpp:4598 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 296 | src/app/main.cpp:4626 | moveInstalledGame | message | "Mover jogo" |
| 297 | src/app/main.cpp:4629 | moveInstalledGame | modal | "Mover jogo" |
| 298 | src/app/main.cpp:4654 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 299 | src/app/main.cpp:4695 | backupSaveToCard | message | "Backup do save" |
| 300 | src/app/main.cpp:4703 | backupSaveToCard | message | "Backup do save" |
| 301 | src/app/main.cpp:4704 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4710 | restoreSaveFrom | modal | "Restaurar save" |
| 303 | src/app/main.cpp:4717 | restoreSaveFrom | message | "Restaurar save" |
| 304 | src/app/main.cpp:4736 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 305 | src/app/main.cpp:4746 | driveSavesFolder | message | "Google Drive" |
| 306 | src/app/main.cpp:4751 | driveSavesFolder | message | "Google Drive" |
| 307 | src/app/main.cpp:4782 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 308 | src/app/main.cpp:4789 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 309 | src/app/main.cpp:4791 | restoreFromDrive | message | "Google Drive" |
| 310 | src/app/main.cpp:4797 | std::sort | message | "Saves no Google Drive" |
| 311 | src/app/main.cpp:4800 | std::sort | modal | "Restaurar do Google Drive" |
| 312 | src/app/main.cpp:4825 | std::sort | message | "Google Drive" |
| 313 | src/app/main.cpp:4833 | saveActions | modal | "Save: " + gameName |
| 314 | src/app/main.cpp:4843 | saveActions | message | "Restaurar save" |
| 315 | src/app/main.cpp:4846 | saveActions | modal | "Restaurar do cartão" |
| 316 | src/app/main.cpp:4853 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 317 | src/app/main.cpp:4856 | savesMenuFiltered | message | "Saves" |
| 318 | src/app/main.cpp:4869 | std::sort | message | "Saves" |
| 319 | src/app/main.cpp:4875 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 320 | src/app/main.cpp:4888 | installMenu | modal | "Instalar jogos" |
| 321 | src/app/main.cpp:4903 | installMenu | message | "Atualizações e DLCs" |
| 322 | src/app/main.cpp:4930 | queueSelectedGames | message | "Fila de instalação" |
| 323 | src/app/main.cpp:4939 | installSelectedGames | message | "Instalar jogo" |
| 324 | src/app/main.cpp:4956 | extractSelectedZips | message | "ZIP" |
| 325 | src/app/main.cpp:4962 | extractSelectedZips | message | "ZIP" |
| 326 | src/app/main.cpp:4968 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 327 | src/app/main.cpp:4971 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 328 | src/app/main.cpp:4976 | extractSelectedZips | message | "ZIP" |
| 329 | src/app/main.cpp:5037 | ~Reset | modal | "Durante a operação" |
| 330 | src/app/main.cpp:5049 | ~Reset | message | "Operação em andamento" |
| 331 | src/app/main.cpp:5058 | ~Reset | message | "Operação em andamento" |
| 332 | src/app/main.cpp:5092 | freeSpaceMenu | modal | "Liberar espaço" |
| 333 | src/app/main.cpp:5098 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 334 | src/app/main.cpp:5127 | freeSpaceMenu | message | "Restos" |
| 335 | src/app/main.cpp:5136 | freeSpaceMenu | modal | "Apagar os restos?" |
| 336 | src/app/main.cpp:5143 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 337 | src/app/main.cpp:5154 | freeSpaceMenu | message | "Liberar espaço" |
| 338 | src/app/main.cpp:5181 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 339 | src/app/main.cpp:5220 | systemMenu | modal | "Sistema" |
| 340 | src/app/main.cpp:5247 | systemMenu | message | "Conferir jogos" |
| 341 | src/app/main.cpp:5300 | drawTiles | drawText | tiles\[i\].title |
| 342 | src/app/main.cpp:5306 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 343 | src/app/main.cpp:5312 | drawTiles | drawText | tiles\[i\].badge |
| 344 | src/app/main.cpp:5328 | drawScreenHeader | drawText | title |
| 345 | src/app/main.cpp:5329 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 346 | src/app/main.cpp:5334 | drawScreenHeader | drawText | "microSD" |
| 347 | src/app/main.cpp:5335 | drawScreenHeader | drawText | t |
| 348 | src/app/main.cpp:5356 | drawCoffeeButton | drawText | kCoffee.label |
| 349 | src/app/main.cpp:5359 | drawCoffeeButton | drawText | "Y" |
| 350 | src/app/main.cpp:5368 | drawHomeExitButton | drawText | kHomeExit.label |
| 351 | src/app/main.cpp:5460 | tileScreen | drawText | g_hint |
| 352 | src/app/main.cpp:5508 | phoneWait | modal | "Parar o envio?" |
| 353 | src/app/main.cpp:5531 | phoneWait | drawWrapped | fXS |
| 354 | src/app/main.cpp:5533 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 355 | src/app/main.cpp:5534 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 356 | src/app/main.cpp:5535 | phoneWait | drawText | "ou digite no navegador:" |
| 357 | src/app/main.cpp:5537 | phoneWait | drawText | status.address |
| 358 | src/app/main.cpp:5538 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 359 | src/app/main.cpp:5539 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 360 | src/app/main.cpp:5541 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 361 | src/app/main.cpp:5545 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 362 | src/app/main.cpp:5553 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 363 | src/app/main.cpp:5554 | phoneWait | drawText | "Último: " + status.received.back() |
| 364 | src/app/main.cpp:5556 | phoneWait | drawText | "Esperando o celular..." |
| 365 | src/app/main.cpp:5559 | phoneWait | drawText | "B  Desligar" |
| 366 | src/app/main.cpp:5574 | receiveServerAddress | message | "Rede local" |
| 367 | src/app/main.cpp:5597 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5617 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5621 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5765 | downloadTorrentMeta | message | "Downloads" |
| 371 | src/app/main.cpp:5860 | downloadTorrentMeta | message | "Downloads" |
| 372 | src/app/main.cpp:5933 | addLinkUrl | message | "Downloads" |
| 373 | src/app/main.cpp:5938 | addLinkUrl | message | "Downloads" |
| 374 | src/app/main.cpp:5952 | openTorrentFile | message | "Downloads" |
| 375 | src/app/main.cpp:5959 | openTorrentFile | message | "Downloads" |
| 376 | src/app/main.cpp:5976 | addFromTorrent | modal | "Downloads" |
| 377 | src/app/main.cpp:6015 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 378 | src/app/main.cpp:6018 | addFilesWizard | message | "Apagar do cartão" |
| 379 | src/app/main.cpp:6034 | themeSaved | message | "Tema aplicado" |
| 380 | src/app/main.cpp:6036 | themeSaved | message | "Tema aplicado" |
| 381 | src/app/main.cpp:6082 | themePicker | drawText | "Tema" |
| 382 | src/app/main.cpp:6083 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 383 | src/app/main.cpp:6100 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 384 | src/app/main.cpp:6101 | themePicker | drawText | "em uso" |
| 385 | src/app/main.cpp:6119 | languagePicker | modal | "Idioma" |
| 386 | src/app/main.cpp:6196 | welcomeTour | drawText | pages\[page\].title |
| 387 | src/app/main.cpp:6197 | welcomeTour | drawWrapped | fM |
| 388 | src/app/main.cpp:6201 | welcomeTour | drawText | "Pular" |
| 389 | src/app/main.cpp:6203 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 390 | src/app/main.cpp:6215 | settingsMenu | modal | "Configurações" |
| 391 | src/app/main.cpp:6755 | drawPaneHeading | drawText | text |
| 392 | src/app/main.cpp:6769 | drawStoreCover | drawText | "Sem capa" |
| 393 | src/app/main.cpp:6773 | drawStoreCover | drawText | "Carregando a capa" |
| 394 | src/app/main.cpp:6864 | storePanel | drawText | group.second |
| 395 | src/app/main.cpp:6878 | storePanel | drawText | rows\[size_t(i)\].title |
| 396 | src/app/main.cpp:6879 | storePanel | drawText | rows\[size_t(i)\].subtitle |
| 397 | src/app/main.cpp:6882 | storePanel | drawText | rows\[size_t(i)\].title |
| 398 | src/app/main.cpp:6883 | storePanel | drawText | rows\[size_t(i)\].badge |
| 399 | src/app/main.cpp:6898 | storePanel | drawText | pill |
| 400 | src/app/main.cpp:6900 | storePanel | drawText | row.title |
| 401 | src/app/main.cpp:6901 | storePanel | drawWrapped | fXS |
| 402 | src/app/main.cpp:6905 | storePanel | drawText | "A" |
| 403 | src/app/main.cpp:6906 | storePanel | drawText | panel.open |
| 404 | src/app/main.cpp:6912 | storePanel | drawText | text.first |
| 405 | src/app/main.cpp:6913 | storePanel | drawWrapped | fS |
| 406 | src/app/main.cpp:6923 | storePanel | drawText | game.title |
| 407 | src/app/main.cpp:6924 | storePanel | drawText | game.size |
| 408 | src/app/main.cpp:6944 | storePanel | drawText | badge |
| 409 | src/app/main.cpp:6947 | storePanel | drawText | cards\[size_t(i)\].title |
| 410 | src/app/main.cpp:6948 | storePanel | drawWrapped | fXS |
| 411 | src/app/main.cpp:6979 | storeQueuePanel | modal | "Fila de downloads" |
| 412 | src/app/main.cpp:7022 | storeQueuePanel | message | "Fila de downloads" |
| 413 | src/app/main.cpp:7296 | storeScreen | modal | "Exibição" |
| 414 | src/app/main.cpp:7409 | storeScreen | message | "Detalhe indisponível" |
| 415 | src/app/main.cpp:7582 | storeScreen | drawText | l == 2 && lines.size() > 3 ? lines\[l\] + "…" : lines\[l\] |
| 416 | src/app/main.cpp:7583 | storeScreen | drawText | g.genre |
| 417 | src/app/main.cpp:7588 | storeScreen | drawText | g.imageFormat |
| 418 | src/app/main.cpp:7591 | storeScreen | drawText | g.size |
| 419 | src/app/main.cpp:7592 | storeScreen | drawText | g.year |
| 420 | src/app/main.cpp:7606 | storeScreen | drawText | "Baixar torrente" |
| 421 | src/app/main.cpp:7612 | storeScreen | drawText | state == UpdateStatus::UpToDate ? "ATUALIZADO" : state == UpdateStatus::UpdateAvailable ? "ATUALIZAR"                          : state == UpdateStatus::NoVersion ? "SEM VERSÃO" : "Não instalado" |
| 422 | src/app/main.cpp:7622 | storeScreen | drawText | line |
| 423 | src/app/main.cpp:7634 | storeScreen | drawText | text |
| 424 | src/app/main.cpp:7665 | storeScreen | drawText | facts\[i\].first |
| 425 | src/app/main.cpp:7666 | storeScreen | drawText | facts\[i\].second |
| 426 | src/app/main.cpp:7690 | storeScreen | drawText | line |
| 427 | src/app/main.cpp:7699 | storeScreen | drawText | title.titleId + (title.version.empty() ? "" : "  ·  v" + title.version) |
| 428 | src/app/main.cpp:7729 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 429 | src/app/main.cpp:7732 | installedGamesMenu | message | "Jogos instalados" |
| 430 | src/app/main.cpp:7806 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 431 | src/app/main.cpp:7824 | std::sort | modal | "Jogo instalado" |
| 432 | src/app/main.cpp:7828 | std::sort | modal | "Desinstalar tudo" |
| 433 | src/app/main.cpp:7831 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 434 | src/app/main.cpp:7835 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 435 | src/app/main.cpp:7840 | std::sort | message | "Desinstalar uma DLC" |
| 436 | src/app/main.cpp:7844 | std::sort | modal | "Desinstalar uma DLC" |
| 437 | src/app/main.cpp:7851 | std::sort | modal | "Desinstalar DLC" |
| 438 | src/app/main.cpp:7854 | std::sort | showBusy | {"Desinstalar DLC", name, ""} |
| 439 | src/app/main.cpp:7859 | std::sort | message | ok ? "DLC desinstalada" : "Desinstalar DLC" |
| 440 | src/app/main.cpp:7866 | std::sort | message | "Desinstalar atualização" |
| 441 | src/app/main.cpp:7867 | std::sort | modal | "Desinstalar atualização" |
| 442 | src/app/main.cpp:7870 | std::sort | showBusy | {"Desinstalar atualização", name, ""} |
| 443 | src/app/main.cpp:7874 | std::sort | message | ok ? "Atualização desinstalada" : "Desinstalar atualização" |
| 444 | src/app/main.cpp:7941 | homeScreen | message | "Operação em andamento" |
| 445 | src/app/main.cpp:7945 | homeScreen | message | "Operação em andamento" |
| 446 | src/app/main.cpp:7969 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 447 | src/app/main.cpp:8007 | clipCopy | message | "Movimentação protegida" |
| 448 | src/app/main.cpp:8029 | clipPaste | message | "Colar" |
| 449 | src/app/main.cpp:8102 | actionsMenu | modal | "Ações" |
| 450 | src/app/main.cpp:8111 | actionsMenu | modal | "Índice do microSD" |
| 451 | src/app/main.cpp:8127 | actionsMenu | message | "Seleção alterada" |
| 452 | src/app/main.cpp:8143 | actionsMenu | modal | "Compactar em ZIP" |
| 453 | src/app/main.cpp:8268 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 454 | src/app/main.cpp:8270 | initializeLocalUi | message | "Detalhes técnicos" |
| 455 | src/app/main.cpp:8409 | main | message | "Atualização não iniciada" |
| 456 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 457 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 458 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 459 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 460 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 461 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 462 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 463 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 464 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 465 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 466 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 467 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 468 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 469 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 470 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 471 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 472 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 473 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 474 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 475 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 476 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 477 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 478 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 479 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 480 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 481 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 482 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 483 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 484 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 485 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 486 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 487 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 488 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 489 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 490 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 491 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 492 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 493 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 494 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 495 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 496 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 497 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 498 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 499 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 500 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 501 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 502 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 503 | src/ui/operation_panel.cpp:114 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 504 | src/ui/operation_panel.cpp:119 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 505 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 506 | src/ui/operation_panel.cpp:158 | OperationPanel::draw | drawText | text |
| 507 | src/ui/operation_panel.cpp:165 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 508 | src/ui/operation_panel.cpp:169 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 509 | src/ui/renderer.cpp:518 | drawIcon | drawText | "?" |
| 510 | src/ui/renderer.cpp:595 | drawKeyHint | drawText | key |
| 511 | src/ui/renderer.cpp:597 | drawKeyHint | drawText | label |
| 512 | src/ui/renderer.cpp:675 | drawWrapped | drawText | lines\[i\] |
| 513 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 514 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 515 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 516 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 517 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
