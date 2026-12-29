# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:604 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:609 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:615 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:617 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:625 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:626 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:635 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:636 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:662 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:669 | drawPane | drawText | db |
| 11 | src/app/main.cpp:672 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:674 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:697 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:704 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:709 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:714 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:715 | drawMain | drawText | t |
| 18 | src/app/main.cpp:735 | drawMain | drawText | text |
| 19 | src/app/main.cpp:760 | drawMain | drawText | line |
| 20 | src/app/main.cpp:954 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:966 | message | modal | title |
| 22 | src/app/main.cpp:992 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1170 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:1191 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1237 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1256 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1261 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1357 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1378 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1382 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1390 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1413 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1418 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1423 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1425 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1454 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1455 | ensureDriveLoginSimple | drawWrapped | fM |
| 38 | src/app/main.cpp:1457 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1459 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1462 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1463 | ensureDriveLoginSimple | drawWrapped | fS |
| 42 | src/app/main.cpp:1466 | ensureDriveLoginSimple | drawWrapped | fS |
| 43 | src/app/main.cpp:1470 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1475 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1486 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1490 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1496 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1525 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1529 | addPickedFiles | drawWrapped | fM |
| 50 | src/app/main.cpp:1532 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1533 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1535 | addPickedFiles | drawWrapped | fS |
| 53 | src/app/main.cpp:1537 | addPickedFiles | drawWrapped | fS |
| 54 | src/app/main.cpp:1541 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 55 | src/app/main.cpp:1543 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1554 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1556 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1568 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1607 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1761 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 61 | src/app/main.cpp:1766 | askArchivePassword | modal | "Senha incorreta" |
| 62 | src/app/main.cpp:1775 | doExtractZip | message | "ZIP" |
| 63 | src/app/main.cpp:1778 | doExtractZip | message | "Espaço insuficiente" |
| 64 | src/app/main.cpp:1786 | doExtractZip | modal | "ZIP com senha" |
| 65 | src/app/main.cpp:1809 | doExtractZip | drawProgressOverlay |  |
| 66 | src/app/main.cpp:1820 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 67 | src/app/main.cpp:1822 | doExtractZip | message | "Concluído" |
| 68 | src/app/main.cpp:1828 | doCompressZip | message | "ZIP" |
| 69 | src/app/main.cpp:1848 | doCompressZip | message | "Cancelado" |
| 70 | src/app/main.cpp:1851 | doCompressZip | message | "Erro ao compactar" |
| 71 | src/app/main.cpp:1860 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 72 | src/app/main.cpp:1863 | open7z | modal | "7z com senha" |
| 73 | src/app/main.cpp:1870 | open7z | message | "7z" |
| 74 | src/app/main.cpp:1874 | open7z | message | "7z" |
| 75 | src/app/main.cpp:1877 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1889 | doExtract7z | message | "Espaço insuficiente" |
| 77 | src/app/main.cpp:1896 | doExtract7z | modal | "7z com senha" |
| 78 | src/app/main.cpp:1901 | doExtract7z | message | "7z" |
| 79 | src/app/main.cpp:1921 | doExtract7z | drawProgressOverlay |  |
| 80 | src/app/main.cpp:1928 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 81 | src/app/main.cpp:1931 | doExtract7z | message | "Concluído" |
| 82 | src/app/main.cpp:1940 | show7zInfo | message | baseName(path) |
| 83 | src/app/main.cpp:1949 | showZipInfo | message | "ZIP" |
| 84 | src/app/main.cpp:1950 | showZipInfo | message | baseName(zipPath) |
| 85 | src/app/main.cpp:1983 | openLocalRar | message | "RAR" |
| 86 | src/app/main.cpp:1996 | openLocalRar | modal | "Arquivo RAR" |
| 87 | src/app/main.cpp:1997 | openLocalRar | modal | "Arquivo RAR" |
| 88 | src/app/main.cpp:2004 | openLocalRar | message | "RAR" |
| 89 | src/app/main.cpp:2026 | openLocalRar | drawProgressOverlay |  |
| 90 | src/app/main.cpp:2037 | openLocalRar | message | "Extração concluída" |
| 91 | src/app/main.cpp:2039 | openLocalRar | message | "Cancelado" |
| 92 | src/app/main.cpp:2041 | openLocalRar | message | "Senha não aceita" |
| 93 | src/app/main.cpp:2043 | openLocalRar | message | "RAR não compatível" |
| 94 | src/app/main.cpp:2045 | openLocalRar | message | "Falta uma parte" |
| 95 | src/app/main.cpp:2047 | openLocalRar | message | "Destino já existe" |
| 96 | src/app/main.cpp:2049 | openLocalRar | message | "Erro ao gravar" |
| 97 | src/app/main.cpp:2051 | openLocalRar | message | "Erro ao extrair" |
| 98 | src/app/main.cpp:2121 | doProperties | message | title |
| 99 | src/app/main.cpp:2123 | doProperties | message | title |
| 100 | src/app/main.cpp:2135 | doProperties | message | "Cálculo não concluído" |
| 101 | src/app/main.cpp:2139 | doProperties | message | title |
| 102 | src/app/main.cpp:2144 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 103 | src/app/main.cpp:2151 | doSpaceAnalyzer | message | "Índice não concluído" |
| 104 | src/app/main.cpp:2157 | doSpaceAnalyzer | message | "Análise não concluída" |
| 105 | src/app/main.cpp:2161 | doSpaceAnalyzer | message | "Análise não concluída" |
| 106 | src/app/main.cpp:2165 | doSpaceAnalyzer | message | "Erro" |
| 107 | src/app/main.cpp:2168 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 108 | src/app/main.cpp:2176 | std::sort | modal | "Maiores itens" |
| 109 | src/app/main.cpp:2194 | doCopyMove | message | "Aviso" |
| 110 | src/app/main.cpp:2199 | doCopyMove | message | "Movimentação protegida" |
| 111 | src/app/main.cpp:2203 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2221 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 113 | src/app/main.cpp:2228 | doCopyMove | message | "Google Drive" |
| 114 | src/app/main.cpp:2243 | doCopyMove | message | "Cancelado" |
| 115 | src/app/main.cpp:2309 | doCopyMove | message | "Cancelado" |
| 116 | src/app/main.cpp:2313 | doCopyMove | message | "Atenção" |
| 117 | src/app/main.cpp:2315 | doCopyMove | message | "Concluído" |
| 118 | src/app/main.cpp:2340 | doDelete | modal | "Apagar" |
| 119 | src/app/main.cpp:2341 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 120 | src/app/main.cpp:2346 | doDelete | message | "Atenção" |
| 121 | src/app/main.cpp:2349 | doDelete | modal | "Apagar" |
| 122 | src/app/main.cpp:2352 | doDelete | modal | "Pasta importante" |
| 123 | src/app/main.cpp:2363 | doDelete | message | "Exclusão incompleta" |
| 124 | src/app/main.cpp:2376 | doRename | message | "Nome inválido" |
| 125 | src/app/main.cpp:2379 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 126 | src/app/main.cpp:2380 | doRename | message | "Erro" |
| 127 | src/app/main.cpp:2382 | doRename | message | "Já existe" |
| 128 | src/app/main.cpp:2384 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2398 | doMkdir | message | "Nome inválido" |
| 130 | src/app/main.cpp:2400 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 131 | src/app/main.cpp:2402 | doMkdir | message | "Erro" |
| 132 | src/app/main.cpp:2404 | doMkdir | message | "Erro" |
| 133 | src/app/main.cpp:2418 | launchNro | message | "Não disponível" |
| 134 | src/app/main.cpp:2426 | launchNro | message | "Não foi possível abrir" |
| 135 | src/app/main.cpp:2440 | installNroFromSd | message | "Nome inválido" |
| 136 | src/app/main.cpp:2444 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 137 | src/app/main.cpp:2470 | installNroFromSd | drawProgressOverlay |  |
| 138 | src/app/main.cpp:2480 | installNroFromSd | message | "Homebrew instalado" |
| 139 | src/app/main.cpp:2485 | installNroFromSd | message | "Instalação cancelada" |
| 140 | src/app/main.cpp:2487 | installNroFromSd | message | "Nome em uso" |
| 141 | src/app/main.cpp:2489 | installNroFromSd | message | "NRO inválido" |
| 142 | src/app/main.cpp:2492 | installNroFromSd | message | "Falha de leitura" |
| 143 | src/app/main.cpp:2494 | installNroFromSd | message | "Não foi possível instalar" |
| 144 | src/app/main.cpp:2505 | openCur | message | "Limite da navegação" |
| 145 | src/app/main.cpp:2521 | openCur | modal | "Arquivo ZIP" |
| 146 | src/app/main.cpp:2522 | openCur | modal | "Arquivo ZIP" |
| 147 | src/app/main.cpp:2527 | openCur | message | "ZIP" |
| 148 | src/app/main.cpp:2531 | openCur | modal | "Arquivo 7z" |
| 149 | src/app/main.cpp:2532 | openCur | modal | "Arquivo 7z" |
| 150 | src/app/main.cpp:2537 | openCur | message | "7z" |
| 151 | src/app/main.cpp:2548 | openCur | modal | "Homebrew (.nro)" |
| 152 | src/app/main.cpp:2556 | openCur | message | e.name |
| 153 | src/app/main.cpp:2558 | openCur | message | e.name |
| 154 | src/app/main.cpp:2605 | openFreshDrivePanel | message | "Google Drive" |
| 155 | src/app/main.cpp:2618 | logoutAll | message | "Google Drive" |
| 156 | src/app/main.cpp:2628 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 157 | src/app/main.cpp:2644 | removePickedFlow | message | "Tirar do aplicativo" |
| 158 | src/app/main.cpp:2649 | removePickedFlow | modal | "Tirar do aplicativo" |
| 159 | src/app/main.cpp:2653 | removePickedFlow | message | "Google Drive" |
| 160 | src/app/main.cpp:2702 | cloudMenu | modal | "Google Drive e conta" |
| 161 | src/app/main.cpp:2709 | cloudMenu | message | "Conta preservada" |
| 162 | src/app/main.cpp:2716 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 163 | src/app/main.cpp:2718 | cloudMenu | message | "Google Drive" |
| 164 | src/app/main.cpp:2723 | cloudMenu | modal | "Conectar" |
| 165 | src/app/main.cpp:2745 | cloudMenu | message | "Google Drive" |
| 166 | src/app/main.cpp:2748 | cloudMenu | modal | "Desconectar conta" |
| 167 | src/app/main.cpp:2751 | cloudMenu | modal | "Trocar de conta" |
| 168 | src/app/main.cpp:2756 | cloudMenu | modal | "Esquecer esta conta" |
| 169 | src/app/main.cpp:2758 | cloudMenu | message | "Google Drive" |
| 170 | src/app/main.cpp:2767 | goToPath | message | "Pasta não encontrada" |
| 171 | src/app/main.cpp:2782 | clearFavorites | modal | "Limpar favoritos" |
| 172 | src/app/main.cpp:2787 | clearFavorites | message | "Favoritos preservados" |
| 173 | src/app/main.cpp:2793 | clearFavorites | message | "Favoritos preservados" |
| 174 | src/app/main.cpp:2799 | clearFavorites | message | "Favoritos" |
| 175 | src/app/main.cpp:2805 | favoritesList | message | "Favoritos" |
| 176 | src/app/main.cpp:2809 | favoritesList | modal | "Favoritos" |
| 177 | src/app/main.cpp:2817 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 178 | src/app/main.cpp:2830 | historyList | message | "Pastas recentes" |
| 179 | src/app/main.cpp:2836 | historyList | modal | "Pastas recentes" |
| 180 | src/app/main.cpp:2843 | historyList | modal | "Limpar o histórico" |
| 181 | src/app/main.cpp:2862 | favMenu | modal | "Favoritos e histórico" |
| 182 | src/app/main.cpp:2869 | favMenu | message | "Favoritos" |
| 183 | src/app/main.cpp:2873 | favMenu | message | "Favoritos" |
| 184 | src/app/main.cpp:2878 | favMenu | message | "Favoritos" |
| 185 | src/app/main.cpp:2896 | sortMenu | modal | "Ordenar e buscar" |
| 186 | src/app/main.cpp:2922 | sortMenu | message | "Diagnóstico de tamanhos" |
| 187 | src/app/main.cpp:2944 | selectionMenu | modal | "Opções de seleção" |
| 188 | src/app/main.cpp:2985 | enqueueTransfer | message | "Fila local" |
| 189 | src/app/main.cpp:2992 | enqueueTransfer | message | "Fila local" |
| 190 | src/app/main.cpp:2996 | enqueueTransfer | message | "Fila" |
| 191 | src/app/main.cpp:2998 | enqueueTransfer | message | "Fila" |
| 192 | src/app/main.cpp:3001 | enqueueTransfer | message | "Fila cheia" |
| 193 | src/app/main.cpp:3009 | enqueueTransfer | message | "Adicionado à fila" |
| 194 | src/app/main.cpp:3013 | runTransferQueue | message | "Fila vazia" |
| 195 | src/app/main.cpp:3042 | runTransferQueue | message | "Fila interrompida" |
| 196 | src/app/main.cpp:3044 | runTransferQueue | message | "Fila concluída" |
| 197 | src/app/main.cpp:3054 | transferQueueMenu | modal | "Fila de transferências" |
| 198 | src/app/main.cpp:3068 | transferQueueMenu | message | "Fila vazia" |
| 199 | src/app/main.cpp:3077 | transferQueueMenu | modal | "Tarefas pendentes" |
| 200 | src/app/main.cpp:3080 | transferQueueMenu | modal | "Limpar fila" |
| 201 | src/app/main.cpp:3083 | transferQueueMenu | message | "Fila limpa" |
| 202 | src/app/main.cpp:3090 | networkDiagnostic | message | "Diagnóstico de rede" |
| 203 | src/app/main.cpp:3092 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 204 | src/app/main.cpp:3103 | wifiMenu | modal | "Servidor FTP" |
| 205 | src/app/main.cpp:3114 | wifiMenu | modal | "Autorizar FTP" |
| 206 | src/app/main.cpp:3121 | wifiMenu | message | "FTP indisponível" |
| 207 | src/app/main.cpp:3126 | wifiMenu | modal | "Servidor FTP ativo" |
| 208 | src/app/main.cpp:3132 | wifiMenu | modal | "Parar servidor FTP" |
| 209 | src/app/main.cpp:3152 | downloadsMenu | message | "Downloads do Drive" |
| 210 | src/app/main.cpp:3160 | downloadsMenu | message | "Downloads do Drive" |
| 211 | src/app/main.cpp:3169 | downloadsMenu | modal | "Downloads do Drive" |
| 212 | src/app/main.cpp:3178 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 213 | src/app/main.cpp:3183 | downloadsMenu | modal | "Download do Google Drive" |
| 214 | src/app/main.cpp:3208 | downloadsMenu | message | "Downloads do Drive" |
| 215 | src/app/main.cpp:3212 | downloadsMenu | message | "Downloads do Drive" |
| 216 | src/app/main.cpp:3265 | logsMenu | modal | "Migração e logs" |
| 217 | src/app/main.cpp:3271 | logsMenu | message | "Detalhes técnicos" |
| 218 | src/app/main.cpp:3277 | logsMenu | message | "Verificação adiada" |
| 219 | src/app/main.cpp:3301 | logsMenu | message | "Verificação da migração" |
| 220 | src/app/main.cpp:3305 | executablePath | message | "Caminho do NRO em execução" |
| 221 | src/app/main.cpp:3309 | buildMenu | modal | "Versão e diagnósticos" |
| 222 | src/app/main.cpp:3319 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 223 | src/app/main.cpp:3325 | buildMenu | message | "Cópias do aplicativo" |
| 224 | src/app/main.cpp:3337 | buildMenu | modal | "Cópias do aplicativo" |
| 225 | src/app/main.cpp:3349 | buildMenu | message | "Metadados da cópia" |
| 226 | src/app/main.cpp:3395 | performUpdateAction | message | "Consulta não executada" |
| 227 | src/app/main.cpp:3401 | performUpdateAction | modal | "Verificar atualizações" |
| 228 | src/app/main.cpp:3411 | performUpdateAction | message | "Notas da versão" |
| 229 | src/app/main.cpp:3413 | performUpdateAction | modal | "Baixar atualização" |
| 230 | src/app/main.cpp:3417 | performUpdateAction | message | "Atualizações" |
| 231 | src/app/main.cpp:3424 | performUpdateAction | message | "Instalação bloqueada" |
| 232 | src/app/main.cpp:3427 | performUpdateAction | message | "Atualizações" |
| 233 | src/app/main.cpp:3429 | performUpdateAction | message | "Canal diferente" |
| 234 | src/app/main.cpp:3430 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 235 | src/app/main.cpp:3437 | performUpdateAction | message | "Auxiliar inválido" |
| 236 | src/app/main.cpp:3451 | performUpdateAction | message | "Rollback" |
| 237 | src/app/main.cpp:3460 | performUpdateAction | message | "Atualizações" |
| 238 | src/app/main.cpp:3462 | performUpdateAction | modal | "Canal de atualização" |
| 239 | src/app/main.cpp:3468 | performUpdateAction | message | "Atualizações" |
| 240 | src/app/main.cpp:3478 | updatesMenu | modal | "Atualizações" |
| 241 | src/app/main.cpp:3496 | updatesMenu | message | "Informações técnicas" |
| 242 | src/app/main.cpp:3500 | updatesMenu | modal | "Download e instalação" |
| 243 | src/app/main.cpp:3574 | installJobs | modal | "Instalar jogo" |
| 244 | src/app/main.cpp:3624 | installJobs | modal | "Assinatura não confere" |
| 245 | src/app/main.cpp:3689 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 246 | src/app/main.cpp:3725 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 247 | src/app/main.cpp:3728 | downloadLinkToCard | message | "Link não aceito" |
| 248 | src/app/main.cpp:3737 | downloadLinkToCard | message | "Arquivo já existe" |
| 249 | src/app/main.cpp:3747 | downloadLinkToCard | message | "Download diferente" |
| 250 | src/app/main.cpp:3751 | downloadLinkToCard | modal | "Continuar download" |
| 251 | src/app/main.cpp:3759 | downloadLinkToCard | message | "Espaço insuficiente" |
| 252 | src/app/main.cpp:3765 | downloadLinkToCard | message | "Erro" |
| 253 | src/app/main.cpp:3775 | downloadLinkToCard | message | "Erro" |
| 254 | src/app/main.cpp:3779 | downloadLinkToCard | message | "Erro" |
| 255 | src/app/main.cpp:3831 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3837 | downloadLinkToCard | message | "Download concluído" |
| 257 | src/app/main.cpp:3845 | downloadLinkToCard | message | "Download pausado" |
| 258 | src/app/main.cpp:3846 | downloadLinkToCard | message | "Download interrompido" |
| 259 | src/app/main.cpp:3855 | installFromLink | message | "Link inválido" |
| 260 | src/app/main.cpp:3859 | installFromLink | modal | "Instalar jogo por link" |
| 261 | src/app/main.cpp:3865 | installFromLink | message | "Só baixar" |
| 262 | src/app/main.cpp:3884 | installWait | showBusy | {title, status, ""} |
| 263 | src/app/main.cpp:3892 | pickGames | modal | title |
| 264 | src/app/main.cpp:3900 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 265 | src/app/main.cpp:3913 | installFromLocalNetwork | message | "Rede local" |
| 266 | src/app/main.cpp:3918 | installFromLocalNetwork | message | "Endereço inválido" |
| 267 | src/app/main.cpp:3919 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 268 | src/app/main.cpp:3920 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3945 | installFromUsbCable | message | "Cabo USB" |
| 270 | src/app/main.cpp:3990 | queueJobs | message | "Fila de instalação" |
| 271 | src/app/main.cpp:4021 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 272 | src/app/main.cpp:4030 | installOrQueue | modal | "Instalar jogo" |
| 273 | src/app/main.cpp:4073 | installQueueMenu | modal | "Fila de instalação" |
| 274 | src/app/main.cpp:4077 | installQueueMenu | modal | "Esvaziar a fila" |
| 275 | src/app/main.cpp:4091 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 276 | src/app/main.cpp:4105 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 277 | src/app/main.cpp:4108 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 278 | src/app/main.cpp:4109 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 279 | src/app/main.cpp:4161 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4164 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 281 | src/app/main.cpp:4182 | installFromUsbDrive | message | "HD ou pendrive" |
| 282 | src/app/main.cpp:4187 | installFromUsbDrive | modal | "HD ou pendrive" |
| 283 | src/app/main.cpp:4213 | installFromUsbDrive | modal | drives\[which\].label |
| 284 | src/app/main.cpp:4258 | installFromPhoneBrowser | message | "Navegador do celular" |
| 285 | src/app/main.cpp:4261 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 286 | src/app/main.cpp:4289 | moveInstalledGame | message | "Mover jogo" |
| 287 | src/app/main.cpp:4292 | moveInstalledGame | modal | "Mover jogo" |
| 288 | src/app/main.cpp:4317 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 289 | src/app/main.cpp:4323 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 290 | src/app/main.cpp:4326 | installedGamesMenu | message | "Jogos instalados" |
| 291 | src/app/main.cpp:4339 | std::sort | message | "Jogos instalados" |
| 292 | src/app/main.cpp:4340 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 293 | src/app/main.cpp:4347 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 294 | src/app/main.cpp:4363 | std::sort | modal | "Jogo instalado" |
| 295 | src/app/main.cpp:4366 | std::sort | modal | "Desinstalar jogo" |
| 296 | src/app/main.cpp:4369 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 297 | src/app/main.cpp:4373 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 298 | src/app/main.cpp:4418 | backupSaveToCard | message | "Backup do save" |
| 299 | src/app/main.cpp:4426 | backupSaveToCard | message | "Backup do save" |
| 300 | src/app/main.cpp:4427 | backupSaveToCard | message | "Backup do save" |
| 301 | src/app/main.cpp:4433 | restoreSaveFrom | modal | "Restaurar save" |
| 302 | src/app/main.cpp:4440 | restoreSaveFrom | message | "Restaurar save" |
| 303 | src/app/main.cpp:4459 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 304 | src/app/main.cpp:4469 | driveSavesFolder | message | "Google Drive" |
| 305 | src/app/main.cpp:4474 | driveSavesFolder | message | "Google Drive" |
| 306 | src/app/main.cpp:4505 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 307 | src/app/main.cpp:4512 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 308 | src/app/main.cpp:4514 | restoreFromDrive | message | "Google Drive" |
| 309 | src/app/main.cpp:4520 | std::sort | message | "Saves no Google Drive" |
| 310 | src/app/main.cpp:4523 | std::sort | modal | "Restaurar do Google Drive" |
| 311 | src/app/main.cpp:4548 | std::sort | message | "Google Drive" |
| 312 | src/app/main.cpp:4556 | saveActions | modal | "Save: " + gameName |
| 313 | src/app/main.cpp:4566 | saveActions | message | "Restaurar save" |
| 314 | src/app/main.cpp:4569 | saveActions | modal | "Restaurar do cartão" |
| 315 | src/app/main.cpp:4576 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 316 | src/app/main.cpp:4579 | savesMenuFiltered | message | "Saves" |
| 317 | src/app/main.cpp:4592 | std::sort | message | "Saves" |
| 318 | src/app/main.cpp:4598 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 319 | src/app/main.cpp:4611 | installMenu | modal | "Instalar jogos" |
| 320 | src/app/main.cpp:4626 | installMenu | message | "Atualizações e DLCs" |
| 321 | src/app/main.cpp:4653 | queueSelectedGames | message | "Fila de instalação" |
| 322 | src/app/main.cpp:4662 | installSelectedGames | message | "Instalar jogo" |
| 323 | src/app/main.cpp:4679 | extractSelectedZips | message | "ZIP" |
| 324 | src/app/main.cpp:4685 | extractSelectedZips | message | "ZIP" |
| 325 | src/app/main.cpp:4691 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 326 | src/app/main.cpp:4694 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 327 | src/app/main.cpp:4699 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4760 | ~Reset | modal | "Durante a operação" |
| 329 | src/app/main.cpp:4772 | ~Reset | message | "Operação em andamento" |
| 330 | src/app/main.cpp:4781 | ~Reset | message | "Operação em andamento" |
| 331 | src/app/main.cpp:4814 | freeSpaceMenu | modal | "Liberar espaço" |
| 332 | src/app/main.cpp:4820 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 333 | src/app/main.cpp:4827 | freeSpaceMenu | message | "Liberar espaço" |
| 334 | src/app/main.cpp:4837 | freeSpaceMenu | message | "Restos" |
| 335 | src/app/main.cpp:4846 | freeSpaceMenu | modal | "Apagar os restos?" |
| 336 | src/app/main.cpp:4853 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 337 | src/app/main.cpp:4864 | freeSpaceMenu | message | "Liberar espaço" |
| 338 | src/app/main.cpp:4888 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 339 | src/app/main.cpp:4927 | systemMenu | modal | "Sistema" |
| 340 | src/app/main.cpp:4954 | systemMenu | message | "Conferir jogos" |
| 341 | src/app/main.cpp:5005 | drawTiles | drawText | tiles\[i\].title |
| 342 | src/app/main.cpp:5011 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 343 | src/app/main.cpp:5026 | drawScreenHeader | drawText | title |
| 344 | src/app/main.cpp:5027 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 345 | src/app/main.cpp:5032 | drawScreenHeader | drawText | "microSD" |
| 346 | src/app/main.cpp:5033 | drawScreenHeader | drawText | t |
| 347 | src/app/main.cpp:5047 | drawCoffeeButton | drawText | kCoffee.label |
| 348 | src/app/main.cpp:5050 | drawCoffeeButton | drawText | "Y" |
| 349 | src/app/main.cpp:5128 | tileScreen | drawText | g_hint |
| 350 | src/app/main.cpp:5176 | phoneWait | modal | "Parar o envio?" |
| 351 | src/app/main.cpp:5199 | phoneWait | drawWrapped | fXS |
| 352 | src/app/main.cpp:5201 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 353 | src/app/main.cpp:5202 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 354 | src/app/main.cpp:5203 | phoneWait | drawText | "ou digite no navegador:" |
| 355 | src/app/main.cpp:5205 | phoneWait | drawText | status.address |
| 356 | src/app/main.cpp:5206 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 357 | src/app/main.cpp:5207 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 358 | src/app/main.cpp:5209 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 359 | src/app/main.cpp:5213 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 360 | src/app/main.cpp:5221 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 361 | src/app/main.cpp:5222 | phoneWait | drawText | "Último: " + status.received.back() |
| 362 | src/app/main.cpp:5224 | phoneWait | drawText | "Esperando o celular..." |
| 363 | src/app/main.cpp:5227 | phoneWait | drawText | "B  Concluir" |
| 364 | src/app/main.cpp:5250 | addFromPhone | message | "Adicionar do celular" |
| 365 | src/app/main.cpp:5263 | addFromPhone | message | "Arquivos recebidos" |
| 366 | src/app/main.cpp:5267 | addFromPhone | modal | "Arquivos recebidos" |
| 367 | src/app/main.cpp:5276 | addLinkUrl | message | "Link inválido" |
| 368 | src/app/main.cpp:5280 | addLinkUrl | modal | "Esse link é de um jogo" |
| 369 | src/app/main.cpp:5301 | addFromLink | modal | "Por link da internet" |
| 370 | src/app/main.cpp:5341 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 371 | src/app/main.cpp:5344 | addFilesWizard | message | "Apagar do cartão" |
| 372 | src/app/main.cpp:5360 | themeSaved | message | "Tema aplicado" |
| 373 | src/app/main.cpp:5362 | themeSaved | message | "Tema aplicado" |
| 374 | src/app/main.cpp:5408 | themePicker | drawText | "Tema" |
| 375 | src/app/main.cpp:5409 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 376 | src/app/main.cpp:5426 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 377 | src/app/main.cpp:5427 | themePicker | drawText | "em uso" |
| 378 | src/app/main.cpp:5445 | languagePicker | modal | "Idioma" |
| 379 | src/app/main.cpp:5522 | welcomeTour | drawText | pages\[page\].title |
| 380 | src/app/main.cpp:5523 | welcomeTour | drawWrapped | fM |
| 381 | src/app/main.cpp:5527 | welcomeTour | drawText | "Pular" |
| 382 | src/app/main.cpp:5529 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 383 | src/app/main.cpp:5541 | settingsMenu | modal | "Configurações" |
| 384 | src/app/main.cpp:5595 | homeScreen | message | "Operação em andamento" |
| 385 | src/app/main.cpp:5599 | homeScreen | message | "Operação em andamento" |
| 386 | src/app/main.cpp:5623 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 387 | src/app/main.cpp:5661 | clipCopy | message | "Movimentação protegida" |
| 388 | src/app/main.cpp:5683 | clipPaste | message | "Colar" |
| 389 | src/app/main.cpp:5755 | actionsMenu | modal | "Ações" |
| 390 | src/app/main.cpp:5764 | actionsMenu | modal | "Índice do microSD" |
| 391 | src/app/main.cpp:5780 | actionsMenu | message | "Seleção alterada" |
| 392 | src/app/main.cpp:5796 | actionsMenu | modal | "Compactar em ZIP" |
| 393 | src/app/main.cpp:5921 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 394 | src/app/main.cpp:5923 | initializeLocalUi | message | "Detalhes técnicos" |
| 395 | src/app/main.cpp:6061 | main | message | "Auxiliar nao iniciado" |
| 396 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 397 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 398 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 399 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 400 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 401 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 402 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 403 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 404 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 405 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 406 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 407 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 408 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 409 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 410 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 411 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 412 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 413 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 414 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 415 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 416 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 417 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 418 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 419 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 420 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 421 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 422 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 423 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 424 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 425 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 426 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 427 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 428 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 429 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 430 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 431 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 432 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 433 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 434 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 435 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 436 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 437 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 438 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 439 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 440 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 441 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 442 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 443 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 444 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 445 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 446 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 447 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 448 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 449 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 450 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 451 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 452 | src/ui/renderer.cpp:562 | drawWrapped | drawText | lines\[i\] |
| 453 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 454 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 455 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 456 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 457 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
