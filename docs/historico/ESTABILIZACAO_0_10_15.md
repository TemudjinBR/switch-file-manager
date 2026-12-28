# Estabilização final — 0.10.15 experimental

## Contrato, base e escopo

Início: 07/11/2026; conclusão e empacotamento: 08/11/2026 (UTC). Fonte obrigatória: [relatório físico integral da 0.10.14](VALIDACAO_FISICA_0_10_14_FINAL.md), também preservado como [contrato JSON](../validacao/contrato-98.json): **81 aprovados, dez falhas, um bloqueado, quatro não executados e dois dispensados**. Nenhum desses estados foi convertido em aprovação física por CI.

Base verificada antes de editar: PR #3 aberto/não mesclado, `codex/menu-global-sobre-0-10-14`, SHA `46a2f1b96665160c5e38d856ef11a516b281beec`, CI 42321040789 aprovado. PR #2 `02d6b065bb20a888452d7f380fb96f84f2abb402`, PR #1 `84e3f769e69380bfae74f7a23a0e3c67f7a9188e`, ambos abertos/não mesclados. main `db81e91ff73852a933f8c93a5d4177c3a98de2f0`. Nenhuma versão 0.10.15 existia nas refs/releases consultadas. Criada **codex/estabilizacao-final-0-10-15** no SHA físico, com novo PR dependente do #3. Não houve merge, alteração da main, Release, limpeza de dados nem acesso ao projeto separado Switch-Manager.

## Causas demonstradas e incertezas

| IDs | Demonstrado no código/teste host | Correção | Continua dependente do Lite |
| --- | --- | --- | --- |
| 26/35/38 | lstat reabria parcial já aberto e a falha era mascarada como tamanho-parcial/EIO; falha inicial deixava parcial sem journal; sufixo não confirmado era truncado | fstat, errno/Result separados, registro inicial e nova geração com prefixo CRC sem apagar o anterior | Result/errno original e resposta FAT32/exFAT física não foram capturados |
| 37 | CRC inválido no primário ocultava backup válido; órfãos/material desconhecido e outra conta não tinham diagnóstico suficiente | Validação de cópias somente leitura, vínculo da tarefa, Issues paginados, sem adoção/exclusão | Recuperação de uma tarefa física antiga depende de seus bytes/checkpoint ainda válidos |
| 48 | Drive não pedia modifiedTime; ordenar trocava identidade sob o foco | Campo/UTC, resort pelo snapshot e foco por chave, estado visível | Falha física de todas as opções não foi reproduzida integralmente |
| 53 | Sequência real held/down funciona no main host; não se provou causa física exclusiva | Todas as seleções testadas, atalho preservado, alternativa em Organização e diagnóstico | Input/fonte/ergonomia reais |
| 56/96 | B eliminava níveis pais; layout ultrapassava tela | Pilha com seleção por nível, páginas medidas de corpo/opções, indicador e botões visíveis; inventário integral | Não se simula a fonte compartilhada e o touch físico do Lite |
| 69 | CWD recusado ignorado antes de STOR relativo gravava na raiz anterior; falha removia backup/parcial | Recusa destino relativo ambíguo, preservação, verificação flush/sync/close e 226; último resultado/destino explícito | Não há comandos originais Android para atribuir toda a falha ao mesmo cenário |
| 75 | Sem rede simulada, check ainda iniciava worker/consumia intervalo | Sonda NIFM, rede/cache/intervalo/HTTP separados, retry após retorno; rate limit baseado em resposta/cabeçalhos | NIFM/SSL e conectividade GitHub reais |
| 76 | Notas eram recortadas e fallback não assegurava tela legível | Notas integrais paginadas e “Nenhuma nota disponível para esta versão/consulta” | Causa exclusiva da tela vazia física não comprovada |

