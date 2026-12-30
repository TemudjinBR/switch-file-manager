# Problemas conhecidos

## Versão atual — 0.17.5 (teste; estável: 0.16.0)

- Repaginada (0.17.0): telas novas, temas, idiomas e o assistente Adicionar
  arquivos só foram conferidos no computador. Inglês e espanhol cobrem as
  telas e mensagens principais (0.17.5); textos técnicos de diagnóstico,
  registros e nomes de arquivos ficam como estão.
- Com uma janela de pergunta aberta no meio de uma cópia, download ou envio
  pelo celular (ex.: "Parar agora?" ou os detalhes do ZR), a transferência
  espera a resposta; deixar a janela aberta por muito tempo pode fazer a
  conexão cair (o Drive retoma depois; o envio pelo celular precisa recomeçar).
- 7z: os métodos Deflate, Deflate64 e outros raros ainda não abrem (o app
  avisa qual falta). A senha do 7z e do ZIP é conferida sem a aceleração do
  processador do Switch: abrir um 7z com senha pode levar alguns segundos.

- Fora a instalação pelo microSD, as funções de jogos (0.12.1 a 0.16.0)
  ainda não foram testadas no Switch; ver "Estado dos testes" no
  [README](../README.md#estado-dos-testes).
- HD/pendrive em NTFS e EXT: só leitura; arquivos comprimidos ou
  criptografados pelo Windows não são lidos.
- FTP sem senha; o envio pelo celular aceita só quem tem o endereço com o código (0.17.0). Use só em rede de casa.
- Mover jogo entre cartão e console usa cópia própria do app (o atalho do
  sistema só existe até o firmware 9.2.0) e confere cada parte; ainda sem
  teste no aparelho.
- Fila de instalação e fila de transferências somem ao fechar o app.

As seções abaixo descrevem a 0.11.0 e versões anteriores.

## Referência corrente — 0.11.0

Estado da v0.11.0 publicada: dois painéis
microSD/Drive, menu X único, Google Drive **somente** em Acesso
simplificado (`drive.file` + Google Picker, credencial do projeto
embutida), FTP local, ZIP sem senha, RAR com/sem senha (UnRAR no CI
oficial), abrir/instalar homebrew `.nro`. Licença **MIT** (`LICENSE`);
terceiros em `THIRD_PARTY_LICENSES.md`. O binário final foi homologado
e aprovado no Switch Lite do autor (`SwitchFileManager.nro` SHA-256
`6a95f2e371acdb9df746ff642dab4578514fba7c64bc542485006f2e6acd9dcb`).

Limitações declaradas desta versão:

- Retomada de download interrompido acima de 2 GiB não é garantida
  (teste de bancada conhecido); pode ser preciso baixar do zero.
- ZIP com senha: itens protegidos ignorados com aviso. 7z não suportado.
  Não há aviso de senha antes de baixar do Drive.
- Instalação de jogos (`.nsp`/`.xci`/`.nsz`) fora de escopo.
- Fila local (até 20 tarefas) vive só na memória e some ao fechar.
- FAT32 recomendado; exFAT/ZIP64 não homologados. Arquivo único acima de 4 GiB pede confirmação (seguro em exFAT,
  risco em FAT32), com opção de não mostrar o aviso novamente;
  reative em Sistema. Falha de gravação limpa o parcial.
- **“Falha ao salvar login no cartão SD.”** é relato histórico da 0.10.8,
  não defeito corrente conhecido.
- O aplicativo não navega o Drive inteiro: só a pasta própria e os
  arquivos escolhidos no Google Picker. Arquivos colocados manualmente
  na pasta pelo site do Drive não aparecem, por desenho do Google.
- O acesso ao Drive depende da credencial embutida e da cota da API do
  projeto do autor, compartilhada entre todos os usuários: se a cota
  estourar ou a credencial for revogada, o Drive pode ficar
  indisponível. Funções locais não dependem
  disso.
- Migração: o antigo acesso completo foi removido; a sessão antiga é
  invalidada e o aplicativo pede novo login pelo Acesso simplificado.
  Nenhum arquivo é apagado nessa migração, nem no Drive nem no microSD.
- **R3 alterna o painel ativo entre Google Drive e cartão SD.**
- Avisos técnicos do índice persistente de tamanhos ficam **só no
  log**, sem avisos na tela; ao investigar o índice, consulte
  `switch/SwitchFileManager/logs/sfm.log`.

Itens de atenção em uso real: nomes com emoji/CJK após reiniciar,
cartão quase cheio copiando vários arquivos, suspender/retomar e queda
de Wi-Fi no meio de download, FTP ida/volta, instalar `.nro` e voltar
ao Sphaira. As seções abaixo são históricas (0.10.x).

## Referência corrente — 0.10.21 experimental

Base PR #9 (`33ae8958616436fdb1135db49a0f64e5e34fe028`), branch `codex/inicializacao-drive-0-10-21`. [Inicialização e raiz Drive](historico/INICIALIZACAO_E_DRIVE_0_10_21.md) · [Relato recebido da 0.10.20](historico/RESULTADOS_FISICOS_0_10_20.md) · [Cinco verificações físicas](historico/CHECKLIST_UX_0_10_21.md). Splash com ícone oficial nativo, migração normal silenciosa e preparação Drive em segundo plano; navegação só publica listagens válidas e mantém a raiz autorizada. Testes físicos antigos 6/19 PENDENTES/SUSPENSOS. Sem merge ou Release. Cinco cenários físicos da 0.10.21 **aprovados por relato do proprietário (5/5)**; ver [registro e limites](validacao-console/v0.10.21.md). Não equivale a homologação integral. Testes antigos 6/19 suspensos, sem solicitar execução. Seções anteriores são históricas.

## Continuação prioritária — 0.10.17 experimental

Base PR #5 (`0ce57a0164bb3759a1a12609bd853ec8012cf2ab`), branch `codex/organizacao-logs-atualizacao-0-10-17`. Leia primeiro [organização, migração, atualizador e logs](historico/ORGANIZACAO_E_LOGS_0_10_17.md). A raiz ativa é `sdmc:/switch/SwitchFileManager/`; caminhos legados citados nas etapas históricas abaixo são origens preservadas, não destinos de nova instalação. Não usar main, mesclar PRs ou publicar Release. OAuth e demais funções aprovadas permanecem; retestes físicos 6/19 ainda pendentes. A validação automática não equivale a homologação do Switch Lite.

## Histórico físico — 0.10.15 (não corrente)

[0.10.15: 16 aprovados, duas falhas e sete não testados](historico/VALIDACAO_FISICA_0_10_15_FINAL.md). B em quatro níveis e downloads Drive/pausa/cancelamento foram aprovados pelo proprietário; não reabrir essas falhas antigas. Pendências desta missão: **6, tamanho; 19, FTP 226 sem arquivo visível**. A 0.10.16 tem proteção de publicação e metadados/diagnósticos reforçados, ainda sem reteste físico. O comportamento normal não falha no host; simulações não demonstram a causa exclusiva no Lite.

Após erro de publicação, novos bytes podem estar no parcial ou no destino, e o anterior no backup. Nenhum deles é apagado/rollback especulativo. Verificação integral adiciona E/S proporcional ao tamanho, sem garantia contra falha elétrica ou alterações externas posteriores. Pastas permanecem agrupadas por nome; sem soma recursiva para ordenação. [Limites, resultados e checklist mínimo](historico/CORRECAO_FTP_ORDENACAO_0_10_16.md). Estados da 0.10.14/0.10.15 descritos abaixo são históricos, preservados como contrato.

## Referência física e estado da candidata

A [0.10.14 tem relatório final de 98 testes](historico/VALIDACAO_FISICA_0_10_14_FINAL.md): 81 aprovados, dez falhas, um bloqueado, quatro não executados e dois dispensados. Esse contrato não é reclassificado pelos testes de host. A candidata 0.10.15 exige [reteste físico dirigido](historico/ESTABILIZACAO_0_10_15.md#reteste-físico-dirigido); não está aprovada para produção. 83/95 estão dispensados definitivamente, 5 aprovado; 42 (FTP + upload) não equivale a 34 (FTP + download).

Acesso Drive, manter conectado, desconectar/reconectar, FTP isolado e outras funções aprovadas permanecem preservados. **“Falha ao salvar login no cartão SD.”** é o relato histórico da 0.10.8, não um novo defeito de login. A chamada original não foi capturada no aparelho; a persistência candidata foi aprovada posteriormente pelo proprietário. Ver [OAuth e compatibilidade](GOOGLE_DRIVE_PERSISTENCIA.md).

## Correções que ainda precisam do Lite

- **26/35/37/38:** o erro tamanho-parcial/EIO ocultava causas diferentes. libnx stat reabre o caminho, fstat consulta o descritor. Reabertura recusada, checkpoint inicial e recuperação de journal foram reproduzidos no host e corrigidos, mas não se conhece o Result físico original. Não concluir que o microSD tem defeito.
- **48/53:** demonstrados falta de modifiedTime no Drive e troca do item sob o foco ao ordenar. Modos, filtro e sequência ZL mantido + Y funcionam no main.cpp host. A falha física de todas as opções/atalho ainda não tem uma causa exclusiva comprovada. A UI mostra estado e oferece seleção avançada também em Organização.
- **56/96:** B descartando níveis e menus maiores que a tela foram reproduzidos. Pilha e páginas com largura medida são testadas em todos os pontos inventariados. Fonte compartilhada real do Switch, toque e ergonomia no Lite ainda diferem da fonte DejaVu do QA host. Não se pede ao proprietário uma auditoria de dezenas de menus.
- **69:** ignorar CWD recusado antes de STOR relativo reproduzia escrita na raiz; a candidata bloqueia isso. Não se tem a transação original do cliente Android para afirmar causa física. A pasta remota vem do cliente, não do painel. Resultado/destino/etapa permanecem visíveis.
- **75/76:** consulta offline, cache/intervalo e notas vazias têm testes e UI explícita. NIFM/SSL/data/hora/limites GitHub reais continuam dependentes do hardware e do serviço. Um IP local não prova internet.

## Dados, retomada e armazenamento

Journals SFMDL2 existentes continuam compatíveis. Lista de tarefas lê e valida cópias sem promover/renomear dados; erros e material não reconhecido são diagnosticados, sem adoção/exclusão. Só um prefixo com CRC e versão remota compatível é retomado. Sufixo não confirmado permanece inteiro na geração anterior; criar a nova geração exige espaço adicional. Há limite de 8192 candidatos de recuperação, informado se excedido. Backups/parciais não são expurgados e podem consumir espaço. Nenhum teste modifica conta, SD ou dados reais do proprietário.

Downloads binários têm retomada individual; árvores não têm fila persistente integral. Não há retomada de upload Drive entre execuções nem retomada de upload FTP. Docs/Planilhas não são exportados; mover SD↔Drive, cópia Drive→Drive e ZIP remoto continuam indisponíveis. Upload básico existente permanece preservado.

FAT32 limita cada arquivo a menos de 4 GiB; exFAT, ZIP64, arquivos grandes, latência SD e falha elétrica não foram homologados nesta missão. fsync/rename/checkpoint não são garantia contra corte de energia ou corrupção do controlador. Não provocar SD cheio, formatação nem desligamento forçado no cartão pessoal. E/S, DNS e suspensão podem atrasar cancelamento/saída.

FTP mantém temporário exclusivo e recusa parcial preexistente. Falha/interrupção preserva parcial; substituição preserva backup. Sem ALLO/tamanho anunciado, EOF limpo não comprova o tamanho que o cliente pretendia enviar. Não editar simultaneamente o mesmo arquivo ou arquivos internos de OAuth/journal por FTP e Drive; não existe lock global entre protocolos. Acesso continua anônimo/sem TLS ao SD, limitado à rede confiável.

## Limites preservados

Atalho direto microSD↔Drive no painel ativo era requisito futuro neste bloco histórico; na 0.11.0 ele existe como **R3** (alterna Drive↔SD). Autenticação híbrida continua não implementada. Os cinco resultados físicos não homologam atualização pelo auxiliar, rollback, arquivos grandes ou segurança das credenciais. O aplicativo é licenciado sob MIT (ver `LICENSE`); as licenças dos terceiros permanecem preservadas em `THIRD_PARTY_LICENSES.md`.

- OAuth na 0.11.0 é só o Acesso simplificado (`drive.file` + Google Picker, credencial do projeto embutida; PKCE/state no retorno do Picker). O antigo fluxo com credencial própria do usuário foi removido. Tokens/backups são texto no SD; não há criptografia prometida. HTTP local 8080 exige rede confiável. Não publicar configurações, tokens, logs pessoais ou parciais em PR/artefatos.
- Favoritos/histórico usam a configuração ativa após migração; origens legadas são preservadas; erros de escrita ainda não têm a mesma propagação detalhada do gerenciador de downloads. Ordenação/filtro/marcações/painéis são estado de sessão; reload limpa marcas. Fila local tem até 20 tarefas em memória, sem rollback ou persistência entre execuções.
- Estatísticas/propriedades podem omitir itens inacessíveis e limitam profundidade. Análise lista nove maiores itens imediatos. modifiedTime agora chega na listagem Drive, sem calcular tamanho total remoto de pastas nem alterar relógio.
- Cópia/movimento/ZIP têm proteções, sem garantia transacional contra alteração concorrente. Extração valida caminhos mas não promete sandbox em qualquer filesystem com symlinks. Exclusão recursiva não tem cancelamento imediato universal.
- Logger retorna erro e informa stderr; não há tela própria para falha do logger. Logs podem conter caminhos/IPs: revisar antes de compartilhar. A raiz ativa é `sdmc:/switch/SwitchFileManager/`, com logs em `logs/`; caminhos legados são origens preservadas pela migração.
- Atualizador não tem homologação física nem assinatura independente do manifesto. Sem Release compatível não há versão instalável; Actions exige cópia Android. Cancelamento, auxiliar/next-load e rollback no console precisam de validação própria antes de produção. Esta missão não instalou/recuperou/publicou atualização nem mudou canal do proprietário.
- Não há instalador NSP/XCI/NSZ, indicador de bateria/relógio nem visualizador universal. O aplicativo é licenciado sob MIT; licenças dos terceiros (incl. UnRAR/RARLAB) permanecem preservadas.

[Evidências de execução e checklist curto](historico/ESTABILIZACAO_0_10_15.md) · [Testes reproduzíveis](TESTES.md).
