# Instalação de jogos

microSD desde a 0.12.0 (testado no Switch Lite do autor). Google Drive e links desde a 0.12.1 (ainda sem teste no Switch).

## Como usar

1. Copie o jogo (`.nsp`, `.nsz`, `.xci` ou `.xcz`) para qualquer pasta do microSD.
2. No Switch File Manager, abra a pasta e aperte **A** sobre o arquivo.
   Para vários jogos, marque-os e use **X → Instalar jogos**.
3. Escolha **Cartão microSD** ou **Memória do console**.
4. Aguarde a barra chegar ao fim. **B** cancela.
5. O jogo aparece no menu inicial do Switch.

O arquivo de origem continua no microSD; apague-o depois, se quiser.

## Do Google Drive

1. Abra o Drive em um painel (R3 ou − → Google Drive).
2. Aperte **A** sobre o jogo (ou marque vários e use **X → Instalar jogos**).
3. Escolha o destino. O jogo é baixado e instalado ao mesmo tempo: não ocupa
   espaço extra no microSD. Só aparecem arquivos liberados pelo Acesso
   simplificado (pasta do app ou "Liberar novos arquivos").

## Por link

1. **− → Instalar jogo por link** e digite o endereço.
2. Aceita `http://` e `https://` (inclusive um servidor na rede local, como
   `http://192.168.0.10:8000/jogo.nsp`), links de compartilhamento do Google
   Drive marcados como "Qualquer pessoa com o link" e do Dropbox.
3. O servidor precisa aceitar download por partes (cabeçalho `Range`). O tipo
   do jogo é reconhecido pelo conteúdo, então o link não precisa terminar em
   `.nsp`.

## Queda de internet e arquivos grandes

- **Instalação direta** (link ou Drive): se a conexão cair, o app espera e tenta
  de novo 8 vezes (5 a 30 s entre elas, cerca de 3 minutos; **B** cancela) e
  continua do mesmo byte. Se o app for fechado, a instalação precisa recomeçar.
- **Só baixar para o microSD** (− → Instalar jogo por link → Só baixar): o
  arquivo fica como `<nome>.sfm-part`, com o registro `<nome>.sfm-link` (link e
  tamanho). Usar o mesmo link na mesma pasta oferece **Continuar de onde parou**,
  mesmo depois de fechar o app ou desligar o console; o último 1 MiB é baixado de
  novo por segurança. Ao terminar, o parcial vira o arquivo final.
- Acima de 4 GiB, downloads por link e do Google Drive são criados como
  **arquivo de concatenação** (pasta com o bit de arquivo e partes de até
  4 GiB), que o Switch e os apps leem como um arquivo só, também em FAT32.
  Cópias locais e extração ZIP continuam com o aviso de 4 GiB.

## Segurança

- Cada NCA tem o cabeçalho conferido contra a assinatura oficial da Nintendo.
  Se não conferir, o app pergunta antes de instalar (padrão: Cancelar).
- Tickets temporários são convertidos em permanentes e a exigência de versão
  mínima do sistema é ignorada, como no TinWoo.
- Cancelar no meio pode deixar o jogo incompleto: instale de novo para corrigir.
- Erros de leitura do microSD interrompem a instalação (no TinWoo eram ignorados).

## Limites desta etapa

- Rede local a partir do celular (sem digitar link), HD externo e cabo USB são
  as próximas etapas.
- Arquivo grande do Google Drive por link: o app segue a página de aviso de
  vírus do Google uma vez (formulário `download-form`). Se o Google mudar essa
  página, use o painel do Drive no app, que não passa pelo aviso.
- O Google Drive limita quantas vezes por dia um arquivo público pode ser
  baixado; o app mostra a mensagem do limite. Não há limite de 4 GiB: o jogo é
  gravado direto na área de jogos do console.

## Implementação

- `third_party/tinwoo/`: motor do Tinfoil/TinWoo (MIT, Adubbz), alterado só
  para trocar interface, tema, som e configuração por `include/install_compat/sfm_install_hooks.hpp`.
- `src/install/game_install.cpp`: único arquivo do app que usa exceções; inicia
  os serviços `ncm`, `ns`, `es` e `spl` só durante a instalação e devolve um
  resultado simples para `src/app/main.cpp`.
- `src/install/sdmc_package.cpp` e `src/install/install_crypto.cpp`: leitura do
  microSD e criptografia escritas para o SFM.
- `src/install/remote_package.cpp`: NSP/XCI de origem remota; exceções do motor
  são guardadas dentro do callback e relançadas fora do código sem exceções.
- `src/install/http_source.cpp` (libcurl) e `gd::readMediaRange` (Drive): leitura
  por intervalos. `src/install/install_link.cpp`: normalização dos links.
