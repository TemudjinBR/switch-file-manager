#!/usr/bin/env bash
set -euo pipefail
[[ $# == 2 ]] || { echo 'Uso: build_switch_unrar.sh TAR.GZ NOVO_DIRETORIO'; exit 2; }
: "${DEVKITPRO:?}"
export PATH="${DEVKITA64:-$DEVKITPRO/devkitA64}/bin:$PATH"
root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
tarball=$(realpath -- "$1")
expected=d4221a218c58be33154e0aba4249b6f5eb022e9f72fa7ba3d61906f63be8c970
[[ "$(sha256sum -- "$tarball" | cut -d ' ' -f1)" == "$expected" ]] || { echo 'SHA-256 inesperado (UnRAR 7.3.3).'; exit 1; }
mkdir -- "$2"
dst=$(cd -- "$2" && pwd)
tar -xzf "$tarball" -C "$dst"
cd "$dst/unrar"
patch -p1 < "$root/patches/unrar/switch-read-only.patch"
make -j"${SFM_JOBS:-4}" lib CXX=aarch64-none-elf-g++ AR=aarch64-none-elf-ar \
  CXXFLAGS='-O2 -std=gnu++17 -march=armv8-a -mtune=cortex-a57 -mtp=soft -fPIE' LIBFLAGS= \
  DEFINES='-D_FILE_OFFSET_BITS=64 -D_LARGEFILE_SOURCE -D__SWITCH__ -DSILENT -DLITTLE_ENDIAN=1234'
printf 'SFM_UNRAR_DIR=%s\n' "$dst/unrar"
