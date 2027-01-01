// Switch File Manager — lógica pura do cliente BitTorrent (ver torrent.h).
// Sem sockets aqui: sha1, bencode, parsers (.torrent/magnet), codec de
// mensagens do peer, agendador rarest-first e troca de metadados BEP 9.
// Tudo testável no host (tests/host/torrent.cpp).
#include "network/torrent.h"

#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#if defined(__SWITCH__) && !defined(HOST_TEST)
#include <switch.h>
#endif

namespace sfm::net::torrent {

// ---------------------------------------------------------------- sha1

namespace {
struct Sha1 {
    uint32_t h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
    uint8_t buf[64] = {};
    size_t blen = 0;
    uint64_t total = 0;

    static uint32_t rol(uint32_t v, int n) { return (v << n) | (v >> (32 - n)); }

    void block(const uint8_t* p) {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i)
            w[i] = (uint32_t(p[4 * i]) << 24) | (uint32_t(p[4 * i + 1]) << 16) |
                   (uint32_t(p[4 * i + 2]) << 8) | uint32_t(p[4 * i + 3]);
        for (int i = 16; i < 80; ++i) w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
        for (int i = 0; i < 80; ++i) {
            uint32_t f, k;
            if (i < 20) { f = (b & c) | (~b & d); k = 0x5A827999u; }
            else if (i < 40) { f = b ^ c ^ d; k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCu; }
            else { f = b ^ c ^ d; k = 0xCA62C1D6u; }
            const uint32_t t = rol(a, 5) + f + e + k + w[i];
            e = d; d = c; c = rol(b, 30); b = a; a = t;
        }
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
    }
    void add(const uint8_t* p, size_t n) {
        total += n;
        while (n) {
            const size_t take = std::min(n, 64 - blen);
            memcpy(buf + blen, p, take);
            blen += take; p += take; n -= take;
            if (blen == 64) { block(buf); blen = 0; }
        }
    }
    std::string fin() {
        // O comprimento no padding é o da mensagem ORIGINAL (antes do pad).
        const uint64_t bits = total * 8;
        const uint8_t pad = 0x80;
        add(&pad, 1);
        const uint8_t zero = 0;
        while (blen < 56) add(&zero, 1); // completa o bloco até 56 bytes
        uint8_t lenb[8];
        for (int i = 0; i < 8; ++i) lenb[i] = uint8_t(bits >> (56 - 8 * i));
        add(lenb, 8);
        std::string out(20, '\0');
        for (int i = 0; i < 5; ++i) {
            out[4 * i] = char(h[i] >> 24); out[4 * i + 1] = char(h[i] >> 16);
            out[4 * i + 2] = char(h[i] >> 8); out[4 * i + 3] = char(h[i]);
        }
        return out;
    }
};
} // namespace

std::string sha1Raw(const uint8_t* data, size_t size) {
#if defined(__SWITCH__) && !defined(HOST_TEST)
    uint8_t digest[20]; // instruções do processador: conferir peças não segura o download
    sha1CalculateHash(digest, data, size);
    return std::string(reinterpret_cast<const char*>(digest), sizeof digest);
#else
    Sha1 s;
    s.add(data, size);
    return s.fin();
#endif
}
std::string sha1Raw(const std::string& data) {
    return sha1Raw(reinterpret_cast<const uint8_t*>(data.data()), data.size());
}
std::string sha1Hex(const std::string& data) {
    static const char* hex = "0123456789abcdef";
    const std::string raw = sha1Raw(data);
    std::string out;
    out.reserve(40);
    for (unsigned char c : raw) { out += hex[c >> 4]; out += hex[c & 15]; }
    return out;
}

// ---------------------------------------------------------------- bencode

const Bencode* Bencode::find(const std::string& key) const {
    if (kind != Kind::Dict) return nullptr;
    for (const auto& kv : dict)
        if (kv.first == key) return &kv.second;
    return nullptr;
}

namespace {
struct BeParser {
    const std::string& buf;
    size_t pos = 0;
    int depth = 0;
    size_t nodes = 0;
    std::string err;
    static constexpr int kMaxDepth = 64;
    // Dado vindo da rede: sem teto, uma lista de milhões de itens esgotava a
    // memória (no app, sem exceções, isso encerra o processo).
    static constexpr size_t kMaxNodes = 300000;
    static constexpr size_t kMaxStr = 32u << 20; // 32 MiB por string

    explicit BeParser(const std::string& b) : buf(b) {}

