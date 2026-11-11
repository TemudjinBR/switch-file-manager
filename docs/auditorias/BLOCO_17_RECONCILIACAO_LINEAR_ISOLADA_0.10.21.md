# Bloco 17 — Simulação linear segura, não integrada, da versão 0.10.21

**ESTADO: SOMENTE TESTE ISOLADO — PROIBIDO MERGE/PUBLICAÇÃO.**

## Motivo
Os 10 PRs da cadeia principal (#1–#9 e #11) receberam commits novos de proteção de CI em branches separadas, causando divergência na topologia. O GitHub requer histórico linear para integrar PRs empilhados.

## Método e limites
- Criados dez **novos commits de snapshot de árvore**, ligados linearmente entre si desde o commit `main` `db81e91ff73852a933f8c93a5d4177c3a98de2f0`. Cada árvore tem SHA **idêntico** ao estado auditado do respectivo PR após a proteção de CI.
- Esta simulação **não rebaseia nem modifica** os PRs originais; também **não preserva o SHA de cada commit de funcionalidade anterior** (histórico condensado por snapshots).
- A árvore funcional final anterior ao workflow é **exatamente** a do PR #11 `99c553f15bedc45685606c2ae5537a018059b06d`, árvore `d6dc602a4fed504294910cfc0d991800610bf4d1`. Isto garante igualdade de conteúdo final, não validação individual de um futuro rebase real.
- O workflow independente deriva do teste do Bloco 16, com destino exclusivo `codex/reconciliacao-linear-simulada-0-10-21`, permissão `contents:read` e sem uploads, merge ou Release.
- **PR #12** é uma ramificação de CI documental separada: reaproveitamos seu mecanismo testado, **não** seus commits/documentos integralmente nem seu histórico.
- PR #2 segue como rascunho e não deve ser integrado por este experimento.

## Cadeia linear gerada (árvores idênticas às versões auditadas)
| PR | HEAD original protegido | Commit sintético de teste | Tree Git |
|---|---|---|---|
| #1 | `c1f792366eb2e80907b762547b25d8ac2e5ab971` | `208d9a79ca6c25c1d3cb8e977df1a6e0b9c8c076` | `4986e4e51d26cc9a6b850f6e98e7fc900fd809b5` |
| #2 | `9d307b6dc226c6aba005de7ff98b86123fa8672c` | `c9dbaba98fb97096245bd5cbc9794cccaa033cb5` | `40e54c84eb29277361112f491c4dac9e5d8658ce` |
| #3 | `0344a855f9c6044ffbded3485c9bf90ff6374582` | `54d1c25c981a81fa9932b413cb993f92e887b408` | `700b8ef66a0b9f4e78471c9b6da0060f06d7c97d` |
| #4 | `083d58affd2d23dafd413ae87722810afc69ab14` | `c64dd2f06d7f064df4e001e55191b70bd668bbfb` | `b1db632893dc4a16e98bf91469e80328ca915345` |
| #5 | `cebb33c9279756b3e1263995e5dd9c055967c0db` | `83aea99ec2150ae24e1faa60b27a6ce1498c13b4` | `b70a52691d6f7ef8c53a2732fbfa833478167daf` |
| #6 | `efdfbb4e9690bbd5bee54198901f56ae064c8ca2` | `2cfb174ff1809a3760a9f2290212afc214bc855a` | `08c7a156cc26f7135e81a76e5e54d55d34c731de` |
| #7 | `ca2a53985341194773c392610267b8b8b08ac338` | `0ed86d388f7fce793274bd923f41dac4d5977c4a` | `d0ba09878f82c4e854728a2720e8232fd92e0e1b` |
| #8 | `4f62c6efaa9fc613d586399331c96f2a032fc796` | `2e32c7640f7939b1c3f1462b187044d80e83c3ec` | `abb844b0c0ef14850c914beecbc5084de45d2605` |
| #9 | `d99022dd65e550a6a10c927226cbcb941aa55b0f` | `c97774020ac567622e06aaa9768d38b17a4abcd0` | `1f9c615a37cdc9b4d738e0410ee2d718f0562a06` |
| #11 | `99c553f15bedc45685606c2ae5537a018059b06d` | `ddff3004db27a7d4055bb0e95dd51db4dfbfbe8d` | `d6dc602a4fed504294910cfc0d991800610bf4d1` |

## Critérios de aprovação
1. Workflow dispara **somente** por push desta branch; conferir Git SHA e a cadeia de onze commits (dez snapshots + um commit documental/CI).
2. Cada snapshot conserva o mesmo tree SHA do PR original; conferir 10/10 no job host e nativo.
3. O último snapshot é byte a byte idêntico à árvore da candidata do PR #11; as únicas diferenças no commit final são este manifesto e o workflow.
4. Compilar `SwitchFileManager.nro` e `SfmUpdateHelper.nro`; exigir **382 testes nativos, 0 dispensas, OK**, hashes nos logs.
5. Nenhum artefato publicado, sem PR novo, sem merge, sem tag nem nova Release; `main` preservada.

## Pendências que NÃO ficam resolvidas por este snapshot
- Rebase ou integração real dos PRs originais; este é apenas um **ensaio linear equivalente em conteúdo**.
- Issue #13: proteção administrativa da `main` ausente; exige ação autenticada de administrador ou ferramenta com permissão adequada.
- Testes físicos 6 e 19 suspensos até a autorização de homologação; **não antecipar publicação estável**.
- Sem autorização expressa do proprietário, nenhuma integração ou distribuição.

## Fontes
- https://docs.github.com/en/pull-requests/how-tos/merge-and-close-pull-requests/merging-stacked-pull-requests
- https://docs.github.com/en/pull-requests/how-tos/create-pull-requests/managing-stacked-pull-requests
