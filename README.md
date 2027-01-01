<p align="center">
  <img src="assets/icon.jpg" width="192" height="192" alt="Logotipo oficial do Switch File Manager: moldura vermelha e azul, console ao centro e pasta amarela">
</p>

<h1 align="center">Switch File Manager</h1>

<p align="center">
  <strong>Gerenciador de arquivos e instalador de jogos para Nintendo Switch, em português.</strong><br>
  Tela Início com botões grandes, Meus arquivos numa tela só (duas listas lado a lado como opção)
  para organizar o microSD, Google Drive, FTP, ZIP e RAR, e
  instalação de jogos de qualquer origem: microSD, Drive, link, celular
  (Wi-Fi, navegador ou cabo) e HD. Tudo no console, sem PC.
</p>

<p align="center">
  Canal estável: v0.16.0 · Versão de teste: v0.18.0 (torrente P2P + loja de jogos + polimento) ·
  <a href="https://github.com/TemudjinBR/switch-file-manager/releases">Downloads</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="docs/README.md">Documentação</a> ·
  <a href="LICENSE">Licença MIT</a>
</p>

> ⚠️ **Use por sua conta e risco e mantenha backup do cartão.** Apagar,
> mover, desinstalar e restaurar saves são operações reais. O projeto é
> homebrew, sem qualquer vínculo com a Nintendo.

## Instalação

Requisitos: Nintendo Switch desbloqueado com Atmosphère e um launcher de
homebrew (Homebrew Menu, Sphaira ou equivalente).

