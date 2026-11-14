# Ordenação de arquivos e subpastas — Macro 57

O proprietário confirmou no Switch Lite, build `v0.10.21-7b87862c2817`, que as
opções funcionavam em listas só de arquivos, mas falhavam com subpastas. O FTP
(teste físico 19) foi aprovado. O teste 6 exige nova homologação após esta correção.

## Causas demonstradas e limites da evidência

O comparador agrupava pastas primeiro, mas aplicava a direção antes do desempate
por nome. Assim, em tamanho e empates de data/tipo, as pastas voltavam sempre a
A–Z. O critério Tipo ainda interpretava o sufixo de uma pasta com ponto como
extensão de arquivo. Datas ausentes eram tratadas como uma data real anterior às demais.

O `fsdev_stat` de diretórios no
[libnx 4.12.0](https://github.com/switchbrew/libnx/blob/v4.12.0/nx/source/runtime/devices/fs_dev.c)
zera `stat`, preenche modo/nlink e retorna sem consultar timestamps. O shim de
teste reproduz especificamente tamanho/data zero dos diretórios, sem afirmar
emular o SD inteiro. Isso explica uma fonte concreta de empates no Switch.

Trinta testes novos da UI real produziram **dez falhas antes** e passaram depois.
Os casos Nome A–Z/Z–A passaram também antes: não foi reproduzido no host o relato
generalizado de que Nome nunca funciona com pastas. Não se atribui essa parte a
uma causa física não medida; o roteiro pede evidência precisa caso reapareça.

## Contrato aplicado

Pastas continuam primeiro em todos os critérios e sentidos. A direção vale dentro
de cada grupo, sem inverter a posição dos grupos.

| Critério | Subpastas | Arquivos |
| --- | --- | --- |
| Nome | Nome sem diferenciar maiúsculas ASCII; A–Z/Z–A | Mesmo critério anterior |
| Tamanho | Nome no sentido indicado; sem total recursivo | Bytes reais; desconhecidos no fim nos dois sentidos |
| Data | Datas disponíveis; ausentes no fim; empate/fallback por nome no sentido indicado | Datas disponíveis; ausentes no fim; empates por nome A–Z |
| Tipo | Todas são pastas; nome no sentido indicado, mesmo se houver ponto | Extensão, mantendo desempates por nome A–Z |

Desempates finais por nome exato/chave continuam determinísticos, inclusive para
nomes duplicados no Drive. Tamanho não é contagem de entradas nem soma de uma
árvore; não foi adicionada varredura recursiva que bloqueasse a UI. O menu informa
a política e a quantidade de subpastas sem data. Não há valores fictícios de 1970.

Ordenar conserva a chave focada, marcações e visibilidade do cursor. Critério e
sentido persistem em busca, atualização e navegação na sessão; não são uma nova
configuração persistente no SD. Atualizar continua limpando marcações, como antes.

## Regressões e entrega

A matriz tem 24 combinações: três composições × quatro critérios × dois sentidos.
Mais quatro cenários modelam diretórios sem data, um usa 26 pastas/foco/rolagem e
outro verifica IDs duplicados/datas desconhecidas no painel Drive. Os testes usam
arquivos temporários, callbacks de menu e renderer reais; não alteram dados do dono.
Os testes antigos de tamanho continuam conferindo os mesmos bytes e desempates
dos arquivos; somente a expectativa de direção das subpastas foi atualizada.

Toda a suíte existente de FTP, ZIP, Drive e atualizador permanece. O teste físico
19 continua aprovado pelo relato do proprietário, sem exigir repetição física.
Os resultados do CI não substituem o teste físico 6, que fica aguardando reteste.

O [roteiro mínimo](CHECKLIST_HOMOLOGACAO_MACRO_57.txt) acompanha a preparação
offline do próximo kit. Sem upload nesta missão. A autorização de um artifact do
PR27 já foi consumida; ela não se aplica ao novo build. Nenhum merge, Release,
auto-update, publicação pública ou alteração de PR histórico foi autorizado.
