# Instalação de jogos

microSD desde a 0.12.0 (testado no Switch Lite do autor). Google Drive e links desde a 0.12.1; rede local, cabo USB e HD/pendrive desde a 0.13.0; HD em NTFS e EXT desde a 0.14.0 (ainda sem teste no Switch).

As origens que não são o microSD nem o Drive ficam em **− → Instalar jogos**.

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

1. **− → Instalar jogos → Por link da internet** e digite o endereço.
2. Aceita `http://` e `https://` (inclusive um servidor na rede local, como
   `http://192.168.0.10:8000/jogo.nsp`), links de compartilhamento do Google
   Drive marcados como "Qualquer pessoa com o link" e do Dropbox.
3. O servidor precisa aceitar download por partes (cabeçalho `Range`). O tipo
   do jogo é reconhecido pelo conteúdo, então o link não precisa terminar em
   `.nsp`.

## Pela rede local (celular no mesmo Wi-Fi)

**Com o NS-USBloader Mobile** (Android, F-Droid ou IzzyOnDroid):

1. No Switch: **− → Instalar jogos → Pela rede local (celular) → Receber do
   NS-USBloader Mobile**. A tela mostra o endereço do Switch (ex.:
   `192.168.0.20`).
2. No celular, abra o NS-USBloader Mobile, escolha o modo de rede do
   Tinfoil/Awoo, digite o endereço do Switch, adicione os jogos e envie.
3. No Switch, escolha **Instalar todos** ou um jogo, depois o destino.

O Switch escuta a porta 2000; o celular manda a lista de links (tamanho em
4 bytes big-endian e links separados por quebra de linha) e serve os arquivos
por HTTP com suporte a partes. No fim, o Switch manda 1 byte de confirmação.

**Com um app de servidor de arquivos no celular** (qualquer um que mostre uma
página com a lista de arquivos e aceite download por partes):

1. Ligue o servidor no celular apontando para a pasta dos jogos e anote o
   endereço (ex.: `192.168.0.5:8080`).
2. No Switch: **Pela rede local (celular) → Abrir pasta de um servidor no
   celular** e digite o endereço. Sem `http://`, o app usa conexão comum (sem
   cadeado), como esses apps esperam.
3. Escolha um jogo ou **Instalar todos**.

## Pelo cabo USB (celular)

1. Ligue o Switch ao celular com um cabo USB-C para USB-C ou com o cabo do
   Switch e um adaptador OTG.
2. No Switch: **− → Instalar jogos → Pelo cabo USB (celular)**.
3. No NS-USBloader Mobile, escolha o modo USB do Tinfoil/Awoo, adicione os
   jogos e envie. O Android pode pedir permissão para o app usar o USB.
4. No Switch, escolha **Instalar todos** ou um jogo e o destino.

O protocolo não informa o tamanho do jogo: a barra mostra os bytes recebidos.
Cancelar no meio deixa o celular esperando; feche o envio no app do celular.

## De HD ou pendrive (USB)

1. Ligue a unidade na porta USB-C do Switch (adaptador OTG se o conector for
   USB-A). HDs de 2,5" sem fonte própria podem precisar de um hub com energia.
2. **− → Instalar jogos → De HD ou pendrive (USB)**.
3. Navegue pelas pastas e escolha um jogo ou **Instalar todos os jogos desta
   pasta**.

Lê **FAT32, exFAT, NTFS e EXT2/EXT3/EXT4**. NTFS e EXT são só leitura: dá
para instalar e copiar do HD para o cartão, mas não gravar no HD. O leitor de
NTFS e EXT é código próprio do app (`src/storage/rofs/`, MIT), sem a parte GPL
da libusbhsfs, para conviver com a UnRAR. Arquivos comprimidos ou
criptografados pelo Windows não são lidos (desative a compressão da pasta no
Windows). O journal do EXT3/EXT4 não é reaplicado: se o disco foi desligado sem
desmontar, ligue-o antes num Linux.

## Fila de instalação

- No microSD ou no Google Drive: marque os jogos e use **X → Pôr na fila de
  instalação**. No HD ou pendrive, escolha **Pôr na fila** ao tocar no jogo.
- **− → Instalar jogos → Fila de instalação** mostra a fila, tira itens e
  instala tudo. O destino é escolhido uma vez para a fila inteira.
- Qualquer instalação de vários jogos segue a ordem: jogos, depois
  atualizações, depois DLCs. Os que falharem continuam na fila.
- A fila vive enquanto o app estiver aberto. Jogos do HD fazem o app pedir a
  unidade de novo, se ela não estiver ligada.

## Atualizações e DLCs

**− → Instalar jogos → Atualizações e DLCs da pasta atual** (pasta do painel
ativo) ou a mesma opção dentro do HD lê os jogos da pasta e de até duas
subpastas e compara com o que está instalado no console:

- o ID vem do nome (`[0100ABCD12340800]`) ou do ticket dentro do NSP/NSZ; a
  versão vem do nome (`[v393216]`);
- atualização com versão igual ou menor que a instalada aparece como já
  instalada; sem versão no nome, ela entra como possível novidade;
- opções: instalar só atualizações e DLCs dos jogos instalados, instalar tudo
  o que falta (inclusive jogos) ou pôr tudo na fila.

XCI e XCZ sem o ID no nome aparecem como "sem identificação".

## Pelo navegador do celular (sem outro app)