    bool node(Bencode& out) {
        if (pos >= buf.size()) { err = "bencode: fim inesperado"; return false; }
        if (++nodes > kMaxNodes) { err = "bencode: itens demais"; return false; }
        if (++depth > kMaxDepth) { err = "bencode: profundidade máxima"; return false; }
        const size_t start = pos;
        const char c = buf[pos];
        bool ok = true;
        if (c == 'i') {
            out.kind = Bencode::Kind::Int;
            ++pos;
            const size_t dig = pos;
            while (pos < buf.size() && (isdigit(uint8_t(buf[pos])) || buf[pos] == '-')) ++pos;
            if (pos == dig || pos >= buf.size() || buf[pos] != 'e') {
                err = "bencode: inteiro inválido"; ok = false;
            } else {
                const std::string num = buf.substr(dig, pos - dig);
                errno = 0;
                const long long v = strtoll(num.c_str(), nullptr, 10);
                if (errno == ERANGE) { err = "bencode: inteiro grande demais"; ok = false; }
                else out.i = v;
                if (ok) ++pos; // consome 'e'
            }
        } else if (isdigit(uint8_t(c))) {
            out.kind = Bencode::Kind::Str;
            const size_t dig = pos;
            while (pos < buf.size() && isdigit(uint8_t(buf[pos]))) ++pos;
            if (pos == dig) { err = "bencode: string sem tamanho"; ok = false; }
            else {
                const long long len = strtoll(buf.substr(dig, pos - dig).c_str(), nullptr, 10);
                if (len < 0 || size_t(len) > kMaxStr) { err = "bencode: tamanho de string inválido"; ok = false; }
                else if (pos >= buf.size() || buf[pos] != ':') { err = "bencode: string sem ':'"; ok = false; }
                else if (pos + 1 + size_t(len) > buf.size()) { err = "bencode: string truncada"; ok = false; }
                else {
                    ++pos; // ':'
                    out.s = buf.substr(pos, size_t(len));
                    pos += size_t(len);
                }
            }
        } else if (c == 'l') {
            out.kind = Bencode::Kind::List;
            ++pos;
            while (pos < buf.size() && buf[pos] != 'e') {
                Bencode item;
                if (!node(item)) { ok = false; break; }
                out.list.push_back(std::move(item));
            }
            if (ok && pos < buf.size()) ++pos; // 'e'
            else if (pos >= buf.size()) { err = "bencode: lista não fechada"; ok = false; }
        } else if (c == 'd') {
            out.kind = Bencode::Kind::Dict;
            ++pos;
            while (pos < buf.size() && buf[pos] != 'e') {
                Bencode key;
                if (!node(key)) { ok = false; break; }
                if (key.kind != Bencode::Kind::Str) { err = "bencode: chave não é string"; ok = false; break; }
                Bencode value;
                if (!node(value)) { ok = false; break; }
                out.dict.emplace_back(key.s, std::move(value));
            }
            if (ok && pos < buf.size()) ++pos; // 'e'
            else if (pos >= buf.size()) { err = "bencode: dict não fechado"; ok = false; }
        } else {
            err = "bencode: caractere inesperado";
            ok = false;
        }
        --depth;
        if (ok) { out.begin = start; out.end = pos; }
        return ok;
    }
};
} // namespace

bool bencodeParse(const std::string& buf, size_t& pos, Bencode& out, std::string& err) {
    BeParser p(buf);
    p.pos = pos;
    if (!p.node(out)) { err = p.err; return false; }
    pos = p.pos;
    err.clear();
    return true;
}

// ---------------------------------------------------------------- metainfo

