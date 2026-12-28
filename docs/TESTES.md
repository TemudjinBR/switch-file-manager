# Testes e validação

## Referência corrente — 0.10.21 experimental

Base PR #9 (`33ae8958616436fdb1135db49a0f64e5e34fe028`), branch `codex/inicializacao-drive-0-10-21`. [Inicialização e raiz Drive](historico/INICIALIZACAO_E_DRIVE_0_10_21.md) · [Relato recebido da 0.10.20](historico/RESULTADOS_FISICOS_0_10_20.md) · [Cinco verificações físicas](historico/CHECKLIST_UX_0_10_21.md). Splash com ícone oficial nativo, migração normal silenciosa e preparação Drive em segundo plano; navegação só publica listagens válidas e mantém a raiz autorizada. Testes físicos antigos 6/19 PENDENTES/SUSPENSOS. Sem merge ou Release. Cinco cenários físicos da 0.10.21 **aprovados por relato do proprietário (5/5)**; ver [registro e limites](validacao-console/v0.10.21.md). Não equivale a homologação integral. Testes antigos 6/19 suspensos, sem solicitar execução. Seções anteriores são históricas.

## Histórico — 0.10.19 experimental

Base PR #7 (`72ca843de6c592013dd2de1811d7d9fddfc5c640`), branch `codex/legibilidade-drive-progresso-0-10-19`. [Correções de legibilidade, Drive e progresso](historico/CORRECOES_UX_0_10_19.md) · [Relato físico 0.10.18](historico/RESULTADOS_FISICOS_0_10_18.md) · [Checklist focado](historico/CHECKLIST_UX_0_10_19.md). Preservar aprovações e ressalvas; origens legadas continuam sem teste físico. **Testes físicos antigos 6/tamanho e 19/FTP-persistência PENDENTES/SUSPENSOS**, sem convocação. As seções anteriores abaixo são históricas. Sem merge, Release, instalação ou exclusão de versões antigas.

## Continuação prioritária — 0.10.17 experimental

Base PR #5 (`0ce57a0164bb3759a1a12609bd853ec8012cf2ab`), branch `codex/organizacao-logs-atualizacao-0-10-17`. Leia primeiro [organização, migração, atualizador e logs](historico/ORGANIZACAO_E_LOGS_0_10_17.md). A raiz ativa é `sdmc:/switch/SwitchFileManager/`; caminhos legados citados nas etapas históricas abaixo são origens preservadas, não destinos de nova instalação. Não usar main, mesclar PRs ou publicar Release. OAuth e demais funções aprovadas permanecem; retestes físicos 6/19 ainda pendentes. A validação automática não equivale a homologação do Switch Lite.

## Casos novos e binários da 0.10.17

A suíte atual tem 315 casos descobertos; `python3 tests/run.py --nro SwitchFileManager.nro` inclui NRO, NACP, ícone e distribuição. Sem `--nro`, três verificações de binário são dispensadas explicitamente. Consultar o PR/TXT para o resultado da execução final e o artefato correspondente ao SHA revisado.

- Migração: origens legadas/plana, escolha de bundle, conflitos, parciais, arquivos ocultos próprios, escrita parcial, interrupção no meio da cópia, espaço/EIO/sync/publicação, troca atômica da pasta config e reinício, origens alteradas, reabertura exclusiva simulada do FS, idempotência e inativação de cópias reconhecidas.
- Logger: mensagens extensas, primeiro/resumo periódico/final, erros distintos, segredos/caminhos privados, duas sessões, abrupto, relógio inválido, offset desconhecido/+01:00, concorrência, orçamento e rotação sem exclusão.
- Drive: primeiro checkpoint ausente, 100 varreduras do mesmo órfão, primário ausente com cópias corrompidas, recuperação e regressões OAuth/Range.
- Atualizador e FTP: par novo/antigo, queda entre publicações, payload inválido, NRO em uso, falhas repetidas com restauração, acesso privado e substituição do executável bloqueados inclusive com variação de caixa.

Todos usam fixtures; nenhuma credencial ou arquivo do proprietário é acessado. Esses testes modelam comportamentos FS/host e não certificam FAT32/exFAT, Homebrew Menu nem o Switch Lite físico.

## Rodada corrente — 0.10.16

A [correção dirigida](historico/CORRECAO_FTP_ORDENACAO_0_10_16.md) parte de b80ac25/PR #4 e do [relato físico 16/2/7](historico/VALIDACAO_FISICA_0_10_15_FINAL.md). `test_ftp_publication` usa FTP real com fixture de 44.678.682 bytes, novo/substituição, LIST/MLSD/RETR/SD, reinício/reconexão e shims de rename sem efeito/corrompido, falhas de verificação e flush/sync/close. `test_frontend` acrescenta tamanhos reais 1/9/10/1024/2097152 bytes, zero, empates, pastas, inversão/foco e falhas de metadados explicitamente simuladas. O teste normal passou na base; não confundir injeção com causa física.

