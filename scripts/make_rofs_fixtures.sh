#!/usr/bin/env bash
# Gera as imagens de teste dos leitores EXT2/3/4 e NTFS (tests/fixtures/rofs).
# Precisa de e2fsprogs, ntfs-3g (mkntfs + montagem FUSE) e sudo. As imagens
# geradas ficam no repositório; o teste não depende dessas ferramentas.
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT="$ROOT/tests/fixtures/rofs"
WORK="$(mktemp -d)"
trap 'sudo umount "$WORK/mnt" 2>/dev/null || true; rm -rf "$WORK"' EXIT
mkdir -p "$OUT" "$WORK/tree" "$WORK/mnt"
python3 "$ROOT/scripts/rofs_fixture_tree.py" "$WORK/tree"
export E2FSPROGS_FAKE_TIME=1700000000

make_ext() { # nome tamanho opções
    truncate -s "$2" "$WORK/$1.img"
    mke2fs -q -F -E root_owner=0:0 -U 0b1c2d3e-0000-4000-8000-000000000001 -d "$WORK/tree" $3 "$WORK/$1.img"
    xz -9 -T1 -c "$WORK/$1.img" > "$OUT/$1.img.xz"
}
make_ext ext2 24M "-t ext2 -b 1024"
make_ext ext3 32M "-t ext3 -b 4096"
make_ext ext4 32M "-t ext4 -b 4096 -O 64bit,metadata_csum,inline_data"

# NTFS: arquivos pequenos alternados e apagados antes do grande, para que ele
# fique em centenas de pedaços (lista de trechos longa e lista de atributos).
truncate -s 64M "$WORK/ntfs.img"
mkntfs -F -Q -q -c 4096 -U "$WORK/ntfs.img" >/dev/null 2>&1
sudo ntfs-3g "$WORK/ntfs.img" "$WORK/mnt"
sudo mkdir "$WORK/mnt/fill"
sudo cp -r "$WORK/tree/." "$WORK/mnt/"
sudo rm "$WORK/mnt/grande.bin"
# Enche o disco com arquivos de 4 KiB (um cluster) e apaga um sim, um não: sobram só buracos.
n=0
while sudo dd if=/dev/zero of="$WORK/mnt/fill/f$n" bs=4096 count=1 status=none 2>/dev/null; do n=$((n + 1)); done
for i in $(seq 0 2 $((n - 1))); do sudo rm -f "$WORK/mnt/fill/f$i"; done
sudo cp "$WORK/tree/grande.bin" "$WORK/mnt/grande.bin"
sudo rm -rf "$WORK/mnt/fill"
sudo umount "$WORK/mnt"
xz -9 -T1 -c "$WORK/ntfs.img" > "$OUT/ntfs.img.xz"
ls -la "$OUT"
