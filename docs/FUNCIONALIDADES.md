# Inventário completo de funcionalidades

## Atualização 0.11.0 — Google Drive só em Acesso simplificado

Na 0.11.0 o Google Drive funciona **somente pelo Acesso simplificado**
(`drive.file` + Google Picker, credencial do projeto embutida): pasta
própria do aplicativo para envios e arquivos escolhidos no Picker para
baixar, sem projeto/credencial do usuário e sem navegar o Drive
inteiro. O antigo acesso completo foi removido: a sessão antiga é
invalidada, o aplicativo pede novo login simplificado e nenhum arquivo
é apagado na migração (Drive nem microSD). **R3 alterna o painel ativo
entre Google Drive e cartão SD.** Avisos técnicos do índice persistente
de tamanhos ficam só no log. As seções abaixo preservam o histórico das
versões 0.10.x; onde elas divergirem desta nota, vale esta nota para a
0.11.0. Detalhes em [GOOGLE_DRIVE.md](GOOGLE_DRIVE.md).

## Referência corrente — 0.10.19 experimental

Base PR #7 (`72ca843de6c592013dd2de1811d7d9fddfc5c640`), branch `codex/legibilidade-drive-progresso-0-10-19`. [Correções de legibilidade, Drive e progresso](CORRECOES_UX_0_10_19.md) · [Relato físico 0.10.18](RESULTADOS_FISICOS_0_10_18.md) · [Checklist focado](CHECKLIST_UX_0_10_19.md). Preservar aprovações e ressalvas; origens legadas continuam sem teste físico. **Testes físicos antigos 6/tamanho e 19/FTP-persistência PENDENTES/SUSPENSOS**, sem convocação. As seções anteriores abaixo são históricas. Sem merge, Release, instalação ou exclusão de versões antigas.

## Candidata 0.10.16

**Detalhes de tamanhos (somente leitura)**, em Organização → Ordenar e buscar, mostra bytes do catálogo/descritor, origem dos valores e errno/Result, sem somar pastas recursivamente.

Correção dirigida de confirmação FTP e tamanho; [relatório atual](CORRECAO_FTP_ORDENACAO_0_10_16.md), com contrato físico 16/2/7 da 0.10.15. B e downloads/pausa/cancelamento aprovados preservados, sem funcionalidades futuras novas. O restante do inventário descreve recursos existentes e históricos.

## Estado atual — 0.10.15 experimental

O [relatório físico da 0.10.14](VALIDACAO_FISICA_0_10_14_FINAL.md) registra 81 aprovações; os resultados históricos nas tabelas abaixo não substituem esse consolidado. Correções da candidata: downloads/checkpoints/diagnósticos, menu hierárquico e páginas integrais, ordenação preservando foco, data remota, seleção avançada acessível também por Organização, FTP com destino/resultado explícito e estado offline/cache/notas do atualizador.

O [inventário de todos os pontos reais da UI](INVENTARIO_MENUS.md) é regenerado e verificado automaticamente. Testes de main.cpp/renderer/dados temporários constituem validação host, não homologação no Lite. [Entrega e limites](ESTABILIZACAO_0_10_15.md). Nenhuma nova função de acentuação de teclado, retomada de upload ou instalador de jogos.

O inventário de menus foi consolidado na **0.10.8 experimental**, revisão `97382fc` da Missão 2 no PR #1. A Missão 3 acrescentou persistência recuperável. Na **0.10.10 experimental**, a Missão 3.1 acrescenta gerenciamento de contas, sockets compartilhados e identificação de versão, preservando as demais categorias. O [catálogo para o usuário](../README.md#funcionalidades) apresenta os recursos; este documento permite conferi-los no código.

## Como ler os estados

- **Implementado:** existe no código com acionamento correspondente. Não significa estabilidade comprovada no console.
- **Experimental:** existe, mas possui falhas/limitações ou validação insuficiente; o Google Drive deve ser apresentado assim.
- **Planejado:** ainda indisponível. Fica no roadmap, sem ser contado no catálogo implementado.
- **Validação:** host automatizado, compilação devkitPro, teste físico e pendência física são estados separados. Testes da biblioteca não cobrem automaticamente toda a UI.

