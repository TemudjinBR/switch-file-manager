# Cinco verificações — 0.10.21 experimental

Ainda não executadas no Switch Lite. Instalar somente se desejar validar, com o aplicativo fechado: extrair **o par** `SwitchFileManager.nro` e `SfmUpdateHelper.nro` do ZIP do Actions em `sdmc:/switch/SwitchFileManager/`. Preservar dados, configurações e versões anteriores; não substituir NRO ativo pelo FTP do próprio app. Se usar leitor SD, desligar antes de retirar o cartão. Conferir versão 0.10.21, build e caminho em Sistema; capturas de erro não devem expor credenciais.

## 1. Abertura

Ícone oficial nítido/proporcional, nome e indicador inferior; avança sem A ou B. Pode ser breve, sem espera artificial.

- [ ] Funcionou
- [ ] Não funcionou
- Comentários:
- Imagem de erro (se houver):

## 2. Chegada à tela principal

Dois painéis locais diretamente, sem modal de migração bem-sucedida, login/sucesso automático ou abertura automática do Drive. Se houver erro crítico, registrar aviso; não apagar configurações para provocar erro.

- [ ] Funcionou
- [ ] Não funcionou
- Comentários:
- Imagem de erro (se houver):

## 3. Uso local sem rede

Iniciar sem internet e navegar/marcar um arquivo local conhecido; a rede não deve bloquear os painéis. Sem modificar dados pessoais para o teste.

- [ ] Funcionou
- [ ] Não funcionou
- Comentários:
- Imagem de erro (se houver):

## 4. Primeiro acesso Drive

Após iniciar o app, abrir Drive explicitamente, entrar em duas subpastas conhecidas e voltar com B à raiz visível; B extra repetido permanece nela, sem tela vazia inacessível. Pasta realmente vazia continua permitida. Não trocar credenciais/escopos para testar.

- [ ] Funcionou
- [ ] Não funcionou
- Comentários:
- Imagem de erro (se houver):

## 5. Reabertura e estabilidade

Alternar para microSD, reabrir Drive, alternar painéis e repetir retorno à raiz. Observar estabilidade ao suspender/retomar; conta e configurações preservadas, sem pedir login desnecessário.

- [ ] Funcionou
- [ ] Não funcionou
- Comentários:
- Imagem de erro (se houver):

**Testes físicos antigos 6/tamanho e 19/FTP: PENDENTES/SUSPENSOS. Não executar nem solicitar.** Não repetir os 98 testes. Sem teste destrutivo, merge, Release ou instalação automática. [Causas e limites](INICIALIZACAO_E_DRIVE_0_10_21.md).
