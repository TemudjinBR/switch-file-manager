# Organização, atualização e diagnósticos — 0.10.17 experimental

Base: PR #5, `0ce57a0164bb3759a1a12609bd853ec8012cf2ab`. Branch dependente: `codex/organizacao-logs-atualizacao-0-10-17`. Sem merge, alteração de main ou Release. Esta revisão não homologa o hardware: permanecem pendentes os retestes de tamanho (6) e FTP 226 (19) da 0.10.16. O resultado físico anterior continua **16 aprovados, 2 falhas e 7 não testados**.

## Uma raiz de execução

```text
sdmc:/switch/SwitchFileManager/
  SwitchFileManager.nro
  SfmUpdateHelper.nro
  config/                OAuth, conta, favoritos, histórico, atualizador, logging.conf
  logs/                  sfm.log, rotações e marcadores de sessão
  downloads/             área própria, checkpoints e parciais recuperáveis
  backups/
    migration/           inventários, plano, conflitos e origens alternativas
    installations/       NROs legados verificados, com extensão .saved
    updates/             transações do par principal/auxiliar
    logs/                rotações antigas conservadas
  cache/                 staging de migração por geração; não apagar durante recuperação
```

A única definição dos caminhos é `include/core/paths.h`. O pacote Python lê essa definição por `scripts/runtime_paths.py`; não existe uma segunda raiz de distribuição. O nome exibido continua **Switch File Manager**. As subpastas são criadas conforme usadas.

## Inventário e política por função

| Material | Descoberta | Destino e decisão |
| --- | --- | --- |
| google.json, token.txt, drive-account.json, login.disabled e seus sufixos de transação | config canônica; depois switch/switch-manager; pasta com espaços; raiz canônica plana | Um único bundle de origem. Conta canônica tem prioridade; nunca completar suas credenciais com outra origem. |
| favoritos.txt, historico.txt e cópias | Mesmas origens | Migram com o bundle escolhido; arquivo canônico existente vence; divergência vai para backups. |
| update-settings.json e journals | Raiz com espaços, config e origens restantes | Preferências vão para config; versão canônica existente vence. Transação antiga continua preservada e não é aplicada em outra raiz. |
| downloads, área própria, journals e parciais | Origem do bundle escolhido | Copiar área inteira, sem fundir tarefas/contas; área canônica existente vence e a antiga fica arquivada. |
| logs e rotações legadas | Ambas raízes antigas | Cópias integrais em backups/migration/origin-N/logs; originais não são reescritos. |
| .sfm-update-N antigas | Raízes antigas e raiz canônica plana | Arquivar integralmente, sem executar journal legado. |
| NRO principal reconhecido em raiz legada | Nome exato e identidade NRO/NACP do produto | Apenas com o NRO canônico em execução: copiar, conferir SHA/tamanho e renomear origem para extensão .sfm-preserved-HASH. Sem exclusão. |
| Helper antigo e NROs fora das duas raízes conhecidas | Inspeção de cópias / instalação Android | Permanecem conservados; não executar helper avulso antigo. Busca de cópias é somente leitura. |
| Outros arquivos, diretórios ocultos e dados pessoais | Não adotados pela lista de funções do SFM | Permanecem no local; não interpretar nem modificar projetos alheios. FTP e ZIP não tinham estado persistente próprio adicional. |

A pasta `switch/switch-manager` aqui é apenas o caminho legado usado pelo SFM: não se modifica código, instalação ou repositório do projeto separado Switch-Manager. Conflitos ficam em caminhos por origem e SHA no backup privado. **Não compartilhar config, inventários privados ou backups de autenticação.** FAT32/exFAT não oferecem a confidencialidade de permissões POSIX: modos 0700/0600 expressam a intenção, e o FTP bloqueia acesso às áreas privadas.

## Migração automática e recuperação

Na abertura, antes do Drive e das preferências, a migração inventaria arquivos regulares, recusa links, verifica leitura, espaço disponível e margem de 1 MiB. Um plano persistente fixa a origem escolhida. A geração do staging depende do inventário completo; uma origem alterada após interrupção não mistura duas gerações.