**− → Instalar jogos → Pelo navegador do celular** mostra um endereço como
`http://192.168.0.10:8080/abcd1234/` (na 0.17.0 o endereço termina com um código e aparece também como QR Code). No celular, no mesmo Wi-Fi, abra esse endereço no
navegador, toque em **Escolher jogos**, depois em **Enviar**, e mantenha a tela
ligada até terminar. Cada jogo vai para `switch/SwitchFileManager/recebidos`
(nome repetido ganha " (2)"). Aperte **B** no Switch para parar de receber; o
app oferece instalar e apagar os recebidos que instalarem.

- Só aceita NSP, NSZ, XCI e XCZ, sem pastas no nome; recusa quando falta espaço.
- Envio cortado é descartado (fica só como `.sfm-part` até terminar).
- Sem senha, mas na 0.17.0 só aceita quem usa o endereço com o código. Use só em rede de casa.

## Conferir antes de instalar

Ao abrir um jogo do microSD ou do HD: **Conferir e instalar** ou **Só conferir
o arquivo**. Para conferir sempre: **+ → Configurações → Sistema → Conferir jogos antes de
instalar**. O app calcula o SHA-256 de cada NCA e compara com o ID que está no
nome dele (é assim que a Nintendo nomeia os conteúdos), então não precisa de
chaves. Arquivo cortado (download incompleto) ou corrompido é apontado e não é
instalado. Em NSZ/XCZ, as partes comprimidas (NCZ) só têm a estrutura conferida.

## Jogos instalados

**− → Instalar jogos → Jogos instalados**: nome, versão do jogo e da
atualização, DLCs, tamanho no cartão e na memória do console.

- **Desinstalar**: apaga jogo, atualizações e DLCs, só depois da confirmação.
- **Mover para o cartão / para a memória do console**: cada parte é copiada e
  conferida pelo SHA-256; o registro do jogo só muda depois que tudo confere, e
  a origem só é apagada no fim. Se algo falhar antes, o jogo fica onde estava.
- **Backup e restauração dos saves** do jogo.

## Saves

**− → Instalar jogos → Saves: backup e restauração** (ou pela tela do jogo):

- backup no cartão em `switch/SwitchFileManager/saves/<Jogo> [ID]/<Usuário>/<data>/`;
- backup no cartão e no Google Drive (ZIP na pasta "Saves do Switch" do app;
  só nas builds oficiais, que têm o Drive ligado);
- restaurar do cartão ou do Drive: pede confirmação, faz antes um backup
  automático do save atual e grava arquivo por arquivo, confirmando cada um no
  console. Feche o jogo antes de restaurar.

## Arquivos divididos

Jogos acima de 4 GiB no microSD FAT32 costumam vir como pasta com o bit de
arquivo (partes `00`, `01`...). O Switch lê essa pasta como um arquivo só, e
o app instala normalmente, como o TinWoo.

## Queda de internet e arquivos grandes

- **Instalação direta** (link ou Drive): se a conexão cair, o app espera e tenta
  de novo 8 vezes (5 a 30 s entre elas, cerca de 3 minutos; **B** cancela) e
  continua do mesmo byte. Se o app for fechado, a instalação precisa recomeçar.
- **Só baixar para o microSD** (− → Instalar jogos → Por link da internet → Só baixar): o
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

- Rede local foi testada só em simulação no computador; cabo USB e HD foram
  só compilados. Nenhum dos três foi testado no Switch.
- Leitura de NTFS e EXT testada só com imagens de disco no computador.
- Envio pelo navegador, conferência de NSP/XCI e cópia de saves testados só em
  simulação no computador; saves do console, desinstalar e mover jogos foram
  só compilados.
- Mover jogos usa cópia própria do app (o atalho do sistema para mover só
  existe até o firmware 9.2.0).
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
  por intervalos. `src/install/install_link.cpp`: normalização dos links e
  leitura de páginas de listagem.
- `src/install/net_install.cpp`: protocolo de rede do Tinfoil (porta 2000).
- `src/install/usb_install.cpp`: protocolo USB do Tinfoil sobre
  `third_party/usbcomms` (ISC do libnx).
- `src/install/usb_drive.cpp`: HD/pendrive com `third_party/libusbhsfs` (ISC).
- `src/network/web_install.cpp`: página e recebimento pelo navegador (porta 8080).
- `src/install/package_verify.cpp`: conferência de PFS0/HFS0 e SHA-256 dos NCAs.
- `src/install/title_manage.cpp`: tamanho, desinstalar e mover (ns + ncm).
- `src/install/save_backup.cpp` e `src/install/save_data.cpp`: cópia de saves e
  acesso aos saves do console (fs + acc).
- `src/storage/rofs/`: leitores só leitura de EXT2/3/4 e NTFS (MIT) e o
  devoptab `umsN:` ligado à libusbhsfs por `SFM_ROFS`. Testes com imagens em
  `tests/fixtures/rofs` (geradas por `scripts/make_rofs_fixtures.sh`).
- `src/install/title_info.cpp`: ID/versão pelo nome e pelo ticket, ordem da
  fila. `src/install/installed_titles.cpp`: jogos instalados (serviço `ns`).
- `src/storage/space_cleanup.cpp`: Liberar espaço. `include/ui/theme.h` e
  `src/ui/install_sound.cpp`: temas e som de fim de instalação.
