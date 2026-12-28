# Inicialização e raiz Drive — 0.10.21 experimental

Base preservada: PR #9, commit `33ae8958616436fdb1135db49a0f64e5e34fe028`, versão 0.10.20/build `v0.10.20-99ac33cf871a`. Nova branch `codex/inicializacao-drive-0-10-21`. Execução retomada após auditoria do checkout e das alterações já existentes; sem reconstruir o aplicativo. Data da continuação: 10/11/2026 (America/Sao_Paulo).

## Evidências e causas

O [relato recebido](RESULTADOS_FISICOS_0_10_20.md) descreve o B adicional na primeira abertura e os modais indesejados. Não há captura de rede, log ou execução física nesta missão para atribuir causa exclusiva ao Lite. O código anterior **já retornava quando `dstack.empty()`**; não se afirma ter reproduzido o defeito físico simplesmente apertando B nessa condição.

Defeitos confirmados pela leitura e pelos cenários host: navegação alterava a pilha antes da resposta; reload esvaziava itens antes de conhecer o resultado; ausência/formato inválido de `files` podia virar sucesso vazio; raiz era apenas o alias `root`, sem identidade explícita por painel; cancelamento anterior podia continuar ativo numa navegação nova. A inicialização apresentava modal de sucesso incondicional e restaurava Drive sincronamente no caminho da UI.

## Navegação implementada

Cada painel mantém referência da raiz visível, ID canônico validado e pilha contendo **somente descendentes**. O alias `root` é resolvido uma vez por abertura via metadados do próprio objeto. Uma referência explícita de pasta compartilhada precisa retornar o mesmo ID. Não se solicitam ancestrais/parents nem novos escopos OAuth. Isso não concede acesso novo ou seleciona automaticamente uma pasta compartilhada.

Entrada, retorno e nova montagem usam um candidato do painel. Raiz, caminho, lista, foco e marcas só são publicados após sucesso integral. Falhas conservam o painel anterior e permitem nova tentativa ou retorno ao microSD. Na raiz, B não modifica estado e não emite rede. Listagem vazia `files: []` é válida; campos inválidos, IDs duplicados, autorreferência e paginação repetida são erros de protocolo. O cancelamento antigo é limpo somente em nova ação explícita de navegação; o resultado de cancelamento de transferências continua preservado.

Logs `DRIVE_NAV` registram validação da raiz, limite, falha/etapa e profundidade, sem nomes/IDs remotos ou credenciais. `DRIVE_NAV` também registra apenas etapa de erro de protocolo. OAuth e persistência de tokens mantêm os mecanismos existentes.

## Inicialização e concorrência

`ui/splash_view` reutiliza `assets/icon.jpg` pela matriz RGB oficial já existente em `include/ui/official_icon.h`. A melhor fonte disponível é **256×256**; desenhada em tamanho nativo, preservando todos os pixels, sem redesenho, ampliação ou mudança do NACP. SHA-256 do JPEG: `858ebcb92444859e77ba2485a9532bedda25254ddc00d3fca72517eb5ff38cca`.

Fluxo: gráficos → splash → migração/verificação → carga local → dois painéis → preparação Drive. Barra inferior usa contadores reais da fase quando disponíveis; nos demais casos usa segmento indeterminado. Fases de cópia e conferência são distintas, sem porcentagem global inventada. Nenhuma espera artificial foi inserida; uma inicialização rápida pode tornar o splash breve.

O motor de migração não foi refeito: originais, conferência de hashes, conflitos, backups e retomada permanecem. Sucesso fica nos logs e segue automaticamente. Falha crítica apresenta aviso claro e deixa `storageReady=false`; configurações, Drive e atualizador ficam protegidos, com navegação local disponível. Falha não crítica de instalação fica em status discreto e Sistema/logs. A verificação manual continua acessível em Sistema.

`cloud/session_preparation` usa pthread com pilha de 512 KiB, erro de criação tratado e estados atômicos. Enquanto prepara/restaura/revalida a sessão, a thread tem posse exclusiva das APIs mutáveis do Drive/SSL; a UI lê somente o estado atômico. A conclusão é publicada com release/acquire, seguida de join antes de devolver as APIs à UI. Não há renderer, entrada ou modal na thread. Menus, diagnóstico, operações e downloads respeitam a barreira; FTP e arquivos locais continuam independentes pelo runtime de sockets existente. Não se alterou o motor FTP.

A preparação não inicia OAuth, não abre painel e não mostra sucesso. Erros de rede/autorização mantêm o material salvo e aparecem como status discreto; autenticação interativa só após ação explícita. A espera solicitada pelo usuário tem cancelamento cooperativo por B/toque. Após intervalo maior que 60 s entre frames, o loop agenda revalidação segura; isso cobre retomada de suspensão e também longas pausas na UI, sem prometer detecção exclusiva do sono.

## Testes e limites

Testes reais host compilam o frontend C++ e renderer existentes com entrada determinística e HTTP loopback: primeira montagem, dois níveis, B extra repetido sem ancestral, cancelamento antigo, raiz compartilhada explícita, vazio legítimo, HTTP 503, resposta inválida, reabertura, painéis e reconexão. Inicialização verifica ausência de A/modal normal/painel Drive, primeiro uso sem credenciais/OAuth, uso local com resposta lenta, offline e `invalid_grant`, credenciais intactas e retirada do aviso de indisponibilidade após reconexão explícita, cancelamento da espera, segunda preparação com sessão válida e migração bloqueada por EIO simulado. Pixels do ícone e indicador inferior são conferidos. Fixtures nunca acessam o cartão do proprietário.

O relatório TXT do CI registra contagem, SHA do commit/build, ambos os NROs e hashes do pacote; gerado somente com suíte nativa e empacotamento aprovados. Consulte Actions para conclusão do workflow/upload. [Comandos gerais](../TESTES.md) e [cinco verificações físicas](CHECKLIST_UX_0_10_21.md).

**Limites concretos:** DNS e chamadas síncronas do serviço do sistema podem atrasar cancelamento e join na saída; a thread não é abandonada enquanto utiliza estado compartilhado. E/S essencial da migração continua necessária antes de liberar configurações. Thread, SSL, fonte/display, applet/memória completa, SD e retorno real de suspensão precisam do Switch Lite. Os cinco cenários da 0.10.21, incluindo a raiz, foram aprovados por relato do proprietário; ver [registro físico](../validacao-console/v0.10.21.md). A compilação não constitui teste físico nem homologação integral. Testes físicos antigos 6/tamanho e 19/FTP continuam **PENDENTES/SUSPENSOS**, sem execução ou solicitação. Sem merge, Release, instalação, exclusão de dados/versões ou mudança de credenciais/permissões.
