# Google Drive — como conectar a sua conta

Existem **dois modos** de acesso ao Google Drive:

| | Acesso simplificado | Acesso completo (avançado) |
| --- | --- | --- |
| Para quem | Maioria das pessoas | Quem quer o Drive inteiro no console |
| O que acessa | A pasta própria do aplicativo + arquivos que você adicionar pelo Google Picker (escopo `drive.file`) | Todo o seu Drive (escopo `auth/drive`) |
| Precisa criar projeto no Google Cloud? | Não — usa a credencial do projeto do aplicativo | Sim — usa a sua própria credencial |
| Como autoriza | Código exibido no Switch, confirmado no celular; arquivos pré-existentes pelo Google Picker no celular | Página local no celular + retorno manual da URL |

> **Estado atual:** os dois modos estão implementados. O acesso simplificado
> depende da credencial do projeto embutida na build; se ela não
> estiver presente, o aplicativo avisa na tela e o acesso completo
> continua funcionando normalmente.

## Acesso simplificado (recomendado) — só pasta do app + arquivos escolhidos

1. No Switch, abra **− → Google Drive → Acesso simplificado**.
2. O aplicativo mostra um **endereço e um código**. No celular, abra o
   endereço (ex.: `google.com/device`) e digite o código exibido.
3. Entre na sua conta Google (gratuita serve) e permita o acesso. A
   senha é digitada somente no site oficial do Google, nunca no
   aplicativo.
4. Pronto: o Switch abre a **pasta própria do aplicativo**
   ("Switch File Manager") no seu Drive. O que você enviar do console
   fica nessa pasta e pode ser baixado de volta depois.

### Baixar arquivos que já estão no seu Drive (Google Picker)

1. Conectado no acesso simplificado, abra **− → Google Drive → Adicionar
   arquivos do meu Drive**.
2. No celular, no mesmo Wi-Fi, abra o endereço local exibido no Switch
   e toque em **Escolher arquivos no Google Drive**.
3. Na tela oficial do Google, entre na **mesma conta** conectada no
   Switch e escolha um ou vários arquivos.
4. Depois de escolher, o navegador mostra uma **página de erro**
   mencionando `localhost` — isso é normal. Copie o **endereço
   completo** dessa página, volte à página local e cole no campo
   indicado. Toque em **Enviar para o Switch**.
5. Os arquivos escolhidos aparecem no painel do Google Drive, junto da
   pasta do aplicativo, prontos para baixar, extrair e instalar. A
   lista fica guardada no cartão e volta ao reabrir o aplicativo.
   Para tirar um arquivo da lista sem apagar nada do Drive, use
   **Remover da lista de adicionados**.

Sem criar projeto e sem baixar JSON. A única colagem de endereço é a
do passo 4, uma vez por leva de arquivos adicionados.

**Limite importante, por desenho do Google:** a permissão do modo
simples (`drive.file`, a menor possível) é **por arquivo**: o
aplicativo só enxerga o que ele mesmo criou e o que você escolher no
Google Picker. Arquivos colocados manualmente na pasta do aplicativo
pelo site ou aplicativo do Drive **não aparecem** no Switch, e o
aplicativo não navega o resto do seu Drive. Para navegar tudo, use o
acesso completo abaixo.

Trocar de modo substitui a conta conectada neste aplicativo; cancelar
no meio do caminho mantém a conta anterior. Downloads pendentes de um
modo não aparecem no outro.

## Acesso completo (avançado) — Drive inteiro, exige chave própria

O acesso completo usa a **sua própria conta** e a **sua própria
credencial OAuth**, criada de graça no Google Cloud, e acessa todo o
seu Drive. É um processo único: depois de conectar, o aplicativo guarda
a autorização no seu cartão e reconecta sozinho (se "Manter conectado"
estiver ativado). Nenhuma credencial sua passa pelo autor do aplicativo.

## O que você precisa (acesso completo)

