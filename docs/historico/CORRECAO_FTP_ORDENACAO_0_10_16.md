# Correção dirigida — 0.10.16 experimental

## Base, autorização e contrato físico

Data de referência: 07/11/2026, horário de Brasília. [Relato físico da 0.10.15](VALIDACAO_FISICA_0_10_15_FINAL.md): **16 aprovados, duas falhas (6/19), sete não testados**. Nenhum resultado de host altera essa classificação. O [contrato histórico de 98 testes](VALIDACAO_FISICA_0_10_14_FINAL.md) foi mantido.

Antes de editar: checkout limpo em `b80ac256e0bdf62535781fcbba2fb5c90b6f71f3`; PR #4 aberto, sem merge, CI 42428306001 aprovado. PRs #1/#2/#3 preservados nos mesmos heads. main `db81e91ff73852a933f8c93a5d4177c3a98de2f0`; refs sem 0.10.16. Nova branch **codex/correcao-ftp-ordenacao-0-10-16**, criada no SHA físico, novo PR com base **codex/estabilizacao-final-0-10-15**. Sem reescrever histórico, merge ou Release. O projeto separado Switch-Manager não foi acessado.

## FTP — causa demonstrada e correção

Na base, finalizeUpload aceitava retorno de rename como prova de publicação. O campo backup indicava um caminho tentado, não verificação dos bytes antigos. Não havia abertura/releitura do destino após renomear; a resposta 226 podia ser enviada sem pós-condições.

No host, o upload normal de 44.678.682 bytes para `/TEMPORARIO`, novo e com substituição, passou antes da correção. Um shim exclusivo de teste faz o backend retornar sucesso sem mover o arquivo, truncar/corromper o destino ou falhar na verificação. O código anterior devolvia 226 em vários desses cenários. **A simulação demonstra a lacuna; não demonstra qual operação falhou no Lite.** Também foi modelado arquivo presente no host, mas ocultado por falhas de stat em LIST/painéis. Não se presume SD defeituoso nem comportamento impossível do protocolo.

A candidata:

1. Calcula SHA-256 incremental dos bytes recebidos, com buffer limitado, e conserva o tamanho anunciado por ALLO quando disponível.
2. Confere flush/fsync/fclose antes de publicar; erro não remove parcial nem anterior.
3. Distingue destino ausente, regular, tipo incompatível e erro de consulta. E/S falha não é tratada como ausência.
4. Na substituição, lê/hash do anterior, reserva backup por rename sem sobrescrita e relê/confere tamanho/hash do backup antes de prosseguir.
5. Renomeia o parcial para destino livre e **reabre o caminho final**, verifica fstat/tipo/tamanho, lê todo o conteúdo e compara SHA-256 com o recebido, fecha com verificação e consulta o caminho novamente.
6. Confere o estado final e só então envia 226. Falha local usa 451; recepção/tamanho anunciado incompatível usa 426. Não se afirma sucesso só por bytes recebidos/rename.
7. Mantém arquivos encontrados em falha, sem apagar/parcial, backup ou destino não confirmado. Se a falha ocorre após renomear, os dados novos podem estar no destino final e o anterior no backup; a mensagem informa que a publicação não foi confirmada. Não há rollback especulativo sobre conteúdo desconhecido.
8. Registra ID, origem IP/porta, comando, argumento, CWD, caminho virtual e `sdmc:/` real, tamanhos anunciado/recebido/observado, estados de parcial/backup/final, integridade, retorno/errno/Result de rename e erro técnico. Confere envio da resposta no controle; aceitação pelo socket não é confirmação de leitura pelo cliente.

Campos ficam também em registros separados, para não depender do limite de uma linha de log. A tela de última transferência conserva os detalhes completos paginados; hash/conteúdo dos arquivos não são gravados no log. Comandos de alteração posteriores (RNTO/DELE etc.) têm origem e resultado registrados, com último comando acessível no diagnóstico mesmo após LIST. Isso permite investigar remoção/movimentação posterior sem inventar causa.

