# Documentação do Switch File Manager

## Referência corrente — 0.10.21 experimental

Base PR #9 (`33ae8958616436fdb1135db49a0f64e5e34fe028`), branch `codex/inicializacao-drive-0-10-21`. [Inicialização e raiz Drive](INICIALIZACAO_E_DRIVE_0_10_21.md) · [Relato recebido da 0.10.20](RESULTADOS_FISICOS_0_10_20.md) · [Cinco verificações físicas](CHECKLIST_UX_0_10_21.md). Splash com ícone oficial nativo, migração normal silenciosa e preparação Drive em segundo plano; navegação só publica listagens válidas e mantém a raiz autorizada. Testes físicos antigos 6/19 PENDENTES/SUSPENSOS. Sem merge ou Release. Cinco cenários físicos da 0.10.21 **aprovados por relato do proprietário (5/5)**; ver [registro e limites](validacao-console/v0.10.21.md). Não equivale a homologação integral. Testes antigos 6/19 suspensos, sem solicitar execução. Seções anteriores são históricas.

## Continuação prioritária — 0.10.17 experimental

Base PR #5 (`0ce57a0164bb3759a1a12609bd853ec8012cf2ab`), branch `codex/organizacao-logs-atualizacao-0-10-17`. Leia primeiro [organização, migração, atualizador e logs](ORGANIZACAO_E_LOGS_0_10_17.md). A raiz ativa é `sdmc:/switch/SwitchFileManager/`; caminhos legados citados nas etapas históricas abaixo são origens preservadas, não destinos de nova instalação. Não usar main, mesclar PRs ou publicar Release. OAuth e demais funções aprovadas permanecem; retestes físicos 6/19 ainda pendentes. A validação automática não equivale a homologação do Switch Lite.

## Entrega corrente — 0.10.16 experimental

[Correção dirigida de FTP e ordenação](CORRECAO_FTP_ORDENACAO_0_10_16.md) · [Resultado físico 0.10.15: 16/2/7](VALIDACAO_FISICA_0_10_15_FINAL.md). Preservar aprovações e retestar somente falhas 6/19. Os registros anteriores abaixo são históricos.

## Estabilização atual — 0.10.15 experimental

Comece pela [referência técnica](REFERENCIA.md) e pela [entrega da 0.10.15](ESTABILIZACAO_0_10_15.md). A fonte de verdade física é o [consolidado dos 98 testes da 0.10.14](VALIDACAO_FISICA_0_10_14_FINAL.md), preservado sem reclassificar resultados. O [inventário de menus](INVENTARIO_MENUS.md) cobre os pontos reais de UI; a [instalação Android](VERSAO_E_INSTALACAO.md#instalação-pelo-android) preserva os dados existentes. Relatórios de missões anteriores abaixo são históricos.

A apresentação oficial está no [README principal](../README.md). A candidata da Missão 3.6 usa **0.10.14 experimental**, baseada nos PRs #1 e #2 preservados; a última Release pública verificada em 05/11/2026 é **v0.10.7**. Recursos implementados, resultados no host e validação física são classificados separadamente.

## Para usar o aplicativo

| Assunto | Documento |
| --- | --- |
| Catálogo e limites, com referência ao código | [Funcionalidades](FUNCIONALIDADES.md) |
| Botões, toque e contextos | [Controles](CONTROLES.md) |
| Arquivos locais, favoritos, histórico, fila e espaço | [Armazenamento](ARMAZENAMENTO.md) |
| Conta, configuração OAuth e falha de persistência no Lite | [Google Drive — experimental](GOOGLE_DRIVE.md) |
| Correção candidata, hipóteses, algoritmo e diagnósticos do SD | [Persistência do login Drive — Missão 3](GOOGLE_DRIVE_PERSISTENCIA.md) |
| Conexão local, comandos e limites | [FTP](FTP.md) |
| Compactação, extração, inspeção e cancelamento | [ZIP](ZIP.md) |
| Restrições e falhas abertas | [Problemas conhecidos](PROBLEMAS_CONHECIDOS.md) |
| Galeria futura, somente com capturas reais | [Guia de capturas](screenshots/README.md) |

## Para continuar o desenvolvimento

| Assunto | Documento |
| --- | --- |
| Entrada para pessoa ou IA retomar o projeto | [Referência](REFERENCIA.md) |
| Módulos e dependências | [Arquitetura](ARQUITETURA.md) |
| Comandos completos, cobertura e critérios de Release | [Testes](TESTES.md) |
| Evidências da Missão 3.6 e prévias host | [Relatório 3.6](MISSAO_3_6.md) |
| Evidências anteriores da Missão 3.3 | [Relatório de validação](RELATORIO_VALIDACAO.md) |
| Base da reorganização e complemento da Missão 2 | [Auditoria](AUDITORIA.md) |
| Implementação futura, sem promessas de prazo | [Roadmap](ROADMAP.md) |
| Mudanças por versão | [Changelog](../CHANGELOG.md) e [notas 0.10.14](../release-notes/v0.10.14.md) |
| Marca e ícone que também entra no NRO | [Identidade oficial](../assets/branding/README.md) |
| Bibliotecas, créditos e licenças preservadas | [Terceiros](../third_party/README.md) |
| Histórico de apresentação e limitações externas da Missão 2 | [Relatório de entrega](MISSAO_2.md) |

Os relatórios das [Missão 1](historico/VALIDACAO_MISSAO_1.md) e [Missão 2](historico/VALIDACAO_MISSAO_2.md) ficam preservados como evidências anteriores; o relatório principal acompanha a execução atual.

## Documentação ativa e material histórico

`docs/legacy/` preserva instruções antigas, um Makefile duplicado inativo, um workflow de exemplo e o ZIP histórico v0.9.0. Consulte o [contexto desses arquivos](legacy/README.md), mas não os use para compilar a revisão atual.

`scripts/legacy/` mantém seis entradas Python de compatibilidade, ainda verificadas pelos testes. Elas só chamam a preparação atual, sem reaplicar patches ao C++. Não foram removidas nesta missão.

Para contribuir com documentação, verifique links e referências com `python3 scripts/check_docs.py` e rode a suíte em `python3 tests/run.py`. A revisão visual usa uma prévia em navegador do README; essa prévia não comprova funcionamento no Switch.

## Missão 3.1

- [Versão, NACP e cópias instaladas](VERSAO_E_INSTALACAO.md).
- [Gerenciamento de contas e OAuth](GOOGLE_DRIVE.md).
- [Ciclo compartilhado de sockets e falha FTP](FTP.md).
- [Validação anterior da Missão 3](historico/VALIDACAO_MISSAO_3.md).

O [relatório atual](RELATORIO_VALIDACAO.md) separa diagnóstico, implementação, automação e limites físicos.

## Missao 3.2

- [Downloads recuperaveis](DOWNLOADS_DRIVE.md).
- [Checklist fisico do Switch Lite](VALIDACAO_SWITCH_LITE_3_2.md).
- [Historico da Missao 3.1](historico/VALIDACAO_MISSAO_3_1.md).

Os resultados fisicos recebidos na Missao 3.2 impedem considerar a 3.1 aprovada para producao.

## Missão 3.3

- [Atualização no console, confiança e rollback](ATUALIZACOES.md).
- [Canais, homologação, merge e Releases](PROMOCAO_E_RELEASES.md).
- [Checklist físico específico](VALIDACAO_SWITCH_LITE_3_3.md).
- [Resultados anteriores da 0.10.12](historico/VALIDACAO_MISSAO_3_2_SIMULTANEIDADE.md).
