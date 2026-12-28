# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:509 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:510 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:516 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:518 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:527 | drawPane | drawWrapped | fS |
| 6 | src/app/main.cpp:534 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:536 | drawPane | drawWrapped | fS |
| 8 | src/app/main.cpp:556 | drawPane | drawText | e.name |
| 9 | src/app/main.cpp:563 | drawPane | drawText | db |
| 10 | src/app/main.cpp:566 | drawPane | drawText | "Google" |
| 11 | src/app/main.cpp:568 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 12 | src/app/main.cpp:585 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 13 | src/app/main.cpp:586 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 14 | src/app/main.cpp:592 | drawMain | drawText | ftpStatus |
| 15 | src/app/main.cpp:612 | drawMain | drawText | selectionSummary |
| 16 | src/app/main.cpp:615 | drawMain | drawText | t |
| 17 | src/app/main.cpp:626 | drawMain | drawText | g_hint |
| 18 | src/app/main.cpp:629 | drawMain | drawText | notice |
| 19 | src/app/main.cpp:815 | requestExit | modal | "Sair do aplicativo?" |
| 20 | src/app/main.cpp:827 | message | modal | title |
| 21 | src/app/main.cpp:853 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 22 | src/app/main.cpp:1032 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:1053 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:1113 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:1132 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:1137 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1206 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1227 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1231 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1239 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1262 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1267 | ensureDriveLoginSimple | message | "Conectar" |
| 33 | src/app/main.cpp:1272 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1274 | ensureDriveLoginSimple | message | "Conectar" |
| 35 | src/app/main.cpp:1303 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 36 | src/app/main.cpp:1304 | ensureDriveLoginSimple | drawWrapped | fM |
| 37 | src/app/main.cpp:1306 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1308 | ensureDriveLoginSimple | drawWrapped | fM |
| 39 | src/app/main.cpp:1311 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1312 | ensureDriveLoginSimple | drawWrapped | fS |
| 41 | src/app/main.cpp:1315 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1319 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1324 | ensureDriveLoginSimple | message | "Conectar" |
| 44 | src/app/main.cpp:1335 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1339 | addPickedFiles | message | "Liberar arquivos" |
| 46 | src/app/main.cpp:1345 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1374 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 48 | src/app/main.cpp:1375 | addPickedFiles | drawWrapped | fM |
| 49 | src/app/main.cpp:1378 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1379 | addPickedFiles | drawWrapped | fM |
| 51 | src/app/main.cpp:1381 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1383 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1387 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1389 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1400 | addPickedFiles | message | "Liberar arquivos" |
| 56 | src/app/main.cpp:1402 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1414 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 58 | src/app/main.cpp:1453 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1587 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1590 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1597 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1613 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1624 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1626 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1632 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1651 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1656 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1657 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1699 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1712 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1719 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1741 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1752 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1754 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1756 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1758 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1760 | openLocalRar | message | "Falta uma parte" |
| 78 | src/app/main.cpp:1762 | openLocalRar | message | "Destino já existe" |
| 79 | src/app/main.cpp:1764 | openLocalRar | message | "Erro ao gravar" |
| 80 | src/app/main.cpp:1766 | openLocalRar | message | "Erro ao extrair" |
| 81 | src/app/main.cpp:1836 | doProperties | message | title |
| 82 | src/app/main.cpp:1838 | doProperties | message | title |
| 83 | src/app/main.cpp:1850 | doProperties | message | "Cálculo não concluído" |
| 84 | src/app/main.cpp:1854 | doProperties | message | title |
| 85 | src/app/main.cpp:1859 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1866 | doSpaceAnalyzer | message | "Índice não concluído" |
| 87 | src/app/main.cpp:1872 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1876 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1880 | doSpaceAnalyzer | message | "Erro" |
| 90 | src/app/main.cpp:1883 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 91 | src/app/main.cpp:1891 | std::sort | modal | "Maiores itens" |
| 92 | src/app/main.cpp:1908 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1912 | doCopyMove | message | "Movimentação protegida" |
| 94 | src/app/main.cpp:1916 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:1933 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 96 | src/app/main.cpp:1940 | doCopyMove | message | "Google Drive" |
| 97 | src/app/main.cpp:1955 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:2020 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:2024 | doCopyMove | message | "Atenção" |
| 100 | src/app/main.cpp:2026 | doCopyMove | message | "Concluído" |
| 101 | src/app/main.cpp:2051 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:2052 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 103 | src/app/main.cpp:2057 | doDelete | message | "Atenção" |
| 104 | src/app/main.cpp:2060 | doDelete | modal | "Apagar" |
| 105 | src/app/main.cpp:2063 | doDelete | modal | "Pasta importante" |
| 106 | src/app/main.cpp:2074 | doDelete | message | "Exclusão incompleta" |
| 107 | src/app/main.cpp:2087 | doRename | message | "Nome inválido" |
| 108 | src/app/main.cpp:2090 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 109 | src/app/main.cpp:2091 | doRename | message | "Erro" |
| 110 | src/app/main.cpp:2093 | doRename | message | "Já existe" |
| 111 | src/app/main.cpp:2095 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2109 | doMkdir | message | "Nome inválido" |
| 113 | src/app/main.cpp:2111 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 114 | src/app/main.cpp:2113 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2115 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2129 | launchNro | message | "Não disponível" |
| 117 | src/app/main.cpp:2137 | launchNro | message | "Não foi possível abrir" |
| 118 | src/app/main.cpp:2151 | installNroFromSd | message | "Nome inválido" |
| 119 | src/app/main.cpp:2155 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 120 | src/app/main.cpp:2181 | installNroFromSd | drawProgressOverlay |  |
| 121 | src/app/main.cpp:2191 | installNroFromSd | message | "Homebrew instalado" |
| 122 | src/app/main.cpp:2196 | installNroFromSd | message | "Instalação cancelada" |
| 123 | src/app/main.cpp:2198 | installNroFromSd | message | "Nome em uso" |
| 124 | src/app/main.cpp:2200 | installNroFromSd | message | "NRO inválido" |
| 125 | src/app/main.cpp:2203 | installNroFromSd | message | "Falha de leitura" |
| 126 | src/app/main.cpp:2205 | installNroFromSd | message | "Não foi possível instalar" |
| 127 | src/app/main.cpp:2216 | openCur | message | "Limite da navegação" |
| 128 | src/app/main.cpp:2232 | openCur | modal | "Arquivo ZIP" |
| 129 | src/app/main.cpp:2236 | openCur | message | "ZIP" |
| 130 | src/app/main.cpp:2247 | openCur | modal | "Homebrew (.nro)" |
| 131 | src/app/main.cpp:2255 | openCur | message | e.name |
| 132 | src/app/main.cpp:2257 | openCur | message | e.name |
| 133 | src/app/main.cpp:2303 | openFreshDrivePanel | message | "Google Drive" |
| 134 | src/app/main.cpp:2316 | logoutAll | message | "Google Drive" |
| 135 | src/app/main.cpp:2326 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 136 | src/app/main.cpp:2378 | cloudMenu | modal | "Google Drive e conta" |
| 137 | src/app/main.cpp:2385 | cloudMenu | message | "Conta preservada" |
| 138 | src/app/main.cpp:2392 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 139 | src/app/main.cpp:2394 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2399 | cloudMenu | modal | "Conectar" |
| 141 | src/app/main.cpp:2418 | cloudMenu | modal | "Remover da lista de liberados" |
| 142 | src/app/main.cpp:2424 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2432 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2435 | cloudMenu | modal | "Desconectar conta" |
| 145 | src/app/main.cpp:2438 | cloudMenu | modal | "Trocar de conta" |
| 146 | src/app/main.cpp:2443 | cloudMenu | modal | "Esquecer esta conta" |
| 147 | src/app/main.cpp:2445 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2454 | goToPath | message | "Pasta não encontrada" |
| 149 | src/app/main.cpp:2469 | clearFavorites | modal | "Limpar favoritos" |
| 150 | src/app/main.cpp:2474 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2480 | clearFavorites | message | "Favoritos preservados" |
| 152 | src/app/main.cpp:2486 | clearFavorites | message | "Favoritos" |
| 153 | src/app/main.cpp:2492 | favoritesList | message | "Favoritos" |
| 154 | src/app/main.cpp:2496 | favoritesList | modal | "Favoritos" |
| 155 | src/app/main.cpp:2500 | favoritesList | modal | baseName(g_favs\[r\]) |
| 156 | src/app/main.cpp:2513 | historyList | message | "Pastas recentes" |
| 157 | src/app/main.cpp:2518 | historyList | modal | "Pastas recentes" |
| 158 | src/app/main.cpp:2525 | historyList | modal | "Limpar o histórico" |
| 159 | src/app/main.cpp:2544 | favMenu | modal | "Favoritos e histórico" |
| 160 | src/app/main.cpp:2551 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2555 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2560 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2578 | sortMenu | modal | "Ordenar e buscar" |
| 164 | src/app/main.cpp:2604 | sortMenu | message | "Diagnóstico de tamanhos" |
| 165 | src/app/main.cpp:2626 | selectionMenu | modal | "Opções de seleção" |
| 166 | src/app/main.cpp:2669 | enqueueTransfer | message | "Fila local" |
| 167 | src/app/main.cpp:2673 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2675 | enqueueTransfer | message | "Fila" |
| 169 | src/app/main.cpp:2678 | enqueueTransfer | message | "Fila cheia" |
| 170 | src/app/main.cpp:2686 | enqueueTransfer | message | "Adicionado à fila" |
| 171 | src/app/main.cpp:2690 | runTransferQueue | message | "Fila vazia" |
| 172 | src/app/main.cpp:2719 | runTransferQueue | message | "Fila interrompida" |
| 173 | src/app/main.cpp:2721 | runTransferQueue | message | "Fila concluída" |
| 174 | src/app/main.cpp:2731 | transferQueueMenu | modal | "Fila de transferências" |
| 175 | src/app/main.cpp:2745 | transferQueueMenu | message | "Fila vazia" |
| 176 | src/app/main.cpp:2754 | transferQueueMenu | modal | "Tarefas pendentes" |
| 177 | src/app/main.cpp:2757 | transferQueueMenu | modal | "Limpar fila" |
| 178 | src/app/main.cpp:2760 | transferQueueMenu | message | "Fila limpa" |
| 179 | src/app/main.cpp:2767 | networkDiagnostic | message | "Diagnóstico de rede" |
| 180 | src/app/main.cpp:2769 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 181 | src/app/main.cpp:2780 | wifiMenu | modal | "Servidor FTP" |
| 182 | src/app/main.cpp:2791 | wifiMenu | modal | "Autorizar FTP" |
| 183 | src/app/main.cpp:2798 | wifiMenu | message | "FTP indisponível" |
| 184 | src/app/main.cpp:2803 | wifiMenu | modal | "Servidor FTP ativo" |
| 185 | src/app/main.cpp:2809 | wifiMenu | modal | "Parar servidor FTP" |
| 186 | src/app/main.cpp:2829 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2837 | downloadsMenu | message | "Downloads do Drive" |
| 188 | src/app/main.cpp:2846 | downloadsMenu | modal | "Downloads do Drive" |
| 189 | src/app/main.cpp:2855 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 190 | src/app/main.cpp:2860 | downloadsMenu | modal | "Download do Google Drive" |
| 191 | src/app/main.cpp:2885 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2889 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2942 | logsMenu | modal | "Migração e logs" |
| 194 | src/app/main.cpp:2948 | logsMenu | message | "Detalhes técnicos" |
| 195 | src/app/main.cpp:2954 | logsMenu | message | "Verificação adiada" |
| 196 | src/app/main.cpp:2978 | logsMenu | message | "Verificação da migração" |
| 197 | src/app/main.cpp:2982 | executablePath | message | "Caminho do NRO em execução" |
| 198 | src/app/main.cpp:2986 | buildMenu | modal | "Versão e diagnósticos" |
| 199 | src/app/main.cpp:2996 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 200 | src/app/main.cpp:3002 | buildMenu | message | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:3014 | buildMenu | modal | "Cópias do aplicativo" |
| 202 | src/app/main.cpp:3026 | buildMenu | message | "Metadados da cópia" |
| 203 | src/app/main.cpp:3072 | performUpdateAction | message | "Consulta não executada" |
| 204 | src/app/main.cpp:3078 | performUpdateAction | modal | "Verificar atualizações" |
| 205 | src/app/main.cpp:3088 | performUpdateAction | message | "Notas da versão" |
| 206 | src/app/main.cpp:3090 | performUpdateAction | modal | "Baixar atualização" |
| 207 | src/app/main.cpp:3094 | performUpdateAction | message | "Atualizações" |
| 208 | src/app/main.cpp:3101 | performUpdateAction | message | "Instalação bloqueada" |
| 209 | src/app/main.cpp:3104 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3106 | performUpdateAction | message | "Canal diferente" |
| 211 | src/app/main.cpp:3107 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 212 | src/app/main.cpp:3114 | performUpdateAction | message | "Auxiliar inválido" |
| 213 | src/app/main.cpp:3128 | performUpdateAction | message | "Rollback" |
| 214 | src/app/main.cpp:3137 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:3139 | performUpdateAction | modal | "Canal de atualização" |
| 216 | src/app/main.cpp:3145 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3155 | updatesMenu | modal | "Atualizações" |
| 218 | src/app/main.cpp:3173 | updatesMenu | message | "Informações técnicas" |
| 219 | src/app/main.cpp:3177 | updatesMenu | modal | "Download e instalação" |
| 220 | src/app/main.cpp:3251 | installJobs | modal | "Instalar jogo" |
| 221 | src/app/main.cpp:3301 | installJobs | modal | "Assinatura não confere" |
| 222 | src/app/main.cpp:3366 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 223 | src/app/main.cpp:3402 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 224 | src/app/main.cpp:3405 | downloadLinkToCard | message | "Link não aceito" |
| 225 | src/app/main.cpp:3414 | downloadLinkToCard | message | "Arquivo já existe" |
| 226 | src/app/main.cpp:3424 | downloadLinkToCard | message | "Download diferente" |
| 227 | src/app/main.cpp:3428 | downloadLinkToCard | modal | "Continuar download" |
| 228 | src/app/main.cpp:3436 | downloadLinkToCard | message | "Espaço insuficiente" |
| 229 | src/app/main.cpp:3440 | downloadLinkToCard | message | "Erro" |
| 230 | src/app/main.cpp:3447 | downloadLinkToCard | message | "Erro" |
| 231 | src/app/main.cpp:3449 | downloadLinkToCard | message | "Erro" |
| 232 | src/app/main.cpp:3501 | downloadLinkToCard | message | "Erro" |
| 233 | src/app/main.cpp:3507 | downloadLinkToCard | message | "Download concluído" |
| 234 | src/app/main.cpp:3515 | downloadLinkToCard | message | "Download pausado" |
| 235 | src/app/main.cpp:3516 | downloadLinkToCard | message | "Download interrompido" |
| 236 | src/app/main.cpp:3525 | installFromLink | message | "Link inválido" |
| 237 | src/app/main.cpp:3529 | installFromLink | modal | "Instalar jogo por link" |
| 238 | src/app/main.cpp:3535 | installFromLink | message | "Só baixar" |
| 239 | src/app/main.cpp:3554 | installWait | showBusy | {title, status, ""} |
| 240 | src/app/main.cpp:3562 | pickGames | modal | title |
| 241 | src/app/main.cpp:3570 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 242 | src/app/main.cpp:3583 | installFromLocalNetwork | message | "Rede local" |
| 243 | src/app/main.cpp:3588 | installFromLocalNetwork | message | "Endereço inválido" |
| 244 | src/app/main.cpp:3589 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 245 | src/app/main.cpp:3590 | installFromLocalNetwork | message | "Rede local" |
| 246 | src/app/main.cpp:3615 | installFromUsbCable | message | "Cabo USB" |
| 247 | src/app/main.cpp:3660 | queueJobs | message | "Fila de instalação" |
| 248 | src/app/main.cpp:3691 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 249 | src/app/main.cpp:3700 | installOrQueue | modal | "Instalar jogo" |
| 250 | src/app/main.cpp:3743 | installQueueMenu | modal | "Fila de instalação" |
| 251 | src/app/main.cpp:3747 | installQueueMenu | modal | "Esvaziar a fila" |
| 252 | src/app/main.cpp:3761 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 253 | src/app/main.cpp:3775 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 254 | src/app/main.cpp:3778 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 255 | src/app/main.cpp:3779 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 256 | src/app/main.cpp:3831 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 257 | src/app/main.cpp:3834 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 258 | src/app/main.cpp:3852 | installFromUsbDrive | message | "HD ou pendrive" |
| 259 | src/app/main.cpp:3857 | installFromUsbDrive | modal | "HD ou pendrive" |
| 260 | src/app/main.cpp:3883 | installFromUsbDrive | modal | drives\[which\].label |
| 261 | src/app/main.cpp:3928 | installFromPhoneBrowser | message | "Navegador do celular" |
| 262 | src/app/main.cpp:3931 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 263 | src/app/main.cpp:3959 | moveInstalledGame | message | "Mover jogo" |
| 264 | src/app/main.cpp:3962 | moveInstalledGame | modal | "Mover jogo" |
| 265 | src/app/main.cpp:3987 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 266 | src/app/main.cpp:3993 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 267 | src/app/main.cpp:3996 | installedGamesMenu | message | "Jogos instalados" |
| 268 | src/app/main.cpp:4009 | std::sort | message | "Jogos instalados" |
| 269 | src/app/main.cpp:4010 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 270 | src/app/main.cpp:4017 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 271 | src/app/main.cpp:4033 | std::sort | modal | "Jogo instalado" |
| 272 | src/app/main.cpp:4036 | std::sort | modal | "Desinstalar jogo" |
| 273 | src/app/main.cpp:4039 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 274 | src/app/main.cpp:4043 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 275 | src/app/main.cpp:4085 | backupSaveToCard | message | "Backup do save" |
| 276 | src/app/main.cpp:4093 | backupSaveToCard | message | "Backup do save" |
| 277 | src/app/main.cpp:4094 | backupSaveToCard | message | "Backup do save" |
| 278 | src/app/main.cpp:4100 | restoreSaveFrom | modal | "Restaurar save" |
| 279 | src/app/main.cpp:4106 | restoreSaveFrom | message | "Restaurar save" |
| 280 | src/app/main.cpp:4115 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 281 | src/app/main.cpp:4124 | driveSavesFolder | message | "Google Drive" |
| 282 | src/app/main.cpp:4129 | driveSavesFolder | message | "Google Drive" |
| 283 | src/app/main.cpp:4160 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 284 | src/app/main.cpp:4167 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 285 | src/app/main.cpp:4169 | restoreFromDrive | message | "Google Drive" |
| 286 | src/app/main.cpp:4175 | std::sort | message | "Saves no Google Drive" |
| 287 | src/app/main.cpp:4178 | std::sort | modal | "Restaurar do Google Drive" |
| 288 | src/app/main.cpp:4197 | std::sort | message | "Google Drive" |
| 289 | src/app/main.cpp:4205 | saveActions | modal | "Save: " + gameName |
| 290 | src/app/main.cpp:4215 | saveActions | message | "Restaurar save" |
| 291 | src/app/main.cpp:4218 | saveActions | modal | "Restaurar do cartão" |
| 292 | src/app/main.cpp:4225 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 293 | src/app/main.cpp:4228 | savesMenuFiltered | message | "Saves" |
| 294 | src/app/main.cpp:4241 | std::sort | message | "Saves" |
| 295 | src/app/main.cpp:4247 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 296 | src/app/main.cpp:4260 | installMenu | modal | "Instalar jogos" |
| 297 | src/app/main.cpp:4275 | installMenu | message | "Atualizações e DLCs" |
| 298 | src/app/main.cpp:4302 | queueSelectedGames | message | "Fila de instalação" |
| 299 | src/app/main.cpp:4311 | installSelectedGames | message | "Instalar jogo" |
| 300 | src/app/main.cpp:4328 | extractSelectedZips | message | "ZIP" |
| 301 | src/app/main.cpp:4334 | extractSelectedZips | message | "ZIP" |
| 302 | src/app/main.cpp:4339 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 303 | src/app/main.cpp:4344 | extractSelectedZips | message | "ZIP" |
| 304 | src/app/main.cpp:4370 | filesAndFoldersMenu | modal | "Painel atual" |
| 305 | src/app/main.cpp:4381 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 306 | src/app/main.cpp:4385 | filesAndFoldersMenu | message | "Pasta atual" |
| 307 | src/app/main.cpp:4400 | transfersMenu | modal | "Transferências" |
| 308 | src/app/main.cpp:4454 | ~Reset | modal | "Conexões" |
| 309 | src/app/main.cpp:4466 | ~Reset | message | "Operação em andamento" |
| 310 | src/app/main.cpp:4475 | ~Reset | message | "Operação em andamento" |
| 311 | src/app/main.cpp:4508 | freeSpaceMenu | modal | "Liberar espaço" |
| 312 | src/app/main.cpp:4514 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 313 | src/app/main.cpp:4521 | freeSpaceMenu | message | "Liberar espaço" |
| 314 | src/app/main.cpp:4531 | freeSpaceMenu | message | "Restos" |
| 315 | src/app/main.cpp:4540 | freeSpaceMenu | modal | "Apagar os restos?" |
| 316 | src/app/main.cpp:4547 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 317 | src/app/main.cpp:4558 | freeSpaceMenu | message | "Liberar espaço" |
| 318 | src/app/main.cpp:4567 | organizationMenu | modal | "Organização" |
| 319 | src/app/main.cpp:4605 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 320 | src/app/main.cpp:4621 | systemMenu | modal | "Sistema" |
| 321 | src/app/main.cpp:4643 | systemMenu | modal | "Tema" |
| 322 | src/app/main.cpp:4654 | systemMenu | message | "Conferir jogos" |
| 323 | src/app/main.cpp:4665 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 324 | src/app/main.cpp:4745 | actionsMenu | modal | "Ações" |
| 325 | src/app/main.cpp:4748 | actionsMenu | modal | "Índice do microSD" |
| 326 | src/app/main.cpp:4764 | actionsMenu | message | "Seleção alterada" |
| 327 | src/app/main.cpp:4780 | actionsMenu | modal | "Compactar em ZIP" |
| 328 | src/app/main.cpp:4899 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 329 | src/app/main.cpp:4901 | initializeLocalUi | message | "Detalhes técnicos" |
| 330 | src/app/main.cpp:4989 | main | message | "Auxiliar nao iniciado" |
| 331 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 332 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 333 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 334 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 335 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 336 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 337 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 338 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 339 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 340 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 341 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 342 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 343 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 344 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 345 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 346 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 347 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 348 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 349 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 350 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 351 | src/ui/dialog.cpp:192 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 352 | src/ui/dialog.cpp:194 | Dialog::draw | drawText | "B  Voltar" |
| 353 | src/ui/dialog.cpp:196 | Dialog::draw | drawText | "← Anterior" |
| 354 | src/ui/dialog.cpp:198 | Dialog::draw | drawText | "Próxima →" |
| 355 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 356 | src/ui/guide.cpp:92 | Guide::draw | drawWrapped | fM |
| 357 | src/ui/guide.cpp:101 | Guide::draw | drawText | topics\[i\] |
| 358 | src/ui/guide.cpp:105 | wrapMeasured | drawText | lines\[row\] |
| 359 | src/ui/guide.cpp:112 | wrapMeasured | drawText | section.heading |
| 360 | src/ui/guide.cpp:114 | wrapMeasured | drawText | section.lines\[i\] |
| 361 | src/ui/guide.cpp:117 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 362 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "← Anterior" |
| 363 | src/ui/guide.cpp:122 | wrapMeasured | drawText | "Próxima →" |
| 364 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 365 | src/ui/guide.cpp:126 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 366 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 367 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 368 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 369 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 370 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 371 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 372 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 373 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 374 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 375 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 376 | src/ui/renderer.cpp:230 | drawWrapped | drawText | lines\[i\] |
| 377 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 378 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 379 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 380 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 381 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
