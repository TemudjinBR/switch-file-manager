# Controles e navegação — 0.17.0

Onde foi parar o antigo menu do + (0.17.6): **Fila de cópias e movimentos**, **Favoritos e histórico** e **Opções de seleção** → X (ações da pasta); **Downloads do Google Drive** → − Início › Google Drive; **Sobre o Switch File Manager** → − Início › Configurações; **Configurações** continua no Início.

B em quatro níveis e seleção/navegação foram aprovados no relato físico da 0.10.15. A 0.10.20 preserva os controles aprovados e deixa a ajuda somente na tela inicial. Testes antigos 6/19 estão suspensos; o [relato 0.10.19](historico/RESULTADOS_FISICOS_0_10_19.md) registra as aprovações mais recentes. A política compartilhada está em [navigation.h](../include/ui/navigation.h), integrada por `handleInput`, `dispatch` e pelo rodapé em [main.cpp](../src/app/main.cpp).

Inicialização 0.10.21: splash e verificação bem-sucedida não pedem A/B. Preparação Drive ocorre em segundo plano; ao abrir Drive durante essa preparação, B cancela a espera cooperativamente sem apagar a conta. B na raiz Drive permanece nela, sem requisição de pasta ancestral; falhas de listagem conservam a pasta anterior. [Detalhes](historico/INICIALIZACAO_E_DRIVE_0_10_21.md).

## Tela principal

| Entrada | Ação |
| --- | --- |
| + | Sair do aplicativo, com confirmação (desde a 0.17.6). Dentro de um menu, fecha os menus e pergunta. Durante cópia, extração ou download, só avisa que é preciso terminar ou parar com B. Não altera seleção. |
| X | Menu único de ações: do item/seleção (Copiar, Mover, Renomear, Compactar/Extrair ZIP, Propriedades, Desmarcar tudo, Excluir por último) seguidas das ações da pasta (Nova pasta, Ordenar e buscar, Propriedades da pasta atual, Ver o que ocupa espaço, Atualizar lista e tamanhos, Selecionar tudo, Estado do índice), sempre presentes. |
| − | Tela Início, de qualquer menu (sair fica no +). Durante uma cópia ou instalação, abre "Durante a operação" sem cancelar nada. |
| A / B | Abrir item / subir à pasta superior. Na raiz, B permanece nela. |
| Y | Marcar/desmarcar item e avançar foco, quando possível. |
| ZL + Y | Opções de seleção: todos, arquivos, pastas, inverter, limpar. Também em + → Organização → Opções de seleção. |
| ZL + X | Propriedades detalhadas do item ou da seleção. |
| L ou R | Alternar painel ativo, preservando o contexto próprio de cada painel. |
| ← / → | Ativar painel esquerdo / direito. |
| ↑/↓ ou qualquer analógico vertical | Mover foco; manter pressionado repete após atraso. |
| ZL / ZR isolados | Página acima / abaixo. |

Rodapé tátil: **A Abrir, B Voltar, Y Marcar, X Ações, + Sair, − Início** (no topo: botões de toque Início, Adicionar e Ajuda) ([L]/[R] ficam no cabeçalho dos painéis). Usa a mesma política dos comandos físicos. Para SD↔Drive: **R3** (clique do analógico direito) alterna no painel ativo preservando a última pasta de cada origem; também **− → Google Drive** (tela Início). B volta um nível em todos os menus; não há itens “Voltar” duplicando o B.

## Menus, Sobre e toque

- ↑/↓ ou analógico vertical navegam entre opções/páginas; ←/→ ou ZL/ZR mudam página. A avança páginas do corpo antes de confirmar uma opção visível. O indicador informa a página; os botões permanecem visíveis.
- **B retorna exatamente um nível** do menu global. B na raiz fecha para os painéis. O foco/seleção de cada nível permanece; abrir o menu não desmarca arquivos. Diálogo de uma ação pode cancelar somente essa ação.
- **+** fecha a cadeia de modais e solicita o menu global; nunca equivale a sair.
- − abre a tela Início, sem Sair — sair fica no +, com confirmação e Cancelar padrão.
- Sobre: A/B/X ou botão Voltar retornam; + retorna ao menu global; − abre a tela Início.
- Toque em opção executa; fora do modal cancela. Arrastar rola listas longas.
- Primeiro toque atribui foco/ativa painel; tocar novamente no mesmo item focado abre. Arrastar a lista não altera automaticamente o foco. Não há temporizador de duplo clique.

Abrir/fechar o menu não limpa marcações. Recarregar a pasta, ou detectar alterações FTP que exigem recarga, pode invalidá-las; o contextual cancela se seu alvo mudou.

## Operações em andamento

B solicita cancelamento nas operações que o consultam; FTP fica em Início › Computador (FTP), com confirmação; Y não inicia nem para FTP durante operações. Download Drive mantém X/toque Pausar/Continuar e B/toque Cancelar. ZR abre os detalhes completos do progresso/erro. Durante login/espera Drive, ZR também mostra detalhes quando disponíveis.

Durante cópia, ZIP ou requisição Drive síncrona, + registra o pedido e abre o menu quando a operação devolve controle, sem interromper uma gravação. − abre "Durante a operação" sem cancelar; Sair (no +) exige confirmação, sinaliza cancelamento cooperativo e espera o retorno antes de encerrar serviços. Etapas já concluídas não são desfeitas. E/S SD, DNS e operações que não consultam progresso podem atrasar a resposta; não se promete saída instantânea.

No login por navegador, B/toque cancelam; + cancela apenas esse diálogo e pede menu; − abre a tela Início; a saída confirmada encerra o servidor local. A conta anterior é preservada pelo fluxo OAuth existente. O teclado do sistema e o Homebrew Menu são interfaces externas ao aplicativo: seus atalhos próprios não são remapeados. A transação do auxiliar não recebe atalho para interrupção no meio da instalação.

A fila local é somente em memória e a saída avisa que tarefas ainda não executadas não serão salvas. Downloads recuperáveis usam seus checkpoints existentes. Isso não transforma FTP/Drive/fila local em um motor unificado. [Matriz contextual e checklist](MENU_CONTEXTUAL.md).

## Ajuda e direção

Ajuda e atalhos é tocável somente na tela inicial, com guia interno de nove assuntos. Ambos analógicos funcionam em listas/modais, sem soma de movimentos. Zona morta 11000/32767, atraso inicial 300 ms e repetição 75 ms. O direcional tem prioridade. Descrições curtas acompanham o foco; páginas preservam textos extensos. [Acabamento da revisão](historico/ACABAMENTO_VISUAL_0_10_20.md).

A ajuda atual usa cartões e capítulos. B volta do capítulo ao índice antes de fechar; toque e dois analógicos navegam. Painéis de operação usam ←/→ ou setas tocáveis para textos longos; X pausa somente downloads Drive, e B cancela apenas quando indicado. Não há comando Y/FTP nessas telas.

Carregamentos usam cartões compactos. B — Cancelar aparece somente no callback cooperativo; antes dele não há promessa de cancelamento. Setas/contador aparecem apenas com conteúdo suficiente para mais de uma página. As áreas desenhadas dos botões são as mesmas usadas no toque. A listagem Drive usa os textos aprovados, sem Página 1/1 ou atalhos alheios.