As publicações/verificações FTP são serializadas; a recepção dos clientes e o Drive continuam independentes. Há releitura integral adicional e, ao substituir, duas leituras do anterior/backup. Memória limitada; latência cresce com os bytes. Interface permanece na thread principal, workers fazem E/S. Não há limpeza nem retomada de upload.

## Ordenação — evidência e diagnóstico

O comparador da base já usava inteiros; não foi reproduzida a falha física normal no host. O teste real de main.cpp carrega arquivos de **1 B, 9 B, 10 B, 1 KiB e 2 MiB**, mais zero, empate e pastas, aciona a opção de tamanho, inverte e confere linhas/foco. Esse cenário passou antes de alterar produção.

Dois vermelhos adicionais injetam metadados stat obsoletos (zero) e falha de leitura do tamanho. São hipóteses controladas, não diagnóstico do Lite. A candidata consulta o descritor aberto por fstat ao ordenar/recarregar em modo tamanho, distingue tamanho zero de desconhecido, põe desconhecidos no fim em ambos os sentidos e desempata por nome/chave. Foco e marcações são preservados ao ordenar; reload mantém seu comportamento anterior.

Pastas ficam primeiro por nome; não se soma árvore recursiva. O diálogo informa conhecidos, zeros, desconhecidos, divergências e posição do foco/início visível. **+ → Organização → Ordenar e buscar → Detalhes de tamanhos (somente leitura)** mostra bytes do catálogo e do descritor, fonte, errno/Result. Tamanhos indisponíveis aparecem `?`. Não são feitas requisições Drive adicionais nem mudanças em OAuth/downloads.

Preservar foco pode deslocar a janela até a nova posição do item: os maiores continuam no início da lista, não necessariamente no início da janela após ordenar. O diagnóstico mostra ambos os índices. Isso é uma hipótese de percepção a avaliar, não atribuição do relato ao usuário.

## Testes e build

Baseline: **251 casos em 161,633 s**, com três ignorados por exigir NRO real. Vermelho FTP: oito testes, 12 falhas/subcasos esperadas no código anterior; normal 43 MiB, EINTR e parte das proteções já passavam. Ordenação: três testes, normal aprovado e dois erros de asserção nos cenários injetados. Após correção inicial: 137 regressões dirigidas aprovadas; 19 testes frontend e 14 FTP aprovados em rodadas dirigidas. A suíte final inclui também o contrato físico por ID.

Comandos:

```bash
python3 tests/run.py
PYTHONPATH=tests python3 -m unittest test_ftp_publication test_frontend test_network test_concurrent_network test_network_lifecycle test_updater
python3 scripts/menu_inventory.py --check
python3 scripts/check_docs.py
bash scripts/build.sh
```

Rodada host corrigida: **269 casos em 173,598 s, 266 aprovados e três ignorados por exigir NRO**. **Rodada final com NRO: 269 casos em 174,759 s, todos aprovados, nenhum ignorado; pacote gerado e validado.** Fontes de produção permaneceram congelados durante build/testes. A primeira rodada parou em uma única falha documental: faltava o nome exato da nova opção no catálogo. A documentação foi corrigida e o teste mantido/aprovado antes de repetir toda a suíte. Não há alegação de hardware aprovado. E/S real em diretórios temporários, transporte FTP/HTTP loopback e falhas em shim/hook HOST_TEST. Nenhuma conta, cartão ou arquivo pessoal foi utilizado.

O wrapper `/workspace/sfm-environment/build.sh` compila cópia descartável com devkitA64 r29.2/libnx 4.12.0 e imagem por digest existente. Principal e auxiliar devem ter 0.10.16 e o mesmo build. O CI faz checkout do head exato e deve disponibilizar **SwitchFileManager-validado**, sem jobs de publicação. Logs, artefato e hashes finais são vinculados no novo PR. Builds local/CI podem diferir em bytes por caminhos de compilação; o ID de fontes precisa coincidir.

