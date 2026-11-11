# Bloco 12 — entrega documental e pré-auditoria (Missão 13)

**BLOQUEADO POR INFRAESTRUTURA. Nenhum NRO compilado. As três verificações binárias seguem PENDENTES, NÃO APROVADAS.** Os testes físicos 6 e 19 permanecem suspensos. 0.10.21 experimental; sem autorização de execução de CI, integração ou Release.

## Escopo e integridade

Seis arquivos publicados: os três relatórios originais, a proposta CI convertida de .yml para .txt sem mudar seus bytes, este índice e SHA256SUMS. Nenhum log bruto, binário, ZIP, imagem ou cache foi incluído. Os relatórios são registros históricos do Bloco 12; suas referências locais e declarações de ausência de escrita descrevem aquele bloco, não esta entrega documental posterior. O índice e o manifesto foram adaptados ao subconjunto publicado; o manifesto local original incluía evidências não publicadas.

Base imutável documental: f10b9da23b964bfa8dabeca7c1ed01f225182b76. Nova branch: codex/entrega-documental-bloco-12-0-10-21. Caminho: docs/auditorias/entrega-bloco-12/. Nenhuma mudança fora dessa pasta.

## Pré-auditoria da proposta — análise estática, não execução

Fonte candidata revalidada: PR #11, 1931ecfcd9346317324422862bde696a8985bb6b. Patch de contenção correspondente permanece proposta para aplicação futura apenas após autorização. Nenhum patch aplicado remotamente nesta missão.

A proposta usa push restrito a codex/validacao-nativa-isolada-0-10-21, job com guarda da mesma ref, contents:read, checkout por github.sha e pin de action, persist-credentials:false, conferência de HEAD/workflow_ref, container devkitPro por digest, instalação efêmera de fonte QA, make -j2 e validação dos dois NROs. Não há workflow_call, upload/download-artifact, publisher ou comando de escrita Git remota. O token automático de checkout é somente leitura; não há segredo de usuário. Os scripts de publicação não são chamados produtivamente; a suíte contém testes com mocks e empacotamento LOCAL, que não constituem publicação.

A pré-auditoria leu tests/run.py e os corpos dos três testes no snapshot congelado. --nro define SFM_TEST_NRO e a descoberta integral os inclui:

| Teste pendente | Exigência e cobertura proposta |
| --- | --- |
| test_compiled_nro_and_distribution | NRO principal real válido e versão correta; pacote local determinístico, arquivos, manifesto, instruções, hashes e integridade ZIP. Executado pela suíte com --nro. |
| test_compiled_helper_has_matching_version_build_and_official_icon | SfmUpdateHelper.nro ao lado do principal; versão, build identity, título e bytes do ícone oficial. O helper é compilado e validado ANTES da suíte. |
| test_compiled_nro_contains_unchanged_official_icon | Validação do principal e comparação dos bytes do ícone incorporado com assets/icon.jpg. Incluído na suíte integral. |

Os três estão contemplados no desenho; nenhum foi executado ou aprovado nesta missão. O teste de pacote possui fallback de helper fictício para fixtures, mas a proposta exige helper real e seu validador antes de iniciar a suíte: ausência/invalidade deve interromper o job, sem aceitar esse fallback como evidência nativa. A suíte ainda contém fixtures fictícias legítimas, que não equivalem a compilação dos executáveis.

O pipeline propõe 382 casos no SHA atual, OK sem skipped/falhas/erros, pipefail, hashes dos dois NROs e diff final limpo. Mudança de contagem exige auditoria, sem redução automática. A compilação e os validadores não foram executados. O Bloco 12 validou sintaxe local; isso não comprova que o GitHub aceitará ou completará o job.

## Riscos e decisões pendentes

- Disponibilidade/capacidade do runner, rede apt, pacman e versões efetivas GCC/libnx, fonte DejaVu e comportamento do container precisam de evidência real. Pacotes apt não estão fixados por versão; o digest da imagem não fixa essa instalação posterior.
- github.sha seria o novo commit isolado, e não o SHA histórico puro. Confirmar ancestralidade, patch atômico dos quatro workflows e somente o novo workflow adicional; código/VERSION/ícone devem permanecer iguais. Não há merge sintético nesse ensaio por push sem PR.
- Semântica real de seleção de YAML, permissões e execução depende do GitHub. Não inferir êxito remoto da análise estática. Revalidar árvore, refs, novos callers e gatilhos imediatamente antes de qualquer implantação autorizada.
- Os NROs e pacotes temporários ficam no workspace efêmero, sem upload ou retenção por artifacts. A proposta não fixa retention de logs; aplica-se a política do repositório/GitHub, não alterada aqui. Hashes nos logs não entregam um binário para validação física.
- A ausência de publicadores é comprovada para os caminhos auditados; alterações posteriores invalidam a análise. Um PR ou push diferente não está autorizado implicitamente.
- Revisão humana elegível, proteção main e política de Release compatível continuam decisões separadas. Nenhuma execução do CI está autorizada por esta publicação.

## Segurança desta publicação documental

Foram relidos os quatro workflows herdados da base: build tem push somente main, PR, dispatch/call; experimental somente dispatch; release dispatch/call; validate somente call. Main atual possui somente build legado com push main/dispatch. Não há create, workflow_run ou outro gatilho aplicável à criação/push da branch documental. Sem PR e sem dispatch, não há caminho para compilação, upload ou publicação. [skip ci] no commit é precaução adicional, não a única barreira. A proposta está fora de .github/workflows e em formato .txt inerte. Nenhum workflow ativo/permissão/configuração foi modificado.

Pré-voo: 15 branches, 11 PRs abertos, 66 runs; conferência posterior deve verificar apenas a adição desta branch e nenhum novo run ou mudança dos PRs/branches anteriores. Não foram executados testes físicos, limpeza Docker ou comandos da proposta.

## Arquivos e SHA-256

- [BLOCO_12_COMPILACAO_E_TESTES_NATIVOS_0.10.21.txt](BLOCO_12_COMPILACAO_E_TESTES_NATIVOS_0.10.21.txt) — `663cb47d722efaaf2748043bbd8e9f3df00c8cd453f124a94f32874abbdcaac7`
- [BLOCO_12_DECISAO_E_ALTERNATIVA_SEGURA_0.10.21.txt](BLOCO_12_DECISAO_E_ALTERNATIVA_SEGURA_0.10.21.txt) — `c149826716a513151e36d13e63aab4fce64f703eadb9c19caedb32867a3d29c8`
- [BLOCO_12_DIAGNOSTICO_ARMAZENAMENTO_0.10.21.txt](BLOCO_12_DIAGNOSTICO_ARMAZENAMENTO_0.10.21.txt) — `c9c295e72ee2b24c955d295f2a560f90a543c4fff39d68b43885bad982a59137`
- [PROPOSTA_CI_NAO_EXECUTADA.txt](PROPOSTA_CI_NAO_EXECUTADA.txt) — `73c6883c4acba5dde540941d6e238a5847acbf25ba989f5b1cb74520ec607c9d`

[SHA256SUMS](SHA256SUMS) contém cinco hashes, incluindo este índice, sem autorreferência. Verificação: sha256sum -c SHA256SUMS. O hash do próprio manifesto será informado na entrega.
