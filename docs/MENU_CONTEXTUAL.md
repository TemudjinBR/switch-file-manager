# Menu global e contextual — Missão 3.6

## Revisão corrente — 0.11.0 (homologação)

Otimização de comandos em 19/12/2026: **X é um menu único** — ações do item/seleção (Copiar, Mover, Renomear, Compactar/Extrair ZIP, Propriedades, Desmarcar tudo, **Excluir por último**) seguidas das ações da pasta (Nova pasta, Ordenar e buscar, Propriedades da pasta atual, Ver o que ocupa espaço, Atualizar lista e tamanhos, Selecionar tudo, Estado do índice), sempre presentes, sem modo oculto. Duplicidades removidas: conta do Drive sem itens repetidos nem “Voltar”; `propsMenu` morto apagado; Nova pasta/analisador só no X; “Atualizar as listas” fora de Ordenar; “Atividades e direções” removido de Transferências (Drive primeiro, depois Downloads, FTP, Fila); Sistema com Atualizações, Versão e diagnósticos e Migração e logs; rótulos únicos (“Ordenar e buscar”, “Opções de seleção”); diálogos de escolha (extrair/compactar) respeitam o foco inicial pedido, confirmações destrutivas continuam com Cancelar focado. Mapa completo antes/depois em `mapa-menus.md` no registro do projeto.

0.17.6: **+ só sai do aplicativo** (com confirmação). Fila de cópias, Favoritos e histórico e Opções de seleção foram para o X (ações da pasta); Downloads do Google Drive para − Início › Google Drive; Sobre para Configurações. A matriz abaixo é histórica.

0.17.3 (substituído pela 0.17.6): + tem só o que não tem outro lugar: **Fila de cópias e movimentos**, **Downloads do Google Drive**, **Favoritos e histórico**, **Opções de seleção**, **Configurações**, **Sobre** e **Sair do aplicativo**. Drive, FTP e Liberar espaço ficam no Início; ordenar, buscar, nova pasta, propriedades e atualizar ficam no X; R3 alterna microSD / Drive. Ajuda e atalhos permanece somente no botão inicial; guia e ajuda contextual preservados. − é **Conexões** (Drive e FTP, sem Sair — sair fica no +); B retorna um nível. Cancelar continua padrão. [Acabamento visual](historico/ACABAMENTO_VISUAL_0_10_20.md) · [Relato físico 0.10.19](historico/RESULTADOS_FISICOS_0_10_19.md) · [Checklist mínimo](historico/CHECKLIST_UX_0_10_20.md). Testes físicos antigos 6/19 suspensos; roteiros históricos abaixo não são pedidos de reteste.

## Matriz de entrada

| Contexto nos dois painéis | + Menu | X Ações |
| --- | --- | --- |
| SD ou Drive, pasta vazia, sem foco/marcações | Cinco categorias + Sair | Ações da pasta (Nova pasta, Ordenar e buscar, Propriedades da pasta, Ver o que ocupa espaço, Atualizar, Selecionar tudo) |
| Um arquivo/pasta local | Cinco categorias + Sair | Copiar, Mover, Renomear, Compactar em ZIP, Propriedades, Excluir + ações da pasta |
| Um ZIP local | Cinco categorias + Sair | Mesmas ações, com Extrair ZIP no lugar de Compactar em ZIP |
| Vários arquivos/pastas locais | Cinco categorias + Sair | Copiar, Mover, Compactar em ZIP, Propriedades, Desmarcar tudo, Excluir + ações da pasta |
| Vários ZIPs locais | Cinco categorias + Sair | Copiar, Mover, Desmarcar tudo, Excluir, Extrair ZIP (todos os selecionados) |
| Um item Drive | Cinco categorias + Sair | Copiar, Renomear, Propriedades, Excluir + ações da pasta |
| Vários itens Drive | Cinco categorias + Sair | Copiar, Propriedades, Desmarcar tudo, Excluir + ações da pasta |

Um destaque inicial automático não equivale a foco contextual. Mover o cursor, tocar ou marcar atribui foco. Marcações têm prioridade sobre o cursor; abrir/fechar menus não as altera. Recarga por modificação externa invalida a seleção e cancela o contextual se necessário.

## Inventário antes/depois

| Antes: patch sobre 0.10.13 | Agora: 0.10.15 |
| --- | --- |
| + encerrava; − abria nuvem | + Menu global; − Sair com confirmação |
| X sem alvo abria quatro categorias | X sem alvo apenas orienta; menu independente em + |
| Raiz: Arquivos e pastas, Transferências, Organização, Sistema | Raiz: Arquivos e pastas, Transferências, Organização, Sistema, Sobre |
| Sistema: Atualizações, Configurações do atualizador, Versão e diagnósticos, Sobre | Sistema: Atualizações, Versão e diagnósticos |
| Configurações e Atualizações abriam a mesma tela | Duplicação removida; configurações reais continuam dentro de Atualizações |
| Alternar SD/Drive dependia de − ou menu da conta | Arquivos e pastas oferece alternância explícita; menu da conta preservado |
| Drive oferecia Mover, rejeitado na execução | Mover remoto não é oferecido; cópia permanece |
| Sobre usava 48×48 com paleta ampliada | Arte oficial RGB888 256×256 nativa, sem quantização |

