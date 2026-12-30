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
| 15 | src/app/main.cpp:712 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:717 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:718 | drawMain | drawText | t |
| 18 | src/app/main.cpp:738 | drawMain | drawText | text |
| 19 | src/app/main.cpp:764 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:958 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:970 | message | modal | title |
| 22 | src/app/main.cpp:996 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1110 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1112 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1187 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1208 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1254 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1273 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1278 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1374 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1396 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1400 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1408 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1431 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1436 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1441 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1443 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1472 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1473 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1475 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1477 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1480 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1481 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1484 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1488 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1493 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1504 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1508 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1514 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1543 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1547 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1550 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1551 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1553 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1555 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1559 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1561 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1572 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1574 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1586 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1625 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1779 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1784 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1793 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1796 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1804 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1827 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1838 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1840 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1846 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1866 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1869 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1878 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1881 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1888 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1892 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1895 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1917 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1924 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1929 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1955 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:1962 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:1965 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:1974 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:1983 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:1984 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2017 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2030 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2031 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2038 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2060 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2071 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2073 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2075 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2077 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2079 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2081 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2083 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2085 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2155 | doProperties | message | title |
| 101 | src/app/main.cpp:2157 | doProperties | message | title |
| 102 | src/app/main.cpp:2169 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2173 | doProperties | message | title |
| 104 | src/app/main.cpp:2178 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2185 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2191 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2195 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2199 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2202 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2210 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2228 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2233 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2237 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2255 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2262 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2277 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2343 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2347 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2349 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2374 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2375 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2380 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2383 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2386 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2397 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2410 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2413 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2414 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2416 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2418 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2432 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2434 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2436 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2438 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2452 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2460 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2474 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2478 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2504 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2514 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2519 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2521 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2523 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2526 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2528 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2539 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2555 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2556 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2561 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2565 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2567 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2568 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2573 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2584 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2592 | openCur | message | e.name |
| 156 | src/app/main.cpp:2594 | openCur | message | e.name |
| 157 | src/app/main.cpp:2641 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2654 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2664 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2680 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2685 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2689 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2738 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2745 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2752 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2754 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2759 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2781 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2784 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2787 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2792 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2794 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2803 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2818 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2823 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2829 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2835 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2841 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2845 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2853 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2866 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2872 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2879 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2898 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2905 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2909 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2914 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2932 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:2958 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:2980 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3021 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3028 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3032 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3034 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3037 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3045 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3049 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3078 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3080 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3096 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3109 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3118 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3121 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3124 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3131 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3133 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3144 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3155 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3162 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3167 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3173 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3193 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3201 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3210 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3219 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3224 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3249 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3253 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3306 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3312 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3318 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3342 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3346 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3350 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3360 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3366 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3378 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3390 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3436 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3442 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3452 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3454 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3458 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3465 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3468 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3470 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3471 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3477 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3491 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3500 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3502 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3507 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3517 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3535 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3539 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3613 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3663 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3728 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3764 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3767 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3776 | downloadLinkToCard | message | "Arquivo já existe" |
| 252 | src/app/main.cpp:3786 | downloadLinkToCard | message | "Download diferente" |
| 253 | src/app/main.cpp:3790 | downloadLinkToCard | modal | "Continuar download" |
| 254 | src/app/main.cpp:3798 | downloadLinkToCard | message | "Espaço insuficiente" |
| 255 | src/app/main.cpp:3804 | downloadLinkToCard | message | "Erro" |
| 256 | src/app/main.cpp:3814 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3818 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3870 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3876 | downloadLinkToCard | message | "Download concluído" |
| 260 | src/app/main.cpp:3884 | downloadLinkToCard | message | "Download pausado" |
| 261 | src/app/main.cpp:3885 | downloadLinkToCard | message | "Download interrompido" |
| 262 | src/app/main.cpp:3894 | installFromLink | message | "Link inválido" |
| 263 | src/app/main.cpp:3898 | installFromLink | modal | "Instalar jogo por link" |
| 264 | src/app/main.cpp:3904 | installFromLink | message | "Só baixar" |
| 265 | src/app/main.cpp:3923 | installWait | showBusy | {title, status, ""} |
| 266 | src/app/main.cpp:3931 | pickGames | modal | title |
| 267 | src/app/main.cpp:3939 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 268 | src/app/main.cpp:3952 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:3957 | installFromLocalNetwork | message | "Endereço inválido" |
| 270 | src/app/main.cpp:3958 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 271 | src/app/main.cpp:3959 | installFromLocalNetwork | message | "Rede local" |
| 272 | src/app/main.cpp:3984 | installFromUsbCable | message | "Cabo USB" |
| 273 | src/app/main.cpp:4029 | queueJobs | message | "Fila de instalação" |
| 274 | src/app/main.cpp:4060 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 275 | src/app/main.cpp:4069 | installOrQueue | modal | "Instalar jogo" |
| 276 | src/app/main.cpp:4112 | installQueueMenu | modal | "Fila de instalação" |
| 277 | src/app/main.cpp:4116 | installQueueMenu | modal | "Esvaziar a fila" |
| 278 | src/app/main.cpp:4130 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 279 | src/app/main.cpp:4144 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4147 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 281 | src/app/main.cpp:4148 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 282 | src/app/main.cpp:4200 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 283 | src/app/main.cpp:4203 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 284 | src/app/main.cpp:4221 | installFromUsbDrive | message | "HD ou pendrive" |
| 285 | src/app/main.cpp:4226 | installFromUsbDrive | modal | "HD ou pendrive" |
| 286 | src/app/main.cpp:4252 | installFromUsbDrive | modal | drives\[which\].label |
| 287 | src/app/main.cpp:4297 | installFromPhoneBrowser | message | "Navegador do celular" |
| 288 | src/app/main.cpp:4300 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 289 | src/app/main.cpp:4328 | moveInstalledGame | message | "Mover jogo" |
| 290 | src/app/main.cpp:4331 | moveInstalledGame | modal | "Mover jogo" |
| 291 | src/app/main.cpp:4356 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 292 | src/app/main.cpp:4362 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 293 | src/app/main.cpp:4365 | installedGamesMenu | message | "Jogos instalados" |
| 294 | src/app/main.cpp:4378 | std::sort | message | "Jogos instalados" |
| 295 | src/app/main.cpp:4379 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 296 | src/app/main.cpp:4386 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 297 | src/app/main.cpp:4402 | std::sort | modal | "Jogo instalado" |
| 298 | src/app/main.cpp:4405 | std::sort | modal | "Desinstalar jogo" |
| 299 | src/app/main.cpp:4408 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 300 | src/app/main.cpp:4412 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 301 | src/app/main.cpp:4457 | backupSaveToCard | message | "Backup do save" |
| 302 | src/app/main.cpp:4465 | backupSaveToCard | message | "Backup do save" |
| 303 | src/app/main.cpp:4466 | backupSaveToCard | message | "Backup do save" |
| 304 | src/app/main.cpp:4472 | restoreSaveFrom | modal | "Restaurar save" |
| 305 | src/app/main.cpp:4479 | restoreSaveFrom | message | "Restaurar save" |
| 306 | src/app/main.cpp:4498 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 307 | src/app/main.cpp:4508 | driveSavesFolder | message | "Google Drive" |
| 308 | src/app/main.cpp:4513 | driveSavesFolder | message | "Google Drive" |
| 309 | src/app/main.cpp:4544 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 310 | src/app/main.cpp:4551 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 311 | src/app/main.cpp:4553 | restoreFromDrive | message | "Google Drive" |
| 312 | src/app/main.cpp:4559 | std::sort | message | "Saves no Google Drive" |
| 313 | src/app/main.cpp:4562 | std::sort | modal | "Restaurar do Google Drive" |
| 314 | src/app/main.cpp:4587 | std::sort | message | "Google Drive" |
| 315 | src/app/main.cpp:4595 | saveActions | modal | "Save: " + gameName |
| 316 | src/app/main.cpp:4605 | saveActions | message | "Restaurar save" |
| 317 | src/app/main.cpp:4608 | saveActions | modal | "Restaurar do cartão" |
| 318 | src/app/main.cpp:4615 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 319 | src/app/main.cpp:4618 | savesMenuFiltered | message | "Saves" |
| 320 | src/app/main.cpp:4631 | std::sort | message | "Saves" |
| 321 | src/app/main.cpp:4637 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 322 | src/app/main.cpp:4650 | installMenu | modal | "Instalar jogos" |
| 323 | src/app/main.cpp:4665 | installMenu | message | "Atualizações e DLCs" |
| 324 | src/app/main.cpp:4692 | queueSelectedGames | message | "Fila de instalação" |
| 325 | src/app/main.cpp:4701 | installSelectedGames | message | "Instalar jogo" |
| 326 | src/app/main.cpp:4718 | extractSelectedZips | message | "ZIP" |
| 327 | src/app/main.cpp:4724 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4730 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 329 | src/app/main.cpp:4733 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 330 | src/app/main.cpp:4738 | extractSelectedZips | message | "ZIP" |
| 331 | src/app/main.cpp:4799 | ~Reset | modal | "Durante a operação" |
| 332 | src/app/main.cpp:4811 | ~Reset | message | "Operação em andamento" |
| 333 | src/app/main.cpp:4820 | ~Reset | message | "Operação em andamento" |
| 334 | src/app/main.cpp:4854 | freeSpaceMenu | modal | "Liberar espaço" |
| 335 | src/app/main.cpp:4860 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 336 | src/app/main.cpp:4884 | freeSpaceMenu | message | "Restos" |
| 337 | src/app/main.cpp:4893 | freeSpaceMenu | modal | "Apagar os restos?" |
| 338 | src/app/main.cpp:4900 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 339 | src/app/main.cpp:4911 | freeSpaceMenu | message | "Liberar espaço" |
| 340 | src/app/main.cpp:4935 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 341 | src/app/main.cpp:4974 | systemMenu | modal | "Sistema" |
| 342 | src/app/main.cpp:5001 | systemMenu | message | "Conferir jogos" |
| 343 | src/app/main.cpp:5052 | drawTiles | drawText | tiles\[i\].title |
| 344 | src/app/main.cpp:5058 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 345 | src/app/main.cpp:5073 | drawScreenHeader | drawText | title |
| 346 | src/app/main.cpp:5074 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 347 | src/app/main.cpp:5079 | drawScreenHeader | drawText | "microSD" |
| 348 | src/app/main.cpp:5080 | drawScreenHeader | drawText | t |
| 349 | src/app/main.cpp:5094 | drawCoffeeButton | drawText | kCoffee.label |
| 350 | src/app/main.cpp:5097 | drawCoffeeButton | drawText | "Y" |
| 351 | src/app/main.cpp:5175 | tileScreen | drawText | g_hint |
| 352 | src/app/main.cpp:5223 | phoneWait | modal | "Parar o envio?" |
| 353 | src/app/main.cpp:5246 | phoneWait | drawWrapped | fXS |
| 354 | src/app/main.cpp:5248 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 355 | src/app/main.cpp:5249 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 356 | src/app/main.cpp:5250 | phoneWait | drawText | "ou digite no navegador:" |
| 357 | src/app/main.cpp:5252 | phoneWait | drawText | status.address |
| 358 | src/app/main.cpp:5253 | phoneWait | drawText | "3. Escolha os arquivos e toque em Enviar" |
| 359 | src/app/main.cpp:5254 | phoneWait | drawText | "Na mesma página dá para colar um link (Google Drive, Dropbox ou site)." |
| 360 | src/app/main.cpp:5256 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 361 | src/app/main.cpp:5260 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 362 | src/app/main.cpp:5268 | phoneWait | drawText | done + ". Mande mais ou toque em Concluir." |
| 363 | src/app/main.cpp:5269 | phoneWait | drawText | "Último: " + status.received.back() |
| 364 | src/app/main.cpp:5271 | phoneWait | drawText | "Esperando o celular..." |
| 365 | src/app/main.cpp:5274 | phoneWait | drawText | "B  Concluir" |
| 366 | src/app/main.cpp:5297 | addFromPhone | message | "Adicionar do celular" |
| 367 | src/app/main.cpp:5310 | addFromPhone | message | "Arquivos recebidos" |
| 368 | src/app/main.cpp:5314 | addFromPhone | modal | "Arquivos recebidos" |
| 369 | src/app/main.cpp:5323 | addLinkUrl | message | "Link inválido" |
| 370 | src/app/main.cpp:5327 | addLinkUrl | modal | "Esse link é de um jogo" |
| 371 | src/app/main.cpp:5348 | addFromLink | modal | "Por link da internet" |
| 372 | src/app/main.cpp:5388 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 373 | src/app/main.cpp:5391 | addFilesWizard | message | "Apagar do cartão" |
| 374 | src/app/main.cpp:5407 | themeSaved | message | "Tema aplicado" |
| 375 | src/app/main.cpp:5409 | themeSaved | message | "Tema aplicado" |
| 376 | src/app/main.cpp:5455 | themePicker | drawText | "Tema" |
| 377 | src/app/main.cpp:5456 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 378 | src/app/main.cpp:5473 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 379 | src/app/main.cpp:5474 | themePicker | drawText | "em uso" |
| 380 | src/app/main.cpp:5492 | languagePicker | modal | "Idioma" |
| 381 | src/app/main.cpp:5569 | welcomeTour | drawText | pages\[page\].title |
| 382 | src/app/main.cpp:5570 | welcomeTour | drawWrapped | fM |
| 383 | src/app/main.cpp:5574 | welcomeTour | drawText | "Pular" |
| 384 | src/app/main.cpp:5576 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 385 | src/app/main.cpp:5588 | settingsMenu | modal | "Configurações" |
| 386 | src/app/main.cpp:5642 | homeScreen | message | "Operação em andamento" |
| 387 | src/app/main.cpp:5646 | homeScreen | message | "Operação em andamento" |
| 388 | src/app/main.cpp:5670 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 389 | src/app/main.cpp:5708 | clipCopy | message | "Movimentação protegida" |
| 390 | src/app/main.cpp:5730 | clipPaste | message | "Colar" |
| 391 | src/app/main.cpp:5803 | actionsMenu | modal | "Ações" |
| 392 | src/app/main.cpp:5812 | actionsMenu | modal | "Índice do microSD" |
| 393 | src/app/main.cpp:5828 | actionsMenu | message | "Seleção alterada" |
| 394 | src/app/main.cpp:5844 | actionsMenu | modal | "Compactar em ZIP" |
| 395 | src/app/main.cpp:5969 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 396 | src/app/main.cpp:5971 | initializeLocalUi | message | "Detalhes técnicos" |
| 397 | src/app/main.cpp:6109 | main | message | "Atualização não iniciada" |
| 398 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 399 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 400 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 401 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 402 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 403 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 404 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 405 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 406 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 407 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 408 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 409 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 410 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 411 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 412 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 413 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 414 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 415 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 416 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 417 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 418 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 419 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 420 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 421 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 422 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 423 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 424 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 425 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 426 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 427 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 428 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 429 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 430 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 431 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 432 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 433 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 434 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 435 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 436 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 437 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 438 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 439 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 440 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 441 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 442 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 443 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 444 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 445 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 446 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 447 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 448 | src/ui/operation_panel.cpp:130 | OperationPanel::draw | drawText | text |
| 449 | src/ui/operation_panel.cpp:137 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 450 | src/ui/operation_panel.cpp:141 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 451 | src/ui/renderer.cpp:413 | drawIcon | drawText | "?" |
| 452 | src/ui/renderer.cpp:484 | drawKeyHint | drawText | key |
| 453 | src/ui/renderer.cpp:486 | drawKeyHint | drawText | label |
| 454 | src/ui/renderer.cpp:562 | drawWrapped | drawText | lines\[i\] |
| 455 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 456 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 457 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 458 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 459 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
