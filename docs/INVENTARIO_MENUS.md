# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:477 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:478 | drawPane | drawText | x < 640 ? "\[L\]" : "\[R\]" |
| 3 | src/app/main.cpp:484 | drawPane | drawText | r3 |
| 4 | src/app/main.cpp:486 | drawPane | drawText | p.path |
| 5 | src/app/main.cpp:495 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui. Use Adicionar arquivos do meu Drive para exibi-los." |
| 6 | src/app/main.cpp:501 | drawPane | drawText | "Pasta vazia" |
| 7 | src/app/main.cpp:503 | drawPane | drawText | "Arquivos enviados pelo site ou app do Drive não aparecem aqui." |
| 8 | src/app/main.cpp:505 | drawPane | drawText | "Use Adicionar arquivos do meu Drive para exibi-los." |
| 9 | src/app/main.cpp:524 | drawPane | drawText | e.name |
| 10 | src/app/main.cpp:531 | drawPane | drawText | db |
| 11 | src/app/main.cpp:534 | drawPane | drawText | "Google" |
| 12 | src/app/main.cpp:536 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 13 | src/app/main.cpp:553 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 14 | src/app/main.cpp:554 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 15 | src/app/main.cpp:560 | drawMain | drawText | ftpStatus |
| 16 | src/app/main.cpp:580 | drawMain | drawText | selectionSummary |
| 17 | src/app/main.cpp:583 | drawMain | drawText | t |
| 18 | src/app/main.cpp:594 | drawMain | drawText | g_hint |
| 19 | src/app/main.cpp:597 | drawMain | drawText | notice |
| 20 | src/app/main.cpp:772 | requestExit | modal | "Sair do aplicativo?" |
| 21 | src/app/main.cpp:784 | message | modal | title |
| 22 | src/app/main.cpp:906 | tickProgress | message | "Detalhes da transferência" |
| 23 | src/app/main.cpp:920 | tickProgress | drawProgressOverlay |  |
| 24 | src/app/main.cpp:973 | driveNetworkPump | message | "Detalhes da operação" |
| 25 | src/app/main.cpp:992 | awaitDrivePreparation | message | "Configuração protegida" |
| 26 | src/app/main.cpp:997 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 27 | src/app/main.cpp:1065 | reloadBoth | modal | "Retomada indisponivel" |
| 28 | src/app/main.cpp:1086 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 29 | src/app/main.cpp:1090 | driveLoad | message | "Google Drive" |
| 30 | src/app/main.cpp:1098 | driveLoad | message | "Google Drive" |
| 31 | src/app/main.cpp:1121 | ensureDriveLoginSimple | message | "Sem rede" |
| 32 | src/app/main.cpp:1126 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 33 | src/app/main.cpp:1131 | ensureDriveLoginSimple | showBusy | {"Google Drive", "Acesso simplificado", "Gerando o código de entrada..."} |
| 34 | src/app/main.cpp:1133 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 35 | src/app/main.cpp:1158 | ensureDriveLoginSimple | drawText | "Entrar no Google Drive (acesso simplificado)" |
| 36 | src/app/main.cpp:1159 | ensureDriveLoginSimple | drawText | "1. No celular, abra o navegador e acesse:" |
| 37 | src/app/main.cpp:1161 | ensureDriveLoginSimple | drawText | info.verificationUrl |
| 38 | src/app/main.cpp:1162 | ensureDriveLoginSimple | drawText | "2. Digite este código e autorize com a sua conta Google:" |
| 39 | src/app/main.cpp:1164 | ensureDriveLoginSimple | drawText | info.userCode |
| 40 | src/app/main.cpp:1165 | ensureDriveLoginSimple | drawText | "O aplicativo acessa a pasta \"Switch File Manager\" e os arquivos que você adicionar. "                       "Senha só no site do Google, nunca aqui." |
| 41 | src/app/main.cpp:1168 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 42 | src/app/main.cpp:1172 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 43 | src/app/main.cpp:1177 | ensureDriveLoginSimple | message | "Acesso simplificado" |
| 44 | src/app/main.cpp:1188 | addPickedFiles | message | "Sem rede" |
| 45 | src/app/main.cpp:1192 | addPickedFiles | message | "Adicionar arquivos" |
| 46 | src/app/main.cpp:1198 | addPickedFiles | message | "Adicionar arquivos" |
| 47 | src/app/main.cpp:1221 | addPickedFiles | drawText | "Adicionar arquivos do meu Drive" |
| 48 | src/app/main.cpp:1222 | addPickedFiles | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 49 | src/app/main.cpp:1224 | addPickedFiles | drawText | url |
| 50 | src/app/main.cpp:1225 | addPickedFiles | drawText | "2. Toque em Escolher arquivos e selecione no Google Drive." |
| 51 | src/app/main.cpp:1226 | addPickedFiles | drawText | "3. Copie o endereço da página de erro e cole na página." |
| 52 | src/app/main.cpp:1227 | addPickedFiles | drawText | "Só os arquivos escolhidos ficam acessíveis neste aplicativo. "                       "Senha só no site do Google, nunca aqui." |
| 53 | src/app/main.cpp:1231 | addPickedFiles | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 54 | src/app/main.cpp:1233 | addPickedFiles | drawText | "B  Cancelar" |
| 55 | src/app/main.cpp:1244 | addPickedFiles | message | "Adicionar arquivos" |
| 56 | src/app/main.cpp:1246 | addPickedFiles | message | "Adicionar arquivos" |
| 57 | src/app/main.cpp:1282 | toggleDrive | message | "Google Drive" |
| 58 | src/app/main.cpp:1412 | doExtractZip | message | "ZIP" |
| 59 | src/app/main.cpp:1415 | doExtractZip | message | "Espaço insuficiente" |
| 60 | src/app/main.cpp:1420 | doExtractZip | modal | "ZIP com senha" |
| 61 | src/app/main.cpp:1436 | doExtractZip | drawProgressOverlay |  |
| 62 | src/app/main.cpp:1447 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 63 | src/app/main.cpp:1449 | doExtractZip | message | "Concluído" |
| 64 | src/app/main.cpp:1455 | doCompressZip | message | "ZIP" |
| 65 | src/app/main.cpp:1474 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 66 | src/app/main.cpp:1479 | showZipInfo | message | "ZIP" |
| 67 | src/app/main.cpp:1480 | showZipInfo | message | baseName(zipPath) |
| 68 | src/app/main.cpp:1522 | openLocalRar | message | "RAR" |
| 69 | src/app/main.cpp:1530 | openLocalRar | modal | "Arquivo RAR" |
| 70 | src/app/main.cpp:1535 | openLocalRar | message | "RAR" |
| 71 | src/app/main.cpp:1557 | openLocalRar | drawProgressOverlay |  |
| 72 | src/app/main.cpp:1568 | openLocalRar | message | "Extração concluída" |
| 73 | src/app/main.cpp:1570 | openLocalRar | message | "Cancelado" |
| 74 | src/app/main.cpp:1572 | openLocalRar | message | "Senha não aceita" |
| 75 | src/app/main.cpp:1574 | openLocalRar | message | "RAR não compatível" |
| 76 | src/app/main.cpp:1576 | openLocalRar | message | "Destino já existe" |
| 77 | src/app/main.cpp:1578 | openLocalRar | message | "Erro ao gravar" |
| 78 | src/app/main.cpp:1580 | openLocalRar | message | "Erro ao extrair" |
| 79 | src/app/main.cpp:1650 | doProperties | message | title |
| 80 | src/app/main.cpp:1652 | doProperties | message | title |
| 81 | src/app/main.cpp:1664 | doProperties | message | "Cálculo não concluído" |
| 82 | src/app/main.cpp:1668 | doProperties | message | title |
| 83 | src/app/main.cpp:1673 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 84 | src/app/main.cpp:1680 | doSpaceAnalyzer | message | "Índice não concluído" |
| 85 | src/app/main.cpp:1686 | doSpaceAnalyzer | message | "Análise não concluída" |
| 86 | src/app/main.cpp:1690 | doSpaceAnalyzer | message | "Análise não concluída" |
| 87 | src/app/main.cpp:1694 | doSpaceAnalyzer | message | "Erro" |
| 88 | src/app/main.cpp:1697 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 89 | src/app/main.cpp:1705 | std::sort | modal | "Maiores itens" |
| 90 | src/app/main.cpp:1722 | doCopyMove | message | "Aviso" |
| 91 | src/app/main.cpp:1726 | doCopyMove | message | "Movimentação protegida" |
| 92 | src/app/main.cpp:1730 | doCopyMove | message | "Aviso" |
| 93 | src/app/main.cpp:1746 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 94 | src/app/main.cpp:1753 | doCopyMove | message | "Google Drive" |
| 95 | src/app/main.cpp:1824 | doCopyMove | message | "Cancelado" |
| 96 | src/app/main.cpp:1828 | doCopyMove | message | "Atenção" |
| 97 | src/app/main.cpp:1830 | doCopyMove | message | "Concluído" |
| 98 | src/app/main.cpp:1855 | doDelete | modal | "Apagar" |
| 99 | src/app/main.cpp:1856 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 100 | src/app/main.cpp:1861 | doDelete | message | "Atenção" |
| 101 | src/app/main.cpp:1864 | doDelete | modal | "Apagar" |
| 102 | src/app/main.cpp:1867 | doDelete | modal | "Pasta importante" |
| 103 | src/app/main.cpp:1878 | doDelete | message | "Exclusão incompleta" |
| 104 | src/app/main.cpp:1891 | doRename | message | "Nome inválido" |
| 105 | src/app/main.cpp:1894 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 106 | src/app/main.cpp:1895 | doRename | message | "Erro" |
| 107 | src/app/main.cpp:1897 | doRename | message | "Já existe" |
| 108 | src/app/main.cpp:1899 | doRename | message | "Erro" |
| 109 | src/app/main.cpp:1913 | doMkdir | message | "Nome inválido" |
| 110 | src/app/main.cpp:1915 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 111 | src/app/main.cpp:1917 | doMkdir | message | "Erro" |
| 112 | src/app/main.cpp:1919 | doMkdir | message | "Erro" |
| 113 | src/app/main.cpp:1933 | launchNro | message | "Não disponível" |
| 114 | src/app/main.cpp:1941 | launchNro | message | "Não foi possível abrir" |
| 115 | src/app/main.cpp:1955 | installNroFromSd | message | "Nome inválido" |
| 116 | src/app/main.cpp:1959 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 117 | src/app/main.cpp:1985 | installNroFromSd | drawProgressOverlay |  |
| 118 | src/app/main.cpp:1995 | installNroFromSd | message | "Homebrew instalado" |
| 119 | src/app/main.cpp:2000 | installNroFromSd | message | "Instalação cancelada" |
| 120 | src/app/main.cpp:2002 | installNroFromSd | message | "Nome em uso" |
| 121 | src/app/main.cpp:2004 | installNroFromSd | message | "NRO inválido" |
| 122 | src/app/main.cpp:2007 | installNroFromSd | message | "Falha de leitura" |
| 123 | src/app/main.cpp:2009 | installNroFromSd | message | "Não foi possível instalar" |
| 124 | src/app/main.cpp:2020 | openCur | message | "Limite da navegação" |
| 125 | src/app/main.cpp:2036 | openCur | modal | "Arquivo ZIP" |
| 126 | src/app/main.cpp:2040 | openCur | message | "ZIP" |
| 127 | src/app/main.cpp:2049 | openCur | modal | "Homebrew (.nro)" |
| 128 | src/app/main.cpp:2055 | openCur | message | e.name |
| 129 | src/app/main.cpp:2057 | openCur | message | e.name |
| 130 | src/app/main.cpp:2103 | openFreshDrivePanel | message | "Google Drive" |
| 131 | src/app/main.cpp:2116 | logoutAll | message | "Google Drive" |
| 132 | src/app/main.cpp:2126 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 133 | src/app/main.cpp:2178 | cloudMenu | modal | "Google Drive e conta" |
| 134 | src/app/main.cpp:2185 | cloudMenu | message | "Conta preservada" |
| 135 | src/app/main.cpp:2192 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 136 | src/app/main.cpp:2194 | cloudMenu | message | "Google Drive" |
| 137 | src/app/main.cpp:2199 | cloudMenu | modal | "Acesso simplificado" |
| 138 | src/app/main.cpp:2218 | cloudMenu | modal | "Remover da lista de adicionados" |
| 139 | src/app/main.cpp:2224 | cloudMenu | message | "Google Drive" |
| 140 | src/app/main.cpp:2232 | cloudMenu | message | "Google Drive" |
| 141 | src/app/main.cpp:2235 | cloudMenu | modal | "Desconectar conta" |
| 142 | src/app/main.cpp:2238 | cloudMenu | modal | "Trocar de conta" |
| 143 | src/app/main.cpp:2243 | cloudMenu | modal | "Esquecer esta conta" |
| 144 | src/app/main.cpp:2245 | cloudMenu | message | "Google Drive" |
| 145 | src/app/main.cpp:2254 | goToPath | message | "Pasta não encontrada" |
| 146 | src/app/main.cpp:2269 | clearFavorites | modal | "Limpar favoritos" |
| 147 | src/app/main.cpp:2274 | clearFavorites | message | "Favoritos preservados" |
| 148 | src/app/main.cpp:2280 | clearFavorites | message | "Favoritos preservados" |
| 149 | src/app/main.cpp:2286 | clearFavorites | message | "Favoritos" |
| 150 | src/app/main.cpp:2292 | favoritesList | message | "Favoritos" |
| 151 | src/app/main.cpp:2296 | favoritesList | modal | "Favoritos" |
| 152 | src/app/main.cpp:2300 | favoritesList | modal | baseName(g_favs\[r\]) |
| 153 | src/app/main.cpp:2313 | historyList | message | "Pastas recentes" |
| 154 | src/app/main.cpp:2318 | historyList | modal | "Pastas recentes" |
| 155 | src/app/main.cpp:2325 | historyList | modal | "Limpar o histórico" |
| 156 | src/app/main.cpp:2344 | favMenu | modal | "Favoritos e histórico" |
| 157 | src/app/main.cpp:2351 | favMenu | message | "Favoritos" |
| 158 | src/app/main.cpp:2355 | favMenu | message | "Favoritos" |
| 159 | src/app/main.cpp:2360 | favMenu | message | "Favoritos" |
| 160 | src/app/main.cpp:2378 | sortMenu | modal | "Ordenar e buscar" |
| 161 | src/app/main.cpp:2404 | sortMenu | message | "Diagnóstico de tamanhos" |
| 162 | src/app/main.cpp:2426 | selectionMenu | modal | "Opções de seleção" |
| 163 | src/app/main.cpp:2469 | enqueueTransfer | message | "Fila local" |
| 164 | src/app/main.cpp:2473 | enqueueTransfer | message | "Fila" |
| 165 | src/app/main.cpp:2475 | enqueueTransfer | message | "Fila" |
| 166 | src/app/main.cpp:2478 | enqueueTransfer | message | "Fila cheia" |
| 167 | src/app/main.cpp:2486 | enqueueTransfer | message | "Adicionado à fila" |
| 168 | src/app/main.cpp:2490 | runTransferQueue | message | "Fila vazia" |
| 169 | src/app/main.cpp:2519 | runTransferQueue | message | "Fila interrompida" |
| 170 | src/app/main.cpp:2521 | runTransferQueue | message | "Fila concluída" |
| 171 | src/app/main.cpp:2531 | transferQueueMenu | modal | "Fila de transferências" |
| 172 | src/app/main.cpp:2545 | transferQueueMenu | message | "Fila vazia" |
| 173 | src/app/main.cpp:2554 | transferQueueMenu | modal | "Tarefas pendentes" |
| 174 | src/app/main.cpp:2557 | transferQueueMenu | modal | "Limpar fila" |
| 175 | src/app/main.cpp:2560 | transferQueueMenu | message | "Fila limpa" |
| 176 | src/app/main.cpp:2567 | networkDiagnostic | message | "Diagnóstico de rede" |
| 177 | src/app/main.cpp:2569 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 178 | src/app/main.cpp:2578 | wifiMenu | modal | "Servidor FTP" |
| 179 | src/app/main.cpp:2589 | wifiMenu | modal | "Autorizar FTP" |
| 180 | src/app/main.cpp:2596 | wifiMenu | message | "FTP indisponível" |
| 181 | src/app/main.cpp:2599 | wifiMenu | modal | "Servidor FTP ativo" |
| 182 | src/app/main.cpp:2605 | wifiMenu | modal | "Parar servidor FTP" |
| 183 | src/app/main.cpp:2624 | downloadsMenu | message | "Downloads do Drive" |
| 184 | src/app/main.cpp:2632 | downloadsMenu | message | "Downloads do Drive" |
| 185 | src/app/main.cpp:2641 | downloadsMenu | modal | "Downloads do Drive" |
| 186 | src/app/main.cpp:2650 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 187 | src/app/main.cpp:2655 | downloadsMenu | modal | "Download do Google Drive" |
| 188 | src/app/main.cpp:2678 | downloadsMenu | message | "Downloads do Drive" |
| 189 | src/app/main.cpp:2682 | downloadsMenu | message | "Downloads do Drive" |
| 190 | src/app/main.cpp:2735 | logsMenu | modal | "Migração e logs" |
| 191 | src/app/main.cpp:2741 | logsMenu | message | "Detalhes técnicos" |
| 192 | src/app/main.cpp:2747 | logsMenu | message | "Verificação adiada" |
| 193 | src/app/main.cpp:2771 | logsMenu | message | "Verificação da migração" |
| 194 | src/app/main.cpp:2775 | executablePath | message | "Caminho do NRO em execução" |
| 195 | src/app/main.cpp:2779 | buildMenu | modal | "Versão e diagnósticos" |
| 196 | src/app/main.cpp:2789 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 197 | src/app/main.cpp:2795 | buildMenu | message | "Cópias do aplicativo" |
| 198 | src/app/main.cpp:2807 | buildMenu | modal | "Cópias do aplicativo" |
| 199 | src/app/main.cpp:2819 | buildMenu | message | "Metadados da cópia" |
| 200 | src/app/main.cpp:2865 | performUpdateAction | message | "Consulta não executada" |
| 201 | src/app/main.cpp:2871 | performUpdateAction | modal | "Verificar atualizações" |
| 202 | src/app/main.cpp:2881 | performUpdateAction | message | "Notas da versão" |
| 203 | src/app/main.cpp:2883 | performUpdateAction | modal | "Baixar atualização" |
| 204 | src/app/main.cpp:2887 | performUpdateAction | message | "Atualizações" |
| 205 | src/app/main.cpp:2894 | performUpdateAction | message | "Instalação bloqueada" |
| 206 | src/app/main.cpp:2897 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:2899 | performUpdateAction | message | "Canal diferente" |
| 208 | src/app/main.cpp:2900 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 209 | src/app/main.cpp:2907 | performUpdateAction | message | "Auxiliar inválido" |
| 210 | src/app/main.cpp:2921 | performUpdateAction | message | "Rollback" |
| 211 | src/app/main.cpp:2930 | performUpdateAction | message | "Atualizações" |
| 212 | src/app/main.cpp:2932 | performUpdateAction | modal | "Canal de atualização" |
| 213 | src/app/main.cpp:2938 | performUpdateAction | message | "Atualizações" |
| 214 | src/app/main.cpp:2948 | updatesMenu | modal | "Atualizações" |
| 215 | src/app/main.cpp:2966 | updatesMenu | message | "Informações técnicas" |
| 216 | src/app/main.cpp:2970 | updatesMenu | modal | "Download e instalação" |
| 217 | src/app/main.cpp:2996 | extractSelectedZips | message | "ZIP" |
| 218 | src/app/main.cpp:3002 | extractSelectedZips | message | "ZIP" |
| 219 | src/app/main.cpp:3007 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 220 | src/app/main.cpp:3012 | extractSelectedZips | message | "ZIP" |
| 221 | src/app/main.cpp:3036 | filesAndFoldersMenu | modal | "Painel atual" |
| 222 | src/app/main.cpp:3047 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 223 | src/app/main.cpp:3051 | filesAndFoldersMenu | message | "Pasta atual" |
| 224 | src/app/main.cpp:3066 | transfersMenu | modal | "Transferências" |
| 225 | src/app/main.cpp:3116 | ~Reset | modal | "Conexões" |
| 226 | src/app/main.cpp:3127 | ~Reset | message | "Operação em andamento" |
| 227 | src/app/main.cpp:3140 | organizationMenu | modal | "Organização" |
| 228 | src/app/main.cpp:3172 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 229 | src/app/main.cpp:3180 | systemMenu | modal | "Sistema" |
| 230 | src/app/main.cpp:3198 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 231 | src/app/main.cpp:3274 | actionsMenu | modal | "Ações" |
| 232 | src/app/main.cpp:3277 | actionsMenu | modal | "Índice do microSD" |
| 233 | src/app/main.cpp:3293 | actionsMenu | message | "Seleção alterada" |
| 234 | src/app/main.cpp:3309 | actionsMenu | modal | "Compactar em ZIP" |
| 235 | src/app/main.cpp:3426 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 236 | src/app/main.cpp:3428 | initializeLocalUi | message | "Detalhes técnicos" |
| 237 | src/app/main.cpp:3511 | main | message | "Auxiliar nao iniciado" |
| 238 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 239 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 240 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 241 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 242 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 243 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 244 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 245 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 246 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 247 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 248 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 249 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 250 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 251 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 252 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 253 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 254 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 255 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 256 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 257 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 258 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 259 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 260 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 261 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 262 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 263 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 264 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 265 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 266 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 267 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 268 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 269 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 270 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 271 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 272 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 273 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 274 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 275 | src/ui/menu_view.cpp:15 | drawFooter | drawText | navigation::footer\[i\].key |
| 276 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].label |
| 277 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 278 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 279 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 280 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 281 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 282 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 283 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 284 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 285 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 286 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 287 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
