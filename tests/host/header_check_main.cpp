// Testes do validador de cabeçalhos PFS0/HFS0 (install_compat/install/header_check.hpp).
#include "install/header_check.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <stdexcept>

using namespace tin::install;

struct Entry { std::uint64_t off, size; std::uint32_t name, pad; } __attribute__((packed));

static std::vector<std::uint8_t> build(std::uint32_t files, const std::vector<std::uint32_t>& names, const char* table,
                                       std::uint32_t tableSize) {
    std::vector<std::uint8_t> bytes(16 + files * sizeof(Entry) + tableSize, 0);
    for (std::uint32_t i = 0; i < files; ++i) {
        Entry e{0, 0, names[i], 0};
        std::memcpy(bytes.data() + 16 + i * sizeof(Entry), &e, sizeof e);
    }
    std::memcpy(bytes.data() + 16 + files * sizeof(Entry), table, tableSize);
    return bytes;
}

static bool throws(void (*f)()) {
    try { f(); } catch (const std::runtime_error&) { return true; }
    return false;
}

int main() {
    const std::uint32_t PFS0 = 0x30534650u;
    // Válido: dois nomes terminados em zero.
    const char table[] = "a.nca\0b.cnmt\0";
    auto ok = build(2, {0, 6}, table, sizeof table);
    assert(check::remainingSize(PFS0, PFS0, 2, sizeof table, sizeof(Entry), "NSP") == 2 * sizeof(Entry) + sizeof table);
    check::names(ok, 16, 2, sizeof table, sizeof(Entry), 16, "NSP");
    // Magia errada, número de partes absurdo, tabela enorme ou vazia.
    assert(throws([] { check::remainingSize(1, 0x30534650u, 2, 10, 24, "NSP"); }));
    assert(throws([] { check::remainingSize(0x30534650u, 0x30534650u, 0x7FFFFFFF, 10, 24, "NSP"); }));
    assert(throws([] { check::remainingSize(0x30534650u, 0x30534650u, 0, 10, 24, "NSP"); }));
    assert(throws([] { check::remainingSize(0x30534650u, 0x30534650u, 2, 0xFFFFFFF0u, 24, "NSP"); }));
    assert(throws([] { check::remainingSize(0x30534650u, 0x30534650u, 2, 0, 24, "NSP"); }));
    // Nome fora da tabela.
    {
        auto bad = build(2, {0, 0xFFFFFFF0u}, table, sizeof table);
        bool caught = false;
        try { check::names(bad, 16, 2, sizeof table, sizeof(Entry), 16, "NSP"); } catch (const std::runtime_error&) { caught = true; }
        assert(caught);
    }
    // Nome sem o zero final dentro da tabela.
    {
        const char open[] = {'a', 'b', 'c'};
        auto bad = build(1, {0}, open, sizeof open);
        bool caught = false;
        try { check::names(bad, 16, 1, sizeof open, sizeof(Entry), 16, "NSP"); } catch (const std::runtime_error&) { caught = true; }
        assert(caught);
    }
    // Cabeçalho cortado (menos bytes que o anunciado).
    {
        auto cut = ok;
        cut.resize(cut.size() - 4);
        bool caught = false;
        try { check::names(cut, 16, 2, sizeof table, sizeof(Entry), 16, "NSP"); } catch (const std::runtime_error&) { caught = true; }
        assert(caught);
    }
    std::puts("ok");
    return 0;
}
