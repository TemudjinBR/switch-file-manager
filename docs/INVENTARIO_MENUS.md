# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:468 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:469 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:476 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:493 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:500 | drawPane | drawText | db |
| 6 | src/app/main.cpp:503 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:505 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:522 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:523 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:529 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:549 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:552 | drawMain | drawText | t |
| 13 | src/app/main.cpp:563 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:566 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:741 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:753 | message | modal | title |
| 17 | src/app/main.cpp:875 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:889 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:942 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:961 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:966 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:1034 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:1055 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:1059 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:1067 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1089 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:1093 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:1098 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:1105 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1124 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1136 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1137 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1139 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1140 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1141 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1142 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1144 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1146 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1160 | ensureDriveLoginSimple | message | "Sem rede" |
| 40 | src/app/main.cpp:1165 | ensureDriveLoginSimple | message | "Modo simples" |
| 41 | src/app/main.cpp:1171 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Modo simples", "Gerando o código de entrada..."} |
| 42 | src/app/main.cpp:1173 | ensureDriveLoginSimple | message | "Modo simples" |
| 43 | src/app/main.cpp:1198 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive (modo simples)" |
| 44 | src/app/main.cpp:1199 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 45 | src/app/main.cpp:1201 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 46 | src/app/main.cpp:1202 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 47 | src/app/main.cpp:1204 | ensureDriveLoginSimple | drawText | info.userCode |
| 48 | src/app/main.cpp:1205 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 49 | src/app/main.cpp:1208 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 50 | src/app/main.cpp:1212 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 51 | src/app/main.cpp:1217 | ensureDriveLoginSimple | message | "Modo simples" |
| 52 | src/app/main.cpp:1228 | addPickedFiles | message | "Sem rede" |
| 53 | src/app/main.cpp:1232 | addPickedFiles | message | "Adicionar arquivos" |
| 54 | src/app/main.cpp:1239 | addPickedFiles | message | "Adicionar arquivos" |
| 55 | src/app/main.cpp:1262 | addPickedFiles | drawText | "Adicionar arquivos do meu Drive" |
| 56 | src/app/main.cpp:1263 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 57 | src/app/main.cpp:1265 | addPickedFiles | drawText | url |
| 58 | src/app/main.cpp:1266 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 59 | src/app/main.cpp:1267 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 60 | src/app/main.cpp:1268 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 61 | src/app/main.cpp:1272 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 62 | src/app/main.cpp:1274 | addPickedFiles | drawText | "B  Cancelar" |
| 63 | src/app/main.cpp:1285 | addPickedFiles | message | "Adicionar arquivos" |
| 64 | src/app/main.cpp:1287 | addPickedFiles | message | "Adicionar arquivos" |
| 65 | src/app/main.cpp:1310 | toggleDrive | message | "Google Drive" |
| 66 | src/app/main.cpp:1440 | doExtractZip | message | "ZIP" |
| 67 | src/app/main.cpp:1443 | doExtractZip | message | "Espaço insuficiente" |
| 68 | src/app/main.cpp:1448 | doExtractZip | modal | "ZIP com senha" |
| 69 | src/app/main.cpp:1464 | doExtractZip | drawProgressOverlay |  |
| 70 | src/app/main.cpp:1475 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 71 | src/app/main.cpp:1477 | doExtractZip | message | "Concluído" |
| 72 | src/app/main.cpp:1483 | doCompressZip | message | "ZIP" |
| 73 | src/app/main.cpp:1502 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 74 | src/app/main.cpp:1507 | showZipInfo | message | "ZIP" |
| 75 | src/app/main.cpp:1508 | showZipInfo | message | baseName(zipPath) |
| 76 | src/app/main.cpp:1550 | openLocalRar | message | "RAR" |
| 77 | src/app/main.cpp:1558 | openLocalRar | modal | "Arquivo RAR" |
| 78 | src/app/main.cpp:1563 | openLocalRar | message | "RAR" |
| 79 | src/app/main.cpp:1585 | openLocalRar | drawProgressOverlay |  |
| 80 | src/app/main.cpp:1596 | openLocalRar | message | "Extração concluída" |
| 81 | src/app/main.cpp:1598 | openLocalRar | message | "Cancelado" |
| 82 | src/app/main.cpp:1600 | openLocalRar | message | "Senha não aceita" |
| 83 | src/app/main.cpp:1602 | openLocalRar | message | "RAR não compatível" |
| 84 | src/app/main.cpp:1604 | openLocalRar | message | "Destino já existe" |
| 85 | src/app/main.cpp:1606 | openLocalRar | message | "Erro ao gravar" |
| 86 | src/app/main.cpp:1608 | openLocalRar | message | "Erro ao extrair" |
| 87 | src/app/main.cpp:1678 | doProperties | message | title |
| 88 | src/app/main.cpp:1680 | doProperties | message | title |
| 89 | src/app/main.cpp:1692 | doProperties | message | "Cálculo não concluído" |
| 90 | src/app/main.cpp:1696 | doProperties | message | title |
| 91 | src/app/main.cpp:1701 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 92 | src/app/main.cpp:1708 | doSpaceAnalyzer | message | "Índice não concluído" |
| 93 | src/app/main.cpp:1714 | doSpaceAnalyzer | message | "Análise não concluída" |
| 94 | src/app/main.cpp:1718 | doSpaceAnalyzer | message | "Análise não concluída" |
| 95 | src/app/main.cpp:1722 | doSpaceAnalyzer | message | "Erro" |
| 96 | src/app/main.cpp:1725 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 97 | src/app/main.cpp:1733 | std::sort | modal | "Maiores itens" |
| 98 | src/app/main.cpp:1750 | doCopyMove | message | "Aviso" |
| 99 | src/app/main.cpp:1754 | doCopyMove | message | "Movimentação protegida" |
| 100 | src/app/main.cpp:1758 | doCopyMove | message | "Aviso" |
| 101 | src/app/main.cpp:1774 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 102 | src/app/main.cpp:1781 | doCopyMove | message | "Google Drive" |
| 103 | src/app/main.cpp:1852 | doCopyMove | message | "Cancelado" |
| 104 | src/app/main.cpp:1856 | doCopyMove | message | "Atenção" |
| 105 | src/app/main.cpp:1858 | doCopyMove | message | "Concluído" |
| 106 | src/app/main.cpp:1883 | doDelete | modal | "Apagar" |
| 107 | src/app/main.cpp:1884 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 108 | src/app/main.cpp:1889 | doDelete | message | "Atenção" |
| 109 | src/app/main.cpp:1892 | doDelete | modal | "Apagar" |
| 110 | src/app/main.cpp:1895 | doDelete | modal | "Pasta importante" |
| 111 | src/app/main.cpp:1906 | doDelete | message | "Exclusão incompleta" |
| 112 | src/app/main.cpp:1919 | doRename | message | "Nome inválido" |
| 113 | src/app/main.cpp:1922 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 114 | src/app/main.cpp:1923 | doRename | message | "Erro" |
| 115 | src/app/main.cpp:1925 | doRename | message | "Já existe" |
| 116 | src/app/main.cpp:1927 | doRename | message | "Erro" |
| 117 | src/app/main.cpp:1941 | doMkdir | message | "Nome inválido" |
| 118 | src/app/main.cpp:1943 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 119 | src/app/main.cpp:1945 | doMkdir | message | "Erro" |
| 120 | src/app/main.cpp:1947 | doMkdir | message | "Erro" |
| 121 | src/app/main.cpp:1961 | launchNro | message | "Não disponível" |
| 122 | src/app/main.cpp:1969 | launchNro | message | "Não foi possível abrir" |
| 123 | src/app/main.cpp:1983 | installNroFromSd | message | "Nome inválido" |
| 124 | src/app/main.cpp:1987 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 125 | src/app/main.cpp:2013 | installNroFromSd | drawProgressOverlay |  |
| 126 | src/app/main.cpp:2023 | installNroFromSd | message | "Homebrew instalado" |
| 127 | src/app/main.cpp:2028 | installNroFromSd | message | "Instalação cancelada" |
| 128 | src/app/main.cpp:2030 | installNroFromSd | message | "Nome em uso" |
| 129 | src/app/main.cpp:2032 | installNroFromSd | message | "NRO inválido" |
| 130 | src/app/main.cpp:2035 | installNroFromSd | message | "Falha de leitura" |
| 131 | src/app/main.cpp:2037 | installNroFromSd | message | "Não foi possível instalar" |
| 132 | src/app/main.cpp:2048 | openCur | message | "Limite da navegação" |
| 133 | src/app/main.cpp:2064 | openCur | modal | "Arquivo ZIP" |
| 134 | src/app/main.cpp:2068 | openCur | message | "ZIP" |
| 135 | src/app/main.cpp:2077 | openCur | modal | "Homebrew (.nro)" |
| 136 | src/app/main.cpp:2083 | openCur | message | e.name |
| 137 | src/app/main.cpp:2085 | openCur | message | e.name |
| 138 | src/app/main.cpp:2131 | openFreshDrivePanel | message | "Google Drive" |
| 139 | src/app/main.cpp:2144 | logoutAll | message | "Google Drive" |
| 140 | src/app/main.cpp:2154 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 141 | src/app/main.cpp:2209 | cloudMenu | modal | "Google Drive e conta" |
| 142 | src/app/main.cpp:2216 | cloudMenu | message | "Conta preservada" |
| 143 | src/app/main.cpp:2223 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 144 | src/app/main.cpp:2225 | cloudMenu | message | "Google Drive" |
| 145 | src/app/main.cpp:2230 | cloudMenu | modal | "Entrar (modo simples)" |
| 146 | src/app/main.cpp:2249 | cloudMenu | modal | "Remover da lista de adicionados" |
| 147 | src/app/main.cpp:2255 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2266 | cloudMenu | message | "Google Drive" |
| 149 | src/app/main.cpp:2269 | cloudMenu | modal | "Desconectar conta" |
| 150 | src/app/main.cpp:2272 | cloudMenu | modal | "Trocar de conta" |
| 151 | src/app/main.cpp:2277 | cloudMenu | modal | "Esquecer esta conta" |
| 152 | src/app/main.cpp:2279 | cloudMenu | message | "Google Drive" |
| 153 | src/app/main.cpp:2288 | goToPath | message | "Pasta não encontrada" |
| 154 | src/app/main.cpp:2303 | clearFavorites | modal | "Limpar favoritos" |
| 155 | src/app/main.cpp:2308 | clearFavorites | message | "Favoritos preservados" |
| 156 | src/app/main.cpp:2314 | clearFavorites | message | "Favoritos preservados" |
| 157 | src/app/main.cpp:2320 | clearFavorites | message | "Favoritos" |
| 158 | src/app/main.cpp:2326 | favoritesList | message | "Favoritos" |
| 159 | src/app/main.cpp:2330 | favoritesList | modal | "Favoritos" |
| 160 | src/app/main.cpp:2334 | favoritesList | modal | baseName(g_favs\[r\]) |
| 161 | src/app/main.cpp:2347 | historyList | message | "Pastas recentes" |
| 162 | src/app/main.cpp:2352 | historyList | modal | "Pastas recentes" |
| 163 | src/app/main.cpp:2359 | historyList | modal | "Limpar o histórico" |
| 164 | src/app/main.cpp:2378 | favMenu | modal | "Favoritos e histórico" |
| 165 | src/app/main.cpp:2385 | favMenu | message | "Favoritos" |
| 166 | src/app/main.cpp:2389 | favMenu | message | "Favoritos" |
| 167 | src/app/main.cpp:2394 | favMenu | message | "Favoritos" |
| 168 | src/app/main.cpp:2412 | sortMenu | modal | "Ordenar e buscar" |
| 169 | src/app/main.cpp:2438 | sortMenu | message | "Diagnóstico de tamanhos" |
| 170 | src/app/main.cpp:2460 | selectionMenu | modal | "Seleção múltipla" |
| 171 | src/app/main.cpp:2503 | enqueueTransfer | message | "Fila local" |
| 172 | src/app/main.cpp:2507 | enqueueTransfer | message | "Fila" |
| 173 | src/app/main.cpp:2509 | enqueueTransfer | message | "Fila" |
| 174 | src/app/main.cpp:2512 | enqueueTransfer | message | "Fila cheia" |
| 175 | src/app/main.cpp:2520 | enqueueTransfer | message | "Adicionado à fila" |
| 176 | src/app/main.cpp:2524 | runTransferQueue | message | "Fila vazia" |
| 177 | src/app/main.cpp:2553 | runTransferQueue | message | "Fila interrompida" |
| 178 | src/app/main.cpp:2555 | runTransferQueue | message | "Fila concluída" |
| 179 | src/app/main.cpp:2565 | transferQueueMenu | modal | "Fila de transferências" |
| 180 | src/app/main.cpp:2579 | transferQueueMenu | message | "Fila vazia" |
| 181 | src/app/main.cpp:2588 | transferQueueMenu | modal | "Tarefas pendentes" |
| 182 | src/app/main.cpp:2591 | transferQueueMenu | modal | "Limpar fila" |
| 183 | src/app/main.cpp:2594 | transferQueueMenu | message | "Fila limpa" |
| 184 | src/app/main.cpp:2601 | networkDiagnostic | message | "Diagnóstico de rede" |
| 185 | src/app/main.cpp:2603 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 186 | src/app/main.cpp:2612 | wifiMenu | modal | "Servidor FTP" |
| 187 | src/app/main.cpp:2623 | wifiMenu | modal | "Autorizar FTP" |
| 188 | src/app/main.cpp:2630 | wifiMenu | message | "FTP indisponível" |
| 189 | src/app/main.cpp:2633 | wifiMenu | modal | "Servidor FTP ativo" |
| 190 | src/app/main.cpp:2639 | wifiMenu | modal | "Parar servidor FTP" |
| 191 | src/app/main.cpp:2658 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2666 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2675 | downloadsMenu | modal | "Downloads do Drive" |
| 194 | src/app/main.cpp:2684 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 195 | src/app/main.cpp:2689 | downloadsMenu | modal | "Download do Google Drive" |
| 196 | src/app/main.cpp:2712 | downloadsMenu | message | "Downloads do Drive" |
| 197 | src/app/main.cpp:2716 | downloadsMenu | message | "Downloads do Drive" |
| 198 | src/app/main.cpp:2769 | logsMenu | modal | "Migração e logs" |
| 199 | src/app/main.cpp:2775 | logsMenu | message | "Detalhes técnicos" |
| 200 | src/app/main.cpp:2781 | logsMenu | message | "Verificação adiada" |
| 201 | src/app/main.cpp:2805 | logsMenu | message | "Verificação da migração" |
| 202 | src/app/main.cpp:2809 | executablePath | message | "Caminho do NRO em execução" |
| 203 | src/app/main.cpp:2813 | buildMenu | modal | "Versão e diagnósticos" |
| 204 | src/app/main.cpp:2823 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 205 | src/app/main.cpp:2829 | buildMenu | message | "Cópias do aplicativo" |
| 206 | src/app/main.cpp:2841 | buildMenu | modal | "Cópias do aplicativo" |
| 207 | src/app/main.cpp:2853 | buildMenu | message | "Metadados da cópia" |
| 208 | src/app/main.cpp:2899 | performUpdateAction | message | "Consulta não executada" |
| 209 | src/app/main.cpp:2905 | performUpdateAction | modal | "Verificar atualizações" |
| 210 | src/app/main.cpp:2915 | performUpdateAction | message | "Notas da versão" |
| 211 | src/app/main.cpp:2917 | performUpdateAction | modal | "Baixar atualização" |
| 212 | src/app/main.cpp:2921 | performUpdateAction | message | "Atualizações" |
| 213 | src/app/main.cpp:2928 | performUpdateAction | message | "Instalação bloqueada" |
| 214 | src/app/main.cpp:2931 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:2933 | performUpdateAction | message | "Canal diferente" |
| 216 | src/app/main.cpp:2934 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 217 | src/app/main.cpp:2941 | performUpdateAction | message | "Auxiliar inválido" |
| 218 | src/app/main.cpp:2955 | performUpdateAction | message | "Rollback" |
| 219 | src/app/main.cpp:2964 | performUpdateAction | message | "Atualizações" |
| 220 | src/app/main.cpp:2966 | performUpdateAction | modal | "Canal de atualização" |
| 221 | src/app/main.cpp:2972 | performUpdateAction | message | "Atualizações" |
| 222 | src/app/main.cpp:2982 | updatesMenu | modal | "Atualizações" |
| 223 | src/app/main.cpp:3000 | updatesMenu | message | "Informações técnicas" |
| 224 | src/app/main.cpp:3004 | updatesMenu | modal | "Download e instalação" |
| 225 | src/app/main.cpp:3030 | extractSelectedZips | message | "ZIP" |
| 226 | src/app/main.cpp:3036 | extractSelectedZips | message | "ZIP" |
| 227 | src/app/main.cpp:3041 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 228 | src/app/main.cpp:3046 | extractSelectedZips | message | "ZIP" |
| 229 | src/app/main.cpp:3070 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 230 | src/app/main.cpp:3081 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 231 | src/app/main.cpp:3085 | filesAndFoldersMenu | message | "Pasta atual" |
| 232 | src/app/main.cpp:3100 | transfersMenu | modal | "Transferências" |
| 233 | src/app/main.cpp:3150 | ~Reset | modal | "Menu rápido" |
| 234 | src/app/main.cpp:3162 | ~Reset | message | "Operação em andamento" |
| 235 | src/app/main.cpp:3177 | organizationMenu | modal | "Organização" |
| 236 | src/app/main.cpp:3209 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 237 | src/app/main.cpp:3217 | systemMenu | modal | "Sistema" |
| 238 | src/app/main.cpp:3235 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 239 | src/app/main.cpp:3311 | actionsMenu | modal | "Ações" |
| 240 | src/app/main.cpp:3314 | actionsMenu | modal | "Índice do microSD" |
| 241 | src/app/main.cpp:3330 | actionsMenu | message | "Seleção alterada" |
| 242 | src/app/main.cpp:3346 | actionsMenu | modal | "Compactar em ZIP" |
| 243 | src/app/main.cpp:3461 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 244 | src/app/main.cpp:3463 | initializeLocalUi | message | "Detalhes técnicos" |
| 245 | src/app/main.cpp:3546 | main | message | "Auxiliar nao iniciado" |
| 246 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 247 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 248 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 249 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 250 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 251 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 252 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 253 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 254 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 255 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 256 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 257 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 258 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 259 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 260 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 261 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 262 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 263 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 264 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 265 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 266 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 267 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 268 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 269 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 270 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 271 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 272 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 273 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 274 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 275 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 276 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 277 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 278 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 279 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 280 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 281 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 282 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 283 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 284 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 285 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 286 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 287 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 288 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 289 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 290 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 291 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 292 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 293 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 294 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 295 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
