# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:478 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:479 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:485 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:487 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:496 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui. Use Adicionar arquivos do meu Drive para exibi-los." |
| 6 | src/app/main.cpp:502 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:504 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui." |
| 8 | src/app/main.cpp:506 | drawPane | drawText | "Use Adicionar arquivos do meu Drive para exibi-los." |
| 9 | src/app/main.cpp:525 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:532 | drawPane | drawText | db |
| 11 | src/app/main.cpp:535 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:537 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:554 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 14 | src/app/main.cpp:555 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 15 | src/app/main.cpp:561 | drawMain | drawText | ftpStatus |
| 16 | src/app/main.cpp:581 | drawMain | drawText | selectionSummary |
| 17 | src/app/main.cpp:584 | drawMain | drawText | t |
| 18 | src/app/main.cpp:595 | drawMain | drawText | g_hint |
| 19 | src/app/main.cpp:598 | drawMain | drawText | notice |
| 20 | src/app/main.cpp:773 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:785 | message | modal | title |
| 22 | src/app/main.cpp:811 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:961 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:975 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1028 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1047 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1052 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1120 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1141 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1145 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1153 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1176 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1181 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 34 | src/app/main.cpp:1186 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Acesso simplificado", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1188 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 36 | src/app/main.cpp:1213 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive (acesso simplificado)" |
| 37 | src/app/main.cpp:1214 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 38 | src/app/main.cpp:1216 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1217 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 40 | src/app/main.cpp:1219 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1220 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 42 | src/app/main.cpp:1223 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 43 | src/app/main.cpp:1227 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1232 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 45 | src/app/main.cpp:1243 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1247 | addPickedFiles | message | "Adicionar arquivos" |
| 47 | src/app/main.cpp:1253 | addPickedFiles | message | "Adicionar arquivos" |
| 48 | src/app/main.cpp:1276 | addPickedFiles | drawText | "Adicionar arquivos do meu Drive" |
| 49 | src/app/main.cpp:1277 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 50 | src/app/main.cpp:1279 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1280 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 52 | src/app/main.cpp:1281 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 53 | src/app/main.cpp:1282 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 54 | src/app/main.cpp:1286 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 55 | src/app/main.cpp:1288 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1299 | addPickedFiles | message | "Adicionar arquivos" |
| 57 | src/app/main.cpp:1301 | addPickedFiles | message | "Adicionar arquivos" |
| 58 | src/app/main.cpp:1337 | toggleDrive | message | "Google Drive" |
| 59 | src/app/main.cpp:1471 | doExtractZip | message | "ZIP" |
| 60 | src/app/main.cpp:1474 | doExtractZip | message | "Espaço insuficiente" |
| 61 | src/app/main.cpp:1481 | doExtractZip | modal | "ZIP com senha" |
| 62 | src/app/main.cpp:1497 | doExtractZip | drawProgressOverlay |  |
| 63 | src/app/main.cpp:1508 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 64 | src/app/main.cpp:1510 | doExtractZip | message | "Concluído" |
| 65 | src/app/main.cpp:1516 | doCompressZip | message | "ZIP" |
| 66 | src/app/main.cpp:1535 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 67 | src/app/main.cpp:1540 | showZipInfo | message | "ZIP" |
| 68 | src/app/main.cpp:1541 | showZipInfo | message | baseName(zipPath) |
| 69 | src/app/main.cpp:1583 | openLocalRar | message | "RAR" |
| 70 | src/app/main.cpp:1591 | openLocalRar | modal | "Arquivo RAR" |
| 71 | src/app/main.cpp:1598 | openLocalRar | message | "RAR" |
| 72 | src/app/main.cpp:1620 | openLocalRar | drawProgressOverlay |  |
| 73 | src/app/main.cpp:1631 | openLocalRar | message | "Extração concluída" |
| 74 | src/app/main.cpp:1633 | openLocalRar | message | "Cancelado" |
| 75 | src/app/main.cpp:1635 | openLocalRar | message | "Senha não aceita" |
| 76 | src/app/main.cpp:1637 | openLocalRar | message | "RAR não compatível" |
| 77 | src/app/main.cpp:1639 | openLocalRar | message | "Destino já existe" |
| 78 | src/app/main.cpp:1641 | openLocalRar | message | "Erro ao gravar" |
| 79 | src/app/main.cpp:1643 | openLocalRar | message | "Erro ao extrair" |
| 80 | src/app/main.cpp:1713 | doProperties | message | title |
| 81 | src/app/main.cpp:1715 | doProperties | message | title |
| 82 | src/app/main.cpp:1727 | doProperties | message | "Cálculo não concluído" |
| 83 | src/app/main.cpp:1731 | doProperties | message | title |
| 84 | src/app/main.cpp:1736 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 85 | src/app/main.cpp:1743 | doSpaceAnalyzer | message | "Índice não concluído" |
| 86 | src/app/main.cpp:1749 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1753 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1757 | doSpaceAnalyzer | message | "Erro" |
| 89 | src/app/main.cpp:1760 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 90 | src/app/main.cpp:1768 | std::sort | modal | "Maiores itens" |
| 91 | src/app/main.cpp:1785 | doCopyMove | message | "Aviso" |
| 92 | src/app/main.cpp:1789 | doCopyMove | message | "Movimentação protegida" |
| 93 | src/app/main.cpp:1793 | doCopyMove | message | "Aviso" |
| 94 | src/app/main.cpp:1809 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 95 | src/app/main.cpp:1816 | doCopyMove | message | "Google Drive" |
| 96 | src/app/main.cpp:1831 | doCopyMove | message | "Cancelado" |
| 97 | src/app/main.cpp:1896 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:1900 | doCopyMove | message | "Atenção" |
| 99 | src/app/main.cpp:1902 | doCopyMove | message | "Concluído" |
| 100 | src/app/main.cpp:1927 | doDelete | modal | "Apagar" |
| 101 | src/app/main.cpp:1928 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 102 | src/app/main.cpp:1933 | doDelete | message | "Atenção" |
| 103 | src/app/main.cpp:1936 | doDelete | modal | "Apagar" |
| 104 | src/app/main.cpp:1939 | doDelete | modal | "Pasta importante" |
| 105 | src/app/main.cpp:1950 | doDelete | message | "Exclusão incompleta" |
| 106 | src/app/main.cpp:1963 | doRename | message | "Nome inválido" |
| 107 | src/app/main.cpp:1966 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 108 | src/app/main.cpp:1967 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:1969 | doRename | message | "Já existe" |
| 110 | src/app/main.cpp:1971 | doRename | message | "Erro" |
| 111 | src/app/main.cpp:1985 | doMkdir | message | "Nome inválido" |
| 112 | src/app/main.cpp:1987 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 113 | src/app/main.cpp:1989 | doMkdir | message | "Erro" |
| 114 | src/app/main.cpp:1991 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2005 | launchNro | message | "Não disponível" |
| 116 | src/app/main.cpp:2013 | launchNro | message | "Não foi possível abrir" |
| 117 | src/app/main.cpp:2027 | installNroFromSd | message | "Nome inválido" |
| 118 | src/app/main.cpp:2031 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 119 | src/app/main.cpp:2057 | installNroFromSd | drawProgressOverlay |  |
| 120 | src/app/main.cpp:2067 | installNroFromSd | message | "Homebrew instalado" |
| 121 | src/app/main.cpp:2072 | installNroFromSd | message | "Instalação cancelada" |
| 122 | src/app/main.cpp:2074 | installNroFromSd | message | "Nome em uso" |
| 123 | src/app/main.cpp:2076 | installNroFromSd | message | "NRO inválido" |
| 124 | src/app/main.cpp:2079 | installNroFromSd | message | "Falha de leitura" |
| 125 | src/app/main.cpp:2081 | installNroFromSd | message | "Não foi possível instalar" |
| 126 | src/app/main.cpp:2092 | openCur | message | "Limite da navegação" |
| 127 | src/app/main.cpp:2108 | openCur | modal | "Arquivo ZIP" |
| 128 | src/app/main.cpp:2112 | openCur | message | "ZIP" |
| 129 | src/app/main.cpp:2121 | openCur | modal | "Homebrew (.nro)" |
| 130 | src/app/main.cpp:2127 | openCur | message | e.name |
| 131 | src/app/main.cpp:2129 | openCur | message | e.name |
| 132 | src/app/main.cpp:2175 | openFreshDrivePanel | message | "Google Drive" |
| 133 | src/app/main.cpp:2188 | logoutAll | message | "Google Drive" |
| 134 | src/app/main.cpp:2198 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 135 | src/app/main.cpp:2250 | cloudMenu | modal | "Google Drive e conta" |
| 136 | src/app/main.cpp:2257 | cloudMenu | message | "Conta preservada" |
| 137 | src/app/main.cpp:2264 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 138 | src/app/main.cpp:2266 | cloudMenu | message | "Google Drive" |
| 139 | src/app/main.cpp:2271 | cloudMenu | modal | "Acesso simplificado" |
| 140 | src/app/main.cpp:2290 | cloudMenu | modal | "Remover da lista de adicionados" |
| 141 | src/app/main.cpp:2296 | cloudMenu | message | "Google Drive" |
| 142 | src/app/main.cpp:2304 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2307 | cloudMenu | modal | "Desconectar conta" |
| 144 | src/app/main.cpp:2310 | cloudMenu | modal | "Trocar de conta" |
| 145 | src/app/main.cpp:2315 | cloudMenu | modal | "Esquecer esta conta" |
| 146 | src/app/main.cpp:2317 | cloudMenu | message | "Google Drive" |
| 147 | src/app/main.cpp:2326 | goToPath | message | "Pasta não encontrada" |
| 148 | src/app/main.cpp:2341 | clearFavorites | modal | "Limpar favoritos" |
| 149 | src/app/main.cpp:2346 | clearFavorites | message | "Favoritos preservados" |
| 150 | src/app/main.cpp:2352 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2358 | clearFavorites | message | "Favoritos" |
| 152 | src/app/main.cpp:2364 | favoritesList | message | "Favoritos" |
| 153 | src/app/main.cpp:2368 | favoritesList | modal | "Favoritos" |
| 154 | src/app/main.cpp:2372 | favoritesList | modal | baseName(g_favs\[r\]) |
| 155 | src/app/main.cpp:2385 | historyList | message | "Pastas recentes" |
| 156 | src/app/main.cpp:2390 | historyList | modal | "Pastas recentes" |
| 157 | src/app/main.cpp:2397 | historyList | modal | "Limpar o histórico" |
| 158 | src/app/main.cpp:2416 | favMenu | modal | "Favoritos e histórico" |
| 159 | src/app/main.cpp:2423 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2427 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2432 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2450 | sortMenu | modal | "Ordenar e buscar" |
| 163 | src/app/main.cpp:2476 | sortMenu | message | "Diagnóstico de tamanhos" |
| 164 | src/app/main.cpp:2498 | selectionMenu | modal | "Opções de seleção" |
| 165 | src/app/main.cpp:2541 | enqueueTransfer | message | "Fila local" |
| 166 | src/app/main.cpp:2545 | enqueueTransfer | message | "Fila" |
| 167 | src/app/main.cpp:2547 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2550 | enqueueTransfer | message | "Fila cheia" |
| 169 | src/app/main.cpp:2558 | enqueueTransfer | message | "Adicionado à fila" |
| 170 | src/app/main.cpp:2562 | runTransferQueue | message | "Fila vazia" |
| 171 | src/app/main.cpp:2591 | runTransferQueue | message | "Fila interrompida" |
| 172 | src/app/main.cpp:2593 | runTransferQueue | message | "Fila concluída" |
| 173 | src/app/main.cpp:2603 | transferQueueMenu | modal | "Fila de transferências" |
| 174 | src/app/main.cpp:2617 | transferQueueMenu | message | "Fila vazia" |
| 175 | src/app/main.cpp:2626 | transferQueueMenu | modal | "Tarefas pendentes" |
| 176 | src/app/main.cpp:2629 | transferQueueMenu | modal | "Limpar fila" |
| 177 | src/app/main.cpp:2632 | transferQueueMenu | message | "Fila limpa" |
| 178 | src/app/main.cpp:2639 | networkDiagnostic | message | "Diagnóstico de rede" |
| 179 | src/app/main.cpp:2641 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 180 | src/app/main.cpp:2650 | wifiMenu | modal | "Servidor FTP" |
| 181 | src/app/main.cpp:2661 | wifiMenu | modal | "Autorizar FTP" |
| 182 | src/app/main.cpp:2668 | wifiMenu | message | "FTP indisponível" |
| 183 | src/app/main.cpp:2671 | wifiMenu | modal | "Servidor FTP ativo" |
| 184 | src/app/main.cpp:2677 | wifiMenu | modal | "Parar servidor FTP" |
| 185 | src/app/main.cpp:2696 | downloadsMenu | message | "Downloads do Drive" |
| 186 | src/app/main.cpp:2704 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2713 | downloadsMenu | modal | "Downloads do Drive" |
| 188 | src/app/main.cpp:2722 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 189 | src/app/main.cpp:2727 | downloadsMenu | modal | "Download do Google Drive" |
| 190 | src/app/main.cpp:2751 | downloadsMenu | message | "Downloads do Drive" |
| 191 | src/app/main.cpp:2755 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2808 | logsMenu | modal | "Migração e logs" |
| 193 | src/app/main.cpp:2814 | logsMenu | message | "Detalhes técnicos" |
| 194 | src/app/main.cpp:2820 | logsMenu | message | "Verificação adiada" |
| 195 | src/app/main.cpp:2844 | logsMenu | message | "Verificação da migração" |
| 196 | src/app/main.cpp:2848 | executablePath | message | "Caminho do NRO em execução" |
| 197 | src/app/main.cpp:2852 | buildMenu | modal | "Versão e diagnósticos" |
| 198 | src/app/main.cpp:2862 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 199 | src/app/main.cpp:2868 | buildMenu | message | "Cópias do aplicativo" |
| 200 | src/app/main.cpp:2880 | buildMenu | modal | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:2892 | buildMenu | message | "Metadados da cópia" |
| 202 | src/app/main.cpp:2938 | performUpdateAction | message | "Consulta não executada" |
| 203 | src/app/main.cpp:2944 | performUpdateAction | modal | "Verificar atualizações" |
| 204 | src/app/main.cpp:2954 | performUpdateAction | message | "Notas da versão" |
| 205 | src/app/main.cpp:2956 | performUpdateAction | modal | "Baixar atualização" |
| 206 | src/app/main.cpp:2960 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:2967 | performUpdateAction | message | "Instalação bloqueada" |
| 208 | src/app/main.cpp:2970 | performUpdateAction | message | "Atualizações" |
| 209 | src/app/main.cpp:2972 | performUpdateAction | message | "Canal diferente" |
| 210 | src/app/main.cpp:2973 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 211 | src/app/main.cpp:2980 | performUpdateAction | message | "Auxiliar inválido" |
| 212 | src/app/main.cpp:2994 | performUpdateAction | message | "Rollback" |
| 213 | src/app/main.cpp:3003 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:3005 | performUpdateAction | modal | "Canal de atualização" |
| 215 | src/app/main.cpp:3011 | performUpdateAction | message | "Atualizações" |
| 216 | src/app/main.cpp:3021 | updatesMenu | modal | "Atualizações" |
| 217 | src/app/main.cpp:3039 | updatesMenu | message | "Informações técnicas" |
| 218 | src/app/main.cpp:3043 | updatesMenu | modal | "Download e instalação" |
| 219 | src/app/main.cpp:3069 | extractSelectedZips | message | "ZIP" |
| 220 | src/app/main.cpp:3075 | extractSelectedZips | message | "ZIP" |
| 221 | src/app/main.cpp:3080 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 222 | src/app/main.cpp:3085 | extractSelectedZips | message | "ZIP" |
| 223 | src/app/main.cpp:3109 | filesAndFoldersMenu | modal | "Painel atual" |
| 224 | src/app/main.cpp:3120 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 225 | src/app/main.cpp:3124 | filesAndFoldersMenu | message | "Pasta atual" |
| 226 | src/app/main.cpp:3139 | transfersMenu | modal | "Transferências" |
| 227 | src/app/main.cpp:3189 | ~Reset | modal | "Conexões" |
| 228 | src/app/main.cpp:3200 | ~Reset | message | "Operação em andamento" |
| 229 | src/app/main.cpp:3213 | organizationMenu | modal | "Organização" |
| 230 | src/app/main.cpp:3245 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 231 | src/app/main.cpp:3254 | systemMenu | modal | "Sistema" |
| 232 | src/app/main.cpp:3278 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 233 | src/app/main.cpp:3354 | actionsMenu | modal | "Ações" |
| 234 | src/app/main.cpp:3357 | actionsMenu | modal | "Índice do microSD" |
| 235 | src/app/main.cpp:3373 | actionsMenu | message | "Seleção alterada" |
| 236 | src/app/main.cpp:3389 | actionsMenu | modal | "Compactar em ZIP" |
| 237 | src/app/main.cpp:3506 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 238 | src/app/main.cpp:3508 | initializeLocalUi | message | "Detalhes técnicos" |
| 239 | src/app/main.cpp:3591 | main | message | "Auxiliar nao iniciado" |
| 240 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 241 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 242 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 243 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 244 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 245 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 246 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 247 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 248 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 249 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 250 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 251 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 252 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 253 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 254 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 255 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 256 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 257 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 258 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 259 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 260 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 261 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 262 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 263 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 264 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 265 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 266 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 267 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 268 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 269 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 270 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 271 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 272 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 273 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 274 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 275 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 276 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 277 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 278 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 279 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 280 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 281 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 282 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 283 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 284 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 285 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 286 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 287 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 288 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 289 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
