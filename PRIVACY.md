# Política de Privacidade — Switch File Manager

**Última atualização: 19 de dezembro de 2026**

O Switch File Manager é um aplicativo homebrew gratuito e de código aberto
que roda **localmente no seu Nintendo Switch**. Esta política explica, em
linguagem simples, quais dados o aplicativo acessa, onde eles ficam e como
você pode revogar o acesso e apagar tudo.

## Resumo

- O aplicativo **não tem servidor do autor** e **não envia nenhum dado
  para o autor**.
- **Não há coleta de dados, analytics, rastreamento nem publicidade.**
- Seus arquivos e tokens ficam **somente no microSD do seu console** e,
  quando você usa o Google Drive, na **sua própria conta do Google**.
- Você pode revogar o acesso ao Google a qualquer momento e apagar os
  dados locais quando quiser.

## Google Drive — modo simples

No modo simples, o aplicativo pede apenas a permissão
`https://www.googleapis.com/auth/drive.file`. Com ela, o aplicativo só
enxerga:

- a pasta própria que ele cria no seu Drive (“Switch File Manager”) e os
  arquivos que ele mesmo envia ou cria nela; e
- os arquivos que **você escolher explicitamente** na tela oficial do
  Google (Google Picker), pelo item “Adicionar arquivos do meu Drive”.

O aplicativo **não** navega pelo restante do seu Drive nesse modo. O
login é confirmado por você no celular, na tela oficial do Google — a sua
senha nunca é digitada no aplicativo nem passa pelo autor.

**Como funciona o Google Picker, passo a passo:** ao tocar em
“Adicionar arquivos do meu Drive”, o próprio Switch sobe uma **página
local** (servida pelo console, na sua rede) e mostra o endereço dela na
tela. Você abre esse endereço no navegador do celular, **na mesma rede
Wi-Fi**, e toca no botão que leva à **tela oficial do Google**, onde
escolhe os arquivos. Depois da escolha, o Google redireciona para um
endereço `localhost` que mostra erro no celular — isso é esperado: você
copia esse endereço de retorno e **cola de volta manualmente** na página
local. Em nenhum momento existe servidor do autor no caminho: a página
local é servida pelo seu Switch, a escolha acontece no site do Google e
os dados trafegam **diretamente entre o seu Switch e o Google**. O
endereço de retorno colado contém um código de autorização de uso único;
não o compartilhe com ninguém.

Os tokens de
acesso ficam guardados apenas no microSD, em
`switch/SwitchFileManager/config/`, e são usados somente para falar
diretamente com a API do Google Drive a partir do seu console.

## Google Drive — modo completo (avançado)

No modo completo, você usa **a sua própria credencial OAuth**, criada por
você no seu projeto do Google Cloud, com a permissão
`https://www.googleapis.com/auth/drive`, que permite navegar pelo seu
Drive para listar, baixar, enviar, renomear e mover arquivos para a
lixeira. Nenhuma credencial do autor é usada nesse modo, e o token também
fica guardado apenas no seu microSD. A responsabilidade pela credencial e
pelo projeto é sua; nunca compartilhe o arquivo `client_secret...json`,
tokens ou códigos de autorização com ninguém.

## FTP local

O recurso de FTP abre um servidor **na sua rede local**, no endereço
`IP:2121`, com acesso **anônimo, sem senha e sem criptografia (sem TLS)**,
com leitura e escrita no cartão. Ele só funciona enquanto você o mantém
ativado no aplicativo. Ative apenas em rede Wi-Fi confiável e desative ao
terminar. Nenhum dado do FTP passa por servidor do autor.

## O que o aplicativo não faz

- Não coleta nome, e-mail, localização ou identificadores do console.
- Não usa analytics, telemetria, relatórios automáticos de erro ou
  publicidade.
- Não vende, compartilha nem transfere dados para terceiros. As únicas
  comunicações de rede são as que você inicia: Google Drive (com a sua
  conta), FTP na rede local e verificação opcional de atualizações no
  GitHub.
- Não acessa a sua conta Nintendo nem os serviços da Nintendo.

## Como revogar o acesso e apagar seus dados

- **Revogar o acesso ao Google:** acesse
  [myaccount.google.com/permissions](https://myaccount.google.com/permissions),
  encontre o Switch File Manager (ou o seu projeto, no modo completo) e
  remova o acesso. Isso invalida os tokens guardados no cartão.
- **Apagar os dados locais:** no aplicativo, use as opções de desconectar
  e “Esquecer esta conta” do menu do Google Drive; para apagar tudo,
  exclua a pasta `switch/SwitchFileManager/` do microSD. Isso remove
  configurações, tokens e a lista de arquivos adicionados. Arquivos que
  você baixou ou enviou continuam onde você os colocou, sob seu controle.

## Crianças

O aplicativo não é direcionado a crianças e não coleta dados de ninguém,
incluindo crianças.

## Mudanças nesta política

Se esta política mudar, a nova versão será publicada neste mesmo arquivo,
com a data de atualização alterada. Mudanças relevantes serão destacadas
nas notas da versão correspondente.

## Contato

Dúvidas sobre privacidade: **flaviofhf@gmail.com** ou uma
[issue no GitHub](https://github.com/TemudjinBR/switch-file-manager/issues)
(nunca anexe credenciais, tokens ou códigos OAuth).

---

## Privacy Policy — English summary

**Last updated: December 19, 2026**

Switch File Manager is a free, open-source homebrew app that runs
**locally on your Nintendo Switch**. It has **no developer server**, sends
**no data to the developer**, and contains **no analytics, tracking, or
ads**.

- **Google Drive, simple mode:** the app requests only the
  `https://www.googleapis.com/auth/drive.file` scope. It can access only
  its own “Switch File Manager” folder (files it creates/uploads) and
  files you explicitly pick through the official Google Picker. The
  Picker flow runs through a local page served by your own Switch and
  opened on your phone on the same Wi-Fi network; you pick files on
  Google's official screen and paste the return address back manually.
  There is no developer server involved — data flows directly between
  your Switch and Google. Sign-in is confirmed by you on Google's own
  page; your password never enters the app. Tokens are stored only on
  your microSD card.
- **Google Drive, full mode (advanced):** you use **your own OAuth
  credential** from your own Google Cloud project with the
  `https://www.googleapis.com/auth/drive` scope to browse your Drive.
  Tokens stay only on your microSD card.
- **Local FTP:** an anonymous, unencrypted FTP server on your local
  network (`IP:2121`), active only while you enable it. Use it only on
  trusted Wi-Fi.
- **Revoke access:** [myaccount.google.com/permissions](https://myaccount.google.com/permissions).
  **Delete local data:** disconnect/forget the account in the app, or
  delete the `switch/SwitchFileManager/` folder from the microSD card.
- **Contact:** flaviofhf@gmail.com
