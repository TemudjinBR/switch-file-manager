# Google Drive — como conectar a sua conta

O Google Drive funciona **somente pelo Acesso simplificado**: login por
código confirmado no celular, usando a credencial do projeto do
aplicativo embutida na build, com a permissão mínima `drive.file`. Você
**não** precisa criar projeto no Google Cloud, baixar JSON nem fornecer
credencial própria.

Com esse acesso, o aplicativo enxerga apenas:

- a **pasta própria dele** ("Switch File Manager") no seu Drive, para
  envios e downloads de volta; e
- os arquivos que você **escolher explicitamente** na tela oficial do
  Google (Google Picker), pelo item **Adicionar arquivos do meu Drive**.

> **Estado atual:** o Acesso simplificado depende da credencial do
> projeto embutida na build. Se ela não estiver presente, ou se a cota
> da API do projeto estourar ou a credencial for revogada pelo Google, o
> aplicativo avisa na tela e o acesso ao Drive pode ficar indisponível
> temporariamente ou de vez, até o mantenedor publicar uma build
> corrigida. As funções locais (microSD, FTP, ZIP/RAR) não dependem
> dessa credencial.

## Migração de versões anteriores

Se você usava o antigo **acesso completo** (removido por decisão do
autor), a sessão antiga é **invalidada** ao atualizar: o aplicativo pede
um novo login pelo Acesso simplificado. **Nenhum arquivo é apagado**
nessa migração — nem os do seu Drive, nem os do microSD. Depois do novo
login, você volta a ver a pasta do aplicativo; arquivos que já estavam
no seu Drive podem ser adicionados de novo pelo Google Picker.

## Acesso simplificado — só pasta do app + arquivos escolhidos

1. No Switch, abra **− → Google Drive → Acesso simplificado**.
2. O aplicativo mostra um **endereço e um código**. No celular, abra o
   endereço (ex.: `google.com/device`) e digite o código exibido.
3. Entre na sua conta Google (gratuita serve) e permita o acesso. A
   senha é digitada somente no site oficial do Google, nunca no
   aplicativo.
4. Pronto: o Switch abre a **pasta própria do aplicativo**
   ("Switch File Manager") no seu Drive. O que você enviar do console
   fica nessa pasta e pode ser baixado de volta depois.

Atalho: com o Drive conectado, **R3 alterna o painel ativo entre Google
Drive e cartão SD**, sem abrir menu.

### Baixar arquivos que já estão no seu Drive (Google Picker)

1. Conectado no Acesso simplificado, abra **− → Google Drive →
   Adicionar arquivos do meu Drive**.
2. No celular, no mesmo Wi-Fi, abra o endereço local exibido no Switch
   e toque em **Escolher arquivos no Google Drive**.
3. Na tela oficial do Google, entre na **mesma conta** conectada no
   Switch e escolha um ou vários arquivos.
4. Depois de escolher, o navegador mostra uma **página de erro**
   mencionando `localhost` — isso é normal. Copie o **endereço
   completo** dessa página, volte à página local e cole no campo
   indicado. Toque em **Enviar para o Switch**.
5. Os arquivos escolhidos aparecem no painel do Google Drive, junto da
   pasta do aplicativo, prontos para baixar. A lista fica guardada no
   cartão e volta ao reabrir o aplicativo. Para tirar um arquivo da
   lista sem apagar nada do Drive, use **Remover da lista de
   adicionados**.

Sem criar projeto e sem baixar JSON. A única colagem de endereço é a
do passo 4, uma vez por leva de arquivos adicionados.

**Limite importante, por desenho do Google:** a permissão
(`drive.file`, a menor possível) é **por arquivo**: o aplicativo só
enxerga o que ele mesmo criou e o que você escolher no Google Picker.
Arquivos colocados manualmente na pasta do aplicativo pelo site ou
aplicativo do Drive **não aparecem** no Switch, e o aplicativo não
navega o resto do seu Drive. Para baixar um arquivo que já está no seu
Drive, adicione-o pelo Picker.

