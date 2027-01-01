# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:616 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:621 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:627 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:629 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:637 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:638 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:647 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:648 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:674 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:681 | drawPane | drawText | db |
| 11 | src/app/main.cpp:684 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:686 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:709 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:716 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:724 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:729 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:730 | drawMain | drawText | t |
| 18 | src/app/main.cpp:750 | drawMain | drawText | text |
| 19 | src/app/main.cpp:776 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:970 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:982 | message | modal | title |
| 22 | src/app/main.cpp:1008 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1127 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1129 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1223 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1244 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1290 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1309 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1314 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1410 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1432 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1436 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1444 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1467 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1472 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1477 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1479 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1508 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1509 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1511 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1513 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1516 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1517 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1520 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1524 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1529 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1540 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1544 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1550 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1579 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1583 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1586 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1587 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1589 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1591 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1595 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1597 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1608 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1610 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1622 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1661 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1818 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1823 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1832 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1835 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1843 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1866 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1877 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1879 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1885 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1905 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1908 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1917 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1920 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1927 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1931 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1934 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1956 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1963 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1968 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1994 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:2001 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:2004 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:2013 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:2022 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:2023 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2056 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2069 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2070 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2077 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2099 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2110 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2112 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2114 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2116 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2118 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2120 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2122 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2124 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2194 | doProperties | message | title |
| 101 | src/app/main.cpp:2196 | doProperties | message | title |
| 102 | src/app/main.cpp:2208 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2212 | doProperties | message | title |
| 104 | src/app/main.cpp:2217 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2224 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2230 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2234 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2238 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2241 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2249 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2267 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2272 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2276 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2294 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2301 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2316 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2382 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2386 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2388 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2413 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2414 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2419 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2422 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2425 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2436 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2449 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2452 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2453 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2455 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2457 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2471 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2473 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2475 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2477 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2491 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2499 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2513 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2517 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2543 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2553 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2558 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2560 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2562 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2565 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2567 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2578 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2594 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2595 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2600 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2604 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2606 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2607 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2612 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2623 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2631 | openCur | message | e.name |
| 156 | src/app/main.cpp:2633 | openCur | message | e.name |
| 157 | src/app/main.cpp:2680 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2693 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2703 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2719 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2724 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2728 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2777 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2784 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2791 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2793 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2798 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2820 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2823 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2826 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2831 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2833 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2842 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2857 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2862 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2868 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2874 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2880 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2884 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2892 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2905 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2911 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2918 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2937 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2944 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2948 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2953 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2971 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2997 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:3019 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3060 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3067 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3071 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3073 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3076 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3084 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3088 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3117 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3119 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3135 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3149 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3158 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3161 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3164 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3171 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3173 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3184 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3195 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3202 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3207 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3213 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3233 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3241 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3250 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3259 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3264 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3289 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3293 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3346 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3352 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3358 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3382 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3386 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3390 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3400 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3406 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3418 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3430 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3476 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3482 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3492 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3494 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3498 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3505 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3508 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3510 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3511 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3517 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3531 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3540 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3542 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3547 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3557 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3575 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3579 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3653 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3703 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3768 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3804 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3807 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3816 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3826 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3830 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3838 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3844 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3854 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3858 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3910 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3916 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3924 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3925 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3934 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3938 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3944 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3963 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3971 | pickGames | modal | title |
| 267 | src/app/main.cpp:3979 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3992 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3997 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3998 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3999 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:4024 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4069 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4100 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4109 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4152 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4156 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4170 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4184 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4187 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4188 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4240 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4243 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4261 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4266 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4292 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4337 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4340 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4368 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4371 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4396 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4402 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4405 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4418 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4419 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4426 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4442 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4445 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4448 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4452 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4497 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4505 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4506 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4512 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4519 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4538 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4548 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4553 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4584 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4591 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4593 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4599 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4602 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4627 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4635 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4645 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4648 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4655 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4658 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4671 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4677 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4690 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4705 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4732 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4741 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4758 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4764 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4770 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4773 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4778 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4839 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4851 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4860 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4894 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4900 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4929 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4938 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4945 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4956 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4983 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:5022 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5049 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5102 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5108 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5114 | drawTiles | drawText | tiles\[i\].badge |
| 346 | src/app/main.cpp:5130 | drawScreenHeader | drawText | title |
| 347 | src/app/main.cpp:5131 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 348 | src/app/main.cpp:5136 | drawScreenHeader | drawText | "microSD" |
| 349 | src/app/main.cpp:5137 | drawScreenHeader | drawText | t |
| 350 | src/app/main.cpp:5151 | drawCoffeeButton | drawText | kCoffee.label |
| 351 | src/app/main.cpp:5154 | drawCoffeeButton | drawText | "Y" |
| 352 | src/app/main.cpp:5235 | tileScreen | drawText | g_hint |
| 353 | src/app/main.cpp:5283 | phoneWait | modal | "Parar o envio?" |
| 354 | src/app/main.cpp:5306 | phoneWait | drawWrapped | fXS |
| 355 | src/app/main.cpp:5308 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 356 | src/app/main.cpp:5309 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 357 | src/app/main.cpp:5310 | phoneWait | drawText | "ou digite no navegador:" |
| 358 | src/app/main.cpp:5312 | phoneWait | drawText | status.address |
| 359 | src/app/main.cpp:5313 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 360 | src/app/main.cpp:5314 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 361 | src/app/main.cpp:5316 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 362 | src/app/main.cpp:5320 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 363 | src/app/main.cpp:5328 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 364 | src/app/main.cpp:5329 | phoneWait | drawText | "Último: " + status.received.back() |
| 365 | src/app/main.cpp:5331 | phoneWait | drawText | "Esperando o celular..." |
| 366 | src/app/main.cpp:5334 | phoneWait | drawText | "B  Concluir" |
| 367 | src/app/main.cpp:5357 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5370 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5374 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5383 | addLinkUrl | message | "Link inválido" |
| 371 | src/app/main.cpp:5387 | addLinkUrl | modal | "Esse link é de um jogo" |
| 372 | src/app/main.cpp:5408 | addFromLink | modal | "Por link da internet" |
| 373 | src/app/main.cpp:5434 | downloadTorrentMeta | message | "Espaço insuficiente" |
| 374 | src/app/main.cpp:5471 | downloadTorrentMeta | message | "Torrente" |
| 375 | src/app/main.cpp:5476 | downloadTorrentMeta | modal | "Torrente concluída" |
| 376 | src/app/main.cpp:5482 | downloadTorrentMeta | message | "Torrente concluída" |
| 377 | src/app/main.cpp:5495 | addFromTorrent | message | "Torrente inválida" |
| 378 | src/app/main.cpp:5506 | addFromTorrent | message | "Torrente inválida" |
| 379 | src/app/main.cpp:5515 | addFromTorrent | message | "Torrente inválida" |
| 380 | src/app/main.cpp:5559 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 381 | src/app/main.cpp:5562 | addFilesWizard | message | "Apagar do cartão" |
| 382 | src/app/main.cpp:5578 | themeSaved | message | "Tema aplicado" |
| 383 | src/app/main.cpp:5580 | themeSaved | message | "Tema aplicado" |
| 384 | src/app/main.cpp:5626 | themePicker | drawText | "Tema" |
| 385 | src/app/main.cpp:5627 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 386 | src/app/main.cpp:5644 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 387 | src/app/main.cpp:5645 | themePicker | drawText | "em uso" |
| 388 | src/app/main.cpp:5663 | languagePicker | modal | "Idioma" |
| 389 | src/app/main.cpp:5740 | welcomeTour | drawText | pages\[page\].title |
| 390 | src/app/main.cpp:5741 | welcomeTour | drawWrapped | fM |
| 391 | src/app/main.cpp:5745 | welcomeTour | drawText | "Pular" |
| 392 | src/app/main.cpp:5747 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 393 | src/app/main.cpp:5759 | settingsMenu | modal | "Configurações" |
| 394 | src/app/main.cpp:6034 | storeOpenFlow | message | "Loja de jogos" |
| 395 | src/app/main.cpp:6125 | storeDownload | message | "Torrente inválida" |
| 396 | src/app/main.cpp:6144 | storeScreen | drawText | "Carregando catálogo…" |
| 397 | src/app/main.cpp:6324 | storeScreen | message | "Detalhe indisponível" |
| 398 | src/app/main.cpp:6422 | storeScreen | drawText | "Nenhum jogo com esses filtros." |
| 399 | src/app/main.cpp:6423 | storeScreen | drawText | "Aperte + para ajustar os filtros ou B para voltar." |
| 400 | src/app/main.cpp:6447 | storeScreen | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 401 | src/app/main.cpp:6451 | storeScreen | drawText | "Página " + std::to_string(sel / perPage + 1) + "/" + std::to_string(pages) +                          " · " + kStoreSorts\[g_storeSortIdx\].label |
| 402 | src/app/main.cpp:6491 | storeScreen | drawText | l |
| 403 | src/app/main.cpp:6531 | storeScreen | drawText | piece |
| 404 | src/app/main.cpp:6595 | homeScreen | message | "Operação em andamento" |
| 405 | src/app/main.cpp:6599 | homeScreen | message | "Operação em andamento" |
| 406 | src/app/main.cpp:6623 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 407 | src/app/main.cpp:6661 | clipCopy | message | "Movimentação protegida" |
| 408 | src/app/main.cpp:6683 | clipPaste | message | "Colar" |
| 409 | src/app/main.cpp:6756 | actionsMenu | modal | "Ações" |
| 410 | src/app/main.cpp:6765 | actionsMenu | modal | "Índice do microSD" |
| 411 | src/app/main.cpp:6781 | actionsMenu | message | "Seleção alterada" |
| 412 | src/app/main.cpp:6797 | actionsMenu | modal | "Compactar em ZIP" |
| 413 | src/app/main.cpp:6922 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 414 | src/app/main.cpp:6924 | initializeLocalUi | message | "Detalhes técnicos" |
| 415 | src/app/main.cpp:7062 | main | message | "Atualização não iniciada" |
| 416 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 417 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 418 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 419 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 420 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 421 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 422 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 423 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 424 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 425 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 426 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 427 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 428 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 429 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 430 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 431 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 432 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 433 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 434 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 435 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 436 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 437 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 438 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 439 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 440 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 441 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 442 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 443 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 444 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 445 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 446 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 447 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 448 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 449 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 450 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 451 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 452 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 453 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 454 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 455 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 456 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 457 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 458 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 459 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 460 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 461 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 462 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 463 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 464 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 465 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 466 | src/ui/operation_panel.cpp:148 | OperationPanel::draw | drawText | text |
| 467 | src/ui/operation_panel.cpp:155 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 468 | src/ui/operation_panel.cpp:159 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 469 | src/ui/renderer.cpp:460 | drawIcon | drawText | "?" |
| 470 | src/ui/renderer.cpp:531 | drawKeyHint | drawText | key |
| 471 | src/ui/renderer.cpp:533 | drawKeyHint | drawText | label |
| 472 | src/ui/renderer.cpp:611 | drawWrapped | drawText | lines\[i\] |
| 473 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 474 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 475 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 476 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 477 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
