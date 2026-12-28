# Switch File Manager 0.10.14 — Relatório final de validação física

> Relato do proprietário adotado como contrato de não regressão. Os estados abaixo pertencem à **0.10.14 física**; host/CI da próxima candidata não os reclassificam como aprovação física nova. Não foram recebidos logs brutos ou captura nova.

Data do relatório: 07/11/2026
Projeto: [TemudjinBR/switch-file-manager](https://github.com/TemudjinBR/switch-file-manager)
Referência de código analisada: PR #3, codex/menu-global-sobre-0-10-14, commit 46a2f1b96665160c5e38d856ef11a516b281beec (PR aberto na consulta).
Plataforma: Nintendo Switch Lite com Atmosphère.
Origem das evidências físicas: relatos dos testes 1–98 fornecidos pelo proprietário; nenhum log bruto, captura nova ou medição automática foi recebido junto ao resultado final.
Escopo: 14 partes, 7 testes em cada, 98 identificadores.

## Resumo executivo

- 81 aprovações relatadas e concluídas no console.
- 10 falhas confirmadas pelo relato: 26, 35, 37, 38, 48, 53, 56, 69, 75, 76.
- 1 teste bloqueado: 34 (transferência simultânea com download Drive defeituoso).
- 4 não executados: 39, 40, 41, 96; o 96 foi expressamente delegado à revisão sistemática do código, em vez de exigir inspeção manual de toda a árvore de menus.
- 2 dispensados por decisão de escopo: 83 e 95. O proprietário não exige entrada de acentos pelo teclado do aplicativo. Não reclassificar como aprovados ou defeituosos.
- Teste 5 encerrado como aprovado a pedido do proprietário após validação dos menus contextuais do Drive nos testes 22–24.
- Taxa de aprovação sobre todos os 98 identificadores: 81/98 = 82,65%. Isso não significa aprovação para uma Release estável.

## Contabilização por parte

| Parte | Testes | Aprovados | Falhas | Bloqueados | Não executados | Dispensados |
|---:|---:|---:|---:|---:|---:|---:|
| 1 | 7 | 7 | 0 | 0 | 0 | 0 |
| 2 | 7 | 7 | 0 | 0 | 0 | 0 |
| 3 | 7 | 7 | 0 | 0 | 0 | 0 |
| 4 | 7 | 6 | 1 | 0 | 0 | 0 |
| 5 | 7 | 5 | 1 | 1 | 0 | 0 |
| 6 | 7 | 2 | 2 | 0 | 3 | 0 |
| 7 | 7 | 6 | 1 | 0 | 0 | 0 |
| 8 | 7 | 5 | 2 | 0 | 0 | 0 |
| 9 | 7 | 7 | 0 | 0 | 0 | 0 |
| 10 | 7 | 6 | 1 | 0 | 0 | 0 |
| 11 | 7 | 5 | 2 | 0 | 0 | 0 |
| 12 | 7 | 6 | 0 | 0 | 0 | 1 |
| 13 | 7 | 7 | 0 | 0 | 0 | 0 |
| 14 | 7 | 5 | 0 | 0 | 1 | 1 |
| TOTAL | 98 | 81 | 10 | 1 | 4 | 2 |

## Registro mestre das falhas

| ID | Área | Resultado observado | Condição de aceite para correção |
|---|---|---|---|
| 26 | Drive → SD | Download não conclui: SD: etapa=tamanho-parcial; codigo=5; mensagem cortada. | Download novo pequeno e pastas completas concluem; arquivo íntegro; erro exato quando falhar. |
| 35 | Drive → SD | Recuperação falha novamente com tamanho-parcial; codigo=5. | Continuar tarefa válida sem alterar bytes anteriores ou descartar parciais; explicar tarefa inválida com segurança. |
| 37 | Drive → SD | A listagem de tarefas interrompidas não funcionou. | Mostrar tarefas recuperáveis e explicar registros inválidos/ausentes sem ocultá-los nem excluir dados. |
| 38 | Drive → SD | Novo download pequeno falha com mesmo problema; formulário dizia Não testei, comentário afirma tentativa. | Download iniciado do zero funciona, independente da tarefa histórica. |
| 48 | Interface | Ordenação e pesquisa ignoram todas as opções, mesmo com seleção. | Ordenar nome/tamanho/data/tipo/inverter, buscar/limpar e atualizar modificam dados visíveis corretamente; sem exigir marcação. |
| 53 | Interface | ZL + Y / seleção avançada não funciona. | Todas as ações (todos, arquivos, pastas, inverter, limpar) funcionam com controles e estado visível correto. |
| 56 | Interface | B ao sair de submenu fecha também menu principal; textos em vários submenus ficam cortados. | Menu hierárquico com B retornando um nível e paginação/quebra de linha legíveis em toda a árvore e mensagens. |
| 69 | FTP | Celular relatou transferência não autorizada após recebimento; arquivo encontrado na raiz do SD, não no destino escolhido. | STOR salva exatamente no destino solicitado, responde com código final compatível e não alega sucesso parcial; registrar caminho sanitizado. |
| 75 | Atualizador | Com Wi-Fi do Switch desligado, UI aparenta estar conectada e não explica consulta ausente. | Diferenciar offline, intervalo/limite, cache, consulta em andamento e erro real; estado explícito visível. |
| 76 | Atualizador | Notas da versão totalmente vazias. | Mostrar notas paginadas ou mensagem explícita “Nenhuma nota disponível”; jamais uma tela vazia sem contexto. |

## Pendências complementares

- 34 bloqueado, pois incluía download simultâneo defeituoso. 42 aprovado: FTP + upload Drive em paralelo funciona, mas isso não valida FTP + download Drive.
- 39–41 não executados porque dependiam de downloads funcionando: pausar/continuar, cancelar e retomar; reabrir após correção.
- 96 não executado por decisão explícita: codificador deve inventariar automaticamente todos os menus/submenus/diálogos, resolver B e texto cortado e validar no host, antes de pedir reteste pontual ao proprietário.
- 83 e 95 dispensados: não exigir entrada de acentuação no teclado. Não remover suporte de leitura/exibição de nomes UTF-8 existentes nem de espaços; não reabrir escopo desnecessariamente.
- Texto cortado também afeta erros de download e outros diálogos; tratado como requisito transversal de UI, não apenas teste 56.

## Evidência técnica parcial da análise do código

- Em src/app/main.cpp, globalMenu() abre o menu de seções, chama um submenu e retorna à tela principal ao término do submenu. A navegação hierárquica de B não está implementada como uma pilha persistente. Corresponde ao relato do teste 56.
- sortMenu() e selectionMenu() existem no código; sua mera presença não comprova execução no Lite. Os testes 48/53 são falhas físicas a investigar em navegação, input, modal e atualização do painel.
- src/cloud/download_manager.cpp: o ramo de openPartial() devolve tamanho-parcial/EIO tanto quando regular(...) falha como quando o tamanho verificado é inferior ao offset; isso pode ocultar a falha específica de lstat/tipo/arquivo. A raiz do erro físico não está determinada. Preservar journals, parciais e credenciais.
- src/network/wifi_transfer.cpp: FTP usa CWD e STOR, resolve caminho e responde 226 somente após conclusão do envio. Validar o comando de destino realmente enviado pelo cliente e a conclusão de dados; não culpar o Android nem o servidor sem evidência.
- updateMenuText() encurta mensagens com substr(0,48) e substr(48,48), o que não garante visualização do erro integral. A rotina de notas tem fallback previsto no código, mas o usuário viu tela vazia.
- O PR #3 estava aberto e não integrado à branch principal no momento da consulta; qualquer missão Codex deve partir da versão exata que foi testada, não supor que main a contenha.

## Critérios de encerramento

1. Corrigir todas as dez falhas, sem alterar as 81 funções aprovadas.
2. Exercitar as pendências 34, 39–41 e a revisão total de menus 96 em testes de host/CI e propor apenas testes físicos realmente necessários.
3. Não executar por conta própria exclusões de arquivos pessoais, credenciais, backups, journals, parciais, pastas do Drive ou dados do usuário.
4. Compilar NRO real, verificar metadados, gerar artefato versionado e relatório por commit. Testes simulados em host não equivalem a homologação no Switch.
5. Não liberar versão estável sem validação física dos itens corrigidos e atualização dos relatórios.

## Tratamento na candidata 0.10.15

| IDs | Prioridade/risco | Evidência e causa demonstrada ou hipótese | Correção e prova exigida |
| --- | --- | --- | --- |
| 26, 35, 38 | P0, integridade do download | Demonstrado no código/host: `lstat` após abrir para escrita pode reabrir o mesmo arquivo na libnx; falha de acesso era substituída por tamanho-parcial/EIO. O errno/Result original do Lite ainda não foi capturado. Não há prova de cartão defeituoso. | fstat no descritor, errno/etapa/Result/página integral; checkpoint inicial, gerações exclusivas, recuperação sem truncar material não confirmado; testes com recusa de reabertura de fsdev, dados temporários e HTTP. |
| 37 | P0, visibilidade e recuperação | Registros ausentes/corrompidos eram apenas contados; inicialização podia deixar parcial sem registro. Cópia válida não era recuperada quando o principal falhava no CRC; material desconhecido ficava invisível. Tarefas de outra conta não apareciam. | Diagnóstico explícito de inválidos/órfãos/outra conta, sem adoção ou exclusão; tarefas válidas acessíveis. |
| 48 | P0, organização | Demonstrados: a API não solicitava modifiedTime (datas Drive zero), e ordenar trocava o item sob o cursor. Modos/filtro funcionaram no main.cpp host; a falha física de todas as opções ainda não tem causa exclusiva comprovada. | Carregar data remota, ordenar snapshot preservando chave do foco sem exigir marcas/reconsultar Drive, retorno persistente e estado visível/diagnóstico; testes reais de dados distintos, modos, busca e limpeza. |
| 53 | P0, marcação | Sequência ZL mantido + Y executa seleção no host; causa específica no Lite ainda não comprovada. Não atribuir falha ao proprietário. | Testar todas as opções e press/release no main.cpp; diagnóstico do atalho e contagem, acesso alternativo pelo menu Organização sem remover ZL+Y. |
| 56, 96 | P0, navegação e informação | Reproduzidos: retorno de B eliminava pais e layout crescia além da tela. Medição/recortes por bytes não garantiam UTF-8 ou mensagens completas. | Pilha/estado por nível; documento universal paginado com larguras reais, opções e botões alcançáveis; inventário automático de chamadas/diálogos e testes de todos os textos. |
| 69 | P1, integridade FTP | CWD/STOR válidos respeitaram subpasta no host. Demonstrado: ignorar CWD recusado e enviar STOR relativo gravava na raiz anterior. Apagamento de backup/parcial também foi reproduzido. A sequência Android real e a causa física exclusiva ainda não estão comprovadas. | Bloquear STOR relativo após CWD recusado; distinguir pasta remota do cliente dos painéis; rastrear CWD/destino/etapa, respostas finais após E/S, guardar backup/parcial, testar PASV/EPSV/PORT, interrupção e falhas de fsync/close. |
| 75 | P1, estado e limites | Reproduzido: com rede simulada desligada, `check` iniciava worker e consumia intervalo; UI não distinguia origem/cache. | Estado de rede explícito, consulta não iniciada/intervalo/cache/worker/erro separados, nova tentativa segura após retorno, limites HTTP preservados. |
| 76 | P1, notas | Fallback existia, mas texto/recortes e fluxo não garantiam visibilidade. Não foi capturada a causa exclusiva da tela vazia no Lite. | Notas integrais no sistema universal de páginas e mensagem explícita quando ausentes, com teste de corpo vazio/UTF-8 longo. |

Os testes **34 e 39–41** voltam ao reteste dirigido após downloads novos/recuperados funcionarem. **42** continua aprovado no relato (FTP + upload Drive); não substitui o teste de FTP + download. **5** segue aprovado. **83 e 95** continuam dispensados: entrada de acentos no teclado não entra nesta missão. Leitura/exibição segura de nomes UTF-8 e espaços é preservada.

Nenhum teste utiliza SD, tokens, arquivos ou conta real do proprietário. Esta candidata permanece **experimental e pendente de reteste físico**, sem promoção automática ou Release estável.