A [implementação libnx 4.12.0](https://github.com/switchbrew/libnx/blob/v4.12.0/nx/source/runtime/devices/fs_dev.c) liga lstat a fsdev_stat, que reabre o arquivo; fsdev_fstat usa o handle existente. Results FS não mapeados viram EIO e podem ser consultados por fsdevGetLastResult. O shim host recusa a segunda abertura para reproduzir a diferença; não se atribui um Result inventado ao console nem defeito ao cartão.

## Testes e evidências

Suíte host: **249 casos em 167,033 s, 246 aprovados e três ignorados somente por exigir NRO real**. Build nativo concluído; rodada com NRO: **249 casos em 167,082 s, todos aprovados, nenhum ignorado**, seguida de pacote verificado. Dois smoke tests adicionais da fila/favoritos/histórico foram acrescentados depois, sem alterar fontes do aplicativo; os **16 testes de frontend** passaram em 27,869 s. **Suíte final ampliada: 251 casos em 170,628 s, todos aprovados, zero falhas/ignorados**, usando o NRO real; nenhum fonte de produção mudou após o build. Os grupos já executados abaixo usam código de produção, fixtures fictícias, arquivos temporários e loopback, sem conta/SD do proprietário.

| Grupo | Vermelho observado antes | Verde dirigido |
| --- | --- | --- |
| Parcial libnx e diagnóstico | 2 casos falharam | Gerenciador: 32 casos, incluindo 1 KB/3 MiB, CRC, quedas, Range, mudança remota, pausa/cancelamento/reinício, falhas SD e recuperação |
| Sufixo, journal e material estranho | Sufixo descartado; 2 casos novos falharam para backup CRC/material desconhecido | Arquivos anteriores preservados; cópia validada lida sem mutação |
| Main.cpp, menus e input | 2 falhas de B/layout; 1 falha de foco contra de18058 | 16 casos: todas as ordens/seleções, filtros, níveis, +/−, toque, progresso, árvore real Drive simulada, fila real com 20 cópias/movimento e favoritos/histórico nos caminhos legados |
| Todos os pontos de UI | Layout antigo não cabia e recortes eram por bytes | 4 testes percorrem o inventário de 207 pontos/135 chamadas de diálogo/mensagem e textos dinâmicos longos |
| FTP/Drive | Backup/parcial removido, falhas sync/close e CWD recusado+STOR relativo | 57 casos de rede; 10 de concorrência com barreira HTTP/TCP real e fsdev exclusivo |
| Data remota | Consulta não incluía modifiedTime | Payload com datas distintas + parser RFC3339 UTC; foco permanece no mesmo arquivo |
| Atualizador | Offline iniciava worker | 30 casos, incluindo cache, intervalo, notas, HTTP/limites e regressões de transação |

Os logs de execução no ambiente ficam em `/workspace/work/estabilizacao15/`; os [registros vermelho/verde](../validacao/estabilizacao15/regressoes-vermelho-verde.txt) preservam as falhas esperadas e rodadas dirigidas; o resumo versionado fica em [resultados.json](../validacao/estabilizacao15/resultados.json). O [Actions desta branch](https://github.com/TemudjinBR/switch-file-manager/actions/workflows/build.yml?query=branch%3Acodex%2Festabilizacao-final-0-10-15) deve validar o head exato. O novo PR é atualizado com run, artefato e hashes após a conclusão; CI não homologa o hardware. Não somar essas execuções repetidas como casos únicos adicionais. Logs completos: [build local e rodada inicial](../validacao/estabilizacao15/build-local.txt) e [suíte final 251](../validacao/estabilizacao15/suite-final.txt). A frase “Release idêntica já publicada” nesses logs vem de teste com API/subprocessos fictícios do controlador de distribuição; nenhuma publicação real foi executada. Na criação do smoke do histórico, uma expectativa da fixture foi ajustada para considerar que reload registra a pasta atual; o comportamento de produção foi preservado. Todos os testes finais passam.

O inventário verifica chamadas, textos, medidas e destinos; fluxos reais são complementados pelo harness do main. Não é teste de hardware.

Prévia real do renderer/main host com DejaVu substituta, identificada como fixture; inspeção visual realizada nas cinco imagens, sem cortes dos textos/opções/botões mostrados:

- [Raiz](../validacao/estabilizacao15/preview-menu.png), [Ordenação](../validacao/estabilizacao15/preview-sort.png), [Sobre preservado](../validacao/estabilizacao15/preview-about.png).
- [Erro completo, página 1](../validacao/estabilizacao15/preview-error.png) e [página final](../validacao/estabilizacao15/preview-error-last.png). Não são capturas do console.

## Build, distribuição e identidade

`bash scripts/build.sh`: suíte host → cópia descartável no ambiente devkitPro → validação dos dois NROs reais → suíte com NRO → ZIP. devkitA64 r29.2/libnx 4.12.0; imagem `devkitpro/devkita64@sha256:1fc388c3a0d34bd2045a6dadcb1020e069d5f876a187fd705de14b4440c00282`. Fontes/scripts congelados antes do build final; docs/testes não alteram o ID. Ícone/NACP/versão/build/pacote são verificados, sem mudar o logotipo ou o QR.

Build de fontes: **v0.10.15-c139f0ac4a18**, commit funcional `8506ccc8f906baf87d3b6e660402be6b77bf449d`. NACP principal **Switch File Manager / 0.10.15** e auxiliar **Atualizador do Switch File Manager / 0.10.15**, conferidos diretamente nos arquivos. Imagem/ícone oficiais preservados. Compilação gera avisos anteriores de stb_truetype/função não usada/indentação legada em extração ZIP e nota miniz sobre arquivos grandes; nenhum deles é erro ou comprovação de ZIP64.

| Binário local | Bytes | SHA-256 |
| --- | --- | --- |
| SwitchFileManager.nro | 1304280 | `cc18337490c6ee0768f0747a3059077103b76af7d4c767b33e84775075aa4c9e` |
| SfmUpdateHelper.nro | 386776 | `c3e9aaf67c53bcb3f0b4eca3a42333be6d7d76eee09d9ebbeff56dfb3e02beb1` |

A candidata contém `SwitchFileManager.nro` e `SfmUpdateHelper.nro` correspondentes, pacote `SwitchFileManager-v0.10.15.zip`, manifestos e checksums. SHA-256 local e CI podem diferir por caminhos de compilação, mantendo o mesmo ID de fontes; o PR identifica os hashes dos bytes de cada origem. Instalação não foi executada no console.

ZIP local SHA-256: `675b1282abd843d0ef1b0df9c6dc22ccde045b8234688be23ad2e8012f7e6dee`. Os três arquivos de checksum passaram em `sha256sum --check`; ZIP com lista fechada e CRC íntegro. O pacote inclui só executáveis e instruções/manifesto/hashes, nunca os dados de usuário. Documentação: 39 arquivos válidos; Markdownlint: zero erros; actionlint: zero erros; diff sem whitespace inválido. O workflow já usava checkout do head exato/safe.directory e foi preservado; nenhuma alteração de infraestrutura desnecessária foi feita.

[Comparação da candidata e acesso ao novo PR](https://github.com/TemudjinBR/switch-file-manager/compare/codex/menu-global-sobre-0-10-14...codex/estabilizacao-final-0-10-15). Commits funcionais: `de18058`, `173fb94`, `8506ccc`; smoke: `8e85a7f`; documentação/evidências em commit próprio. O corpo do novo PR identifica SHA final, resultado e links exatos do CI/artefato, sem inserir uma alegação de CI antes de executá-lo neste documento.

## Reteste físico dirigido

Usar somente arquivos próprios de teste, sem apagar dados para reproduzir falha. Não repetir os 98 testes nem auditar dezenas de menus manualmente.

1. **Instalação/identidade:** confirmar 0.10.15, build/manifesto, caminho oficial em Sistema → Versão e diagnósticos e B retornando um nível. Conferir uma mensagem longa/erro paginado. Não reabrir o teste 5 já aprovado.
2. **Downloads 26/35/37/38:** baixar arquivo de 1 KB, um de poucos MB e pequena árvore; conferir conteúdo/destino. Abrir lista de Downloads do Drive e continuar tarefa antiga válida. Se inválida, registrar somente etapa/errno/Result/ação da mensagem, sem compartilhar journal/conteúdo privado.
3. **34 e 39–41:** durante download de teste, iniciar FTP por Y e transferir outro arquivo; pausar/continuar, cancelar e continuar explicitamente; fechar normalmente/reabrir para retomar uma tarefa pausada. Simular apenas perda temporária de Wi-Fi, nunca desligar console à força. 42 (FTP + upload) já aprovado: apenas smoke curto se necessário.
4. **48/53/56:** pasta com nomes/tamanhos/datas/tipos diferentes: ordenar, inverter, filtrar/limpar sem marcas; conferir foco no mesmo item. ZL mantido + Y: selecionar/inverter/limpar; alternativa Organização disponível. B volta ao pai, + raiz, − recusar conserva estado. A revisão integral 96 já foi feita no host; não exigir outra maratona manual.
5. **69:** Android FTP envia para subpasta remota confirmada por PWD/CWD e confere bytes/caminho. Se ainda acusar não autorizado, registrar última transferência/etapa/resposta técnica e comportamento, sem credenciais nem ampliar permissões.
6. **75/76:** abrir Atualizações sem Wi-Fi, conferir “consulta não iniciada”/cache/intervalo; voltar rede e consultar se permitido. Notas mostram texto ou “Nenhuma nota disponível para esta versão/consulta”. Não baixar/instalar/recuperar atualizações nessa verificação.
7. **Smoke das aprovações:** abrir conta salva sem refazer OAuth, copiar arquivo local de teste, ZIP simples e upload Drive de teste; confirmar dois painéis, ícone/Sobre/favoritos/histórico preservados. 83/95 continuam dispensados; nenhuma exigência de acentos no teclado.

Registrar Funcionou/Não funcionou/Não executado por grupo, versão/build/caminho, modo de execução e formato SD quando conhecidos. Não marcar a candidata pronta para produção antes desse retorno.

## Instalação mínima pelo Android

Baixar **SwitchFileManager-validado** do Actions verde do novo PR; extrair o ZIP externo e depois **SwitchFileManager-v0.10.15.zip**. Com app fechado, fazer backup somente dos NROs antigos e copiar os dois executáveis para `switch/Switch File Manager/` na raiz do SD. Não criar nível extra de pasta. **Não apagar** `switch/switch-manager/`, google.json, token.txt, drive-account.json, favoritos, histórico, logs, journals, parciais, backups nem arquivos ocultos. Reabrir o principal pelo caminho oficial e conferir versão/build. [Passo a passo completo](../VERSAO_E_INSTALACAO.md#instalação-pelo-android).

## Arquivos e limitações

Mudanças concentradas em main.cpp, ui/dialog/navigation/menu_view, cloud/download_manager/gdrive, core/file_time, network/wifi_transfer/socket_runtime/update_http e updates/update_service; contratos include correspondentes. Scripts: inventário real da UI. Testes: frontend/input/renderer, downloads/fsdev, rede/FTP/concorrência, data e updater; documentação, VERSION e notas da 0.10.15. Lista exata no diff do novo PR.

Não foram removidas funções aprovadas. Permanecem limites de [armazenamento, SD, FTP, updater e dados](../PROBLEMAS_CONHECIDOS.md): fonte real, NIFM/SSL/libnx/hardware não são emulados; corte elétrico não é teste; preservação de sufixos pode exigir espaço adicional; backups não são limpos; não há retomada de upload nem fila integral de árvores entre execuções. Sem acesso à transação física original, causas exclusivas dos relatos permanecem explicitamente hipóteses.
