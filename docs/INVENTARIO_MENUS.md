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
| 20 | src/app/main.cpp:874 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:886 | message | modal | title |
| 22 | src/app/main.cpp:912 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1090 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1111 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1157 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1176 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1181 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1250 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1271 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1275 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1283 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1306 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1311 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1316 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1318 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1347 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1348 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1350 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1352 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1355 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1356 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1359 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1363 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1368 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1379 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1383 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1389 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1418 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1422 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1425 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1426 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1428 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1430 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1434 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1436 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1447 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1449 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1461 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1500 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1634 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1637 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1644 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1660 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1671 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1673 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1679 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1698 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 68 | src/app/main.cpp:1703 | showZipInfo | message | "ZIP" |
| 69 | src/app/main.cpp:1704 | showZipInfo | message | baseName(zipPath) |
| 70 | src/app/main.cpp:1746 | openLocalRar | message | "RAR" |
| 71 | src/app/main.cpp:1759 | openLocalRar | modal | "Arquivo RAR" |
| 72 | src/app/main.cpp:1766 | openLocalRar | message | "RAR" |
| 73 | src/app/main.cpp:1788 | openLocalRar | drawProgressOverlay |  |
| 74 | src/app/main.cpp:1799 | openLocalRar | message | "Extração concluída" |
| 75 | src/app/main.cpp:1801 | openLocalRar | message | "Cancelado" |
| 76 | src/app/main.cpp:1803 | openLocalRar | message | "Senha não aceita" |
| 77 | src/app/main.cpp:1805 | openLocalRar | message | "RAR não compatível" |
| 78 | src/app/main.cpp:1807 | openLocalRar | message | "Falta uma parte" |
| 79 | src/app/main.cpp:1809 | openLocalRar | message | "Destino já existe" |
| 80 | src/app/main.cpp:1811 | openLocalRar | message | "Erro ao gravar" |
| 81 | src/app/main.cpp:1813 | openLocalRar | message | "Erro ao extrair" |
| 82 | src/app/main.cpp:1883 | doProperties | message | title |
| 83 | src/app/main.cpp:1885 | doProperties | message | title |
| 84 | src/app/main.cpp:1897 | doProperties | message | "Cálculo não concluído" |
| 85 | src/app/main.cpp:1901 | doProperties | message | title |
| 86 | src/app/main.cpp:1906 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 87 | src/app/main.cpp:1913 | doSpaceAnalyzer | message | "Índice não concluído" |
| 88 | src/app/main.cpp:1919 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1923 | doSpaceAnalyzer | message | "Análise não concluída" |
| 90 | src/app/main.cpp:1927 | doSpaceAnalyzer | message | "Erro" |
| 91 | src/app/main.cpp:1930 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 92 | src/app/main.cpp:1938 | std::sort | modal | "Maiores itens" |
| 93 | src/app/main.cpp:1955 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1959 | doCopyMove | message | "Movimentação protegida" |
| 95 | src/app/main.cpp:1963 | doCopyMove | message | "Aviso" |
| 96 | src/app/main.cpp:1980 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 97 | src/app/main.cpp:1987 | doCopyMove | message | "Google Drive" |
| 98 | src/app/main.cpp:2002 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:2067 | doCopyMove | message | "Cancelado" |
| 100 | src/app/main.cpp:2071 | doCopyMove | message | "Atenção" |
| 101 | src/app/main.cpp:2073 | doCopyMove | message | "Concluído" |
| 102 | src/app/main.cpp:2098 | doDelete | modal | "Apagar" |
| 103 | src/app/main.cpp:2099 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 104 | src/app/main.cpp:2104 | doDelete | message | "Atenção" |
| 105 | src/app/main.cpp:2107 | doDelete | modal | "Apagar" |
| 106 | src/app/main.cpp:2110 | doDelete | modal | "Pasta importante" |
| 107 | src/app/main.cpp:2121 | doDelete | message | "Exclusão incompleta" |
| 108 | src/app/main.cpp:2134 | doRename | message | "Nome inválido" |
| 109 | src/app/main.cpp:2137 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 110 | src/app/main.cpp:2138 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:2140 | doRename | message | "Já existe" |
| 112 | src/app/main.cpp:2142 | doRename | message | "Erro" |
| 113 | src/app/main.cpp:2156 | doMkdir | message | "Nome inválido" |
| 114 | src/app/main.cpp:2158 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 115 | src/app/main.cpp:2160 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2162 | doMkdir | message | "Erro" |
| 117 | src/app/main.cpp:2176 | launchNro | message | "Não disponível" |
| 118 | src/app/main.cpp:2184 | launchNro | message | "Não foi possível abrir" |
| 119 | src/app/main.cpp:2198 | installNroFromSd | message | "Nome inválido" |
| 120 | src/app/main.cpp:2202 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 121 | src/app/main.cpp:2228 | installNroFromSd | drawProgressOverlay |  |
| 122 | src/app/main.cpp:2238 | installNroFromSd | message | "Homebrew instalado" |
| 123 | src/app/main.cpp:2243 | installNroFromSd | message | "Instalação cancelada" |
| 124 | src/app/main.cpp:2245 | installNroFromSd | message | "Nome em uso" |
| 125 | src/app/main.cpp:2247 | installNroFromSd | message | "NRO inválido" |
| 126 | src/app/main.cpp:2250 | installNroFromSd | message | "Falha de leitura" |
| 127 | src/app/main.cpp:2252 | installNroFromSd | message | "Não foi possível instalar" |
| 128 | src/app/main.cpp:2263 | openCur | message | "Limite da navegação" |
| 129 | src/app/main.cpp:2279 | openCur | modal | "Arquivo ZIP" |
| 130 | src/app/main.cpp:2283 | openCur | message | "ZIP" |
| 131 | src/app/main.cpp:2294 | openCur | modal | "Homebrew (.nro)" |
| 132 | src/app/main.cpp:2302 | openCur | message | e.name |
| 133 | src/app/main.cpp:2304 | openCur | message | e.name |
| 134 | src/app/main.cpp:2350 | openFreshDrivePanel | message | "Google Drive" |
| 135 | src/app/main.cpp:2363 | logoutAll | message | "Google Drive" |
| 136 | src/app/main.cpp:2373 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 137 | src/app/main.cpp:2389 | removePickedFlow | message | "Tirar do aplicativo" |
| 138 | src/app/main.cpp:2394 | removePickedFlow | modal | "Tirar do aplicativo" |
| 139 | src/app/main.cpp:2398 | removePickedFlow | message | "Google Drive" |
| 140 | src/app/main.cpp:2447 | cloudMenu | modal | "Google Drive e conta" |
| 141 | src/app/main.cpp:2454 | cloudMenu | message | "Conta preservada" |
| 142 | src/app/main.cpp:2461 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 143 | src/app/main.cpp:2463 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2468 | cloudMenu | modal | "Conectar" |
| 145 | src/app/main.cpp:2490 | cloudMenu | message | "Google Drive" |
| 146 | src/app/main.cpp:2493 | cloudMenu | modal | "Desconectar conta" |
| 147 | src/app/main.cpp:2496 | cloudMenu | modal | "Trocar de conta" |
| 148 | src/app/main.cpp:2501 | cloudMenu | modal | "Esquecer esta conta" |
| 149 | src/app/main.cpp:2503 | cloudMenu | message | "Google Drive" |
| 150 | src/app/main.cpp:2512 | goToPath | message | "Pasta não encontrada" |
| 151 | src/app/main.cpp:2527 | clearFavorites | modal | "Limpar favoritos" |
| 152 | src/app/main.cpp:2532 | clearFavorites | message | "Favoritos preservados" |
| 153 | src/app/main.cpp:2538 | clearFavorites | message | "Favoritos preservados" |
| 154 | src/app/main.cpp:2544 | clearFavorites | message | "Favoritos" |
| 155 | src/app/main.cpp:2550 | favoritesList | message | "Favoritos" |
| 156 | src/app/main.cpp:2554 | favoritesList | modal | "Favoritos" |
| 157 | src/app/main.cpp:2558 | favoritesList | modal | baseName(g_favs\[r\]) |
| 158 | src/app/main.cpp:2571 | historyList | message | "Pastas recentes" |
| 159 | src/app/main.cpp:2576 | historyList | modal | "Pastas recentes" |
| 160 | src/app/main.cpp:2583 | historyList | modal | "Limpar o histórico" |
| 161 | src/app/main.cpp:2602 | favMenu | modal | "Favoritos e histórico" |
| 162 | src/app/main.cpp:2609 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2613 | favMenu | message | "Favoritos" |
| 164 | src/app/main.cpp:2618 | favMenu | message | "Favoritos" |
| 165 | src/app/main.cpp:2636 | sortMenu | modal | "Ordenar e buscar" |
| 166 | src/app/main.cpp:2662 | sortMenu | message | "Diagnóstico de tamanhos" |
| 167 | src/app/main.cpp:2684 | selectionMenu | modal | "Opções de seleção" |
| 168 | src/app/main.cpp:2727 | enqueueTransfer | message | "Fila local" |
| 169 | src/app/main.cpp:2731 | enqueueTransfer | message | "Fila" |
| 170 | src/app/main.cpp:2733 | enqueueTransfer | message | "Fila" |
| 171 | src/app/main.cpp:2736 | enqueueTransfer | message | "Fila cheia" |
| 172 | src/app/main.cpp:2744 | enqueueTransfer | message | "Adicionado à fila" |
| 173 | src/app/main.cpp:2748 | runTransferQueue | message | "Fila vazia" |
| 174 | src/app/main.cpp:2777 | runTransferQueue | message | "Fila interrompida" |
| 175 | src/app/main.cpp:2779 | runTransferQueue | message | "Fila concluída" |
| 176 | src/app/main.cpp:2789 | transferQueueMenu | modal | "Fila de transferências" |
| 177 | src/app/main.cpp:2803 | transferQueueMenu | message | "Fila vazia" |
| 178 | src/app/main.cpp:2812 | transferQueueMenu | modal | "Tarefas pendentes" |
| 179 | src/app/main.cpp:2815 | transferQueueMenu | modal | "Limpar fila" |
| 180 | src/app/main.cpp:2818 | transferQueueMenu | message | "Fila limpa" |
| 181 | src/app/main.cpp:2825 | networkDiagnostic | message | "Diagnóstico de rede" |
| 182 | src/app/main.cpp:2827 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 183 | src/app/main.cpp:2838 | wifiMenu | modal | "Servidor FTP" |
| 184 | src/app/main.cpp:2849 | wifiMenu | modal | "Autorizar FTP" |
| 185 | src/app/main.cpp:2856 | wifiMenu | message | "FTP indisponível" |
| 186 | src/app/main.cpp:2861 | wifiMenu | modal | "Servidor FTP ativo" |
| 187 | src/app/main.cpp:2867 | wifiMenu | modal | "Parar servidor FTP" |
| 188 | src/app/main.cpp:2887 | downloadsMenu | message | "Downloads do Drive" |
| 189 | src/app/main.cpp:2895 | downloadsMenu | message | "Downloads do Drive" |
| 190 | src/app/main.cpp:2904 | downloadsMenu | modal | "Downloads do Drive" |
| 191 | src/app/main.cpp:2913 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 192 | src/app/main.cpp:2918 | downloadsMenu | modal | "Download do Google Drive" |
| 193 | src/app/main.cpp:2943 | downloadsMenu | message | "Downloads do Drive" |
| 194 | src/app/main.cpp:2947 | downloadsMenu | message | "Downloads do Drive" |
| 195 | src/app/main.cpp:3000 | logsMenu | modal | "Migração e logs" |
| 196 | src/app/main.cpp:3006 | logsMenu | message | "Detalhes técnicos" |
| 197 | src/app/main.cpp:3012 | logsMenu | message | "Verificação adiada" |
| 198 | src/app/main.cpp:3036 | logsMenu | message | "Verificação da migração" |
| 199 | src/app/main.cpp:3040 | executablePath | message | "Caminho do NRO em execução" |
| 200 | src/app/main.cpp:3044 | buildMenu | modal | "Versão e diagnósticos" |
| 201 | src/app/main.cpp:3054 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 202 | src/app/main.cpp:3060 | buildMenu | message | "Cópias do aplicativo" |
| 203 | src/app/main.cpp:3072 | buildMenu | modal | "Cópias do aplicativo" |
| 204 | src/app/main.cpp:3084 | buildMenu | message | "Metadados da cópia" |
| 205 | src/app/main.cpp:3130 | performUpdateAction | message | "Consulta não executada" |
| 206 | src/app/main.cpp:3136 | performUpdateAction | modal | "Verificar atualizações" |
| 207 | src/app/main.cpp:3146 | performUpdateAction | message | "Notas da versão" |
| 208 | src/app/main.cpp:3148 | performUpdateAction | modal | "Baixar atualização" |
| 209 | src/app/main.cpp:3152 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3159 | performUpdateAction | message | "Instalação bloqueada" |
| 211 | src/app/main.cpp:3162 | performUpdateAction | message | "Atualizações" |
| 212 | src/app/main.cpp:3164 | performUpdateAction | message | "Canal diferente" |
| 213 | src/app/main.cpp:3165 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 214 | src/app/main.cpp:3172 | performUpdateAction | message | "Auxiliar inválido" |
| 215 | src/app/main.cpp:3186 | performUpdateAction | message | "Rollback" |
| 216 | src/app/main.cpp:3195 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3197 | performUpdateAction | modal | "Canal de atualização" |
| 218 | src/app/main.cpp:3203 | performUpdateAction | message | "Atualizações" |
| 219 | src/app/main.cpp:3213 | updatesMenu | modal | "Atualizações" |
| 220 | src/app/main.cpp:3231 | updatesMenu | message | "Informações técnicas" |
| 221 | src/app/main.cpp:3235 | updatesMenu | modal | "Download e instalação" |
| 222 | src/app/main.cpp:3309 | installJobs | modal | "Instalar jogo" |
| 223 | src/app/main.cpp:3359 | installJobs | modal | "Assinatura não confere" |
| 224 | src/app/main.cpp:3424 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 225 | src/app/main.cpp:3460 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 226 | src/app/main.cpp:3463 | downloadLinkToCard | message | "Link não aceito" |
| 227 | src/app/main.cpp:3472 | downloadLinkToCard | message | "Arquivo já existe" |
| 228 | src/app/main.cpp:3482 | downloadLinkToCard | message | "Download diferente" |
| 229 | src/app/main.cpp:3486 | downloadLinkToCard | modal | "Continuar download" |
| 230 | src/app/main.cpp:3494 | downloadLinkToCard | message | "Espaço insuficiente" |
| 231 | src/app/main.cpp:3498 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3505 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3507 | downloadLinkToCard | message | "Erro" |
| 234 | src/app/main.cpp:3559 | downloadLinkToCard | message | "Erro" |
| 235 | src/app/main.cpp:3565 | downloadLinkToCard | message | "Download concluído" |
| 236 | src/app/main.cpp:3573 | downloadLinkToCard | message | "Download pausado" |
| 237 | src/app/main.cpp:3574 | downloadLinkToCard | message | "Download interrompido" |
| 238 | src/app/main.cpp:3583 | installFromLink | message | "Link inválido" |
| 239 | src/app/main.cpp:3587 | installFromLink | modal | "Instalar jogo por link" |
| 240 | src/app/main.cpp:3593 | installFromLink | message | "Só baixar" |
| 241 | src/app/main.cpp:3612 | installWait | showBusy | {title, status, ""} |
| 242 | src/app/main.cpp:3620 | pickGames | modal | title |
| 243 | src/app/main.cpp:3628 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 244 | src/app/main.cpp:3641 | installFromLocalNetwork | message | "Rede local" |
| 245 | src/app/main.cpp:3646 | installFromLocalNetwork | message | "Endereço inválido" |
| 246 | src/app/main.cpp:3647 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 247 | src/app/main.cpp:3648 | installFromLocalNetwork | message | "Rede local" |
| 248 | src/app/main.cpp:3673 | installFromUsbCable | message | "Cabo USB" |
| 249 | src/app/main.cpp:3718 | queueJobs | message | "Fila de instalação" |
| 250 | src/app/main.cpp:3749 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 251 | src/app/main.cpp:3758 | installOrQueue | modal | "Instalar jogo" |
| 252 | src/app/main.cpp:3801 | installQueueMenu | modal | "Fila de instalação" |
| 253 | src/app/main.cpp:3805 | installQueueMenu | modal | "Esvaziar a fila" |
| 254 | src/app/main.cpp:3819 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 255 | src/app/main.cpp:3833 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 256 | src/app/main.cpp:3836 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 257 | src/app/main.cpp:3837 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 258 | src/app/main.cpp:3889 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 259 | src/app/main.cpp:3892 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 260 | src/app/main.cpp:3910 | installFromUsbDrive | message | "HD ou pendrive" |
| 261 | src/app/main.cpp:3915 | installFromUsbDrive | modal | "HD ou pendrive" |
| 262 | src/app/main.cpp:3941 | installFromUsbDrive | modal | drives\[which\].label |
| 263 | src/app/main.cpp:3986 | installFromPhoneBrowser | message | "Navegador do celular" |
| 264 | src/app/main.cpp:3989 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 265 | src/app/main.cpp:4017 | moveInstalledGame | message | "Mover jogo" |
| 266 | src/app/main.cpp:4020 | moveInstalledGame | modal | "Mover jogo" |
| 267 | src/app/main.cpp:4045 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 268 | src/app/main.cpp:4051 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 269 | src/app/main.cpp:4054 | installedGamesMenu | message | "Jogos instalados" |
| 270 | src/app/main.cpp:4067 | std::sort | message | "Jogos instalados" |
| 271 | src/app/main.cpp:4068 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 272 | src/app/main.cpp:4075 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 273 | src/app/main.cpp:4091 | std::sort | modal | "Jogo instalado" |
| 274 | src/app/main.cpp:4094 | std::sort | modal | "Desinstalar jogo" |
| 275 | src/app/main.cpp:4097 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 276 | src/app/main.cpp:4101 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 277 | src/app/main.cpp:4143 | backupSaveToCard | message | "Backup do save" |
| 278 | src/app/main.cpp:4151 | backupSaveToCard | message | "Backup do save" |
| 279 | src/app/main.cpp:4152 | backupSaveToCard | message | "Backup do save" |
| 280 | src/app/main.cpp:4158 | restoreSaveFrom | modal | "Restaurar save" |
| 281 | src/app/main.cpp:4164 | restoreSaveFrom | message | "Restaurar save" |
| 282 | src/app/main.cpp:4173 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 283 | src/app/main.cpp:4182 | driveSavesFolder | message | "Google Drive" |
| 284 | src/app/main.cpp:4187 | driveSavesFolder | message | "Google Drive" |
| 285 | src/app/main.cpp:4218 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 286 | src/app/main.cpp:4225 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 287 | src/app/main.cpp:4227 | restoreFromDrive | message | "Google Drive" |
| 288 | src/app/main.cpp:4233 | std::sort | message | "Saves no Google Drive" |
| 289 | src/app/main.cpp:4236 | std::sort | modal | "Restaurar do Google Drive" |
| 290 | src/app/main.cpp:4255 | std::sort | message | "Google Drive" |
| 291 | src/app/main.cpp:4263 | saveActions | modal | "Save: " + gameName |
| 292 | src/app/main.cpp:4273 | saveActions | message | "Restaurar save" |
| 293 | src/app/main.cpp:4276 | saveActions | modal | "Restaurar do cartão" |
| 294 | src/app/main.cpp:4283 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 295 | src/app/main.cpp:4286 | savesMenuFiltered | message | "Saves" |
| 296 | src/app/main.cpp:4299 | std::sort | message | "Saves" |
| 297 | src/app/main.cpp:4305 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 298 | src/app/main.cpp:4318 | installMenu | modal | "Instalar jogos" |
| 299 | src/app/main.cpp:4333 | installMenu | message | "Atualizações e DLCs" |
| 300 | src/app/main.cpp:4360 | queueSelectedGames | message | "Fila de instalação" |
| 301 | src/app/main.cpp:4369 | installSelectedGames | message | "Instalar jogo" |
| 302 | src/app/main.cpp:4386 | extractSelectedZips | message | "ZIP" |
| 303 | src/app/main.cpp:4392 | extractSelectedZips | message | "ZIP" |
| 304 | src/app/main.cpp:4397 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 305 | src/app/main.cpp:4402 | extractSelectedZips | message | "ZIP" |
| 306 | src/app/main.cpp:4428 | filesAndFoldersMenu | modal | "Painel atual" |
| 307 | src/app/main.cpp:4439 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 308 | src/app/main.cpp:4443 | filesAndFoldersMenu | message | "Pasta atual" |
| 309 | src/app/main.cpp:4458 | transfersMenu | modal | "Transferências" |
| 310 | src/app/main.cpp:4512 | ~Reset | modal | "Conexões" |
| 311 | src/app/main.cpp:4524 | ~Reset | message | "Operação em andamento" |
| 312 | src/app/main.cpp:4533 | ~Reset | message | "Operação em andamento" |
| 313 | src/app/main.cpp:4566 | freeSpaceMenu | modal | "Liberar espaço" |
| 314 | src/app/main.cpp:4572 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 315 | src/app/main.cpp:4579 | freeSpaceMenu | message | "Liberar espaço" |
| 316 | src/app/main.cpp:4589 | freeSpaceMenu | message | "Restos" |
| 317 | src/app/main.cpp:4598 | freeSpaceMenu | modal | "Apagar os restos?" |
| 318 | src/app/main.cpp:4605 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 319 | src/app/main.cpp:4616 | freeSpaceMenu | message | "Liberar espaço" |
| 320 | src/app/main.cpp:4625 | organizationMenu | modal | "Organização" |
| 321 | src/app/main.cpp:4661 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 322 | src/app/main.cpp:4677 | systemMenu | modal | "Sistema" |
| 323 | src/app/main.cpp:4704 | systemMenu | message | "Conferir jogos" |
| 324 | src/app/main.cpp:4755 | drawTiles | drawText | tiles\[i\].title |
| 325 | src/app/main.cpp:4761 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 326 | src/app/main.cpp:4776 | drawScreenHeader | drawText | title |
| 327 | src/app/main.cpp:4777 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 328 | src/app/main.cpp:4780 | drawScreenHeader | drawText | "microSD" |
| 329 | src/app/main.cpp:4781 | drawScreenHeader | drawText | fmtSize(g_free) + " livres" |
| 330 | src/app/main.cpp:4855 | tileScreen | drawText | g_hint |
| 331 | src/app/main.cpp:4899 | phoneWait | modal | "Parar o envio?" |
| 332 | src/app/main.cpp:4918 | phoneWait | drawWrapped | fXS |
| 333 | src/app/main.cpp:4920 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 334 | src/app/main.cpp:4921 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 335 | src/app/main.cpp:4922 | phoneWait | drawText | "ou digite no navegador:" |
| 336 | src/app/main.cpp:4924 | phoneWait | drawText | status.address |
| 337 | src/app/main.cpp:4925 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 338 | src/app/main.cpp:4926 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 339 | src/app/main.cpp:4928 | phoneWait | drawText | "Recebendo " + status.current |
| 340 | src/app/main.cpp:4932 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 341 | src/app/main.cpp:4940 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 342 | src/app/main.cpp:4941 | phoneWait | drawText | "Último: " + status.received.back() |
| 343 | src/app/main.cpp:4943 | phoneWait | drawText | "Esperando o celular..." |
| 344 | src/app/main.cpp:4946 | phoneWait | drawText | "B  Concluir" |
| 345 | src/app/main.cpp:4969 | addFromPhone | message | "Adicionar do celular" |
| 346 | src/app/main.cpp:4982 | addFromPhone | message | "Arquivos recebidos" |
| 347 | src/app/main.cpp:4986 | addFromPhone | modal | "Arquivos recebidos" |
| 348 | src/app/main.cpp:4995 | addLinkUrl | message | "Link inválido" |
| 349 | src/app/main.cpp:4999 | addLinkUrl | modal | "Esse link é de um jogo" |
| 350 | src/app/main.cpp:5020 | addFromLink | modal | "Por link da internet" |
| 351 | src/app/main.cpp:5060 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 352 | src/app/main.cpp:5063 | addFilesWizard | message | "Apagar do cartão" |
| 353 | src/app/main.cpp:5117 | themePicker | drawText | "Tema" |
| 354 | src/app/main.cpp:5118 | themePicker | drawText | "As cores mudam na hora. A guarda, B desfaz." |
| 355 | src/app/main.cpp:5128 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 356 | src/app/main.cpp:5129 | themePicker | drawText | "atual" |
| 357 | src/app/main.cpp:5147 | languagePicker | modal | "Idioma" |
| 358 | src/app/main.cpp:5220 | welcomeTour | drawText | pages\[page\].title |
| 359 | src/app/main.cpp:5221 | welcomeTour | drawWrapped | fM |
| 360 | src/app/main.cpp:5225 | welcomeTour | drawText | "Pular" |
| 361 | src/app/main.cpp:5227 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 362 | src/app/main.cpp:5239 | settingsMenu | modal | "Configurações" |
| 363 | src/app/main.cpp:5276 | homeScreen | message | "Operação em andamento" |
| 364 | src/app/main.cpp:5280 | homeScreen | message | "Operação em andamento" |
| 365 | src/app/main.cpp:5297 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 366 | src/app/main.cpp:5379 | actionsMenu | modal | "Ações" |
| 367 | src/app/main.cpp:5382 | actionsMenu | modal | "Índice do microSD" |
| 368 | src/app/main.cpp:5398 | actionsMenu | message | "Seleção alterada" |
| 369 | src/app/main.cpp:5414 | actionsMenu | modal | "Compactar em ZIP" |
| 370 | src/app/main.cpp:5536 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 371 | src/app/main.cpp:5538 | initializeLocalUi | message | "Detalhes técnicos" |
| 372 | src/app/main.cpp:5640 | main | message | "Auxiliar nao iniciado" |
| 373 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 374 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 375 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 376 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 377 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 378 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 379 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 380 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 381 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 382 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 383 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 384 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 385 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 386 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 387 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 388 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 389 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 390 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? "Detalhes" : title_ |
| 391 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 392 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 393 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 394 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 395 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 396 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 397 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 398 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 399 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 400 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 401 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 402 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 403 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 404 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 405 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 406 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 407 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 408 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 409 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 410 | src/ui/menu_view.cpp:12 | drawFooter | drawText | navigation::footer\[i\].key |
| 411 | src/ui/menu_view.cpp:13 | drawFooter | drawText | navigation::footer\[i\].label |
| 412 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 413 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 414 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 415 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 416 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 417 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 418 | src/ui/renderer.cpp:350 | drawIcon | drawText | "?" |
| 419 | src/ui/renderer.cpp:417 | drawKeyHint | drawText | key |
| 420 | src/ui/renderer.cpp:418 | drawKeyHint | drawText | label |
| 421 | src/ui/renderer.cpp:494 | drawWrapped | drawText | lines\[i\] |
| 422 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 423 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 424 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 425 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 426 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
