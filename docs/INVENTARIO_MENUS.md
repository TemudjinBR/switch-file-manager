# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:551 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:555 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:561 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:563 | drawPane | drawText | friendlyPath(p, w - 100 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:571 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:572 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:581 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:582 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:603 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:610 | drawPane | drawText | db |
| 11 | src/app/main.cpp:613 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:615 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:638 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:645 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:650 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:654 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:655 | drawMain | drawText | t |
| 18 | src/app/main.cpp:671 | drawMain | drawText | text |
| 19 | src/app/main.cpp:689 | drawMain | drawText | line |
| 20 | src/app/main.cpp:875 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:887 | message | modal | title |
| 22 | src/app/main.cpp:913 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1091 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1112 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1158 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1177 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1182 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1251 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1272 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1276 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1284 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1307 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1312 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1317 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1319 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1348 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1349 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1351 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1353 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1356 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1357 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1360 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1364 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1369 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1380 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1384 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1390 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1419 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1423 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1426 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1427 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1429 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1431 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1435 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1437 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1448 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1450 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1462 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1501 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1635 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1638 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1645 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1661 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1672 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1674 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1680 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1699 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 68 | src/app/main.cpp:1704 | showZipInfo | message | "ZIP" |
| 69 | src/app/main.cpp:1705 | showZipInfo | message | baseName(zipPath) |
| 70 | src/app/main.cpp:1747 | openLocalRar | message | "RAR" |
| 71 | src/app/main.cpp:1760 | openLocalRar | modal | "Arquivo RAR" |
| 72 | src/app/main.cpp:1767 | openLocalRar | message | "RAR" |
| 73 | src/app/main.cpp:1789 | openLocalRar | drawProgressOverlay |  |
| 74 | src/app/main.cpp:1800 | openLocalRar | message | "Extração concluída" |
| 75 | src/app/main.cpp:1802 | openLocalRar | message | "Cancelado" |
| 76 | src/app/main.cpp:1804 | openLocalRar | message | "Senha não aceita" |
| 77 | src/app/main.cpp:1806 | openLocalRar | message | "RAR não compatível" |
| 78 | src/app/main.cpp:1808 | openLocalRar | message | "Falta uma parte" |
| 79 | src/app/main.cpp:1810 | openLocalRar | message | "Destino já existe" |
| 80 | src/app/main.cpp:1812 | openLocalRar | message | "Erro ao gravar" |
| 81 | src/app/main.cpp:1814 | openLocalRar | message | "Erro ao extrair" |
| 82 | src/app/main.cpp:1884 | doProperties | message | title |
| 83 | src/app/main.cpp:1886 | doProperties | message | title |
| 84 | src/app/main.cpp:1898 | doProperties | message | "Cálculo não concluído" |
| 85 | src/app/main.cpp:1902 | doProperties | message | title |
| 86 | src/app/main.cpp:1907 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 87 | src/app/main.cpp:1914 | doSpaceAnalyzer | message | "Índice não concluído" |
| 88 | src/app/main.cpp:1920 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1924 | doSpaceAnalyzer | message | "Análise não concluída" |
| 90 | src/app/main.cpp:1928 | doSpaceAnalyzer | message | "Erro" |
| 91 | src/app/main.cpp:1931 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 92 | src/app/main.cpp:1939 | std::sort | modal | "Maiores itens" |
| 93 | src/app/main.cpp:1956 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1960 | doCopyMove | message | "Movimentação protegida" |
| 95 | src/app/main.cpp:1964 | doCopyMove | message | "Aviso" |
| 96 | src/app/main.cpp:1981 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 97 | src/app/main.cpp:1988 | doCopyMove | message | "Google Drive" |
| 98 | src/app/main.cpp:2003 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:2068 | doCopyMove | message | "Cancelado" |
| 100 | src/app/main.cpp:2072 | doCopyMove | message | "Atenção" |
| 101 | src/app/main.cpp:2074 | doCopyMove | message | "Concluído" |
| 102 | src/app/main.cpp:2099 | doDelete | modal | "Apagar" |
| 103 | src/app/main.cpp:2100 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 104 | src/app/main.cpp:2105 | doDelete | message | "Atenção" |
| 105 | src/app/main.cpp:2108 | doDelete | modal | "Apagar" |
| 106 | src/app/main.cpp:2111 | doDelete | modal | "Pasta importante" |
| 107 | src/app/main.cpp:2122 | doDelete | message | "Exclusão incompleta" |
| 108 | src/app/main.cpp:2135 | doRename | message | "Nome inválido" |
| 109 | src/app/main.cpp:2138 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 110 | src/app/main.cpp:2139 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2141 | doRename | message | "Já existe" |
| 112 | src/app/main.cpp:2143 | doRename | message | "Erro" |
| 113 | src/app/main.cpp:2157 | doMkdir | message | "Nome inválido" |
| 114 | src/app/main.cpp:2159 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 115 | src/app/main.cpp:2161 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2163 | doMkdir | message | "Erro" |
| 117 | src/app/main.cpp:2177 | launchNro | message | "Não disponível" |
| 118 | src/app/main.cpp:2185 | launchNro | message | "Não foi possível abrir" |
| 119 | src/app/main.cpp:2199 | installNroFromSd | message | "Nome inválido" |
| 120 | src/app/main.cpp:2203 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 121 | src/app/main.cpp:2229 | installNroFromSd | drawProgressOverlay |  |
| 122 | src/app/main.cpp:2239 | installNroFromSd | message | "Homebrew instalado" |
| 123 | src/app/main.cpp:2244 | installNroFromSd | message | "Instalação cancelada" |
| 124 | src/app/main.cpp:2246 | installNroFromSd | message | "Nome em uso" |
| 125 | src/app/main.cpp:2248 | installNroFromSd | message | "NRO inválido" |
| 126 | src/app/main.cpp:2251 | installNroFromSd | message | "Falha de leitura" |
| 127 | src/app/main.cpp:2253 | installNroFromSd | message | "Não foi possível instalar" |
| 128 | src/app/main.cpp:2264 | openCur | message | "Limite da navegação" |
| 129 | src/app/main.cpp:2280 | openCur | modal | "Arquivo ZIP" |
| 130 | src/app/main.cpp:2284 | openCur | message | "ZIP" |
| 131 | src/app/main.cpp:2295 | openCur | modal | "Homebrew (.nro)" |
| 132 | src/app/main.cpp:2303 | openCur | message | e.name |
| 133 | src/app/main.cpp:2305 | openCur | message | e.name |
| 134 | src/app/main.cpp:2351 | openFreshDrivePanel | message | "Google Drive" |
| 135 | src/app/main.cpp:2364 | logoutAll | message | "Google Drive" |
| 136 | src/app/main.cpp:2374 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 137 | src/app/main.cpp:2390 | removePickedFlow | message | "Tirar do aplicativo" |
| 138 | src/app/main.cpp:2395 | removePickedFlow | modal | "Tirar do aplicativo" |
| 139 | src/app/main.cpp:2399 | removePickedFlow | message | "Google Drive" |
| 140 | src/app/main.cpp:2448 | cloudMenu | modal | "Google Drive e conta" |
| 141 | src/app/main.cpp:2455 | cloudMenu | message | "Conta preservada" |
| 142 | src/app/main.cpp:2462 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 143 | src/app/main.cpp:2464 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2469 | cloudMenu | modal | "Conectar" |
| 145 | src/app/main.cpp:2491 | cloudMenu | message | "Google Drive" |
| 146 | src/app/main.cpp:2494 | cloudMenu | modal | "Desconectar conta" |
| 147 | src/app/main.cpp:2497 | cloudMenu | modal | "Trocar de conta" |
| 148 | src/app/main.cpp:2502 | cloudMenu | modal | "Esquecer esta conta" |
| 149 | src/app/main.cpp:2504 | cloudMenu | message | "Google Drive" |
| 150 | src/app/main.cpp:2513 | goToPath | message | "Pasta não encontrada" |
| 151 | src/app/main.cpp:2528 | clearFavorites | modal | "Limpar favoritos" |
| 152 | src/app/main.cpp:2533 | clearFavorites | message | "Favoritos preservados" |
| 153 | src/app/main.cpp:2539 | clearFavorites | message | "Favoritos preservados" |
| 154 | src/app/main.cpp:2545 | clearFavorites | message | "Favoritos" |
| 155 | src/app/main.cpp:2551 | favoritesList | message | "Favoritos" |
| 156 | src/app/main.cpp:2555 | favoritesList | modal | "Favoritos" |
| 157 | src/app/main.cpp:2559 | favoritesList | modal | baseName(g_favs\[r\]) |
| 158 | src/app/main.cpp:2572 | historyList | message | "Pastas recentes" |
| 159 | src/app/main.cpp:2577 | historyList | modal | "Pastas recentes" |
| 160 | src/app/main.cpp:2584 | historyList | modal | "Limpar o histórico" |
| 161 | src/app/main.cpp:2603 | favMenu | modal | "Favoritos e histórico" |
| 162 | src/app/main.cpp:2610 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2614 | favMenu | message | "Favoritos" |
| 164 | src/app/main.cpp:2619 | favMenu | message | "Favoritos" |
| 165 | src/app/main.cpp:2637 | sortMenu | modal | "Ordenar e buscar" |
| 166 | src/app/main.cpp:2663 | sortMenu | message | "Diagnóstico de tamanhos" |
| 167 | src/app/main.cpp:2685 | selectionMenu | modal | "Opções de seleção" |
| 168 | src/app/main.cpp:2728 | enqueueTransfer | message | "Fila local" |
| 169 | src/app/main.cpp:2732 | enqueueTransfer | message | "Fila" |
| 170 | src/app/main.cpp:2734 | enqueueTransfer | message | "Fila" |
| 171 | src/app/main.cpp:2737 | enqueueTransfer | message | "Fila cheia" |
| 172 | src/app/main.cpp:2745 | enqueueTransfer | message | "Adicionado à fila" |
| 173 | src/app/main.cpp:2749 | runTransferQueue | message | "Fila vazia" |
| 174 | src/app/main.cpp:2778 | runTransferQueue | message | "Fila interrompida" |
| 175 | src/app/main.cpp:2780 | runTransferQueue | message | "Fila concluída" |
| 176 | src/app/main.cpp:2790 | transferQueueMenu | modal | "Fila de transferências" |
| 177 | src/app/main.cpp:2804 | transferQueueMenu | message | "Fila vazia" |
| 178 | src/app/main.cpp:2813 | transferQueueMenu | modal | "Tarefas pendentes" |
| 179 | src/app/main.cpp:2816 | transferQueueMenu | modal | "Limpar fila" |
| 180 | src/app/main.cpp:2819 | transferQueueMenu | message | "Fila limpa" |
| 181 | src/app/main.cpp:2826 | networkDiagnostic | message | "Diagnóstico de rede" |
| 182 | src/app/main.cpp:2828 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 183 | src/app/main.cpp:2839 | wifiMenu | modal | "Servidor FTP" |
| 184 | src/app/main.cpp:2850 | wifiMenu | modal | "Autorizar FTP" |
| 185 | src/app/main.cpp:2857 | wifiMenu | message | "FTP indisponível" |
| 186 | src/app/main.cpp:2862 | wifiMenu | modal | "Servidor FTP ativo" |
| 187 | src/app/main.cpp:2868 | wifiMenu | modal | "Parar servidor FTP" |
| 188 | src/app/main.cpp:2888 | downloadsMenu | message | "Downloads do Drive" |
| 189 | src/app/main.cpp:2896 | downloadsMenu | message | "Downloads do Drive" |
| 190 | src/app/main.cpp:2905 | downloadsMenu | modal | "Downloads do Drive" |
| 191 | src/app/main.cpp:2914 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 192 | src/app/main.cpp:2919 | downloadsMenu | modal | "Download do Google Drive" |
| 193 | src/app/main.cpp:2944 | downloadsMenu | message | "Downloads do Drive" |
| 194 | src/app/main.cpp:2948 | downloadsMenu | message | "Downloads do Drive" |
| 195 | src/app/main.cpp:3001 | logsMenu | modal | "Migração e logs" |
| 196 | src/app/main.cpp:3007 | logsMenu | message | "Detalhes técnicos" |
| 197 | src/app/main.cpp:3013 | logsMenu | message | "Verificação adiada" |
| 198 | src/app/main.cpp:3037 | logsMenu | message | "Verificação da migração" |
| 199 | src/app/main.cpp:3041 | executablePath | message | "Caminho do NRO em execução" |
| 200 | src/app/main.cpp:3045 | buildMenu | modal | "Versão e diagnósticos" |
| 201 | src/app/main.cpp:3055 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 202 | src/app/main.cpp:3061 | buildMenu | message | "Cópias do aplicativo" |
| 203 | src/app/main.cpp:3073 | buildMenu | modal | "Cópias do aplicativo" |
| 204 | src/app/main.cpp:3085 | buildMenu | message | "Metadados da cópia" |
| 205 | src/app/main.cpp:3131 | performUpdateAction | message | "Consulta não executada" |
| 206 | src/app/main.cpp:3137 | performUpdateAction | modal | "Verificar atualizações" |
| 207 | src/app/main.cpp:3147 | performUpdateAction | message | "Notas da versão" |
| 208 | src/app/main.cpp:3149 | performUpdateAction | modal | "Baixar atualização" |
| 209 | src/app/main.cpp:3153 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3160 | performUpdateAction | message | "Instalação bloqueada" |
| 211 | src/app/main.cpp:3163 | performUpdateAction | message | "Atualizações" |
| 212 | src/app/main.cpp:3165 | performUpdateAction | message | "Canal diferente" |
| 213 | src/app/main.cpp:3166 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 214 | src/app/main.cpp:3173 | performUpdateAction | message | "Auxiliar inválido" |
| 215 | src/app/main.cpp:3187 | performUpdateAction | message | "Rollback" |
| 216 | src/app/main.cpp:3196 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3198 | performUpdateAction | modal | "Canal de atualização" |
| 218 | src/app/main.cpp:3204 | performUpdateAction | message | "Atualizações" |
| 219 | src/app/main.cpp:3214 | updatesMenu | modal | "Atualizações" |
| 220 | src/app/main.cpp:3232 | updatesMenu | message | "Informações técnicas" |
| 221 | src/app/main.cpp:3236 | updatesMenu | modal | "Download e instalação" |
| 222 | src/app/main.cpp:3310 | installJobs | modal | "Instalar jogo" |
| 223 | src/app/main.cpp:3360 | installJobs | modal | "Assinatura não confere" |
| 224 | src/app/main.cpp:3425 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 225 | src/app/main.cpp:3461 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 226 | src/app/main.cpp:3464 | downloadLinkToCard | message | "Link não aceito" |
| 227 | src/app/main.cpp:3473 | downloadLinkToCard | message | "Arquivo já existe" |
| 228 | src/app/main.cpp:3483 | downloadLinkToCard | message | "Download diferente" |
| 229 | src/app/main.cpp:3487 | downloadLinkToCard | modal | "Continuar download" |
| 230 | src/app/main.cpp:3495 | downloadLinkToCard | message | "Espaço insuficiente" |
| 231 | src/app/main.cpp:3499 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3506 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3508 | downloadLinkToCard | message | "Erro" |
| 234 | src/app/main.cpp:3560 | downloadLinkToCard | message | "Erro" |
| 235 | src/app/main.cpp:3566 | downloadLinkToCard | message | "Download concluído" |
| 236 | src/app/main.cpp:3574 | downloadLinkToCard | message | "Download pausado" |
| 237 | src/app/main.cpp:3575 | downloadLinkToCard | message | "Download interrompido" |
| 238 | src/app/main.cpp:3584 | installFromLink | message | "Link inválido" |
| 239 | src/app/main.cpp:3588 | installFromLink | modal | "Instalar jogo por link" |
| 240 | src/app/main.cpp:3594 | installFromLink | message | "Só baixar" |
| 241 | src/app/main.cpp:3613 | installWait | showBusy | {title, status, ""} |
| 242 | src/app/main.cpp:3621 | pickGames | modal | title |
| 243 | src/app/main.cpp:3629 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 244 | src/app/main.cpp:3642 | installFromLocalNetwork | message | "Rede local" |
| 245 | src/app/main.cpp:3647 | installFromLocalNetwork | message | "Endereço inválido" |
| 246 | src/app/main.cpp:3648 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 247 | src/app/main.cpp:3649 | installFromLocalNetwork | message | "Rede local" |
| 248 | src/app/main.cpp:3674 | installFromUsbCable | message | "Cabo USB" |
| 249 | src/app/main.cpp:3719 | queueJobs | message | "Fila de instalação" |
| 250 | src/app/main.cpp:3750 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 251 | src/app/main.cpp:3759 | installOrQueue | modal | "Instalar jogo" |
| 252 | src/app/main.cpp:3802 | installQueueMenu | modal | "Fila de instalação" |
| 253 | src/app/main.cpp:3806 | installQueueMenu | modal | "Esvaziar a fila" |
| 254 | src/app/main.cpp:3820 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 255 | src/app/main.cpp:3834 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 256 | src/app/main.cpp:3837 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 257 | src/app/main.cpp:3838 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 258 | src/app/main.cpp:3890 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 259 | src/app/main.cpp:3893 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 260 | src/app/main.cpp:3911 | installFromUsbDrive | message | "HD ou pendrive" |
| 261 | src/app/main.cpp:3916 | installFromUsbDrive | modal | "HD ou pendrive" |
| 262 | src/app/main.cpp:3942 | installFromUsbDrive | modal | drives\[which\].label |
| 263 | src/app/main.cpp:3987 | installFromPhoneBrowser | message | "Navegador do celular" |
| 264 | src/app/main.cpp:3990 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 265 | src/app/main.cpp:4018 | moveInstalledGame | message | "Mover jogo" |
| 266 | src/app/main.cpp:4021 | moveInstalledGame | modal | "Mover jogo" |
| 267 | src/app/main.cpp:4046 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 268 | src/app/main.cpp:4052 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 269 | src/app/main.cpp:4055 | installedGamesMenu | message | "Jogos instalados" |
| 270 | src/app/main.cpp:4068 | std::sort | message | "Jogos instalados" |
| 271 | src/app/main.cpp:4069 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 272 | src/app/main.cpp:4076 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 273 | src/app/main.cpp:4092 | std::sort | modal | "Jogo instalado" |
| 274 | src/app/main.cpp:4095 | std::sort | modal | "Desinstalar jogo" |
| 275 | src/app/main.cpp:4098 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 276 | src/app/main.cpp:4102 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 277 | src/app/main.cpp:4144 | backupSaveToCard | message | "Backup do save" |
| 278 | src/app/main.cpp:4152 | backupSaveToCard | message | "Backup do save" |
| 279 | src/app/main.cpp:4153 | backupSaveToCard | message | "Backup do save" |
| 280 | src/app/main.cpp:4159 | restoreSaveFrom | modal | "Restaurar save" |
| 281 | src/app/main.cpp:4165 | restoreSaveFrom | message | "Restaurar save" |
| 282 | src/app/main.cpp:4174 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 283 | src/app/main.cpp:4183 | driveSavesFolder | message | "Google Drive" |
| 284 | src/app/main.cpp:4188 | driveSavesFolder | message | "Google Drive" |
| 285 | src/app/main.cpp:4219 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 286 | src/app/main.cpp:4226 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 287 | src/app/main.cpp:4228 | restoreFromDrive | message | "Google Drive" |
| 288 | src/app/main.cpp:4234 | std::sort | message | "Saves no Google Drive" |
| 289 | src/app/main.cpp:4237 | std::sort | modal | "Restaurar do Google Drive" |
| 290 | src/app/main.cpp:4256 | std::sort | message | "Google Drive" |
| 291 | src/app/main.cpp:4264 | saveActions | modal | "Save: " + gameName |
| 292 | src/app/main.cpp:4274 | saveActions | message | "Restaurar save" |
| 293 | src/app/main.cpp:4277 | saveActions | modal | "Restaurar do cartão" |
| 294 | src/app/main.cpp:4284 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 295 | src/app/main.cpp:4287 | savesMenuFiltered | message | "Saves" |
| 296 | src/app/main.cpp:4300 | std::sort | message | "Saves" |
| 297 | src/app/main.cpp:4306 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 298 | src/app/main.cpp:4319 | installMenu | modal | "Instalar jogos" |
| 299 | src/app/main.cpp:4334 | installMenu | message | "Atualizações e DLCs" |
| 300 | src/app/main.cpp:4361 | queueSelectedGames | message | "Fila de instalação" |
| 301 | src/app/main.cpp:4370 | installSelectedGames | message | "Instalar jogo" |
| 302 | src/app/main.cpp:4387 | extractSelectedZips | message | "ZIP" |
| 303 | src/app/main.cpp:4393 | extractSelectedZips | message | "ZIP" |
| 304 | src/app/main.cpp:4398 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 305 | src/app/main.cpp:4403 | extractSelectedZips | message | "ZIP" |
| 306 | src/app/main.cpp:4429 | filesAndFoldersMenu | modal | "Painel atual" |
| 307 | src/app/main.cpp:4440 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 308 | src/app/main.cpp:4444 | filesAndFoldersMenu | message | "Pasta atual" |
| 309 | src/app/main.cpp:4459 | transfersMenu | modal | "Transferências" |
| 310 | src/app/main.cpp:4513 | ~Reset | modal | "Durante a operação" |
| 311 | src/app/main.cpp:4525 | ~Reset | message | "Operação em andamento" |
| 312 | src/app/main.cpp:4534 | ~Reset | message | "Operação em andamento" |
| 313 | src/app/main.cpp:4567 | freeSpaceMenu | modal | "Liberar espaço" |
| 314 | src/app/main.cpp:4573 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 315 | src/app/main.cpp:4580 | freeSpaceMenu | message | "Liberar espaço" |
| 316 | src/app/main.cpp:4590 | freeSpaceMenu | message | "Restos" |
| 317 | src/app/main.cpp:4599 | freeSpaceMenu | modal | "Apagar os restos?" |
| 318 | src/app/main.cpp:4606 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 319 | src/app/main.cpp:4617 | freeSpaceMenu | message | "Liberar espaço" |
| 320 | src/app/main.cpp:4626 | organizationMenu | modal | "Organização" |
| 321 | src/app/main.cpp:4662 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 322 | src/app/main.cpp:4700 | systemMenu | modal | "Sistema" |
| 323 | src/app/main.cpp:4727 | systemMenu | message | "Conferir jogos" |
| 324 | src/app/main.cpp:4778 | drawTiles | drawText | tiles\[i\].title |
| 325 | src/app/main.cpp:4784 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 326 | src/app/main.cpp:4799 | drawScreenHeader | drawText | title |
| 327 | src/app/main.cpp:4800 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 328 | src/app/main.cpp:4803 | drawScreenHeader | drawText | "microSD" |
| 329 | src/app/main.cpp:4804 | drawScreenHeader | drawText | fmtSize(g_free) + " livres" |
| 330 | src/app/main.cpp:4818 | drawCoffeeButton | drawText | kCoffee.label |
| 331 | src/app/main.cpp:4821 | drawCoffeeButton | drawText | "Y" |
| 332 | src/app/main.cpp:4899 | tileScreen | drawText | g_hint |
| 333 | src/app/main.cpp:4947 | phoneWait | modal | "Parar o envio?" |
| 334 | src/app/main.cpp:4966 | phoneWait | drawWrapped | fXS |
| 335 | src/app/main.cpp:4968 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 336 | src/app/main.cpp:4969 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 337 | src/app/main.cpp:4970 | phoneWait | drawText | "ou digite no navegador:" |
| 338 | src/app/main.cpp:4972 | phoneWait | drawText | status.address |
| 339 | src/app/main.cpp:4973 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 340 | src/app/main.cpp:4974 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 341 | src/app/main.cpp:4976 | phoneWait | drawText | "Recebendo " + status.current |
| 342 | src/app/main.cpp:4980 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 343 | src/app/main.cpp:4988 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 344 | src/app/main.cpp:4989 | phoneWait | drawText | "Último: " + status.received.back() |
| 345 | src/app/main.cpp:4991 | phoneWait | drawText | "Esperando o celular..." |
| 346 | src/app/main.cpp:4994 | phoneWait | drawText | "B  Concluir" |
| 347 | src/app/main.cpp:5017 | addFromPhone | message | "Adicionar do celular" |
| 348 | src/app/main.cpp:5030 | addFromPhone | message | "Arquivos recebidos" |
| 349 | src/app/main.cpp:5034 | addFromPhone | modal | "Arquivos recebidos" |
| 350 | src/app/main.cpp:5043 | addLinkUrl | message | "Link inválido" |
| 351 | src/app/main.cpp:5047 | addLinkUrl | modal | "Esse link é de um jogo" |
| 352 | src/app/main.cpp:5068 | addFromLink | modal | "Por link da internet" |
| 353 | src/app/main.cpp:5108 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 354 | src/app/main.cpp:5111 | addFilesWizard | message | "Apagar do cartão" |
| 355 | src/app/main.cpp:5126 | themeSaved | message | "Tema aplicado" |
| 356 | src/app/main.cpp:5171 | themePicker | drawText | "Tema" |
| 357 | src/app/main.cpp:5172 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 358 | src/app/main.cpp:5186 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 359 | src/app/main.cpp:5187 | themePicker | drawText | "em uso" |
| 360 | src/app/main.cpp:5205 | languagePicker | modal | "Idioma" |
| 361 | src/app/main.cpp:5282 | welcomeTour | drawText | pages\[page\].title |
| 362 | src/app/main.cpp:5283 | welcomeTour | drawWrapped | fM |
| 363 | src/app/main.cpp:5287 | welcomeTour | drawText | "Pular" |
| 364 | src/app/main.cpp:5289 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 365 | src/app/main.cpp:5301 | settingsMenu | modal | "Configurações" |
| 366 | src/app/main.cpp:5338 | homeScreen | message | "Operação em andamento" |
| 367 | src/app/main.cpp:5342 | homeScreen | message | "Operação em andamento" |
| 368 | src/app/main.cpp:5359 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 369 | src/app/main.cpp:5441 | actionsMenu | modal | "Ações" |
| 370 | src/app/main.cpp:5444 | actionsMenu | modal | "Índice do microSD" |
| 371 | src/app/main.cpp:5460 | actionsMenu | message | "Seleção alterada" |
| 372 | src/app/main.cpp:5476 | actionsMenu | modal | "Compactar em ZIP" |
| 373 | src/app/main.cpp:5598 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 374 | src/app/main.cpp:5600 | initializeLocalUi | message | "Detalhes técnicos" |
| 375 | src/app/main.cpp:5711 | main | message | "Auxiliar nao iniciado" |
| 376 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 377 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 378 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 379 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 380 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 381 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 382 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 383 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 384 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 385 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 386 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 387 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 388 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 389 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 390 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 391 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 392 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 393 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 394 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 395 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 396 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 397 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 398 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 399 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 400 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 401 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? "Detalhes" : title_ |
| 402 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 403 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 404 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 405 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 406 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 407 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 408 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 409 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 410 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 411 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 412 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 413 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 414 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 415 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 416 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 417 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 418 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 419 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 420 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 421 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer\[i\].key |
| 422 | src/ui/menu_view.cpp:13 | drawFooter | drawText | navigation::footer\[i\].label |
| 423 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 424 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 425 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 426 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 427 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 428 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 429 | src/ui/renderer.cpp:364 | drawIcon | drawText | "?" |
| 430 | src/ui/renderer.cpp:431 | drawKeyHint | drawText | key |
| 431 | src/ui/renderer.cpp:432 | drawKeyHint | drawText | label |
| 432 | src/ui/renderer.cpp:508 | drawWrapped | drawText | lines\[i\] |
| 433 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 434 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 435 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 436 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 437 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