Trocar de conta substitui a conta conectada neste aplicativo; cancelar
no meio do caminho mantém a conta anterior. Downloads pendentes de uma
conta não aparecem na outra.

## Transparência sobre a credencial embutida e a cota

O Acesso simplificado usa uma credencial OAuth do projeto, embutida no
binário publicado. Como em qualquer aplicativo distribuído para
aparelhos, essa credencial pode ser extraída do binário e deve ser
tratada como identificador público; ela **não** dá acesso à conta de
ninguém — cada pessoa autoriza a própria conta, e o token fica só no
cartão dela. O uso de todos os usuários conta para a **cota da API do
projeto do autor**: se a cota estourar ou a credencial for revogada
pelo Google, o acesso ao Drive pode parar de funcionar temporariamente
ou de vez, até o mantenedor corrigir e publicar uma nova build.

A autorização (token) fica guardada **apenas no seu cartão**, em
`switch/SwitchFileManager/config/`. Nada é enviado para o autor do
aplicativo nem para terceiros.

## Segurança — resumo

- Nunca compartilhe o token ou a URL de retorno com `code=`/`state=`.
  Não anexe esses dados em issues nem em relatos de problema.
- Senha do Google só no site oficial do Google, nunca na página local
  do Switch nem no aplicativo.
- Faça a conexão e a escolha de arquivos em Wi-Fi confiável (o da sua
  casa). A página local (porta 8080) fica aberta só durante esses
  fluxos, mas qualquer aparelho da mesma rede poderia acessá-la nesse
  momento.
