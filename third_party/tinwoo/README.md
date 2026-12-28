# Motor de instalação (Tinfoil / TinWoo)

Cópia parcial de https://github.com/hax4dazy/TinWoo, commit
`35b8a637` (2023-10-07), que mantém o Tinfoil original de Adubbz.

Só foram copiados arquivos que trazem o cabeçalho MIT de Adubbz
(Copyright (c) 2017-2018 Adubbz, texto em `LICENSE`). Arquivos do TinWoo
sem esse cabeçalho (leitura do microSD, criptografia e layouts NCA/HFS0)
**não** foram copiados; o SFM tem versões próprias em `src/install/` e
`include/install_compat/`. Nada de código GPL (Awoo) foi incorporado.

## Alterações do SFM

- `source/install/install_nsp.cpp`, `install_xci.cpp`, `nsp.cpp`,
  `source/nx/nca_writer.cpp`: diálogos, tema, som e configuração da interface
  Plutonium trocados por `sfm_install_hooks.hpp`; trecho de depuração
  comentado removido. Cada arquivo alterado tem uma nota no topo.
- `include/install/nsp.hpp`: `util/network_util.hpp` (rede, não usado aqui)
  trocado por `<memory>`.
- Compilados com `-fexceptions -frtti` e `packed_compat.h`, só nestes objetos.
