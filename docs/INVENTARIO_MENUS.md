# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:618 | drawPane | drawText | x < 640 ? "L" : "R" |
| 2 | src/app/main.cpp:623 | drawPane | drawText | sl |
| 3 | src/app/main.cpp:629 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:631 | drawPane | drawText | friendlyPath(p, w - (pathX - x) - 20 - sw - r3w - 24, fS) |
| 5 | src/app/main.cpp:639 | drawPane | drawText | "i" |
| 6 | src/app/main.cpp:640 | drawPane | drawWrapped | fXS |
| 7 | src/app/main.cpp:649 | drawPane | drawText | "Esta pasta está vazia" |
| 8 | src/app/main.cpp:650 | drawPane | drawWrapped | fS |
| 9 | src/app/main.cpp:676 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:683 | drawPane | drawText | db |
| 11 | src/app/main.cpp:686 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:688 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:711 | drawHeaderButton | drawText | b.label |
| 14 | src/app/main.cpp:718 | drawMain | drawText | "Switch File Manager" |
| 15 | src/app/main.cpp:726 | drawMain | drawText | sub |
| 16 | src/app/main.cpp:731 | drawMain | drawText | "microSD" |
| 17 | src/app/main.cpp:732 | drawMain | drawText | t |
| 18 | src/app/main.cpp:752 | drawMain | drawText | text |
| 19 | src/app/main.cpp:778 | drawMain | drawText | sfm::i18n::literal(sfm::i18n::tr(line)) |
| 20 | src/app/main.cpp:972 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:984 | message | modal | title |
| 22 | src/app/main.cpp:1010 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:1130 | askStop | modal | "Parar o download agora?" |
| 24 | src/app/main.cpp:1132 | askStop | modal | "Parar agora?" |
| 25 | src/app/main.cpp:1228 | tickProgress | message | "Detalhes da transferência" |
| 26 | src/app/main.cpp:1249 | tickProgress | drawProgressOverlay |  |
| 27 | src/app/main.cpp:1295 | driveNetworkPump | message | "Detalhes da operação" |
| 28 | src/app/main.cpp:1314 | awaitDrivePreparation | message | "Configuração protegida" |
| 29 | src/app/main.cpp:1319 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 30 | src/app/main.cpp:1415 | reloadBoth | modal | "Não dá para continuar" |
| 31 | src/app/main.cpp:1437 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 32 | src/app/main.cpp:1441 | driveLoad | message | "Google Drive" |
| 33 | src/app/main.cpp:1449 | driveLoad | message | "Google Drive" |
| 34 | src/app/main.cpp:1472 | ensureDriveLoginSimple | message | "Sem rede" |
| 35 | src/app/main.cpp:1477 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1482 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 37 | src/app/main.cpp:1484 | ensureDriveLoginSimple | message | "Conectar" |
| 38 | src/app/main.cpp:1513 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 39 | src/app/main.cpp:1514 | ensureDriveLoginSimple | drawWrapped | fM |
| 40 | src/app/main.cpp:1516 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 41 | src/app/main.cpp:1518 | ensureDriveLoginSimple | drawWrapped | fM |
| 42 | src/app/main.cpp:1521 | ensureDriveLoginSimple | drawText | info.userCode |
| 43 | src/app/main.cpp:1522 | ensureDriveLoginSimple | drawWrapped | fS |
| 44 | src/app/main.cpp:1525 | ensureDriveLoginSimple | drawWrapped | fS |
| 45 | src/app/main.cpp:1529 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 46 | src/app/main.cpp:1534 | ensureDriveLoginSimple | message | "Conectar" |
| 47 | src/app/main.cpp:1545 | addPickedFiles | message | "Sem rede" |
| 48 | src/app/main.cpp:1549 | addPickedFiles | message | "Liberar arquivos" |
| 49 | src/app/main.cpp:1555 | addPickedFiles | message | "Liberar arquivos" |
| 50 | src/app/main.cpp:1584 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 51 | src/app/main.cpp:1588 | addPickedFiles | drawWrapped | fM |
| 52 | src/app/main.cpp:1591 | addPickedFiles | drawText | url |
| 53 | src/app/main.cpp:1592 | addPickedFiles | drawWrapped | fM |
| 54 | src/app/main.cpp:1594 | addPickedFiles | drawWrapped | fS |
| 55 | src/app/main.cpp:1596 | addPickedFiles | drawWrapped | fS |
| 56 | src/app/main.cpp:1600 | addPickedFiles | drawText | "Último erro: " + lastErr |
| 57 | src/app/main.cpp:1602 | addPickedFiles | drawText | "B  Cancelar" |
| 58 | src/app/main.cpp:1613 | addPickedFiles | message | "Liberar arquivos" |
| 59 | src/app/main.cpp:1615 | addPickedFiles | message | "Liberar arquivos" |
| 60 | src/app/main.cpp:1627 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 61 | src/app/main.cpp:1666 | toggleDrive | message | "Google Drive" |
| 62 | src/app/main.cpp:1823 | askArchivePassword | showBusy | {"Senha", "Conferindo a senha", "Isso pode levar alguns segundos."} |
| 63 | src/app/main.cpp:1828 | askArchivePassword | modal | "Senha incorreta" |
| 64 | src/app/main.cpp:1837 | doExtractZip | message | "ZIP" |
| 65 | src/app/main.cpp:1840 | doExtractZip | message | "Espaço insuficiente" |
| 66 | src/app/main.cpp:1848 | doExtractZip | modal | "ZIP com senha" |
| 67 | src/app/main.cpp:1871 | doExtractZip | drawProgressOverlay |  |
| 68 | src/app/main.cpp:1882 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 69 | src/app/main.cpp:1884 | doExtractZip | message | "Concluído" |
| 70 | src/app/main.cpp:1890 | doCompressZip | message | "ZIP" |
| 71 | src/app/main.cpp:1910 | doCompressZip | message | "Cancelado" |
| 72 | src/app/main.cpp:1913 | doCompressZip | message | "Erro ao compactar" |
| 73 | src/app/main.cpp:1922 | open7z | showBusy | {"7z", "Lendo o arquivo", baseName(path)} |
| 74 | src/app/main.cpp:1925 | open7z | modal | "7z com senha" |
| 75 | src/app/main.cpp:1932 | open7z | message | "7z" |
| 76 | src/app/main.cpp:1936 | open7z | message | "7z" |
| 77 | src/app/main.cpp:1939 | open7z | message | "7z" |
| 78 | src/app/main.cpp:1961 | doExtract7z | message | "Espaço insuficiente" |
| 79 | src/app/main.cpp:1968 | doExtract7z | modal | "7z com senha" |
| 80 | src/app/main.cpp:1973 | doExtract7z | message | "7z" |
| 81 | src/app/main.cpp:1999 | doExtract7z | drawProgressOverlay |  |
| 82 | src/app/main.cpp:2006 | doExtract7z | message | st == sz::Status::Cancelled ? "Cancelado" : "Erro ao extrair" |
| 83 | src/app/main.cpp:2009 | doExtract7z | message | "Concluído" |
| 84 | src/app/main.cpp:2018 | show7zInfo | message | baseName(path) |
| 85 | src/app/main.cpp:2027 | showZipInfo | message | "ZIP" |
| 86 | src/app/main.cpp:2028 | showZipInfo | message | baseName(zipPath) |
| 87 | src/app/main.cpp:2061 | openLocalRar | message | "RAR" |
| 88 | src/app/main.cpp:2074 | openLocalRar | modal | "Arquivo RAR" |
| 89 | src/app/main.cpp:2075 | openLocalRar | modal | "Arquivo RAR" |
| 90 | src/app/main.cpp:2082 | openLocalRar | message | "RAR" |
| 91 | src/app/main.cpp:2104 | openLocalRar | drawProgressOverlay |  |
| 92 | src/app/main.cpp:2115 | openLocalRar | message | "Extração concluída" |
| 93 | src/app/main.cpp:2117 | openLocalRar | message | "Cancelado" |
| 94 | src/app/main.cpp:2119 | openLocalRar | message | "Senha não aceita" |
| 95 | src/app/main.cpp:2121 | openLocalRar | message | "RAR não compatível" |
| 96 | src/app/main.cpp:2123 | openLocalRar | message | "Falta uma parte" |
| 97 | src/app/main.cpp:2125 | openLocalRar | message | "Destino já existe" |
| 98 | src/app/main.cpp:2127 | openLocalRar | message | "Erro ao gravar" |
| 99 | src/app/main.cpp:2129 | openLocalRar | message | "Erro ao extrair" |
| 100 | src/app/main.cpp:2199 | doProperties | message | title |
| 101 | src/app/main.cpp:2201 | doProperties | message | title |
| 102 | src/app/main.cpp:2213 | doProperties | message | "Cálculo não concluído" |
| 103 | src/app/main.cpp:2217 | doProperties | message | title |
| 104 | src/app/main.cpp:2222 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 105 | src/app/main.cpp:2229 | doSpaceAnalyzer | message | "Índice não concluído" |
| 106 | src/app/main.cpp:2235 | doSpaceAnalyzer | message | "Análise não concluída" |
| 107 | src/app/main.cpp:2239 | doSpaceAnalyzer | message | "Análise não concluída" |
| 108 | src/app/main.cpp:2243 | doSpaceAnalyzer | message | "Erro" |
| 109 | src/app/main.cpp:2246 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 110 | src/app/main.cpp:2254 | std::sort | modal | "Maiores itens" |
| 111 | src/app/main.cpp:2272 | doCopyMove | message | "Aviso" |
| 112 | src/app/main.cpp:2277 | doCopyMove | message | "Movimentação protegida" |
| 113 | src/app/main.cpp:2281 | doCopyMove | message | "Aviso" |
| 114 | src/app/main.cpp:2299 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 115 | src/app/main.cpp:2306 | doCopyMove | message | "Google Drive" |
| 116 | src/app/main.cpp:2321 | doCopyMove | message | "Cancelado" |
| 117 | src/app/main.cpp:2387 | doCopyMove | message | "Cancelado" |
| 118 | src/app/main.cpp:2391 | doCopyMove | message | "Atenção" |
| 119 | src/app/main.cpp:2393 | doCopyMove | message | "Concluído" |
| 120 | src/app/main.cpp:2418 | doDelete | modal | "Apagar" |
| 121 | src/app/main.cpp:2419 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 122 | src/app/main.cpp:2424 | doDelete | message | "Atenção" |
| 123 | src/app/main.cpp:2427 | doDelete | modal | "Apagar" |
| 124 | src/app/main.cpp:2430 | doDelete | modal | "Pasta importante" |
| 125 | src/app/main.cpp:2441 | doDelete | message | "Exclusão incompleta" |
| 126 | src/app/main.cpp:2454 | doRename | message | "Nome inválido" |
| 127 | src/app/main.cpp:2457 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 128 | src/app/main.cpp:2458 | doRename | message | "Erro" |
| 129 | src/app/main.cpp:2460 | doRename | message | "Já existe" |
| 130 | src/app/main.cpp:2462 | doRename | message | "Erro" |
| 131 | src/app/main.cpp:2476 | doMkdir | message | "Nome inválido" |
| 132 | src/app/main.cpp:2478 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 133 | src/app/main.cpp:2480 | doMkdir | message | "Erro" |
| 134 | src/app/main.cpp:2482 | doMkdir | message | "Erro" |
| 135 | src/app/main.cpp:2496 | launchNro | message | "Não disponível" |
| 136 | src/app/main.cpp:2504 | launchNro | message | "Não foi possível abrir" |
| 137 | src/app/main.cpp:2518 | installNroFromSd | message | "Nome inválido" |
| 138 | src/app/main.cpp:2522 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 139 | src/app/main.cpp:2548 | installNroFromSd | drawProgressOverlay |  |
| 140 | src/app/main.cpp:2558 | installNroFromSd | message | "Homebrew instalado" |
| 141 | src/app/main.cpp:2563 | installNroFromSd | message | "Instalação cancelada" |
| 142 | src/app/main.cpp:2565 | installNroFromSd | message | "Nome em uso" |
| 143 | src/app/main.cpp:2567 | installNroFromSd | message | "NRO inválido" |
| 144 | src/app/main.cpp:2570 | installNroFromSd | message | "Falha de leitura" |
| 145 | src/app/main.cpp:2572 | installNroFromSd | message | "Não foi possível instalar" |
| 146 | src/app/main.cpp:2583 | openCur | message | "Limite da navegação" |
| 147 | src/app/main.cpp:2599 | openCur | modal | "Arquivo ZIP" |
| 148 | src/app/main.cpp:2600 | openCur | modal | "Arquivo ZIP" |
| 149 | src/app/main.cpp:2605 | openCur | message | "ZIP" |
| 150 | src/app/main.cpp:2609 | openCur | message | "7z dividido" |
| 151 | src/app/main.cpp:2611 | openCur | modal | "Arquivo 7z" |
| 152 | src/app/main.cpp:2612 | openCur | modal | "Arquivo 7z" |
| 153 | src/app/main.cpp:2617 | openCur | message | "7z" |
| 154 | src/app/main.cpp:2628 | openCur | modal | "Homebrew (.nro)" |
| 155 | src/app/main.cpp:2636 | openCur | message | e.name |
| 156 | src/app/main.cpp:2638 | openCur | message | e.name |
| 157 | src/app/main.cpp:2685 | openFreshDrivePanel | message | "Google Drive" |
| 158 | src/app/main.cpp:2698 | logoutAll | message | "Google Drive" |
| 159 | src/app/main.cpp:2708 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 160 | src/app/main.cpp:2724 | removePickedFlow | message | "Tirar do aplicativo" |
| 161 | src/app/main.cpp:2729 | removePickedFlow | modal | "Tirar do aplicativo" |
| 162 | src/app/main.cpp:2733 | removePickedFlow | message | "Google Drive" |
| 163 | src/app/main.cpp:2782 | cloudMenu | modal | "Google Drive e conta" |
| 164 | src/app/main.cpp:2789 | cloudMenu | message | "Conta preservada" |
| 165 | src/app/main.cpp:2796 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 166 | src/app/main.cpp:2798 | cloudMenu | message | "Google Drive" |
| 167 | src/app/main.cpp:2803 | cloudMenu | modal | "Conectar" |
| 168 | src/app/main.cpp:2825 | cloudMenu | message | "Google Drive" |
| 169 | src/app/main.cpp:2828 | cloudMenu | modal | "Desconectar conta" |
| 170 | src/app/main.cpp:2831 | cloudMenu | modal | "Trocar de conta" |
| 171 | src/app/main.cpp:2836 | cloudMenu | modal | "Esquecer esta conta" |
| 172 | src/app/main.cpp:2838 | cloudMenu | message | "Google Drive" |
| 173 | src/app/main.cpp:2847 | goToPath | message | "Pasta não encontrada" |
| 174 | src/app/main.cpp:2862 | clearFavorites | modal | "Limpar favoritos" |
| 175 | src/app/main.cpp:2867 | clearFavorites | message | "Favoritos preservados" |
| 176 | src/app/main.cpp:2873 | clearFavorites | message | "Favoritos preservados" |
| 177 | src/app/main.cpp:2879 | clearFavorites | message | "Favoritos" |
| 178 | src/app/main.cpp:2885 | favoritesList | message | "Favoritos" |
| 179 | src/app/main.cpp:2889 | favoritesList | modal | "Favoritos" |
| 180 | src/app/main.cpp:2897 | favoritesList | modal | sfm::i18n::literal(baseName(g_favs\[r\])) |
| 181 | src/app/main.cpp:2910 | historyList | message | "Pastas recentes" |
| 182 | src/app/main.cpp:2916 | historyList | modal | "Pastas recentes" |
| 183 | src/app/main.cpp:2923 | historyList | modal | "Limpar o histórico" |
| 184 | src/app/main.cpp:2942 | favMenu | modal | "Favoritos e histórico" |
| 185 | src/app/main.cpp:2949 | favMenu | message | "Favoritos" |
| 186 | src/app/main.cpp:2953 | favMenu | message | "Favoritos" |
| 187 | src/app/main.cpp:2958 | favMenu | message | "Favoritos" |
| 188 | src/app/main.cpp:2976 | sortMenu | modal | "Ordenar e buscar" |
| 189 | src/app/main.cpp:3002 | sortMenu | message | "Diagnóstico de tamanhos" |
| 190 | src/app/main.cpp:3024 | selectionMenu | modal | "Opções de seleção" |
| 191 | src/app/main.cpp:3065 | enqueueTransfer | message | "Fila local" |
| 192 | src/app/main.cpp:3072 | enqueueTransfer | message | "Fila local" |
| 193 | src/app/main.cpp:3076 | enqueueTransfer | message | "Fila" |
| 194 | src/app/main.cpp:3078 | enqueueTransfer | message | "Fila" |
| 195 | src/app/main.cpp:3081 | enqueueTransfer | message | "Fila cheia" |
| 196 | src/app/main.cpp:3089 | enqueueTransfer | message | "Adicionado à fila" |
| 197 | src/app/main.cpp:3093 | runTransferQueue | message | "Fila vazia" |
| 198 | src/app/main.cpp:3122 | runTransferQueue | message | "Fila interrompida" |
| 199 | src/app/main.cpp:3124 | runTransferQueue | message | "Fila concluída" |
| 200 | src/app/main.cpp:3140 | transferQueueMenu | modal | "Fila de transferências" |
| 201 | src/app/main.cpp:3154 | transferQueueMenu | message | "Fila vazia" |
| 202 | src/app/main.cpp:3163 | transferQueueMenu | modal | "Tarefas pendentes" |
| 203 | src/app/main.cpp:3166 | transferQueueMenu | modal | "Limpar fila" |
| 204 | src/app/main.cpp:3169 | transferQueueMenu | message | "Fila limpa" |
| 205 | src/app/main.cpp:3176 | networkDiagnostic | message | "Diagnóstico de rede" |
| 206 | src/app/main.cpp:3178 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 207 | src/app/main.cpp:3189 | wifiMenu | modal | "Servidor FTP" |
| 208 | src/app/main.cpp:3200 | wifiMenu | modal | "Autorizar FTP" |
| 209 | src/app/main.cpp:3207 | wifiMenu | message | "FTP indisponível" |
| 210 | src/app/main.cpp:3212 | wifiMenu | modal | "Servidor FTP ativo" |
| 211 | src/app/main.cpp:3218 | wifiMenu | modal | "Parar servidor FTP" |
| 212 | src/app/main.cpp:3238 | downloadsMenu | message | "Downloads do Drive" |
| 213 | src/app/main.cpp:3246 | downloadsMenu | message | "Downloads do Drive" |
| 214 | src/app/main.cpp:3255 | downloadsMenu | modal | "Downloads do Drive" |
| 215 | src/app/main.cpp:3264 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 216 | src/app/main.cpp:3269 | downloadsMenu | modal | "Download do Google Drive" |
| 217 | src/app/main.cpp:3294 | downloadsMenu | message | "Downloads do Drive" |
| 218 | src/app/main.cpp:3298 | downloadsMenu | message | "Downloads do Drive" |
| 219 | src/app/main.cpp:3351 | logsMenu | modal | "Migração e logs" |
| 220 | src/app/main.cpp:3357 | logsMenu | message | "Detalhes técnicos" |
| 221 | src/app/main.cpp:3363 | logsMenu | message | "Verificação adiada" |
| 222 | src/app/main.cpp:3387 | logsMenu | message | "Verificação da migração" |
| 223 | src/app/main.cpp:3391 | executablePath | message | "Caminho do NRO em execução" |
| 224 | src/app/main.cpp:3395 | buildMenu | modal | "Versão e diagnósticos" |
| 225 | src/app/main.cpp:3405 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 226 | src/app/main.cpp:3411 | buildMenu | message | "Cópias do aplicativo" |
| 227 | src/app/main.cpp:3423 | buildMenu | modal | "Cópias do aplicativo" |
| 228 | src/app/main.cpp:3435 | buildMenu | message | "Metadados da cópia" |
| 229 | src/app/main.cpp:3481 | performUpdateAction | message | "Consulta não executada" |
| 230 | src/app/main.cpp:3487 | performUpdateAction | modal | "Verificar atualizações" |
| 231 | src/app/main.cpp:3497 | performUpdateAction | message | "Notas da versão" |
| 232 | src/app/main.cpp:3499 | performUpdateAction | modal | "Baixar atualização" |
| 233 | src/app/main.cpp:3503 | performUpdateAction | message | "Atualizações" |
| 234 | src/app/main.cpp:3510 | performUpdateAction | message | "Instalação bloqueada" |
| 235 | src/app/main.cpp:3513 | performUpdateAction | message | "Atualizações" |
| 236 | src/app/main.cpp:3515 | performUpdateAction | message | "Canal diferente" |
| 237 | src/app/main.cpp:3516 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 238 | src/app/main.cpp:3522 | performUpdateAction | message | "Auxiliar inválido" |
| 239 | src/app/main.cpp:3536 | performUpdateAction | message | "Recuperar versão anterior" |
| 240 | src/app/main.cpp:3545 | performUpdateAction | message | "Atualizações" |
| 241 | src/app/main.cpp:3547 | performUpdateAction | modal | "Canal de atualização" |
| 242 | src/app/main.cpp:3552 | performUpdateAction | message | "Atualizações" |
| 243 | src/app/main.cpp:3562 | updatesMenu | modal | "Atualizações" |
| 244 | src/app/main.cpp:3580 | updatesMenu | message | "Informações técnicas" |
| 245 | src/app/main.cpp:3584 | updatesMenu | modal | "Download e instalação" |
| 246 | src/app/main.cpp:3658 | installJobs | modal | "Instalar jogo" |
| 247 | src/app/main.cpp:3708 | installJobs | modal | "Assinatura não confere" |
| 248 | src/app/main.cpp:3775 | installJobs | message | cancelled ? "Instalação cancelada" : problems.empty() ? "Instalação concluída" : "Instalação com avisos" |
| 249 | src/app/main.cpp:3813 | downloadLinkToCard | showBusy | {"Baixar para o microSD", "Consultando o link...", ""} |
| 250 | src/app/main.cpp:3816 | downloadLinkToCard | message | "Link não aceito" |
| 251 | src/app/main.cpp:3820 | downloadLinkToCard | message | "Downloads" |
| 252 | src/app/main.cpp:3824 | downloadLinkToCard | message | "Arquivo já existe" |
| 253 | src/app/main.cpp:3834 | downloadLinkToCard | message | "Download diferente" |
| 254 | src/app/main.cpp:3838 | downloadLinkToCard | modal | "Continuar download" |
| 255 | src/app/main.cpp:3846 | downloadLinkToCard | message | "Espaço insuficiente" |
| 256 | src/app/main.cpp:3852 | downloadLinkToCard | message | "Erro" |
| 257 | src/app/main.cpp:3862 | downloadLinkToCard | message | "Erro" |
| 258 | src/app/main.cpp:3866 | downloadLinkToCard | message | "Erro" |
| 259 | src/app/main.cpp:3918 | downloadLinkToCard | message | "Erro" |
| 260 | src/app/main.cpp:3930 | downloadLinkToCard | message | "Download concluído" |
| 261 | src/app/main.cpp:3938 | downloadLinkToCard | message | "Download pausado" |
| 262 | src/app/main.cpp:3939 | downloadLinkToCard | message | "Download interrompido" |
| 263 | src/app/main.cpp:3954 | installWait | showBusy | {title, status, ""} |
| 264 | src/app/main.cpp:3962 | pickGames | modal | title |
| 265 | src/app/main.cpp:3970 | installFromLocalNetwork | modal | "Instalar pela rede local" |
| 266 | src/app/main.cpp:3983 | installFromLocalNetwork | message | "Rede local" |
| 267 | src/app/main.cpp:3987 | installFromLocalNetwork | showBusy | {"Instalar pela rede local", "Lendo a pasta do servidor...", ""} |
| 268 | src/app/main.cpp:3988 | installFromLocalNetwork | message | "Rede local" |
| 269 | src/app/main.cpp:4013 | installFromUsbCable | message | "Cabo USB" |
| 270 | src/app/main.cpp:4058 | queueJobs | message | "Fila de instalação" |
| 271 | src/app/main.cpp:4089 | verifyOnly | message | cancelled ? "Conferência cancelada" : "Conferência do jogo" |
| 272 | src/app/main.cpp:4098 | installOrQueue | modal | "Instalar jogo" |
| 273 | src/app/main.cpp:4141 | installQueueMenu | modal | "Fila de instalação" |
| 274 | src/app/main.cpp:4145 | installQueueMenu | modal | "Esvaziar a fila" |
| 275 | src/app/main.cpp:4159 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos da pasta...", folder} |
| 276 | src/app/main.cpp:4173 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 277 | src/app/main.cpp:4176 | updatesAndDlcScreen | showBusy | {"Atualizações e DLCs", "Lendo os jogos instalados no console...", ""} |
| 278 | src/app/main.cpp:4177 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 279 | src/app/main.cpp:4229 | updatesAndDlcScreen | modal | "Atualizações e DLCs" |
| 280 | src/app/main.cpp:4232 | updatesAndDlcScreen | message | "Atualizações e DLCs" |
| 281 | src/app/main.cpp:4250 | installFromUsbDrive | message | "HD ou pendrive" |
| 282 | src/app/main.cpp:4255 | installFromUsbDrive | modal | "HD ou pendrive" |
| 283 | src/app/main.cpp:4281 | installFromUsbDrive | modal | drives\[which\].label |
| 284 | src/app/main.cpp:4326 | installFromPhoneBrowser | message | "Navegador do celular" |
| 285 | src/app/main.cpp:4329 | installFromPhoneBrowser | modal | "Jogos recebidos" |
| 286 | src/app/main.cpp:4357 | moveInstalledGame | message | "Mover jogo" |
| 287 | src/app/main.cpp:4360 | moveInstalledGame | modal | "Mover jogo" |
| 288 | src/app/main.cpp:4385 | moveInstalledGame | message | ok ? "Jogo movido" : "Mover jogo" |
| 289 | src/app/main.cpp:4391 | installedGamesMenu | showBusy | {"Jogos instalados", "Lendo os jogos do console...", ""} |
| 290 | src/app/main.cpp:4394 | installedGamesMenu | message | "Jogos instalados" |
| 291 | src/app/main.cpp:4407 | std::sort | message | "Jogos instalados" |
| 292 | src/app/main.cpp:4408 | std::sort | modal | "Jogos instalados (" + std::to_string(games.size()) + ")" |
| 293 | src/app/main.cpp:4415 | std::sort | showBusy | {"Jogos instalados", "Calculando o tamanho...", name} |
| 294 | src/app/main.cpp:4431 | std::sort | modal | "Jogo instalado" |
| 295 | src/app/main.cpp:4434 | std::sort | modal | "Desinstalar jogo" |
| 296 | src/app/main.cpp:4437 | std::sort | showBusy | {"Desinstalar jogo", name, ""} |
| 297 | src/app/main.cpp:4441 | std::sort | message | ok ? "Jogo desinstalado" : "Desinstalar jogo" |
| 298 | src/app/main.cpp:4486 | backupSaveToCard | message | "Backup do save" |
| 299 | src/app/main.cpp:4494 | backupSaveToCard | message | "Backup do save" |
| 300 | src/app/main.cpp:4495 | backupSaveToCard | message | "Backup do save" |
| 301 | src/app/main.cpp:4501 | restoreSaveFrom | modal | "Restaurar save" |
| 302 | src/app/main.cpp:4508 | restoreSaveFrom | message | "Restaurar save" |
| 303 | src/app/main.cpp:4527 | restoreSaveFrom | message | ok ? "Save restaurado" : "Restaurar save" |
| 304 | src/app/main.cpp:4537 | driveSavesFolder | message | "Google Drive" |
| 305 | src/app/main.cpp:4542 | driveSavesFolder | message | "Google Drive" |
| 306 | src/app/main.cpp:4573 | uploadSaveBackup | message | ok ? "Save no Google Drive" : "Google Drive" |
| 307 | src/app/main.cpp:4580 | restoreFromDrive | showBusy | {"Saves no Google Drive", "Lendo a pasta...", ""} |
| 308 | src/app/main.cpp:4582 | restoreFromDrive | message | "Google Drive" |
| 309 | src/app/main.cpp:4588 | std::sort | message | "Saves no Google Drive" |
| 310 | src/app/main.cpp:4591 | std::sort | modal | "Restaurar do Google Drive" |
| 311 | src/app/main.cpp:4616 | std::sort | message | "Google Drive" |
| 312 | src/app/main.cpp:4624 | saveActions | modal | "Save: " + gameName |
| 313 | src/app/main.cpp:4634 | saveActions | message | "Restaurar save" |
| 314 | src/app/main.cpp:4637 | saveActions | modal | "Restaurar do cartão" |
| 315 | src/app/main.cpp:4644 | savesMenuFiltered | showBusy | {"Saves", "Lendo os saves do console...", ""} |
| 316 | src/app/main.cpp:4647 | savesMenuFiltered | message | "Saves" |
| 317 | src/app/main.cpp:4660 | std::sort | message | "Saves" |
| 318 | src/app/main.cpp:4666 | std::sort | modal | "Saves (" + std::to_string(saves.size()) + ")" |
| 319 | src/app/main.cpp:4679 | installMenu | modal | "Instalar jogos" |
| 320 | src/app/main.cpp:4694 | installMenu | message | "Atualizações e DLCs" |
| 321 | src/app/main.cpp:4721 | queueSelectedGames | message | "Fila de instalação" |
| 322 | src/app/main.cpp:4730 | installSelectedGames | message | "Instalar jogo" |
| 323 | src/app/main.cpp:4747 | extractSelectedZips | message | "ZIP" |
| 324 | src/app/main.cpp:4753 | extractSelectedZips | message | "ZIP" |
| 325 | src/app/main.cpp:4759 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 326 | src/app/main.cpp:4762 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 327 | src/app/main.cpp:4767 | extractSelectedZips | message | "ZIP" |
| 328 | src/app/main.cpp:4828 | ~Reset | modal | "Durante a operação" |
| 329 | src/app/main.cpp:4840 | ~Reset | message | "Operação em andamento" |
| 330 | src/app/main.cpp:4849 | ~Reset | message | "Operação em andamento" |
| 331 | src/app/main.cpp:4883 | freeSpaceMenu | modal | "Liberar espaço" |
| 332 | src/app/main.cpp:4889 | freeSpaceMenu | modal | choice == 1 ? "Maiores arquivos" : "Maiores pastas" |
| 333 | src/app/main.cpp:4918 | freeSpaceMenu | message | "Restos" |
| 334 | src/app/main.cpp:4927 | freeSpaceMenu | modal | "Apagar os restos?" |
| 335 | src/app/main.cpp:4934 | freeSpaceMenu | showBusy | {"Liberar espaço", "Apagando restos...", shortPath(item.path)} |
| 336 | src/app/main.cpp:4945 | freeSpaceMenu | message | "Liberar espaço" |
| 337 | src/app/main.cpp:4972 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,                 g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 338 | src/app/main.cpp:5011 | systemMenu | modal | "Sistema" |
| 339 | src/app/main.cpp:5038 | systemMenu | message | "Conferir jogos" |
| 340 | src/app/main.cpp:5091 | drawTiles | drawText | tiles\[i\].title |
| 341 | src/app/main.cpp:5097 | drawTiles | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 342 | src/app/main.cpp:5103 | drawTiles | drawText | tiles\[i\].badge |
| 343 | src/app/main.cpp:5119 | drawScreenHeader | drawText | title |
| 344 | src/app/main.cpp:5120 | drawScreenHeader | drawText | sfm::i18n::tr(subtitle) |
| 345 | src/app/main.cpp:5125 | drawScreenHeader | drawText | "microSD" |
| 346 | src/app/main.cpp:5126 | drawScreenHeader | drawText | t |
| 347 | src/app/main.cpp:5140 | drawCoffeeButton | drawText | kCoffee.label |
| 348 | src/app/main.cpp:5143 | drawCoffeeButton | drawText | "Y" |
| 349 | src/app/main.cpp:5224 | tileScreen | drawText | g_hint |
| 350 | src/app/main.cpp:5272 | phoneWait | modal | "Parar o envio?" |
| 351 | src/app/main.cpp:5295 | phoneWait | drawWrapped | fXS |
| 352 | src/app/main.cpp:5297 | phoneWait | drawText | "1. Conecte o celular no mesmo Wi-Fi do Switch" |
| 353 | src/app/main.cpp:5298 | phoneWait | drawText | "2. Aponte a câmera para o código ao lado" |
| 354 | src/app/main.cpp:5299 | phoneWait | drawText | "ou digite no navegador:" |
| 355 | src/app/main.cpp:5301 | phoneWait | drawText | status.address |
| 356 | src/app/main.cpp:5302 | phoneWait | drawText | listing ? "3. Cole o endereço da pasta" : "3. Cole um link ou escolha arquivos" |
| 357 | src/app/main.cpp:5303 | phoneWait | drawText | listing ? "Use o endereço exibido pelo servidor do celular." : "Magnet ou link direto • instalação no microSD" |
| 358 | src/app/main.cpp:5305 | phoneWait | drawText | sfm::i18n::trExact("Recebendo") + " " + status.current |
| 359 | src/app/main.cpp:5309 | phoneWait | drawText | fmtSize(status.done) + " de " + fmtSize(status.total) |
| 360 | src/app/main.cpp:5317 | phoneWait | drawText | done + ". Envie mais ou desligue para concluir." |
| 361 | src/app/main.cpp:5318 | phoneWait | drawText | "Último: " + status.received.back() |
| 362 | src/app/main.cpp:5320 | phoneWait | drawText | "Esperando o celular..." |
| 363 | src/app/main.cpp:5323 | phoneWait | drawText | "B  Desligar" |
| 364 | src/app/main.cpp:5338 | receiveServerAddress | message | "Rede local" |
| 365 | src/app/main.cpp:5361 | addFromPhone | message | "Adicionar do celular" |
| 366 | src/app/main.cpp:5381 | addFromPhone | message | "Arquivos recebidos" |
| 367 | src/app/main.cpp:5385 | addFromPhone | modal | "Arquivos recebidos" |
| 368 | src/app/main.cpp:5411 | downloadTorrentMeta | message | "Downloads" |
| 369 | src/app/main.cpp:5416 | downloadTorrentMeta | message | "Espaço insuficiente" |
| 370 | src/app/main.cpp:5454 | downloadTorrentMeta | message | "Torrente" |
| 371 | src/app/main.cpp:5467 | downloadTorrentMeta | message | "Downloads" |
| 372 | src/app/main.cpp:5479 | downloadTorrentMeta | modal | "Torrente concluída" |
| 373 | src/app/main.cpp:5486 | downloadTorrentMeta | message | "Torrente concluída" |
| 374 | src/app/main.cpp:5494 | addLinkUrl | message | "Downloads" |
| 375 | src/app/main.cpp:5499 | addLinkUrl | message | "Downloads" |
| 376 | src/app/main.cpp:5513 | openTorrentFile | message | "Downloads" |
| 377 | src/app/main.cpp:5520 | openTorrentFile | message | "Downloads" |
| 378 | src/app/main.cpp:5537 | addFromTorrent | modal | "Downloads" |
| 379 | src/app/main.cpp:5576 | addFilesWizard | message | "Tirar arquivos do Drive daqui" |
| 380 | src/app/main.cpp:5579 | addFilesWizard | message | "Apagar do cartão" |
| 381 | src/app/main.cpp:5595 | themeSaved | message | "Tema aplicado" |
| 382 | src/app/main.cpp:5597 | themeSaved | message | "Tema aplicado" |
| 383 | src/app/main.cpp:5643 | themePicker | drawText | "Tema" |
| 384 | src/app/main.cpp:5644 | themePicker | drawText | "As cores mudam na hora, antes de salvar." |
| 385 | src/app/main.cpp:5661 | themePicker | drawText | sfm::ui::kThemes\[i\].name |
| 386 | src/app/main.cpp:5662 | themePicker | drawText | "em uso" |
| 387 | src/app/main.cpp:5680 | languagePicker | modal | "Idioma" |
| 388 | src/app/main.cpp:5757 | welcomeTour | drawText | pages\[page\].title |
| 389 | src/app/main.cpp:5758 | welcomeTour | drawWrapped | fM |
| 390 | src/app/main.cpp:5762 | welcomeTour | drawText | "Pular" |
| 391 | src/app/main.cpp:5764 | welcomeTour | drawText | page + 1 >= count ? "Começar" : "Próximo" |
| 392 | src/app/main.cpp:5776 | settingsMenu | modal | "Configurações" |
| 393 | src/app/main.cpp:6047 | storeOpenFlow | message | "Sem conexão" |
| 394 | src/app/main.cpp:6072 | storeOpenFlow | message | "Catálogo indisponível" |
| 395 | src/app/main.cpp:6164 | storeDownload | message | "Torrente inválida" |
| 396 | src/app/main.cpp:6266 | storePanel | drawText | rows\[selected\].title |
| 397 | src/app/main.cpp:6267 | storePanel | drawWrapped | fS |
| 398 | src/app/main.cpp:6268 | storePanel | drawText | fmtSizeShort(g_free) + " livres no microSD" |
| 399 | src/app/main.cpp:6274 | storePanel | drawText | rows\[i\].title |
| 400 | src/app/main.cpp:6275 | storePanel | drawText | filters ? rows\[i\].subtitle : rows\[i\].badge |
| 401 | src/app/main.cpp:6287 | storeScreen | drawText | "Abrindo a biblioteca…" |
| 402 | src/app/main.cpp:6353 | storeScreen | showBusy | {"Loja de jogos", "Verificando novidades…", ""} |
| 403 | src/app/main.cpp:6363 | storeScreen | message | "Biblioteca vazia" |
| 404 | src/app/main.cpp:6479 | storeScreen | message | "Detalhe indisponível" |
| 405 | src/app/main.cpp:6574 | storeScreen | drawText | "Nenhum jogo com esses filtros." |
| 406 | src/app/main.cpp:6575 | storeScreen | drawText | "Aperte + para ajustar os filtros ou B para voltar." |
| 407 | src/app/main.cpp:6595 | storeScreen | drawText | missing ? "Sem capa" : "Carregando…" |
| 408 | src/app/main.cpp:6601 | storeScreen | drawText | l == 1 && lines.size() > 2 ? lines\[l\] + "…" : lines\[l\] |
| 409 | src/app/main.cpp:6606 | storeScreen | drawText | current.title |
| 410 | src/app/main.cpp:6610 | storeScreen | drawText | summary |
| 411 | src/app/main.cpp:6612 | storeScreen | drawText | "Página " + std::to_string(sel / perPage + 1) + "/" + std::to_string(pages) +                          " · " + kStoreSorts\[g_storeSortIdx\].label |
| 412 | src/app/main.cpp:6648 | storeScreen | drawText | l |
| 413 | src/app/main.cpp:6688 | storeScreen | drawText | piece |
| 414 | src/app/main.cpp:6754 | homeScreen | message | "Operação em andamento" |
| 415 | src/app/main.cpp:6758 | homeScreen | message | "Operação em andamento" |
| 416 | src/app/main.cpp:6782 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 417 | src/app/main.cpp:6820 | clipCopy | message | "Movimentação protegida" |
| 418 | src/app/main.cpp:6842 | clipPaste | message | "Colar" |
| 419 | src/app/main.cpp:6915 | actionsMenu | modal | "Ações" |
| 420 | src/app/main.cpp:6924 | actionsMenu | modal | "Índice do microSD" |
| 421 | src/app/main.cpp:6940 | actionsMenu | message | "Seleção alterada" |
| 422 | src/app/main.cpp:6956 | actionsMenu | modal | "Compactar em ZIP" |
| 423 | src/app/main.cpp:7081 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 424 | src/app/main.cpp:7083 | initializeLocalUi | message | "Detalhes técnicos" |
| 425 | src/app/main.cpp:7221 | main | message | "Atualização não iniciada" |
| 426 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 427 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 428 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Arquivos, jogos, celular, FTP, ZIP e RAR" |
| 429 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 430 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 431 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version |
| 432 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 433 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 434 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 435 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 436 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 437 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 438 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 439 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 440 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 441 | src/ui/about_view.cpp:64 | drawDonation | drawText | "Me pague um cafezinho!" |
| 442 | src/ui/about_view.cpp:69 | drawDonation | drawText | "Apoie o desenvolvimento" |
| 443 | src/ui/about_view.cpp:70 | drawDonation | drawText | "Contribuição voluntária, no valor que você escolher." |
| 444 | src/ui/about_view.cpp:71 | drawDonation | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 445 | src/ui/about_view.cpp:72 | drawDonation | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 446 | src/ui/about_view.cpp:73 | drawDonation | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 447 | src/ui/about_view.cpp:74 | drawDonation | drawText | "Abra o app do seu banco, escolha Pix › Ler QR code e aponte a câmera." |
| 448 | src/ui/about_view.cpp:76 | drawDonation | drawText | "B  Voltar" |
| 449 | src/ui/dialog.cpp:304 | toneGlyph | drawText | "?" |
| 450 | src/ui/dialog.cpp:331 | Dialog::draw | drawText | shown |
| 451 | src/ui/dialog.cpp:333 | Dialog::draw | drawText | titleWrapped() ? sfm::i18n::tr("Detalhes") : title_ |
| 452 | src/ui/dialog.cpp:344 | Dialog::draw | drawText | "›" |
| 453 | src/ui/dialog.cpp:346 | Dialog::draw | drawText | row.text |
| 454 | src/ui/dialog.cpp:348 | Dialog::draw | drawText | row.text |
| 455 | src/ui/dialog.cpp:355 | Dialog::draw | drawText | "SOBRE ESTA OPÇÃO" |
| 456 | src/ui/dialog.cpp:360 | Dialog::draw | drawText | i + 1 == shown && lines.size() > shown ? lines\[i\] + " …" : lines\[i\] |
| 457 | src/ui/dialog.cpp:368 | Dialog::draw | drawText | std::to_string(page + 1) + " / " + std::to_string(pages.size()) |
| 458 | src/ui/dialog.cpp:371 | Dialog::draw | drawText | "‹ Anterior" |
| 459 | src/ui/dialog.cpp:374 | Dialog::draw | drawText | "Próxima ›" |
| 460 | src/ui/guide.cpp:94 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 461 | src/ui/guide.cpp:95 | Guide::draw | drawWrapped | fM |
| 462 | src/ui/guide.cpp:104 | Guide::draw | drawText | topics\[i\] |
| 463 | src/ui/guide.cpp:109 | wrapMeasured | drawText | row == 1 && lines.size() > 2 ? lines\[row\] + "…" : lines\[row\] |
| 464 | src/ui/guide.cpp:117 | wrapMeasured | drawText | section.heading |
| 465 | src/ui/guide.cpp:119 | wrapMeasured | drawText | section.lines\[i\] |
| 466 | src/ui/guide.cpp:122 | wrapMeasured | drawText | sfm::i18n::trExact("Página") + " " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 467 | src/ui/guide.cpp:126 | wrapMeasured | drawText | "← Anterior" |
| 468 | src/ui/guide.cpp:127 | wrapMeasured | drawText | "Próxima →" |
| 469 | src/ui/guide.cpp:130 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 470 | src/ui/guide.cpp:131 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 471 | src/ui/menu_view.cpp:19 | drawFooter | drawText | key |
| 472 | src/ui/menu_view.cpp:21 | drawFooter | drawText | navigation::footer\[i\].label |
| 473 | src/ui/operation_panel.cpp:107 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 474 | src/ui/operation_panel.cpp:112 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 475 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 476 | src/ui/operation_panel.cpp:148 | OperationPanel::draw | drawText | text |
| 477 | src/ui/operation_panel.cpp:155 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 478 | src/ui/operation_panel.cpp:159 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 479 | src/ui/renderer.cpp:460 | drawIcon | drawText | "?" |
| 480 | src/ui/renderer.cpp:531 | drawKeyHint | drawText | key |
| 481 | src/ui/renderer.cpp:533 | drawKeyHint | drawText | label |
| 482 | src/ui/renderer.cpp:611 | drawWrapped | drawText | lines\[i\] |
| 483 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 484 | src/ui/splash_view.cpp:11 | drawSplash | drawWrapped | fM |
| 485 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 486 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 487 | src/ui/splash_view.cpp:16 | drawSplash | drawWrapped | fM |
