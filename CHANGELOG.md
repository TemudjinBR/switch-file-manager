# Changelog

## 0.18.0 — 2026-12-31 (teste)

- **Download por torrente (magnet ou .torrent):** cartão novo "Por torrente" em Adicionar arquivos. O app baixa de outros usuários (P2P): trackers HTTP e UDP, troca de metadados BEP 9 para magnets sem .torrent, agendamento rarest-first das peças entre vários peers, verificação SHA-1 peça a peça e escrita fora de ordem (as peças chegam avulsas), com arquivos acima de 4 GiB no cartão FAT32. Ao terminar, jogo instalável (.nsp/.nsz/.xci/.xcz) pode ser instalado na hora. B cancela com a mesma barra de progresso dos outros downloads. Implementação original — inspirada no conjunto de funções do TorrentShopNX, sem código copiado dele.
- **Interface mais polida (inspiração TorrentShopNX):** badges de conta nos cartões do Início (clientes FTP ligados, fila de transferências), halo de foco suave no cartão selecionado, sparkline de velocidade no painel de progresso (estilo SpeedSparklineView) e ícone próprio para arquivos .torrent.
- **Loja de jogos (ecossistema de conteúdo):** cartão novo no Início. O app lê o mesmo catálogo do TorrentShopNX (`i3sey/catalog-data` no GitLab/GitVerse): **grade de capas 3×3** com download sob demanda das capas (cache permanente em `cache/store/covers/`), **busca por nome** via teclado do Switch (sem acentos/caixa), **filtros refinados** (gênero, formato NSP/NSZ/XCI/NRO, idioma, ano mínimo, tamanho máximo) e **ordenação** (nome A-Z/Z-A, mais recentes, menor/maior tamanho), favoritos, e detalhe com capa grande, descrição, updates/DLCs incluídos e screenshots. Performance: índice leve em cache no SD (gerado na primeira leitura, invalidado pelo hash do manifest) — abrir a loja de novo não reparseia os 22 MB do catálogo; o detalhe lê só o registro do jogo. Baixar usa o motor torrente e instala na hora; o registro de instalados mostra ATUALIZADO/ATUALIZAR/SEM VERSÃO. Atualização delta: só baixa o arquivo cujo sha256 mudou no manifest, com modo offline. **Categorias** na entrada da loja (Todos, Jogos, Mods, Ports, Homebrew) classificadas pelos dados reais de cada registro (tag "(port ...)"/"porty", NRO/gênero Homebrew, palavra "Mod" no título; contagem no subtítulo e no log).
- **Correções do teste no Switch:** (1) todas as células da grade mostravam a mesma capa — o índice em cache não gravava o `id`, então o cache de decodificação (chaveado pelo id) reutilizava a primeira textura em todas as células; agora a chave de cache da capa é o `topic_id` de cada jogo e o índice é refeito; log `CAPA` por capa (origem, status, bytes, URL); (2) B na tela Início não sai mais para a lista de arquivos (a tela Início é o piso da navegação — B consome o botão); (3) performance: consulta/ordenação só é recalculada quando os filtros mudam, detalhe lê o registro uma vez por seleção e capas baixam uma por iteração sem bloquear a navegação. O menu + aberto a partir do Início agora volta ao Início ao fechar (antes caía na lista de arquivos).
- **Correção da repaginada (teste no Switch reprovou 98315a5):**
  - *Queda ao baixar pela loja:* partes do torrente encerravam a rede do sistema enquanto outras ainda usavam conexões abertas; o uso seguinte acessava memória inválida. Agora uma única posse da rede dura o download inteiro. Erro de download ou instalação vira tela com motivo, código (`TOR-01` a `TOR-10`) e volta à loja.
  - *Motor torrente refeito:* identificadores de mensagem do BEP 3, espera do `unchoke`, pedidos por blocos, `ut_metadata` e tracker UDP (BEP 15) estavam fora do protocolo. O download retoma a parte já gravada; cancelar ou voltar apaga a parte.
  - *Registro (`sfm.log`):* `TORRENTE etapa=` (inicio, tracker, metadados-ok, reserva, progresso, concluido, erro, cancelado), `LOJA etapa=` (indice, reconstrucao, novidades) e `CAPA origem=` (disco, rede, rede-falha).
  - *Índice da loja:* só é refeito quando o catálogo muda. Os dois espelhos publicam o mesmo catálogo com endereços de capa diferentes, e a troca entre eles invalidava o índice. Abertura, atualização e reconstrução rodam fora da tela; a loja continua utilizável.
  - *Telas de estado:* carregando, vazio, erro, concluído e operação em andamento usam o tema do app, com indicador animado e progresso quando existe.
  - *Downloads:* tela com capa, porcentagem, baixado/total, velocidade, tempo restante, peers, seeds e etapas (conectar, baixar, verificar, instalar).
  - *Grade 3×3:* nove capas inteiras por página. Cima e baixo andam uma linha; L e R trocam de página.
  - *Capas:* cartão primeiro, no máximo duas conexões, intervalo entre pedidos, espera após 429 (respeita `Retry-After`) e troca de espelho.