1. Baixe `SwitchFileManager-v0.16.0.zip` na página de
   [Releases](https://github.com/TemudjinBR/switch-file-manager/releases)
   e confira o SHA-256 publicado nas notas da versão.
2. Extraia o ZIP na raiz do microSD. Ficam
   `sdmc:/switch/SwitchFileManager/SwitchFileManager.nro` e, na mesma pasta,
   `SfmUpdateHelper.nro` (usado pela atualização dentro do app; não abra ele
   direto).
3. Abra o **Switch File Manager** pelo launcher de homebrew.

Quem já tem o app pode atualizar em **+ → Sistema → Atualizações** (na 0.17.0: **+ → Configurações → Sistema, atualizações e diagnósticos → Atualizações**).
Configurações, favoritos, logs e downloads ficam em
`sdmc:/switch/SwitchFileManager/` e são preservados.

## O que o app faz

**Arquivos**

- Tela Início (−) com botões grandes; Meus arquivos numa tela só, com copiar e colar (duas listas lado a lado como opção em Configurações), microSD e/ou Google Drive, botões e toque.
- Adicionar arquivos pelo celular (QR Code, sem instalar nada), Google Drive, link ou FTP (0.17.0).
- Download por torrente (0.18.0): links magnet ou arquivo `.torrent` do cartão — P2P com trackers HTTP/UDP, verificação SHA-1 peça a peça e sugestão de instalação para jogos.
- Loja de jogos (0.18.0): catálogo de jogos em **grade de capas** (separado por categoria: Todos, Jogos, Mods, Ports, Homebrew) para baixar por torrente e instalar — busca por nome, filtros (gênero/formato/idioma/ano mínimo/tamanho máximo), ordenação, favoritos e verificação de atualização; índice leve em cache + capas baixadas sob demanda por jogo (catálogo de 22 MB não é reparseado a cada abertura).
- Copiar, mover, renomear, apagar e criar pastas, em lote, com progresso e cancelamento.
- Busca, ordenação, favoritos, histórico e fila de transferências.
- Compactar e extrair ZIP; extrair RAR, com e sem senha e em várias partes.
- Liberar espaço: maiores arquivos e pastas e restos de instalação.
- Abrir e instalar homebrew `.nro`.

**Jogos** ([guia](docs/INSTALACAO_JOGOS.md))

- Instalar `.nsp`, `.nsz`, `.xci` e `.xcz` no cartão ou na memória do console, a partir de:
  microSD, Google Drive, link da internet, rede local (NS-USBloader Mobile ou
  pasta de servidor), navegador do celular (sem outro app), cabo USB e HD ou
  pendrive (FAT32, exFAT; NTFS e EXT2/3/4 só leitura).
- Conferir o arquivo antes de instalar, fila de instalação (jogo → atualização → DLC)
  e atualizações e DLCs que faltam aos jogos instalados.
- Jogos instalados: versão, tamanho, desinstalar e mover entre cartão e console.
- Backup e restauração de saves no cartão e no Google Drive.

**Rede e aparência**

- Google Drive em Acesso simplificado, FTP na rede local.
- Atualização pelo próprio app.
- 10 temas de cores, 3 idiomas (inglês e espanhol parciais) e som ao terminar a instalação (0.17.0; a 0.16.0 tem 5 temas).
- Polimento da interface (0.18.0, inspirado no TorrentShopNX): sparkline de velocidade no painel de progresso, badges de conta nos cartões do Início (clientes FTP, fila de transferências) e halo de foco no cartão selecionado.

**Não suportados:** 7z e ZIP com senha.

## Estado dos testes

| O que | Estado |
| --- | --- |
| Arquivos, Google Drive, FTP, ZIP, RAR com senha, homebrew | Testado no Switch Lite do autor (0.11.0) |
| Instalar jogo do microSD | Testado no Switch Lite do autor (0.12.0) |
| Rede local, link da internet, navegador do celular, leitura de NTFS/EXT, RAR em partes, conferência de jogos, cópia de saves | Testado em simulação no computador; ainda não testado no Switch |
| Google Drive como origem de instalação, cabo USB, HD real pela porta USB, saves do console, desinstalar e mover jogos, fila, temas e som | Só compilado; ainda não testado no Switch |

Os testes automáticos (mais de 500) rodam no GitHub a cada envio.

## Controles

| Botão | Ação |
| --- | --- |
| A / B | Abrir item / voltar uma pasta (ou cancelar) |
| Y | Marcar/desmarcar item |
| X | Ações do item/seleção e da pasta (um menu só) |
| ZL + Y / ZL + X | Opções de seleção / propriedades |
| L / R | Alternar o painel ativo |
| R3 | Alternar o painel ativo entre Google Drive e cartão SD |
| ZL / ZR | Página acima / abaixo |
| + | Menu principal (Painel atual, Transferências, Organização, Configurações, Sobre, Sair) |
| − | Tela Início (na 0.16.0: Conexões) |
| Toque | Selecionar, abrir, rolar listas e acionar menus |

Mapa completo em [docs/CONTROLES.md](docs/CONTROLES.md).

## Google Drive

O Drive funciona **somente pelo Acesso simplificado** (só pasta do app +
arquivos escolhidos), com a permissão mínima `drive.file` e a credencial
do projeto embutida no aplicativo — sem criar projeto no Google Cloud,
sem baixar JSON e sem credencial própria:

1. No Switch, abra **− → Google Drive → Conectar**. O
   aplicativo mostra um **endereço e um código**; no celular, abra o
   endereço (ex.: `google.com/device`), digite o código e autorize na
   tela oficial do Google (a senha nunca é digitada no aplicativo).
2. O painel abre a **pasta própria do aplicativo** ("Switch File
   Manager") no seu Drive: o que você enviar do console fica nela e
   pode ser baixado de volta depois.
3. Para baixar arquivos que já estão no seu Drive, use **Liberar
   novos arquivos**: no celular, você escolhe os arquivos na
   tela oficial do Google (Google Picker) e eles aparecem no painel
   para baixar. Só os arquivos escolhidos ficam acessíveis; arquivos
   colocados manualmente na pasta pelo site do Drive não aparecem, por
   desenho do Google, e o aplicativo não navega o resto do seu Drive.

Com o Drive conectado, **R3 alterna o painel ativo entre Google Drive
e cartão SD**. A autorização fica guardada apenas no seu cartão, em
`switch/SwitchFileManager/config/`; nunca compartilhe tokens nem a URL
de retorno do Picker.

> **Transparência sobre a credencial embutida e a cota:** o Acesso
> simplificado usa uma credencial OAuth do projeto, embutida no binário
> publicado. Como em qualquer aplicativo distribuído para aparelhos,
> essa credencial pode ser extraída do binário e deve ser tratada como
> identificador público; ela **não** dá acesso à conta de ninguém —
> cada pessoa autoriza a própria conta, e o token fica só no cartão
> dela. O uso de todos os usuários conta para a **cota da API do
> projeto do autor**: se a cota estourar ou a credencial for revogada
> pelo Google, o acesso ao Drive pode parar de funcionar. As funções
> locais (microSD, FTP, ZIP/RAR) não dependem dessa credencial.

Passo a passo detalhado, segurança e solução de erros em
[docs/GOOGLE_DRIVE.md](docs/GOOGLE_DRIVE.md).

## FTP

Em **− → Computador (FTP)** o aplicativo mostra o endereço `IP:2121` para conectar de
qualquer cliente FTP da rede local. O acesso é **anônimo, sem senha e sem
TLS, com leitura e escrita no cartão inteiro**: ative somente em Wi-Fi
confiável e desative ao terminar. Detalhes em [docs/FTP.md](docs/FTP.md).

## Limitações conhecidas

- Arquivo único acima de 4 GiB pede confirmação: seguro em exFAT, pode
  falhar em FAT32. Downloads e instalações de jogos grandes já são
  gravados do jeito que o FAT32 aceita.
- ZIP com senha: itens protegidos são ignorados com aviso. 7z não é suportado.
- HD ou pendrive em NTFS e EXT: só leitura; arquivos comprimidos ou
  criptografados pelo Windows não são lidos.
- Retomada de download do Drive acima de 2 GiB não é garantida.
- A fila de transferências e a fila de instalação somem ao fechar o app.
- Arquivos nativos do Google (Docs, Planilhas) não podem ser baixados.
- O FTP não tem senha; o envio pelo celular usa um código no endereço (0.17.0). Use só em rede de casa.
- Histórico: a mensagem "Falha ao salvar login no cartão SD." foi um relato
  da 0.10.8, já corrigido ([detalhes](docs/PROBLEMAS_CONHECIDOS.md)).

## Compilar

Requer [devkitPro](https://devkitpro.org/) com libnx (ou o ambiente de CI do
repositório):

```bash
python3 tests/run.py   # suíte de testes no host
bash scripts/build.sh  # compila o .nro e valida o pacote
```

Estrutura: `src/` (aplicação, UI, armazenamento, rede, nuvem, arquivos
compactados e instalação de jogos), `include/`, `third_party/`, `scripts/`,
`tests/` e `docs/`. A versão vive em
`VERSION` e alimenta os metadados do `.nro`.

## Reportar problemas

Abra uma [issue](https://github.com/TemudjinBR/switch-file-manager/issues)
com: versão do aplicativo, modelo do console, formato do cartão
(FAT32/exFAT), passos para reproduzir e o que aconteceu. **Nunca** anexe
credenciais, tokens ou códigos OAuth.

## Apoie o projeto

O aplicativo é gratuito e de código aberto. Se ele é útil para você, uma
contribuição voluntária via Pix:

<p align="center">
  <img src="assets/pix_doacoes.svg" width="260" height="260" alt="QR Code Pix estático para contribuição voluntária ao Switch File Manager">
</p>

<p align="center">
  Beneficiário: Flavio Hessnauer Filho · confira os dados antes de confirmar no seu banco.
</p>

## Privacidade

O aplicativo roda localmente no console, sem servidor do autor, sem
coleta de dados e sem analytics. Detalhes em
[PRIVACY.md](PRIVACY.md).

## Licença e créditos

Código próprio sob licença [MIT](LICENSE) © 2026 Flávio (TemudjinBR).
Bibliotecas de terceiros e suas licenças em
[THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md): miniz (domínio
público/Unlicense), stb_truetype (MIT/domínio público), libnx (ISC), motor
de instalação do Tinfoil/TinWoo (MIT), libusbhsfs com FatFs (ISC) e
libcurl, com devkitPro/devkitA64 como ferramentas de build. A extração RAR usa a
biblioteca UnRAR da RARLAB, sob licença própria (não é MIT); ela só entra
nos builds oficiais do CI, que baixam o código-fonte da RARLAB — nenhum
código-fonte da UnRAR é redistribuído neste repositório.
