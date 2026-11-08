# Checklist físico objetivo — 0.10.18 experimental

Não executado pelo Codex no Switch Lite. Preencher pelo proprietário somente quando desejar validar a candidata. Preservar os dados existentes; não limpar cartão, credenciais ou pastas para preparar o teste.

## Preparação

Instalar os **dois** NROs do pacote em `sdmc:/switch/SwitchFileManager/` com o aplicativo fechado. Se usar leitor de microSD no Android, desligar o console antes de retirar o cartão. Conferir versão **0.10.18**, build e caminho em Sistema. Não usar FTP do próprio aplicativo para substituir seus NROs ativos. Não publicar Release nem mudar o canal para executar este roteiro.

## UX

- [ ] A tela inicial mostra **Ajuda e atalhos**, acessível por toque; o mesmo acesso existe em + Menu. Ler o guia de dois painéis e voltar com B.
- [ ] Destacar opções de Arquivos, Organização, FTP, Drive, ZIP e Sistema: a descrição acompanha o foco e permanece legível, sem executar a função.
- [ ] + mantém as cinco categorias e acrescenta Ajuda e Sair; X permanece contextual. B retorna um nível por vez, mantendo os níveis superiores.
- [ ] − abre o menu rápido. Entrar e voltar não encerra o aplicativo. Sair exige confirmação com Cancelar selecionado; cancelar mantém o trabalho.
- [ ] Os dois analógicos navegam em listas e menus, com zona morta e repetição. Usá-los juntos não gera dois saltos por leitura.
- [ ] Limpar favoritos pede confirmação: Cancelar preserva a lista; confirmar limpa somente referências. Pastas, arquivos e histórico permanecem intactos.
- [ ] Migração mostra fases; fases sem total usam indicador indeterminado. Sucesso só aparece ao concluir. Não apagar legados para este teste: a migração de origens antigas permanece sem aprovação física.
- [ ] Dados da sessão mostra versão, build, início/data/hora, UTC/offset conhecido e identificador. Códigos/caminhos ficam em Detalhes técnicos.
- [ ] Transferências diferencia FTP, conta Drive, downloads do Drive e fila local. A fila exibe origem/destino/estado sem se apresentar como fila unificada.
- [ ] Sistema → Atualizações mostra ações imediatamente: verificar, canal, novidades, consulta automática, gerenciamento e informações técnicas. Ler notas e voltar.
- [ ] Consulta atual, resultado anterior em cache, ausência de publicação e falha/rede indisponível têm mensagens distintas. Somente consulta nova concluída pode dizer que o aplicativo está atualizado. Nada é instalado automaticamente.

Durante uma operação já iniciada em uso normal, abrir o menu rápido deve preservá-la. O acesso a outra operação Drive é bloqueado nesse contexto; parar FTP pede confirmação e informa a interrupção dos clientes. Não iniciar uma transferência específica dos testes suspensos apenas para cumprir este item.

## Fora deste roteiro

**6 e 19: PENDENTES/SUSPENSOS. Não executar nem marcar como aprovados nesta missão.** Não repetir os 98 testes. Instalação/rollback real, falta de espaço, cartão corrompido, interrupção elétrica e migração de legados precisam de validação específica futura autorizada; não realizar experimentos destrutivos no cartão do proprietário.