- **Fila de downloads da loja (pausar e retomar):** todo download por torrente entra numa fila com nome, origem (magnet ou .torrent), destino, estado e progresso. X pausa durante o download sem perder o que já foi baixado; o cartão novo "Fila de downloads" em Loja › Downloads pausa, retoma e remove itens (ou tudo de uma vez). A fila é gravada no cartão (`cache/store/downloads.txt`) e recarrega ao reiniciar o app — item pausado retoma de onde parou (o motor confere por hash e reaproveita a parte baixada). Testes novos: tests/test_download_queue.py (estados, ordem FIFO, pausar/retomar, persistência, arquivo inválido) e o caso de pausa/retomada no cenário torrent-screen.
- **Correções do teste físico no Switch (rodada 2):**
  - *Botão B:* em "Meus arquivos", B agora volta para a tela Início no nível mais alto (raiz do cartão e topo do Drive), igual a todos os outros menus (antes B não fazia nada na raiz).
  - *Categorias da loja auditadas no catálogo real (7.385 jogos):* Port = tag "(port ...)"/"porty" com fronteira de palavra ("Reporty" não é port); Homebrew = formato NRO, tag "(homebrew)" ou gênero Homebrew; Mod = palavra "Mod" no título ("(Mod.)" das traduções); o resto é Jogo. Categoria sem item legítimo não aparece no painel. O índice agora traz a versão das regras (classV): índices antigos são refeitos uma vez, mesmo com o catálogo igual no cartão (categorias erradas no aparelho vinham de índice antigo reaproveitado).
  - *Submenu de exibição:* antes da listagem, "Exibir tudo" ou um gênero dos dados do catálogo (tokens reais, sem inventar); jogo sem gênero aparece só em "Exibir tudo".
  - *Busca:* com busca ativa, a opção visível "Limpar busca" aparece na tela inicial da Loja (zera o termo e mostra o catálogo completo; a busca não fica mais "travada" entre menus).
  - *Jogos instalados no estilo da Loja:* linhas com nome e versão, prévia com capa quando o título casa com o catálogo, cartões organizados (ID, DLCs, tamanho no cartão/memória) e desinstalação granular — jogo inteiro (jogo + atualização + todas as DLCs), uma DLC específica ou a atualização específica — cada uma com confirmação mostrando o que será removido (saves não são apagados).
  - *Botão "Sair" na tela Início:* pequeno, no rodapé, na mesma fileira de "Me pague um cafezinho!" e "Ajuda" (deixou de ser um cartão da grade). Um toque fecha o aplicativo na hora, sem confirmação; no controle, baixo a partir da última linha de cartões e A.
  - Testes novos: cenários file-b-root, installed-games e home-sair (frontend), tests/test_title_manage_parts.py (seleção de partes pura) e casos em testCategories/testLibrary (categorias, classV, tokens de gênero, filtro por gênero, índice legado refeito).
- **Luz do botão HOME:** ao sair pelo botão Sair da tela Início, o anel do botão pulsa durante o fechamento e apaga no fim. A opção nova "Luz do botão Home nas telas de espera" (Configurações, desligada por padrão) faz o anel pulsar em toda tela de espera. Joy-Con direito e Pro Controller usam o serviço hidsys; no Switch Lite, o pino da placa (sistema 10.0.0 ou mais novo). Sem suporte, o app segue igual e registra o motivo em `sfm.log` (`LED indisponivel`). Não testado no aparelho.
- **Ícones próprios:** 24 ícones ilustrados, num estilo só, no lugar das formas geométricas: tela Início, Adicionar arquivos, botões do topo e do rodapé, listas de arquivos, boas-vindas e telas de progresso. As artes ficam em `assets/icons` e `scripts/generate_menu_icons.py` gera `include/ui/menu_icons.h` (128x128, paleta de 256 cores). O cartão da Loja continua com o ícone anterior.
- **Loja reorganizada (comparação com a referência visual TorrentShopNX, código próprio):**
  - *Entrada:* duas colunas. À esquerda, Biblioteca (Todos, Jogos, Mods, Ports, Homebrew e a seção nova Favoritos) e Gerenciar (Downloads, Atualizar catálogo, Configurações), com contagem. À direita, faixa da seção e prévia de cinco capas; a capa abre direto no detalhe.
  - *Detalhe:* botão Baixar torrente e situação embaixo da capa, selos de categoria, formato e gênero, ficha em duas colunas sem campos vazios, três capturas, descrição e conteúdo do pacote com rolagem (cima e baixo).
  - *Downloads, filtros e vazios:* mesmo desenho; fila de instalação e Drive vazios ganharam tela própria; telas de estado mostram a ação principal como botão (também por toque).
  - *Idiomas:* textos da loja que ficavam em português no inglês e no espanhol foram traduzidos; "Baixar torrente" aparecia como "Downloading torrent".
- **Testes novos (loja):** tests/test_store.py — parser do catálogo (schema i3sey/catalog-data), filtros/ordenação, coleções, favoritos, registro de instalados com estado de atualização e a camada de rede contra servidor HTTP local (manifest delta por sha256, redirecionamentos, modo offline).
- **Testes novos:** tests/test_torrent.py — sha1 (vetores conhecidos), bencode, parser de .torrent (arquivo único e múltiplos), magnet (hex e base32), codec de mensagens do peer, agendador rarest-first, troca BEP 9 e a sessão download() de ponta a ponta com peers falsos injetados (sem rede). Nada disso testado no Switch.

## 0.17.5 — 2026-12-30 (teste)

- **Backup de saves não diz mais "ok" com arquivo faltando.** Uma subpasta do save que o sistema não deixava ler (sem permissão ou erro no cartão) era tratada como pasta vazia: o backup terminava com sucesso e ficava sem os arquivos dela. Achado por um teste externo (Codex). O defeito existia desde a 0.16.0 publicada. Agora qualquer pasta ilegível faz o backup parar com aviso ("Não foi possível ler todos os arquivos da origem. Nada foi copiado.") e, no fim, o número de arquivos copiados é conferido com o contado antes. A restauração também não diz mais que limpou uma pasta que não conseguiu ler.
- O mesmo cuidado no envio de pastas para o Google Drive (uma subpasta ilegível interrompe com erro) e na lista de arquivos (uma pasta ilegível mostra aviso em vez de parecer vazia).
- Teste novo na suíte que simula a pasta ilegível; ele falha com o código antigo (mesma saída do teste externo) e passa com o novo.

## 0.17.4 — 2026-12-30 (teste)