Até a 0.17.2 o + tinha Painel atual (alternar microSD/Drive, espaço, caminho), Transferências (Drive e conta, downloads, FTP, fila) e Organização (ordenar, favoritos, seleção, atualizar, liberar espaço). Na 0.17.3 essas repetições saíram: cada função ficou em um lugar só (Início, X, R3 ou o próprio +).
+ **Sistema:** Atualizações, Versão e diagnósticos (caminho do NRO e busca somente leitura de cópias), Migração e logs.
+ **Sobre:** nome, descrição, autor, versão/build incorporados, canal de atualizações, URL; abaixo, apoio opcional com Pix original. Não há Pix/Doação/Apoio na raiz ou Sistema.

## Preservação e limites

A/B/Y/L/R, direção, toque, ZL+Y e ZL+X são mantidos. ZIP usa os motores existentes; múltiplos ZIPs têm pastas exclusivas por arquivo e validação de caminhos/CRC. Excluir mantém confirmação. FTP fica na porta 2121. Credenciais, manter conectado, desconectar/reconectar e dados legados não são modificados por esta missão.

− pede confirmação, sinaliza cancelamento cooperativo e encerra os serviços na saída normal. Recusar não altera tarefas/seleção. A fila local não persiste entre execuções; downloads Drive preservam recuperação existente, sem alegar retomada de upload. + durante operação síncrona aguarda retorno seguro. Teclado do sistema e auxiliar transacional têm regras próprias. [Controles](CONTROLES.md).

## Checklist no Switch Lite

O checklist completo abaixo é histórico da Missão 3.6. Para esta correção usar a [lista curta dirigida](historico/ESTABILIZACAO_0_10_15.md#reteste-físico-dirigido), preservando as 81 aprovações existentes.

**Todos os itens abaixo: PENDENTE DE TESTE FÍSICO.** Instalar conforme [guia Android](VERSAO_E_INSTALACAO.md).

1. Conferir 0.10.14, build do manifesto, caminho NRO e rodapé + Menu / X Ações / − Sair. Se divergirem, diagnosticar cópias antes de qualquer remoção.
2. **+** abre as cinco categorias, na ordem correta, nos dois painéis, SD/Drive, pasta vazia, zero/um/vários marcados. B e + preservam marcações ao retornar.
3. X sem foco somente orienta; com arquivo, pasta, ZIP e múltiplos apresenta a matriz acima. Renomear nunca aparece para múltiplos; Drive não oferece Mover/ZIP.
4. A/B/Y/L/R, ZL/ZR, ZL+Y, ZL+X, direção e toque: testar seleção, abertura e limites dos botões inferiores.
5. SD↔Drive pela nova rota; repetir login, manter conectado, desconectar/reconectar, navegação/cópia fictícia. Não apagar credenciais.
6. Abrir fila local, FTP isolado/antes/depois do Drive e downloads recuperáveis; manter limitações físicas anteriores registradas.
7. − ocioso e durante cópia fictícia, ZIP, login, FTP com cliente e worker de atualização: primeiro recusar, depois confirmar; conferir sincronização, arquivos pessoais intactos e reabertura. Não interromper instalação do auxiliar.
8. **+** durante download: pedido aguarda retorno seguro; pausar/continuar/cancelar existentes funcionam. Queda de rede/retomada continuam exigindo validação física própria.
9. Sobre na quinta entrada, ausente de Sistema; comparar ícone com arte oficial, proporção e texto; conferir canal de atualizações e build reais, retorno por botão/toque.
10. Escanear QR com outro aparelho **sem confirmar pagamento**: nome original, valor livre, quiet zone legível; apoio opcional abaixo das informações do app.
11. Conferir duplicados inclusive ocultos em modo somente leitura, NACP/build/SHA-256; nenhum NRO/configuração deve ser apagado automaticamente.

## Evidências reproduzíveis

+ [Política de entrada](../include/ui/navigation.h), [contexto](../include/ui/context_actions.h), [integração](../src/app/main.cpp).
+ [Desenho do Sobre](../src/ui/about_view.cpp), [renderer](../src/ui/renderer.cpp), [gerador RGB](../scripts/generate_about_icon.py).
+ [Arte original](../assets/icon.jpg), [QR original](../assets/pix_doacoes.svg), [matriz embarcada](../include/ui/pix_qr.h).
+ [Testes executáveis](../tests/test_navigation.py), [contexto](../tests/test_context_menu.py), [relatório e prévia host](historico/MISSAO_3_6.md).