## Categorias, evidências e limites

| Categoria / estado | Implementação que deve ser examinada |
| --- | --- |
| Interface e navegação — implementado | [main.cpp](../src/app/main.cpp): `Pane`, `drawPane`, `drawMain`, `movePane`, `handleInput`, `modal`; [renderer.cpp](../src/ui/renderer.cpp). Dois painéis independentes, pastas antes dos arquivos, foco, rolagem, toque, navegação por páginas, nomes, tamanhos e data local no modo de ordenação correspondente. |
| Arquivos/pastas — implementado | `doCopyMove`, `doRename`, `doMkdir`, `doDelete`, `selection` em main; [operations.cpp](../src/storage/operations.cpp). Cópias, movimentação local com fallback verificado, criação, renomeação e exclusão. Progresso, bytes, arquivos, velocidade/estimativa quando disponíveis. |
| Seleção múltipla — implementado | `toggleMark`, `selectionMenu`, `Pane::marks`. Marcar todos visíveis, arquivos, pastas, inverter e limpar. As marcações de tipos são aditivas e respeitam o filtro; reload limpa as marcações. |
| Organização/localização — implementado | `Pane::sortItems`, `applyFilter`, `sortMenu`, `favMenu`, `favoritesList`, `historyList`, `historyAdd`. Nome/tamanho/data/tipo, inversão, filtro local, atualização, favoritos e até 15 caminhos recentes salvos. Estado de ordenação/filtro é de sessão. |
| Fila — implementado | `QueuedTransfer`, `enqueueTransfer`, `runTransferQueue`, `transferQueueMenu`, `QUEUE_LIMIT`. Até 20 tarefas, somente SD, copiar/mover, listar/executar/limpar e progresso. Em memória, sem persistência e sem transação de toda a tarefa. |
| Google Drive — experimental | [gdrive.cpp](../src/cloud/gdrive.cpp): `loadCreds`, `tokenRequest`, `refreshToken`, `loginServerStart/Poll/Stop`, `listFolder`, `downloadFile`, `uploadFile`, `createFolder`, `renameItem`, `trashItem`, `logout`; main: `ensureDriveLogin`, `driveLoad`, `scanDriveTree`, `dlTree`, `ulTree`, `toggleDrive`, `cloudMenu`, `logoutAll`. Na 0.11.0, só Acesso simplificado (`drive.file` + Google Picker, credencial do projeto embutida): pasta do aplicativo e arquivos escolhidos, baixar/enviar, renomear, lixeira, renovação e desconexão; sessão antiga do acesso completo removido é invalidada com novo login simplificado, sem apagar arquivos. Falha física relatada na 0.10.8; a 0.10.10 mantém a correção candidata e amplia os diagnósticos, ainda sem aprovação no hardware. Persistência isolada em [credential_store.cpp](../src/cloud/credential_store.cpp). |
| FTP — implementado | [wifi_transfer.cpp](../src/network/wifi_transfer.cpp): `start`, `serve`, `session`, transferências e contadores; main: `wifiMenu`, `modal`, `drawMain`. Porta 2121, quatro clientes no código, leitura/escrita anônima, ativo/passivo, REST de download, eventos e refresh local. |
| ZIP — implementado | [zipx.cpp](../src/archives/zipx.cpp): `inspect`, `compress`, `extract`; main: `extractSelectedZips`, `showZipInfo`, `doCompressZip`, `doExtractZip`. Seleção local, modos rápido/sem compressão, destino atual/oposto, estatísticas, senha detectada/itens ignorados, CRC e cancelamento. |
| Armazenamento/propriedades — implementado | `refreshSpace`, `propsText`, `doProperties`, `calcTree`, `doSpaceAnalyzer` em main. Total/livre/utilização SD, propriedades individuais e agregadas, arquivos/pastas, data quando disponível, até nove maiores itens imediatos. Totais podem ser incompletos; profundidade limitada no cálculo de propriedades. |
| Homebrew NRO — implementado | `endsWithNro`, `openCur`, `launchNro`, `envHasNextLoad`, `envSetNextLoad`. Extensão NRO local, confirmação e saída para o programa quando suportado. Outros arquivos mostram informações, sem visualizador universal ou instalador de jogos. |
| Proteções — implementado | [path_policy.cpp](../src/security/path_policy.cpp), `doCopyMove`, `doDelete`, [operations.cpp](../src/storage/operations.cpp), verificações do FTP/ZIP. Confirmações, nomes/caminhos, destinos exclusivos nos fluxos protegidos, conferência do fallback e erros explícitos; não há garantia absoluta ou transação global. |
| Diagnósticos — implementado | [logger.cpp](../src/diagnostics/logger.cpp), chamadas `sfm_diag::write` no app/FTP/renderer. Início/fim, menu Ações e eventos/erros instrumentados, timestamp, mutex, rotação próxima de 1 MiB, retorno de falha e stderr. Versão e diagnósticos mostra caminho, NACP/build e SHA-256 de cópias NRO selecionadas, sem exclusão automática; não cobre todo erro de todos os módulos. |

