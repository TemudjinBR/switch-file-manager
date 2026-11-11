# Bloco 19 — Contrato entre a proteção da main e a publicação estável

**Situação: TESTE ISOLADO; nenhuma configuração administrativa aplicada.**

## Incompatibilidade encontrada

A Issue #13 indica inicialmente um ruleset. O código existente em `scripts/release_policy.py`, chamado por `scripts/github_distribution.py` no controlador estável, requer as informações de uma **proteção clássica de branch**:

- `branches/main.protected == true`;
- `branches/main.protection.required_status_checks.enforcement_level == "everyone"`;
- `branches/main.protection.required_status_checks.contexts` contendo **`tests` e `build`**.

Um ruleset isolado pode proteger a branch no GitHub sem produzir os campos clássicos exigidos pelo controlador. O controlador deve continuar recusando a publicação nesse caso: **não enfraquecer o gate apenas para fazê-lo aceitar qualquer configuração**.

## Configuração administrativa compatível (quando houver autorização)

1. Em GitHub: **Settings → Branches → Add classic branch protection rule**.
2. Branch name pattern **`main`** (somente esta branch).
3. Ativar **Require a pull request before merging**.
4. Ativar **Require status checks to pass before merging**, incluindo exatamente os checks **`tests` e `build`**, do GitHub Actions. Preferir **Require branches to be up to date before merging**.
5. Ativar **Require conversation resolution before merging**.
6. Ativar **Do not allow bypassing the above settings** (aplicável inclusive a administradores).
7. Não permitir force pushes, exclusões, ou bypasses de integrações.
8. Se não houver revisor independente, não configurar uma aprovação formal impossível de ser fornecida pelo próprio autor; a autorização expressa do proprietário continua obrigatória no fluxo do projeto.
9. Confirmar pela API que os campos clássicos exigidos pelo controlador foram retornados, além de inspecionar as demais opções na interface administrativa.
10. A proteção da branch não autoriza merge ou Release. A Issue #13 continua aberta até configuração efetiva e verificação.

Não assumir que a presença de checks no JSON sozinha comprova PR obrigatório, proibição de force-push/deleções ou demais controles; verificar esses itens separadamente.

## Testes executados

- `tests/test_sfm_classic_protection_contract.py`: onze testes **offline**, com dados inventados, cobrindo estado clássico compatível e recusas para ruleset-only, administrador sem exigência, ausência de checks, homologação incompleta e PR draft.
- Executar também `tests/test_release_policy.py` existente, sem modificar a política nem o controlador.
- `.github/workflows/sfm-contrato-protecao-classica.yml` tem trigger só por push de `codex/contrato-protecao-classica-0-10-21`, permissões `contents:read`, sem upload, merge, tag ou Release.
- O workflow também consulta `scripts/sfm_integration_audit.py --expect-snapshot`, que informa explicitamente prontidão **BLOQUEADA**, inclusive se os testes passarem.

## Garantias de preservação

Commit-base isolado: `ef1077674c095cf5a54808e165e0bea40fdbf52e`, Bloco 18 aprovado.
Nenhuma alteração em `scripts/release_policy.py`, `scripts/github_distribution.py`, código do NRO, logo, README, PRs originais, `main` ou Releases.

Referências oficiais:
- https://docs.github.com/en/repositories/configuring-branches-and-merges-in-your-repository/managing-protected-branches/managing-a-branch-protection-rule
- https://docs.github.com/en/rest/branches/branches
- https://docs.github.com/en/rest/repos/rules

**Pendências mantidas:** Issue #13 (proteção administrativa), Issue #14 (topologia real dos PRs), testes físicos 6 e 19 suspensos e ausência de autorização para publicação.
