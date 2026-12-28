# Acabamento visual e acessos — 0.10.20 experimental

Base exata PR #8, `190b618d05accefc584b59035b2fb3299f3b052d`, branch `codex/acabamento-visual-0-10-20`. O [relato físico 0.10.19](RESULTADOS_FISICOS_0_10_19.md) aprova cinco verificações de UX e solicita dois ajustes. Não houve merge, Release, exclusão de versões, instalação ou reescrita de histórico. [Checklist mínimo](CHECKLIST_UX_0_10_20.md).

## Acesso à ajuda

`navigation::sections` passa de sete para seis entradas. Arquivos e pastas, Transferências, Organização, Sistema e Sobre mantêm índices 0–4; Sair ocupa o índice 5. O dispatch e os testes usam essa sequência. Ajuda permanece somente no botão visível da tela inicial, com a mesma área de toque. O menu rápido mantém Drive, FTP e Sair; nenhuma entrada de ajuda foi acrescentada.

`Guide`, seu conteúdo em cartões, B por nível, botões/toque e ambos analógicos permanecem intactos. A ajuda contextual dos menus também é preservada. Não foi removida a implementação interna para eliminar a entrada duplicada.

## Causa e componente novo

O cartão anterior fixava **1080×580**, sete linhas e rodapé em posições absolutas, independentemente do texto. Mostrava Página 1/1, título Aguarde distante e uma descrição técnica para total desconhecido. Ajustar apenas a mensagem do Drive manteria a causa nos demais chamadores.

`OperationPanel` agora mede a maior linha e quebra o conteúdo na largura disponível, entre **680 e 820 px**. A altura acompanha título, linhas efetivas, indicador e ações existentes. O cartão fica centralizado em 1280×720, com margens de 24–32 px. Título usa 34 px; mensagem principal, 26 px; secundária, 21 px com contraste reforçado. Não foi criado seletor de escala ou tema novo.

A listagem do Drive usa exatamente:

- **Google Drive**
- **Preparando seus arquivos para exibição**
- **Carregando informações do Google Drive...**
- **B — Cancelar**, somente quando o callback de rede está atendendo entrada cooperativa.

Antes desse callback, a etapa não anuncia B. Conexão/restauração, análise, exclusão, renomeação, criação de pasta e verificação de executáveis recebem títulos/mensagens próprios. A migração usa o mesmo desenho, mantendo fases, totais e callback anteriores. O atualizador preserva seu diálogo de ações/resultado e o serviço já aprovado.

Quatro pontos discretos indicam atividade por tempo monotônico; não há espera artificial, porcentagem inventada ou gravação extra. O limite de atualização de 80 ms permanece. Total conhecido usa barra/percentual e contadores reais. Textos longos são paginados em até seis linhas por página; contador e setas aparecem somente com mais de uma página. Detalhes técnicos da transferência continuam por ZR, fora da apresentação principal.

`PanelLayout` e `PanelControls` fornecem as mesmas áreas para desenhar e interpretar toque. Saíram as coordenadas fixas de cancelamento, pausa e setas no main.cpp. B/X, cancelamento cooperativo, callbacks, autorização e integridade continuam com a lógica existente. O download mantém estado, velocidade, bytes e tentativas; motivos técnicos continuam nos detalhes e no resultado da operação.

## Testes e evidências

Testes de host percorrem textos PT-BR/acento/longos, estados com/sem cancelamento, progresso conhecido/desconhecido, centralização, limites, áreas não sobrepostas, conteúdo integral, ausência de Página 1/1 e animação restrita aos pontos. O frontend real verifica B/toque no callback, preservação dos painéis/arquivos fictícios, remoção da entrada duplicada, acesso inicial, seis índices, saída confirmada e demais regressões.

```bash
python3 -m unittest discover -s tests -p test_ux.py
python3 -m unittest discover -s tests -p test_frontend.py
python3 tests/run.py --nro SwitchFileManager.nro
python3 scripts/menu_inventory.py --check
python3 scripts/check_docs.py
```

Compilação real dos dois NROs pelo ambiente devkitPro/libnx configurado; CI independente valida NRO/ASET/NACP, versão/build, ícone oficial, hashes e ZIP. `ci_build.sh` mantém pipefail ao registrar a suíte e gera um TXT a partir do resultado e dos bytes empacotados. O artefato **SwitchFileManager-relatorio** torna esse TXT baixável pelo GitHub, sem apresentar caminhos `/workspace` como links públicos. O relatório não presume conclusão global antes do upload; a conclusão final e a reconferência dos downloads ficam no PR.

Resultados, tempos, SHA do commit e hashes finais constam no PR/TXT do Actions. Os testes e prévias do host não homologam display, fonte compartilhada, toque ou comportamento do SD no Lite. A 0.10.20 ainda exige somente o checklist físico mínimo; os testes antigos 6/19 continuam suspensos. Motores FTP/Drive/ZIP, conta, credenciais, dados, dois painéis, ícone, logs e atualizações foram preservados.

## Prévias do renderer real no host

Fonte DejaVu de QA, dados fictícios, 1280×720; não são fotografias do console.

![Drive com textos aprovados e cancelamento cooperativo](../validacao/ux20/preview-busy.png)

![Outra espera sem cancelamento anunciado](../validacao/ux20/preview-other-wait.png)

![Progresso de download com total conhecido](../validacao/ux20/preview-progress.png)

![Menu com seis entradas e Sair](../validacao/ux20/preview-menu.png)

![Ajuda preservada na tela inicial](../validacao/ux20/preview-main-help.png)

## Fora desta missão

Lançamento definitivo, reformulação pública da main e retirada de Releases antigas continuam como diretriz futura, sem execução. Nenhuma funcionalidade futura foi incluída para encobrir os dois ajustes pedidos.
