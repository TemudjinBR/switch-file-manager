# Bloco 11 — entrega documental

Relatórios históricos da implementação **somente local** das contenções P0, com 12 patches propostos (7 conteúdos distintos). Os patches são documentos para revisão: NÃO foram aplicados às branches funcionais.

**A compilação nativa ficou pendente por falta de espaço no Docker, antes de compilar. Os três testes binários dispensados NÃO podem ser considerados aprovados.** As suítes de host e simulações locais não equivalem a validação nativa, GitHub Actions ou homologação física. Versão 0.10.21 experimental; testes físicos antigos 6 e 19 suspensos.

Esta entrega publica exclusivamente 17 arquivos: três relatórios TXT, doze patches, este índice e SHA256SUMS. Não inclui logs, binários, ZIP, credenciais ou dados pessoais. Referências a caminhos locais/evidências nos relatórios pertencem ao ensaio original; esses arquivos auxiliares não são publicados aqui. As declarações de ausência de escrita remota nos relatórios descrevem a implementação local anterior, não esta entrega documental autorizada.

## Segurança desta entrega

Branch nova: `codex/entrega-documental-bloco-11-0-10-21`.
Base documental imutável: `285c9cee252b5669058f5f081fbe158d5dcdbcd5`.
Os quatro workflows herdados foram lidos integralmente: build tem push somente main, PR, dispatch e call; experimental somente dispatch; release dispatch/call; validate somente call. Não há create, workflow_run, schedule ou gatilho de publicação documental. A branch nova não é main e não tem PR. Commit documental com [skip ci] como proteção adicional. Nenhum workflow é modificado. Não haverá dispatch manual, PR, merge, tag ou Release.

## Arquivos e hashes SHA-256

- [BLOCO_11_IMPLEMENTACAO_LOCAL_E_DIFFS_0.10.21.txt](BLOCO_11_IMPLEMENTACAO_LOCAL_E_DIFFS_0.10.21.txt) — `68068f700ef413c1e1a03b519160ceaa17378bdd8e524baf5c6d4f338eef783b`
- [BLOCO_11_PLANO_IMPLANTACAO_CONTROLADA_0.10.21.txt](BLOCO_11_PLANO_IMPLANTACAO_CONTROLADA_0.10.21.txt) — `52c81d2b4966f413e7093af3558452ddd6a7659f59390087ad65f774591be440`
- [BLOCO_11_TESTES_E_SEGURANCA_0.10.21.txt](BLOCO_11_TESTES_E_SEGURANCA_0.10.21.txt) — `44ad0a4eea684c3873136cba7a9edb45f3584f32c12986616a9d0475fb9eb5bc`
- [patches/main-db81e91ff738.patch](patches/main-db81e91ff738.patch) — `94243c541b8995c53c2924346725abb6eb35312fa5281d064f9e5ace7f9cde1f`
- [patches/pr1-84e3f769e693.patch](patches/pr1-84e3f769e693.patch) — `4d5316de2a5cbd24feff2028c28fa39b978f95177621fc281f269339cf057375`
- [patches/pr11-1931ecfcd934.patch](patches/pr11-1931ecfcd934.patch) — `421fcca9ce1cc61bf1379c38ccf53631a82724ec50e55ece1ed23be7964fb40f`
- [patches/pr12-e6d543f646e8.patch](patches/pr12-e6d543f646e8.patch) — `d7d6fce872dff9539dd6e7d5575b0822db3a3d5439b24276b1f545bfa700100a`
- [patches/pr2-02d6b065bb20.patch](patches/pr2-02d6b065bb20.patch) — `4d5316de2a5cbd24feff2028c28fa39b978f95177621fc281f269339cf057375`
- [patches/pr3-46a2f1b96665.patch](patches/pr3-46a2f1b96665.patch) — `3fda53feb60e29dc1b216861719a5b62e3ed3c9a303ea72834acc6c787b85bf9`
- [patches/pr4-b80ac256e0bd.patch](patches/pr4-b80ac256e0bd.patch) — `3fda53feb60e29dc1b216861719a5b62e3ed3c9a303ea72834acc6c787b85bf9`
- [patches/pr5-0ce57a0164bb.patch](patches/pr5-0ce57a0164bb.patch) — `8c86e8f4da2baf6d80f6ed9154477b005a83188501e2dd5b88a3e30fdb41dccc`
- [patches/pr6-6c694ffb59d9.patch](patches/pr6-6c694ffb59d9.patch) — `8c86e8f4da2baf6d80f6ed9154477b005a83188501e2dd5b88a3e30fdb41dccc`
- [patches/pr7-72ca843de6c5.patch](patches/pr7-72ca843de6c5.patch) — `6ccdc5c695c4d1688e75f1336db937a420e3d730ccfa7906ef212304ac7b0219`
- [patches/pr8-190b618d05ac.patch](patches/pr8-190b618d05ac.patch) — `6ccdc5c695c4d1688e75f1336db937a420e3d730ccfa7906ef212304ac7b0219`
- [patches/pr9-33ae89586164.patch](patches/pr9-33ae89586164.patch) — `421fcca9ce1cc61bf1379c38ccf53631a82724ec50e55ece1ed23be7964fb40f`

[Manifesto SHA256SUMS](SHA256SUMS) lista os 16 arquivos, inclusive este índice. O próprio manifesto é excluído para evitar autorreferência. Conferência: `sha256sum -c SHA256SUMS`. O hash do manifesto será informado junto ao link permanente da entrega.