- **7z completo:** além do que a 0.17.3 lia, agora abre 7z com PPMd e BZip2 e 7z dividido em partes (abra o .7z.001; as outras partes são lidas junto). Conferido com arquivos feitos no 7-Zip oficial, inclusive PPMd com senha e nomes protegidos e um "Ultra" de duas partes com senha.
- **B pergunta antes de parar** uma cópia, extração ou download com barra de progresso ("Parar agora?", com Continuar já escolhido). No download do Drive o texto lembra que o que já veio fica guardado.
- **Idiomas:** inglês e espanhol com cerca de 380 frases novas (tela única, colar, 7z, senhas, Drive, FTP, instalação, atualizador e mensagens de erro). Frases com números ("Instalar todos (3)"), "Rótulo: valor", várias frases na mesma linha e mensagens que o app quebra em linhas agora são traduzidas inteiras.
- **Varredura geral:**
  - Liberar espaço › Maiores arquivos/pastas: escolher um item agora abre a pasta dele (antes não fazia nada; também voltava para o cartão quando a tela mostrava o Drive).
  - Cabeçalho da lista sobreposto em espanhol ("R3: DriveNombre") corrigido.
  - Fila de cópias na tela única: só mostra o que funciona e explica como montar a fila (duas listas).
  - Atualizador: textos sem acento ou técnicos reescritos ("O aplicativo vai fechar. Um auxiliar confere os arquivos..."); a versão instalada não aparece mais como "experimental".
  - Depois de X › Copiar, só a faixa verde fica na tela (o aviso amarelo repetia a mesma coisa); o título do menu X mostra "microSD › pasta" em vez do caminho técnico.
  - Textos que ainda falavam em "painel" e "outro painel" ajustados para a tela única; ajuda nova para Colar aqui e para a troca de tela.
- **Rede:** o atualizador desiste se o servidor demorar mais de 30 s para responder; o retorno do login do Drive tem prazo de 15 s; um cliente FTP parado por 10 minutos libera a vaga.
- Testes novos: PPMd, BZip2 e 7z em partes (incluindo parte faltando), motor de tradução, confirmação do B.

## 0.17.3 — 2026-12-29 (teste)

- **Menu do botão + enxuto:** de 6 seções que repetiam o Início para 7 itens diretos (Fila de cópias e movimentos, Downloads do Google Drive, Favoritos e histórico, Opções de seleção, Configurações, Sobre, Sair). Nenhuma função saiu: cada uma ficou num lugar só (Início, X, R3 ou o +).
- **7z:** abre com e sem senha, inclusive com os nomes protegidos. Lê LZMA, LZMA2, cópia, BCJ, BCJ2 (o "Ultra" do 7-Zip), ARM, ARM64, PPC, SPARC, IA64, RISC-V e Delta. Extrai aos poucos, sem carregar o arquivo inteiro na memória, confere o CRC de cada arquivo e grava como .sfm-part até terminar. PPMd, BZip2 e 7z em partes (.7z.001) ainda não abrem: o app avisa qual método falta.
- **ZIP com senha:** ZipCrypto, AES-128 e AES-256 (WinZip/7-Zip). A senha é digitada pelo teclado do Switch, senha errada é avisada antes de gravar e dá para extrair só os itens sem senha.
- **Meus arquivos em uma tela:** mostra uma pasta por vez, com a lista na largura toda. Copiar e mover viram X › Copiar (ou Mover), abrir a pasta de destino e X › Colar aqui; uma faixa verde lembra o que está guardado. As duas listas lado a lado continuam em Configurações → Meus arquivos.
- Testes novos: 14 arquivos de teste 7z e ZIP (com e sem senha, cada método, danificado), conferidos também contra arquivos feitos no 7-Zip oficial; telas de senha certa e errada; copiar e mover pela tela única. Nada disso testado no Switch.

## 0.17.2 — 2026-12-29 (teste)

- O indicador do microSD mostra o espaço livre e o total juntos ("10.0 GB livres / 59.5 GB"), na tela Início e na tela de arquivos.
- O botão Início do rodapé voltou a mostrar o sinal de menos: a fonte do Switch não tem o símbolo "−", então o círculo ficava vazio. Os sinais de menos e de mais agora são desenhados, e símbolos que a fonte não tiver usam o parecido mais próximo.

## 0.17.1 — 2026-12-29 (teste, pente fino)

- **Saves mais seguros:** restaurar um save não pode mais ser interrompido no meio pelo B; se algo falhar, o app devolve sozinho o save que estava antes (backup automático). Um backup do Drive com arquivos que não puderam ser lidos não substitui mais o save do console.
- **Pacotes de jogo malformados** (NSP, XCI): o cabeçalho é conferido antes de usar os números do arquivo (magia, número de partes, tabela de nomes, CNMT). Antes, um arquivo corrompido ou montado de má-fé podia travar o app ou reservar gigabytes de memória.
- **Envio pelo celular:** um aparelho que manda o pedido aos poucos é desligado em 5 s e a tela continua respondendo (antes podia deixar o Switch parado por horas); o B e o toque em Concluir não se perdem; o envio não é mais freado pelo redesenho da tela.
- **Arquivos:** ZIP cancelado ou com erro não deixa mais arquivo cortado com o nome final (grava como .sfm-part e só renomeia no fim); cópia de arquivos acima de 4 GB no FAT32 usa o arquivo grande do Horizon (antes parava em 4 GB); mover jogo entre cartão e console confere a gravação do registro antes de apagar a origem; download por link e reenvio por FTP não ficam mais travados por restos de uma tentativa anterior.
- **Desempenho:** a tela de arquivos parada não redesenha 60 vezes por segundo; janelas não redesenham sem parar durante a indexação; sombras 4,6 vezes mais rápidas (mesmo desenho); ordenar pastas grandes ficou cerca de 11 vezes mais leve; o Drive grava o ponto de retomada a cada 8 MiB (antes a cada 1 MiB).
- **Interface:** gatinho do "Me pague um cafezinho!" com a imagem escolhida pelo autor; amostra de cores do tema numa faixa só; contorno do cursor no lado inativo; botões de toque com 44 px ou mais; amarelo dos temas claros com mais contraste; aviso com um só botão mostra o texto antes do OK; tema e tour valem na sessão mesmo quando o cartão não aceita gravar (e o app avisa).
- **Traduções:** mais 801 frases em inglês e espanhol (cerca de 1.100 no total); a Ajuda agora é traduzida; nomes de arquivos, jogos e pastas nunca são traduzidos.
- Testes novos: cabeçalhos malformados (com AddressSanitizer), cliente lento no servidor do celular, ZIP cancelado sem identidade de arquivo, sombra idêntica pixel a pixel. Nada disso testado no Switch.

## 0.17.0 — 2026-12-29 (teste, repaginada)