Cada cópia usa um temporário no destino: valida prefixo já existente, trata escrita parcial/EINTR, verifica fsync/close, relê SHA-256 e tamanho, reconfere a origem e publica por rename para nome livre. O inventário inteiro é conferido novamente antes da ativação. Originais continuam intactos. Não há remoção automática de diretórios legados, temporários divergentes ou parciais. A retomada não precisa copiar novamente o prefixo validado.

EIO, ENOSPC, arquivo alterado, link ou conflito inseguro suspendem a migração. O acesso às credenciais e a gravação de configurações ficam bloqueados até completar. A interface mostra etapa/errno, e **Sistema → Versão e diagnósticos → Migração e logs** permite repetir a verificação. Um marcador válido evita varredura integral a cada inicialização. A conferência explícita posterior arquiva legados sem reativar tokens antigos. Um temporário corrompido é preservado e bloqueia aquela geração; não é truncado para esconder o defeito.

O inventário privado `backups/migration/inventario-HASH.txt` registra origem, destino, tamanho e SHA sem conteúdo de arquivos. O log informa política e contagens. Staging e backups de migração não são cache descartável enquanto a recuperação estiver pendente. A ativação do bundle OAuth troca a pasta de configuração como unidade, preservando a anterior em backups/migration/config-before quando ela existia; uma queda antes/depois dessa troca é reconhecida e retomável. A reversão da adoção mantém configurações bloqueadas até a conclusão, com originais e pasta anterior como cópias de recuperação. Não há restauração automática de credenciais sobre uma conta canônica alterada depois da migração.

## Atualização do par de executáveis

A causa física da substituição manual malsucedida ainda não foi estabelecida. Arquivo aberto, cliente FTP, caminho diferente, publicação/rename e listagem do Homebrew Menu continuam hipóteses. O caminho físico relatado é o canônico escolhido, e o código anterior realmente exigia outro caminho no atualizador.

O aplicativo só prepara a atualização quando o caminho real coincide com o alvo canônico e o NRO no SD tem a versão/build em execução. Baixa e valida os dois NROs e cria journal schema 2 com hashes/tamanhos do par anterior. O auxiliar é iniciado por next-load **após** a saída do aplicativo, a partir da transação; seu próprio arquivo staged não é renomeado.

O auxiliar publica uma cópia separada de si mesmo e o principal, verifica ambos e mantém backups. Não existe rename atomicamente conjunto de dois arquivos no FAT: o journal torna as duas etapas recuperáveis. Queda entre elas permite repetir a transação. Falha tratável tenta restaurar o par anterior; uma falha de restauração permanece explícita e conserva os arquivos. Um processo executando o principal ou o helper instalado é impedido de instalá-los diretamente. O helper instalado pode encaminhar, por A, ao auxiliar staged verificado da transação mais recente para recuperação.

O protocolo requer `min_updater: 2`; auxiliares/journals legados não devem receber silenciosamente uma transação incompatível. A entrada inicial na 0.10.17 é pelo pacote Android com ambos NROs e o aplicativo fechado. A publicação de Releases continua sujeita aos gates existentes; esta missão entrega artefatos Actions.

**Android:** sair do SFM, extrair o ZIP externo de Artifacts e depois o ZIP de distribuição, conferir hashes, copiar a pasta switch para a raiz do SD pelo gerenciador de arquivos e confirmar substituição dos dois NROs no caminho exato. Não apagar NRO primeiro nem apagar configurações. Abrir no Homebrew Menu e conferir versão, build e caminho. O FTP do próprio aplicativo bloqueia gravação, renomeação ou exclusão da instalação em uso e leitura/escrita das áreas privadas. Outros arquivos pessoais continuam transferíveis.

