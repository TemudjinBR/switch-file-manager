# Google Drive — como conectar a sua conta

Existem **dois modos** de acesso ao Google Drive:

| | Modo simples | Modo completo (avançado) |
| --- | --- | --- |
| Para quem | Maioria das pessoas | Quem quer o Drive inteiro no console |
| O que acessa | Só a pasta própria do aplicativo no seu Drive (escopo `drive.file`) | Todo o seu Drive (escopo `auth/drive`) |
| Precisa criar projeto no Google Cloud? | Não — usa a credencial do projeto do aplicativo | Sim — usa a sua própria credencial |
| Como autoriza | Código/QR exibido no Switch, confirmado no celular | Página local no celular + retorno manual da URL |

> **Estado atual:** o **modo completo** é o que está implementado e
> homologado nesta versão. O **modo simples está em implementação** e
> ainda não está disponível nesta build — a seção dele abaixo descreve
> como vai funcionar, para você já saber o que esperar. Não tente
> segui-la até ela aparecer no menu do aplicativo.

## Modo simples (em implementação)

Quando estiver disponível, conectar vai ser assim:

1. No Switch, abra **− → Google Drive → Entrar com Google (modo
   simples)**.
2. O aplicativo mostra um **código e um QR**. Aponte a câmera do celular
   para o QR (ou abra o endereço exibido e digite o código).
3. No celular, entre na sua conta Google e permita o acesso. A senha é
   digitada somente no site oficial do Google.
4. Pronto: o Switch abre a **pasta própria do aplicativo** no seu Drive.
   Coloque nela, pelo celular ou computador, os arquivos que quer baixar
   no console; o que o aplicativo enviar também fica nessa pasta. Ele
   não enxerga o resto do seu Drive — é de propósito, para a permissão
   ser a menor possível.

Sem criar projeto, sem baixar JSON, sem colar URL de retorno.

## Modo completo (avançado) — disponível agora

O modo completo usa a **sua própria conta** e a **sua própria
credencial OAuth**, criada de graça no Google Cloud, e acessa todo o
seu Drive. É um processo único: depois de conectar, o aplicativo guarda
a autorização no seu cartão e reconecta sozinho (se "Manter conectado"
estiver ativado). Nenhuma credencial sua passa pelo autor do aplicativo.

## O que você precisa (modo completo)

- Nintendo Switch com o Switch File Manager aberto e conectado ao Wi-Fi.
- Um celular (ou computador) na **mesma rede Wi-Fi confiável** do Switch.
- Uma conta Google com o Drive que você quer acessar.
- Cerca de 10 minutos para a configuração inicial no Google Cloud.

## Modo completo, parte 1 — Criar a sua credencial no Google Cloud (uma vez só)

Faça no celular ou no computador, com a conta Google que você vai usar:

