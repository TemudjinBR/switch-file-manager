"""Conteúdo esperado dos arquivos de teste em tests/fixtures/archives.

Usado pelo gerador (tools/fixtures/make_archive_fixtures.py) e pelos testes.
"""
import hashlib

PASSWORD = 'senha123'


def _block(seed, size):
    out = bytearray()
    counter = 0
    while len(out) < size:
        out += hashlib.sha256(f'{seed}:{counter}'.encode()).digest()
        counter += 1
    return bytes(out[:size])


def tree():
    # Texto repetitivo (comprime bem) + bloco pseudoaleatório (não comprime).
    text = ('Switch File Manager — teste de extração. ' * 27000).encode()  # ~1,2 MB: passa de 1 bloco de leitura
    exe_like = bytes(range(256)) * 256 + b'\xe8\x00\x10\x00\x00' * 4000
    return {
        'leia-me.txt': b'Arquivo de teste do Switch File Manager.\n',
        'pasta/sub/texto-grande.txt': text,
        'pasta/aleatorio.bin': _block('sfm', 120_000),
        'pasta/vazio.txt': b'',
        'ação ç/ünïcode.txt': 'acentuação: ação, maçã, Pokémon'.encode(),
        'programa.bin': exe_like,
    }


EMPTY_DIRS = ['pasta-vazia']


# Arquivos sem compressão (copy.7z, aes128-stored.zip) levam só os pequenos.
SMALL = ['leia-me.txt', 'pasta/aleatorio.bin', 'pasta/vazio.txt', 'ação ç/ünïcode.txt', 'programa.bin']
