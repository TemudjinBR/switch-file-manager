# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:623 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:628 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:634 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:636 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:644 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:645 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:654 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:655 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:681 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:688 | drawPane | drawText | db |
| 11 | src/app/main.cpp:691 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:693 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:716 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:723 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:731 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:736 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:737 | drawMain | drawText | t |
| 18 | src/app/main.cpp:757 | drawMain | drawText | text |
| 19 | src/app/main.cpp:783 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:977 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:989 | message | modal | title |
| 22 | src/app/main.cpp:1015 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1137 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1139 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1214 | drawTransferScreen | drawText | i == 1 && title.size() > 2 ? title\[i\] + "…" : title\[i\] |
| 26 | src/app/main.cpp:1217 | drawTransferScreen | drawText | g_transfer.stage |
| 27 | src/app/main.cpp:1219 | drawTransferScreen | drawText | line == std::string::npos ? g_transfer.note : g_pName.substr(line + 1) |
| 28 | src/app/main.cpp:1221 | drawTransferScreen | drawText | known ? std::to_string(int(ratio * 100)) + "%" : "—" |
| 29 | src/app/main.cpp:1222 | drawTransferScreen | drawText | known ? fmtSize(g_pDone) + " / " + fmtSize(g_pTotal) : g_pDone ? fmtSize(g_pDone) : "Tamanho ainda desconhecido" |
| 30 | src/app/main.cpp:1242 | drawTransferScreen | drawText | metrics\[i\].first |
| 31 | src/app/main.cpp:1243 | drawTransferScreen | drawText | metrics\[i\].second |
| 32 | src/app/main.cpp:1262 | drawTransferScreen | drawText | std::to_string(i + 1) |
| 33 | src/app/main.cpp:1263 | drawTransferScreen | drawText | steps\[i\] |
| 34 | src/app/main.cpp:1363 | tickProgress | message | "Detalhes da transferência" |
| 35 | src/app/main.cpp:1387 | tickProgress | drawProgressOverlay |  |
| 36 | src/app/main.cpp:1430 | drawStateScreen | drawText | view.title |
| 37 | src/app/main.cpp:1431 | drawStateScreen | drawWrapped | fS |
| 38 | src/app/main.cpp:1441 | drawStateScreen | drawText | std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%" |
| 39 | src/app/main.cpp:1442 | drawStateScreen | drawText | view.detail |
| 40 | src/app/main.cpp:1446 | drawStateScreen | drawText | view.keys\[0\].second |
| 41 | src/app/main.cpp:1448 | drawStateScreen | drawText | view.detail |
| 42 | src/app/main.cpp:1535 | driveNetworkPump | message | "Detalhes da operação" |
| 43 | src/app/main.cpp:1554 | awaitDrivePreparation | message | "Configuração protegida" |
| 44 | src/app/main.cpp:1559 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 45 | src/app/main.cpp:1655 | reloadBoth | modal | "Não dá para continuar" |
| 46 | src/app/main.cpp:1677 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 47 | src/app/main.cpp:1681 | driveLoad | message | "Google Drive" |
| 48 | src/app/main.cpp:1689 | driveLoad | message | "Google Drive" |
| 49 | src/app/main.cpp:1712 | ensureDriveLoginSimple | message | "Sem rede" |
| 50 | src/app/main.cpp:1717 | ensureDriveLoginSimple | message | "Conectar" |
| 51 | src/app/main.cpp:1722 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 52 | src/app/main.cpp:1724 | ensureDriveLoginSimple | message | "Conectar" |
| 53 | src/app/main.cpp:1753 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 54 | src/app/main.cpp:1754 | ensureDriveLoginSimple | drawWrapped | fM |
| 55 | src/app/main.cpp:1756 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 56 | src/app/main.cpp:1758 | ensureDriveLoginSimple | drawWrapped | fM |
| 57 | src/app/main.cpp:1761 | ensureDriveLoginSimple | drawText | info.userCode |
| 58 | src/app/main.cpp:1762 | ensureDriveLoginSimple | drawWrapped | fS |
| 59 | src/app/main.cpp:1765 | ensureDriveLoginSimple | drawWrapped | fS |
| 60 | src/app/main.cpp:1769 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 61 | src/app/main.cpp:1774 | ensureDriveLoginSimple | message | "Conectar" |
| 62 | src/app/main.cpp:1785 | addPickedFiles | message | "Sem rede" |
| 63 | src/app/main.cpp:1789 | addPickedFiles | message | "Liberar arquivos" |
| 64 | src/app/main.cpp:1795 | addPickedFiles | message | "Liberar arquivos" |
| 65 | src/app/main.cpp:1824 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 66 | src/app/main.cpp:1828 | addPickedFiles | drawWrapped | fM |
| 67 | src/app/main.cpp:1831 | addPickedFiles | drawText | url |
| 68 | src/app/main.cpp:1832 | addPickedFiles | drawWrapped | fM |
| 69 | src/app/main.cpp:1834 | addPickedFiles | drawWrapped | fS |
| 70 | src/app/main.cpp:1836 | addPickedFiles | drawWrapped | fS |
| 71 | src/app/main.cpp:1840 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 72 | src/app/main.cpp:1842 | addPickedFiles | drawText | "B  Cancelar" |
| 73 | src/app/main.cpp:1853 | addPickedFiles | message | "Liberar arquivos" |
| 74 | src/app/main.cpp:1855 | addPickedFiles | message | "Liberar arquivos" |
| 75 | src/app/main.cpp:1867 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 76 | src/app/main.cpp:1906 | toggleDrive | message | "Google Drive" |
| 77 | src/app/main.cpp:2063 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 78 | src/app/main.cpp:2068 | askArchivePassword | modal | "Senha incorreta" |
| 79 | src/app/main.cpp:2077 | doExtractZip | message | "ZIP" |
| 80 | src/app/main.cpp:2080 | doExtractZip | message | "Espaço insuficiente" |
| 81 | src/app/main.cpp:2088 | doExtractZip | modal | "ZIP com senha" |
| 82 | src/app/main.cpp:2111 | doExtractZip | drawProgressOverlay |  |
| 83 | src/app/main.cpp:2122 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 84 | src/app/main.cpp:2124 | doExtractZip | message | "Concluído" |
| 85 | src/app/main.cpp:2130 | doCompressZip | message | "ZIP" |
| 86 | src/app/main.cpp:2150 | doCompressZip | message | "Cancelado" |
| 87 | src/app/main.cpp:2153 | doCompressZip | message | "Erro ao compactar" |
| 88 | src/app/main.cpp:2162 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 89 | src/app/main.cpp:2165 | open7z | modal | "7z com senha" |
| 90 | src/app/main.cpp:2172 | open7z | message | "7z" |
| 91 | src/app/main.cpp:2176 | open7z | message | "7z" |
| 92 | src/app/main.cpp:2179 | open7z | message | "7z" |
| 93 | src/app/main.cpp:2201 | doExtract7z | message | "Espaço insuficiente" |
| 94 | src/app/main.cpp:2208 | doExtract7z | modal | "7z com senha" |
| 95 | src/app/main.cpp:2213 | doExtract7z | message | "7z" |
| 96 | src/app/main.cpp:2239 | doExtract7z | drawProgressOverlay |  |
| 97 | src/app/main.cpp:2246 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 98 | src/app/main.cpp:2249 | doExtract7z | message | "Concluído" |
| 99 | src/app/main.cpp:2258 | show7zInfo | message | baseName(path) |
| 100 | src/app/main.cpp:2267 | showZipInfo | message | "ZIP" |
| 101 | src/app/main.cpp:2268 | showZipInfo | message | baseName(zipPath) |
| 102 | src/app/main.cpp:2301 | openLocalRar | message | "RAR" |
| 103 | src/app/main.cpp:2314 | openLocalRar | modal | "Arquivo RAR" |
| 104 | src/app/main.cpp:2315 | openLocalRar | modal | "Arquivo RAR" |
| 105 | src/app/main.cpp:2322 | openLocalRar | message | "RAR" |
| 106 | src/app/main.cpp:2344 | openLocalRar | drawProgressOverlay |  |
| 107 | src/app/main.cpp:2355 | openLocalRar | message | "Extração concluída" |
| 108 | src/app/main.cpp:2357 | openLocalRar | message | "Cancelado" |
| 109 | src/app/main.cpp:2359 | openLocalRar | message | "Senha não aceita" |
| 110 | src/app/main.cpp:2361 | openLocalRar | message | "RAR não compatível" |
| 111 | src/app/main.cpp:2363 | openLocalRar | message | "Falta uma parte" |
| 112 | src/app/main.cpp:2365 | openLocalRar | message | "Destino já existe" |
| 113 | src/app/main.cpp:2367 | openLocalRar | message | "Erro ao gravar" |
| 114 | src/app/main.cpp:2369 | openLocalRar | message | "Erro ao extrair" |
| 115 | src/app/main.cpp:2439 | doProperties | message | title |
| 116 | src/app/main.cpp:2441 | doProperties | message | title |
| 117 | src/app/main.cpp:2453 | doProperties | message | "Cálculo não concluído" |
| 118 | src/app/main.cpp:2457 | doProperties | message | title |
| 119 | src/app/main.cpp:2462 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 120 | src/app/main.cpp:2469 | doSpaceAnalyzer | message | "Índice não concluído" |
| 121 | src/app/main.cpp:2475 | doSpaceAnalyzer | message | "Análise não concluída" |
| 122 | src/app/main.cpp:2479 | doSpaceAnalyzer | message | "Análise não concluída" |
| 123 | src/app/main.cpp:2483 | doSpaceAnalyzer | message | "Erro" |
| 124 | src/app/main.cpp:2486 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 125 | src/app/main.cpp:2494 | std::sort | modal | "Maiores itens" |
| 126 | src/app/main.cpp:2512 | doCopyMove | message | "Aviso" |
| 127 | src/app/main.cpp:2517 | doCopyMove | message | "Movimentação protegida" |
| 128 | src/app/main.cpp:2521 | doCopyMove | message | "Aviso" |
| 129 | src/app/main.cpp:2539 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 130 | src/app/main.cpp:2546 | doCopyMove | message | "Google Drive" |
| 131 | src/app/main.cpp:2561 | doCopyMove | message | "Cancelado" |
| 132 | src/app/main.cpp:2627 | doCopyMove | message | "Cancelado" |
| 133 | src/app/main.cpp:2631 | doCopyMove | message | "Atenção" |
| 134 | src/app/main.cpp:2633 | doCopyMove | message | "Concluído" |
| 135 | src/app/main.cpp:2658 | doDelete | modal | "Apagar" |
| 136 | src/app/main.cpp:2659 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 137 | src/app/main.cpp:2664 | doDelete | message | "Atenção" |
| 138 | src/app/main.cpp:2667 | doDelete | modal | "Apagar" |
| 139 | src/app/main.cpp:2670 | doDelete | modal | "Pasta importante" |
| 140 | src/app/main.cpp:2681 | doDelete | message | "Exclusão incompleta" |
| 141 | src/app/main.cpp:2694 | doRename | message | "Nome inválido" |
| 142 | src/app/main.cpp:2697 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 143 | src/app/main.cpp:2698 | doRename | message | "Erro" |
| 144 | src/app/main.cpp:2700 | doRename | message | "Já existe" |
| 145 | src/app/main.cpp:2702 | doRename | message | "Erro" |
| 146 | src/app/main.cpp:2716 | doMkdir | message | "Nome inválido" |
| 147 | src/app/main.cpp:2718 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 148 | src/app/main.cpp:2720 | doMkdir | message | "Erro" |
| 149 | src/app/main.cpp:2722 | doMkdir | message | "Erro" |
| 150 | src/app/main.cpp:2736 | launchNro | message | "Não disponível" |
| 151 | src/app/main.cpp:2744 | launchNro | message | "Não foi possível abrir" |
| 152 | src/app/main.cpp:2758 | installNroFromSd | message | "Nome inválido" |
| 153 | src/app/main.cpp:2762 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 154 | src/app/main.cpp:2788 | installNroFromSd | drawProgressOverlay |  |
| 155 | src/app/main.cpp:2798 | installNroFromSd | message | "Homebrew instalado" |
| 156 | src/app/main.cpp:2803 | installNroFromSd | message | "Instalação cancelada" |
| 157 | src/app/main.cpp:2805 | installNroFromSd | message | "Nome em uso" |
| 158 | src/app/main.cpp:2807 | installNroFromSd | message | "NRO inválido" |
| 159 | src/app/main.cpp:2810 | installNroFromSd | message | "Falha de leitura" |
| 160 | src/app/main.cpp:2812 | installNroFromSd | message | "Não foi possível instalar" |
| 161 | src/app/main.cpp:2823 | openCur | message | "Limite da navegação" |
| 162 | src/app/main.cpp:2839 | openCur | modal | "Arquivo ZIP" |
| 163 | src/app/main.cpp:2840 | openCur | modal | "Arquivo ZIP" |
| 164 | src/app/main.cpp:2845 | openCur | message | "ZIP" |
| 165 | src/app/main.cpp:2849 | openCur | message | "7z dividido" |
| 166 | src/app/main.cpp:2851 | openCur | modal | "Arquivo 7z" |
| 167 | src/app/main.cpp:2852 | openCur | modal | "Arquivo 7z" |
| 168 | src/app/main.cpp:2857 | openCur | message | "7z" |
| 169 | src/app/main.cpp:2868 | openCur | modal | "Homebrew (.nro)" |
| 170 | src/app/main.cpp:2876 | openCur | message | e.name |
| 171 | src/app/main.cpp:2878 | openCur | message | e.name |
| 172 | src/app/main.cpp:2925 | openFreshDrivePanel | message | "Google Drive" |
| 173 | src/app/main.cpp:2938 | logoutAll | message | "Google Drive" |
| 174 | src/app/main.cpp:2948 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 175 | src/app/main.cpp:2964 | removePickedFlow | message | "Tirar do aplicativo" |
| 176 | src/app/main.cpp:2969 | removePickedFlow | modal | "Tirar do aplicativo" |
| 177 | src/app/main.cpp:2973 | removePickedFlow | message | "Google Drive" |
| 178 | src/app/main.cpp:3022 | cloudMenu | modal | "Google Drive e conta" |
| 179 | src/app/main.cpp:3029 | cloudMenu | message | "Conta preservada" |
| 180 | src/app/main.cpp:3036 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 181 | src/app/main.cpp:3038 | cloudMenu | message | "Google Drive" |
| 182 | src/app/main.cpp:3043 | cloudMenu | modal | "Conectar" |
| 183 | src/app/main.cpp:3065 | cloudMenu | message | "Google Drive" |
| 184 | src/app/main.cpp:3068 | cloudMenu | modal | "Desconectar conta" |
| 185 | src/app/main.cpp:3071 | cloudMenu | modal | "Trocar de conta" |
| 186 | src/app/main.cpp:3076 | cloudMenu | modal | "Esquecer esta conta" |
| 187 | src/app/main.cpp:3078 | cloudMenu | message | "Google Drive" |
| 188 | src/app/main.cpp:3087 | goToPath | message | "Pasta não encontrada" |
| 189 | src/app/main.cpp:3102 | clearFavorites | modal | "Limpar favoritos" |
| 190 | src/app/main.cpp:3107 | clearFavorites | message | "Favoritos preservados" |
| 191 | src/app/main.cpp:3113 | clearFavorites | message | "Favoritos preservados" |
| 192 | src/app/main.cpp:3119 | clearFavorites | message | "Favoritos" |
| 193 | src/app/main.cpp:3125 | favoritesList | message | "Favoritos" |
| 194 | src/app/main.cpp:3129 | favoritesList | modal | "Favoritos" |
| 195 | src/app/main.cpp:3137 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 196 | src/app/main.cpp:3150 | historyList | message | "Pastas recentes" |
| 197 | src/app/main.cpp:3156 | historyList | modal | "Pastas recentes" |
| 198 | src/app/main.cpp:3163 | historyList | modal | "Limpar o histórico" |
| 199 | src/app/main.cpp:3182 | favMenu | modal | "Favoritos e histórico" |
| 200 | src/app/main.cpp:3189 | favMenu | message | "Favoritos" |
| 201 | src/app/main.cpp:3193 | favMenu | message | "Favoritos" |
| 202 | src/app/main.cpp:3198 | favMenu | message | "Favoritos" |
| 203 | src/app/main.cpp:3216 | sortMenu | modal | "Ordenar e buscar" |
| 204 | src/app/main.cpp:3242 | sortMenu | message | "Diagnóstico de tamanhos" |
| 205 | src/app/main.cpp:3264 | selectionMenu | modal | "Opções de seleção" |
| 206 | src/app/main.cpp:3305 | enqueueTransfer | message | "Fila local" |
| 207 | src/app/main.cpp:3312 | enqueueTransfer | message | "Fila local" |
| 208 | src/app/main.cpp:3316 | enqueueTransfer | message | "Fila" |
| 209 | src/app/main.cpp:3318 | enqueueTransfer | message | "Fila" |
| 210 | src/app/main.cpp:3321 | enqueueTransfer | message | "Fila cheia" |
| 211 | src/app/main.cpp:3329 | enqueueTransfer | message | "Adicionado à fila" |
| 212 | src/app/main.cpp:3333 | runTransferQueue | message | "Fila vazia" |
| 213 | src/app/main.cpp:3362 | runTransferQueue | message | "Fila interrompida" |
| 214 | src/app/main.cpp:3364 | runTransferQueue | message | "Fila concluída" |
| 215 | src/app/main.cpp:3380 | transferQueueMenu | modal | "Fila de transferências" |
| 216 | src/app/main.cpp:3394 | transferQueueMenu | message | "Fila vazia" |
| 217 | src/app/main.cpp:3403 | transferQueueMenu | modal | "Tarefas pendentes" |
| 218 | src/app/main.cpp:3406 | transferQueueMenu | modal | "Limpar fila" |
| 219 | src/app/main.cpp:3409 | transferQueueMenu | message | "Fila limpa" |
| 220 | src/app/main.cpp:3416 | networkDiagnostic | message | "Diagnóstico de rede" |
| 221 | src/app/main.cpp:3418 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 222 | src/app/main.cpp:3429 | wifiMenu | modal | "Servidor FTP" |
| 223 | src/app/main.cpp:3440 | wifiMenu | modal | "Autorizar FTP" |
| 224 | src/app/main.cpp:3447 | wifiMenu | message | "FTP indisponível" |
| 225 | src/app/main.cpp:3452 | wifiMenu | modal | "Servidor FTP ativo" |
| 226 | src/app/main.cpp:3458 | wifiMenu | modal | "Parar servidor FTP" |
| 227 | src/app/main.cpp:3478 | downloadsMenu | message | "Downloads do Drive" |
| 228 | src/app/main.cpp:3495 | downloadsMenu | modal | "Downloads do Drive" |
| 229 | src/app/main.cpp:3504 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 230 | src/app/main.cpp:3509 | downloadsMenu | modal | "Download do Google Drive" |
| 231 | src/app/main.cpp:3534 | downloadsMenu | message | "Downloads do Drive" |
| 232 | src/app/main.cpp:3538 | downloadsMenu | message | "Downloads do Drive" |
| 233 | src/app/main.cpp:3591 | logsMenu | modal | "Migração e logs" |
| 234 | src/app/main.cpp:3597 | logsMenu | message | "Detalhes técnicos" |
| 235 | src/app/main.cpp:3603 | logsMenu | message | "Verificação adiada" |
| 236 | src/app/main.cpp:3627 | logsMenu | message | "Verificação da migração" |
| 237 | src/app/main.cpp:3631 | executablePath | message | "Caminho do NRO em execução" |
| 238 | src/app/main.cpp:3635 | buildMenu | modal | "Versão e diagnósticos" |
| 239 | src/app/main.cpp:3645 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 240 | src/app/main.cpp:3651 | buildMenu | message | "Cópias do aplicativo" |
| 241 | src/app/main.cpp:3663 | buildMenu | modal | "Cópias do aplicativo" |
| 242 | src/app/main.cpp:3675 | buildMenu | message | "Metadados da cópia" |
| 243 | src/app/main.cpp:3721 | performUpdateAction | message | "Consulta não executada" |
| 244 | src/app/main.cpp:3727 | performUpdateAction | modal | "Verificar atualizações" |
| 245 | src/app/main.cpp:3737 | performUpdateAction | message | "Notas da versão" |
| 246 | src/app/main.cpp:3739 | performUpdateAction | modal | "Baixar atualização" |
| 247 | src/app/main.cpp:3743 | performUpdateAction | message | "Atualizações" |
| 248 | src/app/main.cpp:3750 | performUpdateAction | message | "Instalação bloqueada" |
| 249 | src/app/main.cpp:3753 | performUpdateAction | message | "Atualizações" |
| 250 | src/app/main.cpp:3755 | performUpdateAction | message | "Canal diferente" |
| 251 | src/app/main.cpp:3756 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 252 | src/app/main.cpp:3762 | performUpdateAction | message | "Auxiliar inválido" |
| 253 | src/app/main.cpp:3776 | performUpdateAction | message | "Recuperar versão anterior" |
| 254 | src/app/main.cpp:3785 | performUpdateAction | message | "Atualizações" |
| 255 | src/app/main.cpp:3787 | performUpdateAction | modal | "Canal de atualização" |
| 256 | src/app/main.cpp:3792 | performUpdateAction | message | "Atualizações" |
| 257 | src/app/main.cpp:3802 | updatesMenu | modal | "Atualizações" |
| 258 | src/app/main.cpp:3820 | updatesMenu | message | "Informações técnicas" |
| 259 | src/app/main.cpp:3824 | updatesMenu | modal | "Download e instalação" |
| 260 | src/app/main.cpp:3898 | installJobs | modal | "Instalar jogo" |
| 261 | src/app/main.cpp:3955 | installJobs | modal | "Assinatura não confere" |
| 262 | src/app/main.cpp:4061 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 263 | src/app/main.cpp:4064 | downloadLinkToCard | message | "Link não aceito" |
| 264 | src/app/main.cpp:4068 | downloadLinkToCard | message | "Downloads" |
| 265 | src/app/main.cpp:4072 | downloadLinkToCard | message | "Arquivo já existe" |
| 266 | src/app/main.cpp:4082 | downloadLinkToCard | message | "Download diferente" |
| 267 | src/app/main.cpp:4086 | downloadLinkToCard | modal | "Continuar download" |
| 268 | src/app/main.cpp:4094 | downloadLinkToCard | message | "Espaço insuficiente" |
| 269 | src/app/main.cpp:4100 | downloadLinkToCard | message | "Erro" |
| 270 | src/app/main.cpp:4110 | downloadLinkToCard | message | "Erro" |
| 271 | src/app/main.cpp:4114 | downloadLinkToCard | message | "Erro" |
| 272 | src/app/main.cpp:4173 | downloadLinkToCard | message | "Erro" |
| 273 | src/app/main.cpp:4209 | installWait | showBusy | {title, status, ""} |
| 274 | src/app/main.cpp:4217 | pickGames | modal | title |
| 275 | src/app/main.cpp:4225 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 276 | src/app/main.cpp:4238 | installFromLocalNetwork | message | "Rede local" |
| 277 | src/app/main.cpp:4242 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 278 | src/app/main.cpp:4243 | installFromLocalNetwork | message | "Rede local" |
| 279 | src/app/main.cpp:4268 | installFromUsbCable | message | "Cabo USB" |
| 280 | src/app/main.cpp:4313 | queueJobs | message | "Fila de instalação" |
| 281 | src/app/main.cpp:4344 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 282 | src/app/main.cpp:4353 | installOrQueue | modal | "Instalar jogo" |
| 283 | src/app/main.cpp:4400 | installQueueMenu | modal | "Fila de instalação" |
| 284 | src/app/main.cpp:4404 | installQueueMenu | modal | "Esvaziar a fila" |
| 285 | src/app/main.cpp:4418 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 286 | src/app/main.cpp:4432 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 287 | src/app/main.cpp:4435 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 288 | src/app/main.cpp:4436 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 289 | src/app/main.cpp:4488 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 290 | src/app/main.cpp:4491 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 291 | src/app/main.cpp:4509 | installFromUsbDrive | message | "HD ou pendrive" |
| 292 | src/app/main.cpp:4514 | installFromUsbDrive | modal | "HD ou pendrive" |
| 293 | src/app/main.cpp:4540 | installFromUsbDrive | modal | drives\[which\].label |
| 294 | src/app/main.cpp:4585 | installFromPhoneBrowser | message | "Navegador do celular" |
| 295 | src/app/main.cpp:4588 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 296 | src/app/main.cpp:4616 | moveInstalledGame | message | "Mover jogo" |
| 297 | src/app/main.cpp:4619 | moveInstalledGame | modal | "Mover jogo" |
| 298 | src/app/main.cpp:4644 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 299 | src/app/main.cpp:4650 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 300 | src/app/main.cpp:4653 | installedGamesMenu | message | "Jogos instalados" |
| 301 | src/app/main.cpp:4666 | std::sort | message | "Jogos instalados" |
| 302 | src/app/main.cpp:4667 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 303 | src/app/main.cpp:4674 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 304 | src/app/main.cpp:4690 | std::sort | modal | "Jogo instalado" |
| 305 | src/app/main.cpp:4693 | std::sort | modal | "Desinstalar jogo" |
| 306 | src/app/main.cpp:4696 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 307 | src/app/main.cpp:4700 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 308 | src/app/main.cpp:4745 | backupSaveToCard | message | "Backup do save" |
| 309 | src/app/main.cpp:4753 | backupSaveToCard | message | "Backup do save" |
| 310 | src/app/main.cpp:4754 | backupSaveToCard | message | "Backup do save" |
| 311 | src/app/main.cpp:4760 | restoreSaveFrom | modal | "Restaurar save" |
| 312 | src/app/main.cpp:4767 | restoreSaveFrom | message | "Restaurar save" |
| 313 | src/app/main.cpp:4786 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 314 | src/app/main.cpp:4796 | driveSavesFolder | message | "Google Drive" |
| 315 | src/app/main.cpp:4801 | driveSavesFolder | message | "Google Drive" |
| 316 | src/app/main.cpp:4832 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 317 | src/app/main.cpp:4839 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 318 | src/app/main.cpp:4841 | restoreFromDrive | message | "Google Drive" |
| 319 | src/app/main.cpp:4847 | std::sort | message | "Saves no Google Drive" |
| 320 | src/app/main.cpp:4850 | std::sort | modal | "Restaurar do Google Drive" |
| 321 | src/app/main.cpp:4875 | std::sort | message | "Google Drive" |
| 322 | src/app/main.cpp:4883 | saveActions | modal | "Save: " + gameName |
| 323 | src/app/main.cpp:4893 | saveActions | message | "Restaurar save" |
| 324 | src/app/main.cpp:4896 | saveActions | modal | "Restaurar do cartão" |
| 325 | src/app/main.cpp:4903 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 326 | src/app/main.cpp:4906 | savesMenuFiltered | message | "Saves" |
| 327 | src/app/main.cpp:4919 | std::sort | message | "Saves" |
| 328 | src/app/main.cpp:4925 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 329 | src/app/main.cpp:4938 | installMenu | modal | "Instalar jogos" |
| 330 | src/app/main.cpp:4953 | installMenu | message | "Atualizações e DLCs" |
| 331 | src/app/main.cpp:4980 | queueSelectedGames | message | "Fila de instalação" |
| 332 | src/app/main.cpp:4989 | installSelectedGames | message | "Instalar jogo" |
| 333 | src/app/main.cpp:5006 | extractSelectedZips | message | "ZIP" |
| 334 | src/app/main.cpp:5012 | extractSelectedZips | message | "ZIP" |
| 335 | src/app/main.cpp:5018 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 336 | src/app/main.cpp:5021 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 337 | src/app/main.cpp:5026 | extractSelectedZips | message | "ZIP" |
| 338 | src/app/main.cpp:5087 | ~Reset | modal | "Durante a operação" |
| 339 | src/app/main.cpp:5099 | ~Reset | message | "Operação em andamento" |
| 340 | src/app/main.cpp:5108 | ~Reset | message | "Operação em andamento" |
| 341 | src/app/main.cpp:5142 | freeSpaceMenu | modal | "Liberar espaço" |
| 342 | src/app/main.cpp:5148 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 343 | src/app/main.cpp:5177 | freeSpaceMenu | message | "Restos" |
| 344 | src/app/main.cpp:5186 | freeSpaceMenu | modal | "Apagar os restos?" |
| 345 | src/app/main.cpp:5193 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 346 | src/app/main.cpp:5204 | freeSpaceMenu | message | "Liberar espaço" |
| 347 | src/app/main.cpp:5231 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 348 | src/app/main.cpp:5270 | systemMenu | modal | "Sistema" |
| 349 | src/app/main.cpp:5297 | systemMenu | message | "Conferir jogos" |
| 350 | src/app/main.cpp:5350 | drawTiles | drawText | tiles\[i\].title |
| 351 | src/app/main.cpp:5356 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 352 | src/app/main.cpp:5362 | drawTiles | drawText | tiles\[i\].badge |
| 353 | src/app/main.cpp:5378 | drawScreenHeader | drawText | title |
| 354 | src/app/main.cpp:5379 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 355 | src/app/main.cpp:5384 | drawScreenHeader | drawText | "microSD" |
| 356 | src/app/main.cpp:5385 | drawScreenHeader | drawText | t |
| 357 | src/app/main.cpp:5406 | drawCoffeeButton | drawText | kCoffee.label |
| 358 | src/app/main.cpp:5409 | drawCoffeeButton | drawText | "Y" |
| 359 | src/app/main.cpp:5490 | tileScreen | drawText | g_hint |
| 360 | src/app/main.cpp:5538 | phoneWait | modal | "Parar o envio?" |
| 361 | src/app/main.cpp:5561 | phoneWait | drawWrapped | fXS |
| 362 | src/app/main.cpp:5563 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 363 | src/app/main.cpp:5564 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 364 | src/app/main.cpp:5565 | phoneWait | drawText | "ou digite no navegador:" |
| 365 | src/app/main.cpp:5567 | phoneWait | drawText | status.address |
| 366 | src/app/main.cpp:5568 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 367 | src/app/main.cpp:5569 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 368 | src/app/main.cpp:5571 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 369 | src/app/main.cpp:5575 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 370 | src/app/main.cpp:5583 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 371 | src/app/main.cpp:5584 | phoneWait | drawText | "Último: " + status.received.back() |
| 372 | src/app/main.cpp:5586 | phoneWait | drawText | "Esperando o celular..." |
| 373 | src/app/main.cpp:5589 | phoneWait | drawText | "B  Desligar" |
| 374 | src/app/main.cpp:5604 | receiveServerAddress | message | "Rede local" |
| 375 | src/app/main.cpp:5627 | addFromPhone | message | "Adicionar do celular" |
| 376 | src/app/main.cpp:5647 | addFromPhone | message | "Arquivos recebidos" |
| 377 | src/app/main.cpp:5651 | addFromPhone | modal | "Arquivos recebidos" |
| 378 | src/app/main.cpp:5795 | downloadTorrentMeta | message | "Downloads" |
| 379 | src/app/main.cpp:5890 | downloadTorrentMeta | message | "Downloads" |
| 380 | src/app/main.cpp:5963 | addLinkUrl | message | "Downloads" |
| 381 | src/app/main.cpp:5968 | addLinkUrl | message | "Downloads" |
| 382 | src/app/main.cpp:5982 | openTorrentFile | message | "Downloads" |
| 383 | src/app/main.cpp:5989 | openTorrentFile | message | "Downloads" |
| 384 | src/app/main.cpp:6006 | addFromTorrent | modal | "Downloads" |
| 385 | src/app/main.cpp:6045 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 386 | src/app/main.cpp:6048 | addFilesWizard | message | "Apagar do cartão" |
| 387 | src/app/main.cpp:6064 | themeSaved | message | "Tema aplicado" |
| 388 | src/app/main.cpp:6066 | themeSaved | message | "Tema aplicado" |
| 389 | src/app/main.cpp:6112 | themePicker | drawText | "Tema" |
| 390 | src/app/main.cpp:6113 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 391 | src/app/main.cpp:6130 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 392 | src/app/main.cpp:6131 | themePicker | drawText | "em uso" |
| 393 | src/app/main.cpp:6149 | languagePicker | modal | "Idioma" |
| 394 | src/app/main.cpp:6226 | welcomeTour | drawText | pages\[page\].title |
| 395 | src/app/main.cpp:6227 | welcomeTour | drawWrapped | fM |
| 396 | src/app/main.cpp:6231 | welcomeTour | drawText | "Pular" |
| 397 | src/app/main.cpp:6233 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 398 | src/app/main.cpp:6245 | settingsMenu | modal | "Configurações" |
| 399 | src/app/main.cpp:6785 | drawPaneHeading | drawText | text |
| 400 | src/app/main.cpp:6799 | drawStoreCover | drawText | "Sem capa" |
| 401 | src/app/main.cpp:6803 | drawStoreCover | drawText | "Carregando a capa" |
| 402 | src/app/main.cpp:6894 | storePanel | drawText | group.second |
| 403 | src/app/main.cpp:6908 | storePanel | drawText | rows\[size_t(i)\].title |
| 404 | src/app/main.cpp:6909 | storePanel | drawText | rows\[size_t(i)\].subtitle |
| 405 | src/app/main.cpp:6912 | storePanel | drawText | rows\[size_t(i)\].title |
| 406 | src/app/main.cpp:6913 | storePanel | drawText | rows\[size_t(i)\].badge |
| 407 | src/app/main.cpp:6928 | storePanel | drawText | pill |
| 408 | src/app/main.cpp:6930 | storePanel | drawText | row.title |
| 409 | src/app/main.cpp:6931 | storePanel | drawWrapped | fXS |
| 410 | src/app/main.cpp:6935 | storePanel | drawText | "A" |
| 411 | src/app/main.cpp:6936 | storePanel | drawText | panel.open |
| 412 | src/app/main.cpp:6942 | storePanel | drawText | text.first |
| 413 | src/app/main.cpp:6943 | storePanel | drawWrapped | fS |
| 414 | src/app/main.cpp:6953 | storePanel | drawText | game.title |
| 415 | src/app/main.cpp:6954 | storePanel | drawText | game.size |
| 416 | src/app/main.cpp:6974 | storePanel | drawText | badge |
| 417 | src/app/main.cpp:6977 | storePanel | drawText | cards\[size_t(i)\].title |
| 418 | src/app/main.cpp:6978 | storePanel | drawWrapped | fXS |
| 419 | src/app/main.cpp:7009 | storeQueuePanel | modal | "Fila de downloads" |
| 420 | src/app/main.cpp:7052 | storeQueuePanel | message | "Fila de downloads" |
| 421 | src/app/main.cpp:7386 | storeScreen | message | "Detalhe indisponível" |
| 422 | src/app/main.cpp:7559 | storeScreen | drawText | l == 2 && lines.size() > 3 ? lines\[l\] + "…" : lines\[l\] |
| 423 | src/app/main.cpp:7560 | storeScreen | drawText | g.genre |
| 424 | src/app/main.cpp:7565 | storeScreen | drawText | g.imageFormat |
| 425 | src/app/main.cpp:7568 | storeScreen | drawText | g.size |
| 426 | src/app/main.cpp:7569 | storeScreen | drawText | g.year |
| 427 | src/app/main.cpp:7583 | storeScreen | drawText | "Baixar torrente" |
| 428 | src/app/main.cpp:7589 | storeScreen | drawText | state == UpdateStatus::UpToDate ? "ATUALIZADO" : state == UpdateStatus::UpdateAvailable ? "ATUALIZAR"                          : state == UpdateStatus::NoVersion ? "SEM VERSÃO" : "Não instalado" |
| 429 | src/app/main.cpp:7599 | storeScreen | drawText | line |
| 430 | src/app/main.cpp:7611 | storeScreen | drawText | text |
| 431 | src/app/main.cpp:7642 | storeScreen | drawText | facts\[i\].first |
| 432 | src/app/main.cpp:7643 | storeScreen | drawText | facts\[i\].second |
| 433 | src/app/main.cpp:7667 | storeScreen | drawText | line |
| 434 | src/app/main.cpp:7676 | storeScreen | drawText | title.titleId + (title.version.empty() ? "" : "  ·  v" + title.version) |
| 435 | src/app/main.cpp:7747 | homeScreen | message | "Operação em andamento" |
| 436 | src/app/main.cpp:7751 | homeScreen | message | "Operação em andamento" |
| 437 | src/app/main.cpp:7775 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 438 | src/app/main.cpp:7813 | clipCopy | message | "Movimentação protegida" |
| 439 | src/app/main.cpp:7835 | clipPaste | message | "Colar" |
| 440 | src/app/main.cpp:7908 | actionsMenu | modal | "Ações" |
| 441 | src/app/main.cpp:7917 | actionsMenu | modal | "Índice do microSD" |
| 442 | src/app/main.cpp:7933 | actionsMenu | message | "Seleção alterada" |
| 443 | src/app/main.cpp:7949 | actionsMenu | modal | "Compactar em ZIP" |
| 444 | src/app/main.cpp:8074 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 445 | src/app/main.cpp:8076 | initializeLocalUi | message | "Detalhes técnicos" |
| 446 | src/app/main.cpp:8215 | main | message | "Atualização não iniciada" |
| 447 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 448 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 449 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 450 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 451 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 452 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 453 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 454 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 455 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 456 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 457 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 458 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 459 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 460 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 461 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 462 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 463 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 464 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 465 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 466 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 467 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 468 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 469 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 470 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 471 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 472 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 473 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 474 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 475 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 476 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 477 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 478 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 479 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 480 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 481 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 482 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 483 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 484 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 485 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 486 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 487 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 488 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 489 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 490 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 491 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 492 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 493 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 494 | src/ui/operation_panel.cpp:114 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 495 | src/ui/operation_panel.cpp:119 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 496 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 497 | src/ui/operation_panel.cpp:158 | OperationPanel::draw | drawText | text |
| 498 | src/ui/operation_panel.cpp:165 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 499 | src/ui/operation_panel.cpp:169 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 500 | src/ui/renderer.cpp:510 | drawIcon | drawText | "?" |
| 501 | src/ui/renderer.cpp:587 | drawKeyHint | drawText | key |
| 502 | src/ui/renderer.cpp:589 | drawKeyHint | drawText | label |
| 503 | src/ui/renderer.cpp:667 | drawWrapped | drawText | lines\[i\] |
| 504 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 505 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 506 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 507 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 508 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