Identidade compilada: **0.10.16 / v0.10.16-37f6bac0e203**. Principal: 1.328.856 bytes, NACP Switch File Manager; auxiliar: 386.776 bytes, NACP Atualizador do Switch File Manager. Ambos conferidos diretamente nos arquivos.

| Binário local | SHA-256 |
| --- | --- |
| SwitchFileManager.nro | `892d278207f68fc85a46c0e5fdd0ad5535e3f0f150076ad2a1c6c29847836607` |
| SfmUpdateHelper.nro | `a89a36d18b74c43cb3bca4a5579bdf8f240df3adab2d6f3b5f5e304d73e185e4` |

[Evidências vermelho/verde](../validacao/correcao16/vermelho-verde.txt) · [Resumo estruturado](../validacao/correcao16/resultados.json). Build local usa imagem `devkitpro/devkita64@sha256:1fc388c3a0d34bd2045a6dadcb1020e069d5f876a187fd705de14b4440c00282`. Avisos de stb/função não usada/indentação legada e nota miniz de arquivos grandes são anteriores; não se anuncia ZIP64 ou compilação sem avisos.

ZIP local SHA-256: `4e4e959467d61a0e5a37be0b837709998c1ea91377a9625c211214291b9dfda5`. [Log integral do build e das duas rodadas](../validacao/correcao16/build-local.txt). A frase “Release idêntica já publicada” no log é saída de teste com API/subprocessos fictícios; não houve publicação real. Conferência de documentação: 41 arquivos; Markdownlint/actionlint sem erros; ícone, código Drive/OAuth e módulos de UI/controlador B originais preservados.