namespace {
std::string lower(const std::string& s) {
    std::string out = s;
    for (char& c : out) c = char(std::tolower(uint8_t(c)));
    return out;
}
std::string urlDecode(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] == '%' && i + 2 < s.size() && isxdigit(uint8_t(s[i + 1])) && isxdigit(uint8_t(s[i + 2]))) {
            // h PRECISA de NUL: strtol lê até o terminador; sem ele, bytes
            // adjacentes da pilha entravam no parse (resultado flaky).
            const char h[3] = {s[i + 1], s[i + 2], '\0'};
            out += char(strtol(h, nullptr, 16));
            i += 2;
        } else if (s[i] == '+') {
            out += ' ';
        } else {
            out += s[i];
        }
    }
    return out;
}
// Nome aceito pelo microSD: troca os caracteres proibidos, tira espaço/ponto
// do fim e limita a 200 bytes sem cortar um caractere UTF-8 nem a extensão.
std::string cleanComponent(std::string part) {
    for (char& c : part)
        if (uint8_t(c) < 32 || strchr("\\:*?\"<>|", c)) c = '_';
    while (!part.empty() && (part.back() == ' ' || part.back() == '.')) part.pop_back();
    constexpr size_t kMax = 200;
    if (part.size() > kMax) {
        const size_t dot = part.find_last_of('.');
        const std::string ext = dot != std::string::npos && part.size() - dot <= 12 ? part.substr(dot) : std::string();
        size_t cut = kMax - ext.size();
        while (cut > 0 && (uint8_t(part[cut]) & 0xC0) == 0x80) --cut;
        part = part.substr(0, cut) + ext;
    }
    return part;
}
// Normaliza caminhos de torrent: remove vazias, "." e "..".
std::string sanitizeRelative(const std::string& path) {
    std::string out;
    size_t at = 0;
    while (at <= path.size()) {
        const size_t slash = path.find('/', at);
        const std::string part = cleanComponent(
            path.substr(at, slash == std::string::npos ? std::string::npos : slash - at));
        if (!part.empty()) { // "." e ".." ficam vazios no cleanComponent
            if (!out.empty()) out += '/';
            out += part;
        }
        if (slash == std::string::npos) break;
        at = slash + 1;
    }
    return out.empty() ? std::string("arquivo") : out;
}
} // namespace

bool fillMetaFromInfo(const Bencode& info, MetaInfo& out, std::string& err) {
    if (info.kind != Bencode::Kind::Dict) { err = "info: não é dict"; return false; }
    const Bencode* nm = info.find("name");
    if (!nm || nm->kind != Bencode::Kind::Str || nm->s.empty()) { err = "info: sem nome válido"; return false; }
    out.name = sanitizeRelative(nm->s);
    const Bencode* pl = info.find("piece length");
    if (!pl || pl->kind != Bencode::Kind::Int || pl->i <= 0 || pl->i > 64 * 1024 * 1024) {
        err = "info: piece length inválido"; return false;
    }
    out.pieceLength = uint32_t(pl->i);
    const Bencode* pcs = info.find("pieces");
    if (!pcs || pcs->kind != Bencode::Kind::Str || pcs->s.empty() || pcs->s.size() % 20 != 0) {
        err = "info: campo pieces inválido"; return false;
    }
    out.pieceHashes.clear();
    for (size_t i = 0; i + 20 <= pcs->s.size(); i += 20)
        out.pieceHashes.push_back(pcs->s.substr(i, 20));
    const Bencode* len = info.find("length");
    const Bencode* files = info.find("files");
    constexpr int64_t kMaxFile = int64_t(1) << 44; // soma dos tamanhos não estoura 64 bits
    if (len && len->kind == Bencode::Kind::Int && len->i > 0 && len->i < kMaxFile && !files) {
        out.multiFile = false;
        out.totalSize = uint64_t(len->i);
        out.filePaths.clear();
        out.fileSizes.clear();
    } else if (files && files->kind == Bencode::Kind::List && !files->list.empty()) {
        out.multiFile = true;
        out.totalSize = 0;
        out.filePaths.clear();
        out.fileSizes.clear();
        for (const Bencode& f : files->list) {
            const Bencode* fl = f.find("length");
            const Bencode* fp = f.find("path");
            if (!fl || fl->kind != Bencode::Kind::Int || fl->i < 0 || fl->i >= kMaxFile || !fp || fp->kind != Bencode::Kind::List) {
                err = "info: entrada de multi-arquivo inválida"; return false;
            }
            // Limpeza por componente: "" , "." e ".." somem; o resto junta
            // com "/". Fallback "arquivo" só se o caminho inteiro limpar vazio.
            std::string rel;
            for (const Bencode& part : fp->list) {
                if (part.kind != Bencode::Kind::Str) { err = "info: caminho com tipo inválido"; return false; }
                size_t at = 0;
                while (at <= part.s.size()) {
                    const size_t slash = part.s.find('/', at);
                    const std::string comp = cleanComponent(
                        part.s.substr(at, slash == std::string::npos ? std::string::npos : slash - at));
                    if (!comp.empty()) {
                        if (!rel.empty()) rel += '/';
                        rel += comp;
                    }
                    if (slash == std::string::npos) break;
                    at = slash + 1;
                }
            }
            if (rel.empty()) rel = "arquivo";
            out.filePaths.push_back(rel);
            out.fileSizes.push_back(uint64_t(fl->i));
            out.totalSize += uint64_t(fl->i);
        }
    } else {
        err = "info: sem length/files válidos"; return false;
    }
    const size_t expected = (out.totalSize + out.pieceLength - 1) / out.pieceLength;
    if (out.pieceHashes.size() != expected) {
        err = "info: contagem de peças incoerente com o tamanho"; return false;
    }
    return true;
}