SHA-256 incremental foi compartilhado a partir do algoritmo já testado do atualizador. Regressões de Drive, B, sockets, UI e updater continuam obrigatórias. O [contrato de 25 testes](validacao/contrato-25-0.10.15.json) e os 98 históricos não são reclassificados pelo CI. Fonte de verdade desta entrega e contagens finais no relatório corrente; procedimentos anteriores abaixo permanecem aplicáveis/históricos.

## Fonte de verdade e limites

O [consolidado dos 98 testes físicos da 0.10.14](historico/VALIDACAO_FISICA_0_10_14_FINAL.md) permanece: 81 aprovados, dez falhas, um bloqueado, quatro não executados e dois dispensados. A [entrega da 0.10.15](historico/ESTABILIZACAO_0_10_15.md) identifica comandos, resultados, binários e CI desta execução. Relatos e contagens em missões anteriores são históricos; não substituem o consolidado. A aprovação do login pelo proprietário não é invalidada pelo relato histórico “Falha ao salvar login no cartão SD.”.

## Execução reproduzível

Requisitos host: Python 3, GCC/G++ C++17, fontes DejaVu em `/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf`. Bibliotecas padrão, E/S real em diretórios temporários e sockets loopback. Sem conta Google real, SD pessoal ou segredos no CI.

```bash
python3 scripts/menu_inventory.py --check
python3 scripts/check_docs.py
python3 tests/run.py
bash scripts/build.sh
```

Sem `--nro`, três verificações do artefato são explicitamente ignoradas. O script build.sh executa suíte host, build nativo do principal e auxiliar, validadores, suíte com NRO real e distribuição. Usa devkitPro nativo quando instalado ou `/workspace/sfm-environment/build.sh` neste ambiente em nuvem. O wrapper compila cópia descartável com devkitA64 r29.2 e libnx 4.12.0, imagem fixada por digest no workflow. Não editar fontes/scripts/ícone durante build, pois o ID depende desse conteúdo.

```bash
python3 scripts/validate_nro.py SwitchFileManager.nro
python3 scripts/validate_nro.py SfmUpdateHelper.nro --title 'Atualizador do Switch File Manager'
python3 tests/run.py --nro SwitchFileManager.nro
python3 scripts/package.py
(cd dist && sha256sum --check SwitchFileManager.nro.sha256)
(cd dist && sha256sum --check SwitchFileManager-v0.10.16.zip.sha256)
```

O CI de validação testa o checkout rastreável do PR, compila os dois NROs e valida o pacote **sem upload de binários**. A entrega privada anterior foi uma exceção autorizada e única, sem Release; ela não autoriza novos artifacts. Build ID identifica fontes; SHA-256 identifica os bytes concretos. Builds local/CI podem ter hashes diferentes por caminhos de compilação. Conferir ambos contra os metadados e o SHA exato registrado no Actions.

## Cobertura da estabilização

| Grupo | Prova real no host | Limite |
| --- | --- | --- |
| Downloads | test_download_manager: 1 KB, 3 MiB, CRC/tamanho/Range/versão, falhas de criação/escrita/sync/close, checkpoint inicial, sufixo preservado, arquivos existentes, outra conta, registros/backup inválidos e recuperação/reinício | Transporte fictício e E/S temporária; shim simula bloqueio da reabertura fsdev, não driver de SD |
| UI principal | test_frontend inclui main.cpp de produção e todos os módulos: botões press/release, ZL mantido+Y, todas as seleções/ordens, foco, busca/limpeza, B por nível, + raiz, toque, − aceito/recusado, progresso pausa/continua/cancela, fila de 20 tarefas com cópia/movimento e persistência real de favoritos/histórico | HID/toque/teclado são fixtures; não controle físico |
| Árvore Drive | scanDriveTree/dlTree reais com HTTP fictício, 1 KB/3 MiB, subpastas UTF-8/espaços e shim fsdev | Sem OAuth/SSL reais |
| Todos os menus | test_dialog_inventory gera dataset de cada chamada real inventariada; mede fonte via renderer, confere textos/opções integrais, páginas, índice lógico, toque e botões. Erros, CRLF, UTF-8 e nomes/opções extensos | DejaVu substitui a fonte compartilhada do Switch; inventário de chamadas complementado pelos fluxos do main |
| FTP | test_network: servidor real com ftplib PASV/EPSV/PORT, CWD/PWD/STOR absoluto/relativo/subpasta, CWD recusado, bytes/destino/226, reset de cliente, fsync/close e preservação | Loopback POSIX, não cliente Android específico |
| Concorrência | test_concurrent_network: FTP e Drive no mesmo processo, barreira HTTP exige concluir FTP antes de liberar Drive; upload/download/navegação, 4 clientes, parada/reinício, fsdev exclusivo | Não emula BSD IPC/NIFM, TLS ou recursos reais do Lite |
| Data remota | test_network verifica modifiedTime na consulta e payload; test_file_time valida RFC3339, UTC, offsets, frações, bissextos e inválidos | Não altera relógio nem requer serviço do console |
| Atualizador | test_updater: offline não inicia consulta/intervalo; retorno de rede, cache, worker, erro HTTP, 404, 403 distinto de rate limit, 429/cabeçalhos, notas vazias e UTF-8 longo; antigas transações auxiliares preservadas | Não baixa/instala/recupera atualização real nesta investigação |