- **Visual novo:** tela Início com cartões grandes (Meus arquivos, Adicionar arquivos, Instalar jogos, Google Drive, Jogos instalados, Liberar espaço, Configurações, Ajuda), cabeçalho com botões de toque (Início, Adicionar, Ajuda), ícones por tipo de arquivo, rodapé com os botões do controle e textos menores com 17 px no mínimo.
- **Janelas de mensagem do tamanho do texto:** largura e altura se ajustam à mensagem (600 a 1040 px), com cor e ícone pelo tipo (aviso, erro, sucesso, pergunta), páginas quando o texto é longo e a janela não muda de tamanho enquanto o texto é atualizado.
- **Adicionar e tirar arquivos à vista** (botão Adicionar ou − → Início → Adicionar arquivos): do celular pelo navegador (QR Code na tela, qualquer tipo de arquivo, ou colar um link), do Google Drive (QR Code para liberar arquivos), por link, por FTP, tirar arquivos do Drive desta lista e como apagar do cartão.
- **Envio pelo celular mais seguro:** o endereço leva um código aleatório; sem ele o Switch recusa. Os arquivos não vão para pastas do sistema (Atmosphère, bootloader, Nintendo): nesse caso vão para `switch/SwitchFileManager/recebidos`. Parar no meio de um envio pede confirmação.
- **10 temas** (Configurações → Tema), com prévia ao vivo e contraste conferido; **idioma** português, inglês ou espanhol (tradução parcial; padrão português); tour de boas-vindas de 4 cartões e opção de abrir no Início.
- **−** volta para o Início de qualquer menu (não interrompe uma instalação ou cópia em andamento).
- Testes do Flávio (navegador e prints): setas que disparavam com um toque (agora o toque é um passo, a repetição exige tempo e quadros, e o analógico tem folga para não ligar e desligar sozinho); tema com bolinha de escolha única e aviso "Tema aplicado"; tour e ajudas reescritos para o visual novo; logotipo oficial dentro do app; botão "Me pague um cafezinho!" no Início com a mesma doação da tela Sobre.
- Varredura: a tecla que fechava o tour ou o Início também abria o item da lista; a Ajuda reaberta não se desenhava; avisos com um só botão mostravam o OK antes do texto; a pasta "recebidos" não era criada no download por link; o B na tela do celular podia se perder; textos de "Conexões" e "Sistema" desatualizados no app, na ajuda e nos manuais.
- Corrigido: RAR desligado no Switch. O Makefile ligava o RAR só para o código C e não para o C++, então os .nro de teste desde a 0.14.0 saíram sem abrir RAR. Agora o C++ recebe a flag e um teste confere.
- Corrigido: o cursor sumia ao descer a lista do Google Drive (a faixa do Drive ocupava uma linha e a rolagem não contava com isso).
- Testes de host: telas geradas em imagem, cursor visível ao descer, janelas com textos curtos e longos, contraste dos 10 temas, traduções, servidor do celular com código e links. Nada disso testado no Switch.

## 0.16.0 — 2026-12-28 (estável)

- **Instalar pelo navegador do celular** (− → Instalar jogos): o Switch mostra um endereço (porta 8080) e o celular, no mesmo Wi-Fi, abre esse endereço no navegador e envia um ou vários jogos, sem outro app. Os arquivos vão para `switch/SwitchFileManager/recebidos` e, ao apertar B, o app oferece instalar e apagar os que instalarem. Só NSP, NSZ, XCI e XCZ; recusa nomes com pastas e falta de espaço; envio cortado não deixa arquivo.
- **Saves: backup e restauração** (− → Instalar jogos, ou pela tela do jogo instalado): backup no cartão em `switch/SwitchFileManager/saves/<Jogo> [ID]/<Usuário>/<data>/` e, nas builds oficiais, também no Google Drive (ZIP na pasta "Saves do Switch" do app). Restaurar pede confirmação e faz antes um backup automático do save atual; grava arquivo por arquivo confirmando cada um no console.
- **Jogos instalados**: lista com versão do jogo e da atualização, DLCs, tamanho no cartão e na memória do console. Desinstalar (jogo, atualizações e DLCs) só depois da confirmação. Mover entre cartão e memória do console: cada parte é copiada e conferida pelo SHA-256 antes de trocar o registro, e a origem só é apagada no fim; se algo falhar antes, o jogo continua onde estava.
- **Conferir NSP/XCI antes de instalar**: "Conferir e instalar" ou "Só conferir o arquivo" ao abrir um jogo do microSD ou do HD, e a opção + → Sistema → Conferir jogos antes de instalar. Cada NCA tem o SHA-256 comparado com o ID do próprio nome (não precisa de chaves); arquivo cortado ou corrompido é apontado e não é instalado. NCZ (comprimido) só tem a estrutura conferida.
- Testes de host: conferência (NSP íntegro, corrompido, cortado, NSZ e XCI), servidor do navegador (página, dois envios do mesmo nome, nome recusado, envio cortado) e backup/restauração de saves em pastas comuns. Telas novas, saves do console, desinstalar e mover: compilados, sem teste no aparelho.

## 0.15.0 — 2026-12-28 (experimental)

- **Fila de instalação:** X → Pôr na fila de instalação (microSD e Google Drive) ou "Pôr na fila" no HD/pendrive; − → Instalar jogos → Fila de instalação instala tudo em sequência. Toda instalação de vários jogos segue a ordem jogo → atualização → DLC; os que falharem continuam na fila (só enquanto o app estiver aberto).
- **Atualizações e DLCs:** − → Instalar jogos → Atualizações e DLCs da pasta atual (ou a opção no HD) compara os arquivos da pasta (ID e versão no nome, ou o ticket dentro do NSP) com os jogos instalados no console e instala só o que falta.
- **Liberar espaço** (+ → Organização): os maiores arquivos e pastas do cartão (abre a pasta no painel) e os restos que podem ser apagados — downloads incompletos do app, restos de instalação interrompida (Nintendo/Contents/placehld) e arquivos de sistema do Mac — apagados só depois da confirmação na tela.
- **Temas e sons** (+ → Sistema): 5 temas de cores (Escuro, Claro, Azul-marinho, Verde, Roxo), todos com o contraste mínimo do padrão; som ao terminar a instalação, ligado por padrão, com toque próprio ou os WAV `sons/sucesso.wav` e `sons/erro.wav` na pasta do app.
- Testes de host: identificação por nome e ticket, ordem da fila, busca e apagamento de restos, conversão de WAV e contraste dos temas. Telas e som no Switch: compilados, sem teste no aparelho.