bool parseTorrentBytes(const std::string& bytes, MetaInfo& out, std::string& err) {
    size_t pos = 0;
    Bencode root;
    if (!bencodeParse(bytes, pos, root, err)) return false;
    if (root.kind != Bencode::Kind::Dict) { err = "torrent: raiz não é dict"; return false; }
    const Bencode* info = root.find("info");
    if (!info || info->kind != Bencode::Kind::Dict) { err = "torrent: sem dict info"; return false; }
    out = MetaInfo{};
    if (!fillMetaFromInfo(*info, out, err)) return false;
    out.infoHashHex = sha1Hex(bytes.substr(info->begin, info->end - info->begin));
    const Bencode* ann = root.find("announce");
    if (ann && ann->kind == Bencode::Kind::Str && !ann->s.empty()) out.announceList.push_back(ann->s);
    const Bencode* annList = root.find("announce-list");
    if (annList && annList->kind == Bencode::Kind::List) {
        for (const Bencode& tier : annList->list) {
            if (tier.kind != Bencode::Kind::List) continue;
            for (const Bencode& u : tier.list)
                if (u.kind == Bencode::Kind::Str && !u.s.empty()) out.announceList.push_back(u.s);
        }
    }
    return true;
}

bool parseMagnet(const std::string& uri, MetaInfo& out, std::string& err) {
    if (lower(uri).rfind("magnet:?", 0) != 0) { err = "magnet: URI deve começar com magnet:?"; return false; }
    out = MetaInfo{};
    const std::string query = uri.substr(8);
    size_t at = 0;
    bool haveHash = false;
    while (at < query.size()) {
        const size_t amp = query.find('&', at);
        const std::string pair = query.substr(at, amp == std::string::npos ? std::string::npos : amp - at);
        at = amp == std::string::npos ? query.size() : amp + 1;
        const size_t eq = pair.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = lower(pair.substr(0, eq));
        const std::string value = urlDecode(pair.substr(eq + 1));
        if (key == "xt") {
            if (lower(value).rfind("urn:btih:", 0) != 0) continue;
            const std::string hash = value.substr(9); // "urn:btih:" tem 9 chars
            if (hash.size() == 40 && std::all_of(hash.begin(), hash.end(),
                    [](char c) { return isxdigit(uint8_t(c)); })) {
                out.infoHashHex = lower(hash);
                haveHash = true;
            } else if (hash.size() == 32) {
                // base32 (RFC 4648, sem padding) -> 20 bytes
                static const std::string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ234567";
                std::string bits;
                bool ok32 = true;
                for (char c : hash) {
                    const size_t v = alphabet.find(char(std::toupper(uint8_t(c))));
                    if (v == std::string::npos) { ok32 = false; break; }
                    // Bits como caracteres '0'/'1' (a packing abaixo compara com '1').
                    for (int b = 4; b >= 0; --b) bits += char('0' + ((v >> b) & 1));
                }
                if (!ok32 || bits.size() < 160) { err = "magnet: info hash base32 inválido"; return false; }
                std::string raw(20, '\0');
                for (int i = 0; i < 160; ++i)
                    if (bits[i] == '1') raw[i / 8] = char(uint8_t(raw[i / 8]) | (1 << (7 - i % 8)));
                static const char* hex = "0123456789abcdef";
                out.infoHashHex.clear();
                for (unsigned char c : raw) { out.infoHashHex += hex[c >> 4]; out.infoHashHex += hex[c & 15]; }
                haveHash = true;
            }
        } else if (key == "dn" && !value.empty()) {
            out.name = sanitizeRelative(value);
        } else if (key == "tr" && !value.empty()) {
            out.announceList.push_back(value);
        }
    }
    if (!haveHash) { err = "magnet: sem xt=urn:btih válido"; return false; }
    if (out.name.empty()) out.name = "torrent-" + out.infoHashHex.substr(0, 8);
    // Sem .torrent: pieceLength/pieces ficam vazios até a troca BEP 9.
    return true;
}

// ---------------------------------------------------------------- codec de mensagens

