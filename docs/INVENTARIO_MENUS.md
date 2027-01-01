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
| 36 | src/app/main.cpp:1420 | drawStateScreen | drawText | view.title |
| 37 | src/app/main.cpp:1421 | drawStateScreen | drawWrapped | fS |
| 38 | src/app/main.cpp:1431 | drawStateScreen | drawText | std::to_string(std::min<u64>(100, view.done * 100 / view.total)) + "%" |
| 39 | src/app/main.cpp:1432 | drawStateScreen | drawText | view.detail |
| 40 | src/app/main.cpp:1433 | drawStateScreen | drawText | view.detail |
| 41 | src/app/main.cpp:1517 | driveNetworkPump | message | "Detalhes da operação" |
| 42 | src/app/main.cpp:1536 | awaitDrivePreparation | message | "Configuração protegida" |
| 43 | src/app/main.cpp:1541 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 44 | src/app/main.cpp:1637 | reloadBoth | modal | "Não dá para continuar" |
| 45 | src/app/main.cpp:1659 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 46 | src/app/main.cpp:1663 | driveLoad | message | "Google Drive" |
| 47 | src/app/main.cpp:1671 | driveLoad | message | "Google Drive" |
| 48 | src/app/main.cpp:1694 | ensureDriveLoginSimple | message | "Sem rede" |
| 49 | src/app/main.cpp:1699 | ensureDriveLoginSimple | message | "Conectar" |
| 50 | src/app/main.cpp:1704 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 51 | src/app/main.cpp:1706 | ensureDriveLoginSimple | message | "Conectar" |
| 52 | src/app/main.cpp:1735 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 53 | src/app/main.cpp:1736 | ensureDriveLoginSimple | drawWrapped | fM |
| 54 | src/app/main.cpp:1738 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 55 | src/app/main.cpp:1740 | ensureDriveLoginSimple | drawWrapped | fM |
| 56 | src/app/main.cpp:1743 | ensureDriveLoginSimple | drawText | info.userCode |
| 57 | src/app/main.cpp:1744 | ensureDriveLoginSimple | drawWrapped | fS |
| 58 | src/app/main.cpp:1747 | ensureDriveLoginSimple | drawWrapped | fS |
| 59 | src/app/main.cpp:1751 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 60 | src/app/main.cpp:1756 | ensureDriveLoginSimple | message | "Conectar" |
| 61 | src/app/main.cpp:1767 | addPickedFiles | message | "Sem rede" |
| 62 | src/app/main.cpp:1771 | addPickedFiles | message | "Liberar arquivos" |
| 63 | src/app/main.cpp:1777 | addPickedFiles | message | "Liberar arquivos" |
| 64 | src/app/main.cpp:1806 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 65 | src/app/main.cpp:1810 | addPickedFiles | drawWrapped | fM |
| 66 | src/app/main.cpp:1813 | addPickedFiles | drawText | url |
| 67 | src/app/main.cpp:1814 | addPickedFiles | drawWrapped | fM |
| 68 | src/app/main.cpp:1816 | addPickedFiles | drawWrapped | fS |
| 69 | src/app/main.cpp:1818 | addPickedFiles | drawWrapped | fS |
| 70 | src/app/main.cpp:1822 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 71 | src/app/main.cpp:1824 | addPickedFiles | drawText | "B  Cancelar" |
| 72 | src/app/main.cpp:1835 | addPickedFiles | message | "Liberar arquivos" |
| 73 | src/app/main.cpp:1837 | addPickedFiles | message | "Liberar arquivos" |
| 74 | src/app/main.cpp:1849 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 75 | src/app/main.cpp:1888 | toggleDrive | message | "Google Drive" |
| 76 | src/app/main.cpp:2045 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 77 | src/app/main.cpp:2050 | askArchivePassword | modal | "Senha incorreta" |
| 78 | src/app/main.cpp:2059 | doExtractZip | message | "ZIP" |
| 79 | src/app/main.cpp:2062 | doExtractZip | message | "Espaço insuficiente" |
| 80 | src/app/main.cpp:2070 | doExtractZip | modal | "ZIP com senha" |
| 81 | src/app/main.cpp:2093 | doExtractZip | drawProgressOverlay |  |
| 82 | src/app/main.cpp:2104 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:2106 | doExtractZip | message | "Concluído" |
| 84 | src/app/main.cpp:2112 | doCompressZip | message | "ZIP" |
| 85 | src/app/main.cpp:2132 | doCompressZip | message | "Cancelado" |
| 86 | src/app/main.cpp:2135 | doCompressZip | message | "Erro ao compactar" |
| 87 | src/app/main.cpp:2144 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 88 | src/app/main.cpp:2147 | open7z | modal | "7z com senha" |
| 89 | src/app/main.cpp:2154 | open7z | message | "7z" |
| 90 | src/app/main.cpp:2158 | open7z | message | "7z" |
| 91 | src/app/main.cpp:2161 | open7z | message | "7z" |
| 92 | src/app/main.cpp:2183 | doExtract7z | message | "Espaço insuficiente" |
| 93 | src/app/main.cpp:2190 | doExtract7z | modal | "7z com senha" |
| 94 | src/app/main.cpp:2195 | doExtract7z | message | "7z" |
| 95 | src/app/main.cpp:2221 | doExtract7z | drawProgressOverlay |  |
| 96 | src/app/main.cpp:2228 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 97 | src/app/main.cpp:2231 | doExtract7z | message | "Concluído" |
| 98 | src/app/main.cpp:2240 | show7zInfo | message | baseName(path) |
| 99 | src/app/main.cpp:2249 | showZipInfo | message | "ZIP" |
| 100 | src/app/main.cpp:2250 | showZipInfo | message | baseName(zipPath) |
| 101 | src/app/main.cpp:2283 | openLocalRar | message | "RAR" |
| 102 | src/app/main.cpp:2296 | openLocalRar | modal | "Arquivo RAR" |
| 103 | src/app/main.cpp:2297 | openLocalRar | modal | "Arquivo RAR" |
| 104 | src/app/main.cpp:2304 | openLocalRar | message | "RAR" |
| 105 | src/app/main.cpp:2326 | openLocalRar | drawProgressOverlay |  |
| 106 | src/app/main.cpp:2337 | openLocalRar | message | "Extração concluída" |
| 107 | src/app/main.cpp:2339 | openLocalRar | message | "Cancelado" |
| 108 | src/app/main.cpp:2341 | openLocalRar | message | "Senha não aceita" |
| 109 | src/app/main.cpp:2343 | openLocalRar | message | "RAR não compatível" |
| 110 | src/app/main.cpp:2345 | openLocalRar | message | "Falta uma parte" |
| 111 | src/app/main.cpp:2347 | openLocalRar | message | "Destino já existe" |
| 112 | src/app/main.cpp:2349 | openLocalRar | message | "Erro ao gravar" |
| 113 | src/app/main.cpp:2351 | openLocalRar | message | "Erro ao extrair" |
| 114 | src/app/main.cpp:2421 | doProperties | message | title |
| 115 | src/app/main.cpp:2423 | doProperties | message | title |
| 116 | src/app/main.cpp:2435 | doProperties | message | "Cálculo não concluído" |
| 117 | src/app/main.cpp:2439 | doProperties | message | title |
| 118 | src/app/main.cpp:2444 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 119 | src/app/main.cpp:2451 | doSpaceAnalyzer | message | "Índice não concluído" |
| 120 | src/app/main.cpp:2457 | doSpaceAnalyzer | message | "Análise não concluída" |
| 121 | src/app/main.cpp:2461 | doSpaceAnalyzer | message | "Análise não concluída" |
| 122 | src/app/main.cpp:2465 | doSpaceAnalyzer | message | "Erro" |
| 123 | src/app/main.cpp:2468 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 124 | src/app/main.cpp:2476 | std::sort | modal | "Maiores itens" |
| 125 | src/app/main.cpp:2494 | doCopyMove | message | "Aviso" |
| 126 | src/app/main.cpp:2499 | doCopyMove | message | "Movimentação protegida" |
| 127 | src/app/main.cpp:2503 | doCopyMove | message | "Aviso" |
| 128 | src/app/main.cpp:2521 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 129 | src/app/main.cpp:2528 | doCopyMove | message | "Google Drive" |
| 130 | src/app/main.cpp:2543 | doCopyMove | message | "Cancelado" |
| 131 | src/app/main.cpp:2609 | doCopyMove | message | "Cancelado" |
| 132 | src/app/main.cpp:2613 | doCopyMove | message | "Atenção" |
| 133 | src/app/main.cpp:2615 | doCopyMove | message | "Concluído" |
| 134 | src/app/main.cpp:2640 | doDelete | modal | "Apagar" |
| 135 | src/app/main.cpp:2641 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 136 | src/app/main.cpp:2646 | doDelete | message | "Atenção" |
| 137 | src/app/main.cpp:2649 | doDelete | modal | "Apagar" |
| 138 | src/app/main.cpp:2652 | doDelete | modal | "Pasta importante" |
| 139 | src/app/main.cpp:2663 | doDelete | message | "Exclusão incompleta" |
| 140 | src/app/main.cpp:2676 | doRename | message | "Nome inválido" |
| 141 | src/app/main.cpp:2679 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 142 | src/app/main.cpp:2680 | doRename | message | "Erro" |
| 143 | src/app/main.cpp:2682 | doRename | message | "Já existe" |
| 144 | src/app/main.cpp:2684 | doRename | message | "Erro" |
| 145 | src/app/main.cpp:2698 | doMkdir | message | "Nome inválido" |
| 146 | src/app/main.cpp:2700 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 147 | src/app/main.cpp:2702 | doMkdir | message | "Erro" |
| 148 | src/app/main.cpp:2704 | doMkdir | message | "Erro" |
| 149 | src/app/main.cpp:2718 | launchNro | message | "Não disponível" |
| 150 | src/app/main.cpp:2726 | launchNro | message | "Não foi possível abrir" |
| 151 | src/app/main.cpp:2740 | installNroFromSd | message | "Nome inválido" |
| 152 | src/app/main.cpp:2744 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 153 | src/app/main.cpp:2770 | installNroFromSd | drawProgressOverlay |  |
| 154 | src/app/main.cpp:2780 | installNroFromSd | message | "Homebrew instalado" |
| 155 | src/app/main.cpp:2785 | installNroFromSd | message | "Instalação cancelada" |
| 156 | src/app/main.cpp:2787 | installNroFromSd | message | "Nome em uso" |
| 157 | src/app/main.cpp:2789 | installNroFromSd | message | "NRO inválido" |
| 158 | src/app/main.cpp:2792 | installNroFromSd | message | "Falha de leitura" |
| 159 | src/app/main.cpp:2794 | installNroFromSd | message | "Não foi possível instalar" |
| 160 | src/app/main.cpp:2805 | openCur | message | "Limite da navegação" |
| 161 | src/app/main.cpp:2821 | openCur | modal | "Arquivo ZIP" |
| 162 | src/app/main.cpp:2822 | openCur | modal | "Arquivo ZIP" |
| 163 | src/app/main.cpp:2827 | openCur | message | "ZIP" |
| 164 | src/app/main.cpp:2831 | openCur | message | "7z dividido" |
| 165 | src/app/main.cpp:2833 | openCur | modal | "Arquivo 7z" |
| 166 | src/app/main.cpp:2834 | openCur | modal | "Arquivo 7z" |
| 167 | src/app/main.cpp:2839 | openCur | message | "7z" |
| 168 | src/app/main.cpp:2850 | openCur | modal | "Homebrew (.nro)" |
| 169 | src/app/main.cpp:2858 | openCur | message | e.name |
| 170 | src/app/main.cpp:2860 | openCur | message | e.name |
| 171 | src/app/main.cpp:2907 | openFreshDrivePanel | message | "Google Drive" |
| 172 | src/app/main.cpp:2920 | logoutAll | message | "Google Drive" |
| 173 | src/app/main.cpp:2930 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 174 | src/app/main.cpp:2946 | removePickedFlow | message | "Tirar do aplicativo" |
| 175 | src/app/main.cpp:2951 | removePickedFlow | modal | "Tirar do aplicativo" |
| 176 | src/app/main.cpp:2955 | removePickedFlow | message | "Google Drive" |
| 177 | src/app/main.cpp:3004 | cloudMenu | modal | "Google Drive e conta" |
| 178 | src/app/main.cpp:3011 | cloudMenu | message | "Conta preservada" |
| 179 | src/app/main.cpp:3018 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 180 | src/app/main.cpp:3020 | cloudMenu | message | "Google Drive" |
| 181 | src/app/main.cpp:3025 | cloudMenu | modal | "Conectar" |
| 182 | src/app/main.cpp:3047 | cloudMenu | message | "Google Drive" |
| 183 | src/app/main.cpp:3050 | cloudMenu | modal | "Desconectar conta" |
| 184 | src/app/main.cpp:3053 | cloudMenu | modal | "Trocar de conta" |
| 185 | src/app/main.cpp:3058 | cloudMenu | modal | "Esquecer esta conta" |
| 186 | src/app/main.cpp:3060 | cloudMenu | message | "Google Drive" |
| 187 | src/app/main.cpp:3069 | goToPath | message | "Pasta não encontrada" |
| 188 | src/app/main.cpp:3084 | clearFavorites | modal | "Limpar favoritos" |
| 189 | src/app/main.cpp:3089 | clearFavorites | message | "Favoritos preservados" |
| 190 | src/app/main.cpp:3095 | clearFavorites | message | "Favoritos preservados" |
| 191 | src/app/main.cpp:3101 | clearFavorites | message | "Favoritos" |
| 192 | src/app/main.cpp:3107 | favoritesList | message | "Favoritos" |
| 193 | src/app/main.cpp:3111 | favoritesList | modal | "Favoritos" |
| 194 | src/app/main.cpp:3119 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 195 | src/app/main.cpp:3132 | historyList | message | "Pastas recentes" |
| 196 | src/app/main.cpp:3138 | historyList | modal | "Pastas recentes" |
| 197 | src/app/main.cpp:3145 | historyList | modal | "Limpar o histórico" |
| 198 | src/app/main.cpp:3164 | favMenu | modal | "Favoritos e histórico" |
| 199 | src/app/main.cpp:3171 | favMenu | message | "Favoritos" |
| 200 | src/app/main.cpp:3175 | favMenu | message | "Favoritos" |
| 201 | src/app/main.cpp:3180 | favMenu | message | "Favoritos" |
| 202 | src/app/main.cpp:3198 | sortMenu | modal | "Ordenar e buscar" |
| 203 | src/app/main.cpp:3224 | sortMenu | message | "Diagnóstico de tamanhos" |
| 204 | src/app/main.cpp:3246 | selectionMenu | modal | "Opções de seleção" |
| 205 | src/app/main.cpp:3287 | enqueueTransfer | message | "Fila local" |
| 206 | src/app/main.cpp:3294 | enqueueTransfer | message | "Fila local" |
| 207 | src/app/main.cpp:3298 | enqueueTransfer | message | "Fila" |
| 208 | src/app/main.cpp:3300 | enqueueTransfer | message | "Fila" |
| 209 | src/app/main.cpp:3303 | enqueueTransfer | message | "Fila cheia" |
| 210 | src/app/main.cpp:3311 | enqueueTransfer | message | "Adicionado à fila" |
| 211 | src/app/main.cpp:3315 | runTransferQueue | message | "Fila vazia" |
| 212 | src/app/main.cpp:3344 | runTransferQueue | message | "Fila interrompida" |
| 213 | src/app/main.cpp:3346 | runTransferQueue | message | "Fila concluída" |
| 214 | src/app/main.cpp:3362 | transferQueueMenu | modal | "Fila de transferências" |
| 215 | src/app/main.cpp:3376 | transferQueueMenu | message | "Fila vazia" |
| 216 | src/app/main.cpp:3385 | transferQueueMenu | modal | "Tarefas pendentes" |
| 217 | src/app/main.cpp:3388 | transferQueueMenu | modal | "Limpar fila" |
| 218 | src/app/main.cpp:3391 | transferQueueMenu | message | "Fila limpa" |
| 219 | src/app/main.cpp:3398 | networkDiagnostic | message | "Diagnóstico de rede" |
| 220 | src/app/main.cpp:3400 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 221 | src/app/main.cpp:3411 | wifiMenu | modal | "Servidor FTP" |
| 222 | src/app/main.cpp:3422 | wifiMenu | modal | "Autorizar FTP" |
| 223 | src/app/main.cpp:3429 | wifiMenu | message | "FTP indisponível" |
| 224 | src/app/main.cpp:3434 | wifiMenu | modal | "Servidor FTP ativo" |
| 225 | src/app/main.cpp:3440 | wifiMenu | modal | "Parar servidor FTP" |
| 226 | src/app/main.cpp:3460 | downloadsMenu | message | "Downloads do Drive" |
| 227 | src/app/main.cpp:3468 | downloadsMenu | message | "Downloads do Drive" |
| 228 | src/app/main.cpp:3477 | downloadsMenu | modal | "Downloads do Drive" |
| 229 | src/app/main.cpp:3486 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 230 | src/app/main.cpp:3491 | downloadsMenu | modal | "Download do Google Drive" |
| 231 | src/app/main.cpp:3516 | downloadsMenu | message | "Downloads do Drive" |
| 232 | src/app/main.cpp:3520 | downloadsMenu | message | "Downloads do Drive" |
| 233 | src/app/main.cpp:3573 | logsMenu | modal | "Migração e logs" |
| 234 | src/app/main.cpp:3579 | logsMenu | message | "Detalhes técnicos" |
| 235 | src/app/main.cpp:3585 | logsMenu | message | "Verificação adiada" |
| 236 | src/app/main.cpp:3609 | logsMenu | message | "Verificação da migração" |
| 237 | src/app/main.cpp:3613 | executablePath | message | "Caminho do NRO em execução" |
| 238 | src/app/main.cpp:3617 | buildMenu | modal | "Versão e diagnósticos" |
| 239 | src/app/main.cpp:3627 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 240 | src/app/main.cpp:3633 | buildMenu | message | "Cópias do aplicativo" |
| 241 | src/app/main.cpp:3645 | buildMenu | modal | "Cópias do aplicativo" |
| 242 | src/app/main.cpp:3657 | buildMenu | message | "Metadados da cópia" |
| 243 | src/app/main.cpp:3703 | performUpdateAction | message | "Consulta não executada" |
| 244 | src/app/main.cpp:3709 | performUpdateAction | modal | "Verificar atualizações" |
| 245 | src/app/main.cpp:3719 | performUpdateAction | message | "Notas da versão" |
| 246 | src/app/main.cpp:3721 | performUpdateAction | modal | "Baixar atualização" |
| 247 | src/app/main.cpp:3725 | performUpdateAction | message | "Atualizações" |
| 248 | src/app/main.cpp:3732 | performUpdateAction | message | "Instalação bloqueada" |
| 249 | src/app/main.cpp:3735 | performUpdateAction | message | "Atualizações" |
| 250 | src/app/main.cpp:3737 | performUpdateAction | message | "Canal diferente" |
| 251 | src/app/main.cpp:3738 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 252 | src/app/main.cpp:3744 | performUpdateAction | message | "Auxiliar inválido" |
| 253 | src/app/main.cpp:3758 | performUpdateAction | message | "Recuperar versão anterior" |
| 254 | src/app/main.cpp:3767 | performUpdateAction | message | "Atualizações" |
| 255 | src/app/main.cpp:3769 | performUpdateAction | modal | "Canal de atualização" |
| 256 | src/app/main.cpp:3774 | performUpdateAction | message | "Atualizações" |
| 257 | src/app/main.cpp:3784 | updatesMenu | modal | "Atualizações" |
| 258 | src/app/main.cpp:3802 | updatesMenu | message | "Informações técnicas" |
| 259 | src/app/main.cpp:3806 | updatesMenu | modal | "Download e instalação" |
| 260 | src/app/main.cpp:3880 | installJobs | modal | "Instalar jogo" |
| 261 | src/app/main.cpp:3937 | installJobs | modal | "Assinatura não confere" |
| 262 | src/app/main.cpp:4043 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 263 | src/app/main.cpp:4046 | downloadLinkToCard | message | "Link não aceito" |
| 264 | src/app/main.cpp:4050 | downloadLinkToCard | message | "Downloads" |
| 265 | src/app/main.cpp:4054 | downloadLinkToCard | message | "Arquivo já existe" |
| 266 | src/app/main.cpp:4064 | downloadLinkToCard | message | "Download diferente" |
| 267 | src/app/main.cpp:4068 | downloadLinkToCard | modal | "Continuar download" |
| 268 | src/app/main.cpp:4076 | downloadLinkToCard | message | "Espaço insuficiente" |
| 269 | src/app/main.cpp:4082 | downloadLinkToCard | message | "Erro" |
| 270 | src/app/main.cpp:4092 | downloadLinkToCard | message | "Erro" |
| 271 | src/app/main.cpp:4096 | downloadLinkToCard | message | "Erro" |
| 272 | src/app/main.cpp:4155 | downloadLinkToCard | message | "Erro" |
| 273 | src/app/main.cpp:4191 | installWait | showBusy | {title, status, ""} |
| 274 | src/app/main.cpp:4199 | pickGames | modal | title |
| 275 | src/app/main.cpp:4207 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 276 | src/app/main.cpp:4220 | installFromLocalNetwork | message | "Rede local" |
| 277 | src/app/main.cpp:4224 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 278 | src/app/main.cpp:4225 | installFromLocalNetwork | message | "Rede local" |
| 279 | src/app/main.cpp:4250 | installFromUsbCable | message | "Cabo USB" |
| 280 | src/app/main.cpp:4295 | queueJobs | message | "Fila de instalação" |
| 281 | src/app/main.cpp:4326 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 282 | src/app/main.cpp:4335 | installOrQueue | modal | "Instalar jogo" |
| 283 | src/app/main.cpp:4378 | installQueueMenu | modal | "Fila de instalação" |
| 284 | src/app/main.cpp:4382 | installQueueMenu | modal | "Esvaziar a fila" |
| 285 | src/app/main.cpp:4396 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 286 | src/app/main.cpp:4410 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 287 | src/app/main.cpp:4413 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 288 | src/app/main.cpp:4414 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 289 | src/app/main.cpp:4466 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 290 | src/app/main.cpp:4469 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 291 | src/app/main.cpp:4487 | installFromUsbDrive | message | "HD ou pendrive" |
| 292 | src/app/main.cpp:4492 | installFromUsbDrive | modal | "HD ou pendrive" |
| 293 | src/app/main.cpp:4518 | installFromUsbDrive | modal | drives\[which\].label |
| 294 | src/app/main.cpp:4563 | installFromPhoneBrowser | message | "Navegador do celular" |
| 295 | src/app/main.cpp:4566 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 296 | src/app/main.cpp:4594 | moveInstalledGame | message | "Mover jogo" |
| 297 | src/app/main.cpp:4597 | moveInstalledGame | modal | "Mover jogo" |
| 298 | src/app/main.cpp:4622 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 299 | src/app/main.cpp:4628 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 300 | src/app/main.cpp:4631 | installedGamesMenu | message | "Jogos instalados" |
| 301 | src/app/main.cpp:4644 | std::sort | message | "Jogos instalados" |
| 302 | src/app/main.cpp:4645 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 303 | src/app/main.cpp:4652 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 304 | src/app/main.cpp:4668 | std::sort | modal | "Jogo instalado" |
| 305 | src/app/main.cpp:4671 | std::sort | modal | "Desinstalar jogo" |
| 306 | src/app/main.cpp:4674 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 307 | src/app/main.cpp:4678 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 308 | src/app/main.cpp:4723 | backupSaveToCard | message | "Backup do save" |
| 309 | src/app/main.cpp:4731 | backupSaveToCard | message | "Backup do save" |
| 310 | src/app/main.cpp:4732 | backupSaveToCard | message | "Backup do save" |
| 311 | src/app/main.cpp:4738 | restoreSaveFrom | modal | "Restaurar save" |
| 312 | src/app/main.cpp:4745 | restoreSaveFrom | message | "Restaurar save" |
| 313 | src/app/main.cpp:4764 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 314 | src/app/main.cpp:4774 | driveSavesFolder | message | "Google Drive" |
| 315 | src/app/main.cpp:4779 | driveSavesFolder | message | "Google Drive" |
| 316 | src/app/main.cpp:4810 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 317 | src/app/main.cpp:4817 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 318 | src/app/main.cpp:4819 | restoreFromDrive | message | "Google Drive" |
| 319 | src/app/main.cpp:4825 | std::sort | message | "Saves no Google Drive" |
| 320 | src/app/main.cpp:4828 | std::sort | modal | "Restaurar do Google Drive" |
| 321 | src/app/main.cpp:4853 | std::sort | message | "Google Drive" |
| 322 | src/app/main.cpp:4861 | saveActions | modal | "Save: " + gameName |
| 323 | src/app/main.cpp:4871 | saveActions | message | "Restaurar save" |
| 324 | src/app/main.cpp:4874 | saveActions | modal | "Restaurar do cartão" |
| 325 | src/app/main.cpp:4881 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 326 | src/app/main.cpp:4884 | savesMenuFiltered | message | "Saves" |
| 327 | src/app/main.cpp:4897 | std::sort | message | "Saves" |
| 328 | src/app/main.cpp:4903 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 329 | src/app/main.cpp:4916 | installMenu | modal | "Instalar jogos" |
| 330 | src/app/main.cpp:4931 | installMenu | message | "Atualizações e DLCs" |
| 331 | src/app/main.cpp:4958 | queueSelectedGames | message | "Fila de instalação" |
| 332 | src/app/main.cpp:4967 | installSelectedGames | message | "Instalar jogo" |
| 333 | src/app/main.cpp:4984 | extractSelectedZips | message | "ZIP" |
| 334 | src/app/main.cpp:4990 | extractSelectedZips | message | "ZIP" |
| 335 | src/app/main.cpp:4996 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 336 | src/app/main.cpp:4999 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 337 | src/app/main.cpp:5004 | extractSelectedZips | message | "ZIP" |
| 338 | src/app/main.cpp:5065 | ~Reset | modal | "Durante a operação" |
| 339 | src/app/main.cpp:5077 | ~Reset | message | "Operação em andamento" |
| 340 | src/app/main.cpp:5086 | ~Reset | message | "Operação em andamento" |
| 341 | src/app/main.cpp:5120 | freeSpaceMenu | modal | "Liberar espaço" |
| 342 | src/app/main.cpp:5126 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 343 | src/app/main.cpp:5155 | freeSpaceMenu | message | "Restos" |
| 344 | src/app/main.cpp:5164 | freeSpaceMenu | modal | "Apagar os restos?" |
| 345 | src/app/main.cpp:5171 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 346 | src/app/main.cpp:5182 | freeSpaceMenu | message | "Liberar espaço" |
| 347 | src/app/main.cpp:5209 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 348 | src/app/main.cpp:5248 | systemMenu | modal | "Sistema" |
| 349 | src/app/main.cpp:5275 | systemMenu | message | "Conferir jogos" |
| 350 | src/app/main.cpp:5328 | drawTiles | drawText | tiles\[i\].title |
| 351 | src/app/main.cpp:5334 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 352 | src/app/main.cpp:5340 | drawTiles | drawText | tiles\[i\].badge |
| 353 | src/app/main.cpp:5356 | drawScreenHeader | drawText | title |
| 354 | src/app/main.cpp:5357 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 355 | src/app/main.cpp:5362 | drawScreenHeader | drawText | "microSD" |
| 356 | src/app/main.cpp:5363 | drawScreenHeader | drawText | t |
| 357 | src/app/main.cpp:5384 | drawCoffeeButton | drawText | kCoffee.label |
| 358 | src/app/main.cpp:5387 | drawCoffeeButton | drawText | "Y" |
| 359 | src/app/main.cpp:5468 | tileScreen | drawText | g_hint |
| 360 | src/app/main.cpp:5516 | phoneWait | modal | "Parar o envio?" |
| 361 | src/app/main.cpp:5539 | phoneWait | drawWrapped | fXS |
| 362 | src/app/main.cpp:5541 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 363 | src/app/main.cpp:5542 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 364 | src/app/main.cpp:5543 | phoneWait | drawText | "ou digite no navegador:" |
| 365 | src/app/main.cpp:5545 | phoneWait | drawText | status.address |
| 366 | src/app/main.cpp:5546 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 367 | src/app/main.cpp:5547 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 368 | src/app/main.cpp:5549 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 369 | src/app/main.cpp:5553 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 370 | src/app/main.cpp:5561 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 371 | src/app/main.cpp:5562 | phoneWait | drawText | "Último: " + status.received.back() |
| 372 | src/app/main.cpp:5564 | phoneWait | drawText | "Esperando o celular..." |
| 373 | src/app/main.cpp:5567 | phoneWait | drawText | "B  Desligar" |
| 374 | src/app/main.cpp:5582 | receiveServerAddress | message | "Rede local" |
| 375 | src/app/main.cpp:5605 | addFromPhone | message | "Adicionar do celular" |
| 376 | src/app/main.cpp:5625 | addFromPhone | message | "Arquivos recebidos" |
| 377 | src/app/main.cpp:5629 | addFromPhone | modal | "Arquivos recebidos" |
| 378 | src/app/main.cpp:5756 | downloadTorrentMeta | message | "Downloads" |
| 379 | src/app/main.cpp:5871 | addLinkUrl | message | "Downloads" |
| 380 | src/app/main.cpp:5876 | addLinkUrl | message | "Downloads" |
| 381 | src/app/main.cpp:5890 | openTorrentFile | message | "Downloads" |
| 382 | src/app/main.cpp:5897 | openTorrentFile | message | "Downloads" |
| 383 | src/app/main.cpp:5914 | addFromTorrent | modal | "Downloads" |
| 384 | src/app/main.cpp:5953 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 385 | src/app/main.cpp:5956 | addFilesWizard | message | "Apagar do cartão" |
| 386 | src/app/main.cpp:5972 | themeSaved | message | "Tema aplicado" |
| 387 | src/app/main.cpp:5974 | themeSaved | message | "Tema aplicado" |
| 388 | src/app/main.cpp:6020 | themePicker | drawText | "Tema" |
| 389 | src/app/main.cpp:6021 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 390 | src/app/main.cpp:6038 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 391 | src/app/main.cpp:6039 | themePicker | drawText | "em uso" |
| 392 | src/app/main.cpp:6057 | languagePicker | modal | "Idioma" |
| 393 | src/app/main.cpp:6134 | welcomeTour | drawText | pages\[page\].title |
| 394 | src/app/main.cpp:6135 | welcomeTour | drawWrapped | fM |
| 395 | src/app/main.cpp:6139 | welcomeTour | drawText | "Pular" |
| 396 | src/app/main.cpp:6141 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 397 | src/app/main.cpp:6153 | settingsMenu | modal | "Configurações" |
| 398 | src/app/main.cpp:6683 | network | drawText | rows\[selected\].title |
| 399 | src/app/main.cpp:6684 | network | drawWrapped | fS |
| 400 | src/app/main.cpp:6685 | network | drawText | fmtSizeShort(g_free) + " livres no microSD" |
| 401 | src/app/main.cpp:6691 | network | drawText | rows\[i\].title |
| 402 | src/app/main.cpp:6692 | network | drawText | filters ? rows\[i\].subtitle : rows\[i\].badge |
| 403 | src/app/main.cpp:6919 | storeScreen | message | "Detalhe indisponível" |
| 404 | src/app/main.cpp:7079 | storeScreen | drawText | "Sem capa" |
| 405 | src/app/main.cpp:7088 | storeScreen | drawText | l == 2 && lines.size() > 3 ? lines\[l\] + "…" : lines\[l\] |
| 406 | src/app/main.cpp:7089 | storeScreen | drawText | g.genre |
| 407 | src/app/main.cpp:7093 | storeScreen | drawText | facts |
| 408 | src/app/main.cpp:7094 | storeScreen | drawText | g.year |
| 409 | src/app/main.cpp:7112 | storeScreen | drawText | "Sem capa" |
| 410 | src/app/main.cpp:7115 | storeScreen | drawText | "Carregando a capa" |
| 411 | src/app/main.cpp:7129 | storeScreen | drawText | detailFull.title |
| 412 | src/app/main.cpp:7133 | storeScreen | drawText | l |
| 413 | src/app/main.cpp:7169 | storeScreen | drawText | y + 26 >= 586 && l + 1 < lines.size() ? lines\[l\] + "…" : lines\[l\] |
| 414 | src/app/main.cpp:7229 | homeScreen | message | "Operação em andamento" |
| 415 | src/app/main.cpp:7233 | homeScreen | message | "Operação em andamento" |
| 416 | src/app/main.cpp:7257 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 417 | src/app/main.cpp:7295 | clipCopy | message | "Movimentação protegida" |
| 418 | src/app/main.cpp:7317 | clipPaste | message | "Colar" |
| 419 | src/app/main.cpp:7390 | actionsMenu | modal | "Ações" |
| 420 | src/app/main.cpp:7399 | actionsMenu | modal | "Índice do microSD" |
| 421 | src/app/main.cpp:7415 | actionsMenu | message | "Seleção alterada" |
| 422 | src/app/main.cpp:7431 | actionsMenu | modal | "Compactar em ZIP" |
| 423 | src/app/main.cpp:7556 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 424 | src/app/main.cpp:7558 | initializeLocalUi | message | "Detalhes técnicos" |
| 425 | src/app/main.cpp:7697 | main | message | "Atualização não iniciada" |
| 426 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 427 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 428 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 429 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 430 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 431 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 432 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 433 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 434 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 435 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 436 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 437 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 438 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 439 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 440 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 441 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 442 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 443 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 444 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 445 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 446 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 447 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 448 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 449 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 450 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 451 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 452 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 453 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 454 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 455 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 456 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 457 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 458 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 459 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 460 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 461 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 462 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 463 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 464 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 465 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 466 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 467 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 468 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 469 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 470 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 471 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 472 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 473 | src/ui/operation_panel.cpp:114 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 474 | src/ui/operation_panel.cpp:119 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 475 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 476 | src/ui/operation_panel.cpp:158 | OperationPanel::draw | drawText | text |
| 477 | src/ui/operation_panel.cpp:165 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 478 | src/ui/operation_panel.cpp:169 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 479 | src/ui/renderer.cpp:472 | drawIcon | drawText | "?" |
| 480 | src/ui/renderer.cpp:543 | drawKeyHint | drawText | key |
| 481 | src/ui/renderer.cpp:545 | drawKeyHint | drawText | label |
| 482 | src/ui/renderer.cpp:623 | drawWrapped | drawText | lines\[i\] |
| 483 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 484 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 485 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 486 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 487 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