As funções da aplicação mencionadas estão em [src/app/main.cpp](../src/app/main.cpp). Os guias de [controles](CONTROLES.md), [armazenamento](ARMAZENAMENTO.md), [Drive](GOOGLE_DRIVE.md), [FTP](FTP.md) e [ZIP](ZIP.md) detalham o comportamento e suas restrições.

## Menu global e contextual — 0.10.15

**+** abre sempre Painel atual → Transferências → Organização → Sistema → Sobre, sem depender de foco ou marcações. **X** oferece só as ações do alvo; sem alvo, orienta selecionar. **−** abre Conexões (Drive e FTP; sair fica no +). [Inventário antes/depois, opções e checklist](MENU_CONTEXTUAL.md).

Menu X único: ações do item/seleção seguidas das ações da pasta (Nova pasta, Ordenar e buscar, Propriedades da pasta, Ver o que ocupa espaço, Atualizar lista e tamanhos, Selecionar tudo). Com um item local: Copiar → Mover → Renomear → Compactar em ZIP ou Extrair ZIP → Propriedades → Excluir (por último). Com vários: Desmarcar tudo antes de Excluir e sem Renomear. No Drive, Mover e ZIP não são oferecidos. Opções de seleção e propriedades permanecem em ZL+Y e ZL+X.

Sistema mantém Atualizações, Versão e diagnósticos e Migração e logs. Configuração do atualizador permanece na própria tela de Atualizações, sem entrada duplicada. Sobre fica diretamente na raiz e usa arte oficial em RGB888 nativo; apoio opcional aparece abaixo das informações do aplicativo.

A alternância de armazenamento está em Painel atual e na conta Drive; na 0.11.0, **R3 alterna o painel ativo entre Google Drive e cartão SD**. Transferências apresenta acessos reais à fila local, FTP e Drive, que continuam independentes. Não há implementação nova de fila unificada, gerenciador universal de arquivos remotos ou retomada de uploads.

## Mapa histórico dos menus anteriores à reorganização

Os rótulos abaixo são históricos (pré-patch), mantidos apenas para rastrear recursos antigos. **Não descrevem a interface nova.**

### Ações

| Opção | Onde está documentada |
| --- | --- |
| Copiar para o outro painel | Arquivos/pastas e armazenamento. |
| Mover para o outro painel | Arquivos/pastas, bloqueio SD↔Drive e fallback local. |
| Renomear | Arquivos/pastas e Drive. |
| Nova pasta | Arquivos/pastas e Drive. |
| Apagar | Arquivos/pastas, confirmação e lixeira Drive. |
| Seleção múltipla... | Menu de marcação abaixo. |
| Fila de transferências... | Fila local e tarefas pendentes. |
| Ordenar e buscar... | Ordenação, filtro e atualização. |
| Compactar e extrair (ZIP)... | ZIP local. |
| Propriedades e espaço... | Propriedades e maiores itens. |
| Favoritos e histórico... | Navegação persistida em caminhos legados. |
| Google Drive e conta... | Painel Drive, retorno ao SD e troca de conta. |
| Transferência Wi-Fi... | Inicialização/estado/parada do FTP. |

