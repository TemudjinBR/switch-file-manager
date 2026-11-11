# BLOCO 18 — Auditoria de bloqueios (somente leitura)

**Objetivo:** conferir automaticamente o snapshot de segurança de pré-integração, sem alterar a main, PRs, rulesets, tags, releases, arquivos do console ou executar testes físicos.

## Origem
- Branch isolada: `codex/auditoria-prontidao-isolada-0-10-21`.
- Origem aprovada: Bloco 17, `01058f56ed12207ebde21b2338f2d6c1380c5a6e`, execução https://github.com/TemudjinBR/switch-file-manager/actions/runs/42992363420.
- A árvore do aplicativo e os dois NROs permanecem exatamente como na candidata 0.10.21 testada no Bloco 17.
- O novo workflow apenas executa dez testes offline sobre a lógica de comparação e seis chamadas de leitura do GitHub.

## Bloqueios atuais
1. **P0** — proteção administrativa de main ausente; Issue #13 aberta. Nenhum ruleset foi ativado pelo assistente.
2. **P1** — PRs empilhados com históricos divergentes; Issue #14 aberta. Ensaio linear não é rebase real e não autoriza integração.
3. **Físicos** — cinco cenários da 0.10.21 aprovados pelo proprietário; testes antigos 6 (tamanho) e 19 (FTP) suspensos. **Não executar nem solicitar repetição.**
4. **Governança** — PR #2 é draft; os 11 PRs estão abertos, a main permanece inalterada e a última Release é v0.10.7. Qualquer alteração requer reauditoria.

## Comportamento implementado
- O script `scripts/sfm_integration_audit.py` usa somente HTTP **GET** para endpoints predeterminados do repositório; não contém comandos de merge, tags, upload ou Release.
- A opção `--expect-snapshot` **falha se ocorrer desvio do estado auditado**; ela **não declara prontidão**. Mesmo se a CI for verde, os bloqueios continuam.
- Qualquer mudança administrativa legítima invalida o snapshot antigo até ser reavaliado, em vez de ser interpretada automaticamente como autorização de integração.
- `.github/workflows/sfm-auditoria-bloqueios.yml` dispara somente por push desta branch isolada, com `contents:read`, sem artifacts ou permissões de escrita.
- Não modifica código-fonte, identidade visual, versão, automação de publicação, `main`, PRs originais ou nenhum canal de distribuição.

## Pendências externas
- A ativação da proteção da main exige acesso administrativo com ferramenta apropriada (não concedido a este conector).
- A integração real da pilha exige decisão e autorização expressa do proprietário.
- Sem publicação estável enquanto o processo de homologação e governança permanecer incompleto.