[Comparação da candidata / acesso ao novo PR](https://github.com/TemudjinBR/switch-file-manager/compare/codex/estabilizacao-final-0-10-15...codex/correcao-ftp-ordenacao-0-10-16). Commit funcional `ec8941d`; documentação/evidências em commit próprio. O PR será atualizado com run/artefatos/hashes do CI do head final, sem alegar CI antes de executá-lo.

## Kit fictício pronto para Android

O artefato separado **SwitchFileManager-testes-dirigidos** contém `SFM-testes-v0.10.16.zip`: arquivos de 1/9/10/1024/2097152 bytes, zero/empate/pastas e amostra binária fictícia de **44.678.682 bytes** com UTF-8/espaços, além de destino anterior fictício de 12.345 bytes. Inclui guia, manifesto e SHA-256. Nenhum PDF pessoal foi usado; a fixture do teste automatizado sob nome PDF é somente bytes gerados, sem interpretação de PDF.

Kit local SHA-256: `663f8ea5a4a53e736e032bb052595c8ce4dffa21e5601ef1d8fe05cbb914d854`. Gerador: `python3 tests/generate_physical_fixtures.py --output PASTA_NOVA`. Não sobrescreve pacote existente, confere ZIP/tamanhos/hashes por releitura e produz o mesmo ZIP em duas pastas distintas. O CI gera/upload esse kit somente em PR, separado de dist/ e da distribuição do aplicativo, sem alterar os gates de Release. O arquivo grande deve ficar no Android; copiar as pastas de destino/ordenação fictícias para uma pasta nova no SD, seguindo LEIA-ME. Não extrair sobre dados pessoais nem substituir pastas existentes. Isso prepara o material, mas a execução no Switch continua física e pendente.

[Prévia do painel ordenado](../validacao/correcao16/preview-size-panel.png) e [diálogo de diagnóstico](../validacao/correcao16/preview-size.png), renderer/main de produção com fonte DejaVu no host. Não são capturas do console.

## Arquivos alterados

- `src/network/wifi_transfer.cpp`: recepção/hash, prova de publicação/backup, resposta e diagnósticos; protocolo/porta 2121 mantidos.
- `include/security/sha256.h` e `src/updates/update_core.cpp`: algoritmo incremental existente extraído para header compartilhado, mantendo os mesmos vetores/testes do atualizador.
- `src/app/main.cpp`: aquisição/estado de tamanho, ordenação e diagnóstico somente leitura. B, seleção, Drive, dois painéis e logo preservados.
- Workflow: gera e disponibiliza kit fictício separado somente em PR, preservando checkout do head e gates.
- Testes FTP reais e shims de falha; frontend real com tamanhos; contratos físicos, inventário, VERSION, notas e documentação. Lista exata no diff do novo PR.

## Limitações restantes

Causa física exclusiva do 226 sem arquivo e da ordenação ainda não comprovada. POSIX/hook não emulam libnx/FAT32/exFAT, recursos, cache, latência e cliente RS no Lite. O código libnx consultado executa fsFsRenameFile e propaga Result; não há prova de que essa API informou sucesso indevido naquele aparelho.

fsync e releitura não garantem durabilidade contra corte de energia/controlador. Um backend que corrompe a única cópia antiga durante rename não pode ser reparado por hash; a candidata detecta e recusa sucesso, preservando o material disponível. Não induzir falha real no cartão. Sem ALLO, EOF não revela o tamanho que o cliente pretendia enviar; confere-se o conteúdo efetivamente recebido.

Arquivos podem ser alterados por comandos posteriores/outros escritores; não há lock global com UI/Drive ou cliente externo. A trilha registra comandos FTP, não eventos fora do processo. Verificação integral pode demorar; aguardar o resultado e não operar no mesmo arquivo em paralelo. Backups/parciais continuam consumindo SD. Nenhum protocolo novo de upload retomável foi anunciado.

## Reteste físico mínimo

Após instalar a candidata validada, usar **somente arquivos de teste**. Não repetir upload no arquivo pessoal original, não apagar configurações/parciais/backups e não provocar corte de energia/SD cheio. Testes 16 e 20–25 continuam fora deste pedido.

1. **Falha 6 — tamanho:** pasta com arquivos de 1 B, 9 B, 10 B, 1 KiB e 2 MiB de nomes diferentes, zero e pastas. Ordenar por tamanho e inverter sem marcas; conferir que os arquivos mudam de ordem e o foco é preservado. Se divergir, abrir Detalhes de tamanhos e registrar contagens, bytes/fonte e errno/Result, sem enviar arquivos pessoais.
2. **Falha 19 — FTP:** RS File Manager envia uma cópia fictícia de aproximadamente 43 MiB a uma subpasta de teste confirmada por PWD/CWD. Conferir 226 somente após verificação, presença na lista local e FTP e download de volta com conteúdo íntegro. Repetir sobre um destino de teste preexistente; conferir backup e novo conteúdo. Se houver 451/426, interromper repetição e registrar somente diagnóstico completo: ID/origem/caminhos/tamanhos/rename/etapa/errno/Result/resposta e último comando de alteração. Não limpar os arquivos encontrados.

Não revalidar quatro níveis de B nem refazer login Drive aprovado. Fonte/toque e desempenho no hardware são limites da candidata, sem exigir uma nova bateria de 98 testes.

## Instalação Android

Baixar o artefato do Actions verde do novo PR, extrair ZIP externo e **SwitchFileManager-v0.10.16.zip**. Fechar o app, guardar somente os NROs antigos identificados e copiar principal/auxiliar correspondentes para `switch/Switch File Manager/` na raiz do SD. Não apagar `switch/switch-manager/`, credenciais, favoritos, histórico, logs, journals, parciais, backups ou arquivos pessoais. Abrir o principal no caminho oficial e conferir 0.10.16/build do manifesto. Nenhuma Release estável ou instalação automática foi executada.