std::vector<uint8_t> encodeHandshake(const std::string& infoHash20, const std::string& peerId20) {
    std::vector<uint8_t> hs(68, 0);
    hs[0] = 19;
    memcpy(&hs[1], "BitTorrent protocol", 19);
    // Bits reservados (mesma convenção do TorrentShopNX): reserved[5]=0x10
    // marca o protocolo estendido (BEP 10); reserved[7]=0x01 marca DHT (BEP 5).
    hs[25] = 0x10;
    hs[27] = 0x01;
    if (infoHash20.size() == 20) memcpy(&hs[28], infoHash20.data(), 20);
    if (peerId20.size() == 20) memcpy(&hs[48], peerId20.data(), 20);
    return hs;
}

std::vector<uint8_t> encodeMessage(uint8_t id, const std::string& payload) {
    std::vector<uint8_t> out(4 + 1 + payload.size());
    const uint32_t len = uint32_t(payload.size() + 1);
    out[0] = uint8_t(len >> 24); out[1] = uint8_t(len >> 16);
    out[2] = uint8_t(len >> 8); out[3] = uint8_t(len);
    out[4] = id;
    if (!payload.empty()) memcpy(&out[5], payload.data(), payload.size());
    return out;
}

namespace {
std::vector<uint8_t> be32(uint32_t v) {
    return {uint8_t(v >> 24), uint8_t(v >> 16), uint8_t(v >> 8), uint8_t(v)};
}
} // namespace

std::vector<uint8_t> encodeRequest(uint32_t index, uint32_t begin, uint32_t length) {
    std::vector<uint8_t> p = be32(index);
    const std::vector<uint8_t> b = be32(begin), l = be32(length);
    p.insert(p.end(), b.begin(), b.end());
    p.insert(p.end(), l.begin(), l.end());
    return encodeMessage(MsgRequest, std::string(p.begin(), p.end()));
}
std::vector<uint8_t> encodeHave(uint32_t index) {
    const std::vector<uint8_t> p = be32(index);
    return encodeMessage(MsgHave, std::string(p.begin(), p.end()));
}
std::vector<uint8_t> encodeInterested() { return encodeMessage(MsgInterested, {}); }

bool decodeMessage(const std::string& buf, size_t& consumed, Message& out, std::string& err) {
    if (buf.size() < 4) { err = "incompleta"; consumed = 0; return false; }
    // uint8_t antes do shift: em x86_64 o char é assinado e uint32_t(char)
    // estendia o sinal (byte 0x91 → 0xFFFFFF91), fazendo len passar de 8MiB
    // em mensagens válidas e descartando mensagens boas no rx.clear().
    const uint32_t len = (uint32_t(uint8_t(buf[0])) << 24) | (uint32_t(uint8_t(buf[1])) << 16) |
                         (uint32_t(uint8_t(buf[2])) << 8) | uint32_t(uint8_t(buf[3]));
    if (len == 0) { // keepalive
        out = Message{255, {}};
        consumed = 4;
        return true;
    }
    if (len > (8u << 20)) { err = "mensagem grande demais"; consumed = 0; return false; }
    if (buf.size() < 4 + len) { err = "incompleta"; consumed = 0; return false; }
    out = Message{uint8_t(buf[4]), buf.substr(5, len - 1)}; // cast: char→uint8_t (GCC -Wnarrowing)
    consumed = 4 + len;
    return true;
}

// ---------------------------------------------------------------- agendador

void Scheduler::setPieceCount(size_t n) { availability_.assign(n, 0); }
void Scheduler::addAvailability(size_t piece, int delta) {
    if (piece >= availability_.size()) return;
    availability_[piece] = std::max(0, availability_[piece] + delta);
}
int Scheduler::pickRarest(const std::vector<bool>& done, unsigned seed) const {
    if (done.empty() || done.size() != availability_.size()) return -1;
    int best = -1;
    for (size_t i = 0; i < done.size(); ++i) {
        const size_t idx = (seed + i) % done.size();
        if (done[idx]) continue;
        if (best < 0 || availability_[idx] < availability_[best]) best = int(idx);
    }
    return best;
}

// ---------------------------------------------------------------- BEP 9 (ut_metadata)

void MetadataExchange::setTotalSize(long n) {
    // O tamanho vem do peer: fora do teto é ignorado, e o primeiro valor vale
    // (outro peer não pode mudar o plano no meio; reset() começa de novo).
    if (n > 0 && n <= kMaxTotal && totalSize_ < 0) totalSize_ = n;
}

void MetadataExchange::reset() { *this = MetadataExchange{}; }

