<p align="center">
  <img src="assets/icon.jpg" width="192" height="192" alt="Logotipo oficial do Switch File Manager: moldura vermelha e azul, console ao centro e pasta amarela">
</p>

<h1 align="center">Switch File Manager</h1>

<p align="center">
  <strong>Gerenciador de arquivos homebrew para Nintendo Switch, em português.</strong><br>
  Dois painéis lado a lado para organizar o microSD, baixar do Google Drive,
  transferir por FTP, compactar/extrair ZIP e extrair RAR — com Google
  Drive só em Acesso simplificado (login por código no celular, sem
  criar projeto). Tudo no console, sem PC.
</p>

<p align="center">
  Versão atual: <strong>0.16.0</strong> (experimental; a 0.11.0 é a homologada no Switch Lite) ·
  <a href="https://github.com/TemudjinBR/switch-file-manager/releases">Downloads</a> ·
  <a href="CHANGELOG.md">Changelog</a> ·
  <a href="docs/README.md">Documentação</a> ·
  <a href="LICENSE">Licença MIT</a>
</p>

> ⚠️ **Use por sua conta e risco e mantenha backup do cartão.** Operações de
> apagar, mover e sobrescrever são reais. O projeto é homebrew, sem qualquer
> vínculo com a Nintendo.

## Instalação

Requisitos: Nintendo Switch desbloqueado com Atmosphère e um launcher de
homebrew (Homebrew Menu, Sphaira ou equivalente).

