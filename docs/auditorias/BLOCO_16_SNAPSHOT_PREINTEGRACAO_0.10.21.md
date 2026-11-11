# BLOCO 16 — Snapshot isolado de pré-integração da 0.10.21

**Estado: PREPARADO PARA CI / NÃO HOMOLOGADO / NÃO PUBLICADO**

## Origem e identidade
- Repositório: `TemudjinBR/switch-file-manager`
- Branch de trabalho: `codex/preintegracao-consolidada-0-10-21`
- Commit de origem exato da candidata PR #11: `99c553f15bedc45685606c2ae5537a018059b06d`
- Workflow derivado do PR #12: `9f0fe2c28b3dbb9849dfea7d6f136530d5e22806`, arquivo `.github/workflows/sfm-preintegracao.yml`
- A validação executa a candidata 0.10.21 com o workflow independente, sem modificar código-fonte, ícone oficial nem funcionalidades.
- **Não é merge dos históricos Git dos PRs**: é um snapshot de árvore de código para validar o estado conjunto, sem antecipar integração.

## Limites obrigatórios
- Somente este arquivo e `.github/workflows/sfm-preintegracao.yml` devem diferir do commit de origem.
- Trigger de CI exclusivo por push da branch acima; sem PR de integração, sem workflow_dispatch, sem uploads, sem tags, sem Releases.
- Token do workflow com `contents: read`; checkout sem persistir credenciais.
- Os dois NROs são compilados e testados, mas não distribuídos.
- Testes nativos exigem 382 casos, OK integral e zero testes dispensados.
- `main` preservada em `db81e91ff73852a933f8c93a5d4177c3a98de2f0` no pré-voo.

## Pendências fora do escopo
- Issue #13: proteção administrativa da `main` ainda não está ativa; sem resolver isso, não promover integração.
- PR #2 é draft. Todos os PRs continuam abertos, sem merge.
- Testes físicos 6 e 19 suspensos: pré-requisitos de homologação antes da publicação estável.
- A cadeia de PRs é divergente em histórico; será necessário reconciliar a topologia antes de qualquer merge futuro.
- A abertura deste snapshot não autoriza publicação de 0.10.21 experimental ou estável.

## Evidência a registrar após CI
- Link e SHA do run no GitHub Actions; resultado dos jobs host e nativo.
- Hashes SHA-256 de `SwitchFileManager.nro` e `SfmUpdateHelper.nro` apenas nos logs.
- Testes nativos e ausência de dispensas; zero artefatos de download.
- Estado inalterado da `main`, Releases e PRs originais.