### Seleção múltipla

- Marcar todos os itens visíveis.
- Marcar somente arquivos.
- Marcar somente pastas.
- Inverter marcação visível.
- Limpar todas as marcações.

### Ordenar e buscar

- Ordenar por nome.
- Ordenar por tamanho.
- Ordenar por data.
- Ordenar por tipo.
- Inverter a ordem.
- Buscar por nome...
- Limpar a busca.

### Fila de transferências

- Adicionar cópia do painel ativo.
- Adicionar movimentação do painel ativo.
- Executar fila.
- Ver tarefas pendentes.
- Limpar fila (sem apagar arquivos).

### ZIP

- Compactar a seleção (rápido).
- Compactar a seleção (sem compressão).
- Extrair o ZIP selecionado aqui.
- Extrair o ZIP selecionado no outro painel.
- Informações do ZIP.

Abrir um ZIP também oferece Cancelar, Extrair aqui, Extrair no outro painel e Informações. O aviso de ZIP com senha permite cancelar ou continuar com itens que forem suportados.

### Propriedades e espaço

- Propriedades do item (ou da seleção).
- Espaço ocupado (maiores itens da pasta).

### Favoritos e histórico

- Adicionar esta pasta aos favoritos.
- Ver favoritos (com quantidade atual).
- Pastas recentes (com quantidade atual).
- Em um favorito: Ir para a pasta, Remover dos favoritos, Cancelar.
- No histórico: caminhos recentes e Limpar o histórico, com confirmação.

### Google Drive e conta

- Acesso simplificado (só pasta do app + arquivos escolhidos): código de dispositivo confirmado no celular, escopo `drive.file`, pasta "Switch File Manager" criada pelo aplicativo para envios; sem projeto no Google Cloud para o usuário.
- Adicionar arquivos do meu Drive (acesso simplificado conectado): página local abre o Google Picker oficial no celular (`trigger_onepick`, múltiplos); arquivos escolhidos são concedidos um a um, guardados só como ids/metadados no cartão, aparecem junto da pasta do app e baixam com o token do cliente Picker.
- Remover da lista de adicionados: tira o arquivo só da lista local; não apaga nem revoga no Drive.
- Migração do acesso completo removido: sessão antiga invalidada, novo login pelo Acesso simplificado, nenhum arquivo apagado no Drive nem no microSD.
- R3: alterna o painel ativo entre Google Drive e cartão SD.
- Avisos técnicos do índice persistente de tamanhos: ficam só no log, sem avisos na tela.
- Reconectar conta salva: usa refresh token local, inclusive após desconectar ou desativar restauração automática.
- Manter conectado: ativado/desativado, persistido; controla restauração na próxima abertura.
- Abrir o Google Drive neste painel **ou** Voltar este painel ao cartão SD, conforme estado.
- Desconectar conta: confirmação; encerra sessão, bloqueia restauração e volta os painéis ao SD sem apagar tokens.
- Trocar de conta: confirmação e autorização nova; suspende operações remotas e só publica a nova sessão após persistência. Cancelar restaura a anterior quando válida.
- Esquecer esta conta: confirmação separada; bloqueia restauração antes de remover apenas cópias atribuídas à conta, informando falhas/resíduos. Não apaga arquivos no Drive nem revoga no Google.
- Voltar: fecha o menu. No diálogo de login, B/toque cancela; o navegador oferece retry local se a gravação falhar.

