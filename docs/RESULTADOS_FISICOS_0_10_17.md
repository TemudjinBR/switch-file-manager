# Resultados físicos informados — 0.10.17 experimental

Fonte: relatório `MISSAO_CODEX_SFM_01017.txt`, fornecido pelo proprietário em **08/11/2026**. Esta tabela registra o relato recebido; o executor não repetiu os testes em um console.

| Teste relatado | Resultado | Limite ou melhoria pedida |
| --- | --- | --- |
| 0 — inicialização | Funcionou | Não equivale à aprovação completa do aplicativo. |
| 1 — verificação da migração | Funcionou | Faltava mensagem simples de sucesso/erro. |
| 2B — favoritos e histórico | Preservados | Faltava Limpar favoritos com confirmação. |
| 3 — raiz e subpastas | Criadas corretamente | As pastas legadas haviam sido apagadas manualmente: migração de origens legadas **não foi testada em hardware**. |
| 4A — sessão na interface | Incompleta | Faltavam versão, build, data e hora na tela. |
| 4B — logger | Funcionou, errno=0 | Não generalizar para falhas/SD cheio. |
| 5 — reinicialização/persistência | Funcionou | Progresso sem fases/indicador real. |
| Registros de download | Três aberturas sem erros | Navegação entre FTP, Drive e filas confundia. |
| Interface do atualizador | Funcionamento básico aprovado | Ações ficavam após uma página técnica. |
| 7A / 7B | Canais e navegação/retorno funcionaram | Sem aprovação de instalação de atualização. |
| 8 | Consulta manual funcionou | Melhorar linguagem e estados. |
| 9A / 9B | Canal e consulta automática preservados ao reiniciar | Não alterar escolhas do usuário. |
| 10A / 10B | Notas/novidades e retorno funcionaram | Preservar o recurso. |
| 11 | Encerramento seguro funcionou | Preservar encerramento dos serviços. |
| 12 | Nova sessão e logs após reinício funcionaram | Melhorar informações exibidas. |

## Suspensão expressa

Os testes antigos **6 (ordenação por tamanho)** e **19 (persistência/visibilidade de arquivo FTP após reinício)** continuam **PENDENTES/SUSPENSOS**, por instrução do proprietário. A reprovação anterior não foi transformada em aprovação. Logs de integridade e testes host não substituem a revalidação física.

Não executar esses testes em nome do proprietário nem incluí-los como obrigação no checklist desta missão. O gerador de fixtures e os relatórios antigos são preservados como histórico, mas o workflow desta revisão publica o checklist UX atual, sem convocar os retestes suspensos.

O relato não homologa FAT32/exFAT, migração de dados legados, instalação transacional real, recuperação elétrica ou todas as funcionalidades do projeto. Os resultados de versões anteriores permanecem nos documentos históricos, sem reclassificação.