Só as cópias principais nas duas raízes legadas reconhecidas são inativadas automaticamente quando a cópia canônica está em uso e o backup foi validado. Se o aplicativo foi aberto de outra raiz, informa o problema e bloqueia a atualização; não move o executável aberto. Não afirmar que todo NRO avulso no SD foi encontrado/inativado.

## As 98 mensagens DRIVE_DOWNLOAD

No código da base, `load(dir)` consultava por **lstat** `dir/transfer.bin`. Em caso de ENOENT, `candidate` registrava examinar-registro/código 2. A mesma função buscava cópias reconhecidas `transfer.bin.sfm-old-NNN`/`sfm-new-NNN` e, sem nenhuma, registrava novamente arquivo-ausente/código 2. `dir` era `sdmc:/switch/switch-manager/downloads/CHAVE`, com CHAVE derivada da conta, ID remoto e destino. A lista de tarefas repetia a busca ao reabrir/reconstruir menus. Não temos a chave física exata do log resumido; **não há prova de perda de dados**.

Uma tarefa recém-criada não precisava dessa busca. A ausência do primeiro checkpoint é normal. Um diretório antigo sem registro utilizável é órfão; um registro inválido é corrupção; EIO/EACCES são erros de armazenamento. Agora ENOENT de candidato é silencioso, a lista emite tarefa-orfa em AVISO com contexto, cópias válidas produzem registro-recuperado, e erros reais mantêm etapa/código/contexto próprios. Nenhum arquivo é apagado. O cache de listagem bem-sucedida dura um segundo, separado por conta e área, com invalidação ao baixar/cancelar. Erros não entram no cache.

## Sessões e formato de logs

Exemplos fictícios, sem tokens nem caminhos pessoais:

```text
[2026-11-08T12:00:00Z] [INFO] [APP] sid=SFM-00000000000000000001 offset=+01:00 codigo=0 etapa=sessao-inicio evento=sessao msg=Switch File Manager; Inicio v0.10.17; SFM_BUILD:v0.10.17-ficticio; executavel=sdmc:/switch/SwitchFileManager/SwitchFileManager.nro; inicio=2026-11-08T12:00:00Z; offset=+01:00; recuperacao=0
[2026-11-08T12:00:02Z] [AVISO] [DRIVE_DOWNLOAD] sid=SFM-00000000000000000001 offset=+01:00 codigo=2 etapa=tarefa-orfa evento=hash contexto=área-técnica msg=Tarefa sem registro utilizável; arquivos preservados
[2026-11-08T12:01:02Z] [AVISO] [DRIVE_DOWNLOAD] sid=SFM-00000000000000000001 offset=+01:00 codigo=2 etapa=tarefa-orfa evento=hash contexto=área-técnica msg=Resumo: suprimidos=99
[2026-11-08T12:02:00Z] [INFO] [APP] sid=SFM-00000000000000000001 offset=+01:00 codigo=0 etapa=sessao-fim evento=sessao msg=Encerramento normal; fim=2026-11-08T12:02:00Z; duracao_ms=120000
```

Timestamp sempre UTC com Z quando válido; offset vem da regra configurada no serviço time do libnx, sem presumir Brasília. Se indisponível: `fuso-nao-identificado`. Relógio inválido: `relogio-invalido(epoch=...)`. Duração usa relógio monotônico. Cada sessão reserva um marcador único, e fechamento abrupto é detectado na próxima inicialização sem reescrever o histórico. O helper tem sessão própria.

Eventos têm nível INFO/AVISO/ERRO, componente, etapa, código, sessão e chave/contexto. Mensagens extensas ficam completas, escapando quebras de linha para não falsificar eventos. Chave de agregação inclui nível/componente/etapa/código/contexto/mensagem: primeira ocorrência imediata, contagem suprimida por janela e resumo no encerramento. O pump da UI emite resumos periódicos mesmo sem nova ocorrência. Até 512 chaves são mantidas; ao atingir o limite, uma chave tem o resumo emitido e é substituída, e eventos distintos continuam sendo registrados. O encerramento abrupto pode perder contagens ainda apenas em memória; a primeira ocorrência já estava gravada.

