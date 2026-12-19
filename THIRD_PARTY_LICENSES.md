# Licenças de terceiros

O código próprio do Switch File Manager é distribuído sob a licença MIT
(veja [LICENSE](LICENSE)). Os componentes de terceiros abaixo mantêm suas
próprias licenças, todas permissivas e compatíveis com a distribuição MIT:

| Componente | Uso | Licença |
| --- | --- | --- |
| [miniz](third_party/miniz/) 3.0.0 | Compactação e extração ZIP (deflate/inflate) | Domínio público / Unlicense (declaração nos próprios arquivos) |
| [stb_truetype](third_party/stb/stb_truetype.h) 1.26 | Rasterização da fonte do sistema | MIT ou domínio público (escolha do usuário; declaração no próprio arquivo) |
| [libnx](https://github.com/switchbrew/libnx) | Biblioteca de sistema do homebrew (vinculada no build) | ISC (permissiva) |
| devkitPro / devkitA64 | Ferramentas de compilação (não incorporadas ao binário) | Licenças próprias das ferramentas |

Detalhes das cópias incorporadas estão em
[third_party/README.md](third_party/README.md). Nenhuma biblioteca GPL ou
proprietária (como UnRAR) faz parte do build.