## 0.14.0 — 2026-12-28 (experimental)

- **HD e pendrive em NTFS e EXT2/EXT3/EXT4**, só leitura, com leitor próprio do app (`src/storage/rofs/`, MIT, sem código GPL): instala jogos e lê arquivos dessas unidades. FAT32 e exFAT continuam com leitura e gravação. Arquivos comprimidos ou criptografados pelo Windows não são lidos.
- **RAR em várias partes** (`.part1.rar`, `.part01.rar` ou `.rar` + `.r00`): basta abrir a primeira parte com todas na mesma pasta. O app avisa quando falta uma parte ou quando a parte aberta não é a primeira. Continua com RAR com senha.
- Testes: imagens EXT2, EXT3, EXT4 e NTFS de verdade (NTFS com arquivo em mais de 500 pedaços e MFT fragmentado) conferidas arquivo por arquivo; RAR5 em 8 partes com a UnRAR oficial (extração completa, parte faltando e abertura pela parte errada). Nada disso testado no Switch.

## 0.13.0 — 2026-12-28 (experimental)

- Novo menu **− → Instalar jogos**, com quatro origens: link da internet, rede local (celular), cabo USB (celular) e HD ou pendrive.
- **Rede local:** o Switch recebe a lista de jogos do NS-USBloader Mobile (ou NS-USBloader no PC) pelo protocolo de rede do Tinfoil/Awoo (porta 2000) e instala direto do celular. Também abre a pasta de um servidor no celular (endereço digitado, página de listagem de arquivos) e instala um ou todos os jogos.
- **Cabo USB:** protocolo USB do Tinfoil/Awoo, o mesmo do NS-USBloader e do NS-USBloader Mobile (celular com cabo OTG). Escolha de um ou todos os jogos enviados.
- **HD ou pendrive** na porta USB-C (libusbhsfs, versão ISC): unidades FAT32 e exFAT, navegação por pastas e instalação de um jogo ou de todos os da pasta. NTFS e EXT4 ficam de fora porque só existem na versão GPL da biblioteca.
- Teste de host do protocolo de rede (lista, confirmação de 1 byte, cancelamento, listas inválidas) e da leitura de pasta de servidor. Cabo USB e HD: compilados, **sem simulação nem teste no Switch**.

## 0.12.3 — 2026-12-28 (experimental)

- Retomada na instalação direta (link e Google Drive): se a internet cair, a instalação espera até cerca de 3 minutos (8 tentativas, B cancela) e continua do mesmo byte, enquanto o app estiver aberto.
- **Só baixar para o microSD** no − → Instalar jogo por link: grava na pasta do painel e continua de onde parou mesmo depois de fechar o app ou desligar o Switch (parcial `.sfm-part` e registro `.sfm-link`; usar o mesmo link na mesma pasta retoma). Nome sugerido pelo servidor quando informado.
- Arquivos acima de 4 GiB (download por link e do Google Drive) são gravados como arquivo de concatenação, que o Switch lê como um arquivo só, inclusive em cartão FAT32.

## 0.12.2 — 2026-12-28 (experimental)

- Link do Google Drive de arquivo grande: o app segue sozinho a página de aviso "não foi possível verificar se há vírus" (botão "Fazer o download mesmo assim") e instala direto.
- Limite de downloads do Google Drive por link agora tem mensagem própria, com a sugestão de usar o painel do Drive.

## 0.12.1 — 2026-12-28 (experimental)

- Instalar jogos direto do **Google Drive**: A sobre o jogo no painel do Drive, ou X → Instalar jogo. O jogo é baixado e instalado ao mesmo tempo, sem ocupar espaço extra no microSD.
- Instalar jogos por **link da internet**: − → Instalar jogo por link. Aceita http/https (inclusive servidor na rede local), links de compartilhamento do Google Drive ("Qualquer pessoa com o link") e do Dropbox. O tipo (NSP/NSZ ou XCI/XCZ) é reconhecido pelo conteúdo.
- Links usam libcurl do devkitPro (TLS nativo); o Drive usa a própria conexão do app. Sem testes no Switch.

## 0.12.0 — 2026-12-28 (experimental)

- Instalação de jogos `.nsp`, `.nsz`, `.xci` e `.xcz` a partir do microSD, no cartão ou na memória do console: **A** sobre o arquivo ou **X → Instalar jogo** (vários marcados de uma vez). Progresso em bytes, cancelamento com **B**, aviso antes de instalar NCA sem assinatura oficial e resumo no fim. [Guia](docs/INSTALACAO_JOGOS.md).
- Motor de instalação importado do Tinfoil/TinWoo (código MIT de Adubbz, `third_party/tinwoo/`), isolado com exceções em `src/install/`; leitura do microSD reescrita para interromper a instalação em erro de leitura em vez de ignorá-lo. Criptografia (RSA-PSS, AES-XTS/CTR) reescrita sobre libnx e mbedtls.
- Compilado e coberto pelos testes de host; **não testado no Switch**.

## 0.11.0 — 2026-12-20 (fechamento)

