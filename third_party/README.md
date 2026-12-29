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