1. Baixe o ZIP de distribuição na página de
   [Releases](https://github.com/TemudjinBR/switch-file-manager/releases)
   e confira o SHA-256 antes de instalar:
   - `SwitchFileManager-v0.11.0.zip`: `8ed178a6d5d32ca4fd116a4c728e4263f46947d810eaec442b8e1d2f3c2c4b93`
   - `SwitchFileManager.nro` (dentro do ZIP): `6a95f2e371acdb9df746ff642dab4578514fba7c64bc542485006f2e6acd9dcb`

   O ZIP já traz os dois executáveis e as licenças (`LICENSE` e
   `THIRD_PARTY_LICENSES.md`).
2. Extraia o ZIP na raiz do microSD: ficam
   `sdmc:/switch/SwitchFileManager/SwitchFileManager.nro` e, na mesma
   pasta, `SfmUpdateHelper.nro` (auxiliar da atualização pelo próprio
   app — não abra ele direto, quem chama é o aplicativo). Se preferir
   baixar os `.nro` avulsos, copie os **dois** para essa mesma pasta.
3. Abra o **Switch File Manager** pelo seu launcher de homebrew.

Configurações, favoritos, logs e downloads ficam em
`sdmc:/switch/SwitchFileManager/` e são preservados entre atualizações.

## Funcionalidades

**Resumo honesto:** ✅ ZIP sem senha (compactar e extrair) · ✅ RAR com e
sem senha · ❌ ZIP com senha (itens ignorados com aviso) · ❌ 7z ·
✅ instalação de jogos `.nsp`/`.nsz`/`.xci`/`.xcz` do microSD (testada no Switch), do Google Drive, por link, pela rede local, pelo cabo USB e de HD/pendrive FAT32, exFAT, NTFS ou EXT4 (esses ainda não testado no Switch).

| Recurso | Estado |
| --- | --- |
| Dois painéis (microSD e/ou Google Drive), navegação por botões e toque | Funcional |
| Copiar, mover, renomear, apagar, criar pastas, seleção múltipla em lote | Funcional, com progresso e cancelamento |
| Busca por nome, ordenação, favoritos, histórico, índice persistente de tamanhos | Funcional |
| Fila local de transferências (até 20 tarefas, só microSD) | Funcional; não persiste ao fechar o app |
| Google Drive (só Acesso simplificado, `drive.file` + Google Picker): pasta do aplicativo e arquivos escolhidos, baixar com retomada e progresso, enviar, renomear, lixeira | Funcional; depende da cota da credencial embutida (ver abaixo) |
| FTP na rede local (porta 2121, anônimo, sem TLS) | Funcional; use só em rede confiável |
| Compactar e extrair ZIP, com inspeção prévia (itens, tamanho, senha) | Funcional; itens com senha são ignorados, sem extração com senha |
| Abrir outros homebrew `.nro` pelo gerenciador | Funcional, quando o launcher oferece o mecanismo |
| Instalar homebrew `.nro` do microSD para o Sphaira (`/switch/<nome>/`) | Funcional, sem sobrescrever; cópia verificada byte a byte |
| Extrair RAR local (inclusive com senha ASCII e em várias partes) | Funcional nos builds com UnRAR (CI oficial); várias partes desde a 0.14.0 (ainda não testado no Switch); sem links |
| Progresso de extração (bytes, %, tempo restante, verificação) | Funcional |
| Atualização pelo próprio app (canais estável/experimental) | Implementado; canal estável é o padrão, experimental é opcional |
| Fila de instalação (jogo → atualização → DLC), atualizações e DLCs que faltam aos jogos instalados | Implementado na 0.15.0, **ainda não testado no Switch** |
| Liberar espaço: maiores arquivos/pastas e restos de instalação (apaga só com confirmação) | Implementado na 0.15.0, **ainda não testado no Switch** |
| Temas de cores e som ao terminar a instalação | Implementado na 0.15.0, **ainda não testado no Switch** |
| Instalar pelo navegador do celular (sem outro app) | Implementado na 0.16.0, **ainda não testado no Switch** |
| Backup e restauração de saves (cartão e Google Drive) | Implementado na 0.16.0, **ainda não testado no Switch** |
| Jogos instalados: versão, tamanho, desinstalar (com confirmação) e mover entre cartão e console | Implementado na 0.16.0, **ainda não testado no Switch** |
| Conferir NSP/NSZ/XCI/XCZ antes de instalar (SHA-256 de cada NCA) | Implementado na 0.16.0, **ainda não testado no Switch** |
| 7z e outros formatos compactados | **Não suportados** |
| Instalar jogos `.nsp`, `.nsz`, `.xci` e `.xcz` do microSD, do Google Drive, por link, pela rede local, pelo cabo USB ou de HD/pendrive (FAT32/exFAT; NTFS e EXT2/3/4 só leitura) no cartão ou na memória do console, com conferência da assinatura dos NCAs ([guia](docs/INSTALACAO_JOGOS.md)) | microSD: funcional (testado no Switch Lite do autor na 0.12.0). Google Drive e links: 0.12.1. Rede local, cabo USB e HD/pendrive: 0.13.0; NTFS/EXT: 0.14.0. Esses **ainda não foram testados no Switch** |

## Controles

| Botão | Ação |
| --- | --- |
| A / B | Abrir item / voltar uma pasta (ou cancelar) |
| Y | Marcar/desmarcar item |
| X | Ações do item/seleção e da pasta (um menu só) |
| ZL + Y / ZL + X | Opções de seleção / propriedades |
| L / R | Alternar o painel ativo ([L]/[R] no cabeçalho dos painéis) |
| R3 | Alternar o painel ativo entre Google Drive e cartão SD |
| ZL / ZR | Página acima / abaixo |
| + | Menu global (Painel atual, Transferências, Organização, Sistema, Sobre, Sair) |
| − | Conexões (Google Drive, FTP, Instalar jogos; sair fica no +) |
| Toque | Selecionar, abrir, rolar listas e acionar menus |

O mapa completo está em [docs/CONTROLES.md](docs/CONTROLES.md) e no guia
interno do aplicativo ("Ajuda e atalhos" na tela inicial).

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
e cartão SD**, sem abrir menu. O painel do Drive avisa que arquivos
enviados pelo site ou app do Drive não aparecem sozinhos: é preciso
liberá-los em **Liberar novos arquivos**. Na primeira conexão o
aplicativo oferece liberar arquivos; depois, a opção fica no menu de
conexão. Durante download, envio, cópia e com o FTP ativo, o console
não entra em descanso; as telas de código, conexão e progresso
redesenham só quando o conteúdo muda, sem piscar, e os diálogos cabem
na tela com o texto quebrado em linhas. A autorização fica guardada apenas no
seu cartão, em `switch/SwitchFileManager/config/`; nunca compartilhe
tokens nem a URL de retorno do Picker.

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

> **Migração:** o antigo acesso completo foi removido. Se você o usava,
> a sessão antiga é invalidada ao atualizar e o aplicativo pede um
> novo login pelo Acesso simplificado. **Nenhum arquivo é apagado**
> nessa migração — nem os do seu Drive, nem os do microSD.

Passo a passo detalhado, segurança e solução de erros em
[docs/GOOGLE_DRIVE.md](docs/GOOGLE_DRIVE.md).

## FTP

Em **− → FTP** o aplicativo mostra o endereço `IP:2121` para conectar de
qualquer cliente FTP da rede local. O acesso é **anônimo, sem senha e sem
TLS, com leitura e escrita no cartão inteiro**: ative somente em Wi-Fi
confiável e desative ao terminar. Detalhes em [docs/FTP.md](docs/FTP.md).

## Limitações conhecidas

- Recomenda-se cartão em **FAT32**: exFAT e ZIP64 não foram homologados
  neste aplicativo. Arquivo único acima de 4 GiB pede confirmação: seguro em exFAT, pode
  falhar ou corromper em FAT32. Dá para desativar o aviso (reative em
  Sistema); o registro no log continua sempre.
- ZIP com senha: os itens protegidos são detectados e ignorados com aviso;
  não há extração ZIP com senha. RAR com senha é suportado (senha ASCII,
  sem links/redirecionamentos; RAR em várias partes desde a 0.14.0, abrindo a primeira parte); 7z não é suportado.
- Não há aviso de senha **antes de baixar** do Google Drive; a proteção é
  detectada ao abrir o arquivo já no cartão.
- Arquivos nativos do Google (Docs, Planilhas) não podem ser baixados.
- **Retomada de download interrompido de arquivos grandes (acima de
  2 GiB) não é garantida** nesta versão: se a conexão cair no meio de um
  arquivo desse tamanho, pode ser necessário baixar do zero.
- A fila de transferências é só em memória e some ao fechar o aplicativo.
- Avisos técnicos do índice persistente de tamanhos ficam **só no log**
  (`switch/SwitchFileManager/logs/sfm.log`), sem aparecer como avisos
  na tela; ao investigar o índice, consulte o log.
- A 0.11.0 foi homologada e aprovada no Switch Lite do autor antes da
  publicação; mesmo assim, mantenha backup do cartão.
- Histórico: a mensagem "Falha ao salvar login no cartão SD." foi um relato
  da 0.10.8; a persistência do login foi corrigida e aprovada depois
  ([detalhes](docs/PROBLEMAS_CONHECIDOS.md)).

## Compilar

Requer [devkitPro](https://devkitpro.org/) com libnx (ou o ambiente de CI do
repositório):

```bash
python3 tests/run.py   # suíte de testes no host
bash scripts/build.sh  # compila o .nro e valida o pacote
```

Estrutura: `src/` (aplicação, UI, armazenamento, rede, nuvem, ZIP),
`include/`, `third_party/`, `scripts/`, `tests/` e `docs/`. A versão vive em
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
público/Unlicense), stb_truetype (MIT/domínio público) e libnx (ISC), com
devkitPro/devkitA64 como ferramentas de build. A extração RAR usa a
biblioteca UnRAR da RARLAB, sob licença própria (não é MIT); ela só entra
nos builds oficiais do CI, que baixam o código-fonte da RARLAB — nenhum
código-fonte da UnRAR é redistribuído neste repositório.