- Consolida a linha 0.10.21 + PR #31 (menu X contextual, índice persistente de tamanhos, ordenação de subpastas) como base única de fechamento.
- Confirmação de apagar lista itens e tamanho total; barra de seleção mostra quantidade e tamanho; extração ZIP pré-checa espaço livre e o aviso de senha abre com foco em Cancelar.
- Cópia e extração ZIP sincronizam com o cartão (`fsync` checado) antes de declarar sucesso; buffer de extração de 1 MiB.
- Licença MIT adotada, `THIRD_PARTY_LICENSES.md` criado e README reescrito (estado honesto por recurso; instalação de jogos fora de escopo).
- Integra o fonte 0.10.26 de bancada (recuperado do ChatGPT): progresso de extração, instalação de homebrew `.nro` para o Sphaira e RAR local com senha via UnRAR 7.3.3 condicional (`SFM_WITH_RAR`, habilitado no CI); 7z e aviso pré-download do Drive não fazem parte do aplicativo.
- Google Drive somente em Acesso simplificado (`drive.file` + Google Picker): acesso completo removido, sessão antiga invalidada na abertura com novo login simplificado e nenhum arquivo apagado. R3 alterna o painel ativo entre Google Drive e cartão SD. Avisos técnicos do índice ficam só no log.
- Menu do Drive só com **Conectar**, oferta de liberar arquivos na primeira conexão e **Liberar novos arquivos** no menu; aviso no painel de que arquivos enviados pelo site/app do Drive não aparecem sozinhos; diálogo de arquivo maior que 4 GiB com opção de não mostrar novamente (reativável em Sistema); textos da interface sem jargão; telas de código/conexão/progresso sem piscar e diálogos dentro da tela com texto quebrado em linhas; console sem entrar em descanso durante download, envio, cópia e FTP ativo.
- Binário final homologado e aprovado no Switch Lite do autor em 2026-12-20 (`SwitchFileManager.nro` SHA-256 `6a95f2e371acdb9df746ff642dab4578514fba7c64bc542485006f2e6acd9dcb`; ZIP `8ed178a6d5d32ca4fd116a4c728e4263f46947d810eaec442b8e1d2f3c2c4b93`).

## 0.10.21 — 2026-11-10 (experimental)

- Regularização documental: cinco cenários físicos aprovados por relato do proprietário; [rastreabilidade e limites](docs/validacao-console/v0.10.21.md). Sem alteração funcional ou nova compilação; testes antigos 6/19 suspensos.

- Splash usa exatamente o ícone oficial de 256×256, sem ampliação, nome oficial e indicador inferior baseado na fase real; sem espera artificial ou confirmação normal.
- Migração segura mantém verificações, logs e originais; sucesso não abre modal. Bloqueio de integridade protege configuração e informa o motivo.
- Sessão Drive salva é preparada em thread exclusiva, sem tocar na UI ou abrir painel/login automaticamente; uso local permanece livre. Cancelamento cooperativo e revalidação após intervalo de suspensão.
- Raiz Drive validada e fixada por painel, sem consultar ancestrais ou ampliar escopo OAuth. Entrada/retorno de pasta só publicam estado após listagem válida; B na raiz não pede rede. Erros preservam pasta/seleção/conta; pasta vazia legítima continua válida.
- Testes de regressão com fixtures e servidores locais, dois NROs devkitPro e distribuição experimental. [Implementação e limites](docs/historico/INICIALIZACAO_E_DRIVE_0_10_21.md); [checklist físico mínimo](docs/historico/CHECKLIST_UX_0_10_21.md). Testes antigos 6/19 suspensos; sem merge ou Release.

## 0.10.20 — experimental (08/11/2026)

- Ajuda somente na tela inicial; guia e ajuda contextual aprovados preservados. Menu + com seis entradas, mantendo Sair.
- Modal compacto, centralizado e dimensionado pelo conteúdo; listagem Drive com textos aprovados, atividade discreta e cancelamento somente quando atendido.
- Total conhecido com progresso real; sem Página 1/1 ou mensagem técnica de total desconhecido. Desenho e toque compartilham as áreas dos controles.
- [5/5 verificações da 0.10.19](docs/historico/RESULTADOS_FISICOS_0_10_19.md) registradas, [checklist mínimo](docs/historico/CHECKLIST_UX_0_10_20.md) e TXT em artefato próprio. Testes físicos antigos 6/19 suspensos; sem merge/Release.

## 0.10.19 — experimental (08/11/2026)

- Descrições maiores e com mais contraste; ajuda em categorias/cartões e capítulos paginados.
- Sessão Drive restaurada pelo mesmo caminho nos menus central e rápido, sem OAuth automático em falha e sem reabrir sessão já válida.
- Progresso/carregamento com texto completo e controles contextuais, sem Y iniciar/parar FTP.
- Preservado o [relato físico 0.10.18](docs/historico/RESULTADOS_FISICOS_0_10_18.md); [checklist curto da candidata](docs/historico/CHECKLIST_UX_0_10_19.md), com testes antigos 6/19 suspensos. Sem merge, Release ou instalação.

## 0.10.18 — experimental (08/11/2026)

- Ajuda interna e descrições contextuais, ações do atualizador visíveis desde a primeira página, + com Ajuda/Sair, − com menu rápido e confirmações seguras.
- Analógico direito/esquerdo e direcional com zona morta/repetição e uma direção por leitura.
- Migração por fases e sessão completa na interface; Limpar favoritos transacional sem excluir arquivos reais.
- Transferências separadas e estados de consulta nova/cache/offline/falha explícitos, sem instalação ou canal automático.
- [Relato 0.10.17](docs/historico/RESULTADOS_FISICOS_0_10_17.md) preservado. **6/19 PENDENTES/SUSPENSOS**; somente [checklist UX](docs/historico/CHECKLIST_UX_0_10_18.md) nesta missão. Sem homologação física, merge ou Release.

## 0.10.17 — experimental (08/11/2026)

- Migração preservando dados para raiz canônica única, staging por geração e SHA, pré-checagens e bloqueio em falha.
- Par principal/auxiliar atualizado com journal v2, backups e recuperação após saída do app; FTP protege executáveis em uso e áreas privadas.
- Sessões de log com versão/build/caminho, UTC/offset, duração monotônica, recuperação, mensagens completas e retenção configurável sem excluir evidências.
- Drive classifica checkpoint ausente/órfão/corrompido/E/S; evita duplicação ENOENT e varreduras imediatas redundantes.
- [Detalhes, limitações e checklist curto](docs/historico/ORGANIZACAO_E_LOGS_0_10_17.md). Ainda experimental, sem validação física, merge ou Release.

## 0.10.16 — experimental, correção dirigida de FTP e tamanho

