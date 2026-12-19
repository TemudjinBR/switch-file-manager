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
| 48 | src/app/main.cpp:1205 | ensureDriveLoginSimple | drawText | "O aplicativo acessa só a pasta \"Switch File Manager\" do seu Drive. "                       "Senha só no site do Google, nunca aqui." |
| 49 | src/app/main.cpp:1208 | ensureDriveLoginSimple | drawText | "O código vale por " + std::to_string(remaining / 60) + " min " +                       std::to_string(remaining % 60) + " s. Aguardando confirmação..." |
| 50 | src/app/main.cpp:1212 | ensureDriveLoginSimple | drawText | "B  Cancelar" |
| 51 | src/app/main.cpp:1217 | ensureDriveLoginSimple | message | "Modo simples" |
| 52 | src/app/main.cpp:1239 | toggleDrive | message | "Google Drive" |
| 53 | src/app/main.cpp:1369 | doExtractZip | message | "ZIP" |
| 54 | src/app/main.cpp:1372 | doExtractZip | message | "Espaço insuficiente" |
| 55 | src/app/main.cpp:1377 | doExtractZip | modal | "ZIP com senha" |
| 56 | src/app/main.cpp:1393 | doExtractZip | drawProgressOverlay |  |
| 57 | src/app/main.cpp:1404 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 58 | src/app/main.cpp:1406 | doExtractZip | message | "Concluído" |
| 59 | src/app/main.cpp:1412 | doCompressZip | message | "ZIP" |
| 60 | src/app/main.cpp:1431 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 61 | src/app/main.cpp:1436 | showZipInfo | message | "ZIP" |
| 62 | src/app/main.cpp:1437 | showZipInfo | message | baseName(zipPath) |
| 63 | src/app/main.cpp:1479 | openLocalRar | message | "RAR" |
| 64 | src/app/main.cpp:1487 | openLocalRar | modal | "Arquivo RAR" |
| 65 | src/app/main.cpp:1492 | openLocalRar | message | "RAR" |
| 66 | src/app/main.cpp:1514 | openLocalRar | drawProgressOverlay |  |
| 67 | src/app/main.cpp:1525 | openLocalRar | message | "Extração concluída" |
| 68 | src/app/main.cpp:1527 | openLocalRar | message | "Cancelado" |
| 69 | src/app/main.cpp:1529 | openLocalRar | message | "Senha não aceita" |
| 70 | src/app/main.cpp:1531 | openLocalRar | message | "RAR não compatível" |
| 71 | src/app/main.cpp:1533 | openLocalRar | message | "Destino já existe" |
| 72 | src/app/main.cpp:1535 | openLocalRar | message | "Erro ao gravar" |
| 73 | src/app/main.cpp:1537 | openLocalRar | message | "Erro ao extrair" |
| 74 | src/app/main.cpp:1607 | doProperties | message | title |
| 75 | src/app/main.cpp:1609 | doProperties | message | title |
| 76 | src/app/main.cpp:1621 | doProperties | message | "Cálculo não concluído" |
| 77 | src/app/main.cpp:1625 | doProperties | message | title |
| 78 | src/app/main.cpp:1630 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 79 | src/app/main.cpp:1637 | doSpaceAnalyzer | message | "Índice não concluído" |
| 80 | src/app/main.cpp:1643 | doSpaceAnalyzer | message | "Análise não concluída" |
| 81 | src/app/main.cpp:1647 | doSpaceAnalyzer | message | "Análise não concluída" |
| 82 | src/app/main.cpp:1651 | doSpaceAnalyzer | message | "Erro" |
| 83 | src/app/main.cpp:1654 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 84 | src/app/main.cpp:1662 | std::sort | modal | "Maiores itens" |
| 85 | src/app/main.cpp:1679 | doCopyMove | message | "Aviso" |
| 86 | src/app/main.cpp:1683 | doCopyMove | message | "Movimentação protegida" |
| 87 | src/app/main.cpp:1687 | doCopyMove | message | "Aviso" |
| 88 | src/app/main.cpp:1703 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 89 | src/app/main.cpp:1710 | doCopyMove | message | "Google Drive" |
| 90 | src/app/main.cpp:1781 | doCopyMove | message | "Cancelado" |
| 91 | src/app/main.cpp:1785 | doCopyMove | message | "Atenção" |
| 92 | src/app/main.cpp:1787 | doCopyMove | message | "Concluído" |
| 93 | src/app/main.cpp:1812 | doDelete | modal | "Apagar" |
| 94 | src/app/main.cpp:1813 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 95 | src/app/main.cpp:1818 | doDelete | message | "Atenção" |
| 96 | src/app/main.cpp:1821 | doDelete | modal | "Apagar" |
| 97 | src/app/main.cpp:1824 | doDelete | modal | "Pasta importante" |
| 98 | src/app/main.cpp:1835 | doDelete | message | "Exclusão incompleta" |
| 99 | src/app/main.cpp:1848 | doRename | message | "Nome inválido" |
| 100 | src/app/main.cpp:1851 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 101 | src/app/main.cpp:1852 | doRename | message | "Erro" |
| 102 | src/app/main.cpp:1854 | doRename | message | "Já existe" |
| 103 | src/app/main.cpp:1856 | doRename | message | "Erro" |
| 104 | src/app/main.cpp:1870 | doMkdir | message | "Nome inválido" |
| 105 | src/app/main.cpp:1872 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 106 | src/app/main.cpp:1874 | doMkdir | message | "Erro" |
| 107 | src/app/main.cpp:1876 | doMkdir | message | "Erro" |
| 108 | src/app/main.cpp:1890 | launchNro | message | "Não disponível" |
| 109 | src/app/main.cpp:1898 | launchNro | message | "Não foi possível abrir" |
| 110 | src/app/main.cpp:1912 | installNroFromSd | message | "Nome inválido" |
| 111 | src/app/main.cpp:1916 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 112 | src/app/main.cpp:1942 | installNroFromSd | drawProgressOverlay |  |
| 113 | src/app/main.cpp:1952 | installNroFromSd | message | "Homebrew instalado" |
| 114 | src/app/main.cpp:1957 | installNroFromSd | message | "Instalação cancelada" |
| 115 | src/app/main.cpp:1959 | installNroFromSd | message | "Nome em uso" |
| 116 | src/app/main.cpp:1961 | installNroFromSd | message | "NRO inválido" |
| 117 | src/app/main.cpp:1964 | installNroFromSd | message | "Falha de leitura" |
| 118 | src/app/main.cpp:1966 | installNroFromSd | message | "Não foi possível instalar" |
| 119 | src/app/main.cpp:1977 | openCur | message | "Limite da navegação" |
| 120 | src/app/main.cpp:1993 | openCur | modal | "Arquivo ZIP" |
| 121 | src/app/main.cpp:1997 | openCur | message | "ZIP" |
| 122 | src/app/main.cpp:2006 | openCur | modal | "Homebrew (.nro)" |
| 123 | src/app/main.cpp:2012 | openCur | message | e.name |
| 124 | src/app/main.cpp:2014 | openCur | message | e.name |
| 125 | src/app/main.cpp:2060 | openFreshDrivePanel | message | "Google Drive" |
| 126 | src/app/main.cpp:2073 | logoutAll | message | "Google Drive" |
| 127 | src/app/main.cpp:2083 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 128 | src/app/main.cpp:2133 | cloudMenu | modal | "Google Drive e conta" |
| 129 | src/app/main.cpp:2140 | cloudMenu | message | "Conta preservada" |
| 130 | src/app/main.cpp:2147 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 131 | src/app/main.cpp:2149 | cloudMenu | message | "Google Drive" |
| 132 | src/app/main.cpp:2154 | cloudMenu | modal | "Entrar (modo simples)" |
| 133 | src/app/main.cpp:2169 | cloudMenu | message | "Google Drive" |
| 134 | src/app/main.cpp:2172 | cloudMenu | modal | "Desconectar conta" |
| 135 | src/app/main.cpp:2175 | cloudMenu | modal | "Trocar de conta" |
| 136 | src/app/main.cpp:2180 | cloudMenu | modal | "Esquecer esta conta" |
| 137 | src/app/main.cpp:2182 | cloudMenu | message | "Google Drive" |
| 138 | src/app/main.cpp:2191 | goToPath | message | "Pasta não encontrada" |
| 139 | src/app/main.cpp:2206 | clearFavorites | modal | "Limpar favoritos" |
| 140 | src/app/main.cpp:2211 | clearFavorites | message | "Favoritos preservados" |
| 141 | src/app/main.cpp:2217 | clearFavorites | message | "Favoritos preservados" |
| 142 | src/app/main.cpp:2223 | clearFavorites | message | "Favoritos" |
| 143 | src/app/main.cpp:2229 | favoritesList | message | "Favoritos" |
| 144 | src/app/main.cpp:2233 | favoritesList | modal | "Favoritos" |
| 145 | src/app/main.cpp:2237 | favoritesList | modal | baseName(g_favs\[r\]) |
| 146 | src/app/main.cpp:2250 | historyList | message | "Pastas recentes" |
| 147 | src/app/main.cpp:2255 | historyList | modal | "Pastas recentes" |
| 148 | src/app/main.cpp:2262 | historyList | modal | "Limpar o histórico" |
| 149 | src/app/main.cpp:2281 | favMenu | modal | "Favoritos e histórico" |
| 150 | src/app/main.cpp:2288 | favMenu | message | "Favoritos" |
| 151 | src/app/main.cpp:2292 | favMenu | message | "Favoritos" |
| 152 | src/app/main.cpp:2297 | favMenu | message | "Favoritos" |
| 153 | src/app/main.cpp:2315 | sortMenu | modal | "Ordenar e buscar" |
| 154 | src/app/main.cpp:2341 | sortMenu | message | "Diagnóstico de tamanhos" |
| 155 | src/app/main.cpp:2363 | selectionMenu | modal | "Seleção múltipla" |
| 156 | src/app/main.cpp:2406 | enqueueTransfer | message | "Fila local" |
| 157 | src/app/main.cpp:2410 | enqueueTransfer | message | "Fila" |
| 158 | src/app/main.cpp:2412 | enqueueTransfer | message | "Fila" |
| 159 | src/app/main.cpp:2415 | enqueueTransfer | message | "Fila cheia" |
| 160 | src/app/main.cpp:2423 | enqueueTransfer | message | "Adicionado à fila" |
| 161 | src/app/main.cpp:2427 | runTransferQueue | message | "Fila vazia" |
| 162 | src/app/main.cpp:2456 | runTransferQueue | message | "Fila interrompida" |
| 163 | src/app/main.cpp:2458 | runTransferQueue | message | "Fila concluída" |
| 164 | src/app/main.cpp:2468 | transferQueueMenu | modal | "Fila de transferências" |
| 165 | src/app/main.cpp:2482 | transferQueueMenu | message | "Fila vazia" |
| 166 | src/app/main.cpp:2491 | transferQueueMenu | modal | "Tarefas pendentes" |
| 167 | src/app/main.cpp:2494 | transferQueueMenu | modal | "Limpar fila" |
| 168 | src/app/main.cpp:2497 | transferQueueMenu | message | "Fila limpa" |
| 169 | src/app/main.cpp:2504 | networkDiagnostic | message | "Diagnóstico de rede" |
| 170 | src/app/main.cpp:2506 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 171 | src/app/main.cpp:2515 | wifiMenu | modal | "Servidor FTP" |
| 172 | src/app/main.cpp:2526 | wifiMenu | modal | "Autorizar FTP" |
| 173 | src/app/main.cpp:2533 | wifiMenu | message | "FTP indisponível" |
| 174 | src/app/main.cpp:2536 | wifiMenu | modal | "Servidor FTP ativo" |
| 175 | src/app/main.cpp:2542 | wifiMenu | modal | "Parar servidor FTP" |
| 176 | src/app/main.cpp:2561 | downloadsMenu | message | "Downloads do Drive" |
| 177 | src/app/main.cpp:2569 | downloadsMenu | message | "Downloads do Drive" |
| 178 | src/app/main.cpp:2578 | downloadsMenu | modal | "Downloads do Drive" |
| 179 | src/app/main.cpp:2587 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 180 | src/app/main.cpp:2592 | downloadsMenu | modal | "Download do Google Drive" |
| 181 | src/app/main.cpp:2615 | downloadsMenu | message | "Downloads do Drive" |
| 182 | src/app/main.cpp:2619 | downloadsMenu | message | "Downloads do Drive" |
| 183 | src/app/main.cpp:2672 | logsMenu | modal | "Migração e logs" |
| 184 | src/app/main.cpp:2678 | logsMenu | message | "Detalhes técnicos" |
| 185 | src/app/main.cpp:2684 | logsMenu | message | "Verificação adiada" |
| 186 | src/app/main.cpp:2708 | logsMenu | message | "Verificação da migração" |
| 187 | src/app/main.cpp:2712 | executablePath | message | "Caminho do NRO em execução" |
| 188 | src/app/main.cpp:2716 | buildMenu | modal | "Versão e diagnósticos" |
| 189 | src/app/main.cpp:2726 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 190 | src/app/main.cpp:2732 | buildMenu | message | "Cópias do aplicativo" |
| 191 | src/app/main.cpp:2744 | buildMenu | modal | "Cópias do aplicativo" |
| 192 | src/app/main.cpp:2756 | buildMenu | message | "Metadados da cópia" |
| 193 | src/app/main.cpp:2802 | performUpdateAction | message | "Consulta não executada" |
| 194 | src/app/main.cpp:2808 | performUpdateAction | modal | "Verificar atualizações" |
| 195 | src/app/main.cpp:2818 | performUpdateAction | message | "Notas da versão" |
| 196 | src/app/main.cpp:2820 | performUpdateAction | modal | "Baixar atualização" |
| 197 | src/app/main.cpp:2824 | performUpdateAction | message | "Atualizações" |
| 198 | src/app/main.cpp:2831 | performUpdateAction | message | "Instalação bloqueada" |
| 199 | src/app/main.cpp:2834 | performUpdateAction | message | "Atualizações" |
| 200 | src/app/main.cpp:2836 | performUpdateAction | message | "Canal diferente" |
| 201 | src/app/main.cpp:2837 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 202 | src/app/main.cpp:2844 | performUpdateAction | message | "Auxiliar inválido" |
| 203 | src/app/main.cpp:2858 | performUpdateAction | message | "Rollback" |
| 204 | src/app/main.cpp:2867 | performUpdateAction | message | "Atualizações" |
| 205 | src/app/main.cpp:2869 | performUpdateAction | modal | "Canal de atualização" |
| 206 | src/app/main.cpp:2875 | performUpdateAction | message | "Atualizações" |
| 207 | src/app/main.cpp:2885 | updatesMenu | modal | "Atualizações" |
| 208 | src/app/main.cpp:2903 | updatesMenu | message | "Informações técnicas" |
| 209 | src/app/main.cpp:2907 | updatesMenu | modal | "Download e instalação" |
| 210 | src/app/main.cpp:2933 | extractSelectedZips | message | "ZIP" |
| 211 | src/app/main.cpp:2939 | extractSelectedZips | message | "ZIP" |
| 212 | src/app/main.cpp:2944 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 213 | src/app/main.cpp:2949 | extractSelectedZips | message | "ZIP" |
| 214 | src/app/main.cpp:2973 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 215 | src/app/main.cpp:2984 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 216 | src/app/main.cpp:2988 | filesAndFoldersMenu | message | "Pasta atual" |
| 217 | src/app/main.cpp:3003 | transfersMenu | modal | "Transferências" |
| 218 | src/app/main.cpp:3053 | ~Reset | modal | "Menu rápido" |
| 219 | src/app/main.cpp:3065 | ~Reset | message | "Operação em andamento" |
| 220 | src/app/main.cpp:3080 | organizationMenu | modal | "Organização" |
| 221 | src/app/main.cpp:3112 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 222 | src/app/main.cpp:3120 | systemMenu | modal | "Sistema" |
| 223 | src/app/main.cpp:3138 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 224 | src/app/main.cpp:3214 | actionsMenu | modal | "Ações" |
| 225 | src/app/main.cpp:3217 | actionsMenu | modal | "Índice do microSD" |
| 226 | src/app/main.cpp:3233 | actionsMenu | message | "Seleção alterada" |
| 227 | src/app/main.cpp:3249 | actionsMenu | modal | "Compactar em ZIP" |
| 228 | src/app/main.cpp:3364 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 229 | src/app/main.cpp:3366 | initializeLocalUi | message | "Detalhes técnicos" |
| 230 | src/app/main.cpp:3449 | main | message | "Auxiliar nao iniciado" |
| 231 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 232 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 233 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 234 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 235 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 236 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 237 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 238 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 239 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 240 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 241 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 242 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 243 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 244 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 245 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 246 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 247 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 248 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 249 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 250 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 251 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 252 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 253 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 254 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 255 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 256 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 257 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 258 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 259 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 260 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 261 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 262 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 263 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 264 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 265 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 266 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 267 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 268 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 269 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 270 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 271 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 272 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 273 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 274 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 275 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 276 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 277 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 278 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 279 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 280 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