- Nintendo Switch com o Switch File Manager aberto e conectado ao Wi-Fi.
- Um celular (ou computador) na **mesma rede Wi-Fi confiável** do Switch.
- Uma conta Google com o Drive que você quer acessar.
- Cerca de 10 minutos para a configuração inicial no Google Cloud.

## Acesso completo, parte 1 — Criar a sua credencial no Google Cloud (uma vez só)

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

## Acesso completo, parte 2 — Conectar no Switch

1. No Switch, abra **− → Google Drive** (ou **+ Menu → Transferências →
   Google Drive**) e escolha **Acesso completo (avançado)**.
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
| "Retorno não corresponde" / state inválido | A URL colada é de uma tentativa anterior. Reabra **Acesso completo (avançado)** e autorize de novo, colando a URL da tentativa atual. |
| Autorização expirada / `invalid_grant` | O Google invalidou a autorização (troca de senha, revogação, muito tempo sem uso, projeto em teste por mais de 7 dias sem uso). Use **Reconectar conta salva**; se não resolver, entre de novo pelo modo que você usa. Seus arquivos e downloads parciais são preservados. |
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

## Para o mantenedor: credencial embutida do acesso simplificado

O acesso simplificado usa **dois clientes OAuth do mesmo projeto**: um do
tipo **TVs and Limited Input devices** para o login por código de
dispositivo, e um do tipo **Aplicativo para computador** (Desktop)
para o Google Picker, que exige fluxo web com redirect
(`trigger_onepick=true`, `prompt=consent`, `allow_multiple=true`,
escopo só `drive.file`; retorno com `picked_file_ids` + `code`). A
concessão do Picker fica ligada ao cliente Desktop, por isso o token
dele é guardado à parte no cartão e usado só nos arquivos concedidos.
Passo a passo único, feito pelo autor:

1. No [Google Cloud Console](https://console.cloud.google.com/), crie
   um projeto do Switch File Manager (separado de qualquer projeto
   pessoal) e ative a **Google Drive API** e a **Google Picker API**.
2. Configure a tela de consentimento OAuth (tipo **Externo**): nome do
   aplicativo, e-mail de suporte e, em **Acesso a dados**, declare
   apenas o escopo `https://www.googleapis.com/auth/drive.file`.
3. **Publique o aplicativo em produção** (status "Em produção"). Em
   status de teste, só usuários de teste entram e a autorização expira
   em 7 dias. Como `drive.file` é um escopo não sensível, publicar não
   exige a verificação pesada nem impõe teto de 100 usuários; sem a
   verificação de marca, a tela de consentimento apenas não mostra
   nome/logo do aplicativo.
4. Em **Credenciais → Criar credenciais → ID do cliente OAuth**,
   crie os dois clientes e guarde `client_id`/`client_secret` de cada:
   **TVs and Limited Input devices** (login por código) e
   **Aplicativo para computador** (Google Picker; o `redirect_uri`
   usado é `http://localhost`, com retorno manual colado na página
   local, como no acesso completo).
5. Injete os valores **somente na build**, por variáveis de ambiente
   (secrets do CI): `SFM_DRIVE_CLIENT_ID`/`SFM_DRIVE_CLIENT_SECRET`
   (login) e `SFM_DRIVE_PICKER_CLIENT_ID`/`SFM_DRIVE_PICKER_CLIENT_SECRET`
   (Picker). `scripts/prepare.py` gera
   `build/generated/drive_embedded.h` a partir delas; sem as
   variáveis, a build compila igual e o acesso simplificado/Picker apenas
   fica indisponível com aviso na tela. Nunca versione os valores no
   repositório.

Como em todo aplicativo distribuído para aparelhos, o segredo embutido
é extraível do binário e deve ser tratado como identificador público:
ele não dá acesso à conta de ninguém (cada usuário autoriza a própria
conta, só na pasta do aplicativo), mas pode ser abusado para
impersonar a tela de consentimento ou consumir a quota do projeto.
Monitore a quota; se o cliente for revogado, o acesso completo continua
funcionando para todos.