- Preserva o contrato físico da 0.10.15: 16 aprovados, duas falhas, sete não testados; PR #4 intacto.
- STOR só confirma 226 após reabrir, conferir tamanho/SHA-256 do destino e verificar o backup da substituição. Falhas preservam arquivos e registram caminhos/etapas/errno/Result/rename/resposta; comandos de alteração posteriores são rastreados.
- Tamanho local consultado por fstat, zero e desconhecido separados, ordenação numérica/inversão/desempate/foco e diagnóstico de metadados. Pastas continuam por nome, sem varredura recursiva.
- Algoritmo SHA-256 incremental existente compartilhado sem alteração. FTP real com 44.678.682 bytes e falhas simuladas; principais regressões preservadas. [Relatório e limites físicos](docs/historico/CORRECAO_FTP_ORDENACAO_0_10_16.md). Sem merge ou Release.

## 0.10.15 — experimental, estabilização final (07/11/2026)

- Preserva o contrato físico da 0.10.14: 81 aprovados, dez falhas, um bloqueado, quatro não executados e dois dispensados; não reclassifica host como aprovação no console.
- Download usa fstat no descritor aberto; distingue errno/Result, arquivo ausente, tipo, prefixo curto e CRC. Salva registro inicial antes da primeira escrita, recupera backup validado sem alterar a listagem, preserva sufixos não confirmados em geração anterior e diagnostica material órfão.
- B retorna um nível do menu; diálogos medem largura real, paginam UTF-8/opções e mantêm botões alcançáveis. Ordenação conserva foco por chave, seleção avançada também em Organização; Drive passa a fornecer modifiedTime para ordenar por data.
- FTP preserva parcial/backup, verifica flush/fsync/close antes de 226 e bloqueia STOR relativo após CWD recusado. UI separa pasta remota do cliente dos painéis e mantém último resultado técnico.
- Atualizador distingue rede, cache, intervalo, consulta/erro e limite HTTP; tentativa sem resposta não consome intervalo de consulta. Notas integrais paginadas, mensagem explícita quando ausentes.
- Testes de integração do main.cpp real, menus, rede concorrente e falhas de armazenamento; principal e auxiliar devkitPro/libnx. [Resultados e limitações](docs/historico/ESTABILIZACAO_0_10_15.md). Reteste físico pendente; sem Release ou merge.

## 0.10.14 — experimental, Missão 3.6 (07/11/2026)

- **+** Menu global com cinco categorias fixas; X exclusivamente contextual; − Sair com confirmação, cancelamento cooperativo e encerramento normal dos serviços.
- Rodapé físico/tátil compartilhado, seleção preservada ao abrir menus, SD↔Drive em Arquivos e pastas; ZL+Y/ZL+X preservados.
- Sobre diretamente na raiz, sem duplicação em Sistema; removido atalho redundante para configurações do atualizador. Mover remoto deixa de ser oferecido quando não é suportado.
- Ícone do Sobre derivado do JPEG oficial, RGB888 256×256 nativo, blit direto; JPEG NACP e matriz Pix originais preservados. Apoio voluntário abaixo das informações.
- Diagnóstico de cópias mostra SHA-256 somente por leitura; ferramenta de inspeção cobre ocultos e extensão NRO em maiúsculas, sem exclusão automática.
- Novos testes executáveis de atalhos/contexto/toque/saída durante cópia, renderização real em host e fidelidade de ícone/QR. Instalação Android documentada; homologação no Lite pendente.

## 0.10.13 — experimental, Missão 3.3 (06/11/2026)

- Atualizações com canal estável padrão, experimental explícito, consulta em worker, preferências, notas, tamanho/progresso e confirmação de download/instalação.
- Manifesto público oficial por HTTPS, SHA-256 incremental, validação NRO/NACP/build e caminho oficial; nenhum token pessoal embutido.
- Auxiliar separado instala após encerrar o principal, com parcial exclusivo, backup, journal, recuperação e rollback; falhas não autorizam sobrescrever dados desconhecidos.
- Terceira posse de sockets para o atualizador, sem encerrar donos FTP/Drive.
- Workflows manuais de pré-Release e promoção: revisão, proteção real, CI e homologação com commit/hashes exatos; sem publicação automática por CI verde ou reutilização de versão/canal.
- Pacote com dois NROs, notas e checksums; testes de falhas/transação/canais e documentação de confiança/limites. Nenhuma homologação física, merge ou Release nesta missão.

## 0.10.12 — experimental, simultaneidade e recuperação (06/11/2026)

- Matriz física corrigida pelo novo anexo: FTP isolado/antes/depois do Drive aprovados; simultaneidade, retomada e versão exibida reprovadas na 0.10.10. Preservado o trabalho posterior de c78ce35/0.10.11.
- Orçamento de oito sessões BSD, fallback diagnosticado para três somente em erros explícitos de recursos; buffers padrão preservados.
- FTP usa sockets não bloqueantes e espera fora do IPC BSD. Cada worker fecha seus próprios descritores, evitando shutdown pela UI sobre números reutilizados.
- Navegação, envio e download Drive consultam a UI durante espera TCP/TLS; Y inicia/para FTP, B cancela. TLS mantém verificação de certificados. DNS e E/S SD ainda dependem do sistema.
- Encerramento Drive em requisição pendente adia liberação do SSL/sockets até fechar a conexão, preservando a posse FTP. Estado OAuth legado e persistência aprovados preservados.
- Downloads verificam espaço para bytes restantes/margem, aceleram CRC compatível com journals existentes e oferecem reinício seguro com preservação do parcial anterior.
- Testes no mesmo processo sobrepõem navegação/download/upload Drive e até quatro transferências FTP, com barreiras e comparação de conteúdo; regressões de ENOSPC, consentimento e prefixo esparso de 1,2 GiB em arquivo de 2 GiB.
- Identidade/NACP/pacote 0.10.12, instalação pelo Android e novo checklist físico. Sem merge/main/Release; não homologado no Switch Lite.

## 0.10.11 — experimental, Missao 3.2 (06/11/2026)

