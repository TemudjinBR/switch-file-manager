# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:612 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:617 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:623 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:625 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:633 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:634 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:643 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:644 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:670 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:677 | drawPane | drawText | db |
| 11 | src/app/main.cpp:680 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:682 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:705 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:712 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:720 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:725 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:726 | drawMain | drawText | t |
| 18 | src/app/main.cpp:746 | drawMain | drawText | text |
| 19 | src/app/main.cpp:772 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:966 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:978 | message | modal | title |
| 22 | src/app/main.cpp:1004 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1123 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1125 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1219 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1240 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1286 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1305 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1310 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1406 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1428 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1432 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1440 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1463 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1468 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1473 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1475 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1504 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1505 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1507 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1509 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1512 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1513 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1516 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1520 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1525 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1536 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1540 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1546 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1575 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1579 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1582 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1583 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1585 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1587 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1591 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1593 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1604 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1606 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1618 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1657 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1814 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1819 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1828 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1831 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1839 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1862 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1873 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1875 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1881 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1901 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1904 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1913 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1916 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1923 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1927 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1930 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1952 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1959 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1964 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1990 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:1997 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:2000 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:2009 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:2018 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:2019 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2052 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2065 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2066 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2073 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2095 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2106 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2108 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2110 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2112 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2114 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2116 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2118 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2120 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2190 | doProperties | message | title |
| 101 | src/app/main.cpp:2192 | doProperties | message | title |
| 102 | src/app/main.cpp:2204 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2208 | doProperties | message | title |
| 104 | src/app/main.cpp:2213 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2220 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2226 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2230 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2234 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2237 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2245 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2263 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2268 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2272 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2290 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2297 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2312 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2378 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2382 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2384 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2409 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2410 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2415 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2418 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2421 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2432 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2445 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2448 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2449 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2451 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2453 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2467 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2469 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2471 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2473 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2487 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2495 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2509 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2513 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2539 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2549 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2554 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2556 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2558 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2561 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2563 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2574 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2590 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2591 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2596 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2600 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2602 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2603 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2608 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2619 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2627 | openCur | message | e.name |
| 156 | src/app/main.cpp:2629 | openCur | message | e.name |
| 157 | src/app/main.cpp:2676 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2689 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2699 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2715 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2720 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2724 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2773 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2780 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2787 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2789 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2794 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2816 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2819 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2822 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2827 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2829 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2838 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2853 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2858 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2864 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2870 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2876 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2880 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2888 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2901 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2907 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2914 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2933 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2940 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2944 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2949 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2967 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2993 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:3015 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3056 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3063 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3067 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3069 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3072 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3080 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3084 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3113 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3115 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3131 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3145 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3154 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3157 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3160 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3167 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3169 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3180 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3191 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3198 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3203 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3209 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3229 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3237 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3246 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3255 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3260 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3285 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3289 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3342 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3348 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3354 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3378 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3382 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3386 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3396 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3402 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3414 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3426 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3472 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3478 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3488 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3490 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3494 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3501 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3504 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3506 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3507 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3513 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3527 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3536 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3538 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3543 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3553 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3571 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3575 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3649 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3699 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3764 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3800 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3803 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3812 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3822 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3826 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3834 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3840 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3850 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3854 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3906 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3912 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3920 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3921 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3930 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3934 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3940 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3959 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3967 | pickGames | modal | title |
| 267 | src/app/main.cpp:3975 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3988 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3993 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3994 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3995 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:4020 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4065 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4096 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4105 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4148 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4152 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4166 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4180 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4183 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4184 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4236 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4239 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4257 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4262 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4288 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4333 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4336 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4364 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4367 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4392 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4398 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4401 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4414 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4415 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4422 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4438 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4441 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4444 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4448 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4493 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4501 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4502 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4508 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4515 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4534 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4544 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4549 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4580 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4587 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4589 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4595 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4598 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4623 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4631 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4641 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4644 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4651 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4654 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4667 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4673 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4686 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4701 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4728 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4737 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4754 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4760 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4766 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4769 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4774 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4835 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4847 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4856 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4890 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4896 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4925 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4934 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4941 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4952 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4979 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:5018 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5045 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5098 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5104 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5110 | drawTiles | drawText | tiles\[i\].badge |
| 346 | src/app/main.cpp:5126 | drawScreenHeader | drawText | title |
| 347 | src/app/main.cpp:5127 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 348 | src/app/main.cpp:5132 | drawScreenHeader | drawText | "microSD" |
| 349 | src/app/main.cpp:5133 | drawScreenHeader | drawText | t |
| 350 | src/app/main.cpp:5147 | drawCoffeeButton | drawText | kCoffee.label |
| 351 | src/app/main.cpp:5150 | drawCoffeeButton | drawText | "Y" |
| 352 | src/app/main.cpp:5228 | tileScreen | drawText | g_hint |
| 353 | src/app/main.cpp:5276 | phoneWait | modal | "Parar o envio?" |
| 354 | src/app/main.cpp:5299 | phoneWait | drawWrapped | fXS |
| 355 | src/app/main.cpp:5301 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 356 | src/app/main.cpp:5302 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 357 | src/app/main.cpp:5303 | phoneWait | drawText | "ou digite no navegador:" |
| 358 | src/app/main.cpp:5305 | phoneWait | drawText | status.address |
| 359 | src/app/main.cpp:5306 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 360 | src/app/main.cpp:5307 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 361 | src/app/main.cpp:5309 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 362 | src/app/main.cpp:5313 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 363 | src/app/main.cpp:5321 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 364 | src/app/main.cpp:5322 | phoneWait | drawText | "Último: " + status.received.back() |
| 365 | src/app/main.cpp:5324 | phoneWait | drawText | "Esperando o celular..." |
| 366 | src/app/main.cpp:5327 | phoneWait | drawText | "B  Concluir" |
| 367 | src/app/main.cpp:5350 | addFromPhone | message | "Adicionar do celular" |
| 368 | src/app/main.cpp:5363 | addFromPhone | message | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5367 | addFromPhone | modal | "Arquivos recebidos" |
| 370 | src/app/main.cpp:5376 | addLinkUrl | message | "Link inválido" |
| 371 | src/app/main.cpp:5380 | addLinkUrl | modal | "Esse link é de um jogo" |
| 372 | src/app/main.cpp:5401 | addFromLink | modal | "Por link da internet" |
| 373 | src/app/main.cpp:5427 | downloadTorrentMeta | message | "Espaço insuficiente" |
| 374 | src/app/main.cpp:5464 | downloadTorrentMeta | message | "Torrente" |
| 375 | src/app/main.cpp:5469 | downloadTorrentMeta | modal | "Torrente concluída" |
| 376 | src/app/main.cpp:5475 | downloadTorrentMeta | message | "Torrente concluída" |
| 377 | src/app/main.cpp:5488 | addFromTorrent | message | "Torrente inválida" |
| 378 | src/app/main.cpp:5499 | addFromTorrent | message | "Torrente inválida" |
| 379 | src/app/main.cpp:5508 | addFromTorrent | message | "Torrente inválida" |
| 380 | src/app/main.cpp:5552 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 381 | src/app/main.cpp:5555 | addFilesWizard | message | "Apagar do cartão" |
| 382 | src/app/main.cpp:5571 | themeSaved | message | "Tema aplicado" |
| 383 | src/app/main.cpp:5573 | themeSaved | message | "Tema aplicado" |
| 384 | src/app/main.cpp:5619 | themePicker | drawText | "Tema" |
| 385 | src/app/main.cpp:5620 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 386 | src/app/main.cpp:5637 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 387 | src/app/main.cpp:5638 | themePicker | drawText | "em uso" |
| 388 | src/app/main.cpp:5656 | languagePicker | modal | "Idioma" |
| 389 | src/app/main.cpp:5733 | welcomeTour | drawText | pages\[page\].title |
| 390 | src/app/main.cpp:5734 | welcomeTour | drawWrapped | fM |
| 391 | src/app/main.cpp:5738 | welcomeTour | drawText | "Pular" |
| 392 | src/app/main.cpp:5740 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 393 | src/app/main.cpp:5752 | settingsMenu | modal | "Configurações" |
| 394 | src/app/main.cpp:5845 | storeRefresh | message | "Loja de jogos" |
| 395 | src/app/main.cpp:5862 | storeDownload | message | "Torrente inválida" |
| 396 | src/app/main.cpp:5882 | storeScreen | drawText | "Atualizando catálogo…" |
| 397 | src/app/main.cpp:5992 | storeScreen | drawText | sfm::i18n::tr("O catálogo ainda não carregou.") |
| 398 | src/app/main.cpp:5993 | storeScreen | drawText | sfm::i18n::tr("Aperte + para atualizar o catálogo ou B para voltar.") |
| 399 | src/app/main.cpp:5996 | storeScreen | drawText | sfm::i18n::tr("Nenhum jogo com esses filtros.") |
| 400 | src/app/main.cpp:5997 | storeScreen | drawText | sfm::i18n::tr("Aperte + para ajustar os filtros ou B para voltar.") |
| 401 | src/app/main.cpp:6013 | storeScreen | drawText | g.title |
| 402 | src/app/main.cpp:6014 | storeScreen | drawText | meta |
| 403 | src/app/main.cpp:6020 | storeScreen | drawText | badge |
| 404 | src/app/main.cpp:6024 | storeScreen | drawText | "Página " + std::to_string(listSel / 8 + 1) + "/" + std::to_string(pages) |
| 405 | src/app/main.cpp:6073 | storeScreen | drawText | l |
| 406 | src/app/main.cpp:6115 | homeScreen | message | "Operação em andamento" |
| 407 | src/app/main.cpp:6119 | homeScreen | message | "Operação em andamento" |
| 408 | src/app/main.cpp:6143 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 409 | src/app/main.cpp:6181 | clipCopy | message | "Movimentação protegida" |
| 410 | src/app/main.cpp:6203 | clipPaste | message | "Colar" |
| 411 | src/app/main.cpp:6276 | actionsMenu | modal | "Ações" |
| 412 | src/app/main.cpp:6285 | actionsMenu | modal | "Índice do microSD" |
| 413 | src/app/main.cpp:6301 | actionsMenu | message | "Seleção alterada" |
| 414 | src/app/main.cpp:6317 | actionsMenu | modal | "Compactar em ZIP" |
| 415 | src/app/main.cpp:6442 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 416 | src/app/main.cpp:6444 | initializeLocalUi | message | "Detalhes técnicos" |
| 417 | src/app/main.cpp:6582 | main | message | "Atualização não iniciada" |
| 418 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 419 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 420 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 421 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 422 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 423 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 424 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 425 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 426 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 427 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 428 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 429 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 430 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 431 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 432 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 433 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 434 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 435 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 436 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 437 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 438 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 439 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 440 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 441 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 442 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 443 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 444 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 445 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 446 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 447 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 448 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 449 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 450 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 451 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 452 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 453 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 454 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 455 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 456 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 457 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 458 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 459 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 460 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 461 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 462 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 463 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 464 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 465 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 466 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 467 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 468 | src/ui/operation_panel.cpp:148 | OperationPanel::draw | drawText | text |
| 469 | src/ui/operation_panel.cpp:155 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 470 | src/ui/operation_panel.cpp:159 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 471 | src/ui/renderer.cpp:437 | drawIcon | drawText | "?" |
| 472 | src/ui/renderer.cpp:508 | drawKeyHint | drawText | key |
| 473 | src/ui/renderer.cpp:510 | drawKeyHint | drawText | label |
| 474 | src/ui/renderer.cpp:588 | drawWrapped | drawText | lines\[i\] |
| 475 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 476 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 477 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 478 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 479 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