O menu usa o modal existente para controles físicos, toque e rolagem. Estado: Conectado, Desconectado, Autorização necessária, Autorização expirada ou inválida, Erro de rede ou Erro de armazenamento no SD. Nome exibido quando `about.user.displayName` estiver disponível. A identificação não entra nos logs. O cabeçalho e Sobre também mostram `SFM_VERSION`.

`gdrive.cpp`: `loadAccount`, `storeAccount`, `restoreLogin`, `setKeepConnected`, `forgetAccount`, `loginServerStop`. `credential_store.cpp`: transações sem sobrescrita, recuperação e exclusão seletiva explícita. `socket_runtime.cpp`: posse compartilhada por Drive/FTP. A fila existente continua somente local; a UI não permite gerenciar contas no meio de uma transferência remota síncrona.

### Transferência Wi-Fi e ações por contexto

- Ao ativar FTP: Cancelar ou Iniciar FTP, após o aviso de acesso total.
- Servidor ativo: Manter ativo ou Parar servidor FTP; atividade atualizada no modal.
- NRO local: Cancelar ou Abrir, com aviso de encerramento do gerenciador.
- Arquivo comum: tamanho e pasta; documento nativo Google recebe aviso de impossibilidade de download/exportação.
- Confirmações de exclusão local, lixeira remota, pasta crítica e limpeza de histórico/fila são contextuais, não funcionalidades transacionais.

## Recursos adicionais e limites conferidos

- O indicador superior mostra marcações, filtro e atividade FTP conforme estado.
- O progresso calcula velocidade média e ETA somente quando há dados/tempo suficientes; a contagem por arquivo tem particularidades, por exemplo rename local instantâneo.
- Nomes disponíveis evitam sobrescrever nos fluxos da aplicação; isso não equivale a uma trava global entre FTP e operações locais.
- Propriedades/análise permitem cancelamento; exclusão recursiva não oferece parada imediata garantida ao ler B.
- Não há tela Sobre, versão no cabeçalho principal, indicador de bateria, relógio, visualizador geral, atualização automática, USB externo ou instalação de NSP/XCI/NSZ implementados.
- [Roadmap](ROADMAP.md) registra recursos futuros. Ícones da marca não servem de evidência funcional.

## Evidências de teste

A suíte de host testa módulos locais, logs, ZIP real, FTP em loopback e Drive simulado. A aplicação é compilada com devkitPro e o NRO é validado estruturalmente. **Menus, toque, controles, desempenho no console e OAuth/SSL reais não se tornam aprovados por esses resultados.** O relato de falha física de persistência é evidência de problema, não de aprovação da matriz do Switch. A Missão 3 exige token gravado e relido antes de confirmar a sessão, preserva dados diante de erros OAuth e permite tentar novamente a gravação local. Resultados novos desta missão ficam no [relatório de validação](RELATORIO_VALIDACAO.md).

## Menus da candidata 3.2

- Downloads do Drive...: checkpoints, Pausar/Continuar/Cancelar, recuperacao de tarefas desta conta.
- Versão e diagnóstico do NRO...: versao compilada, identificador de build, caminho em execucao e busca somente leitura de copias.

## Ajustes da 0.10.12

A matriz do novo anexo aprova FTP isolado/sequencial e acesso/persistência/reconexão Drive na 0.10.10; não aprova uso simultâneo nem a candidata atual. O servidor e as operações anteriores foram preservados. Durante espera de rede Drive, Y inicia/para FTP mediante aviso de acesso anônimo e B cancela. UI e Drive continuam numa thread; workers FTP não desenham. Downloads verificam espaço, preservam registros compatíveis e oferecem Preservar e voltar / Reiniciar com seguranca quando a retomada é recusada. Não foi implementada retomada de upload.

## Atualizador — Missão 3.3

**Atualizações...** é a nova opção de Ações, implementada e ainda experimental: consulta/download em worker, canal estável padrão, experimental explícito, preferências, notas/bytes/estado, instalação por auxiliar e rollback. Não há assinatura independente, retomada desse download ou homologação física. [Contrato](ATUALIZACOES.md).
