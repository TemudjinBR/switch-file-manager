# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:477 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:478 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:484 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:486 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:493 | drawPane | drawText | "Pasta vazia" |
| 6 | src/app/main.cpp:510 | drawPane | drawText | e.name |
| 7 | src/app/main.cpp:517 | drawPane | drawText | db |
| 8 | src/app/main.cpp:520 | drawPane | drawText | "Google" |
| 9 | src/app/main.cpp:522 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 10 | src/app/main.cpp:539 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 11 | src/app/main.cpp:540 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 12 | src/app/main.cpp:546 | drawMain | drawText | ftpStatus |
| 13 | src/app/main.cpp:566 | drawMain | drawText | selectionSummary |
| 14 | src/app/main.cpp:569 | drawMain | drawText | t |
| 15 | src/app/main.cpp:580 | drawMain | drawText | g_hint |
| 16 | src/app/main.cpp:583 | drawMain | drawText | notice |
| 17 | src/app/main.cpp:758 | requestExit | modal | "Sair do aplicativo?" |
| 18 | src/app/main.cpp:770 | message | modal | title |
| 19 | src/app/main.cpp:892 | tickProgress | message | "Detalhes da transferência" |
| 20 | src/app/main.cpp:906 | tickProgress | drawProgressOverlay |  |
| 21 | src/app/main.cpp:959 | driveNetworkPump | message | "Detalhes da operação" |
| 22 | src/app/main.cpp:978 | awaitDrivePreparation | message | "Configuração protegida" |
| 23 | src/app/main.cpp:983 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 24 | src/app/main.cpp:1051 | reloadBoth | modal | "Retomada indisponivel" |
| 25 | src/app/main.cpp:1072 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 26 | src/app/main.cpp:1076 | driveLoad | message | "Google Drive" |
| 27 | src/app/main.cpp:1084 | driveLoad | message | "Google Drive" |
| 28 | src/app/main.cpp:1107 | ensureDriveLoginSimple | message | "Sem rede" |
| 29 | src/app/main.cpp:1112 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 30 | src/app/main.cpp:1117 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Acesso simplificado", "Gerando o código de entrada..."} |
| 31 | src/app/main.cpp:1119 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 32 | src/app/main.cpp:1144 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive (acesso simplificado)" |
| 33 | src/app/main.cpp:1145 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 34 | src/app/main.cpp:1147 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 35 | src/app/main.cpp:1148 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 36 | src/app/main.cpp:1150 | ensureDriveLoginSimple | drawText | info.userCode |
| 37 | src/app/main.cpp:1151 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 38 | src/app/main.cpp:1154 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 39 | src/app/main.cpp:1158 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 40 | src/app/main.cpp:1163 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 41 | src/app/main.cpp:1174 | addPickedFiles | message | "Sem rede" |
| 42 | src/app/main.cpp:1178 | addPickedFiles | message | "Adicionar arquivos" |
| 43 | src/app/main.cpp:1184 | addPickedFiles | message | "Adicionar arquivos" |
| 44 | src/app/main.cpp:1207 | addPickedFiles | drawText | "Adicionar arquivos do meu Drive" |
| 45 | src/app/main.cpp:1208 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 46 | src/app/main.cpp:1210 | addPickedFiles | drawText | url |
| 47 | src/app/main.cpp:1211 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 48 | src/app/main.cpp:1212 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 49 | src/app/main.cpp:1213 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 50 | src/app/main.cpp:1217 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 51 | src/app/main.cpp:1219 | addPickedFiles | drawText | "B  Cancelar" |
| 52 | src/app/main.cpp:1230 | addPickedFiles | message | "Adicionar arquivos" |
| 53 | src/app/main.cpp:1232 | addPickedFiles | message | "Adicionar arquivos" |
| 54 | src/app/main.cpp:1268 | toggleDrive | message | "Google Drive" |
| 55 | src/app/main.cpp:1398 | doExtractZip | message | "ZIP" |
| 56 | src/app/main.cpp:1401 | doExtractZip | message | "Espaço insuficiente" |
| 57 | src/app/main.cpp:1406 | doExtractZip | modal | "ZIP com senha" |
| 58 | src/app/main.cpp:1422 | doExtractZip | drawProgressOverlay |  |
| 59 | src/app/main.cpp:1433 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 60 | src/app/main.cpp:1435 | doExtractZip | message | "Concluído" |
| 61 | src/app/main.cpp:1441 | doCompressZip | message | "ZIP" |
| 62 | src/app/main.cpp:1460 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 63 | src/app/main.cpp:1465 | showZipInfo | message | "ZIP" |
| 64 | src/app/main.cpp:1466 | showZipInfo | message | baseName(zipPath) |
| 65 | src/app/main.cpp:1508 | openLocalRar | message | "RAR" |
| 66 | src/app/main.cpp:1516 | openLocalRar | modal | "Arquivo RAR" |
| 67 | src/app/main.cpp:1521 | openLocalRar | message | "RAR" |
| 68 | src/app/main.cpp:1543 | openLocalRar | drawProgressOverlay |  |
| 69 | src/app/main.cpp:1554 | openLocalRar | message | "Extração concluída" |
| 70 | src/app/main.cpp:1556 | openLocalRar | message | "Cancelado" |
| 71 | src/app/main.cpp:1558 | openLocalRar | message | "Senha não aceita" |
| 72 | src/app/main.cpp:1560 | openLocalRar | message | "RAR não compatível" |
| 73 | src/app/main.cpp:1562 | openLocalRar | message | "Destino já existe" |
| 74 | src/app/main.cpp:1564 | openLocalRar | message | "Erro ao gravar" |
| 75 | src/app/main.cpp:1566 | openLocalRar | message | "Erro ao extrair" |
| 76 | src/app/main.cpp:1636 | doProperties | message | title |
| 77 | src/app/main.cpp:1638 | doProperties | message | title |
| 78 | src/app/main.cpp:1650 | doProperties | message | "Cálculo não concluído" |
| 79 | src/app/main.cpp:1654 | doProperties | message | title |
| 80 | src/app/main.cpp:1659 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 81 | src/app/main.cpp:1666 | doSpaceAnalyzer | message | "Índice não concluído" |
| 82 | src/app/main.cpp:1672 | doSpaceAnalyzer | message | "Análise não concluída" |
| 83 | src/app/main.cpp:1676 | doSpaceAnalyzer | message | "Análise não concluída" |
| 84 | src/app/main.cpp:1680 | doSpaceAnalyzer | message | "Erro" |
| 85 | src/app/main.cpp:1683 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1691 | std::sort | modal | "Maiores itens" |
| 87 | src/app/main.cpp:1708 | doCopyMove | message | "Aviso" |
| 88 | src/app/main.cpp:1712 | doCopyMove | message | "Movimentação protegida" |
| 89 | src/app/main.cpp:1716 | doCopyMove | message | "Aviso" |
| 90 | src/app/main.cpp:1732 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 91 | src/app/main.cpp:1739 | doCopyMove | message | "Google Drive" |
| 92 | src/app/main.cpp:1810 | doCopyMove | message | "Cancelado" |
| 93 | src/app/main.cpp:1814 | doCopyMove | message | "Atenção" |
| 94 | src/app/main.cpp:1816 | doCopyMove | message | "Concluído" |
| 95 | src/app/main.cpp:1841 | doDelete | modal | "Apagar" |
| 96 | src/app/main.cpp:1842 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 97 | src/app/main.cpp:1847 | doDelete | message | "Atenção" |
| 98 | src/app/main.cpp:1850 | doDelete | modal | "Apagar" |
| 99 | src/app/main.cpp:1853 | doDelete | modal | "Pasta importante" |
| 100 | src/app/main.cpp:1864 | doDelete | message | "Exclusão incompleta" |
| 101 | src/app/main.cpp:1877 | doRename | message | "Nome inválido" |
| 102 | src/app/main.cpp:1880 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 103 | src/app/main.cpp:1881 | doRename | message | "Erro" |
| 104 | src/app/main.cpp:1883 | doRename | message | "Já existe" |
| 105 | src/app/main.cpp:1885 | doRename | message | "Erro" |
| 106 | src/app/main.cpp:1899 | doMkdir | message | "Nome inválido" |
| 107 | src/app/main.cpp:1901 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 108 | src/app/main.cpp:1903 | doMkdir | message | "Erro" |
| 109 | src/app/main.cpp:1905 | doMkdir | message | "Erro" |
| 110 | src/app/main.cpp:1919 | launchNro | message | "Não disponível" |
| 111 | src/app/main.cpp:1927 | launchNro | message | "Não foi possível abrir" |
| 112 | src/app/main.cpp:1941 | installNroFromSd | message | "Nome inválido" |
| 113 | src/app/main.cpp:1945 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 114 | src/app/main.cpp:1971 | installNroFromSd | drawProgressOverlay |  |
| 115 | src/app/main.cpp:1981 | installNroFromSd | message | "Homebrew instalado" |
| 116 | src/app/main.cpp:1986 | installNroFromSd | message | "Instalação cancelada" |
| 117 | src/app/main.cpp:1988 | installNroFromSd | message | "Nome em uso" |
| 118 | src/app/main.cpp:1990 | installNroFromSd | message | "NRO inválido" |
| 119 | src/app/main.cpp:1993 | installNroFromSd | message | "Falha de leitura" |
| 120 | src/app/main.cpp:1995 | installNroFromSd | message | "Não foi possível instalar" |
| 121 | src/app/main.cpp:2006 | openCur | message | "Limite da navegação" |
| 122 | src/app/main.cpp:2022 | openCur | modal | "Arquivo ZIP" |
| 123 | src/app/main.cpp:2026 | openCur | message | "ZIP" |
| 124 | src/app/main.cpp:2035 | openCur | modal | "Homebrew (.nro)" |
| 125 | src/app/main.cpp:2041 | openCur | message | e.name |
| 126 | src/app/main.cpp:2043 | openCur | message | e.name |
| 127 | src/app/main.cpp:2089 | openFreshDrivePanel | message | "Google Drive" |
| 128 | src/app/main.cpp:2102 | logoutAll | message | "Google Drive" |
| 129 | src/app/main.cpp:2112 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 130 | src/app/main.cpp:2164 | cloudMenu | modal | "Google Drive e conta" |
| 131 | src/app/main.cpp:2171 | cloudMenu | message | "Conta preservada" |
| 132 | src/app/main.cpp:2178 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 133 | src/app/main.cpp:2180 | cloudMenu | message | "Google Drive" |
| 134 | src/app/main.cpp:2185 | cloudMenu | modal | "Acesso simplificado" |
| 135 | src/app/main.cpp:2204 | cloudMenu | modal | "Remover da lista de adicionados" |
| 136 | src/app/main.cpp:2210 | cloudMenu | message | "Google Drive" |
| 137 | src/app/main.cpp:2218 | cloudMenu | message | "Google Drive" |
| 138 | src/app/main.cpp:2221 | cloudMenu | modal | "Desconectar conta" |
| 139 | src/app/main.cpp:2224 | cloudMenu | modal | "Trocar de conta" |
| 140 | src/app/main.cpp:2229 | cloudMenu | modal | "Esquecer esta conta" |
| 141 | src/app/main.cpp:2231 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2240 | goToPath | message | "Pasta não encontrada" |
| 143 | src/app/main.cpp:2255 | clearFavorites | modal | "Limpar favoritos" |
| 144 | src/app/main.cpp:2260 | clearFavorites | message | "Favoritos preservados" |
| 145 | src/app/main.cpp:2266 | clearFavorites | message | "Favoritos preservados" |
| 146 | src/app/main.cpp:2272 | clearFavorites | message | "Favoritos" |
| 147 | src/app/main.cpp:2278 | favoritesList | message | "Favoritos" |
| 148 | src/app/main.cpp:2282 | favoritesList | modal | "Favoritos" |
| 149 | src/app/main.cpp:2286 | favoritesList | modal | baseName(g_favs\[r\]) |
| 150 | src/app/main.cpp:2299 | historyList | message | "Pastas recentes" |
| 151 | src/app/main.cpp:2304 | historyList | modal | "Pastas recentes" |
| 152 | src/app/main.cpp:2311 | historyList | modal | "Limpar o histórico" |
| 153 | src/app/main.cpp:2330 | favMenu | modal | "Favoritos e histórico" |
| 154 | src/app/main.cpp:2337 | favMenu | message | "Favoritos" |
| 155 | src/app/main.cpp:2341 | favMenu | message | "Favoritos" |
| 156 | src/app/main.cpp:2346 | favMenu | message | "Favoritos" |
| 157 | src/app/main.cpp:2364 | sortMenu | modal | "Ordenar e buscar" |
| 158 | src/app/main.cpp:2390 | sortMenu | message | "Diagnóstico de tamanhos" |
| 159 | src/app/main.cpp:2412 | selectionMenu | modal | "Opções de seleção" |
| 160 | src/app/main.cpp:2455 | enqueueTransfer | message | "Fila local" |
| 161 | src/app/main.cpp:2459 | enqueueTransfer | message | "Fila" |
| 162 | src/app/main.cpp:2461 | enqueueTransfer | message | "Fila" |
| 163 | src/app/main.cpp:2464 | enqueueTransfer | message | "Fila cheia" |
| 164 | src/app/main.cpp:2472 | enqueueTransfer | message | "Adicionado à fila" |
| 165 | src/app/main.cpp:2476 | runTransferQueue | message | "Fila vazia" |
| 166 | src/app/main.cpp:2505 | runTransferQueue | message | "Fila interrompida" |
| 167 | src/app/main.cpp:2507 | runTransferQueue | message | "Fila concluída" |
| 168 | src/app/main.cpp:2517 | transferQueueMenu | modal | "Fila de transferências" |
| 169 | src/app/main.cpp:2531 | transferQueueMenu | message | "Fila vazia" |
| 170 | src/app/main.cpp:2540 | transferQueueMenu | modal | "Tarefas pendentes" |
| 171 | src/app/main.cpp:2543 | transferQueueMenu | modal | "Limpar fila" |
| 172 | src/app/main.cpp:2546 | transferQueueMenu | message | "Fila limpa" |
| 173 | src/app/main.cpp:2553 | networkDiagnostic | message | "Diagnóstico de rede" |
| 174 | src/app/main.cpp:2555 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 175 | src/app/main.cpp:2564 | wifiMenu | modal | "Servidor FTP" |
| 176 | src/app/main.cpp:2575 | wifiMenu | modal | "Autorizar FTP" |
| 177 | src/app/main.cpp:2582 | wifiMenu | message | "FTP indisponível" |
| 178 | src/app/main.cpp:2585 | wifiMenu | modal | "Servidor FTP ativo" |
| 179 | src/app/main.cpp:2591 | wifiMenu | modal | "Parar servidor FTP" |
| 180 | src/app/main.cpp:2610 | downloadsMenu | message | "Downloads do Drive" |
| 181 | src/app/main.cpp:2618 | downloadsMenu | message | "Downloads do Drive" |
| 182 | src/app/main.cpp:2627 | downloadsMenu | modal | "Downloads do Drive" |
| 183 | src/app/main.cpp:2636 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 184 | src/app/main.cpp:2641 | downloadsMenu | modal | "Download do Google Drive" |
| 185 | src/app/main.cpp:2664 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2668 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2721 | logsMenu | modal | "Migração e logs" |
| 188 | src/app/main.cpp:2727 | logsMenu | message | "Detalhes técnicos" |
| 189 | src/app/main.cpp:2733 | logsMenu | message | "Verificação adiada" |
| 190 | src/app/main.cpp:2757 | logsMenu | message | "Verificação da migração" |
| 191 | src/app/main.cpp:2761 | executablePath | message | "Caminho do NRO em execução" |
| 192 | src/app/main.cpp:2765 | buildMenu | modal | "Versão e diagnósticos" |
| 193 | src/app/main.cpp:2775 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 194 | src/app/main.cpp:2781 | buildMenu | message | "Cópias do aplicativo" |
| 195 | src/app/main.cpp:2793 | buildMenu | modal | "Cópias do aplicativo" |
| 196 | src/app/main.cpp:2805 | buildMenu | message | "Metadados da cópia" |
| 197 | src/app/main.cpp:2851 | performUpdateAction | message | "Consulta não executada" |
| 198 | src/app/main.cpp:2857 | performUpdateAction | modal | "Verificar atualizações" |
| 199 | src/app/main.cpp:2867 | performUpdateAction | message | "Notas da versão" |
| 200 | src/app/main.cpp:2869 | performUpdateAction | modal | "Baixar atualização" |
| 201 | src/app/main.cpp:2873 | performUpdateAction | message | "Atualizações" |
| 202 | src/app/main.cpp:2880 | performUpdateAction | message | "Instalação bloqueada" |
| 203 | src/app/main.cpp:2883 | performUpdateAction | message | "Atualizações" |
| 204 | src/app/main.cpp:2885 | performUpdateAction | message | "Canal diferente" |
| 205 | src/app/main.cpp:2886 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 206 | src/app/main.cpp:2893 | performUpdateAction | message | "Auxiliar inválido" |
| 207 | src/app/main.cpp:2907 | performUpdateAction | message | "Rollback" |
| 208 | src/app/main.cpp:2916 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:2918 | performUpdateAction | modal | "Canal de atualização" |
| 210 | src/app/main.cpp:2924 | performUpdateAction | message | "Atualizações" |
| 211 | src/app/main.cpp:2934 | updatesMenu | modal | "Atualizações" |
| 212 | src/app/main.cpp:2952 | updatesMenu | message | "Informações técnicas" |
| 213 | src/app/main.cpp:2956 | updatesMenu | modal | "Download e instalação" |
| 214 | src/app/main.cpp:2982 | extractSelectedZips | message | "ZIP" |
| 215 | src/app/main.cpp:2988 | extractSelectedZips | message | "ZIP" |
| 216 | src/app/main.cpp:2993 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 217 | src/app/main.cpp:2998 | extractSelectedZips | message | "ZIP" |
| 218 | src/app/main.cpp:3022 | filesAndFoldersMenu | modal | "Painel atual" |
| 219 | src/app/main.cpp:3033 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 220 | src/app/main.cpp:3037 | filesAndFoldersMenu | message | "Pasta atual" |
| 221 | src/app/main.cpp:3052 | transfersMenu | modal | "Transferências" |
| 222 | src/app/main.cpp:3102 | ~Reset | modal | "Conexões" |
| 223 | src/app/main.cpp:3113 | ~Reset | message | "Operação em andamento" |
| 224 | src/app/main.cpp:3126 | organizationMenu | modal | "Organização" |
| 225 | src/app/main.cpp:3158 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 226 | src/app/main.cpp:3166 | systemMenu | modal | "Sistema" |
| 227 | src/app/main.cpp:3184 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 228 | src/app/main.cpp:3260 | actionsMenu | modal | "Ações" |
| 229 | src/app/main.cpp:3263 | actionsMenu | modal | "Índice do microSD" |
| 230 | src/app/main.cpp:3279 | actionsMenu | message | "Seleção alterada" |
| 231 | src/app/main.cpp:3295 | actionsMenu | modal | "Compactar em ZIP" |
| 232 | src/app/main.cpp:3411 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 233 | src/app/main.cpp:3413 | initializeLocalUi | message | "Detalhes técnicos" |
| 234 | src/app/main.cpp:3496 | main | message | "Auxiliar nao iniciado" |
| 235 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 236 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 237 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 238 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 239 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 240 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 241 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 242 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 243 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 244 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 245 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 246 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 247 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 248 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 249 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 250 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 251 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 252 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 253 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 254 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 255 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 256 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 257 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 258 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 259 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 260 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 261 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 262 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 263 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 264 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 265 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 266 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 267 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 268 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 269 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 270 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 271 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 272 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 273 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 274 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 275 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 276 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 277 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 278 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 279 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 280 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 281 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 282 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 283 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 284 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
