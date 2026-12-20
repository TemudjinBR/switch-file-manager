<p align="center">
  <img src="assets/icon.jpg" width="192" height="192" alt="Logotipo oficial do Switch File Manager: moldura vermelha e azul, console ao centro e pasta amarela">
</p>

<h1 align="center">Switch File Manager</h1>

<p align="center">
  <strong>Gerenciador de arquivos homebrew para Nintendo Switch, em português.</strong><br>
  Dois painéis lado a lado para organizar o microSD, baixar do Google Drive,
  transferir por FTP, compactar/extrair ZIP e extrair RAR — com Google
  Drive em acesso simplificado (login por código, sem criar projeto) ou
  completo. Tudo no console, sem PC.
</p>

<p align="center">
  Versão atual do código: <strong>0.11.0</strong> (em homologação no Switch Lite) ·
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
   e confira o SHA-256 publicado junto ao arquivo. O ZIP já traz os dois
   executáveis e as licenças (`LICENSE` e `THIRD_PARTY_LICENSES.md`).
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
❌ instalação de jogos `.nsp`/`.xci`/`.nsz` (fora de escopo).

| Recurso | Estado |
| --- | --- |
| Dois painéis (microSD e/ou Google Drive), navegação por botões e toque | Funcional |
| Copiar, mover, renomear, apagar, criar pastas, seleção múltipla em lote | Funcional, com progresso e cancelamento |
| Busca por nome, ordenação, favoritos, histórico, índice persistente de tamanhos | Funcional |
| Fila local de transferências (até 20 tarefas, só microSD) | Funcional; não persiste ao fechar o app |
| Google Drive: login OAuth próprio, listar, baixar com retomada e progresso, enviar, renomear, lixeira | Experimental |
| FTP na rede local (porta 2121, anônimo, sem TLS) | Funcional; use só em rede confiável |
| Compactar e extrair ZIP, com inspeção prévia (itens, tamanho, senha) | Funcional; itens com senha são ignorados, sem extração com senha |
| Abrir outros homebrew `.nro` pelo gerenciador | Funcional, quando o launcher oferece o mecanismo |
| Instalar homebrew `.nro` do microSD para o Sphaira (`/switch/<nome>/`) | Funcional, sem sobrescrever; cópia verificada byte a byte |
| Extrair RAR local (inclusive com senha ASCII) | Funcional nos builds com UnRAR (CI oficial); sem multipartes/links |
| Progresso de extração (bytes, %, tempo restante, verificação) | Funcional |
| Atualização pelo próprio app (canais estável/experimental) | Implementado, em homologação |
| 7z e outros formatos compactados | **Não suportados** nesta versão |
| Instalação de jogos (`.nsp`, `.xci`, `.nsz`) | **Fora de escopo** — não implementada nem planejada |

## Controles

| Botão | Ação |
| --- | --- |
| A / B | Abrir item / voltar uma pasta (ou cancelar) |
| Y | Marcar/desmarcar item |
| X | Ações do item/seleção e da pasta (um menu só) |
| ZL + Y / ZL + X | Opções de seleção / propriedades |
| L / R | Alternar o painel ativo ([L]/[R] no cabeçalho dos painéis) |
| ZL / ZR | Página acima / abaixo |
| + | Menu global (Painel atual, Transferências, Organização, Sistema, Sobre, Sair) |
| − | Conexões (Google Drive, FTP; sair fica no +) |
| Toque | Selecionar, abrir, rolar listas e acionar menus |

O mapa completo está em [docs/CONTROLES.md](docs/CONTROLES.md) e no guia
interno do aplicativo ("Ajuda e atalhos" na tela inicial).

## Google Drive

Dois modos de acesso:

- **Acesso simplificado** *(recomendado; só pasta do app + arquivos escolhidos)*: sem criar projeto no Google
  Cloud — você autoriza pelo celular com o código exibido no Switch e
  o aplicativo acessa a **pasta própria dele** ("Switch File Manager")
  para envios (escopo `drive.file`). Para baixar arquivos que já estão
  no seu Drive, use **Adicionar arquivos do meu Drive**: no celular,
  você escolhe os arquivos na tela oficial do Google (Google Picker) e
  eles aparecem no painel para baixar. Só os arquivos escolhidos ficam
  acessíveis; arquivos colocados manualmente na pasta pelo site do
  Drive não aparecem, por desenho do Google.
- **Acesso completo (avançado; Drive inteiro, exige chave própria)**: acessa todo o seu
  Drive usando **a sua própria credencial OAuth** — nenhuma credencial
  sua vem embutida nem passa pelo autor. Configuração única, de uns
  10 minutos:

