# Licenças de terceiros

O código próprio do Switch File Manager é distribuído sob a licença MIT
(veja [LICENSE](LICENSE)). Os componentes de terceiros abaixo mantêm suas
próprias licenças:

| Componente | Uso | Licença |
| --- | --- | --- |
| [miniz](third_party/miniz/) 3.0.0 | Compactação e extração ZIP (deflate/inflate) | Domínio público / Unlicense (declaração nos próprios arquivos) |
| [stb_truetype](third_party/stb/stb_truetype.h) 1.26 | Rasterização da fonte do sistema | MIT ou domínio público (escolha do usuário; declaração no próprio arquivo) |
| [libnx](https://github.com/switchbrew/libnx) | Biblioteca de sistema do homebrew (vinculada no build) | ISC (permissiva) |
| devkitPro / devkitA64 | Ferramentas de compilação (não incorporadas ao binário) | Licenças próprias das ferramentas |
| [UnRAR](https://www.rarlab.com/rar/unrarsrc-7.3.3.tar.gz) 7.3.3 (opcional, `SFM_WITH_RAR`) | Extração RAR local | Licença própria da RARLAB (freeware; uso livre para lidar com arquivos RAR, proibido recriar o algoritmo de compressão) — texto completo em [patches/unrar/LICENSE.txt](patches/unrar/LICENSE.txt); a biblioteca **não** é MIT e não faz parte do código próprio licenciado sob MIT |

Detalhes das cópias incorporadas estão em
[third_party/README.md](third_party/README.md). Nenhuma biblioteca GPL faz
parte do build. A UnRAR só entra nos builds compilados com
`SFM_UNRAR_DIR` (o CI oficial baixa o tarball da RARLAB, confere o
SHA-256 e aplica o patch somente-leitura de
[patches/unrar/](patches/unrar/)); builds sem essa variável não contêm
código RAR.
