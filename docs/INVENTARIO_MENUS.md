# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:575 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:579 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:585 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:587 | drawPane | drawText | friendlyPath(p, w - 100 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:595 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:596 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:605 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:606 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:632 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:639 | drawPane | drawText | db |
| 11 | src/app/main.cpp:642 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:644 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:667 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:674 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:679 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:683 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:684 | drawMain | drawText | t |
| 18 | src/app/main.cpp:700 | drawMain | drawText | text |
| 19 | src/app/main.cpp:722 | drawMain | drawText | line |
| 20 | src/app/main.cpp:916 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:928 | message | modal | title |
| 22 | src/app/main.cpp:954 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1132 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1153 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1199 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1218 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1223 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1293 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1314 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1318 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1326 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1349 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1354 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1359 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1361 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1390 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1391 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1393 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1395 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1398 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1399 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1402 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1406 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1411 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1422 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1426 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1432 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1461 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1465 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1468 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1469 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1471 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1473 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1477 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1479 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1490 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1492 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1504 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1543 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1677 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1680 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1687 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1703 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1714 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1716 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1722 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1742 | doCompressZip | message | "Cancelado" |
| 68 | src/app/main.cpp:1745 | doCompressZip | message | "Erro ao compactar" |
| 69 | src/app/main.cpp:1750 | showZipInfo | message | "ZIP" |
| 70 | src/app/main.cpp:1751 | showZipInfo | message | baseName(zipPath) |
| 71 | src/app/main.cpp:1793 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1806 | openLocalRar | modal | "Arquivo RAR" |
| 73 | src/app/main.cpp:1813 | openLocalRar | message | "RAR" |
| 74 | src/app/main.cpp:1835 | openLocalRar | drawProgressOverlay |  |
| 75 | src/app/main.cpp:1846 | openLocalRar | message | "Extração concluída" |
| 76 | src/app/main.cpp:1848 | openLocalRar | message | "Cancelado" |
| 77 | src/app/main.cpp:1850 | openLocalRar | message | "Senha não aceita" |
| 78 | src/app/main.cpp:1852 | openLocalRar | message | "RAR não compatível" |
| 79 | src/app/main.cpp:1854 | openLocalRar | message | "Falta uma parte" |
| 80 | src/app/main.cpp:1856 | openLocalRar | message | "Destino já existe" |
| 81 | src/app/main.cpp:1858 | openLocalRar | message | "Erro ao gravar" |
| 82 | src/app/main.cpp:1860 | openLocalRar | message | "Erro ao extrair" |
| 83 | src/app/main.cpp:1930 | doProperties | message | title |
| 84 | src/app/main.cpp:1932 | doProperties | message | title |
| 85 | src/app/main.cpp:1944 | doProperties | message | "Cálculo não concluído" |
| 86 | src/app/main.cpp:1948 | doProperties | message | title |
| 87 | src/app/main.cpp:1953 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 88 | src/app/main.cpp:1960 | doSpaceAnalyzer | message | "Índice não concluído" |
| 89 | src/app/main.cpp:1966 | doSpaceAnalyzer | message | "Análise não concluída" |
| 90 | src/app/main.cpp:1970 | doSpaceAnalyzer | message | "Análise não concluída" |
| 91 | src/app/main.cpp:1974 | doSpaceAnalyzer | message | "Erro" |
| 92 | src/app/main.cpp:1977 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 93 | src/app/main.cpp:1985 | std::sort | modal | "Maiores itens" |
| 94 | src/app/main.cpp:2002 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:2006 | doCopyMove | message | "Movimentação protegida" |
| 96 | src/app/main.cpp:2010 | doCopyMove | message | "Aviso" |
| 97 | src/app/main.cpp:2027 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 98 | src/app/main.cpp:2034 | doCopyMove | message | "Google Drive" |
| 99 | src/app/main.cpp:2049 | doCopyMove | message | "Cancelado" |
| 100 | src/app/main.cpp:2114 | doCopyMove | message | "Cancelado" |
| 101 | src/app/main.cpp:2118 | doCopyMove | message | "Atenção" |
| 102 | src/app/main.cpp:2120 | doCopyMove | message | "Concluído" |
| 103 | src/app/main.cpp:2145 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2146 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 105 | src/app/main.cpp:2151 | doDelete | message | "Atenção" |
| 106 | src/app/main.cpp:2154 | doDelete | modal | "Apagar" |
| 107 | src/app/main.cpp:2157 | doDelete | modal | "Pasta importante" |
| 108 | src/app/main.cpp:2168 | doDelete | message | "Exclusão incompleta" |
| 109 | src/app/main.cpp:2181 | doRename | message | "Nome inválido" |
| 110 | src/app/main.cpp:2184 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 111 | src/app/main.cpp:2185 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2187 | doRename | message | "Já existe" |
| 113 | src/app/main.cpp:2189 | doRename | message | "Erro" |
| 114 | src/app/main.cpp:2203 | doMkdir | message | "Nome inválido" |
| 115 | src/app/main.cpp:2205 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 116 | src/app/main.cpp:2207 | doMkdir | message | "Erro" |
| 117 | src/app/main.cpp:2209 | doMkdir | message | "Erro" |
| 118 | src/app/main.cpp:2223 | launchNro | message | "Não disponível" |
| 119 | src/app/main.cpp:2231 | launchNro | message | "Não foi possível abrir" |
| 120 | src/app/main.cpp:2245 | installNroFromSd | message | "Nome inválido" |
| 121 | src/app/main.cpp:2249 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 122 | src/app/main.cpp:2275 | installNroFromSd | drawProgressOverlay |  |
| 123 | src/app/main.cpp:2285 | installNroFromSd | message | "Homebrew instalado" |
| 124 | src/app/main.cpp:2290 | installNroFromSd | message | "Instalação cancelada" |
| 125 | src/app/main.cpp:2292 | installNroFromSd | message | "Nome em uso" |
| 126 | src/app/main.cpp:2294 | installNroFromSd | message | "NRO inválido" |
| 127 | src/app/main.cpp:2297 | installNroFromSd | message | "Falha de leitura" |
| 128 | src/app/main.cpp:2299 | installNroFromSd | message | "Não foi possível instalar" |
| 129 | src/app/main.cpp:2310 | openCur | message | "Limite da navegação" |
| 130 | src/app/main.cpp:2326 | openCur | modal | "Arquivo ZIP" |
| 131 | src/app/main.cpp:2330 | openCur | message | "ZIP" |
| 132 | src/app/main.cpp:2341 | openCur | modal | "Homebrew (.nro)" |
| 133 | src/app/main.cpp:2349 | openCur | message | e.name |
| 134 | src/app/main.cpp:2351 | openCur | message | e.name |
| 135 | src/app/main.cpp:2397 | openFreshDrivePanel | message | "Google Drive" |
| 136 | src/app/main.cpp:2410 | logoutAll | message | "Google Drive" |
| 137 | src/app/main.cpp:2420 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 138 | src/app/main.cpp:2436 | removePickedFlow | message | "Tirar do aplicativo" |
| 139 | src/app/main.cpp:2441 | removePickedFlow | modal | "Tirar do aplicativo" |
| 140 | src/app/main.cpp:2445 | removePickedFlow | message | "Google Drive" |
| 141 | src/app/main.cpp:2494 | cloudMenu | modal | "Google Drive e conta" |
| 142 | src/app/main.cpp:2501 | cloudMenu | message | "Conta preservada" |
| 143 | src/app/main.cpp:2508 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 144 | src/app/main.cpp:2510 | cloudMenu | message | "Google Drive" |
| 145 | src/app/main.cpp:2515 | cloudMenu | modal | "Conectar" |
| 146 | src/app/main.cpp:2537 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2540 | cloudMenu | modal | "Desconectar conta" |
| 148 | src/app/main.cpp:2543 | cloudMenu | modal | "Trocar de conta" |
| 149 | src/app/main.cpp:2548 | cloudMenu | modal | "Esquecer esta conta" |
| 150 | src/app/main.cpp:2550 | cloudMenu | message | "Google Drive" |
| 151 | src/app/main.cpp:2559 | goToPath | message | "Pasta não encontrada" |
| 152 | src/app/main.cpp:2574 | clearFavorites | modal | "Limpar favoritos" |
| 153 | src/app/main.cpp:2579 | clearFavorites | message | "Favoritos preservados" |
| 154 | src/app/main.cpp:2585 | clearFavorites | message | "Favoritos preservados" |
| 155 | src/app/main.cpp:2591 | clearFavorites | message | "Favoritos" |
| 156 | src/app/main.cpp:2597 | favoritesList | message | "Favoritos" |
| 157 | src/app/main.cpp:2601 | favoritesList | modal | "Favoritos" |
| 158 | src/app/main.cpp:2609 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 159 | src/app/main.cpp:2622 | historyList | message | "Pastas recentes" |
| 160 | src/app/main.cpp:2628 | historyList | modal | "Pastas recentes" |
| 161 | src/app/main.cpp:2635 | historyList | modal | "Limpar o histórico" |
| 162 | src/app/main.cpp:2654 | favMenu | modal | "Favoritos e histórico" |
| 163 | src/app/main.cpp:2661 | favMenu | message | "Favoritos" |
| 164 | src/app/main.cpp:2665 | favMenu | message | "Favoritos" |
| 165 | src/app/main.cpp:2670 | favMenu | message | "Favoritos" |
| 166 | src/app/main.cpp:2688 | sortMenu | modal | "Ordenar e buscar" |
| 167 | src/app/main.cpp:2714 | sortMenu | message | "Diagnóstico de tamanhos" |
| 168 | src/app/main.cpp:2736 | selectionMenu | modal | "Opções de seleção" |
| 169 | src/app/main.cpp:2779 | enqueueTransfer | message | "Fila local" |
| 170 | src/app/main.cpp:2783 | enqueueTransfer | message | "Fila" |
| 171 | src/app/main.cpp:2785 | enqueueTransfer | message | "Fila" |
| 172 | src/app/main.cpp:2788 | enqueueTransfer | message | "Fila cheia" |
| 173 | src/app/main.cpp:2796 | enqueueTransfer | message | "Adicionado à fila" |
| 174 | src/app/main.cpp:2800 | runTransferQueue | message | "Fila vazia" |
| 175 | src/app/main.cpp:2829 | runTransferQueue | message | "Fila interrompida" |
| 176 | src/app/main.cpp:2831 | runTransferQueue | message | "Fila concluída" |
| 177 | src/app/main.cpp:2841 | transferQueueMenu | modal | "Fila de transferências" |
| 178 | src/app/main.cpp:2855 | transferQueueMenu | message | "Fila vazia" |
| 179 | src/app/main.cpp:2864 | transferQueueMenu | modal | "Tarefas pendentes" |
| 180 | src/app/main.cpp:2867 | transferQueueMenu | modal | "Limpar fila" |
| 181 | src/app/main.cpp:2870 | transferQueueMenu | message | "Fila limpa" |
| 182 | src/app/main.cpp:2877 | networkDiagnostic | message | "Diagnóstico de rede" |
| 183 | src/app/main.cpp:2879 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 184 | src/app/main.cpp:2890 | wifiMenu | modal | "Servidor FTP" |
| 185 | src/app/main.cpp:2901 | wifiMenu | modal | "Autorizar FTP" |
| 186 | src/app/main.cpp:2908 | wifiMenu | message | "FTP indisponível" |
| 187 | src/app/main.cpp:2913 | wifiMenu | modal | "Servidor FTP ativo" |
| 188 | src/app/main.cpp:2919 | wifiMenu | modal | "Parar servidor FTP" |
| 189 | src/app/main.cpp:2939 | downloadsMenu | message | "Downloads do Drive" |
| 190 | src/app/main.cpp:2947 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2956 | downloadsMenu | modal | "Downloads do Drive" |
| 192 | src/app/main.cpp:2965 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 193 | src/app/main.cpp:2970 | downloadsMenu | modal | "Download do Google Drive" |
| 194 | src/app/main.cpp:2995 | downloadsMenu | message | "Downloads do Drive" |
| 195 | src/app/main.cpp:2999 | downloadsMenu | message | "Downloads do Drive" |
| 196 | src/app/main.cpp:3052 | logsMenu | modal | "Migração e logs" |
| 197 | src/app/main.cpp:3058 | logsMenu | message | "Detalhes técnicos" |
| 198 | src/app/main.cpp:3064 | logsMenu | message | "Verificação adiada" |
| 199 | src/app/main.cpp:3088 | logsMenu | message | "Verificação da migração" |
| 200 | src/app/main.cpp:3092 | executablePath | message | "Caminho do NRO em execução" |
| 201 | src/app/main.cpp:3096 | buildMenu | modal | "Versão e diagnósticos" |
| 202 | src/app/main.cpp:3106 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 203 | src/app/main.cpp:3112 | buildMenu | message | "Cópias do aplicativo" |
| 204 | src/app/main.cpp:3124 | buildMenu | modal | "Cópias do aplicativo" |
| 205 | src/app/main.cpp:3136 | buildMenu | message | "Metadados da cópia" |
| 206 | src/app/main.cpp:3182 | performUpdateAction | message | "Consulta não executada" |
| 207 | src/app/main.cpp:3188 | performUpdateAction | modal | "Verificar atualizações" |
| 208 | src/app/main.cpp:3198 | performUpdateAction | message | "Notas da versão" |
| 209 | src/app/main.cpp:3200 | performUpdateAction | modal | "Baixar atualização" |
| 210 | src/app/main.cpp:3204 | performUpdateAction | message | "Atualizações" |
| 211 | src/app/main.cpp:3211 | performUpdateAction | message | "Instalação bloqueada" |
| 212 | src/app/main.cpp:3214 | performUpdateAction | message | "Atualizações" |
| 213 | src/app/main.cpp:3216 | performUpdateAction | message | "Canal diferente" |
| 214 | src/app/main.cpp:3217 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 215 | src/app/main.cpp:3224 | performUpdateAction | message | "Auxiliar inválido" |
| 216 | src/app/main.cpp:3238 | performUpdateAction | message | "Rollback" |
| 217 | src/app/main.cpp:3247 | performUpdateAction | message | "Atualizações" |
| 218 | src/app/main.cpp:3249 | performUpdateAction | modal | "Canal de atualização" |
| 219 | src/app/main.cpp:3255 | performUpdateAction | message | "Atualizações" |
| 220 | src/app/main.cpp:3265 | updatesMenu | modal | "Atualizações" |
| 221 | src/app/main.cpp:3283 | updatesMenu | message | "Informações técnicas" |
| 222 | src/app/main.cpp:3287 | updatesMenu | modal | "Download e instalação" |
| 223 | src/app/main.cpp:3361 | installJobs | modal | "Instalar jogo" |
| 224 | src/app/main.cpp:3411 | installJobs | modal | "Assinatura não confere" |
| 225 | src/app/main.cpp:3476 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 226 | src/app/main.cpp:3512 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 227 | src/app/main.cpp:3515 | downloadLinkToCard | message | "Link não aceito" |
| 228 | src/app/main.cpp:3524 | downloadLinkToCard | message | "Arquivo já existe" |
| 229 | src/app/main.cpp:3534 | downloadLinkToCard | message | "Download diferente" |
| 230 | src/app/main.cpp:3538 | downloadLinkToCard | modal | "Continuar download" |
| 231 | src/app/main.cpp:3546 | downloadLinkToCard | message | "Espaço insuficiente" |
| 232 | src/app/main.cpp:3552 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3562 | downloadLinkToCard | message | "Erro" |
| 234 | src/app/main.cpp:3566 | downloadLinkToCard | message | "Erro" |
| 235 | src/app/main.cpp:3618 | downloadLinkToCard | message | "Erro" |
| 236 | src/app/main.cpp:3624 | downloadLinkToCard | message | "Download concluído" |
| 237 | src/app/main.cpp:3632 | downloadLinkToCard | message | "Download pausado" |
| 238 | src/app/main.cpp:3633 | downloadLinkToCard | message | "Download interrompido" |
| 239 | src/app/main.cpp:3642 | installFromLink | message | "Link inválido" |
| 240 | src/app/main.cpp:3646 | installFromLink | modal | "Instalar jogo por link" |
| 241 | src/app/main.cpp:3652 | installFromLink | message | "Só baixar" |
| 242 | src/app/main.cpp:3671 | installWait | showBusy | {title, status, ""} |
| 243 | src/app/main.cpp:3679 | pickGames | modal | title |
| 244 | src/app/main.cpp:3687 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 245 | src/app/main.cpp:3700 | installFromLocalNetwork | message | "Rede local" |
| 246 | src/app/main.cpp:3705 | installFromLocalNetwork | message | "Endereço inválido" |
| 247 | src/app/main.cpp:3706 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 248 | src/app/main.cpp:3707 | installFromLocalNetwork | message | "Rede local" |
| 249 | src/app/main.cpp:3732 | installFromUsbCable | message | "Cabo USB" |
| 250 | src/app/main.cpp:3777 | queueJobs | message | "Fila de instalação" |
| 251 | src/app/main.cpp:3808 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 252 | src/app/main.cpp:3817 | installOrQueue | modal | "Instalar jogo" |
| 253 | src/app/main.cpp:3860 | installQueueMenu | modal | "Fila de instalação" |
| 254 | src/app/main.cpp:3864 | installQueueMenu | modal | "Esvaziar a fila" |
| 255 | src/app/main.cpp:3878 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 256 | src/app/main.cpp:3892 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 257 | src/app/main.cpp:3895 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 258 | src/app/main.cpp:3896 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 259 | src/app/main.cpp:3948 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 260 | src/app/main.cpp:3951 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 261 | src/app/main.cpp:3969 | installFromUsbDrive | message | "HD ou pendrive" |
| 262 | src/app/main.cpp:3974 | installFromUsbDrive | modal | "HD ou pendrive" |
| 263 | src/app/main.cpp:4000 | installFromUsbDrive | modal | drives\[which\].label |
| 264 | src/app/main.cpp:4045 | installFromPhoneBrowser | message | "Navegador do celular" |
| 265 | src/app/main.cpp:4048 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 266 | src/app/main.cpp:4076 | moveInstalledGame | message | "Mover jogo" |
| 267 | src/app/main.cpp:4079 | moveInstalledGame | modal | "Mover jogo" |
| 268 | src/app/main.cpp:4104 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 269 | src/app/main.cpp:4110 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 270 | src/app/main.cpp:4113 | installedGamesMenu | message | "Jogos instalados" |
| 271 | src/app/main.cpp:4126 | std::sort | message | "Jogos instalados" |
| 272 | src/app/main.cpp:4127 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 273 | src/app/main.cpp:4134 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 274 | src/app/main.cpp:4150 | std::sort | modal | "Jogo instalado" |
| 275 | src/app/main.cpp:4153 | std::sort | modal | "Desinstalar jogo" |
| 276 | src/app/main.cpp:4156 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 277 | src/app/main.cpp:4160 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 278 | src/app/main.cpp:4205 | backupSaveToCard | message | "Backup do save" |
| 279 | src/app/main.cpp:4213 | backupSaveToCard | message | "Backup do save" |
| 280 | src/app/main.cpp:4214 | backupSaveToCard | message | "Backup do save" |
| 281 | src/app/main.cpp:4220 | restoreSaveFrom | modal | "Restaurar save" |
| 282 | src/app/main.cpp:4227 | restoreSaveFrom | message | "Restaurar save" |
| 283 | src/app/main.cpp:4246 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 284 | src/app/main.cpp:4256 | driveSavesFolder | message | "Google Drive" |
| 285 | src/app/main.cpp:4261 | driveSavesFolder | message | "Google Drive" |
| 286 | src/app/main.cpp:4292 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 287 | src/app/main.cpp:4299 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 288 | src/app/main.cpp:4301 | restoreFromDrive | message | "Google Drive" |
| 289 | src/app/main.cpp:4307 | std::sort | message | "Saves no Google Drive" |
| 290 | src/app/main.cpp:4310 | std::sort | modal | "Restaurar do Google Drive" |
| 291 | src/app/main.cpp:4335 | std::sort | message | "Google Drive" |
| 292 | src/app/main.cpp:4343 | saveActions | modal | "Save: " + gameName |
| 293 | src/app/main.cpp:4353 | saveActions | message | "Restaurar save" |
| 294 | src/app/main.cpp:4356 | saveActions | modal | "Restaurar do cartão" |
| 295 | src/app/main.cpp:4363 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 296 | src/app/main.cpp:4366 | savesMenuFiltered | message | "Saves" |
| 297 | src/app/main.cpp:4379 | std::sort | message | "Saves" |
| 298 | src/app/main.cpp:4385 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 299 | src/app/main.cpp:4398 | installMenu | modal | "Instalar jogos" |
| 300 | src/app/main.cpp:4413 | installMenu | message | "Atualizações e DLCs" |
| 301 | src/app/main.cpp:4440 | queueSelectedGames | message | "Fila de instalação" |
| 302 | src/app/main.cpp:4449 | installSelectedGames | message | "Instalar jogo" |
| 303 | src/app/main.cpp:4466 | extractSelectedZips | message | "ZIP" |
| 304 | src/app/main.cpp:4472 | extractSelectedZips | message | "ZIP" |
| 305 | src/app/main.cpp:4477 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 306 | src/app/main.cpp:4482 | extractSelectedZips | message | "ZIP" |
| 307 | src/app/main.cpp:4508 | filesAndFoldersMenu | modal | "Painel atual" |
| 308 | src/app/main.cpp:4519 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 309 | src/app/main.cpp:4523 | filesAndFoldersMenu | message | "Pasta atual" |
| 310 | src/app/main.cpp:4538 | transfersMenu | modal | "Transferências" |
| 311 | src/app/main.cpp:4592 | ~Reset | modal | "Durante a operação" |
| 312 | src/app/main.cpp:4604 | ~Reset | message | "Operação em andamento" |
| 313 | src/app/main.cpp:4613 | ~Reset | message | "Operação em andamento" |
| 314 | src/app/main.cpp:4646 | freeSpaceMenu | modal | "Liberar espaço" |
| 315 | src/app/main.cpp:4652 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 316 | src/app/main.cpp:4659 | freeSpaceMenu | message | "Liberar espaço" |
| 317 | src/app/main.cpp:4669 | freeSpaceMenu | message | "Restos" |
| 318 | src/app/main.cpp:4678 | freeSpaceMenu | modal | "Apagar os restos?" |
| 319 | src/app/main.cpp:4685 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 320 | src/app/main.cpp:4696 | freeSpaceMenu | message | "Liberar espaço" |
| 321 | src/app/main.cpp:4705 | organizationMenu | modal | "Organização" |
| 322 | src/app/main.cpp:4742 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 323 | src/app/main.cpp:4781 | systemMenu | modal | "Sistema" |
| 324 | src/app/main.cpp:4808 | systemMenu | message | "Conferir jogos" |
| 325 | src/app/main.cpp:4859 | drawTiles | drawText | tiles\[i\].title |
| 326 | src/app/main.cpp:4865 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 327 | src/app/main.cpp:4880 | drawScreenHeader | drawText | title |
| 328 | src/app/main.cpp:4881 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 329 | src/app/main.cpp:4884 | drawScreenHeader | drawText | "microSD" |
| 330 | src/app/main.cpp:4885 | drawScreenHeader | drawText | fmtSize(g_free) + " livres" |
| 331 | src/app/main.cpp:4899 | drawCoffeeButton | drawText | kCoffee.label |
| 332 | src/app/main.cpp:4902 | drawCoffeeButton | drawText | "Y" |
| 333 | src/app/main.cpp:4980 | tileScreen | drawText | g_hint |
| 334 | src/app/main.cpp:5028 | phoneWait | modal | "Parar o envio?" |
| 335 | src/app/main.cpp:5051 | phoneWait | drawWrapped | fXS |
| 336 | src/app/main.cpp:5053 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 337 | src/app/main.cpp:5054 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 338 | src/app/main.cpp:5055 | phoneWait | drawText | "ou digite no navegador:" |
| 339 | src/app/main.cpp:5057 | phoneWait | drawText | status.address |
| 340 | src/app/main.cpp:5058 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 341 | src/app/main.cpp:5059 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 342 | src/app/main.cpp:5061 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 343 | src/app/main.cpp:5065 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 344 | src/app/main.cpp:5073 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 345 | src/app/main.cpp:5074 | phoneWait | drawText | "Último: " + status.received.back() |
| 346 | src/app/main.cpp:5076 | phoneWait | drawText | "Esperando o celular..." |
| 347 | src/app/main.cpp:5079 | phoneWait | drawText | "B  Concluir" |
| 348 | src/app/main.cpp:5102 | addFromPhone | message | "Adicionar do celular" |
| 349 | src/app/main.cpp:5115 | addFromPhone | message | "Arquivos recebidos" |
| 350 | src/app/main.cpp:5119 | addFromPhone | modal | "Arquivos recebidos" |
| 351 | src/app/main.cpp:5128 | addLinkUrl | message | "Link inválido" |
| 352 | src/app/main.cpp:5132 | addLinkUrl | modal | "Esse link é de um jogo" |
| 353 | src/app/main.cpp:5153 | addFromLink | modal | "Por link da internet" |
| 354 | src/app/main.cpp:5193 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 355 | src/app/main.cpp:5196 | addFilesWizard | message | "Apagar do cartão" |
| 356 | src/app/main.cpp:5212 | themeSaved | message | "Tema aplicado" |
| 357 | src/app/main.cpp:5214 | themeSaved | message | "Tema aplicado" |
| 358 | src/app/main.cpp:5260 | themePicker | drawText | "Tema" |
| 359 | src/app/main.cpp:5261 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 360 | src/app/main.cpp:5278 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 361 | src/app/main.cpp:5279 | themePicker | drawText | "em uso" |
| 362 | src/app/main.cpp:5297 | languagePicker | modal | "Idioma" |
| 363 | src/app/main.cpp:5374 | welcomeTour | drawText | pages\[page\].title |
| 364 | src/app/main.cpp:5375 | welcomeTour | drawWrapped | fM |
| 365 | src/app/main.cpp:5379 | welcomeTour | drawText | "Pular" |
| 366 | src/app/main.cpp:5381 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 367 | src/app/main.cpp:5393 | settingsMenu | modal | "Configurações" |
| 368 | src/app/main.cpp:5430 | homeScreen | message | "Operação em andamento" |
| 369 | src/app/main.cpp:5434 | homeScreen | message | "Operação em andamento" |
| 370 | src/app/main.cpp:5451 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 371 | src/app/main.cpp:5533 | actionsMenu | modal | "Ações" |
| 372 | src/app/main.cpp:5536 | actionsMenu | modal | "Índice do microSD" |
| 373 | src/app/main.cpp:5552 | actionsMenu | message | "Seleção alterada" |
| 374 | src/app/main.cpp:5568 | actionsMenu | modal | "Compactar em ZIP" |
| 375 | src/app/main.cpp:5690 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 376 | src/app/main.cpp:5692 | initializeLocalUi | message | "Detalhes técnicos" |
| 377 | src/app/main.cpp:5826 | main | message | "Auxiliar nao iniciado" |
| 378 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 379 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 380 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 381 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 382 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 383 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 384 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 385 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 386 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 387 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 388 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 389 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 390 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 391 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 392 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 393 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 394 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 395 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 396 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 397 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 398 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 399 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 400 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 401 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 402 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 403 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 404 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 405 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 406 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 407 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 408 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 409 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 410 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 411 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 412 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 413 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 414 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 415 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 416 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 417 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 418 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 419 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 420 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 421 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 422 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 423 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer\[i\].key |
| 424 | src/ui/menu_view.cpp:13 | drawFooter | drawText | navigation::footer\[i\].label |
| 425 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 426 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 427 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 428 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 429 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 430 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 431 | src/ui/renderer.cpp:403 | drawIcon | drawText | "?" |
| 432 | src/ui/renderer.cpp:470 | drawKeyHint | drawText | key |
| 433 | src/ui/renderer.cpp:471 | drawKeyHint | drawText | label |
| 434 | src/ui/renderer.cpp:547 | drawWrapped | drawText | lines\[i\] |
| 435 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 436 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 437 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 438 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 439 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