Rotação padrão: 1 MiB por arquivo, oito rotações ativas, orçamento total de 64 MiB para logs novos. Rotações antigas vão para backups/logs, sem unlink. Ao esgotar o orçamento, o logger sinaliza ENOSPC na tela de diagnósticos/stderr e conserva evidências; não promete retenção infinita nem exclui arquivos históricos. Uma mensagem individual pode superar o tamanho de rotação para permanecer íntegra, respeitado o orçamento total. Logs migrados permanecem fora do orçamento dos novos logs.

Configuração opcional `config/logging.conf` (não gerada sobre configuração existente):

```ini
rotation_bytes=1048576
active_files=8
total_bytes=67108864
repeat_ms=60000
private_paths=1
```

Configuração inválida é preservada e produz AVISO com padrões seguros. Caminhos pessoais fora das áreas técnicas são substituídos por identificação hash; tokens, segredos OAuth, Authorization, senhas e e-mails são mascarados. Não compartilhar credenciais, inventários ou backups mesmo com essa proteção. Falhas do logger aparecem como errno na própria tela de diagnósticos.

## Validação e limites

Testes usam arquivos temporários reais, OAuth fictício, servidores HTTP/FTP locais e injeção de falhas. Há regressão de migração, ENOSPC/EIO/interrupção, bundles separados, journals, sessões/fuso/segredos/concorrência/rotação, downloads e atualização dos dois NROs. Compilação local real devkitPro/libnx: **0.10.17 / v0.10.17-7defd1374ea8**. NACP e marcador incorporado conferidos nos dois executáveis: principal 1.443.544 bytes, auxiliar 501.464 bytes. O ícone oficial conserva SHA-256 858ebcb92444859e77ba2485a9532bedda25254ddc00d3fca72517eb5ff38cca. A suíte contém 315 casos, incluindo validação real do NRO/distribuição; resultados finais e hashes do artefato CI constam no PR e no relatório TXT da entrega.

A verificação do NRO detectou durante o desenvolvimento que a nova chamada de sessão havia deixado sem referência o marcador estático do principal, removido pelo linker. A referência original `sfm::build::identity()` foi restaurada. Outro teste reproduziu a reabertura recusada pelo FS quando o temporário ainda tinha escritor aberto: a migração agora confere o prefixo, fecha o leitor e só depois abre o escritor, usando fstat do descritor. São regressões corrigidas e não causas comprovadas dos relatos físicos anteriores.

Não se executou no SD do proprietário. Permissões FAT, persistência após remoção abrupta de energia, Homebrew Menu, acesso real ao Google e modos applet/memória completa continuam exigindo Switch Lite. O libnx usa serviços FS, não um filesystem POSIX de desktop; fsync e rename são verificados, mas não representam garantia contra corrupção física do cartão. Não se adicionou fsync de diretório nem commit de filesystem de save-data como se fosse uma operação garantida para SD.

## Checklist físico curto

1. Com SFM fechado, instalar os **dois** NROs do pacote na pasta canônica; abrir e conferir 0.10.17/build/caminho.
2. Aguardar migração; verificar conta Drive, manter conectado, favoritos/histórico e arquivos pessoais existentes. Não enviar credenciais/logs privados.
3. Em Sistema, conferir migração concluída e cópias; raízes antigas devem permanecer preservadas, com principais reconhecidos inativos após abrir a cópia canônica.
4. Abrir Downloads repetidamente: não deve surgir tempestade ENOENT; órfãos devem ter diagnóstico consolidado e parciais intactos.
5. Em atualização futura disponibilizada com manifesto compatível, conferir o par principal/auxiliar e o retorno por next-load. Não publicar Release apenas para testar. Reabrir normalmente e conferir sessão encerrada/recuperada.

Continuam pendentes, em separado, **6 (tamanho)** e **19 (FTP 226/arquivo visível)**; esta missão não muda o resultado físico desses itens nem exige repetir os 98 testes.
