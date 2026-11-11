# Relato físico recebido — 0.10.18 experimental

Fonte: `SFM_0.10.18_RELATORIO_E_MISSAO_CORRECOES.txt`, proprietário, 08/11/2026. Base PR #7, commit `72ca843de6c592013dd2de1811d7d9fddfc5c640`. Este registro preserva o relato; não é teste feito pelo Codex.

| Teste desta rodada de UX | Resultado informado | Ressalva |
| --- | --- | --- |
| 1 — Ajuda contextual | Funcionou | Texto pequeno e pouco contraste |
| 2 — Ajuda e atalhos | Funcionou | Visual desorganizado; refazer a apresentação |
| 3 — Menu rápido | Parcial | Conta Drive só reconhecida após acesso pelo menu central; auditar atalhos |
| 4 — Analógico direito | Funcionou | Aprovação preservada |
| 5 — Limpar favoritos | Funcionou | Aprovação preservada |
| 6 — Migração e sessão | Funcionou | Não aprova migração física de origens legadas |
| 7 — Atualizador | Funcionou | Mensagem de ausência de atualização correta |
| 8 — Navegação e estabilidade | Funcionou com ressalva | Carregamentos com indicação FTP indevida e cortes |

Não generalizar os oito resultados para ausência de defeitos, aprovação de todas as funções ou homologação para produção. O teste **6 desta rodada de UX** não é o teste antigo de ordenação por tamanho.

**Testes físicos antigos 6 (ordenação por tamanho) e 19 (FTP/persistência): PENDENTES/SUSPENSOS.** Não executar, solicitar nem marcar como aprovados. O CI utiliza somente dados fictícios e não altera essa situação.

O relato anterior informa que origens legadas haviam sido removidas manualmente; migração dessas origens continua sem validação física. [Correções candidatas](CORRECOES_UX_0_10_19.md) e [checklist físico curto](CHECKLIST_UX_0_10_19.md).
