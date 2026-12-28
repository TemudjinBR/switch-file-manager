# Legibilidade, conta Drive e carregamento — 0.10.19 experimental

Base imutável: PR #7, `72ca843de6c592013dd2de1811d7d9fddfc5c640`. Branch `codex/legibilidade-drive-progresso-0-10-19`. [Relato físico recebido](RESULTADOS_FISICOS_0_10_18.md) e [checklist curto](CHECKLIST_UX_0_10_19.md) delimitam a missão. Sem merge, Release, instalação no console ou exclusão de versões antigas. Testes antigos 6/19 permanecem suspensos.

## Causas e alcance da evidência

O diálogo usava fonte de 21 px na descrição, enquanto opções usavam 26 px; texto auxiliar tinha a cor menos contrastante. O painel passa a usar 26 px, cabeçalho próprio, área de 174 px e até quatro linhas medidas com a fonte real do host. Sete linhas de opções reservam espaço sem sobreposição; as seis ações de Atualizações continuam na primeira página. Cores do texto principal/seleção têm contraste calculado de pelo menos 4,5:1; texto auxiliar sobre os dois fundos escuros, pelo menos 7:1. Não existe seletor de escala de fonte nesta versão: a geometria é medida no framebuffer 1280×720, e a avaliação de leitura física continua necessária. Não foi criado tema claro; os fundos implementados são escuros.

O acesso inicial também ganha contorno azul e fonte de 26 px. Ajuda anteriormente reutilizava diálogos genéricos de texto. `Guide` agora desenha nove cartões de categorias e capítulos com seções, títulos, comandos destacados, margens e paginação por largura/altura. Todo o conteúdo permanece acessível; B retorna ao índice e depois sai. O acesso inicial e pelo + foi preservado. Prévias usam a fonte DejaVu Sans de QA, nunca fonte monoespaçada ou captura física.

O menu rápido abria `cloudMenu` sem a restauração/revalidação usada pelo acesso central. A primeira ação da conta também continuava sendo Entrar com Google, mesmo com autorização salva. O teste novo foi executado contra main.cpp do PR #7 e falhou por sessão não restaurada antes do acesso central. Isso comprova a divergência de fluxos no software; não identifica exclusivamente a condição de rede/inicialização que ocorreu no aparelho do proprietário.

`restoreDriveForMenu` agora atende inicialização, menu central e menu rápido. Consulta a sessão de `gdrive.cpp`, respeita Manter conectado e desconexão voluntária, usa refresh existente somente quando necessário e nunca inicia OAuth em falha. `SessionStatus` reúne estado confirmado e autorização salva, sem cache de login na UI e sem expor tokens. Restaurar novamente uma sessão já conectada não refaz a requisição. Abrir repetidamente o Drive mantém o painel, em vez de alternar para o SD. Conexão, logout e reconexão passam a refletir no mesmo estado. Nova autorização/troca de conta exige a ação explícita já prevista. Falha ao ler a conta no SD abre um diagnóstico e não é tratada como ausência de autorização.

As telas antigas desenhavam texto de progresso em uma única linha com `maxW`, que encurta conteúdo, e colocavam atalhos abaixo do cartão de tamanho fixo. `Y iniciar/parar FTP` era desenhado e tratado incondicionalmente nas esperas Drive/cópia. O componente `OperationPanel` usa a tela da operação, quebra texto medido, pagina conteúdo extenso, mantém controles dentro do cartão e não herda o rodapé de arquivos. Y não aciona FTP nesse contexto. O servidor continua disponível pelo menu rápido, com os avisos/confirmações existentes.

Total desconhecido mostra estado indeterminado; porcentagem usa somente total conhecido. Download conserva bytes, velocidade média, tentativas/espera, estado/rede, X Pausar/Continuar e B Cancelar. Detalhes por ZR e menu rápido permanecem. Páginas usam ←/→ ou toque nas setas; um carregamento sem callback de entrada mostra Aguarde, sem anunciar cancelamento que não pode atender. A migração mantém suas fases e ganha texto auxiliar mais contrastante.

## Preservação

Não foram alterados formato da conta, token, armazenamento transacional, algoritmo de downloads, raízes de dados, políticas de migração, motores FTP/ZIP/fila, atualização HTTPS/SHA/transação do par ou ícone oficial. `credential_store.cpp` foi auditado e permanece sem modificação. Os testes usam credenciais fictícias, diretórios temporários e HTTP/FTP loopback.

Analógicos, zona morta/repetição, +/X/ZL+Y, dois painéis, favoritos, logs/sessão e canais do atualizador são preservados pelas regressões. Os testes físicos 4–8 aprovados com as ressalvas do proprietário não são reclassificados. O teste 6 de UX/migração não aprova o teste antigo 6/tamanho.

## Validação reproduzível

```bash
python3 -m unittest discover -s tests -p test_frontend.py
python3 -m unittest discover -s tests -p test_ux.py
python3 scripts/menu_inventory.py --check
python3 scripts/check_docs.py
python3 tests/run.py --nro SwitchFileManager.nro
```

Os testes novos cobrem conta salva antes do menu central, falha inicial seguida de restauração, conta explicitamente desconectada, erro preservando token, logout/reconexão, idempotência de abertura, rodapé/tecla Y sem efeito FTP, início FTP pelo menu rápido recusado sem criar sockets, B da ajuda por nível, paginação real por botão/toque e tela real de migração. A suíte de UI mede tamanho de fonte, contraste das cores, coordenadas e ausência de encurtamento; percorre todos os capítulos integralmente e os cenários migração/pasta/Drive/FTP/atualização/cópia/erro do painel.

Compilação nativa usa `/workspace/sfm-environment/build.sh` com a imagem devkitPro fixada no workflow; CI recompila independentemente os dois NROs. NRO, ASET, NACP, versão/build, JPEG oficial, SHA-256 e pacote são verificados novamente nos bytes baixados do Actions. Contagens, tempos, commit, links e hashes finais ficam registrados no PR e no TXT de entrega após essa execução.

## Limites e próximos passos

Ainda sem homologação da 0.10.19 no Lite: fonte compartilhada do Switch, legibilidade física, toque e ritmo de rede precisam do checklist focado. Não foi reproduzida a condição física exata da restauração na inicialização; a divergência do software foi reproduzida. Migração real de origens legadas continua sem aprovação física. Não há retomada de upload ou fila unificada nova.

A futura publicação definitiva e eventual retirada de Releases experimentais não fazem parte desta missão. Nenhum inventário com exclusão, merge, Release ou remoção foi executado; qualquer ação destrutiva futura requer autorização específica. O README só atualiza a candidata corrente, mantendo a identidade oficial.

## Prévias da interface real no host

Renderização em 1280×720 com dados fictícios; não são capturas do Switch nem homologação do display físico.

![Categorias da ajuda](../validacao/ux19/preview-help.png)

![Capítulo do Drive com seções](../validacao/ux19/preview-help-chapter.png)

![Descrição contextual ampliada](../validacao/ux19/preview-menu.png)

![Progresso com controles próprios](../validacao/ux19/preview-progress.png)

![Carregamento sem atalhos FTP](../validacao/ux19/preview-busy.png)