1. Abra o [Google Cloud Console](https://console.cloud.google.com/) e
   faça login.
2. No topo da página, clique no seletor de projeto e em **Novo projeto**.
   Dê um nome qualquer (ex.: `switch-file-manager`) e clique em **Criar**.
   Aguarde alguns segundos e selecione o projeto criado.
3. Ative a API do Drive: menu **APIs e serviços → Biblioteca**, procure
   **Google Drive API**, abra e clique em **Ativar**.
4. Configure a tela de consentimento: menu **APIs e serviços → Tela de
   permissão OAuth**. Escolha o tipo **Externo**, preencha o nome do
   aplicativo (ex.: `Switch File Manager`) e os e-mails pedidos, e salve.
   Não é preciso publicar nem pedir verificação do Google para uso
   pessoal.
5. **Adicione você mesmo como usuário de teste**: ainda na tela de
   permissão OAuth, na seção **Usuários de teste**, clique em
   **Adicionar usuários** e inclua o seu próprio e-mail. Sem isso, o
   Google bloqueia a autorização.
6. Crie a credencial: menu **APIs e serviços → Credenciais → Criar
   credenciais → ID do cliente OAuth**. No tipo de aplicativo, escolha
   **Aplicativo para computador** (Desktop). Dê um nome e clique em
   **Criar**.
7. Clique em **Baixar JSON** (ícone de download ao lado da credencial
   criada). O arquivo se chama algo como
   `client_secret_123456....json`. Guarde-o no celular/computador que
   você vai usar na Parte 2.

> ⚠️ Esse arquivo é uma **chave da sua conta**: nunca compartilhe, nunca
> envie para ninguém e nunca anexe em relatos de problema. Quem tiver o
> arquivo e autorizar pode acessar o Drive autorizado. Se vazar, apague
> a credencial no Google Cloud Console e crie outra.

## Modo completo, parte 2 — Conectar no Switch

1. No Switch, abra **− → Google Drive** (ou **+ Menu → Transferências →
   Google Drive**) e escolha **Entrar com Google**.
2. O aplicativo mostra um endereço local, no formato
   `http://192.168.x.x:8080`. No celular, conectado ao **mesmo Wi-Fi**,
   abra esse endereço no navegador.
3. **Passo 1 de 2 da página**: selecione o arquivo
   `client_secret...json` baixado na Parte 1 e toque em
   **Salvar credencial**. Nenhuma senha é pedida nessa página — se alguma
   página local pedir sua senha do Google, feche: é golpe ou erro.
4. Toque em **Entrar com o Google**. Você vai para o site oficial do
   Google (`accounts.google.com`): entre na sua conta e permita o acesso
   ao Drive. A senha, se pedida, é digitada **somente no site do Google**.
   - Se aparecer **"app não verificado"**, é esperado para projeto
     pessoal: toque em **Avançado** e depois em **Acessar
     switch-file-manager (não seguro)** — o nome é o que você deu ao
     projeto. Só faça isso porque o projeto é seu.
5. Depois de permitir, o navegador mostra uma **página de erro**
   mencionando `localhost`. **Isso é normal** — não há servidor no
   celular para receber o retorno. Copie o **endereço completo** dessa
   página (na barra do navegador, incluindo `code=...` e `state=...`),
   volte à página local do passo 2 e cole no campo **Passo 2**. Toque em
   **Enviar para o Switch**. Só o código isolado, sem o endereço
   completo, não é aceito.
6. Aguarde a confirmação no Switch. Pronto: o painel abre o seu Drive.
   Ative **Manter conectado** no menu do Drive se quiser que ele
   reconecte sozinho ao abrir o aplicativo.

A permissão pedida é o acesso ao Drive (`auth/drive`), necessária para
listar, baixar, enviar, renomear e mover para a lixeira. A autorização
(token) fica guardada **apenas no seu cartão**, em
`switch/SwitchFileManager/config/`, junto com a credencial que você
enviou. Nada é enviado para o autor do aplicativo nem para terceiros.

## Segurança — resumo

- Nunca compartilhe o `client_secret...json`, o token ou a URL de
  retorno com `code=`/`state=`. Não anexe esses arquivos em issues.
- Senha do Google só no site oficial do Google, nunca na página local
  do Switch nem no aplicativo.
- Faça a conexão em Wi-Fi confiável (o da sua casa). A página local
  (porta 8080) fica aberta só durante o login, mas qualquer aparelho da
  mesma rede poderia acessá-la nesse momento.
- Para revogar de verdade, use
  [myaccount.google.com/permissions](https://myaccount.google.com/permissions)
  e remova o acesso do seu projeto. "Esquecer esta conta" no aplicativo
  apaga só os dados locais do cartão; não revoga no Google.

## Problemas comuns

| Sintoma | O que fazer |
| --- | --- |
| "Acesso bloqueado" / erro 403 ao autorizar | Você não se adicionou como **usuário de teste** (parte 1, passo 5) ou entrou com outra conta. Adicione o e-mail certo e tente de novo. |
| "App não verificado" | Esperado em projeto pessoal. **Avançado → Acessar** (parte 2, passo 4). |
| Página de erro `localhost` após permitir | Normal. Copie o endereço completo e cole no Passo 2 da página local. |
| "Retorno não corresponde" / state inválido | A URL colada é de uma tentativa anterior. Reabra **Entrar com Google** e autorize de novo, colando a URL da tentativa atual. |
| Autorização expirada / `invalid_grant` | O Google invalidou a autorização (troca de senha, revogação, muito tempo sem uso, projeto em teste por mais de 7 dias sem uso). Use **Reconectar conta salva**; se não resolver, **Entrar com Google** de novo. Seus arquivos e downloads parciais são preservados. |
| "Esse arquivo não parece ser a credencial" | Você selecionou o JSON errado. Use o `client_secret...json` da credencial tipo **Aplicativo para computador**. |
| A página local não abre no celular | Confira se Switch e celular estão no mesmo Wi-Fi, se o endereço foi digitado completo (com `:8080`) e se o aplicativo continua na tela de login. Redes de visitante/hotel costumam isolar os aparelhos. |
| "A porta 8080 já está em uso" | Feche e reabra o aplicativo; se persistir, reinicie o console. |
| "Falha ao salvar login no cartão SD." | Erro local do microSD, não do Google (relato histórico da 0.10.8; persistência corrigida depois). Use **Tentar salvar login novamente** na mesma tela; se repetir, confira o cartão (espaço, FAT32, backup). |
| Trocar de conta | **Google Drive → Trocar de conta**. A credencial do projeto pode ser a mesma; cada conta autoriza separadamente. |
| Sair sem apagar | **Desconectar conta** encerra a sessão e impede a reconexão automática, sem excluir a autorização. **Esquecer esta conta** remove os dados locais daquela conta do cartão. |

## Limites conhecidos

- Fluxo experimental, com retorno manual da URL (code + state) — é a
  parte mais chata do processo, mas só é feita uma vez por conta.
- Mover SD↔Drive, copiar Drive→Drive e baixar Docs/Planilhas nativos
  não estão disponíveis.
- Upload de arquivos muito grandes ainda exige validação adicional.
- Projetos em modo de teste podem ter a autorização expirada pelo
  Google após períodos sem uso; basta reconectar.

## Detalhes técnicos

- Cliente OAuth tipo Desktop, PKCE S256 e `state` conferido no retorno;
  `redirect_uri` é `http://localhost`, por isso a página de erro e a
  cópia manual da URL.
- Arquivos em `sdmc:/switch/SwitchFileManager/config/`: `google.json`
  (credencial do seu projeto, preservada ao trocar/esquecer contas) e
  `drive-account.json` (autorização atual). Backups temporários
  (`.sfm-old-*`, `.sfm-new-*`, `.tmp.*`) também podem conter segredos —
  não compartilhe a pasta `config/`.
- Logs em `sdmc:/switch/SwitchFileManager/logs/sfm.log`, com segredos
  mascarados. Nunca envie tokens, JSON de credencial ou códigos como
  diagnóstico.
- Histórico e contratos internos: [DOWNLOADS_DRIVE.md](DOWNLOADS_DRIVE.md),
  [GOOGLE_DRIVE_PERSISTENCIA.md](GOOGLE_DRIVE_PERSISTENCIA.md) e
  [PROBLEMAS_CONHECIDOS.md](PROBLEMAS_CONHECIDOS.md).
