#pragma once
// Switch File Manager — cliente BitTorrent v1 (funcionalidades inspiradas no
// TorrentShopNX: magnet/.torrent, trackers, peers, verificação por peça).
// Interface sem exceções: erros voltam por `err` e valores de retorno.
// A lógica pura (sha1, bencode, parsers, codec de mensagens, agendador,
// troca de metadados BEP 9) roda no host em tests/host/torrent.cpp; a
// sessão de rede (torrent_net.cpp) usa sockets BSD — os mesmos do
// wifi_transfer — e arquivos grandes do storage.
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace sfm::net::torrent {

// ---- sha1 próprio (sem dependência externa; vetores em tests/host) ----
std::string sha1Raw(const std::string& data); // 20 bytes crus
std::string sha1Hex(const std::string& data); // 40 hex minúsculos

// ---- bencode mínimo (int, string, list, dict) ----
struct Bencode {
    enum class Kind { Int, Str, List, Dict };
    Kind kind = Kind::Int;
    int64_t i = 0;                                // Int
    std::string s;                                // Str
    std::vector<Bencode> list;                    // List
    std::vector<std::pair<std::string, Bencode>> dict; // Dict (ordem original)
    // Trecho exato no fonte (o hash do info dict usa os bytes brutos).
    size_t begin = 0, end = 0;
    // Só Dict: busca linear por chave. NULL se ausente ou outro Kind.
    const Bencode* find(const std::string& key) const;
};
// pos é entrada/saída: começa no primeiro caractere do valor.
bool bencodeParse(const std::string& buf, size_t& pos, Bencode& out, std::string& err);

// ---- metainfo de .torrent ou magnet ----
struct MetaInfo {
    std::string name;                 // nome do torrent/jogo
    uint64_t totalSize = 0;
    uint32_t pieceLength = 0;         // 0 = magnet sem metadados (troca BEP 9)
    std::vector<std::string> pieceHashes; // sha1 cru (20 bytes) por peça
    std::string infoHashHex;          // 40 hex minúsculos
    std::vector<std::string> announceList; // trackers (http:// ou udp://)
    bool multiFile = false;
    std::vector<std::string> filePaths;  // caminhos relativos (multi-arquivo)
    std::vector<uint64_t> fileSizes;
};
bool parseTorrentBytes(const std::string& bytes, MetaInfo& out, std::string& err);
bool parseMagnet(const std::string& uri, MetaInfo& out, std::string& err);
// Preenche os campos de conteúdo (nome, peças, arquivos) a partir do dict
// "info" já parseado — usado pelos dois parsers e pela troca BEP 9.
bool fillMetaFromInfo(const Bencode& info, MetaInfo& out, std::string& err);

// ---- codec do protocolo de peer (BEP 3) — puro, testável ----
struct Message {
    uint8_t id = 0;
    std::string payload;
};
std::vector<uint8_t> encodeHandshake(const std::string& infoHash20, const std::string& peerId20);
std::vector<uint8_t> encodeMessage(uint8_t id, const std::string& payload);
std::vector<uint8_t> encodeRequest(uint32_t index, uint32_t begin, uint32_t length);
std::vector<uint8_t> encodeHave(uint32_t index);
std::vector<uint8_t> encodeInterested();
// Decodifica 1 mensagem. Keepalive (len 0) vem com id 255 e payload vazio.
// Mensagem incompleta devolve false com err "incompleta" (consumed=0; o
// chamador guarda o buffer e espera mais bytes).
bool decodeMessage(const std::string& buf, size_t& consumed, Message& out, std::string& err);

// ---- agendamento rarest-first — puro, testável ----
struct Scheduler {
    void setPieceCount(size_t n);
    void addAvailability(size_t piece, int delta); // bitfield/have (clamp >= 0)
    // Escolhe a peça incompleta de menor disponibilidade; empates giram a
    // partir de seed (diversidade entre peers). -1 quando todas done.
    int pickRarest(const std::vector<bool>& done, unsigned seed = 0) const;
    size_t pieceCount() const { return availability_.size(); }
    const std::vector<int>& availability() const { return availability_; }

private:
    std::vector<int> availability_;
};

// ---- troca de metadados BEP 9 (ut_metadata) para magnets — puro ----
struct MetadataExchange {
    static constexpr size_t kPieceLen = 1 << 14; // BEP 9: 16 KiB por peça
    void setTotalSize(long n);                   // do extended handshake/announce
    // Acumula a peça de metadados. fecha quando todas as peças previstas
    // chegaram ou (sem totalSize) quando o acumulado é um bencode válido.
    void addPiece(int index, const std::string& bytes);
    bool complete() const { return complete_; }
    const std::string& infoDict() const { return assembled_; }
    int nextRequest() const { return nextRequest_; } // primeira peça não recebida
    long totalSize() const { return totalSize_; }

    // Mensagens ut_metadata (id 20): cabeçalho bencode + bytes brutos.
    static std::vector<uint8_t> encodeRequest(int subId, int piece);
    static std::vector<uint8_t> encodeData(int subId, int piece, const std::string& bytes, long totalSize);
    // Decodifica o corpo após o byte de sub-id: dict {msg_type,piece,total_size?}
    // e, em msg_type 1, os bytes da peça depois do cabeçalho.
    static bool decode(const std::string& body, int& msgType, int& piece,
                       long& totalSize, std::string& data, std::string& err);
    // Extended handshake (BEP 10): anuncia ut_metadata.
    static std::vector<uint8_t> encodeExtendedHandshake();

private:
    std::string assembled_;
    std::vector<char> received_;
    long totalSize_ = -1;
    bool complete_ = false;
    int nextRequest_ = 0;
};

// ---- conexão de peer (injetável nos testes de host) ----
struct PeerConn {
    virtual ~PeerConn() = default;
    virtual bool send(const std::string& bytes) = 0;
    // Acumula bytes disponíveis; false = timeout sem dados (não é fatal:
    // a sessão segue o round-robin e tenta de novo no próximo ciclo).
    virtual bool recv(std::string& out, int timeoutMs) = 0;
    virtual void close() = 0;
};
struct Peer {
    std::string ip;
    unsigned port = 0;
};
using PeerFactory = std::function<std::unique_ptr<PeerConn>(const std::string& ip,
                                                            unsigned port, int timeoutMs,
                                                            std::string& err)>;

// ---- sessão de download ----
struct Status {
    uint64_t doneBytes = 0, totalBytes = 0;
    unsigned peersConnected = 0, peersSeen = 0;
    double speedBps = 0;
    bool complete = false;
    std::string phase; // "metadados", "trackers", "peers", "download"
};
struct Observer {
    virtual ~Observer() = default;
    virtual bool update(const Status&) { return true; } // false = cancelar
};
struct Options {
    // Single-file: caminho COMPLETO do arquivo de saída.
    // Multi-file: pasta base (o motor cria subpastas pelos filePaths).
    std::string destination;
    int maxPeers = 12;
    int timeoutMs = 15000;          // prazo por operação de rede
    std::string peerIdPrefix = "-SF0001-";
    // Costuras de injeção para testes de host (padrão: rede real).
    std::function<std::vector<Peer>(const MetaInfo&)> announceFn;
    PeerFactory peerFactory;
    MetaInfo* resolved = nullptr; // metadados efetivos após BEP 9
};
// Bloqueante e cooperativa: roda a sessão até concluir, cancelar (Observer
// devolve false) ou falhar. true = completo; false com `err` = falha/cancela.
bool download(const MetaInfo& meta, const Options& opts, Observer* obs, std::string& err);

// ---- padrões de rede (em torrent_net.cpp; testáveis via injeção) ----
// announceTrackers: HTTP (sockets BSD) e UDP; devolve peers deduplicados.
std::vector<Peer> announceTrackers(const MetaInfo& meta, const std::string& peerId,
                                   int timeoutMs, std::string& err);
// tcpPeerConnect: connect não bloqueante + select, depois modo bloqueante.
std::unique_ptr<PeerConn> tcpPeerConnect(const std::string& ip, unsigned port,
                                         int timeoutMs, std::string& err);

} // namespace sfm::net::torrent