# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:587 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:591 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:597 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:599 | drawPane | drawText | friendlyPath(p, w - 100 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:607 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:608 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:617 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:618 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:644 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:651 | drawPane | drawText | db |
| 11 | src/app/main.cpp:654 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:656 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:679 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:686 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:691 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:696 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:697 | drawMain | drawText | t |
| 18 | src/app/main.cpp:713 | drawMain | drawText | text |
| 19 | src/app/main.cpp:735 | drawMain | drawText | line |
| 20 | src/app/main.cpp:929 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:941 | message | modal | title |
| 22 | src/app/main.cpp:967 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1145 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1166 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1212 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1231 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1236 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1306 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1327 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1331 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1339 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1362 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1367 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1372 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1374 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1403 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1404 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1406 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1408 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1411 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1412 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1415 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1419 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1424 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1435 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1439 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1445 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1474 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1478 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1481 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1482 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1484 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1486 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1490 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1492 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1503 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1505 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1517 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1556 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1710 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 61 | src/app/main.cpp:1715 | askArchivePassword | modal | "Senha incorreta" |
| 62 | src/app/main.cpp:1724 | doExtractZip | message | "ZIP" |
| 63 | src/app/main.cpp:1727 | doExtractZip | message | "Espaço insuficiente" |
| 64 | src/app/main.cpp:1735 | doExtractZip | modal | "ZIP com senha" |
| 65 | src/app/main.cpp:1758 | doExtractZip | drawProgressOverlay |  |
| 66 | src/app/main.cpp:1769 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 67 | src/app/main.cpp:1771 | doExtractZip | message | "Concluído" |
| 68 | src/app/main.cpp:1777 | doCompressZip | message | "ZIP" |
| 69 | src/app/main.cpp:1797 | doCompressZip | message | "Cancelado" |
| 70 | src/app/main.cpp:1800 | doCompressZip | message | "Erro ao compactar" |
| 71 | src/app/main.cpp:1809 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 72 | src/app/main.cpp:1812 | open7z | modal | "7z com senha" |
| 73 | src/app/main.cpp:1819 | open7z | message | "7z" |
| 74 | src/app/main.cpp:1823 | open7z | message | "7z" |
| 75 | src/app/main.cpp:1826 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1838 | doExtract7z | message | "Espaço insuficiente" |
| 77 | src/app/main.cpp:1845 | doExtract7z | modal | "7z com senha" |
| 78 | src/app/main.cpp:1850 | doExtract7z | message | "7z" |
| 79 | src/app/main.cpp:1870 | doExtract7z | drawProgressOverlay |  |
| 80 | src/app/main.cpp:1877 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 81 | src/app/main.cpp:1880 | doExtract7z | message | "Concluído" |
| 82 | src/app/main.cpp:1889 | show7zInfo | message | baseName(path) |
| 83 | src/app/main.cpp:1898 | showZipInfo | message | "ZIP" |
| 84 | src/app/main.cpp:1899 | showZipInfo | message | baseName(zipPath) |
| 85 | src/app/main.cpp:1932 | openLocalRar | message | "RAR" |
| 86 | src/app/main.cpp:1945 | openLocalRar | modal | "Arquivo RAR" |
| 87 | src/app/main.cpp:1952 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:1974 | openLocalRar | drawProgressOverlay |  |
| 89 | src/app/main.cpp:1985 | openLocalRar | message | "Extração concluída" |
| 90 | src/app/main.cpp:1987 | openLocalRar | message | "Cancelado" |
| 91 | src/app/main.cpp:1989 | openLocalRar | message | "Senha não aceita" |
| 92 | src/app/main.cpp:1991 | openLocalRar | message | "RAR não compatível" |
| 93 | src/app/main.cpp:1993 | openLocalRar | message | "Falta uma parte" |
| 94 | src/app/main.cpp:1995 | openLocalRar | message | "Destino já existe" |
| 95 | src/app/main.cpp:1997 | openLocalRar | message | "Erro ao gravar" |
| 96 | src/app/main.cpp:1999 | openLocalRar | message | "Erro ao extrair" |
| 97 | src/app/main.cpp:2069 | doProperties | message | title |
| 98 | src/app/main.cpp:2071 | doProperties | message | title |
| 99 | src/app/main.cpp:2083 | doProperties | message | "Cálculo não concluído" |
| 100 | src/app/main.cpp:2087 | doProperties | message | title |
| 101 | src/app/main.cpp:2092 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 102 | src/app/main.cpp:2099 | doSpaceAnalyzer | message | "Índice não concluído" |
| 103 | src/app/main.cpp:2105 | doSpaceAnalyzer | message | "Análise não concluída" |
| 104 | src/app/main.cpp:2109 | doSpaceAnalyzer | message | "Análise não concluída" |
| 105 | src/app/main.cpp:2113 | doSpaceAnalyzer | message | "Erro" |
| 106 | src/app/main.cpp:2116 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 107 | src/app/main.cpp:2124 | std::sort | modal | "Maiores itens" |
| 108 | src/app/main.cpp:2141 | doCopyMove | message | "Aviso" |
| 109 | src/app/main.cpp:2145 | doCopyMove | message | "Movimentação protegida" |
| 110 | src/app/main.cpp:2149 | doCopyMove | message | "Aviso" |
| 111 | src/app/main.cpp:2166 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 112 | src/app/main.cpp:2173 | doCopyMove | message | "Google Drive" |
| 113 | src/app/main.cpp:2188 | doCopyMove | message | "Cancelado" |
| 114 | src/app/main.cpp:2253 | doCopyMove | message | "Cancelado" |
| 115 | src/app/main.cpp:2257 | doCopyMove | message | "Atenção" |
| 116 | src/app/main.cpp:2259 | doCopyMove | message | "Concluído" |
| 117 | src/app/main.cpp:2284 | doDelete | modal | "Apagar" |
| 118 | src/app/main.cpp:2285 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 119 | src/app/main.cpp:2290 | doDelete | message | "Atenção" |
| 120 | src/app/main.cpp:2293 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2296 | doDelete | modal | "Pasta importante" |
| 122 | src/app/main.cpp:2307 | doDelete | message | "Exclusão incompleta" |
| 123 | src/app/main.cpp:2320 | doRename | message | "Nome inválido" |
| 124 | src/app/main.cpp:2323 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 125 | src/app/main.cpp:2324 | doRename | message | "Erro" |
| 126 | src/app/main.cpp:2326 | doRename | message | "Já existe" |
| 127 | src/app/main.cpp:2328 | doRename | message | "Erro" |
| 128 | src/app/main.cpp:2342 | doMkdir | message | "Nome inválido" |
| 129 | src/app/main.cpp:2344 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 130 | src/app/main.cpp:2346 | doMkdir | message | "Erro" |
| 131 | src/app/main.cpp:2348 | doMkdir | message | "Erro" |
| 132 | src/app/main.cpp:2362 | launchNro | message | "Não disponível" |
| 133 | src/app/main.cpp:2370 | launchNro | message | "Não foi possível abrir" |
| 134 | src/app/main.cpp:2384 | installNroFromSd | message | "Nome inválido" |
| 135 | src/app/main.cpp:2388 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 136 | src/app/main.cpp:2414 | installNroFromSd | drawProgressOverlay |  |
| 137 | src/app/main.cpp:2424 | installNroFromSd | message | "Homebrew instalado" |
| 138 | src/app/main.cpp:2429 | installNroFromSd | message | "Instalação cancelada" |
| 139 | src/app/main.cpp:2431 | installNroFromSd | message | "Nome em uso" |
| 140 | src/app/main.cpp:2433 | installNroFromSd | message | "NRO inválido" |
| 141 | src/app/main.cpp:2436 | installNroFromSd | message | "Falha de leitura" |
| 142 | src/app/main.cpp:2438 | installNroFromSd | message | "Não foi possível instalar" |
| 143 | src/app/main.cpp:2449 | openCur | message | "Limite da navegação" |
| 144 | src/app/main.cpp:2465 | openCur | modal | "Arquivo ZIP" |
| 145 | src/app/main.cpp:2469 | openCur | message | "ZIP" |
| 146 | src/app/main.cpp:2473 | openCur | modal | "Arquivo 7z" |
| 147 | src/app/main.cpp:2477 | openCur | message | "7z" |
| 148 | src/app/main.cpp:2488 | openCur | modal | "Homebrew (.nro)" |
| 149 | src/app/main.cpp:2496 | openCur | message | e.name |
| 150 | src/app/main.cpp:2498 | openCur | message | e.name |
| 151 | src/app/main.cpp:2544 | openFreshDrivePanel | message | "Google Drive" |
| 152 | src/app/main.cpp:2557 | logoutAll | message | "Google Drive" |
| 153 | src/app/main.cpp:2567 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 154 | src/app/main.cpp:2583 | removePickedFlow | message | "Tirar do aplicativo" |
| 155 | src/app/main.cpp:2588 | removePickedFlow | modal | "Tirar do aplicativo" |
| 156 | src/app/main.cpp:2592 | removePickedFlow | message | "Google Drive" |
| 157 | src/app/main.cpp:2641 | cloudMenu | modal | "Google Drive e conta" |
| 158 | src/app/main.cpp:2648 | cloudMenu | message | "Conta preservada" |
| 159 | src/app/main.cpp:2655 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 160 | src/app/main.cpp:2657 | cloudMenu | message | "Google Drive" |
| 161 | src/app/main.cpp:2662 | cloudMenu | modal | "Conectar" |
| 162 | src/app/main.cpp:2684 | cloudMenu | message | "Google Drive" |
| 163 | src/app/main.cpp:2687 | cloudMenu | modal | "Desconectar conta" |
| 164 | src/app/main.cpp:2690 | cloudMenu | modal | "Trocar de conta" |
| 165 | src/app/main.cpp:2695 | cloudMenu | modal | "Esquecer esta conta" |
| 166 | src/app/main.cpp:2697 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2706 | goToPath | message | "Pasta não encontrada" |
| 168 | src/app/main.cpp:2721 | clearFavorites | modal | "Limpar favoritos" |
| 169 | src/app/main.cpp:2726 | clearFavorites | message | "Favoritos preservados" |
| 170 | src/app/main.cpp:2732 | clearFavorites | message | "Favoritos preservados" |
| 171 | src/app/main.cpp:2738 | clearFavorites | message | "Favoritos" |
| 172 | src/app/main.cpp:2744 | favoritesList | message | "Favoritos" |
| 173 | src/app/main.cpp:2748 | favoritesList | modal | "Favoritos" |
| 174 | src/app/main.cpp:2756 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 175 | src/app/main.cpp:2769 | historyList | message | "Pastas recentes" |
| 176 | src/app/main.cpp:2775 | historyList | modal | "Pastas recentes" |
| 177 | src/app/main.cpp:2782 | historyList | modal | "Limpar o histórico" |
| 178 | src/app/main.cpp:2801 | favMenu | modal | "Favoritos e histórico" |
| 179 | src/app/main.cpp:2808 | favMenu | message | "Favoritos" |
| 180 | src/app/main.cpp:2812 | favMenu | message | "Favoritos" |
| 181 | src/app/main.cpp:2817 | favMenu | message | "Favoritos" |
| 182 | src/app/main.cpp:2835 | sortMenu | modal | "Ordenar e buscar" |
| 183 | src/app/main.cpp:2861 | sortMenu | message | "Diagnóstico de tamanhos" |
| 184 | src/app/main.cpp:2883 | selectionMenu | modal | "Opções de seleção" |
| 185 | src/app/main.cpp:2926 | enqueueTransfer | message | "Fila local" |
| 186 | src/app/main.cpp:2930 | enqueueTransfer | message | "Fila" |
| 187 | src/app/main.cpp:2932 | enqueueTransfer | message | "Fila" |
| 188 | src/app/main.cpp:2935 | enqueueTransfer | message | "Fila cheia" |
| 189 | src/app/main.cpp:2943 | enqueueTransfer | message | "Adicionado à fila" |
| 190 | src/app/main.cpp:2947 | runTransferQueue | message | "Fila vazia" |
| 191 | src/app/main.cpp:2976 | runTransferQueue | message | "Fila interrompida" |
| 192 | src/app/main.cpp:2978 | runTransferQueue | message | "Fila concluída" |
| 193 | src/app/main.cpp:2988 | transferQueueMenu | modal | "Fila de transferências" |
| 194 | src/app/main.cpp:3002 | transferQueueMenu | message | "Fila vazia" |
| 195 | src/app/main.cpp:3011 | transferQueueMenu | modal | "Tarefas pendentes" |
| 196 | src/app/main.cpp:3014 | transferQueueMenu | modal | "Limpar fila" |
| 197 | src/app/main.cpp:3017 | transferQueueMenu | message | "Fila limpa" |
| 198 | src/app/main.cpp:3024 | networkDiagnostic | message | "Diagnóstico de rede" |
| 199 | src/app/main.cpp:3026 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 200 | src/app/main.cpp:3037 | wifiMenu | modal | "Servidor FTP" |
| 201 | src/app/main.cpp:3048 | wifiMenu | modal | "Autorizar FTP" |
| 202 | src/app/main.cpp:3055 | wifiMenu | message | "FTP indisponível" |
| 203 | src/app/main.cpp:3060 | wifiMenu | modal | "Servidor FTP ativo" |
| 204 | src/app/main.cpp:3066 | wifiMenu | modal | "Parar servidor FTP" |
| 205 | src/app/main.cpp:3086 | downloadsMenu | message | "Downloads do Drive" |
| 206 | src/app/main.cpp:3094 | downloadsMenu | message | "Downloads do Drive" |
| 207 | src/app/main.cpp:3103 | downloadsMenu | modal | "Downloads do Drive" |
| 208 | src/app/main.cpp:3112 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 209 | src/app/main.cpp:3117 | downloadsMenu | modal | "Download do Google Drive" |
| 210 | src/app/main.cpp:3142 | downloadsMenu | message | "Downloads do Drive" |
| 211 | src/app/main.cpp:3146 | downloadsMenu | message | "Downloads do Drive" |
| 212 | src/app/main.cpp:3199 | logsMenu | modal | "Migração e logs" |
| 213 | src/app/main.cpp:3205 | logsMenu | message | "Detalhes técnicos" |
| 214 | src/app/main.cpp:3211 | logsMenu | message | "Verificação adiada" |
| 215 | src/app/main.cpp:3235 | logsMenu | message | "Verificação da migração" |
| 216 | src/app/main.cpp:3239 | executablePath | message | "Caminho do NRO em execução" |
| 217 | src/app/main.cpp:3243 | buildMenu | modal | "Versão e diagnósticos" |
| 218 | src/app/main.cpp:3253 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 219 | src/app/main.cpp:3259 | buildMenu | message | "Cópias do aplicativo" |
| 220 | src/app/main.cpp:3271 | buildMenu | modal | "Cópias do aplicativo" |
| 221 | src/app/main.cpp:3283 | buildMenu | message | "Metadados da cópia" |
| 222 | src/app/main.cpp:3329 | performUpdateAction | message | "Consulta não executada" |
| 223 | src/app/main.cpp:3335 | performUpdateAction | modal | "Verificar atualizações" |
| 224 | src/app/main.cpp:3345 | performUpdateAction | message | "Notas da versão" |
| 225 | src/app/main.cpp:3347 | performUpdateAction | modal | "Baixar atualização" |
| 226 | src/app/main.cpp:3351 | performUpdateAction | message | "Atualizações" |
| 227 | src/app/main.cpp:3358 | performUpdateAction | message | "Instalação bloqueada" |
| 228 | src/app/main.cpp:3361 | performUpdateAction | message | "Atualizações" |
| 229 | src/app/main.cpp:3363 | performUpdateAction | message | "Canal diferente" |
| 230 | src/app/main.cpp:3364 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 231 | src/app/main.cpp:3371 | performUpdateAction | message | "Auxiliar inválido" |
| 232 | src/app/main.cpp:3385 | performUpdateAction | message | "Rollback" |
| 233 | src/app/main.cpp:3394 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3396 | performUpdateAction | modal | "Canal de atualização" |
| 235 | src/app/main.cpp:3402 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3412 | updatesMenu | modal | "Atualizações" |
| 237 | src/app/main.cpp:3430 | updatesMenu | message | "Informações técnicas" |
| 238 | src/app/main.cpp:3434 | updatesMenu | modal | "Download e instalação" |
| 239 | src/app/main.cpp:3508 | installJobs | modal | "Instalar jogo" |
| 240 | src/app/main.cpp:3558 | installJobs | modal | "Assinatura não confere" |
| 241 | src/app/main.cpp:3623 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 242 | src/app/main.cpp:3659 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 243 | src/app/main.cpp:3662 | downloadLinkToCard | message | "Link não aceito" |
| 244 | src/app/main.cpp:3671 | downloadLinkToCard | message | "Arquivo já existe" |
| 245 | src/app/main.cpp:3681 | downloadLinkToCard | message | "Download diferente" |
| 246 | src/app/main.cpp:3685 | downloadLinkToCard | modal | "Continuar download" |
| 247 | src/app/main.cpp:3693 | downloadLinkToCard | message | "Espaço insuficiente" |
| 248 | src/app/main.cpp:3699 | downloadLinkToCard | message | "Erro" |
| 249 | src/app/main.cpp:3709 | downloadLinkToCard | message | "Erro" |
| 250 | src/app/main.cpp:3713 | downloadLinkToCard | message | "Erro" |
| 251 | src/app/main.cpp:3765 | downloadLinkToCard | message | "Erro" |
| 252 | src/app/main.cpp:3771 | downloadLinkToCard | message | "Download concluído" |
| 253 | src/app/main.cpp:3779 | downloadLinkToCard | message | "Download pausado" |
| 254 | src/app/main.cpp:3780 | downloadLinkToCard | message | "Download interrompido" |
| 255 | src/app/main.cpp:3789 | installFromLink | message | "Link inválido" |
| 256 | src/app/main.cpp:3793 | installFromLink | modal | "Instalar jogo por link" |
| 257 | src/app/main.cpp:3799 | installFromLink | message | "Só baixar" |
| 258 | src/app/main.cpp:3818 | installWait | showBusy | {title, status, ""} |
| 259 | src/app/main.cpp:3826 | pickGames | modal | title |
| 260 | src/app/main.cpp:3834 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 261 | src/app/main.cpp:3847 | installFromLocalNetwork | message | "Rede local" |
| 262 | src/app/main.cpp:3852 | installFromLocalNetwork | message | "Endereço inválido" |
| 263 | src/app/main.cpp:3853 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 264 | src/app/main.cpp:3854 | installFromLocalNetwork | message | "Rede local" |
| 265 | src/app/main.cpp:3879 | installFromUsbCable | message | "Cabo USB" |
| 266 | src/app/main.cpp:3924 | queueJobs | message | "Fila de instalação" |
| 267 | src/app/main.cpp:3955 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 268 | src/app/main.cpp:3964 | installOrQueue | modal | "Instalar jogo" |
| 269 | src/app/main.cpp:4007 | installQueueMenu | modal | "Fila de instalação" |
| 270 | src/app/main.cpp:4011 | installQueueMenu | modal | "Esvaziar a fila" |
| 271 | src/app/main.cpp:4025 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 272 | src/app/main.cpp:4039 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 273 | src/app/main.cpp:4042 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 274 | src/app/main.cpp:4043 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 275 | src/app/main.cpp:4095 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 276 | src/app/main.cpp:4098 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 277 | src/app/main.cpp:4116 | installFromUsbDrive | message | "HD ou pendrive" |
| 278 | src/app/main.cpp:4121 | installFromUsbDrive | modal | "HD ou pendrive" |
| 279 | src/app/main.cpp:4147 | installFromUsbDrive | modal | drives\[which\].label |
| 280 | src/app/main.cpp:4192 | installFromPhoneBrowser | message | "Navegador do celular" |
| 281 | src/app/main.cpp:4195 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 282 | src/app/main.cpp:4223 | moveInstalledGame | message | "Mover jogo" |
| 283 | src/app/main.cpp:4226 | moveInstalledGame | modal | "Mover jogo" |
| 284 | src/app/main.cpp:4251 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 285 | src/app/main.cpp:4257 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 286 | src/app/main.cpp:4260 | installedGamesMenu | message | "Jogos instalados" |
| 287 | src/app/main.cpp:4273 | std::sort | message | "Jogos instalados" |
| 288 | src/app/main.cpp:4274 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 289 | src/app/main.cpp:4281 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 290 | src/app/main.cpp:4297 | std::sort | modal | "Jogo instalado" |
| 291 | src/app/main.cpp:4300 | std::sort | modal | "Desinstalar jogo" |
| 292 | src/app/main.cpp:4303 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 293 | src/app/main.cpp:4307 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 294 | src/app/main.cpp:4352 | backupSaveToCard | message | "Backup do save" |
| 295 | src/app/main.cpp:4360 | backupSaveToCard | message | "Backup do save" |
| 296 | src/app/main.cpp:4361 | backupSaveToCard | message | "Backup do save" |
| 297 | src/app/main.cpp:4367 | restoreSaveFrom | modal | "Restaurar save" |
| 298 | src/app/main.cpp:4374 | restoreSaveFrom | message | "Restaurar save" |
| 299 | src/app/main.cpp:4393 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 300 | src/app/main.cpp:4403 | driveSavesFolder | message | "Google Drive" |
| 301 | src/app/main.cpp:4408 | driveSavesFolder | message | "Google Drive" |
| 302 | src/app/main.cpp:4439 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 303 | src/app/main.cpp:4446 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 304 | src/app/main.cpp:4448 | restoreFromDrive | message | "Google Drive" |
| 305 | src/app/main.cpp:4454 | std::sort | message | "Saves no Google Drive" |
| 306 | src/app/main.cpp:4457 | std::sort | modal | "Restaurar do Google Drive" |
| 307 | src/app/main.cpp:4482 | std::sort | message | "Google Drive" |
| 308 | src/app/main.cpp:4490 | saveActions | modal | "Save: " + gameName |
| 309 | src/app/main.cpp:4500 | saveActions | message | "Restaurar save" |
| 310 | src/app/main.cpp:4503 | saveActions | modal | "Restaurar do cartão" |
| 311 | src/app/main.cpp:4510 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 312 | src/app/main.cpp:4513 | savesMenuFiltered | message | "Saves" |
| 313 | src/app/main.cpp:4526 | std::sort | message | "Saves" |
| 314 | src/app/main.cpp:4532 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 315 | src/app/main.cpp:4545 | installMenu | modal | "Instalar jogos" |
| 316 | src/app/main.cpp:4560 | installMenu | message | "Atualizações e DLCs" |
| 317 | src/app/main.cpp:4587 | queueSelectedGames | message | "Fila de instalação" |
| 318 | src/app/main.cpp:4596 | installSelectedGames | message | "Instalar jogo" |
| 319 | src/app/main.cpp:4613 | extractSelectedZips | message | "ZIP" |
| 320 | src/app/main.cpp:4619 | extractSelectedZips | message | "ZIP" |
| 321 | src/app/main.cpp:4624 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 322 | src/app/main.cpp:4629 | extractSelectedZips | message | "ZIP" |
| 323 | src/app/main.cpp:4690 | ~Reset | modal | "Durante a operação" |
| 324 | src/app/main.cpp:4702 | ~Reset | message | "Operação em andamento" |
| 325 | src/app/main.cpp:4711 | ~Reset | message | "Operação em andamento" |
| 326 | src/app/main.cpp:4744 | freeSpaceMenu | modal | "Liberar espaço" |
| 327 | src/app/main.cpp:4750 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 328 | src/app/main.cpp:4757 | freeSpaceMenu | message | "Liberar espaço" |
| 329 | src/app/main.cpp:4767 | freeSpaceMenu | message | "Restos" |
| 330 | src/app/main.cpp:4776 | freeSpaceMenu | modal | "Apagar os restos?" |
| 331 | src/app/main.cpp:4783 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 332 | src/app/main.cpp:4794 | freeSpaceMenu | message | "Liberar espaço" |
| 333 | src/app/main.cpp:4818 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 334 | src/app/main.cpp:4857 | systemMenu | modal | "Sistema" |
| 335 | src/app/main.cpp:4884 | systemMenu | message | "Conferir jogos" |
| 336 | src/app/main.cpp:4935 | drawTiles | drawText | tiles\[i\].title |
| 337 | src/app/main.cpp:4941 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 338 | src/app/main.cpp:4956 | drawScreenHeader | drawText | title |
| 339 | src/app/main.cpp:4957 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 340 | src/app/main.cpp:4962 | drawScreenHeader | drawText | "microSD" |
| 341 | src/app/main.cpp:4963 | drawScreenHeader | drawText | t |
| 342 | src/app/main.cpp:4977 | drawCoffeeButton | drawText | kCoffee.label |
| 343 | src/app/main.cpp:4980 | drawCoffeeButton | drawText | "Y" |
| 344 | src/app/main.cpp:5058 | tileScreen | drawText | g_hint |
| 345 | src/app/main.cpp:5106 | phoneWait | modal | "Parar o envio?" |
| 346 | src/app/main.cpp:5129 | phoneWait | drawWrapped | fXS |
| 347 | src/app/main.cpp:5131 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 348 | src/app/main.cpp:5132 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 349 | src/app/main.cpp:5133 | phoneWait | drawText | "ou digite no navegador:" |
| 350 | src/app/main.cpp:5135 | phoneWait | drawText | status.address |
| 351 | src/app/main.cpp:5136 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 352 | src/app/main.cpp:5137 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 353 | src/app/main.cpp:5139 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 354 | src/app/main.cpp:5143 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 355 | src/app/main.cpp:5151 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 356 | src/app/main.cpp:5152 | phoneWait | drawText | "Último: " + status.received.back() |
| 357 | src/app/main.cpp:5154 | phoneWait | drawText | "Esperando o celular..." |
| 358 | src/app/main.cpp:5157 | phoneWait | drawText | "B  Concluir" |
| 359 | src/app/main.cpp:5180 | addFromPhone | message | "Adicionar do celular" |
| 360 | src/app/main.cpp:5193 | addFromPhone | message | "Arquivos recebidos" |
| 361 | src/app/main.cpp:5197 | addFromPhone | modal | "Arquivos recebidos" |
| 362 | src/app/main.cpp:5206 | addLinkUrl | message | "Link inválido" |
| 363 | src/app/main.cpp:5210 | addLinkUrl | modal | "Esse link é de um jogo" |
| 364 | src/app/main.cpp:5231 | addFromLink | modal | "Por link da internet" |
| 365 | src/app/main.cpp:5271 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 366 | src/app/main.cpp:5274 | addFilesWizard | message | "Apagar do cartão" |
| 367 | src/app/main.cpp:5290 | themeSaved | message | "Tema aplicado" |
| 368 | src/app/main.cpp:5292 | themeSaved | message | "Tema aplicado" |
| 369 | src/app/main.cpp:5338 | themePicker | drawText | "Tema" |
| 370 | src/app/main.cpp:5339 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 371 | src/app/main.cpp:5356 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 372 | src/app/main.cpp:5357 | themePicker | drawText | "em uso" |
| 373 | src/app/main.cpp:5375 | languagePicker | modal | "Idioma" |
| 374 | src/app/main.cpp:5452 | welcomeTour | drawText | pages\[page\].title |
| 375 | src/app/main.cpp:5453 | welcomeTour | drawWrapped | fM |
| 376 | src/app/main.cpp:5457 | welcomeTour | drawText | "Pular" |
| 377 | src/app/main.cpp:5459 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 378 | src/app/main.cpp:5471 | settingsMenu | modal | "Configurações" |
| 379 | src/app/main.cpp:5508 | homeScreen | message | "Operação em andamento" |
| 380 | src/app/main.cpp:5512 | homeScreen | message | "Operação em andamento" |
| 381 | src/app/main.cpp:5536 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 382 | src/app/main.cpp:5620 | actionsMenu | modal | "Ações" |
| 383 | src/app/main.cpp:5623 | actionsMenu | modal | "Índice do microSD" |
| 384 | src/app/main.cpp:5639 | actionsMenu | message | "Seleção alterada" |
| 385 | src/app/main.cpp:5655 | actionsMenu | modal | "Compactar em ZIP" |
| 386 | src/app/main.cpp:5777 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 387 | src/app/main.cpp:5779 | initializeLocalUi | message | "Detalhes técnicos" |
| 388 | src/app/main.cpp:5913 | main | message | "Auxiliar nao iniciado" |
| 389 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 390 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 391 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 392 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 393 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 394 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 395 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 396 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 397 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 398 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 399 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 400 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 401 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 402 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 403 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 404 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 405 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 406 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 407 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 408 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 409 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 410 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 411 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 412 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 413 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 414 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 415 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 416 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 417 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 418 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 419 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 420 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 421 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 422 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 423 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 424 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 425 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 426 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 427 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 428 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 429 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 430 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 431 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 432 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 433 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 434 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 435 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 436 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 437 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 438 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 439 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 440 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 441 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 442 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 443 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 444 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 445 | src/ui/renderer.cpp:562 | drawWrapped | drawText | lines\[i\] |
| 446 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 447 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 448 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 449 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 450 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