- Relato inicialmente recebido foi incorporado; o anexo posterior retifica FTP: isolado e sequencial funcionaram, simultaneo falhou. Versao e recuperacao de download falharam. A 3.1 nao esta aprovada para producao.
- FTP usa IP local NIFM/BSD, sem sondagem externa, com diagnosticos de etapa/Result/errno/pthread na tela e threads com retorno verificado.
- Downloads passam a ter area tecnica, checkpoints/CRC, Range/If-Range, revisao remota, backoff limitado, pausa/continuacao/cancelamento e recuperacao explicita apos reinicio.
- Mudanca de versao remota ou Range recusado reinicia em outro parcial; destinos pessoais/concluidos sao preservados. Nenhuma retomada de upload implementada.
- SSL dos downloads usa operacoes nao bloqueantes, com limite de espera sem ignorar erros de certificado.
- Versao/build visiveis no cabecalho e diagnostico de caminho/copias do NRO somente leitura; pacote exige identidade correspondente aos fontes.
- Autenticacao aprovada, dados legados, logo oficial e estrutura preservados. Sem merge/main/Release.

## 0.10.10 — experimental, Missão 3.1 (05/11/2026)

- FTP e Drive compartilham inicialização/encerramento de sockets, com posse idempotente, retry e diagnóstico Result/contexto de applet/memória.
- VERSION autoritativo mesmo com override antigo; NACP conferido por conteúdo, versão visível no menu Ações e caminho em log/manifesto/instruções.
- Menu de contas: Entrar com Google, Manter conectado, Reconectar conta salva, Desconectar conta, Trocar de conta e Esquecer esta conta.
- Troca só publica sessão após persistência/releitura; cancelamento restaura sessão anterior válida e sucesso limpa listagens dos painéis.
- PKCE S256, state e nonce dos formulários; status de conexão e identificação opcional sem segredos nos logs.
- Estado único em drive-account.json com precedência sobre legados preservados. Esquecimento local exige confirmação, identifica cópias e informa resíduos; não revoga no Google.
- Slots descobertos em 64 bits removem o limite artificial de 128 sem expurgo automático.
- Testes ampliados com rede compartilhada, contas fictícias, falhas SD, recuperação, exclusão parcial, PKCE, NACP, duplicados e distribuição sem segredos.
- Causas físicas de FTP/versão ainda exigem confirmação pelo Result/caminho no Switch Lite; sem merge ou Release.

## 0.10.9 — experimental, persistência OAuth (05/11/2026)

- Persistência separada com mkdir verificado, escrita parcial/EINTR, sincronização, fechamento e releitura.
- Substituição compatível com rename sem sobrescrita do libnx; backup, rollback e recuperação preservam arquivos anteriores.
- Login confirmado somente depois de gravar/reler; nova tentativa local do candidato já autorizado.
- Falhas SD identificam etapa/errno; respostas Google e erros de rede são distintos, sem registrar segredos.
- Erros OAuth, inclusive invalid_grant, não removem tokens. Desconexão usa marcador e preserva token/credencial.
- Testes com dados fictícios, falhas de armazenamento, semântica fsdev, renovação e primeiro login.
- A falha com destino existente foi reproduzida no host; a causa exata do relato no Lite e a validação física permanecem pendentes. Sem Release.

## 0.10.8 — base das Missões 1/2 (05/11/2026)

- Fontes separados em aplicação, núcleo, interface, armazenamento, rede, nuvem, arquivos compactados, diagnósticos e segurança.
- miniz e stb_truetype mantidos em `third_party`; ícone em `assets`; materiais antigos preservados em `docs/legacy` e notas em `release-notes`.
- Migrações antes executadas no `make` incorporadas ao código. Preparação idempotente gera somente cabeçalho de versão.
- `VERSION` unifica versão do NACP, pacote e log de inicialização.
- Logs em `sdmc:/switch/Switch File Manager/logs/`, com rotação de aproximadamente 1 MiB, proteção entre threads e retorno de erros.
- Correção de downloads Drive incompletos, HTTP 416 e intervalos de bytes inconsistentes; destino existente preservado.
- Resposta JSON reiniciada ao renovar autorização após HTTP 401, evitando listagem vazia por mistura de respostas.
- Salvamento OAuth em arquivo temporário com substituição somente após gravação bem-sucedida; falhas são informadas. Caminho legado preservado.
- Cópia local cria destino exclusivo; limpeza de cópia falha não apaga destino preexistente. Erros de listagem são propagados nas operações locais.
- Extração ZIP detecta falhas de flush e fechamento; sanitização mantém caracteres UTF-8 completos.
- Testes automatizados no host para arquivos, logs, FTP, API Drive simulada, versão, preparação, estrutura, NRO e distribuição.
- CI para branches e PRs, imagem devkitPro fixada por digest, confiança Git restrita ao workspace e remoção de commits automáticos na `main`.
- Publicação manual separada, com tag existente, correspondência de versão, notas, relatório no console e nova compilação/testes.

### Apresentação e documentação — Missão 2

- README com a marca oficial intacta, introdução, benefícios e catálogo completo de 12 categorias, sem reduzir o aplicativo a poucas funções.
- Guias de funcionalidades, controles, armazenamento, FTP e ZIP; índice de documentação e regras para capturas reais.
- Registro do relato de falha de persistência do login Drive no Switch Lite; causa exata não confirmada e nenhuma correção OAuth nesta missão.
- Validação adicional de links/âncoras/imagens, inventário de menus e preservação do ícone do NRO.
- Relatório da Missão 1 preservado em histórico; resultados novos separados por execução.
- Sem novas funções do aplicativo, sem troca de ícone e sem alteração de versão. Metadados administrativos só são considerados aplicados quando confirmados no GitHub.

Esta versão não foi publicada como Release nesta auditoria e ainda requer validação física.

## 0.10.7 — Release pública anterior

Tag e Release já existentes no início da auditoria. O build aplicava patches Python para ativar diagnósticos e otimizações FTP; os fontes versionados não representavam integralmente o código compilado. A Release contém NRO e SHA-256. Os workflows seguintes compilaram, mas falharam na etapa de persistência Git.

## Notas anteriores

- [v0.10.3](release-notes/CHANGELOG-v0.10.3.md)
- [v0.10.2](release-notes/CHANGELOG-v0.10.2.md)

O histórico Git é a fonte para versões antigas sem notas individuais. Arquivos de atualização anteriores permanecem em `docs/legacy/` e não orientam a compilação atual.
