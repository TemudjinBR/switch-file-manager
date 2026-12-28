# Checklist físico focado — 0.10.19 experimental

Ainda não executado no Switch Lite. Usar somente se o proprietário decidir validar esta candidata. Não repetir os 98 testes, limpar cartão, apagar credenciais, excluir versões antigas ou iniciar testes destrutivos.

- [ ] Com o aplicativo fechado, instalar o par principal/auxiliar do ZIP em `sdmc:/switch/SwitchFileManager/`, preservando dados e subpastas. Se usar leitor de SD, desligar o console antes de retirar o cartão. Conferir versão 0.10.19, build e caminho em Sistema.
- [ ] Destacar opções no menu principal, arquivos, ZIP, Drive e atualizador: descrição maior, título e ação distintos, contraste e texto completos. Cancelar continua selecionado nas confirmações.
- [ ] Abrir Ajuda pela tela inicial e pelo +: categorias em cartões, comandos destacados e capítulos legíveis. Navegar por botões, dois analógicos e toque; mudar páginas longas; B volta ao índice antes de sair.
- [ ] Com a conta previamente salva e Manter conectado já ativado, abrir **primeiro por −**, antes do menu central. O estado deve refletir a restauração; abrir o painel não deve pedir OAuth nem alternar de volta ao SD ao repetir. Falha de rede deve preservar a conta e permitir reconexão explícita.
- [ ] Sem iniciar transferência, conferir estado do FTP no menu rápido. Voltar/Cancelar não deve iniciar ou parar o servidor. Sair exige confirmação. Não enviar arquivos para cumprir este item.
- [ ] Em uso normal, abrir pasta do Drive e observar carregamento: nada de `Y iniciar/parar FTP`; somente controles disponíveis. Nomes e mensagens extensos devem estar completos ou acessíveis por páginas. Mudar página não cancela; B cancela apenas quando indicado.
- [ ] Conferir que analógico direito, seleção ZL+Y, B por nível, sessão/logs, favoritos e atualizações continuam acessíveis. Não é necessário repetir os testes físicos já aprovados nem instalar uma atualização real.

**Testes físicos antigos 6 (tamanho) e 19 (FTP/persistência): PENDENTES/SUSPENSOS. Não executar nem solicitar nesta missão.** Migração real de origens legadas, instalação/rollback e interrupção elétrica continuam fora deste roteiro.

Preservar as aprovações do [relato físico 0.10.18](RESULTADOS_FISICOS_0_10_18.md). Nenhum merge, Release ou instalação automática foi autorizado.
