# Validação física recebida — 0.10.15

Fonte: TXT do proprietário “SWITCH_FILE_MANAGER_0.10.15_CORRECAO_FTP_ORDENACAO_CODEX.txt”, adotado expressamente na conversa. Base fisicamente testada: PR #4, `codex/estabilizacao-final-0-10-15`, commit `b80ac256e0bdf62535781fcbba2fb5c90b6f71f3`. Nenhum teste deste documento foi executado pela equipe no hardware.

**16 aprovados, duas falhas e sete não testados**. [Contrato por ID](../validacao/contrato-25-0.10.15.json). Host/CI da 0.10.16 não reclassificam esses estados físicos.

| Etapa | Aprovados | Falhas | Não testados |
| --- | --- | --- | --- |
| 1 — retorno B em quatro níveis | 1–4 | — | — |
| 2 — organização e seleção | 5, 7–11 | 6: tamanho não ordena em nenhuma pasta testada | — |
| 3 — downloads Drive | 12–15, 17–18: arquivo/pasta/listagem/pausa/cancelamento | — | 16: recuperar tarefa antiga |
| 4 — FTP e posteriores | — | 19: STOR 226 sem arquivo visível | 20–25, interrompidos por segurança |

## Falha 19 — evidência recebida

Cliente Android RS File Manager enviou `APOSTILA - Botânica.pdf`. O Android informou conclusão. O diagnóstico do console registrou servidor ativo na porta 2121, `STOR codigo=226`, destino `/TEMPORARIO/APOSTILA - Botânica.pdf`, **44.678.682 bytes**, campo backup com sufixo `.sfm-backup`, seguido de `Listagem: /TEMPORARIO`.

O proprietário não encontrou o arquivo em `sdmc:/TEMPORARIO/` no painel local, mesmo atualizando e reiniciando normalmente o app, nem pela listagem/pesquisa FTP do Android. Não houve erro exibido. Esse relato **não prova** que o arquivo existe, que o backup foi preservado ou que o cartão está defeituoso. Não foram recebidos o arquivo, SD, logs brutos completos ou sequência integral de comandos do cliente.

## Tratamento dirigido

A 0.10.16 exige prova de publicação por releitura, tamanho e SHA-256, verifica backup e registra caminhos/etapas/respostas. O cenário normal de 44.678.682 bytes funciona no host; simulações reproduzem 226 indevido no código anterior quando rename informa sucesso sem produzir o arquivo correto. São falhas injetadas, não causa física comprovada.

A ordenação numérica normal também funciona no host com 1 B, 9 B, 10 B, 1 KiB, 2 MiB, zero, empates e pastas. A candidata reforça aquisição via fstat e diagnóstico de tamanho desconhecido/divergente. Não se atribui a falha física ao usuário, cartão ou pastas sem prova.

Preservar os 16 aprovados, especialmente B e downloads/pausa/cancelamento. Testes 16 e 20–25 permanecem não testados; esta missão solicita somente o [reteste mínimo das falhas 6 e 19](CORRECAO_FTP_ORDENACAO_0_10_16.md#reteste-físico-mínimo). Acentos no teclado continuam dispensados; nomes UTF-8 existentes e espaços são preservados. O [contrato histórico dos 98 testes](VALIDACAO_FISICA_0_10_14_FINAL.md) permanece intacto.
