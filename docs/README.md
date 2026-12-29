# Documentação do Switch File Manager

Versão atual: **0.17.2** (teste; a estável é a 0.16.0). O que o app faz e o estado dos testes estão no
[README principal](../README.md).

## Para usar

| Assunto | Documento |
| --- | --- |
| Instalar jogos, conferir arquivos, jogos instalados e saves | [Instalação de jogos](INSTALACAO_JOGOS.md) |
| Catálogo de funções e limites | [Funcionalidades](FUNCIONALIDADES.md) |
| Botões, toque e contextos | [Controles](CONTROLES.md) |
| Menu X (ações do item e da pasta) | [Menu contextual](MENU_CONTEXTUAL.md) |
| Arquivos locais, favoritos, histórico, fila e espaço | [Armazenamento](ARMAZENAMENTO.md) |
| Conectar e liberar arquivos no Google Drive | [Google Drive](GOOGLE_DRIVE.md) |
| Downloads do Drive com retomada | [Downloads do Drive](DOWNLOADS_DRIVE.md) |
| FTP na rede local | [FTP](FTP.md) |
| Compactar e extrair ZIP | [ZIP](ZIP.md) |
| Atualização pelo próprio app | [Atualizações](ATUALIZACOES.md) |
| Versão, pasta de instalação e cópias antigas | [Versão e instalação](VERSAO_E_INSTALACAO.md) |
| Restrições e falhas conhecidas | [Problemas conhecidos](PROBLEMAS_CONHECIDOS.md) |

## Para quem mantém o código

| Assunto | Documento |
| --- | --- |
| Ponto de partida para retomar o projeto | [Referência](REFERENCIA.md) |
| Módulos e dependências | [Arquitetura](ARQUITETURA.md) |
| Como rodar os testes e o que cobrem | [Testes](TESTES.md) |
| Canais estável e experimental, publicação | [Versões e publicação](PROMOCAO_E_RELEASES.md) |
| Todas as telas e mensagens do app | [Inventário de menus](INVENTARIO_MENUS.md) |
| Persistência do login do Drive | [Persistência do Drive](GOOGLE_DRIVE_PERSISTENCIA.md) |
| Auditoria e relatório de validação | [Auditoria](AUDITORIA.md) e [Relatório](RELATORIO_VALIDACAO.md) |
| Mudanças por versão | [Changelog](../CHANGELOG.md) e [notas da v0.16.0](../release-notes/v0.16.0.md) |
| Bibliotecas e licenças | [Terceiros](../third_party/README.md) |

## Histórico

Relatórios de missões, checklists e resultados físicos das versões 0.10.x
ficam em [historico/](historico/VALIDACAO_MISSAO_1.md). Instruções antigas e
o ZIP v0.9.0 ficam em [legacy/](legacy/README.md); não use esses arquivos
para compilar a versão atual.

Para conferir links: `python3 scripts/check_docs.py`. Suíte completa:
`python3 tests/run.py`.
