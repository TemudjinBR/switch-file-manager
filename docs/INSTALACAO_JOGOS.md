# Instalação de jogos

Disponível a partir da 0.12.0 (experimental, ainda sem teste no Switch).

## Como usar

1. Copie o jogo (`.nsp`, `.nsz`, `.xci` ou `.xcz`) para qualquer pasta do microSD.
2. No Switch File Manager, abra a pasta e aperte **A** sobre o arquivo.
   Para vários jogos, marque-os e use **X → Instalar jogos**.
3. Escolha **Cartão microSD** ou **Memória do console**.
4. Aguarde a barra chegar ao fim. **B** cancela.
5. O jogo aparece no menu inicial do Switch.

O arquivo de origem continua no microSD; apague-o depois, se quiser.

## Segurança

- Cada NCA tem o cabeçalho conferido contra a assinatura oficial da Nintendo.
  Se não conferir, o app pergunta antes de instalar (padrão: Cancelar).
- Tickets temporários são convertidos em permanentes e a exigência de versão
  mínima do sistema é ignorada, como no TinWoo.
- Cancelar no meio pode deixar o jogo incompleto: instale de novo para corrigir.
- Erros de leitura do microSD interrompem a instalação (no TinWoo eram ignorados).

## Limites desta etapa

- Só a partir do microSD. USB, rede local, links/Google Drive e HD externo
  são as próximas etapas.
- Jogos no painel do Google Drive precisam ser baixados para o microSD antes.

## Implementação

- `third_party/tinwoo/`: motor do Tinfoil/TinWoo (MIT, Adubbz), alterado só
  para trocar interface, tema, som e configuração por `include/install_compat/sfm_install_hooks.hpp`.
- `src/install/game_install.cpp`: único arquivo do app que usa exceções; inicia
  os serviços `ncm`, `ns`, `es` e `spl` só durante a instalação e devolve um
  resultado simples para `src/app/main.cpp`.
- `src/install/sdmc_package.cpp` e `src/install/install_crypto.cpp`: leitura do
  microSD e criptografia escritas para o SFM.
