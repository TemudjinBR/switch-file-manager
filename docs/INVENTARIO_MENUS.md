# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:586 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:590 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:596 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:598 | drawPane | drawText | friendlyPath(p, w - 100 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:606 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:607 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:616 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:617 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:643 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:650 | drawPane | drawText | db |
| 11 | src/app/main.cpp:653 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:655 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:678 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:685 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:690 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:695 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:696 | drawMain | drawText | t |
| 18 | src/app/main.cpp:712 | drawMain | drawText | text |
| 19 | src/app/main.cpp:734 | drawMain | drawText | line |
| 20 | src/app/main.cpp:928 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:940 | message | modal | title |
| 22 | src/app/main.cpp:966 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1144 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1165 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1211 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1230 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1235 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1305 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1326 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1330 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1338 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1361 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1366 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1371 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1373 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1402 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1403 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1405 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1407 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1410 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1411 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1414 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1418 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1423 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1434 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1438 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1444 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1473 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1477 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1480 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1481 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1483 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1485 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1489 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1491 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1502 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1504 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1516 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1555 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1689 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1692 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1699 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1715 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1726 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1728 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1734 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1754 | doCompressZip | message | "Cancelado" |
| 68 | src/app/main.cpp:1757 | doCompressZip | message | "Erro ao compactar" |
| 69 | src/app/main.cpp:1762 | showZipInfo | message | "ZIP" |
| 70 | src/app/main.cpp:1763 | showZipInfo | message | baseName(zipPath) |
| 71 | src/app/main.cpp:1805 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1818 | openLocalRar | modal | "Arquivo RAR" |
| 73 | src/app/main.cpp:1825 | openLocalRar | message | "RAR" |
| 74 | src/app/main.cpp:1847 | openLocalRar | drawProgressOverlay |  |
| 75 | src/app/main.cpp:1858 | openLocalRar | message | "Extração concluída" |
| 76 | src/app/main.cpp:1860 | openLocalRar | message | "Cancelado" |
| 77 | src/app/main.cpp:1862 | openLocalRar | message | "Senha não aceita" |
| 78 | src/app/main.cpp:1864 | openLocalRar | message | "RAR não compatível" |
| 79 | src/app/main.cpp:1866 | openLocalRar | message | "Falta uma parte" |
| 80 | src/app/main.cpp:1868 | openLocalRar | message | "Destino já existe" |
| 81 | src/app/main.cpp:1870 | openLocalRar | message | "Erro ao gravar" |
| 82 | src/app/main.cpp:1872 | openLocalRar | message | "Erro ao extrair" |
| 83 | src/app/main.cpp:1942 | doProperties | message | title |
| 84 | src/app/main.cpp:1944 | doProperties | message | title |
| 85 | src/app/main.cpp:1956 | doProperties | message | "Cálculo não concluído" |
| 86 | src/app/main.cpp:1960 | doProperties | message | title |
| 87 | src/app/main.cpp:1965 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 88 | src/app/main.cpp:1972 | doSpaceAnalyzer | message | "Índice não concluído" |
| 89 | src/app/main.cpp:1978 | doSpaceAnalyzer | message | "Análise não concluída" |
| 90 | src/app/main.cpp:1982 | doSpaceAnalyzer | message | "Análise não concluída" |
| 91 | src/app/main.cpp:1986 | doSpaceAnalyzer | message | "Erro" |
| 92 | src/app/main.cpp:1989 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 93 | src/app/main.cpp:1997 | std::sort | modal | "Maiores itens" |
| 94 | src/app/main.cpp:2014 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:2018 | doCopyMove | message | "Movimentação protegida" |
| 96 | src/app/main.cpp:2022 | doCopyMove | message | "Aviso" |
| 97 | src/app/main.cpp:2039 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 98 | src/app/main.cpp:2046 | doCopyMove | message | "Google Drive" |
| 99 | src/app/main.cpp:2061 | doCopyMove | message | "Cancelado" |
| 100 | src/app/main.cpp:2126 | doCopyMove | message | "Cancelado" |
| 101 | src/app/main.cpp:2130 | doCopyMove | message | "Atenção" |
| 102 | src/app/main.cpp:2132 | doCopyMove | message | "Concluído" |
| 103 | src/app/main.cpp:2157 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:2158 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 105 | src/app/main.cpp:2163 | doDelete | message | "Atenção" |
| 106 | src/app/main.cpp:2166 | doDelete | modal | "Apagar" |
| 107 | src/app/main.cpp:2169 | doDelete | modal | "Pasta importante" |
| 108 | src/app/main.cpp:2180 | doDelete | message | "Exclusão incompleta" |
| 109 | src/app/main.cpp:2193 | doRename | message | "Nome inválido" |
| 110 | src/app/main.cpp:2196 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 111 | src/app/main.cpp:2197 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2199 | doRename | message | "Já existe" |
| 113 | src/app/main.cpp:2201 | doRename | message | "Erro" |
| 114 | src/app/main.cpp:2215 | doMkdir | message | "Nome inválido" |
| 115 | src/app/main.cpp:2217 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 116 | src/app/main.cpp:2219 | doMkdir | message | "Erro" |
| 117 | src/app/main.cpp:2221 | doMkdir | message | "Erro" |
| 118 | src/app/main.cpp:2235 | launchNro | message | "Não disponível" |
| 119 | src/app/main.cpp:2243 | launchNro | message | "Não foi possível abrir" |
| 120 | src/app/main.cpp:2257 | installNroFromSd | message | "Nome inválido" |
| 121 | src/app/main.cpp:2261 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 122 | src/app/main.cpp:2287 | installNroFromSd | drawProgressOverlay |  |
| 123 | src/app/main.cpp:2297 | installNroFromSd | message | "Homebrew instalado" |
| 124 | src/app/main.cpp:2302 | installNroFromSd | message | "Instalação cancelada" |
| 125 | src/app/main.cpp:2304 | installNroFromSd | message | "Nome em uso" |
| 126 | src/app/main.cpp:2306 | installNroFromSd | message | "NRO inválido" |
| 127 | src/app/main.cpp:2309 | installNroFromSd | message | "Falha de leitura" |
| 128 | src/app/main.cpp:2311 | installNroFromSd | message | "Não foi possível instalar" |
| 129 | src/app/main.cpp:2322 | openCur | message | "Limite da navegação" |
| 130 | src/app/main.cpp:2338 | openCur | modal | "Arquivo ZIP" |
| 131 | src/app/main.cpp:2342 | openCur | message | "ZIP" |
| 132 | src/app/main.cpp:2353 | openCur | modal | "Homebrew (.nro)" |
| 133 | src/app/main.cpp:2361 | openCur | message | e.name |
| 134 | src/app/main.cpp:2363 | openCur | message | e.name |
| 135 | src/app/main.cpp:2409 | openFreshDrivePanel | message | "Google Drive" |
| 136 | src/app/main.cpp:2422 | logoutAll | message | "Google Drive" |
| 137 | src/app/main.cpp:2432 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 138 | src/app/main.cpp:2448 | removePickedFlow | message | "Tirar do aplicativo" |
| 139 | src/app/main.cpp:2453 | removePickedFlow | modal | "Tirar do aplicativo" |
| 140 | src/app/main.cpp:2457 | removePickedFlow | message | "Google Drive" |
| 141 | src/app/main.cpp:2506 | cloudMenu | modal | "Google Drive e conta" |
| 142 | src/app/main.cpp:2513 | cloudMenu | message | "Conta preservada" |
| 143 | src/app/main.cpp:2520 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 144 | src/app/main.cpp:2522 | cloudMenu | message | "Google Drive" |
| 145 | src/app/main.cpp:2527 | cloudMenu | modal | "Conectar" |
| 146 | src/app/main.cpp:2549 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2552 | cloudMenu | modal | "Desconectar conta" |
| 148 | src/app/main.cpp:2555 | cloudMenu | modal | "Trocar de conta" |
| 149 | src/app/main.cpp:2560 | cloudMenu | modal | "Esquecer esta conta" |
| 150 | src/app/main.cpp:2562 | cloudMenu | message | "Google Drive" |
| 151 | src/app/main.cpp:2571 | goToPath | message | "Pasta não encontrada" |
| 152 | src/app/main.cpp:2586 | clearFavorites | modal | "Limpar favoritos" |
| 153 | src/app/main.cpp:2591 | clearFavorites | message | "Favoritos preservados" |
| 154 | src/app/main.cpp:2597 | clearFavorites | message | "Favoritos preservados" |
| 155 | src/app/main.cpp:2603 | clearFavorites | message | "Favoritos" |
| 156 | src/app/main.cpp:2609 | favoritesList | message | "Favoritos" |
| 157 | src/app/main.cpp:2613 | favoritesList | modal | "Favoritos" |
| 158 | src/app/main.cpp:2621 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 159 | src/app/main.cpp:2634 | historyList | message | "Pastas recentes" |
| 160 | src/app/main.cpp:2640 | historyList | modal | "Pastas recentes" |
| 161 | src/app/main.cpp:2647 | historyList | modal | "Limpar o histórico" |
| 162 | src/app/main.cpp:2666 | favMenu | modal | "Favoritos e histórico" |
| 163 | src/app/main.cpp:2673 | favMenu | message | "Favoritos" |
| 164 | src/app/main.cpp:2677 | favMenu | message | "Favoritos" |
| 165 | src/app/main.cpp:2682 | favMenu | message | "Favoritos" |
| 166 | src/app/main.cpp:2700 | sortMenu | modal | "Ordenar e buscar" |
| 167 | src/app/main.cpp:2726 | sortMenu | message | "Diagnóstico de tamanhos" |
| 168 | src/app/main.cpp:2748 | selectionMenu | modal | "Opções de seleção" |
| 169 | src/app/main.cpp:2791 | enqueueTransfer | message | "Fila local" |
| 170 | src/app/main.cpp:2795 | enqueueTransfer | message | "Fila" |
| 171 | src/app/main.cpp:2797 | enqueueTransfer | message | "Fila" |
| 172 | src/app/main.cpp:2800 | enqueueTransfer | message | "Fila cheia" |
| 173 | src/app/main.cpp:2808 | enqueueTransfer | message | "Adicionado à fila" |
| 174 | src/app/main.cpp:2812 | runTransferQueue | message | "Fila vazia" |
| 175 | src/app/main.cpp:2841 | runTransferQueue | message | "Fila interrompida" |
| 176 | src/app/main.cpp:2843 | runTransferQueue | message | "Fila concluída" |
| 177 | src/app/main.cpp:2853 | transferQueueMenu | modal | "Fila de transferências" |
| 178 | src/app/main.cpp:2867 | transferQueueMenu | message | "Fila vazia" |
| 179 | src/app/main.cpp:2876 | transferQueueMenu | modal | "Tarefas pendentes" |
| 180 | src/app/main.cpp:2879 | transferQueueMenu | modal | "Limpar fila" |
| 181 | src/app/main.cpp:2882 | transferQueueMenu | message | "Fila limpa" |
| 182 | src/app/main.cpp:2889 | networkDiagnostic | message | "Diagnóstico de rede" |
| 183 | src/app/main.cpp:2891 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 184 | src/app/main.cpp:2902 | wifiMenu | modal | "Servidor FTP" |
| 185 | src/app/main.cpp:2913 | wifiMenu | modal | "Autorizar FTP" |
| 186 | src/app/main.cpp:2920 | wifiMenu | message | "FTP indisponível" |
| 187 | src/app/main.cpp:2925 | wifiMenu | modal | "Servidor FTP ativo" |
| 188 | src/app/main.cpp:2931 | wifiMenu | modal | "Parar servidor FTP" |
| 189 | src/app/main.cpp:2951 | downloadsMenu | message | "Downloads do Drive" |
| 190 | src/app/main.cpp:2959 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2968 | downloadsMenu | modal | "Downloads do Drive" |
| 192 | src/app/main.cpp:2977 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 193 | src/app/main.cpp:2982 | downloadsMenu | modal | "Download do Google Drive" |
| 194 | src/app/main.cpp:3007 | downloadsMenu | message | "Downloads do Drive" |
| 195 | src/app/main.cpp:3011 | downloadsMenu | message | "Downloads do Drive" |
| 196 | src/app/main.cpp:3064 | logsMenu | modal | "Migração e logs" |
| 197 | src/app/main.cpp:3070 | logsMenu | message | "Detalhes técnicos" |
| 198 | src/app/main.cpp:3076 | logsMenu | message | "Verificação adiada" |
| 199 | src/app/main.cpp:3100 | logsMenu | message | "Verificação da migração" |
| 200 | src/app/main.cpp:3104 | executablePath | message | "Caminho do NRO em execução" |
| 201 | src/app/main.cpp:3108 | buildMenu | modal | "Versão e diagnósticos" |
| 202 | src/app/main.cpp:3118 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 203 | src/app/main.cpp:3124 | buildMenu | message | "Cópias do aplicativo" |
| 204 | src/app/main.cpp:3136 | buildMenu | modal | "Cópias do aplicativo" |
| 205 | src/app/main.cpp:3148 | buildMenu | message | "Metadados da cópia" |
| 206 | src/app/main.cpp:3194 | performUpdateAction | message | "Consulta não executada" |
| 207 | src/app/main.cpp:3200 | performUpdateAction | modal | "Verificar atualizações" |
| 208 | src/app/main.cpp:3210 | performUpdateAction | message | "Notas da versão" |
| 209 | src/app/main.cpp:3212 | performUpdateAction | modal | "Baixar atualização" |
| 210 | src/app/main.cpp:3216 | performUpdateAction | message | "Atualizações" |
| 211 | src/app/main.cpp:3223 | performUpdateAction | message | "Instalação bloqueada" |
| 212 | src/app/main.cpp:3226 | performUpdateAction | message | "Atualizações" |
| 213 | src/app/main.cpp:3228 | performUpdateAction | message | "Canal diferente" |
| 214 | src/app/main.cpp:3229 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 215 | src/app/main.cpp:3236 | performUpdateAction | message | "Auxiliar inválido" |
| 216 | src/app/main.cpp:3250 | performUpdateAction | message | "Rollback" |
| 217 | src/app/main.cpp:3259 | performUpdateAction | message | "Atualizações" |
| 218 | src/app/main.cpp:3261 | performUpdateAction | modal | "Canal de atualização" |
| 219 | src/app/main.cpp:3267 | performUpdateAction | message | "Atualizações" |
| 220 | src/app/main.cpp:3277 | updatesMenu | modal | "Atualizações" |
| 221 | src/app/main.cpp:3295 | updatesMenu | message | "Informações técnicas" |
| 222 | src/app/main.cpp:3299 | updatesMenu | modal | "Download e instalação" |
| 223 | src/app/main.cpp:3373 | installJobs | modal | "Instalar jogo" |
| 224 | src/app/main.cpp:3423 | installJobs | modal | "Assinatura não confere" |
| 225 | src/app/main.cpp:3488 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 226 | src/app/main.cpp:3524 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 227 | src/app/main.cpp:3527 | downloadLinkToCard | message | "Link não aceito" |
| 228 | src/app/main.cpp:3536 | downloadLinkToCard | message | "Arquivo já existe" |
| 229 | src/app/main.cpp:3546 | downloadLinkToCard | message | "Download diferente" |
| 230 | src/app/main.cpp:3550 | downloadLinkToCard | modal | "Continuar download" |
| 231 | src/app/main.cpp:3558 | downloadLinkToCard | message | "Espaço insuficiente" |
| 232 | src/app/main.cpp:3564 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3574 | downloadLinkToCard | message | "Erro" |
| 234 | src/app/main.cpp:3578 | downloadLinkToCard | message | "Erro" |
| 235 | src/app/main.cpp:3630 | downloadLinkToCard | message | "Erro" |
| 236 | src/app/main.cpp:3636 | downloadLinkToCard | message | "Download concluído" |
| 237 | src/app/main.cpp:3644 | downloadLinkToCard | message | "Download pausado" |
| 238 | src/app/main.cpp:3645 | downloadLinkToCard | message | "Download interrompido" |
| 239 | src/app/main.cpp:3654 | installFromLink | message | "Link inválido" |
| 240 | src/app/main.cpp:3658 | installFromLink | modal | "Instalar jogo por link" |
| 241 | src/app/main.cpp:3664 | installFromLink | message | "Só baixar" |
| 242 | src/app/main.cpp:3683 | installWait | showBusy | {title, status, ""} |
| 243 | src/app/main.cpp:3691 | pickGames | modal | title |
| 244 | src/app/main.cpp:3699 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 245 | src/app/main.cpp:3712 | installFromLocalNetwork | message | "Rede local" |
| 246 | src/app/main.cpp:3717 | installFromLocalNetwork | message | "Endereço inválido" |
| 247 | src/app/main.cpp:3718 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 248 | src/app/main.cpp:3719 | installFromLocalNetwork | message | "Rede local" |
| 249 | src/app/main.cpp:3744 | installFromUsbCable | message | "Cabo USB" |
| 250 | src/app/main.cpp:3789 | queueJobs | message | "Fila de instalação" |
| 251 | src/app/main.cpp:3820 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 252 | src/app/main.cpp:3829 | installOrQueue | modal | "Instalar jogo" |
| 253 | src/app/main.cpp:3872 | installQueueMenu | modal | "Fila de instalação" |
| 254 | src/app/main.cpp:3876 | installQueueMenu | modal | "Esvaziar a fila" |
| 255 | src/app/main.cpp:3890 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 256 | src/app/main.cpp:3904 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 257 | src/app/main.cpp:3907 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 258 | src/app/main.cpp:3908 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 259 | src/app/main.cpp:3960 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 260 | src/app/main.cpp:3963 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 261 | src/app/main.cpp:3981 | installFromUsbDrive | message | "HD ou pendrive" |
| 262 | src/app/main.cpp:3986 | installFromUsbDrive | modal | "HD ou pendrive" |
| 263 | src/app/main.cpp:4012 | installFromUsbDrive | modal | drives\[which\].label |
| 264 | src/app/main.cpp:4057 | installFromPhoneBrowser | message | "Navegador do celular" |
| 265 | src/app/main.cpp:4060 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 266 | src/app/main.cpp:4088 | moveInstalledGame | message | "Mover jogo" |
| 267 | src/app/main.cpp:4091 | moveInstalledGame | modal | "Mover jogo" |
| 268 | src/app/main.cpp:4116 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 269 | src/app/main.cpp:4122 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 270 | src/app/main.cpp:4125 | installedGamesMenu | message | "Jogos instalados" |
| 271 | src/app/main.cpp:4138 | std::sort | message | "Jogos instalados" |
| 272 | src/app/main.cpp:4139 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 273 | src/app/main.cpp:4146 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 274 | src/app/main.cpp:4162 | std::sort | modal | "Jogo instalado" |
| 275 | src/app/main.cpp:4165 | std::sort | modal | "Desinstalar jogo" |
| 276 | src/app/main.cpp:4168 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 277 | src/app/main.cpp:4172 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 278 | src/app/main.cpp:4217 | backupSaveToCard | message | "Backup do save" |
| 279 | src/app/main.cpp:4225 | backupSaveToCard | message | "Backup do save" |
| 280 | src/app/main.cpp:4226 | backupSaveToCard | message | "Backup do save" |
| 281 | src/app/main.cpp:4232 | restoreSaveFrom | modal | "Restaurar save" |
| 282 | src/app/main.cpp:4239 | restoreSaveFrom | message | "Restaurar save" |
| 283 | src/app/main.cpp:4258 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 284 | src/app/main.cpp:4268 | driveSavesFolder | message | "Google Drive" |
| 285 | src/app/main.cpp:4273 | driveSavesFolder | message | "Google Drive" |
| 286 | src/app/main.cpp:4304 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 287 | src/app/main.cpp:4311 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 288 | src/app/main.cpp:4313 | restoreFromDrive | message | "Google Drive" |
| 289 | src/app/main.cpp:4319 | std::sort | message | "Saves no Google Drive" |
| 290 | src/app/main.cpp:4322 | std::sort | modal | "Restaurar do Google Drive" |
| 291 | src/app/main.cpp:4347 | std::sort | message | "Google Drive" |
| 292 | src/app/main.cpp:4355 | saveActions | modal | "Save: " + gameName |
| 293 | src/app/main.cpp:4365 | saveActions | message | "Restaurar save" |
| 294 | src/app/main.cpp:4368 | saveActions | modal | "Restaurar do cartão" |
| 295 | src/app/main.cpp:4375 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 296 | src/app/main.cpp:4378 | savesMenuFiltered | message | "Saves" |
| 297 | src/app/main.cpp:4391 | std::sort | message | "Saves" |
| 298 | src/app/main.cpp:4397 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 299 | src/app/main.cpp:4410 | installMenu | modal | "Instalar jogos" |
| 300 | src/app/main.cpp:4425 | installMenu | message | "Atualizações e DLCs" |
| 301 | src/app/main.cpp:4452 | queueSelectedGames | message | "Fila de instalação" |
| 302 | src/app/main.cpp:4461 | installSelectedGames | message | "Instalar jogo" |
| 303 | src/app/main.cpp:4478 | extractSelectedZips | message | "ZIP" |
| 304 | src/app/main.cpp:4484 | extractSelectedZips | message | "ZIP" |
| 305 | src/app/main.cpp:4489 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 306 | src/app/main.cpp:4494 | extractSelectedZips | message | "ZIP" |
| 307 | src/app/main.cpp:4520 | filesAndFoldersMenu | modal | "Painel atual" |
| 308 | src/app/main.cpp:4531 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 309 | src/app/main.cpp:4535 | filesAndFoldersMenu | message | "Pasta atual" |
| 310 | src/app/main.cpp:4550 | transfersMenu | modal | "Transferências" |
| 311 | src/app/main.cpp:4604 | ~Reset | modal | "Durante a operação" |
| 312 | src/app/main.cpp:4616 | ~Reset | message | "Operação em andamento" |
| 313 | src/app/main.cpp:4625 | ~Reset | message | "Operação em andamento" |
| 314 | src/app/main.cpp:4658 | freeSpaceMenu | modal | "Liberar espaço" |
| 315 | src/app/main.cpp:4664 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 316 | src/app/main.cpp:4671 | freeSpaceMenu | message | "Liberar espaço" |
| 317 | src/app/main.cpp:4681 | freeSpaceMenu | message | "Restos" |
| 318 | src/app/main.cpp:4690 | freeSpaceMenu | modal | "Apagar os restos?" |
| 319 | src/app/main.cpp:4697 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 320 | src/app/main.cpp:4708 | freeSpaceMenu | message | "Liberar espaço" |
| 321 | src/app/main.cpp:4717 | organizationMenu | modal | "Organização" |
| 322 | src/app/main.cpp:4754 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 323 | src/app/main.cpp:4793 | systemMenu | modal | "Sistema" |
| 324 | src/app/main.cpp:4820 | systemMenu | message | "Conferir jogos" |
| 325 | src/app/main.cpp:4871 | drawTiles | drawText | tiles\[i\].title |
| 326 | src/app/main.cpp:4877 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 327 | src/app/main.cpp:4892 | drawScreenHeader | drawText | title |
| 328 | src/app/main.cpp:4893 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 329 | src/app/main.cpp:4898 | drawScreenHeader | drawText | "microSD" |
| 330 | src/app/main.cpp:4899 | drawScreenHeader | drawText | t |
| 331 | src/app/main.cpp:4913 | drawCoffeeButton | drawText | kCoffee.label |
| 332 | src/app/main.cpp:4916 | drawCoffeeButton | drawText | "Y" |
| 333 | src/app/main.cpp:4994 | tileScreen | drawText | g_hint |
| 334 | src/app/main.cpp:5042 | phoneWait | modal | "Parar o envio?" |
| 335 | src/app/main.cpp:5065 | phoneWait | drawWrapped | fXS |
| 336 | src/app/main.cpp:5067 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 337 | src/app/main.cpp:5068 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 338 | src/app/main.cpp:5069 | phoneWait | drawText | "ou digite no navegador:" |
| 339 | src/app/main.cpp:5071 | phoneWait | drawText | status.address |
| 340 | src/app/main.cpp:5072 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 341 | src/app/main.cpp:5073 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 342 | src/app/main.cpp:5075 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 343 | src/app/main.cpp:5079 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 344 | src/app/main.cpp:5087 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 345 | src/app/main.cpp:5088 | phoneWait | drawText | "Último: " + status.received.back() |
| 346 | src/app/main.cpp:5090 | phoneWait | drawText | "Esperando o celular..." |
| 347 | src/app/main.cpp:5093 | phoneWait | drawText | "B  Concluir" |
| 348 | src/app/main.cpp:5116 | addFromPhone | message | "Adicionar do celular" |
| 349 | src/app/main.cpp:5129 | addFromPhone | message | "Arquivos recebidos" |
| 350 | src/app/main.cpp:5133 | addFromPhone | modal | "Arquivos recebidos" |
| 351 | src/app/main.cpp:5142 | addLinkUrl | message | "Link inválido" |
| 352 | src/app/main.cpp:5146 | addLinkUrl | modal | "Esse link é de um jogo" |
| 353 | src/app/main.cpp:5167 | addFromLink | modal | "Por link da internet" |
| 354 | src/app/main.cpp:5207 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 355 | src/app/main.cpp:5210 | addFilesWizard | message | "Apagar do cartão" |
| 356 | src/app/main.cpp:5226 | themeSaved | message | "Tema aplicado" |
| 357 | src/app/main.cpp:5228 | themeSaved | message | "Tema aplicado" |
| 358 | src/app/main.cpp:5274 | themePicker | drawText | "Tema" |
| 359 | src/app/main.cpp:5275 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 360 | src/app/main.cpp:5292 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 361 | src/app/main.cpp:5293 | themePicker | drawText | "em uso" |
| 362 | src/app/main.cpp:5311 | languagePicker | modal | "Idioma" |
| 363 | src/app/main.cpp:5388 | welcomeTour | drawText | pages\[page\].title |
| 364 | src/app/main.cpp:5389 | welcomeTour | drawWrapped | fM |
| 365 | src/app/main.cpp:5393 | welcomeTour | drawText | "Pular" |
| 366 | src/app/main.cpp:5395 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 367 | src/app/main.cpp:5407 | settingsMenu | modal | "Configurações" |
| 368 | src/app/main.cpp:5444 | homeScreen | message | "Operação em andamento" |
| 369 | src/app/main.cpp:5448 | homeScreen | message | "Operação em andamento" |
| 370 | src/app/main.cpp:5465 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 371 | src/app/main.cpp:5547 | actionsMenu | modal | "Ações" |
| 372 | src/app/main.cpp:5550 | actionsMenu | modal | "Índice do microSD" |
| 373 | src/app/main.cpp:5566 | actionsMenu | message | "Seleção alterada" |
| 374 | src/app/main.cpp:5582 | actionsMenu | modal | "Compactar em ZIP" |
| 375 | src/app/main.cpp:5704 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 376 | src/app/main.cpp:5706 | initializeLocalUi | message | "Detalhes técnicos" |
| 377 | src/app/main.cpp:5840 | main | message | "Auxiliar nao iniciado" |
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
| 423 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 424 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 425 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 426 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 427 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 428 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 429 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 430 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 431 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 432 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 433 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 434 | src/ui/renderer.cpp:562 | drawWrapped | drawText | lines\[i\] |
| 435 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 436 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 437 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 438 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 439 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