- Para revogar de verdade, use
  [myaccount.google.com/permissions](https://myaccount.google.com/permissions)
  e remova o acesso do Switch File Manager. "Esquecer esta conta" no
  aplicativo apaga só os dados locais do cartão; não revoga no Google.

## Problemas comuns

| Sintoma | O que fazer |
| --- | --- |
| O aplicativo pede login de novo após atualizar | Esperado se você usava o antigo acesso completo: a sessão antiga foi invalidada. Faça o novo login pelo Acesso simplificado. Seus arquivos no Drive e no microSD não foram apagados. |
| Arquivo colocado na pasta pelo site do Drive não aparece | Limite do `drive.file`: só aparecem arquivos criados pelo aplicativo e os escolhidos no Google Picker. Use **Adicionar arquivos do meu Drive**. |
| "Acesso bloqueado" / erro 403 ao autorizar | Confira se entrou com a conta certa no celular e tente de novo. Se persistir para todo mundo, pode ser cota/credencial do projeto — veja o aviso na tela e as notas da versão. |
| Página de erro `localhost` após escolher arquivos | Normal. Copie o endereço completo e cole no campo indicado da página local. |
| "Retorno não corresponde" / state inválido | A URL colada é de uma tentativa anterior. Reabra **Adicionar arquivos do meu Drive** e escolha de novo, colando a URL da tentativa atual. |
| Autorização expirada / `invalid_grant` | O Google invalidou a autorização (troca de senha, revogação, muito tempo sem uso). Use **Reconectar conta salva**; se não resolver, entre de novo pelo Acesso simplificado. Seus arquivos e downloads parciais são preservados. |
| A página local não abre no celular | Confira se Switch e celular estão no mesmo Wi-Fi, se o endereço foi digitado completo (com `:8080`) e se o aplicativo continua na tela de espera. Redes de visitante/hotel costumam isolar os aparelhos. |
| "A porta 8080 já está em uso" | Feche e reabra o aplicativo; se persistir, reinicie o console. |
| "Falha ao salvar login no cartão SD." | Erro local do microSD, não do Google (relato histórico da 0.10.8; persistência corrigida depois). Use **Tentar salvar login novamente** na mesma tela; se repetir, confira o cartão (espaço, FAT32, backup). |
| Trocar de conta | **Google Drive → Trocar de conta**. Cada conta autoriza separadamente pelo Acesso simplificado. |
| Sair sem apagar | **Desconectar conta** encerra a sessão e impede a reconexão automática, sem excluir a autorização. **Esquecer esta conta** remove os dados locais daquela conta do cartão. |

## Limites conhecidos

- O aplicativo não navega o Drive inteiro: só a pasta própria e os
  arquivos escolhidos no Google Picker.
- O retorno do Picker é manual (colar a URL completa), uma vez por
  leva de arquivos adicionados.
- Mover SD↔Drive, copiar Drive→Drive e baixar Docs/Planilhas nativos
  do Google não estão disponíveis.
- Upload de arquivos muito grandes ainda exige validação adicional.
- Retomada de download interrompido acima de 2 GiB não é garantida.
- O acesso depende da credencial embutida e da cota do projeto do
  autor (ver transparência acima).

## Detalhes técnicos

- Escopo único: `https://www.googleapis.com/auth/drive.file`.
- Login por código de dispositivo (cliente do tipo TVs and Limited
  Input devices); Google Picker pelo cliente Desktop, com PKCE S256 e
  `state` conferido no retorno. O `redirect_uri` do Picker é
  `http://localhost`, por isso a página de erro e a cópia manual da
  URL. A concessão do Picker fica ligada ao cliente Desktop, por isso
  o token dele é guardado à parte no cartão e usado só nos arquivos
  concedidos.
- Tokens e a lista de arquivos adicionados ficam em
  `sdmc:/switch/SwitchFileManager/config/`. Backups temporários
  (`.sfm-old-*`, `.sfm-new-*`, `.tmp.*`) também podem conter segredos —
  não compartilhe a pasta `config/`.
- Logs em `sdmc:/switch/SwitchFileManager/logs/sfm.log`, com segredos
  mascarados. Nunca envie tokens ou códigos como diagnóstico.
- Histórico e contratos internos: [DOWNLOADS_DRIVE.md](DOWNLOADS_DRIVE.md),
  [GOOGLE_DRIVE_PERSISTENCIA.md](GOOGLE_DRIVE_PERSISTENCIA.md) e
  [PROBLEMAS_CONHECIDOS.md](PROBLEMAS_CONHECIDOS.md).

## Para o mantenedor: credencial embutida do Acesso simplificado

O Acesso simplificado usa **dois clientes OAuth do mesmo projeto** do
Google Cloud, ambos com escopo **só `drive.file`**: um do tipo **TVs
and Limited Input devices** para o login por código de dispositivo, e
um do tipo **Aplicativo para computador** (Desktop) para o Google
Picker, que exige fluxo web com redirect (`trigger_onepick=true`,
`prompt=consent`, `allow_multiple=true`; retorno com
`picked_file_ids` + `code`). Passo a passo único, feito pelo autor:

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
   local).
5. Injete os valores **somente na build**, por variáveis de ambiente
   (secrets do CI): `SFM_DRIVE_CLIENT_ID`/`SFM_DRIVE_CLIENT_SECRET`
   (login) e `SFM_DRIVE_PICKER_CLIENT_ID`/`SFM_DRIVE_PICKER_CLIENT_SECRET`
   (Picker). `scripts/prepare.py` gera
   `build/generated/drive_embedded.h` a partir delas; sem as
   variáveis, a build compila igual e o Acesso simplificado/Picker
   apenas fica indisponível com aviso na tela. Nunca versione os
   valores no repositório.

Como em todo aplicativo distribuído para aparelhos, o segredo embutido
é extraível do binário e deve ser tratado como identificador público:
ele não dá acesso à conta de ninguém (cada usuário autoriza a própria
conta, só na pasta do aplicativo e nos arquivos escolhidos), mas pode
ser abusado para impersonar a tela de consentimento ou consumir a
quota do projeto. Monitore a quota: se ela estourar ou um cliente for
revogado, o acesso ao Drive para todos os usuários pode parar até uma
nova build corrigida ser publicada.
