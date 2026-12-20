# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:468 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:469 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:470 | drawPane | drawText | p.path |
| 4 | src/app/main.cpp:477 | drawPane | drawText | "Pasta vazia" |
| 5 | src/app/main.cpp:494 | drawPane | drawText | e.name |
| 6 | src/app/main.cpp:501 | drawPane | drawText | db |
| 7 | src/app/main.cpp:504 | drawPane | drawText | "Google" |
| 8 | src/app/main.cpp:506 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 9 | src/app/main.cpp:523 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 10 | src/app/main.cpp:524 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 11 | src/app/main.cpp:530 | drawMain | drawText | ftpStatus |
| 12 | src/app/main.cpp:550 | drawMain | drawText | selectionSummary |
| 13 | src/app/main.cpp:553 | drawMain | drawText | t |
| 14 | src/app/main.cpp:564 | drawMain | drawText | g_hint |
| 15 | src/app/main.cpp:567 | drawMain | drawText | notice |
| 16 | src/app/main.cpp:742 | requestExit | modal | "Sair do aplicativo?" |
| 17 | src/app/main.cpp:754 | message | modal | title |
| 18 | src/app/main.cpp:876 | tickProgress | message | "Detalhes da transferência" |
| 19 | src/app/main.cpp:890 | tickProgress | drawProgressOverlay |  |
| 20 | src/app/main.cpp:943 | driveNetworkPump | message | "Detalhes da operação" |
| 21 | src/app/main.cpp:962 | awaitDrivePreparation | message | "Configuração protegida" |
| 22 | src/app/main.cpp:967 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 23 | src/app/main.cpp:1035 | reloadBoth | modal | "Retomada indisponivel" |
| 24 | src/app/main.cpp:1056 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 25 | src/app/main.cpp:1060 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1068 | driveLoad | message | "Google Drive" |
| 27 | src/app/main.cpp:1090 | ensureDriveLogin | message | "Sem rede" |
| 28 | src/app/main.cpp:1094 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 29 | src/app/main.cpp:1099 | ensureDriveLogin | message | "Conta preservada" |
| 30 | src/app/main.cpp:1106 | ensureDriveLogin | message | "Erro" |
| 31 | src/app/main.cpp:1125 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 32 | src/app/main.cpp:1137 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 33 | src/app/main.cpp:1138 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 34 | src/app/main.cpp:1140 | ensureDriveLogin | drawText | url |
| 35 | src/app/main.cpp:1141 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 36 | src/app/main.cpp:1142 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 37 | src/app/main.cpp:1143 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 38 | src/app/main.cpp:1145 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 39 | src/app/main.cpp:1147 | ensureDriveLogin | drawText | "B  Cancelar" |
| 40 | src/app/main.cpp:1161 | ensureDriveLoginSimple | message | "Sem rede" |
| 41 | src/app/main.cpp:1166 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 42 | src/app/main.cpp:1172 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Acesso simplificado", "Gerando o código de entrada..."} |
| 43 | src/app/main.cpp:1174 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 44 | src/app/main.cpp:1199 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive (acesso simplificado)" |
| 45 | src/app/main.cpp:1200 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 46 | src/app/main.cpp:1202 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 47 | src/app/main.cpp:1203 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 48 | src/app/main.cpp:1205 | ensureDriveLoginSimple | drawText | info.userCode |
| 49 | src/app/main.cpp:1206 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 50 | src/app/main.cpp:1209 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 51 | src/app/main.cpp:1213 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 52 | src/app/main.cpp:1218 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 53 | src/app/main.cpp:1229 | addPickedFiles | message | "Sem rede" |
| 54 | src/app/main.cpp:1233 | addPickedFiles | message | "Adicionar arquivos" |
| 55 | src/app/main.cpp:1240 | addPickedFiles | message | "Adicionar arquivos" |
| 56 | src/app/main.cpp:1263 | addPickedFiles | drawText | "Adicionar arquivos do meu Drive" |
| 57 | src/app/main.cpp:1264 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 58 | src/app/main.cpp:1266 | addPickedFiles | drawText | url |
| 59 | src/app/main.cpp:1267 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 60 | src/app/main.cpp:1268 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 61 | src/app/main.cpp:1269 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 62 | src/app/main.cpp:1273 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 63 | src/app/main.cpp:1275 | addPickedFiles | drawText | "B  Cancelar" |
| 64 | src/app/main.cpp:1286 | addPickedFiles | message | "Adicionar arquivos" |
| 65 | src/app/main.cpp:1288 | addPickedFiles | message | "Adicionar arquivos" |
| 66 | src/app/main.cpp:1311 | toggleDrive | message | "Google Drive" |
| 67 | src/app/main.cpp:1441 | doExtractZip | message | "ZIP" |
| 68 | src/app/main.cpp:1444 | doExtractZip | message | "Espaço insuficiente" |
| 69 | src/app/main.cpp:1449 | doExtractZip | modal | "ZIP com senha" |
| 70 | src/app/main.cpp:1465 | doExtractZip | drawProgressOverlay |  |
| 71 | src/app/main.cpp:1476 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 72 | src/app/main.cpp:1478 | doExtractZip | message | "Concluído" |
| 73 | src/app/main.cpp:1484 | doCompressZip | message | "ZIP" |
| 74 | src/app/main.cpp:1503 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 75 | src/app/main.cpp:1508 | showZipInfo | message | "ZIP" |
| 76 | src/app/main.cpp:1509 | showZipInfo | message | baseName(zipPath) |
| 77 | src/app/main.cpp:1551 | openLocalRar | message | "RAR" |
| 78 | src/app/main.cpp:1559 | openLocalRar | modal | "Arquivo RAR" |
| 79 | src/app/main.cpp:1564 | openLocalRar | message | "RAR" |
| 80 | src/app/main.cpp:1586 | openLocalRar | drawProgressOverlay |  |
| 81 | src/app/main.cpp:1597 | openLocalRar | message | "Extração concluída" |
| 82 | src/app/main.cpp:1599 | openLocalRar | message | "Cancelado" |
| 83 | src/app/main.cpp:1601 | openLocalRar | message | "Senha não aceita" |
| 84 | src/app/main.cpp:1603 | openLocalRar | message | "RAR não compatível" |
| 85 | src/app/main.cpp:1605 | openLocalRar | message | "Destino já existe" |
| 86 | src/app/main.cpp:1607 | openLocalRar | message | "Erro ao gravar" |
| 87 | src/app/main.cpp:1609 | openLocalRar | message | "Erro ao extrair" |
| 88 | src/app/main.cpp:1679 | doProperties | message | title |
| 89 | src/app/main.cpp:1681 | doProperties | message | title |
| 90 | src/app/main.cpp:1693 | doProperties | message | "Cálculo não concluído" |
| 91 | src/app/main.cpp:1697 | doProperties | message | title |
| 92 | src/app/main.cpp:1702 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 93 | src/app/main.cpp:1709 | doSpaceAnalyzer | message | "Índice não concluído" |
| 94 | src/app/main.cpp:1715 | doSpaceAnalyzer | message | "Análise não concluída" |
| 95 | src/app/main.cpp:1719 | doSpaceAnalyzer | message | "Análise não concluída" |
| 96 | src/app/main.cpp:1723 | doSpaceAnalyzer | message | "Erro" |
| 97 | src/app/main.cpp:1726 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 98 | src/app/main.cpp:1734 | std::sort | modal | "Maiores itens" |
| 99 | src/app/main.cpp:1751 | doCopyMove | message | "Aviso" |
| 100 | src/app/main.cpp:1755 | doCopyMove | message | "Movimentação protegida" |
| 101 | src/app/main.cpp:1759 | doCopyMove | message | "Aviso" |
| 102 | src/app/main.cpp:1775 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 103 | src/app/main.cpp:1782 | doCopyMove | message | "Google Drive" |
| 104 | src/app/main.cpp:1853 | doCopyMove | message | "Cancelado" |
| 105 | src/app/main.cpp:1857 | doCopyMove | message | "Atenção" |
| 106 | src/app/main.cpp:1859 | doCopyMove | message | "Concluído" |
| 107 | src/app/main.cpp:1884 | doDelete | modal | "Apagar" |
| 108 | src/app/main.cpp:1885 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 109 | src/app/main.cpp:1890 | doDelete | message | "Atenção" |
| 110 | src/app/main.cpp:1893 | doDelete | modal | "Apagar" |
| 111 | src/app/main.cpp:1896 | doDelete | modal | "Pasta importante" |
| 112 | src/app/main.cpp:1907 | doDelete | message | "Exclusão incompleta" |
| 113 | src/app/main.cpp:1920 | doRename | message | "Nome inválido" |
| 114 | src/app/main.cpp:1923 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 115 | src/app/main.cpp:1924 | doRename | message | "Erro" |
| 116 | src/app/main.cpp:1926 | doRename | message | "Já existe" |
| 117 | src/app/main.cpp:1928 | doRename | message | "Erro" |
| 118 | src/app/main.cpp:1942 | doMkdir | message | "Nome inválido" |
| 119 | src/app/main.cpp:1944 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 120 | src/app/main.cpp:1946 | doMkdir | message | "Erro" |
| 121 | src/app/main.cpp:1948 | doMkdir | message | "Erro" |
| 122 | src/app/main.cpp:1962 | launchNro | message | "Não disponível" |
| 123 | src/app/main.cpp:1970 | launchNro | message | "Não foi possível abrir" |
| 124 | src/app/main.cpp:1984 | installNroFromSd | message | "Nome inválido" |
| 125 | src/app/main.cpp:1988 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 126 | src/app/main.cpp:2014 | installNroFromSd | drawProgressOverlay |  |
| 127 | src/app/main.cpp:2024 | installNroFromSd | message | "Homebrew instalado" |
| 128 | src/app/main.cpp:2029 | installNroFromSd | message | "Instalação cancelada" |
| 129 | src/app/main.cpp:2031 | installNroFromSd | message | "Nome em uso" |
| 130 | src/app/main.cpp:2033 | installNroFromSd | message | "NRO inválido" |
| 131 | src/app/main.cpp:2036 | installNroFromSd | message | "Falha de leitura" |
| 132 | src/app/main.cpp:2038 | installNroFromSd | message | "Não foi possível instalar" |
| 133 | src/app/main.cpp:2049 | openCur | message | "Limite da navegação" |
| 134 | src/app/main.cpp:2065 | openCur | modal | "Arquivo ZIP" |
| 135 | src/app/main.cpp:2069 | openCur | message | "ZIP" |
| 136 | src/app/main.cpp:2078 | openCur | modal | "Homebrew (.nro)" |
| 137 | src/app/main.cpp:2084 | openCur | message | e.name |
| 138 | src/app/main.cpp:2086 | openCur | message | e.name |
| 139 | src/app/main.cpp:2132 | openFreshDrivePanel | message | "Google Drive" |
| 140 | src/app/main.cpp:2145 | logoutAll | message | "Google Drive" |
| 141 | src/app/main.cpp:2155 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 142 | src/app/main.cpp:2210 | cloudMenu | modal | "Google Drive e conta" |
| 143 | src/app/main.cpp:2217 | cloudMenu | message | "Conta preservada" |
| 144 | src/app/main.cpp:2224 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 145 | src/app/main.cpp:2226 | cloudMenu | message | "Google Drive" |
| 146 | src/app/main.cpp:2231 | cloudMenu | modal | "Acesso simplificado" |
| 147 | src/app/main.cpp:2250 | cloudMenu | modal | "Remover da lista de adicionados" |
| 148 | src/app/main.cpp:2256 | cloudMenu | message | "Google Drive" |
| 149 | src/app/main.cpp:2267 | cloudMenu | message | "Google Drive" |
| 150 | src/app/main.cpp:2270 | cloudMenu | modal | "Desconectar conta" |
| 151 | src/app/main.cpp:2273 | cloudMenu | modal | "Trocar de conta" |
| 152 | src/app/main.cpp:2278 | cloudMenu | modal | "Esquecer esta conta" |
| 153 | src/app/main.cpp:2280 | cloudMenu | message | "Google Drive" |
| 154 | src/app/main.cpp:2289 | goToPath | message | "Pasta não encontrada" |
| 155 | src/app/main.cpp:2304 | clearFavorites | modal | "Limpar favoritos" |
| 156 | src/app/main.cpp:2309 | clearFavorites | message | "Favoritos preservados" |
| 157 | src/app/main.cpp:2315 | clearFavorites | message | "Favoritos preservados" |
| 158 | src/app/main.cpp:2321 | clearFavorites | message | "Favoritos" |
| 159 | src/app/main.cpp:2327 | favoritesList | message | "Favoritos" |
| 160 | src/app/main.cpp:2331 | favoritesList | modal | "Favoritos" |
| 161 | src/app/main.cpp:2335 | favoritesList | modal | baseName(g_favs\[r\]) |
| 162 | src/app/main.cpp:2348 | historyList | message | "Pastas recentes" |
| 163 | src/app/main.cpp:2353 | historyList | modal | "Pastas recentes" |
| 164 | src/app/main.cpp:2360 | historyList | modal | "Limpar o histórico" |
| 165 | src/app/main.cpp:2379 | favMenu | modal | "Favoritos e histórico" |
| 166 | src/app/main.cpp:2386 | favMenu | message | "Favoritos" |
| 167 | src/app/main.cpp:2390 | favMenu | message | "Favoritos" |
| 168 | src/app/main.cpp:2395 | favMenu | message | "Favoritos" |
| 169 | src/app/main.cpp:2413 | sortMenu | modal | "Ordenar e buscar" |
| 170 | src/app/main.cpp:2439 | sortMenu | message | "Diagnóstico de tamanhos" |
| 171 | src/app/main.cpp:2461 | selectionMenu | modal | "Opções de seleção" |
| 172 | src/app/main.cpp:2504 | enqueueTransfer | message | "Fila local" |
| 173 | src/app/main.cpp:2508 | enqueueTransfer | message | "Fila" |
| 174 | src/app/main.cpp:2510 | enqueueTransfer | message | "Fila" |
| 175 | src/app/main.cpp:2513 | enqueueTransfer | message | "Fila cheia" |
| 176 | src/app/main.cpp:2521 | enqueueTransfer | message | "Adicionado à fila" |
| 177 | src/app/main.cpp:2525 | runTransferQueue | message | "Fila vazia" |
| 178 | src/app/main.cpp:2554 | runTransferQueue | message | "Fila interrompida" |
| 179 | src/app/main.cpp:2556 | runTransferQueue | message | "Fila concluída" |
| 180 | src/app/main.cpp:2566 | transferQueueMenu | modal | "Fila de transferências" |
| 181 | src/app/main.cpp:2580 | transferQueueMenu | message | "Fila vazia" |
| 182 | src/app/main.cpp:2589 | transferQueueMenu | modal | "Tarefas pendentes" |
| 183 | src/app/main.cpp:2592 | transferQueueMenu | modal | "Limpar fila" |
| 184 | src/app/main.cpp:2595 | transferQueueMenu | message | "Fila limpa" |
| 185 | src/app/main.cpp:2602 | networkDiagnostic | message | "Diagnóstico de rede" |
| 186 | src/app/main.cpp:2604 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 187 | src/app/main.cpp:2613 | wifiMenu | modal | "Servidor FTP" |
| 188 | src/app/main.cpp:2624 | wifiMenu | modal | "Autorizar FTP" |
| 189 | src/app/main.cpp:2631 | wifiMenu | message | "FTP indisponível" |
| 190 | src/app/main.cpp:2634 | wifiMenu | modal | "Servidor FTP ativo" |
| 191 | src/app/main.cpp:2640 | wifiMenu | modal | "Parar servidor FTP" |
| 192 | src/app/main.cpp:2659 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2667 | downloadsMenu | message | "Downloads do Drive" |
| 194 | src/app/main.cpp:2676 | downloadsMenu | modal | "Downloads do Drive" |
| 195 | src/app/main.cpp:2685 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 196 | src/app/main.cpp:2690 | downloadsMenu | modal | "Download do Google Drive" |
| 197 | src/app/main.cpp:2713 | downloadsMenu | message | "Downloads do Drive" |
| 198 | src/app/main.cpp:2717 | downloadsMenu | message | "Downloads do Drive" |
| 199 | src/app/main.cpp:2770 | logsMenu | modal | "Migração e logs" |
| 200 | src/app/main.cpp:2776 | logsMenu | message | "Detalhes técnicos" |
| 201 | src/app/main.cpp:2782 | logsMenu | message | "Verificação adiada" |
| 202 | src/app/main.cpp:2806 | logsMenu | message | "Verificação da migração" |
| 203 | src/app/main.cpp:2810 | executablePath | message | "Caminho do NRO em execução" |
| 204 | src/app/main.cpp:2814 | buildMenu | modal | "Versão e diagnósticos" |
| 205 | src/app/main.cpp:2824 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 206 | src/app/main.cpp:2830 | buildMenu | message | "Cópias do aplicativo" |
| 207 | src/app/main.cpp:2842 | buildMenu | modal | "Cópias do aplicativo" |
| 208 | src/app/main.cpp:2854 | buildMenu | message | "Metadados da cópia" |
| 209 | src/app/main.cpp:2900 | performUpdateAction | message | "Consulta não executada" |
| 210 | src/app/main.cpp:2906 | performUpdateAction | modal | "Verificar atualizações" |
| 211 | src/app/main.cpp:2916 | performUpdateAction | message | "Notas da versão" |
| 212 | src/app/main.cpp:2918 | performUpdateAction | modal | "Baixar atualização" |
| 213 | src/app/main.cpp:2922 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:2929 | performUpdateAction | message | "Instalação bloqueada" |
| 215 | src/app/main.cpp:2932 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:2934 | performUpdateAction | message | "Canal diferente" |
| 217 | src/app/main.cpp:2935 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 218 | src/app/main.cpp:2942 | performUpdateAction | message | "Auxiliar inválido" |
| 219 | src/app/main.cpp:2956 | performUpdateAction | message | "Rollback" |
| 220 | src/app/main.cpp:2965 | performUpdateAction | message | "Atualizações" |
| 221 | src/app/main.cpp:2967 | performUpdateAction | modal | "Canal de atualização" |
| 222 | src/app/main.cpp:2973 | performUpdateAction | message | "Atualizações" |
| 223 | src/app/main.cpp:2983 | updatesMenu | modal | "Atualizações" |
| 224 | src/app/main.cpp:3001 | updatesMenu | message | "Informações técnicas" |
| 225 | src/app/main.cpp:3005 | updatesMenu | modal | "Download e instalação" |
| 226 | src/app/main.cpp:3031 | extractSelectedZips | message | "ZIP" |
| 227 | src/app/main.cpp:3037 | extractSelectedZips | message | "ZIP" |
| 228 | src/app/main.cpp:3042 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 229 | src/app/main.cpp:3047 | extractSelectedZips | message | "ZIP" |
| 230 | src/app/main.cpp:3071 | filesAndFoldersMenu | modal | "Painel atual" |
| 231 | src/app/main.cpp:3082 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 232 | src/app/main.cpp:3086 | filesAndFoldersMenu | message | "Pasta atual" |
| 233 | src/app/main.cpp:3101 | transfersMenu | modal | "Transferências" |
| 234 | src/app/main.cpp:3151 | ~Reset | modal | "Conexões" |
| 235 | src/app/main.cpp:3162 | ~Reset | message | "Operação em andamento" |
| 236 | src/app/main.cpp:3175 | organizationMenu | modal | "Organização" |
| 237 | src/app/main.cpp:3207 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 238 | src/app/main.cpp:3215 | systemMenu | modal | "Sistema" |
| 239 | src/app/main.cpp:3233 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 240 | src/app/main.cpp:3309 | actionsMenu | modal | "Ações" |
| 241 | src/app/main.cpp:3312 | actionsMenu | modal | "Índice do microSD" |
| 242 | src/app/main.cpp:3328 | actionsMenu | message | "Seleção alterada" |
| 243 | src/app/main.cpp:3344 | actionsMenu | modal | "Compactar em ZIP" |
| 244 | src/app/main.cpp:3459 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 245 | src/app/main.cpp:3461 | initializeLocalUi | message | "Detalhes técnicos" |
| 246 | src/app/main.cpp:3544 | main | message | "Auxiliar nao iniciado" |
| 247 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 248 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 249 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 250 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 251 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 252 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 253 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 254 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 255 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 256 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 257 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 258 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 259 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 260 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 261 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 262 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 263 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 264 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 265 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 266 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 267 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 268 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 269 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 270 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 271 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 272 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 273 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 274 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 275 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 276 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 277 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 278 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 279 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 280 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 281 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 282 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 283 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 284 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 285 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 286 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 287 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 288 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 289 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 290 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 291 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 292 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 293 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 294 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 295 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 296 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
