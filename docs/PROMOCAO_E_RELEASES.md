# Versões e publicação

## Canais

- **Estável**: Release do GitHub sem a marca de pré-lançamento. É o canal
  padrão da atualização dentro do app (`releases/latest`).
- **Experimental**: Release marcada como pré-lançamento. Só aparece para quem
  escolhe o canal experimental em + → Sistema → Atualizações.

O executável é o mesmo nos dois canais; o canal fica só no manifesto
`update.json`. `VERSION` (X.Y.Z) alimenta o `.nro`, o manifesto e o pacote;
a tag é `vX.Y.Z`. Um número já publicado não é reaproveitado.

## O que a Release precisa ter

A atualização dentro do app só aceita a Release que traz, com os nomes exatos:

- `SwitchFileManager.nro` e `SfmUpdateHelper.nro`;
- `update.json` com versão, tag, commit, canal, tamanhos e SHA-256 dos dois `.nro`;
- `SwitchFileManager-vX.Y.Z.zip` para instalar pelo microSD e os `.sha256`.

A tag aponta para o mesmo commit gravado no manifesto, que precisa estar na
`main`.

## Como gerar

1. Juntar o trabalho na `main` com commit de junção (sem squash, para o commit
   compilado continuar existindo na `main`).
2. Rodar o workflow **SFM - CI segura** manualmente na `main`, com o canal
   `stable` (ou `experimental`). Ele compila com a credencial do Google Drive
   guardada nos segredos do repositório, roda todos os testes, confere o pacote
   e guarda o artefato `SFM-homologacao-<commit>` por 14 dias.
3. Baixar o artefato e publicar a Release `vX.Y.Z` com os arquivos de `dist/`
   e as notas de `release-notes/vX.Y.Z.md`.

## Regra de segurança dos workflows

Nenhum workflow pode escrever no repositório: o job `security` recusa
`contents: write`, `git push`, criação de Release e `pull_request_target`.
Por isso a publicação (passo 3) é feita fora dos workflows, pelo dono do
repositório ou com a autorização dele a cada versão. O workflow
`release.yml` fica desativado de propósito.

O processo antigo, com comentário de homologação e proteção da `main`, está
em [historico/PROMOCAO_E_RELEASES_0_10.md](historico/PROMOCAO_E_RELEASES_0_10.md).