void MetadataExchange::addPiece(int index, const std::string& bytes) {
    if (complete_ || index < 0 || bytes.empty()) return;
    const size_t plen = kPieceLen;
    const size_t limit = (size_t(totalSize_ > 0 ? totalSize_ : kMaxTotal) + plen - 1) / plen;
    if (size_t(index) >= limit || bytes.size() > plen) return; // índice/tamanho hostil
    // Só a última peça pode vir menor; peça curta no meio é dado inválido.
    if (totalSize_ > 0 && bytes.size() != std::min(plen, size_t(totalSize_) - size_t(index) * plen)) return;
    if (received_.size() <= size_t(index)) received_.resize(size_t(index) + 1, 0);
    if (assembled_.size() < (size_t(index) + 1) * plen)
        assembled_.resize((size_t(index) + 1) * plen, 0);
    memcpy(&assembled_[size_t(index) * plen], bytes.data(), bytes.size());
    received_[size_t(index)] = 1; // flag: peça recebida
    // Próximo request: primeira peça ainda não recebida.
    while (nextRequest_ < int(received_.size()) && received_[nextRequest_]) ++nextRequest_;
    if (totalSize_ > 0) {
        // Fecha quando todas as ceil(total/plen) peças chegaram.
        const size_t need = (size_t(totalSize_) + plen - 1) / plen;
        size_t got = 0;
        for (size_t i = 0; i < need && i < received_.size(); ++i)
            if (received_[i]) ++got;
        complete_ = got >= need;
        if (complete_) assembled_.resize(size_t(totalSize_)); // metadata exata
    } else {
        // Sem total_size: fecha quando o acumulado é um bencode válido.
        size_t pos = 0;
        Bencode probe;
        std::string probeErr;
        complete_ = bencodeParse(assembled_, pos, probe, probeErr) && probe.kind == Bencode::Kind::Dict;
        if (complete_) assembled_.resize(pos); // só o dict parseado
    }
}

std::vector<uint8_t> MetadataExchange::encodeRequest(int subId, int piece) {
    // {"msg_type":0,"piece":N} — dicts bencode fecham com "e".
    char hdr[96];
    snprintf(hdr, sizeof hdr, "d8:msg_typei0e5:piecei%dee", piece);
    std::string payload;
    payload += char(subId);
    payload += hdr;
    return encodeMessage(20, payload);
}

std::vector<uint8_t> MetadataExchange::encodeData(int subId, int piece, const std::string& bytes, long totalSize) {
    // {"msg_type":1,"piece":N[,"total_size":M]} + bytes brutos depois do dict.
    char hdr[128];
    if (totalSize >= 0)
        snprintf(hdr, sizeof hdr, "d8:msg_typei1e5:piecei%de10:total_sizei%ldee", piece, totalSize);
    else
        snprintf(hdr, sizeof hdr, "d8:msg_typei1e5:piecei%dee", piece);
    std::string payload;
    payload += char(subId);
    payload += hdr;
    payload += bytes;
    return encodeMessage(20, payload);
}

bool MetadataExchange::decode(const std::string& body, int& msgType, int& piece,
                              long& totalSize, std::string& data, std::string& err) {
    size_t pos = 0;
    Bencode hdr;
    if (!bencodeParse(body, pos, hdr, err)) return false;
    if (hdr.kind != Bencode::Kind::Dict) { err = "ut_metadata: cabeçalho não é dict"; return false; }
    const Bencode* mt = hdr.find("msg_type");
    const Bencode* pc = hdr.find("piece");
    const Bencode* ts = hdr.find("total_size");
    if (!mt || mt->kind != Bencode::Kind::Int) { err = "ut_metadata: sem msg_type"; return false; }
    msgType = int(mt->i);
    piece = pc && pc->kind == Bencode::Kind::Int ? int(pc->i) : -1;
    totalSize = ts && ts->kind == Bencode::Kind::Int ? long(ts->i) : -1;
    data = body.substr(pos); // bytes brutos depois do cabeçalho (msg_type 1)
    return true;
}

std::vector<uint8_t> MetadataExchange::encodeExtendedHandshake() {
    // {"m":{"ut_metadata":1}} — sub-id 0 = extended handshake (BEP 10).
    // "i1e" fecha o inteiro; os dois "e" finais fecham o dict interno e o externo.
    const std::string ext = "d1:md11:ut_metadatai1eee";
    std::string payload;
    payload += char(0);
    payload += ext;
    return encodeMessage(20, payload);
}

} // namespace sfm::net::torrent