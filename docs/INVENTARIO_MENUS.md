# Inventário automático de menus e mensagens

Gerado por `python3 scripts/menu_inventory.py`. Chamadas dinâmicas recebem também fixtures de nomes/caminhos longos nos testes do renderer real. Os testes não navegam em dados do proprietário.

Todos os `modal`/`message` usam `Dialog`: largura medida, páginas, seleção lógica e botões sempre visíveis. Progresso/esperas oferecem ZR para detalhes integrais; login oferece ZR para o último erro. Sobre e resumos dos painéis mantêm desenho específico, coberto pela prévia e testes próprios.

| ID | Fonte | Função | Tipo | Título/expressão |
| --- | --- | --- | --- | --- |
| 1 | src/app/main.cpp:467 | drawPane | drawText | sl |
| 2 | src/app/main.cpp:468 | drawPane | drawText | p.path |
| 3 | src/app/main.cpp:475 | drawPane | drawText | "Pasta vazia" |
| 4 | src/app/main.cpp:492 | drawPane | drawText | e.name |
| 5 | src/app/main.cpp:499 | drawPane | drawText | db |
| 6 | src/app/main.cpp:502 | drawPane | drawText | "Google" |
| 7 | src/app/main.cpp:504 | drawPane | drawText | e.sizeKnown ? fmtSize(e.size) : std::string("?") |
| 8 | src/app/main.cpp:521 | drawMain | drawText | "Switch File Manager v" SFM_VERSION |
| 9 | src/app/main.cpp:522 | drawMain | drawText | std::string("Build ") + SFM_BUILD_ID |
| 10 | src/app/main.cpp:528 | drawMain | drawText | ftpStatus |
| 11 | src/app/main.cpp:548 | drawMain | drawText | selectionSummary |
| 12 | src/app/main.cpp:551 | drawMain | drawText | t |
| 13 | src/app/main.cpp:562 | drawMain | drawText | g_hint |
| 14 | src/app/main.cpp:565 | drawMain | drawText | notice |
| 15 | src/app/main.cpp:740 | requestExit | modal | "Sair do aplicativo?" |
| 16 | src/app/main.cpp:752 | message | modal | title |
| 17 | src/app/main.cpp:874 | tickProgress | message | "Detalhes da transferência" |
| 18 | src/app/main.cpp:888 | tickProgress | drawProgressOverlay |  |
| 19 | src/app/main.cpp:941 | driveNetworkPump | message | "Detalhes da operação" |
| 20 | src/app/main.cpp:960 | awaitDrivePreparation | message | "Configuração protegida" |
| 21 | src/app/main.cpp:965 | awaitDrivePreparation | showBusy | {"Google Drive", "Preparando a conexão", "Restaurando a sessão salva em segundo plano..."} |
| 22 | src/app/main.cpp:1033 | reloadBoth | modal | "Retomada indisponivel" |
| 23 | src/app/main.cpp:1054 | driveLoad | showBusy | {"Google Drive", "Preparando seus arquivos para exibição", "Carregando informações do Google Drive..."} |
| 24 | src/app/main.cpp:1058 | driveLoad | message | "Google Drive" |
| 25 | src/app/main.cpp:1066 | driveLoad | message | "Google Drive" |
| 26 | src/app/main.cpp:1088 | ensureDriveLogin | message | "Sem rede" |
| 27 | src/app/main.cpp:1092 | ensureDriveLogin | showBusy | {"Google Drive", "Verificando a conexão", "Preparando a conexão com o serviço..."} |
| 28 | src/app/main.cpp:1097 | ensureDriveLogin | message | "Conta preservada" |
| 29 | src/app/main.cpp:1104 | ensureDriveLogin | message | "Erro" |
| 30 | src/app/main.cpp:1123 | ensureDriveLogin | message | "Diagnóstico do login Drive" |
| 31 | src/app/main.cpp:1135 | ensureDriveLogin | drawText | "Entrar no Google Drive" |
| 32 | src/app/main.cpp:1136 | ensureDriveLogin | drawText | "1. No celular (no mesmo Wi-Fi), abra o navegador e acesse:" |
| 33 | src/app/main.cpp:1138 | ensureDriveLogin | drawText | url |
| 34 | src/app/main.cpp:1139 | ensureDriveLogin | drawText | "2. Siga os passos que aparecem na página." |
| 35 | src/app/main.cpp:1140 | ensureDriveLogin | drawText | "3. Quando terminar, esta tela fecha sozinha." |
| 36 | src/app/main.cpp:1141 | ensureDriveLogin | drawText | fitText(fS, "Último erro: " + lastErr, bw - 72) |
| 37 | src/app/main.cpp:1143 | ensureDriveLogin | drawText | "ZR: erro completo" |
| 38 | src/app/main.cpp:1145 | ensureDriveLogin | drawText | "B  Cancelar" |
| 39 | src/app/main.cpp:1292 | doExtractZip | message | "ZIP" |
| 40 | src/app/main.cpp:1295 | doExtractZip | message | "Espaço insuficiente" |
| 41 | src/app/main.cpp:1300 | doExtractZip | modal | "ZIP com senha" |
| 42 | src/app/main.cpp:1316 | doExtractZip | drawProgressOverlay |  |
| 43 | src/app/main.cpp:1327 | doExtractZip | message | g_cancel ? "Cancelado" : "Erro ao extrair" |
| 44 | src/app/main.cpp:1329 | doExtractZip | message | "Concluído" |
| 45 | src/app/main.cpp:1335 | doCompressZip | message | "ZIP" |
| 46 | src/app/main.cpp:1354 | doCompressZip | message | g_cancel ? "Cancelado" : "Erro ao compactar" |
| 47 | src/app/main.cpp:1359 | showZipInfo | message | "ZIP" |
| 48 | src/app/main.cpp:1360 | showZipInfo | message | baseName(zipPath) |
| 49 | src/app/main.cpp:1402 | openLocalRar | message | "RAR" |
| 50 | src/app/main.cpp:1410 | openLocalRar | modal | "Arquivo RAR" |
| 51 | src/app/main.cpp:1415 | openLocalRar | message | "RAR" |
| 52 | src/app/main.cpp:1437 | openLocalRar | drawProgressOverlay |  |
| 53 | src/app/main.cpp:1448 | openLocalRar | message | "Extração concluída" |
| 54 | src/app/main.cpp:1450 | openLocalRar | message | "Cancelado" |
| 55 | src/app/main.cpp:1452 | openLocalRar | message | "Senha não aceita" |
| 56 | src/app/main.cpp:1454 | openLocalRar | message | "RAR não compatível" |
| 57 | src/app/main.cpp:1456 | openLocalRar | message | "Destino já existe" |
| 58 | src/app/main.cpp:1458 | openLocalRar | message | "Erro ao gravar" |
| 59 | src/app/main.cpp:1460 | openLocalRar | message | "Erro ao extrair" |
| 60 | src/app/main.cpp:1530 | doProperties | message | title |
| 61 | src/app/main.cpp:1532 | doProperties | message | title |
| 62 | src/app/main.cpp:1544 | doProperties | message | "Cálculo não concluído" |
| 63 | src/app/main.cpp:1548 | doProperties | message | title |
| 64 | src/app/main.cpp:1553 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 65 | src/app/main.cpp:1560 | doSpaceAnalyzer | message | "Índice não concluído" |
| 66 | src/app/main.cpp:1566 | doSpaceAnalyzer | message | "Análise não concluída" |
| 67 | src/app/main.cpp:1570 | doSpaceAnalyzer | message | "Análise não concluída" |
| 68 | src/app/main.cpp:1574 | doSpaceAnalyzer | message | "Erro" |
| 69 | src/app/main.cpp:1577 | doSpaceAnalyzer | message | "Espaço ocupado" |
| 70 | src/app/main.cpp:1585 | std::sort | modal | "Maiores itens" |
| 71 | src/app/main.cpp:1602 | doCopyMove | message | "Aviso" |
| 72 | src/app/main.cpp:1606 | doCopyMove | message | "Movimentação protegida" |
| 73 | src/app/main.cpp:1610 | doCopyMove | message | "Aviso" |
| 74 | src/app/main.cpp:1626 | doCopyMove | showBusy | {"Google Drive", "Calculando a transferência", "Conferindo pastas e arquivos selecionados..."} |
| 75 | src/app/main.cpp:1633 | doCopyMove | message | "Google Drive" |
| 76 | src/app/main.cpp:1704 | doCopyMove | message | "Cancelado" |
| 77 | src/app/main.cpp:1708 | doCopyMove | message | "Atenção" |
| 78 | src/app/main.cpp:1710 | doCopyMove | message | "Concluído" |
| 79 | src/app/main.cpp:1735 | doDelete | modal | "Apagar" |
| 80 | src/app/main.cpp:1736 | doDelete | showBusy | {"Exclusão", "Excluindo os itens selecionados", "Aguarde a conclusão da operação..."} |
| 81 | src/app/main.cpp:1741 | doDelete | message | "Atenção" |
| 82 | src/app/main.cpp:1744 | doDelete | modal | "Apagar" |
| 83 | src/app/main.cpp:1747 | doDelete | modal | "Pasta importante" |
| 84 | src/app/main.cpp:1758 | doDelete | message | "Exclusão incompleta" |
| 85 | src/app/main.cpp:1771 | doRename | message | "Nome inválido" |
| 86 | src/app/main.cpp:1774 | doRename | showBusy | {"Renomear", "Aplicando o novo nome", "Atualizando as informações do item..."} |
| 87 | src/app/main.cpp:1775 | doRename | message | "Erro" |
| 88 | src/app/main.cpp:1777 | doRename | message | "Já existe" |
| 89 | src/app/main.cpp:1779 | doRename | message | "Erro" |
| 90 | src/app/main.cpp:1793 | doMkdir | message | "Nome inválido" |
| 91 | src/app/main.cpp:1795 | doMkdir | showBusy | {"Nova pasta", "Criando a pasta solicitada", "Aguarde a conclusão da operação..."} |
| 92 | src/app/main.cpp:1797 | doMkdir | message | "Erro" |
| 93 | src/app/main.cpp:1799 | doMkdir | message | "Erro" |
| 94 | src/app/main.cpp:1813 | launchNro | message | "Não disponível" |
| 95 | src/app/main.cpp:1821 | launchNro | message | "Não foi possível abrir" |
| 96 | src/app/main.cpp:1835 | installNroFromSd | message | "Nome inválido" |
| 97 | src/app/main.cpp:1839 | installNroFromSd | modal | "Instalar homebrew para o Sphaira" |
| 98 | src/app/main.cpp:1865 | installNroFromSd | drawProgressOverlay |  |
| 99 | src/app/main.cpp:1875 | installNroFromSd | message | "Homebrew instalado" |
| 100 | src/app/main.cpp:1880 | installNroFromSd | message | "Instalação cancelada" |
| 101 | src/app/main.cpp:1882 | installNroFromSd | message | "Nome em uso" |
| 102 | src/app/main.cpp:1884 | installNroFromSd | message | "NRO inválido" |
| 103 | src/app/main.cpp:1887 | installNroFromSd | message | "Falha de leitura" |
| 104 | src/app/main.cpp:1889 | installNroFromSd | message | "Não foi possível instalar" |
| 105 | src/app/main.cpp:1900 | openCur | message | "Limite da navegação" |
| 106 | src/app/main.cpp:1916 | openCur | modal | "Arquivo ZIP" |
| 107 | src/app/main.cpp:1920 | openCur | message | "ZIP" |
| 108 | src/app/main.cpp:1929 | openCur | modal | "Homebrew (.nro)" |
| 109 | src/app/main.cpp:1935 | openCur | message | e.name |
| 110 | src/app/main.cpp:1937 | openCur | message | e.name |
| 111 | src/app/main.cpp:1992 | logoutAll | message | "Google Drive" |
| 112 | src/app/main.cpp:2002 | restoreDriveForMenu | showBusy | {"Google Drive", "Verificando a conexão", "Restaurando a sessão salva..."} |
| 113 | src/app/main.cpp:2037 | cloudMenu | modal | "Google Drive e conta" |
| 114 | src/app/main.cpp:2043 | cloudMenu | message | "Conta preservada" |
| 115 | src/app/main.cpp:2052 | cloudMenu | showBusy | {"Google Drive", "Verificando a conexão", "Reconectando a sessão salva..."} |
| 116 | src/app/main.cpp:2054 | cloudMenu | message | "Google Drive" |
| 117 | src/app/main.cpp:2058 | cloudMenu | message | "Google Drive" |
| 118 | src/app/main.cpp:2060 | cloudMenu | modal | "Desconectar conta" |
| 119 | src/app/main.cpp:2062 | cloudMenu | modal | "Trocar de conta" |
| 120 | src/app/main.cpp:2066 | cloudMenu | modal | "Esquecer esta conta" |
| 121 | src/app/main.cpp:2068 | cloudMenu | message | "Google Drive" |
| 122 | src/app/main.cpp:2076 | goToPath | message | "Pasta não encontrada" |
| 123 | src/app/main.cpp:2091 | clearFavorites | modal | "Limpar favoritos" |
| 124 | src/app/main.cpp:2096 | clearFavorites | message | "Favoritos preservados" |
| 125 | src/app/main.cpp:2102 | clearFavorites | message | "Favoritos preservados" |
| 126 | src/app/main.cpp:2108 | clearFavorites | message | "Favoritos" |
| 127 | src/app/main.cpp:2114 | favoritesList | message | "Favoritos" |
| 128 | src/app/main.cpp:2118 | favoritesList | modal | "Favoritos" |
| 129 | src/app/main.cpp:2122 | favoritesList | modal | baseName(g_favs\[r\]) |
| 130 | src/app/main.cpp:2135 | historyList | message | "Pastas recentes" |
| 131 | src/app/main.cpp:2140 | historyList | modal | "Pastas recentes" |
| 132 | src/app/main.cpp:2147 | historyList | modal | "Limpar o histórico" |
| 133 | src/app/main.cpp:2166 | favMenu | modal | "Favoritos e histórico" |
| 134 | src/app/main.cpp:2173 | favMenu | message | "Favoritos" |
| 135 | src/app/main.cpp:2177 | favMenu | message | "Favoritos" |
| 136 | src/app/main.cpp:2182 | favMenu | message | "Favoritos" |
| 137 | src/app/main.cpp:2200 | sortMenu | modal | "Ordenar e buscar" |
| 138 | src/app/main.cpp:2226 | sortMenu | message | "Diagnóstico de tamanhos" |
| 139 | src/app/main.cpp:2248 | selectionMenu | modal | "Seleção múltipla" |
| 140 | src/app/main.cpp:2291 | enqueueTransfer | message | "Fila local" |
| 141 | src/app/main.cpp:2295 | enqueueTransfer | message | "Fila" |
| 142 | src/app/main.cpp:2297 | enqueueTransfer | message | "Fila" |
| 143 | src/app/main.cpp:2300 | enqueueTransfer | message | "Fila cheia" |
| 144 | src/app/main.cpp:2308 | enqueueTransfer | message | "Adicionado à fila" |
| 145 | src/app/main.cpp:2312 | runTransferQueue | message | "Fila vazia" |
| 146 | src/app/main.cpp:2341 | runTransferQueue | message | "Fila interrompida" |
| 147 | src/app/main.cpp:2343 | runTransferQueue | message | "Fila concluída" |
| 148 | src/app/main.cpp:2353 | transferQueueMenu | modal | "Fila de transferências" |
| 149 | src/app/main.cpp:2367 | transferQueueMenu | message | "Fila vazia" |
| 150 | src/app/main.cpp:2376 | transferQueueMenu | modal | "Tarefas pendentes" |
| 151 | src/app/main.cpp:2379 | transferQueueMenu | modal | "Limpar fila" |
| 152 | src/app/main.cpp:2382 | transferQueueMenu | message | "Fila limpa" |
| 153 | src/app/main.cpp:2389 | networkDiagnostic | message | "Diagnóstico de rede" |
| 154 | src/app/main.cpp:2391 | networkDiagnostic | message | "Diagnóstico FTP / Drive" |
| 155 | src/app/main.cpp:2400 | wifiMenu | modal | "Servidor FTP" |
| 156 | src/app/main.cpp:2411 | wifiMenu | modal | "Autorizar FTP" |
| 157 | src/app/main.cpp:2418 | wifiMenu | message | "FTP indisponível" |
| 158 | src/app/main.cpp:2421 | wifiMenu | modal | "Servidor FTP ativo" |
| 159 | src/app/main.cpp:2427 | wifiMenu | modal | "Parar servidor FTP" |
| 160 | src/app/main.cpp:2446 | downloadsMenu | message | "Downloads do Drive" |
| 161 | src/app/main.cpp:2454 | downloadsMenu | message | "Downloads do Drive" |
| 162 | src/app/main.cpp:2463 | downloadsMenu | modal | "Downloads do Drive" |
| 163 | src/app/main.cpp:2472 | downloadsMenu | message | "Diagnóstico dos downloads" |
| 164 | src/app/main.cpp:2477 | downloadsMenu | modal | "Download do Google Drive" |
| 165 | src/app/main.cpp:2500 | downloadsMenu | message | "Downloads do Drive" |
| 166 | src/app/main.cpp:2504 | downloadsMenu | message | "Downloads do Drive" |
| 167 | src/app/main.cpp:2557 | logsMenu | modal | "Migração e logs" |
| 168 | src/app/main.cpp:2563 | logsMenu | message | "Detalhes técnicos" |
| 169 | src/app/main.cpp:2569 | logsMenu | message | "Verificação adiada" |
| 170 | src/app/main.cpp:2593 | logsMenu | message | "Verificação da migração" |
| 171 | src/app/main.cpp:2597 | executablePath | message | "Caminho do NRO em execução" |
| 172 | src/app/main.cpp:2601 | buildMenu | modal | "Versão e diagnósticos" |
| 173 | src/app/main.cpp:2611 | buildMenu | showBusy | {"Verificação de executáveis", "Conferindo as cópias encontradas", "Esta etapa apenas lê os arquivos."} |
| 174 | src/app/main.cpp:2617 | buildMenu | message | "Cópias do aplicativo" |
| 175 | src/app/main.cpp:2629 | buildMenu | modal | "Cópias do aplicativo" |
| 176 | src/app/main.cpp:2641 | buildMenu | message | "Metadados da cópia" |
| 177 | src/app/main.cpp:2687 | performUpdateAction | message | "Consulta não executada" |
| 178 | src/app/main.cpp:2693 | performUpdateAction | modal | "Verificar atualizações" |
| 179 | src/app/main.cpp:2703 | performUpdateAction | message | "Notas da versão" |
| 180 | src/app/main.cpp:2705 | performUpdateAction | modal | "Baixar atualização" |
| 181 | src/app/main.cpp:2709 | performUpdateAction | message | "Atualizações" |
| 182 | src/app/main.cpp:2716 | performUpdateAction | message | "Instalação bloqueada" |
| 183 | src/app/main.cpp:2719 | performUpdateAction | message | "Atualizações" |
| 184 | src/app/main.cpp:2721 | performUpdateAction | message | "Canal diferente" |
| 185 | src/app/main.cpp:2722 | performUpdateAction | modal | choice == 4 ? "Recuperar versão anterior" : "Instalar atualização" |
| 186 | src/app/main.cpp:2729 | performUpdateAction | message | "Auxiliar inválido" |
| 187 | src/app/main.cpp:2743 | performUpdateAction | message | "Rollback" |
| 188 | src/app/main.cpp:2752 | performUpdateAction | message | "Atualizações" |
| 189 | src/app/main.cpp:2754 | performUpdateAction | modal | "Canal de atualização" |
| 190 | src/app/main.cpp:2760 | performUpdateAction | message | "Atualizações" |
| 191 | src/app/main.cpp:2770 | updatesMenu | modal | "Atualizações" |
| 192 | src/app/main.cpp:2788 | updatesMenu | message | "Informações técnicas" |
| 193 | src/app/main.cpp:2792 | updatesMenu | modal | "Download e instalação" |
| 194 | src/app/main.cpp:2818 | extractSelectedZips | message | "ZIP" |
| 195 | src/app/main.cpp:2824 | extractSelectedZips | message | "ZIP" |
| 196 | src/app/main.cpp:2829 | extractSelectedZips | modal | "Extrair ZIP" + std::string(sources.size() > 1 ? "s" : "") |
| 197 | src/app/main.cpp:2834 | extractSelectedZips | message | "ZIP" |
| 198 | src/app/main.cpp:2858 | filesAndFoldersMenu | modal | "Arquivos e pastas" |
| 199 | src/app/main.cpp:2869 | filesAndFoldersMenu | message | "Espaço do microSD" |
| 200 | src/app/main.cpp:2873 | filesAndFoldersMenu | message | "Pasta atual" |
| 201 | src/app/main.cpp:2888 | transfersMenu | modal | "Transferências" |
| 202 | src/app/main.cpp:2938 | ~Reset | modal | "Menu rápido" |
| 203 | src/app/main.cpp:2950 | ~Reset | message | "Operação em andamento" |
| 204 | src/app/main.cpp:2965 | organizationMenu | modal | "Organização" |
| 205 | src/app/main.cpp:2997 | aboutScreen | drawAbout | {SFM_VERSION, SFM_BUILD_ID,             g_updates.prefs().channel == "stable" ? "ESTÁVEL" : "EXPERIMENTAL"} |
| 206 | src/app/main.cpp:3005 | systemMenu | modal | "Sistema" |
| 207 | src/app/main.cpp:3023 | globalMenu | modal | "Menu — v" SFM_VERSION |
| 208 | src/app/main.cpp:3099 | actionsMenu | modal | "Ações" |
| 209 | src/app/main.cpp:3102 | actionsMenu | modal | "Índice do microSD" |
| 210 | src/app/main.cpp:3118 | actionsMenu | message | "Seleção alterada" |
| 211 | src/app/main.cpp:3134 | actionsMenu | modal | "Compactar em ZIP" |
| 212 | src/app/main.cpp:3249 | initializeLocalUi | modal | "Preparação dos dados não concluída" |
| 213 | src/app/main.cpp:3251 | initializeLocalUi | message | "Detalhes técnicos" |
| 214 | src/app/main.cpp:3334 | main | message | "Auxiliar nao iniciado" |
| 215 | src/ui/about_view.cpp:32 | drawAbout | drawText | "Sobre o Switch File Manager" |
| 216 | src/ui/about_view.cpp:35 | drawAbout | drawText | "Gerenciador de arquivos para Nintendo Switch" |
| 217 | src/ui/about_view.cpp:37 | drawAbout | drawText | "Dois painéis \| microSD \| FTP \| ZIP" |
| 218 | src/ui/about_view.cpp:38 | drawAbout | drawText | "Google Drive experimental" |
| 219 | src/ui/about_view.cpp:39 | drawAbout | drawText | "Desenvolvedor: TemudjinBR" |
| 220 | src/ui/about_view.cpp:40 | drawAbout | drawText | "Versão: " + info.version + " (experimental)" |
| 221 | src/ui/about_view.cpp:41 | drawAbout | drawText | "Build: " + info.build |
| 222 | src/ui/about_view.cpp:42 | drawAbout | drawText | "Canal de atualizações: " + info.updateChannel |
| 223 | src/ui/about_view.cpp:43 | drawAbout | drawText | "github.com/TemudjinBR/switch-file-manager" |
| 224 | src/ui/about_view.cpp:47 | drawAbout | drawText | "Apoie o desenvolvimento" |
| 225 | src/ui/about_view.cpp:48 | drawAbout | drawText | "Contribuição voluntária, no valor que você escolher." |
| 226 | src/ui/about_view.cpp:50 | drawAbout | drawText | "O aplicativo continua gratuito, com todos os recursos." |
| 227 | src/ui/about_view.cpp:52 | drawAbout | drawText | "Beneficiário: Flavio Hessnauer Filho" |
| 228 | src/ui/about_view.cpp:53 | drawAbout | drawText | "QR Pix original. Confira o destinatário no seu banco." |
| 229 | src/ui/about_view.cpp:56 | drawAbout | drawText | "B  Voltar" |
| 230 | src/ui/dialog.cpp:166 | Dialog::draw | drawText | textWidth(fL, title_) > width - 56 ? "Detalhes" : title_ |
| 231 | src/ui/dialog.cpp:167 | Dialog::draw | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 232 | src/ui/dialog.cpp:177 | Dialog::draw | drawText | row.text |
| 233 | src/ui/dialog.cpp:181 | Dialog::draw | drawText | "O QUE ESTA OPÇÃO FAZ" |
| 234 | src/ui/dialog.cpp:187 | Dialog::draw | drawText | lines\[i\] |
| 235 | src/ui/dialog.cpp:189 | Dialog::draw | drawText | "↑/↓ opções \| ←/→ ou ZL/ZR páginas \| A confirmar/avançar" |
| 236 | src/ui/dialog.cpp:191 | Dialog::draw | drawText | "B  Voltar" |
| 237 | src/ui/dialog.cpp:193 | Dialog::draw | drawText | "← Anterior" |
| 238 | src/ui/dialog.cpp:195 | Dialog::draw | drawText | "Próxima →" |
| 239 | src/ui/guide.cpp:91 | Guide::draw | drawText | chapter < 0 ? "Ajuda e atalhos" : chapters\[chapter\].first |
| 240 | src/ui/guide.cpp:92 | Guide::draw | drawText | chapter < 0 ? "Escolha um cartão. Você pode ler sem alterar seus arquivos." : keys\[chapter\] |
| 241 | src/ui/guide.cpp:100 | Guide::draw | drawText | topics\[i\] |
| 242 | src/ui/guide.cpp:104 | wrapMeasured | drawText | lines\[row\] |
| 243 | src/ui/guide.cpp:111 | wrapMeasured | drawText | section.heading |
| 244 | src/ui/guide.cpp:113 | wrapMeasured | drawText | section.lines\[i\] |
| 245 | src/ui/guide.cpp:116 | wrapMeasured | drawText | "Página " + std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 246 | src/ui/guide.cpp:120 | wrapMeasured | drawText | "← Anterior" |
| 247 | src/ui/guide.cpp:121 | wrapMeasured | drawText | "Próxima →" |
| 248 | src/ui/guide.cpp:124 | wrapMeasured | drawText | chapter < 0 ? "B  Voltar" : "B  Assuntos" |
| 249 | src/ui/guide.cpp:125 | wrapMeasured | drawText | chapter < 0 ? "A abrir  •  Direcional / analógicos / toque" : "←/→ ou ZL/ZR: páginas" |
| 250 | src/ui/menu_view.cpp:9 | drawFooter | drawText | "?" |
| 251 | src/ui/menu_view.cpp:10 | drawFooter | drawText | "Ajuda e atalhos" |
| 252 | src/ui/menu_view.cpp:16 | drawFooter | drawText | navigation::footer\[i\].key |
| 253 | src/ui/menu_view.cpp:17 | drawFooter | drawText | navigation::footer\[i\].label |
| 254 | src/ui/operation_panel.cpp:97 | OperationPanel::draw | drawText | titleLines_\[i\] |
| 255 | src/ui/operation_panel.cpp:102 | OperationPanel::draw | drawText | pages\[page\]\[i\] |
| 256 | src/ui/operation_panel.cpp:110 | OperationPanel::draw | drawText | std::to_string(percentOverride >= 0 ? percentOverride : int(ratio * 100)) + "%" |
| 257 | src/ui/operation_panel.cpp:120 | OperationPanel::draw | drawText | text |
| 258 | src/ui/operation_panel.cpp:127 | OperationPanel::draw | drawText | std::to_string(page + 1) + "/" + std::to_string(pages.size()) |
| 259 | src/ui/operation_panel.cpp:131 | OperationPanel::draw | drawText | "ZR — Detalhes" |
| 260 | src/ui/splash_view.cpp:10 | drawSplash | drawText | "Switch File Manager" |
| 261 | src/ui/splash_view.cpp:11 | drawSplash | drawText | phase |
| 262 | src/ui/splash_view.cpp:14 | drawSplash | drawText | "Tempo decorrido: "+std::to_string(elapsed/60)+":"+(elapsed%60<10?"0":"")+std::to_string(elapsed%60) |
| 263 | src/ui/splash_view.cpp:15 | drawSplash | drawText | std::to_string(std::min(completed,total)*100/total)+"% — "+std::to_string(completed)+" de "+std::to_string(total)+" itens" |
| 264 | src/ui/splash_view.cpp:16 | drawSplash | drawText | tip |
