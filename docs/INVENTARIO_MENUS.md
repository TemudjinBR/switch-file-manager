# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:479 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:480 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:486 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:488 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:497 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui. Use Liberar novos arquivos no menu de conexão." |
| 6 | src/app/main.cpp:503 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:505 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui." |
| 8 | src/app/main.cpp:507 | drawPane | drawText | "Use Liberar novos arquivos no menu de conexão." |
| 9 | src/app/main.cpp:526 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:533 | drawPane | drawText | db |
| 11 | src/app/main.cpp:536 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:538 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:555 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 14 | src/app/main.cpp:556 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 15 | src/app/main.cpp:562 | drawMain | drawText | ftpStatus |
| 16 | src/app/main.cpp:582 | drawMain | drawText | selectionSummary |
| 17 | src/app/main.cpp:585 | drawMain | drawText | t |
| 18 | src/app/main.cpp:596 | drawMain | drawText | g_hint |
| 19 | src/app/main.cpp:599 | drawMain | drawText | notice |
| 20 | src/app/main.cpp:774 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:786 | message | modal | title |
| 22 | src/app/main.cpp:812 | confirmLargeFile | modal | sfm::largefile::kTitle |
| 23 | src/app/main.cpp:976 | tickProgress | message | "Detalhes da transferência" |
| 24 | src/app/main.cpp:990 | tickProgress | drawProgressOverlay |  |
| 25 | src/app/main.cpp:1043 | driveNetworkPump | message | "Detalhes da operação" |
| 26 | src/app/main.cpp:1062 | awaitDrivePreparation | message | "Configuração protegida" |
| 27 | src/app/main.cpp:1067 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 28 | src/app/main.cpp:1136 | reloadBoth | modal | "Retomada indisponivel" |
| 29 | src/app/main.cpp:1157 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 30 | src/app/main.cpp:1161 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1169 | driveLoad | message | "Google Drive" |
| 32 | src/app/main.cpp:1192 | ensureDriveLoginSimple | message | "Sem rede" |
| 33 | src/app/main.cpp:1197 | ensureDriveLoginSimple | message | "Conectar" |
| 34 | src/app/main.cpp:1202 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Conectar", "Gerando o código de entrada..."} |
| 35 | src/app/main.cpp:1204 | ensureDriveLoginSimple | message | "Conectar" |
| 36 | src/app/main.cpp:1233 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive" |
| 37 | src/app/main.cpp:1234 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 38 | src/app/main.cpp:1236 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 39 | src/app/main.cpp:1237 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 40 | src/app/main.cpp:1239 | ensureDriveLoginSimple | drawText | info.userCode |
| 41 | src/app/main.cpp:1240 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 42 | src/app/main.cpp:1243 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 43 | src/app/main.cpp:1247 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 44 | src/app/main.cpp:1252 | ensureDriveLoginSimple | message | "Conectar" |
| 45 | src/app/main.cpp:1263 | addPickedFiles | message | "Sem rede" |
| 46 | src/app/main.cpp:1267 | addPickedFiles | message | "Liberar arquivos" |
| 47 | src/app/main.cpp:1273 | addPickedFiles | message | "Liberar arquivos" |
| 48 | src/app/main.cpp:1302 | addPickedFiles | drawText | "Liberar novos arquivos" |
| 49 | src/app/main.cpp:1303 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 50 | src/app/main.cpp:1305 | addPickedFiles | drawText | url |
| 51 | src/app/main.cpp:1306 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 52 | src/app/main.cpp:1307 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 53 | src/app/main.cpp:1308 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 54 | src/app/main.cpp:1312 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 55 | src/app/main.cpp:1314 | addPickedFiles | drawText | "B  Cancelar" |
| 56 | src/app/main.cpp:1325 | addPickedFiles | message | "Liberar arquivos" |
| 57 | src/app/main.cpp:1327 | addPickedFiles | message | "Liberar arquivos" |
| 58 | src/app/main.cpp:1336 | offerFirstDriveFiles | modal | "Escolha seus arquivos" |
| 59 | src/app/main.cpp:1375 | toggleDrive | message | "Google Drive" |
| 60 | src/app/main.cpp:1509 | doExtractZip | message | "ZIP" |
| 61 | src/app/main.cpp:1512 | doExtractZip | message | "Espaço insuficiente" |
| 62 | src/app/main.cpp:1519 | doExtractZip | modal | "ZIP com senha" |
| 63 | src/app/main.cpp:1535 | doExtractZip | drawProgressOverlay |  |
| 64 | src/app/main.cpp:1546 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 65 | src/app/main.cpp:1548 | doExtractZip | message | "Concluído" |
| 66 | src/app/main.cpp:1554 | doCompressZip | message | "ZIP" |
| 67 | src/app/main.cpp:1573 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 68 | src/app/main.cpp:1578 | showZipInfo | message | "ZIP" |
| 69 | src/app/main.cpp:1579 | showZipInfo | message | baseName(zipPath) |
| 70 | src/app/main.cpp:1621 | openLocalRar | message | "RAR" |
| 71 | src/app/main.cpp:1629 | openLocalRar | modal | "Arquivo RAR" |
| 72 | src/app/main.cpp:1636 | openLocalRar | message | "RAR" |
| 73 | src/app/main.cpp:1658 | openLocalRar | drawProgressOverlay |  |
| 74 | src/app/main.cpp:1669 | openLocalRar | message | "Extração concluída" |
| 75 | src/app/main.cpp:1671 | openLocalRar | message | "Cancelado" |
| 76 | src/app/main.cpp:1673 | openLocalRar | message | "Senha não aceita" |
| 77 | src/app/main.cpp:1675 | openLocalRar | message | "RAR não compatível" |
| 78 | src/app/main.cpp:1677 | openLocalRar | message | "Destino já existe" |
| 79 | src/app/main.cpp:1679 | openLocalRar | message | "Erro ao gravar" |
| 80 | src/app/main.cpp:1681 | openLocalRar | message | "Erro ao extrair" |
| 81 | src/app/main.cpp:1751 | doProperties | message | title |
| 82 | src/app/main.cpp:1753 | doProperties | message | title |
| 83 | src/app/main.cpp:1765 | doProperties | message | "Cálculo não concluído" |
| 84 | src/app/main.cpp:1769 | doProperties | message | title |
| 85 | src/app/main.cpp:1774 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 86 | src/app/main.cpp:1781 | doSpaceAnalyzer | message | "Índice não concluído" |
| 87 | src/app/main.cpp:1787 | doSpaceAnalyzer | message | "Análise não concluída" |
| 88 | src/app/main.cpp:1791 | doSpaceAnalyzer | message | "Análise não concluída" |
| 89 | src/app/main.cpp:1795 | doSpaceAnalyzer | message | "Erro" |
| 90 | src/app/main.cpp:1798 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 91 | src/app/main.cpp:1806 | std::sort | modal | "Maiores itens" |
| 92 | src/app/main.cpp:1823 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1827 | doCopyMove | message | "Movimentação protegida" |
| 94 | src/app/main.cpp:1831 | doCopyMove | message | "Aviso" |
| 95 | src/app/main.cpp:1848 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 96 | src/app/main.cpp:1855 | doCopyMove | message | "Google Drive" |
| 97 | src/app/main.cpp:1870 | doCopyMove | message | "Cancelado" |
| 98 | src/app/main.cpp:1935 | doCopyMove | message | "Cancelado" |
| 99 | src/app/main.cpp:1939 | doCopyMove | message | "Atenção" |
| 100 | src/app/main.cpp:1941 | doCopyMove | message | "Concluído" |
| 101 | src/app/main.cpp:1966 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:1967 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 103 | src/app/main.cpp:1972 | doDelete | message | "Atenção" |
| 104 | src/app/main.cpp:1975 | doDelete | modal | "Apagar" |
| 105 | src/app/main.cpp:1978 | doDelete | modal | "Pasta importante" |
| 106 | src/app/main.cpp:1989 | doDelete | message | "Exclusão incompleta" |
| 107 | src/app/main.cpp:2002 | doRename | message | "Nome inválido" |
| 108 | src/app/main.cpp:2005 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 109 | src/app/main.cpp:2006 | doRename | message | "Erro" |
| 110 | src/app/main.cpp:2008 | doRename | message | "Já existe" |
| 111 | src/app/main.cpp:2010 | doRename | message | "Erro" |
| 112 | src/app/main.cpp:2024 | doMkdir | message | "Nome inválido" |
| 113 | src/app/main.cpp:2026 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 114 | src/app/main.cpp:2028 | doMkdir | message | "Erro" |
| 115 | src/app/main.cpp:2030 | doMkdir | message | "Erro" |
| 116 | src/app/main.cpp:2044 | launchNro | message | "Não disponível" |
| 117 | src/app/main.cpp:2052 | launchNro | message | "Não foi possível abrir" |
| 118 | src/app/main.cpp:2066 | installNroFromSd | message | "Nome inválido" |
| 119 | src/app/main.cpp:2070 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 120 | src/app/main.cpp:2096 | installNroFromSd | drawProgressOverlay |  |
| 121 | src/app/main.cpp:2106 | installNroFromSd | message | "Homebrew instalado" |
| 122 | src/app/main.cpp:2111 | installNroFromSd | message | "Instalação cancelada" |
| 123 | src/app/main.cpp:2113 | installNroFromSd | message | "Nome em uso" |
| 124 | src/app/main.cpp:2115 | installNroFromSd | message | "NRO inválido" |
| 125 | src/app/main.cpp:2118 | installNroFromSd | message | "Falha de leitura" |
| 126 | src/app/main.cpp:2120 | installNroFromSd | message | "Não foi possível instalar" |
| 127 | src/app/main.cpp:2131 | openCur | message | "Limite da navegação" |
| 128 | src/app/main.cpp:2147 | openCur | modal | "Arquivo ZIP" |
| 129 | src/app/main.cpp:2151 | openCur | message | "ZIP" |
| 130 | src/app/main.cpp:2160 | openCur | modal | "Homebrew (.nro)" |
| 131 | src/app/main.cpp:2166 | openCur | message | e.name |
| 132 | src/app/main.cpp:2168 | openCur | message | e.name |
| 133 | src/app/main.cpp:2214 | openFreshDrivePanel | message | "Google Drive" |
| 134 | src/app/main.cpp:2227 | logoutAll | message | "Google Drive" |
| 135 | src/app/main.cpp:2237 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 136 | src/app/main.cpp:2289 | cloudMenu | modal | "Google Drive e conta" |
| 137 | src/app/main.cpp:2296 | cloudMenu | message | "Conta preservada" |
| 138 | src/app/main.cpp:2303 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 139 | src/app/main.cpp:2305 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2310 | cloudMenu | modal | "Conectar" |
| 141 | src/app/main.cpp:2329 | cloudMenu | modal | "Remover da lista de liberados" |
| 142 | src/app/main.cpp:2335 | cloudMenu | message | "Google Drive" |
| 143 | src/app/main.cpp:2343 | cloudMenu | message | "Google Drive" |
| 144 | src/app/main.cpp:2346 | cloudMenu | modal | "Desconectar conta" |
| 145 | src/app/main.cpp:2349 | cloudMenu | modal | "Trocar de conta" |
| 146 | src/app/main.cpp:2354 | cloudMenu | modal | "Esquecer esta conta" |
| 147 | src/app/main.cpp:2356 | cloudMenu | message | "Google Drive" |
| 148 | src/app/main.cpp:2365 | goToPath | message | "Pasta não encontrada" |
| 149 | src/app/main.cpp:2380 | clearFavorites | modal | "Limpar favoritos" |
| 150 | src/app/main.cpp:2385 | clearFavorites | message | "Favoritos preservados" |
| 151 | src/app/main.cpp:2391 | clearFavorites | message | "Favoritos preservados" |
| 152 | src/app/main.cpp:2397 | clearFavorites | message | "Favoritos" |
| 153 | src/app/main.cpp:2403 | favoritesList | message | "Favoritos" |
| 154 | src/app/main.cpp:2407 | favoritesList | modal | "Favoritos" |
| 155 | src/app/main.cpp:2411 | favoritesList | modal | baseName(g_favs\[r\]) |
| 156 | src/app/main.cpp:2424 | historyList | message | "Pastas recentes" |
| 157 | src/app/main.cpp:2429 | historyList | modal | "Pastas recentes" |
| 158 | src/app/main.cpp:2436 | historyList | modal | "Limpar o histórico" |
| 159 | src/app/main.cpp:2455 | favMenu | modal | "Favoritos e histórico" |
| 160 | src/app/main.cpp:2462 | favMenu | message | "Favoritos" |
| 161 | src/app/main.cpp:2466 | favMenu | message | "Favoritos" |
| 162 | src/app/main.cpp:2471 | favMenu | message | "Favoritos" |
| 163 | src/app/main.cpp:2489 | sortMenu | modal | "Ordenar e buscar" |
| 164 | src/app/main.cpp:2515 | sortMenu | message | "Diagnóstico de tamanhos" |
| 165 | src/app/main.cpp:2537 | selectionMenu | modal | "Opções de seleção" |
| 166 | src/app/main.cpp:2580 | enqueueTransfer | message | "Fila local" |
| 167 | src/app/main.cpp:2584 | enqueueTransfer | message | "Fila" |
| 168 | src/app/main.cpp:2586 | enqueueTransfer | message | "Fila" |
| 169 | src/app/main.cpp:2589 | enqueueTransfer | message | "Fila cheia" |
| 170 | src/app/main.cpp:2597 | enqueueTransfer | message | "Adicionado à fila" |
| 171 | src/app/main.cpp:2601 | runTransferQueue | message | "Fila vazia" |
| 172 | src/app/main.cpp:2630 | runTransferQueue | message | "Fila interrompida" |
| 173 | src/app/main.cpp:2632 | runTransferQueue | message | "Fila concluída" |
| 174 | src/app/main.cpp:2642 | transferQueueMenu | modal | "Fila de transferências" |
| 175 | src/app/main.cpp:2656 | transferQueueMenu | message | "Fila vazia" |
| 176 | src/app/main.cpp:2665 | transferQueueMenu | modal | "Tarefas pendentes" |
| 177 | src/app/main.cpp:2668 | transferQueueMenu | modal | "Limpar fila" |
| 178 | src/app/main.cpp:2671 | transferQueueMenu | message | "Fila limpa" |
| 179 | src/app/main.cpp:2678 | networkDiagnostic | message | "Diagnóstico de rede" |
| 180 | src/app/main.cpp:2680 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 181 | src/app/main.cpp:2691 | wifiMenu | modal | "Servidor FTP" |
| 182 | src/app/main.cpp:2702 | wifiMenu | modal | "Autorizar FTP" |
| 183 | src/app/main.cpp:2709 | wifiMenu | message | "FTP indisponível" |
| 184 | src/app/main.cpp:2714 | wifiMenu | modal | "Servidor FTP ativo" |
| 185 | src/app/main.cpp:2720 | wifiMenu | modal | "Parar servidor FTP" |
| 186 | src/app/main.cpp:2740 | downloadsMenu | message | "Downloads do Drive" |
| 187 | src/app/main.cpp:2748 | downloadsMenu | message | "Downloads do Drive" |
| 188 | src/app/main.cpp:2757 | downloadsMenu | modal | "Downloads do Drive" |
| 189 | src/app/main.cpp:2766 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 190 | src/app/main.cpp:2771 | downloadsMenu | modal | "Download do Google Drive" |
| 191 | src/app/main.cpp:2796 | downloadsMenu | message | "Downloads do Drive" |
| 192 | src/app/main.cpp:2800 | downloadsMenu | message | "Downloads do Drive" |
| 193 | src/app/main.cpp:2853 | logsMenu | modal | "Migração e logs" |
| 194 | src/app/main.cpp:2859 | logsMenu | message | "Detalhes técnicos" |
| 195 | src/app/main.cpp:2865 | logsMenu | message | "Verificação adiada" |
| 196 | src/app/main.cpp:2889 | logsMenu | message | "Verificação da migração" |
| 197 | src/app/main.cpp:2893 | executablePath | message | "Caminho do NRO em execução" |
| 198 | src/app/main.cpp:2897 | buildMenu | modal | "Versão e diagnósticos" |
| 199 | src/app/main.cpp:2907 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 200 | src/app/main.cpp:2913 | buildMenu | message | "Cópias do aplicativo" |
| 201 | src/app/main.cpp:2925 | buildMenu | modal | "Cópias do aplicativo" |
| 202 | src/app/main.cpp:2937 | buildMenu | message | "Metadados da cópia" |
| 203 | src/app/main.cpp:2983 | performUpdateAction | message | "Consulta não executada" |
| 204 | src/app/main.cpp:2989 | performUpdateAction | modal | "Verificar atualizações" |
| 205 | src/app/main.cpp:2999 | performUpdateAction | message | "Notas da versão" |
| 206 | src/app/main.cpp:3001 | performUpdateAction | modal | "Baixar atualização" |
| 207 | src/app/main.cpp:3005 | performUpdateAction | message | "Atualizações" |
| 208 | src/app/main.cpp:3012 | performUpdateAction | message | "Instalação bloqueada" |
| 209 | src/app/main.cpp:3015 | performUpdateAction | message | "Atualizações" |
| 210 | src/app/main.cpp:3017 | performUpdateAction | message | "Canal diferente" |
| 211 | src/app/main.cpp:3018 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 212 | src/app/main.cpp:3025 | performUpdateAction | message | "Auxiliar inválido" |
| 213 | src/app/main.cpp:3039 | performUpdateAction | message | "Rollback" |
| 214 | src/app/main.cpp:3048 | performUpdateAction | message | "Atualizações" |
| 215 | src/app/main.cpp:3050 | performUpdateAction | modal | "Canal de atualização" |
| 216 | src/app/main.cpp:3056 | performUpdateAction | message | "Atualizações" |
| 217 | src/app/main.cpp:3066 | updatesMenu | modal | "Atualizações" |
| 218 | src/app/main.cpp:3084 | updatesMenu | message | "Informações técnicas" |
| 219 | src/app/main.cpp:3088 | updatesMenu | modal | "Download e instalação" |
| 220 | src/app/main.cpp:3114 | extractSelectedZips | message | "ZIP" |
| 221 | src/app/main.cpp:3120 | extractSelectedZips | message | "ZIP" |
| 222 | src/app/main.cpp:3125 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 223 | src/app/main.cpp:3130 | extractSelectedZips | message | "ZIP" |
| 224 | src/app/main.cpp:3154 | filesAndFoldersMenu | modal | "Painel atual" |
| 225 | src/app/main.cpp:3165 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 226 | src/app/main.cpp:3169 | filesAndFoldersMenu | message | "Pasta atual" |
| 227 | src/app/main.cpp:3184 | transfersMenu | modal | "Transferências" |
| 228 | src/app/main.cpp:3234 | ~Reset | modal | "Conexões" |
| 229 | src/app/main.cpp:3245 | ~Reset | message | "Operação em andamento" |
| 230 | src/app/main.cpp:3258 | organizationMenu | modal | "Organização" |
| 231 | src/app/main.cpp:3290 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 232 | src/app/main.cpp:3299 | systemMenu | modal | "Sistema" |
| 233 | src/app/main.cpp:3323 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 234 | src/app/main.cpp:3399 | actionsMenu | modal | "Ações" |
| 235 | src/app/main.cpp:3402 | actionsMenu | modal | "Índice do microSD" |
| 236 | src/app/main.cpp:3418 | actionsMenu | message | "Seleção alterada" |
| 237 | src/app/main.cpp:3434 | actionsMenu | modal | "Compactar em ZIP" |
| 238 | src/app/main.cpp:3551 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 239 | src/app/main.cpp:3553 | initializeLocalUi | message | "Detalhes técnicos" |
| 240 | src/app/main.cpp:3636 | main | message | "Auxiliar nao iniciado" |
| 241 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 242 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 243 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 244 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 245 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 246 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 247 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 248 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 249 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 250 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 251 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 252 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 253 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 254 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 255 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 256 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 257 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 258 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 259 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 260 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 261 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 262 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 263 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 264 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 265 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 266 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 267 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 268 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 269 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 270 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 271 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 272 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 273 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 274 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 275 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 276 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 277 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 278 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 279 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 280 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 281 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 282 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 283 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 284 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 285 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 286 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 287 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 288 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 289 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 290 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
