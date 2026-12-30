# Licenças de terceiros

O código próprio do Switch File Manager é distribuído sob a licença MIT
(veja [LICENSE](LICENSE)). Os componentes de terceiros abaixo mantêm suas
próprias licenças:

| Componente | Uso | Licença |
| --- | --- | --- |
| [miniz](third_party/miniz/) 3.0.0 | Compactação e extração ZIP (deflate/inflate) | Domínio público / Unlicense (declaração nos próprios arquivos) |
| [QR Code generator](third_party/qrcodegen/) (Project Nayuki, C) | Desenha o QR code que o celular lê para abrir o endereço de envio | MIT (aviso no topo dos próprios arquivos) |
| [stb_truetype](third_party/stb/stb_truetype.h) 1.26 | Rasterização da fonte do sistema | MIT ou domínio público (escolha do usuário; declaração no próprio arquivo) |
| [Tinfoil](https://github.com/Adubbz/Tinfoil) / [TinWoo](https://github.com/hax4dazy/TinWoo) (arquivos com cabeçalho de Adubbz) | Motor de instalação de jogos NSP/NSZ/XCI/XCZ, em [third_party/tinwoo](third_party/tinwoo/) | MIT (Copyright (c) 2017-2018 Adubbz) — texto em [third_party/tinwoo/LICENSE](third_party/tinwoo/LICENSE) |
| [libusbhsfs](https://github.com/DarkMatterCore/libusbhsfs) (versão ISC, sem ntfs-3g/lwext4; NTFS/EXT lidos pelo código próprio em `src/storage/rofs`) | HD e pendrive pela porta USB, em [third_party/libusbhsfs](third_party/libusbhsfs/) | ISC (Copyright (c) 2020-2023 DarkMatterCore; 2020-2021 XorTroll) — texto em [third_party/libusbhsfs/LICENSE_ISC.md](third_party/libusbhsfs/LICENSE_ISC.md) |
| FatFs R0.16 (incluída na libusbhsfs) | Sistemas de arquivos FAT32 e exFAT do HD/pendrive | Licença FatFs de ChaN (estilo BSD de 1 cláusula; texto no cabeçalho de `third_party/libusbhsfs/source/fatfs/ff.c`) |
| `usb_comms` do libnx, versão com tempo limite do Tinleaf/TinWoo | Instalação pelo cabo USB, em [third_party/usbcomms](third_party/usbcomms/) | ISC (Copyright 2017-2018 libnx Authors) — texto em [third_party/usbcomms/LICENSE_libnx.md](third_party/usbcomms/LICENSE_libnx.md) |
| libcurl (portlibs devkitPro, vinculada no build) | Instalar jogos por link (HTTP/HTTPS) | Licença curl (MIT/X) |
| zstd (portlibs devkitPro, vinculada no build) | Descompressão de NSZ/XCZ | BSD |
| mbedtls (portlibs devkitPro, vinculada no build) | Conferência RSA-PSS da assinatura dos NCAs | Apache 2.0 |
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