## Regressões mantidas

Testes anteriores de operações/cópia/movimento, fila/seleção/contextual, ZIP miniz/CRC/traversal, caminhos FAT/exFAT/UTF-8, logs concorrentes/rotação/falha, OAuth/token/PKCE/contas/servidor local, rede/sockets/reinício, identificação de NRO/cópias e distribuição continuam na suíte. Persistência OAuth usa dados fictícios e rename sem sobrescrita do fsdev, com ENOSPC/EROFS/EIO/EINTR e recuperação. NACP, ícone oficial e QR têm comparação binária/pixels, além da versão real extraída do NRO.

`HOST_TEST` não faz parte do build Switch. A porta 2121 continua em produção; os testes usam porta efêmera. O stub cobre fronteiras do SDK, não aprovação de firmware, SSL ou política Google. Não anunciar retomada de upload a partir dos testes de download.

## Evidência vermelho → verde

Os casos foram executados antes e depois de cada grupo: download que reabria parcial e mascarava errno; sufixo descartado; B/layout; foco trocado e modifiedTime ausente; backup/parcial FTP descartado e CWD recusado seguido de STOR relativo; consulta offline; recuperação de backup CRC e material desconhecido. O [relatório](historico/ESTABILIZACAO_0_10_15.md) registra resultados por grupo e aponta arquivos de evidência. Não considerar uma asserção estática isolada prova de funcionalidade no console.

## Revisão visual e documentação

```bash
python3 scripts/menu_inventory.py --check
python3 scripts/check_docs.py
git diff --check
npx --yes markdownlint-cli2@0.18.1 README.md CHANGELOG.md 'docs/*.md' 'docs/screenshots/*.md' 'docs/historico/*.md' 'assets/branding/*.md' 'third_party/*.md'
```

Prévia real do renderer/main host (não captura do Switch):

```bash
SFM_PREVIEW_OUTPUT=/tmp/sfm-preview PYTHONPATH=tests python3 -m unittest test_frontend.FrontendTests.test_actual_menu_about_sort_and_error_frames_render_inside_screen
```

Pillow é opcional para converter PPM em PNG, não dependência do CI/teste. Os arquivos em `docs/validacao/estabilizacao15/` foram inspecionados visualmente e são identificados como fixtures host. O logotipo e o QR oficiais não foram alterados.

## Próxima validação física e Release

Usar somente a [lista curta de reteste](historico/ESTABILIZACAO_0_10_15.md#reteste-físico-dirigido), não repetir os 98 testes nem todos os menus. Não reabrir 5, 83/95 ou confundir 34 com 42. Registrar versão/build/caminho, modo applet/memória completa e FAT32/exFAT quando conhecidos, sem inventá-los. Não provocar falhas destrutivas no cartão pessoal.

Release exige PR revisado, CI do SHA exato, NRO/auxiliar/pacote verificados e homologação física registrada/aceita, além dos gates existentes de promoção. Esta missão não faz merge, não muda main, não publica Release nem ativa atualização. Históricos: [Missão 3.6](historico/MISSAO_3_6.md), [Missão 3](historico/VALIDACAO_MISSAO_3.md) e [simultaneidade 0.10.12](historico/VALIDACAO_MISSAO_3_2_SIMULTANEIDADE.md).

## Regressões de ordenação — Macro 57

Consulte a [causa e matriz de 30 casos](historico/ORDENACAO_MACRO_57.md) e o
[roteiro físico dirigido](historico/CHECKLIST_HOMOLOGACAO_MACRO_57.txt). Teste 6 aguarda
nova homologação; teste 19/FTP aprovado pelo proprietário no build base, preservado.
