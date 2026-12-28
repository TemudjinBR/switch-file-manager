# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:499 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:500 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:506 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:508 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:517 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:524 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:526 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:546 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:553 | drawPane | drawText | db |
| 10 | src/app/main.cpp:556 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:558 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:575 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:576 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:582 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:602 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:605 | drawMain | drawText | t |
| 17 | src/app/main.cpp:616 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:619 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:805 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:817 | message | modal | title |
| 21 | src/app/main.cpp:843 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1022 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1043 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1103 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1122 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1127 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1196 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1217 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1221 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1229 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1252 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1257 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1262 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1264 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1293 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1294 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1296 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1298 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1301 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1302 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1305 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1309 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1314 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1325 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1329 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1335 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1364 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1365 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1368 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1369 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1371 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1373 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1377 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1379 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1390 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1392 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1404 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1443 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1577 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1580 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1587 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1603 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1614 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1616 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1622 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1641 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1646 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1647 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1689 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1702 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1709 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1731 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1742 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1744 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1746 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1748 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1750 | openLocalRar | message | "Falta uma parte" |
| 78 | src/app/main.cpp:1752 | openLocalRar | message | "Destino já existe" |
| 79 | src/app/main.cpp:1754 | openLocalRar | message | "Erro ao gravar" |
| 80 | src/app/main.cpp:1756 | openLocalRar | message | "Erro ao extrair" |
| 81 | src/app/main.cpp:1826 | doProperties | message | title |
| 82 | src/app/main.cpp:1828 | doProperties | message | title |
| 83 | src/app/main.cpp:1840 | doProperties | message | "Cálculo não concluído" |
| 84 | src/app/main.cpp:1844 | doProperties | message | title |
| 85 | src/app/main.cpp:1849 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1856 | doSpaceAnalyzer | message | "Índice não concluído" |
| 87 | src/app/main.cpp:1862 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1866 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1870 | doSpaceAnalyzer | message | "Erro" |
| 90 | src/app/main.cpp:1873 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 91 | src/app/main.cpp:1881 | std::sort | modal | "Maiores itens" |
| 92 | src/app/main.cpp:1898 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1902 | doCopyMove | message | "Movimentação protegida" |
| 94 | src/app/main.cpp:1906 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:1923 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 96 | src/app/main.cpp:1930 | doCopyMove | message | "Google Drive" |
| 97 | src/app/main.cpp:1945 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:2010 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:2014 | doCopyMove | message | "Atenção" |
| 100 | src/app/main.cpp:2016 | doCopyMove | message | "Concluído" |
| 101 | src/app/main.cpp:2041 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:2042 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 103 | src/app/main.cpp:2047 | doDelete | message | "Atenção" |
| 104 | src/app/main.cpp:2050 | doDelete | modal | "Apagar" |
| 105 | src/app/main.cpp:2053 | doDelete | modal | "Pasta importante" |
| 106 | src/app/main.cpp:2064 | doDelete | message | "Exclusão incompleta" |
| 107 | src/app/main.cpp:2077 | doRename | message | "Nome inválido" |
| 108 | src/app/main.cpp:2080 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 109 | src/app/main.cpp:2081 | doRename | message | "Erro" |
| 110 | src/app/main.cpp:2083 | doRename | message | "Já existe" |
| 111 | src/app/main.cpp:2085 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2099 | doMkdir | message | "Nome inválido" |
| 113 | src/app/main.cpp:2101 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 114 | src/app/main.cpp:2103 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2105 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2119 | launchNro | message | "Não disponível" |
| 117 | src/app/main.cpp:2127 | launchNro | message | "Não foi possível abrir" |
| 118 | src/app/main.cpp:2141 | installNroFromSd | message | "Nome inválido" |
| 119 | src/app/main.cpp:2145 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 120 | src/app/main.cpp:2171 | installNroFromSd | drawProgressOverlay |  |
| 121 | src/app/main.cpp:2181 | installNroFromSd | message | "Homebrew instalado" |
| 122 | src/app/main.cpp:2186 | installNroFromSd | message | "Instalação cancelada" |
| 123 | src/app/main.cpp:2188 | installNroFromSd | message | "Nome em uso" |
| 124 | src/app/main.cpp:2190 | installNroFromSd | message | "NRO inválido" |
| 125 | src/app/main.cpp:2193 | installNroFromSd | message | "Falha de leitura" |
| 126 | src/app/main.cpp:2195 | installNroFromSd | message | "Não foi possível instalar" |
| 127 | src/app/main.cpp:2206 | openCur | message | "Limite da navegação" |
| 128 | src/app/main.cpp:2222 | openCur | modal | "Arquivo ZIP" |
| 129 | src/app/main.cpp:2226 | openCur | message | "ZIP" |
| 130 | src/app/main.cpp:2237 | openCur | modal | "Homebrew (.nro)" |
| 131 | src/app/main.cpp:2245 | openCur | message | e.name |
| 132 | src/app/main.cpp:2247 | openCur | message | e.name |
| 133 | src/app/main.cpp:2293 | openFreshDrivePanel | message | "Google Drive" |
| 134 | src/app/main.cpp:2306 | logoutAll | message | "Google Drive" |
| 135 | src/app/main.cpp:2316 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 136 | src/app/main.cpp:2368 | cloudMenu | modal | "Google Drive e conta" |
| 137 | src/app/main.cpp:2375 | cloudMenu | message | "Conta preservada" |
| 138 | src/app/main.cpp:2382 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 139 | src/app/main.cpp:2384 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2389 | cloudMenu | modal | "Conectar" |
| 141 | src/app/main.cpp:2408 | cloudMenu | modal | "Remover da lista de liberados" |
| 142 | src/app/main.cpp:2414 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2422 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2425 | cloudMenu | modal | "Desconectar conta" |
| 145 | src/app/main.cpp:2428 | cloudMenu | modal | "Trocar de conta" |
| 146 | src/app/main.cpp:2433 | cloudMenu | modal | "Esquecer esta conta" |
| 147 | src/app/main.cpp:2435 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2444 | goToPath | message | "Pasta não encontrada" |
| 149 | src/app/main.cpp:2459 | clearFavorites | modal | "Limpar favoritos" |
| 150 | src/app/main.cpp:2464 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2470 | clearFavorites | message | "Favoritos preservados" |
| 152 | src/app/main.cpp:2476 | clearFavorites | message | "Favoritos" |
| 153 | src/app/main.cpp:2482 | favoritesList | message | "Favoritos" |
| 154 | src/app/main.cpp:2486 | favoritesList | modal | "Favoritos" |
| 155 | src/app/main.cpp:2490 | favoritesList | modal | baseName(g_favs\[r\]) |
| 156 | src/app/main.cpp:2503 | historyList | message | "Pastas recentes" |
| 157 | src/app/main.cpp:2508 | historyList | modal | "Pastas recentes" |
| 158 | src/app/main.cpp:2515 | historyList | modal | "Limpar o histórico" |
| 159 | src/app/main.cpp:2534 | favMenu | modal | "Favoritos e histórico" |
| 160 | src/app/main.cpp:2541 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2545 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2550 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2568 | sortMenu | modal | "Ordenar e buscar" |
| 164 | src/app/main.cpp:2594 | sortMenu | message | "Diagnóstico de tamanhos" |
| 165 | src/app/main.cpp:2616 | selectionMenu | modal | "Opções de seleção" |
| 166 | src/app/main.cpp:2659 | enqueueTransfer | message | "Fila local" |
| 167 | src/app/main.cpp:2663 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2665 | enqueueTransfer | message | "Fila" |
| 169 | src/app/main.cpp:2668 | enqueueTransfer | message | "Fila cheia" |
| 170 | src/app/main.cpp:2676 | enqueueTransfer | message | "Adicionado à fila" |
| 171 | src/app/main.cpp:2680 | runTransferQueue | message | "Fila vazia" |
| 172 | src/app/main.cpp:2709 | runTransferQueue | message | "Fila interrompida" |
| 173 | src/app/main.cpp:2711 | runTransferQueue | message | "Fila concluída" |
| 174 | src/app/main.cpp:2721 | transferQueueMenu | modal | "Fila de transferências" |
| 175 | src/app/main.cpp:2735 | transferQueueMenu | message | "Fila vazia" |
| 176 | src/app/main.cpp:2744 | transferQueueMenu | modal | "Tarefas pendentes" |
| 177 | src/app/main.cpp:2747 | transferQueueMenu | modal | "Limpar fila" |
| 178 | src/app/main.cpp:2750 | transferQueueMenu | message | "Fila limpa" |
| 179 | src/app/main.cpp:2757 | networkDiagnostic | message | "Diagnóstico de rede" |
| 180 | src/app/main.cpp:2759 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 181 | src/app/main.cpp:2770 | wifiMenu | modal | "Servidor FTP" |
| 182 | src/app/main.cpp:2781 | wifiMenu | modal | "Autorizar FTP" |
| 183 | src/app/main.cpp:2788 | wifiMenu | message | "FTP indisponível" |
| 184 | src/app/main.cpp:2793 | wifiMenu | modal | "Servidor FTP ativo" |
| 185 | src/app/main.cpp:2799 | wifiMenu | modal | "Parar servidor FTP" |
| 186 | src/app/main.cpp:2819 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2827 | downloadsMenu | message | "Downloads do Drive" |
| 188 | src/app/main.cpp:2836 | downloadsMenu | modal | "Downloads do Drive" |
| 189 | src/app/main.cpp:2845 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 190 | src/app/main.cpp:2850 | downloadsMenu | modal | "Download do Google Drive" |
| 191 | src/app/main.cpp:2875 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2879 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2932 | logsMenu | modal | "Migração e logs" |
| 194 | src/app/main.cpp:2938 | logsMenu | message | "Detalhes técnicos" |
| 195 | src/app/main.cpp:2944 | logsMenu | message | "Verificação adiada" |
| 196 | src/app/main.cpp:2968 | logsMenu | message | "Verificação da migração" |
| 197 | src/app/main.cpp:2972 | executablePath | message | "Caminho do NRO em execução" |
| 198 | src/app/main.cpp:2976 | buildMenu | modal | "Versão e diagnósticos" |
| 199 | src/app/main.cpp:2986 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 200 | src/app/main.cpp:2992 | buildMenu | message | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:3004 | buildMenu | modal | "Cópias do aplicativo" |
| 202 | src/app/main.cpp:3016 | buildMenu | message | "Metadados da cópia" |
| 203 | src/app/main.cpp:3062 | performUpdateAction | message | "Consulta não executada" |
| 204 | src/app/main.cpp:3068 | performUpdateAction | modal | "Verificar atualizações" |
| 205 | src/app/main.cpp:3078 | performUpdateAction | message | "Notas da versão" |
| 206 | src/app/main.cpp:3080 | performUpdateAction | modal | "Baixar atualização" |
| 207 | src/app/main.cpp:3084 | performUpdateAction | message | "Atualizações" |
| 208 | src/app/main.cpp:3091 | performUpdateAction | message | "Instalação bloqueada" |
| 209 | src/app/main.cpp:3094 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3096 | performUpdateAction | message | "Canal diferente" |
| 211 | src/app/main.cpp:3097 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 212 | src/app/main.cpp:3104 | performUpdateAction | message | "Auxiliar inválido" |
| 213 | src/app/main.cpp:3118 | performUpdateAction | message | "Rollback" |
| 214 | src/app/main.cpp:3127 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:3129 | performUpdateAction | modal | "Canal de atualização" |
| 216 | src/app/main.cpp:3135 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3145 | updatesMenu | modal | "Atualizações" |
| 218 | src/app/main.cpp:3163 | updatesMenu | message | "Informações técnicas" |
| 219 | src/app/main.cpp:3167 | updatesMenu | modal | "Download e instalação" |
| 220 | src/app/main.cpp:3204 | installJobs | modal | "Instalar jogo" |
| 221 | src/app/main.cpp:3240 | installJobs | modal | "Assinatura não confere" |
| 222 | src/app/main.cpp:3304 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 223 | src/app/main.cpp:3339 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 224 | src/app/main.cpp:3342 | downloadLinkToCard | message | "Link não aceito" |
| 225 | src/app/main.cpp:3351 | downloadLinkToCard | message | "Arquivo já existe" |
| 226 | src/app/main.cpp:3361 | downloadLinkToCard | message | "Download diferente" |
| 227 | src/app/main.cpp:3365 | downloadLinkToCard | modal | "Continuar download" |
| 228 | src/app/main.cpp:3373 | downloadLinkToCard | message | "Espaço insuficiente" |
| 229 | src/app/main.cpp:3377 | downloadLinkToCard | message | "Erro" |
| 230 | src/app/main.cpp:3384 | downloadLinkToCard | message | "Erro" |
| 231 | src/app/main.cpp:3386 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3438 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3444 | downloadLinkToCard | message | "Download concluído" |
| 234 | src/app/main.cpp:3452 | downloadLinkToCard | message | "Download pausado" |
| 235 | src/app/main.cpp:3453 | downloadLinkToCard | message | "Download interrompido" |
| 236 | src/app/main.cpp:3462 | installFromLink | message | "Link inválido" |
| 237 | src/app/main.cpp:3466 | installFromLink | modal | "Instalar jogo por link" |
| 238 | src/app/main.cpp:3472 | installFromLink | message | "Só baixar" |
| 239 | src/app/main.cpp:3491 | installWait | showBusy | {title, status, ""} |
| 240 | src/app/main.cpp:3499 | pickGames | modal | title |
| 241 | src/app/main.cpp:3507 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 242 | src/app/main.cpp:3520 | installFromLocalNetwork | message | "Rede local" |
| 243 | src/app/main.cpp:3525 | installFromLocalNetwork | message | "Endereço inválido" |
| 244 | src/app/main.cpp:3526 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 245 | src/app/main.cpp:3527 | installFromLocalNetwork | message | "Rede local" |
| 246 | src/app/main.cpp:3552 | installFromUsbCable | message | "Cabo USB" |
| 247 | src/app/main.cpp:3578 | installFromUsbDrive | message | "HD ou pendrive" |
| 248 | src/app/main.cpp:3583 | installFromUsbDrive | modal | "HD ou pendrive" |
| 249 | src/app/main.cpp:3607 | installFromUsbDrive | modal | drives\[which\].label |
| 250 | src/app/main.cpp:3631 | installMenu | modal | "Instalar jogos" |
| 251 | src/app/main.cpp:3649 | installSelectedGames | message | "Instalar jogo" |
| 252 | src/app/main.cpp:3666 | extractSelectedZips | message | "ZIP" |
| 253 | src/app/main.cpp:3672 | extractSelectedZips | message | "ZIP" |
| 254 | src/app/main.cpp:3677 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 255 | src/app/main.cpp:3682 | extractSelectedZips | message | "ZIP" |
| 256 | src/app/main.cpp:3707 | filesAndFoldersMenu | modal | "Painel atual" |
| 257 | src/app/main.cpp:3718 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 258 | src/app/main.cpp:3722 | filesAndFoldersMenu | message | "Pasta atual" |
| 259 | src/app/main.cpp:3737 | transfersMenu | modal | "Transferências" |
| 260 | src/app/main.cpp:3791 | ~Reset | modal | "Conexões" |
| 261 | src/app/main.cpp:3803 | ~Reset | message | "Operação em andamento" |
| 262 | src/app/main.cpp:3812 | ~Reset | message | "Operação em andamento" |
| 263 | src/app/main.cpp:3822 | organizationMenu | modal | "Organização" |
| 264 | src/app/main.cpp:3858 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 265 | src/app/main.cpp:3870 | systemMenu | modal | "Sistema" |
| 266 | src/app/main.cpp:3894 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 267 | src/app/main.cpp:3974 | actionsMenu | modal | "Ações" |
| 268 | src/app/main.cpp:3977 | actionsMenu | modal | "Índice do microSD" |
| 269 | src/app/main.cpp:3993 | actionsMenu | message | "Seleção alterada" |
| 270 | src/app/main.cpp:4009 | actionsMenu | modal | "Compactar em ZIP" |
| 271 | src/app/main.cpp:4127 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 272 | src/app/main.cpp:4129 | initializeLocalUi | message | "Detalhes técnicos" |
| 273 | src/app/main.cpp:4213 | main | message | "Auxiliar nao iniciado" |
| 274 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 275 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 276 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 277 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 278 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 279 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 280 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 281 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 282 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 283 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 284 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 285 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 286 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 287 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 288 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 289 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 290 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 291 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 292 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 293 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 294 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 295 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 296 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 297 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 298 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 299 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 300 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 301 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 302 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 303 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 304 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 305 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 306 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 307 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 308 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 309 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 310 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 311 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 312 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 313 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 314 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 315 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 316 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 317 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 318 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 319 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 320 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 321 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 322 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 323 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 324 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
