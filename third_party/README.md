# Dependências incorporadas

| Dependência | Uso | Licença e origem da cópia |
| --- | --- | --- |
| `miniz/miniz.c`, `miniz/miniz.h` | ZIP/deflate/inflate | Cabeçalho identifica miniz 3.0.0; declaração de domínio público/Unlicense nos próprios arquivos |
| `stb/stb_truetype.h` | Rasterização da fonte do sistema | stb_truetype 1.26; opções MIT/domínio público no próprio arquivo |
| `qrcodegen/qrcodegen.c`, `qrcodegen/qrcodegen.h` | QR code do assistente Adicionar arquivos | MIT (Project Nayuki), cópia sem alterações do commit 9a217d4 de nayuki/QR-Code-generator (pasta `c/`) |
| `libusbhsfs/` | HD e pendrive pela porta USB (FAT32/exFAT) | ISC (`LICENSE_ISC.md`), cópia do commit 3b897ed do repositório DarkMatterCore/libusbhsfs só com a parte ISC: sem ntfs-3g e lwext4 (GPL). FatFs R0.16 de ChaN incluída. Alterações do SFM: blocos `SFM_ROFS` em `usbhsfs_mount.c` e `usbhsfs_manager.c` que ligam o leitor próprio de EXT/NTFS (`src/storage/rofs`) |
| `usbcomms/` | Cabo USB (protocolo do Tinfoil) | ISC do libnx (`LICENSE_libnx.md`); `usb_comms_tinleaf.c/.h` copiados do TinWoo 35b8a63, só o `#include` alterado |
| `tinwoo/` | Instalação de jogos NSP/NSZ/XCI/XCZ | Arquivos MIT de Adubbz (Tinfoil), cópia do TinWoo commit 35b8a63; alterações listadas em `tinwoo/README.md` |

Os bytes dessas dependências foram preservados durante a reorganização. Não foram baixadas versões novas nem aplicadas correções silenciosas nos terceiros. A fonte consumida por stb é a fonte do sistema; não há suporte novo a fontes externas não confiáveis.

libnx e devkitA64 são fornecidos pelo ambiente devkitPro. O workflow fixa a imagem por digest para manter as ferramentas desta auditoria; atualizações desse digest devem passar por nova compilação e testes.

## lzma (0.17.3)

`third_party/lzma/`: arquivos C do LZMA SDK de Igor Pavlov (domínio público), tirados do código do 7-Zip 24.09
(`7zip_24.09+dfsg.orig.tar.xz` do espelho do Ubuntu, SHA-256 `bd5c61a206a83a5950410608df204550cab97e8609b62f9d7c368aaa682d649b`).
Só o leitor: cabeçalho 7z, LZMA, LZMA2, BCJ, BCJ2, filtros ARM/ARM64/PPC/SPARC/IA64/RISC-V/Delta, AES, SHA-1 e SHA-256.
Alterações, marcadas com "SFM" no código:
- `7zDec.c`: gancho `SFM_7Z_FOLDER_HOOK` para o app decodificar pastas com AES (cabeçalho protegido por senha).
- `7z.h`: até 8 coders e 7 ligações por pasta (era 4 e 3), para ler 7z com BCJ2 e senha.
A extração em fluxo, a senha (7zAES) e o ZIP com senha (ZipCrypto e AES do WinZip) ficam no código do app
(`src/archives/sevenz.cpp` e `src/archives/zipx.cpp`).

## lzma: PPMd (0.17.4)

`Ppmd7.c`, `Ppmd7Dec.c`, `Ppmd7.h` e `Ppmd.h` vieram do mesmo pacote do 7-Zip 24.09, sem alterações, para ler 7z com PPMd.

## bzip2 (0.17.4)

`third_party/bzip2/`: libbzip2 1.0.8 de Julian Seward (licença BSD em `LICENSE`), copiada sem alterações de
`bzip2_1.0.8.orig.tar.gz` do espelho do Ubuntu (SHA-256 `ab5a03176ee106d3f0fa90e381da478ddae405918153cca248e682cd0c4a2269`).
Compilada com `BZ_NO_STDIO`; o app usa só a descompressão, para 7z com BZip2.
