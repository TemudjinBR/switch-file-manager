# Atualizações no console

## Referência corrente — 0.10.19 experimental

Base PR #7 (`72ca843de6c592013dd2de1811d7d9fddfc5c640`), branch `codex/legibilidade-drive-progresso-0-10-19`. [Correções de legibilidade, Drive e progresso](historico/CORRECOES_UX_0_10_19.md) · [Relato físico 0.10.18](historico/RESULTADOS_FISICOS_0_10_18.md) · [Checklist focado](historico/CHECKLIST_UX_0_10_19.md). Preservar aprovações e ressalvas; origens legadas continuam sem teste físico. **Testes físicos antigos 6/tamanho e 19/FTP-persistência PENDENTES/SUSPENSOS**, sem convocação. As seções anteriores abaixo são históricas. Sem merge, Release, instalação ou exclusão de versões antigas.

> A raiz canônica desde 0.10.17 é `sdmc:/switch/SwitchFileManager/`; origens legadas e backups são preservados. [Política atual](historico/ORGANIZACAO_E_LOGS_0_10_17.md). Caminhos antigos de relatórios não são destinos de instalação.

## Estado e uso

Implementado e testável no host; **sem homologação física**. A instalação inicial da candidata continua pelo [pacote Android](VERSAO_E_INSTALACAO.md#instalação-pelo-android). Nenhuma Release é publicada nesta missão. Enquanto o repositório não tiver Releases compatíveis com `update.json`, a consulta não encontrará uma candidata instalável. A versão pública anterior pode não ter esse manifesto.

Em **− Início → Configurações → Sistema → Atualizações**, por controles ou toque:

1. Conferir versão instalada, canal e estado. O diálogo atualiza estado/bytes enquanto o worker trabalha; notas têm páginas próprias.
2. ESTÁVEL é o padrão. Mudar para EXPERIMENTAL exige escolha no diálogo que informa ausência de homologação.
3. Verificar manualmente ou habilitar/desabilitar checagem ao abrir. Rede/HTTPS rodam em thread própria, sem executar APIs Drive nem desenhar fora da thread da UI.
4. Baixar mediante confirmação. O download grava novos arquivos exclusivos em uma área gerenciada; não altera o executável instalado.
5. Instalar e reabrir exige outra confirmação e `envHasNextLoad()`. O aplicativo para worker/FTP/Drive, fecha a UI e pede ao launcher para abrir o auxiliar verificado. Só o auxiliar troca o NRO principal.
6. Recuperar versão anterior é uma ação explícita, com confirmação e verificação do backup. Não é downgrade automático.

O worker permite cancelamento pelo item **Cancelar tarefa**. Sair do diálogo por B não cancela silenciosamente a tarefa em segundo plano. O programa pede encerramento do worker antes de sair; DNS síncrono do SDK ainda pode atrasar esse encerramento. E/S do SD e criação de thread não são operações sem latência.

## Fontes, canais e limites de API

A consulta anônima usa `https://api.github.com/repos/TemudjinBR/switch-file-manager/releases/latest` para estável e as dez Releases mais recentes para experimental. `draft` é recusado; `prerelease` precisa corresponder ao canal. Só versões numéricas X.Y.Z superiores à instalada são oferecidas; mesma versão com outro build não substitui o NRO. Voltar de uma experimental numericamente maior para estável menor exige uma instalação manual consciente ou rollback disponível.

O manifesto é asset **update.json** da Release oficial, com esquema/protocolo 1, canal, versão, build, tag, commit, notas, URLs, tamanhos e SHA-256 do NRO/auxiliar. Tag, commit alvo, tamanho/URL dos assets e manifesto precisam concordar. URLs de binários são restritas ao repositório oficial. Redirects só seguem HTTPS em GitHub/servidor de assets oficial, com limite; não se envia Authorization. Artefatos do Actions não são usados pelo app: seu download requer autenticação GitHub. Não há token pessoal embutido.

Checagem ao abrir tem intervalo mínimo de 24 h; manual, 15 min. O intervalo é persistido quando chega uma resposta HTTP, inclusive erro HTTP. Sem rede ou falha antes de resposta não se consome o intervalo: é possível consultar novamente após voltar a conexão. HTTP 429 e 403 com cabeçalhos de limite respeitam Retry-After/X-RateLimit-Reset (até um dia); 403 sem evidência de limite é mostrado como acesso recusado, sem inventar rate limit. Falha de rede não remove credenciais ou muda canal. Relógio incorreto pode bloquear o intervalo ou a verificação de validade do certificado; não se ignora TLS para contornar isso.

## Offline, cache e notas — correção dos testes 75/76

NIFM é consultado antes de iniciar o worker; IP local/cache não significa consulta GitHub bem-sucedida. A UI distingue rede indisponível, rede não confirmada, consulta não iniciada por intervalo, worker em andamento, resposta anterior em cache, erro HTTP/rede e ausência de Release compatível. Mesmo IP e estado Connected não comprovam acesso à internet. Falha da própria consulta NIFM mostra código técnico. Canal/preferências são mantidos.

Resultado anterior permanece identificado como cache quando a rede falha. Notas reais são exibidas integralmente no sistema universal de páginas. Corpo vazio/branco mostra **“Nenhuma nota disponível para esta versão/consulta”**. Não se baixa, instala ou recupera automaticamente ao consultar/notar erro. [Testes e limites](historico/ESTABILIZACAO_0_10_15.md).

## Confiança e integridade

SSL nativo verifica cadeia de CA, nome do host e data, usando operações não bloqueantes com 15 s para handshake, 10 s para conexão TCP e 5 s por E/S. Erros TLS são propagados. HTTP tem limites de tamanho/cabeçalho/redirect; aceita Content-Length e chunked válidos e recusa respostas ambíguas, parciais e codificações inesperadas. DNS usa os prazos do SDK e não é cancelável por este módulo.

SHA-256 é calculado incrementalmente em buffers limitados e comparado com o manifesto. NRO/segmentos/ASET/NACP/título/versão/build também são conferidos. O auxiliar tem título próprio e o mesmo build dos fontes. O empacotamento usa lista fechada e não inclui configurações do SD.

**Não há assinatura criptográfica independente do manifesto.** A origem é autenticada por HTTPS e pela confiança na conta, repositório e workflows GitHub. Checksum detecta corrupção/troca do binário em relação ao manifesto; não protege contra comprometimento da conta/repositório/CA ou de um mantenedor autorizado que troque ambos. Assinatura com chave fora do GitHub foi avaliada como reforço futuro: exige provisionamento, rotação e recuperação de uma chave independente. Nenhuma chave privada foi solicitada ou criada para aparentar essa garantia. Um atacante que já modifica o SD pode substituir o aplicativo; o updater não é uma fronteira de segurança contra acesso local malicioso.

## Caminho e transação

Alvo único autorizado:

```text
sdmc:/switch/SwitchFileManager/SwitchFileManager.nro
```

O argv[0] precisa ser exatamente esse caminho e o arquivo no SD deve ter NACP/build iguais ao executável em execução. Ausência de caminho, cópia em outro local ou divergência bloqueiam instalação, sem escolher outra cópia por aproximação. A busca ampla de cópias continua somente leitura; a migração só inativa principais reconhecidos nas duas raízes legadas, após backup e com o principal canônico em execução.

Cada tarefa cria `backups/updates/.sfm-update-N/` exclusiva na raiz canônica, contendo:

- `owner.txt`: marcador do protocolo.
- `new.nro` e `helper.nro`: downloads separados e verificados; `new-helper.nro` é a cópia para publicação, sem mover o helper staged em execução.
- `transaction.json`: schema 2, registro imutável com versão/build/hashes e identidade anterior dos dois NROs; manifesto exige min_updater 2.
- `old.nro` e `old-helper.nro`: backups do par anterior após iniciar a troca.
- `rollback.request`, `reverted.nro` e `reverted-helper.nro`: pedido explícito e novas versões preservadas após rollback, com nomes livres adicionais quando necessário.

O auxiliar é carregado de sua área exclusiva; não troca o arquivo que está executando. O [nx-hbloader pesquisado](https://github.com/switchbrew/nx-hbloader/blob/82b95122c5ae8dc059bf23893ba7623c72c86773/source/main.c) lê o NRO, fecha seu descritor e mapeia seus segmentos antes do salto para o programa. A API [envHasNextLoad/envSetNextLoad](https://github.com/switchbrew/libnx/blob/7644c9b26099aa2d2145bc72a21ee24190e92085/nx/include/switch/runtime/env.h) detecta suporte do launcher. Isso fundamenta o projeto do auxiliar, mas não comprova funcionamento em toda versão do Atmosphère/launcher: a passagem e retorno ainda precisam do teste físico.

Antes de baixar, statvfs verifica NRO + auxiliar + margem de 1 MiB; backup usa rename no mesmo volume, sem duplicar bytes do NRO anterior. No libnx, f_frsize/f_bsize são 1 e f_bavail já contém bytes. Não há reserva exclusiva de espaço: outro escritor pode consumi-lo depois. Erros de escrita/sync/close são tratados.

O auxiliar revalida journal, arquivos e hashes anteriores; publica e verifica o auxiliar e o principal, com backups próprios e recuperação do par. O principal é preservado como `old.nro` e o auxiliar como `old-helper.nro`; os nomes de publicação precisam estar livres. No libnx, rename não sobrescreve destino existente; testes impõem essa semântica no host. Repetição reconhece o hash já instalado sem publicar novamente. Falha simulada ao publicar restaura o anterior; após interrupção abrupta, journal/backup permitem repetir a operação. `fsync`/rename não garantem atomicidade contra corte elétrico, corrupção do controlador ou alterações externas simultâneas.

## Falhas e recuperação

- Download parcial/checksum errado: principal permanece intacto, tarefa não fica pronta; nova tentativa cria outra área. Não há retomada Range do download do atualizador nesta versão.
- Caminho/build errado, downgrade, canal incompatível ou launcher sem next-load: instalação bloqueada.
- Falha antes de backup: NRO anterior permanece no alvo.
- Interrupção entre backup e publicação: auxiliar pode continuar a partir do journal ou restaurar backup; não se publica parcial.
- Interrupção após publicação: reexecução reconhece hash novo e é idempotente.
- Rollback interrompido: `old.nro` e `reverted.nro` preservam as versões; reexecução termina a restauração sem sobrescrever arquivos desconhecidos.
- Se o alvo ficou ausente por interrupção real, o diagnóstico/recuperação usa o auxiliar da área da tarefa ou cópia manual do backup verificado, pelo Android. Não formatar nem apagar configurações para reparar o NRO.
- Se o launcher recusar retorno após instalação, o auxiliar mostra o código; abrir o caminho oficial pelo Homebrew Menu. O backup continua preservado.

Jobs/backups não são expurgados automaticamente. Só a transação mais recente registrada é oferecida pela UI; áreas antigas permanecem para diagnóstico. Um pedido persistente de rollback não deve ser confundido com uma nova instalação: baixar novamente cria outra tarefa. Não editar os mesmos arquivos internos por FTP enquanto o atualizador trabalha. Configurações, logs, favoritos/histórico e OAuth legados não são removidos.

Preferências ficam em `sdmc:/switch/SwitchFileManager/config/update-settings.json`, usando gravação/releitura com backups do armazenamento existente, separadas dos dados Drive. Configuração inválida é preservada e bloqueia checagem automática. Consulte [testes](TESTES.md), [promoção](PROMOCAO_E_RELEASES.md) e [checklist físico](historico/VALIDACAO_SWITCH_LITE_3_3.md).