| | Acesso simplificado | Acesso completo (avançado) |
| --- | --- | --- |
| Criar projeto no Google Cloud | Não | Sim (uma vez, ~10 min) |
| Credencial usada | Do projeto, embutida no aplicativo | A sua própria |
| O que enxerga no Drive | Pasta do aplicativo + arquivos escolhidos no Picker | Todo o seu Drive |
| Permissão pedida | `drive.file` (não sensível) | `auth/drive` |
| Login | Código exibido no Switch, confirmado no celular | Página local + retorno colado manualmente |
| Indicado para | Maioria das pessoas | Quem quer navegar o Drive inteiro |

> **Transparência sobre a credencial embutida:** o acesso simplificado usa uma
> credencial OAuth do projeto, embutida no binário publicado. Como em
> qualquer aplicativo distribuído para aparelhos, essa credencial pode
> ser extraída do binário e deve ser tratada como identificador público;
> ela **não** dá acesso à conta de ninguém — cada pessoa autoriza a
> própria conta, e o token fica só no cartão dela. O uso de todos os
> usuários do acesso simplificado conta para a **cota da API do projeto do
> autor**: se a cota estourar ou a credencial for revogada pelo Google, o
> acesso simplificado pode parar de funcionar temporariamente ou de vez. Nesse
> caso, o **acesso completo continua funcionando**, porque usa a sua
> própria credencial e a sua própria cota.

1. No [Google Cloud Console](https://console.cloud.google.com/), crie um
   projeto, ative a **Google Drive API** e configure a tela de
   permissão OAuth (tipo Externo), adicionando **o seu e-mail como
   usuário de teste**.
2. Em **Credenciais**, crie um **ID do cliente OAuth** do tipo
   **Aplicativo para computador** e baixe o arquivo
   `client_secret...json`.
3. No Switch, abra **− → Google Drive → Acesso completo (avançado)** e, no
   celular no mesmo Wi-Fi, acesse o endereço local exibido
   (`http://192.168.x.x:8080`) para enviar esse JSON ao console.
4. Toque em **Entrar com o Google**, autorize no site oficial do Google
   (senha só lá; "app não verificado" é esperado no seu projeto:
   **Avançado → Acessar**) e, na página de erro `localhost` que aparece
   depois — isso é normal —, copie o endereço completo e cole de volta
   na página local.

No acesso completo a permissão pedida é o acesso ao Drive (`auth/drive`),
necessária para listar, baixar, enviar, renomear e mover para a
lixeira; a autorização fica guardada apenas no seu cartão, em
`switch/SwitchFileManager/config/`. **Nunca compartilhe** o
`client_secret...json` nem a URL de retorno. Comparação dos modos,
passo a passo detalhado, segurança e solução de erros em
[docs/GOOGLE_DRIVE.md](docs/GOOGLE_DRIVE.md).

## FTP

Em **− → FTP** o aplicativo mostra o endereço `IP:2121` para conectar de
qualquer cliente FTP da rede local. O acesso é **anônimo, sem senha e sem
TLS, com leitura e escrita no cartão inteiro**: ative somente em Wi-Fi
confiável e desative ao terminar. Detalhes em [docs/FTP.md](docs/FTP.md).

## Limitações conhecidas

- Recomenda-se cartão em **FAT32**: exFAT e ZIP64 não foram homologados
  neste aplicativo. Em FAT32, cada arquivo fica limitado a menos de 4 GiB.
- ZIP com senha: os itens protegidos são detectados e ignorados com aviso;
  não há extração ZIP com senha. RAR com senha é suportado (senha ASCII,
  sem multipartes/links/redirecionamentos); 7z não é suportado.
- O aviso de senha **antes de baixar** do Google Drive ainda não foi
  integrado (existe prova isolada de bancada para RAR5); a proteção é
  detectada ao abrir o arquivo já no cartão.
- Arquivos nativos do Google (Docs, Planilhas) não podem ser baixados.
- **Retomada de download interrompido de arquivos grandes (acima de
  2 GiB) não é garantida** nesta versão: se a conexão cair no meio de um
  arquivo desse tamanho, pode ser necessário baixar do zero.
- A fila de transferências é só em memória e some ao fechar o aplicativo.
- Homologação física completa da 0.11.0 no Switch Lite está em andamento;
  testes automatizados não substituem o uso no console.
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

## Apoie o desenvolvimento

O aplicativo é gratuito e de código aberto. Se ele é útil para você, uma
contribuição voluntária via Pix ajuda a manter o projeto ativo:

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
