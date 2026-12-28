"""Árvore de teste dos leitores EXT/NTFS do SFM (mesma em todas as imagens).

Usado por scripts/make_rofs_fixtures.sh (gera as imagens) e por
tests/test_rofs.py (confere o que o leitor devolve)."""
import zlib


def pattern(seed, size):
    """Conteúdo determinístico que muda com a posição (pega erro de deslocamento)."""
    out = bytearray(size)
    for i in range(size):
        out[i] = (i * 131 + (i >> 9) * 7 + seed * 29 + (i >> 17)) & 0xFF
    return bytes(out)


def tree():
    """Lista de (caminho, conteúdo ou None para pasta)."""
    items = [
        ("Jogos", None),
        ("Jogos/Jogo A [0100].nsp", pattern(1, 300 * 1024 + 17)),
        ("Jogos/Sub", None),
        ("Jogos/Sub/b.xci", pattern(2, 5000)),
        ("Acentuação", None),
        ("Acentuação/ção.txt", "olá, mundo\n".encode()),
        ("vazio.txt", b""),
        ("grande.bin", pattern(3, 6 * 1024 * 1024 + 123)),
        ("Muitos", None),
    ]
    for i in range(300):
        items.append((f"Muitos/arquivo-{i:03d}.dat", pattern(10 + i, 100 + i * 7)))
    return items


def manifest():
    """Linhas esperadas do teste: tipo, tamanho, CRC32, caminho."""
    lines = []
    for path, data in tree():
        if data is None:
            lines.append(f"D\t0\t00000000\t/{path}")
        else:
            lines.append(f"F\t{len(data)}\t{zlib.crc32(data) & 0xFFFFFFFF:08x}\t/{path}")
    return sorted(lines)


if __name__ == "__main__":
    import sys
    from pathlib import Path
    root = Path(sys.argv[1])
    for path, data in tree():
        target = root / path
        if data is None:
            target.mkdir(parents=True, exist_ok=True)
        else:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(data)
