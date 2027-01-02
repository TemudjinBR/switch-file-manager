// Switch File Manager — fila de downloads da loja. Lógica pura (testada no
// host em tests/host/download_queue.cpp): estados, ordem FIFO, pausar/retomar
// e persistência em arquivo de texto. Quem faz a rede é a tela.
#include "store/download_queue.h"

#include <cstdio>
#include <fstream>
#include <sstream>

namespace sfm::store {

const char* dlStateName(DlState state) {
    switch (state) {
        case DlState::Pending: return "Pendente";
        case DlState::Running: return "Baixando";
        case DlState::Paused:  return "Pausado";
        case DlState::Done:    return "Concluído";
        case DlState::Failed:  return "Falhou";
    }
    return "Pendente";
}

// ---- escape de campos: '\\' '|' '\n' têm representação de 2 caracteres ----
static std::string esc(const std::string& s) {
    std::string out;
    out.reserve(s.size());
    for (char c : s) {
        if (c == '\\') out += "\\\\";
        else if (c == '|') out += "\\p";
        else if (c == '\n') out += "\\n";
        else out += c;
    }
    return out;
}
static bool unesc(const std::string& s, std::string& out, std::string& err) {
    out.clear();
    for (size_t i = 0; i < s.size(); ++i) {
        if (s[i] != '\\') { out += s[i]; continue; }
        if (++i >= s.size()) { err = "escape incompleto"; return false; }
        switch (s[i]) {
            case '\\': out += '\\'; break;
            case 'p': out += '|'; break;
            case 'n': out += '\n'; break;
            default: err = std::string("escape desconhecido \\") + s[i]; return false;
        }
    }
    return true;
}

// Inteiro sem exceção: o build do Switch compila com -fno-exceptions.
static bool parseU64(const std::string& text, uint64_t& out) {
    if (text.empty()) return false;
    uint64_t value = 0;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
        value = value * 10 + static_cast<uint64_t>(c - '0');
    }
    out = value;
    return true;
}

static bool stateFromText(const std::string& text, DlState& out) {
    if (text == "pendente") { out = DlState::Pending; return true; }
    if (text == "baixando") { out = DlState::Running; return true; }
    if (text == "pausado")  { out = DlState::Paused; return true; }
    if (text == "concluido") { out = DlState::Done; return true; }
    if (text == "falhou")   { out = DlState::Failed; return true; }
    return false;
}
static std::string stateToText(DlState state) {
    switch (state) {
        case DlState::Pending: return "pendente";
        case DlState::Running: return "baixando";
        case DlState::Paused:  return "pausado";
        case DlState::Done:    return "concluido";
        case DlState::Failed:  return "falhou";
    }
    return "pendente";
}

std::string DownloadQueue::add(const std::string& name, const std::string& source,
                               const std::string& destination) {
    if (name.empty() || source.empty()) return std::string();
    DlItem item;
    item.id = "dl" + std::to_string(nextId_++);
    item.name = name;
    item.source = source;
    item.destination = destination;
    item.state = DlState::Pending;
    items_.push_back(item);
    return item.id;
}

bool DownloadQueue::remove(const std::string& id) {
    for (auto it = items_.begin(); it != items_.end(); ++it)
        if (it->id == id) { items_.erase(it); return true; }
    return false;
}

const DlItem* DownloadQueue::find(const std::string& id) const {
    for (const auto& item : items_)
        if (item.id == id) return &item;
    return nullptr;
}

bool DownloadQueue::pause(const std::string& id) {
    DlItem* item = const_cast<DlItem*>(find(id));
    if (!item) return false;
    if (item->state != DlState::Pending && item->state != DlState::Running) return false;
    item->state = DlState::Paused;
    return true;
}

bool DownloadQueue::resume(const std::string& id) {
    DlItem* item = const_cast<DlItem*>(find(id));
    if (!item) return false;
    if (item->state != DlState::Paused && item->state != DlState::Failed) return false;
    item->state = DlState::Pending;
    item->note.clear();
    return true;
}

bool DownloadQueue::pauseAll() {
    bool any = false;
    for (auto& item : items_)
        if (item.state == DlState::Pending || item.state == DlState::Running) {
            item.state = DlState::Paused;
            any = true;
        }
    return any;
}

bool DownloadQueue::resumeAll() {
    bool any = false;
    for (auto& item : items_)
        if (item.state == DlState::Paused || item.state == DlState::Failed) {
            item.state = DlState::Pending;
            item.note.clear();
            any = true;
        }
    return any;
}

const DlItem* DownloadQueue::next() const {
    for (const auto& item : items_)
        if (item.state == DlState::Pending) return &item;
    return nullptr;
}

void DownloadQueue::markRunning(const std::string& id) {
    if (DlItem* item = const_cast<DlItem*>(find(id))) item->state = DlState::Running;
}

void DownloadQueue::setProgress(const std::string& id, uint64_t done, uint64_t total) {
    if (DlItem* item = const_cast<DlItem*>(find(id))) {
        item->doneBytes = done;
        item->totalBytes = total;
    }
}

void DownloadQueue::markDone(const std::string& id, uint64_t done, uint64_t total) {
    if (DlItem* item = const_cast<DlItem*>(find(id))) {
        item->state = DlState::Done;
        item->doneBytes = done;
        item->totalBytes = total;
        item->note.clear();
    }
}

void DownloadQueue::markFailed(const std::string& id, uint64_t done, uint64_t total,
                               const std::string& note) {
    if (DlItem* item = const_cast<DlItem*>(find(id))) {
        item->state = DlState::Failed;
        item->doneBytes = done;
        item->totalBytes = total;
        item->note = note;
    }
}

// ---- persistência ----

bool DownloadQueue::save(const std::string& path, std::string& err) const {
    std::ofstream f(path, std::ios::trunc);
    if (!f) { err = "não foi possível escrever " + path; return false; }
    f << "SFM-DLQ 1 " << nextId_ << "\n";
    for (const auto& item : items_) {
        f << esc(item.id) << '|' << esc(item.name) << '|' << esc(item.source) << '|'
          << esc(item.destination) << '|' << stateToText(item.state) << '|'
          << item.doneBytes << '|' << item.totalBytes << '|' << esc(item.note) << "\n";
    }
    if (!f) { err = "falha ao gravar " + path; return false; }
    return true;
}

bool DownloadQueue::load(const std::string& path, std::string& err) {
    std::ifstream f(path);
    if (!f) { err = "arquivo ausente: " + path; items_.clear(); nextId_ = 1; return false; }
    std::string line;
    if (!std::getline(f, line)) { err = "arquivo vazio: " + path; items_.clear(); nextId_ = 1; return false; }
    std::istringstream head(line);
    std::string magic, version;
    unsigned nextId = 0;
    if (!(head >> magic >> version) || magic != "SFM-DLQ" || version != "1" || !(head >> nextId) || nextId == 0) {
        err = "cabeçalho inválido em " + path; items_.clear(); nextId_ = 1; return false;
    }
    std::vector<DlItem> loaded;
    unsigned lineNo = 1;
    while (std::getline(f, line)) {
        ++lineNo;
        if (line.empty()) continue;
        std::vector<std::string> fields;
        size_t start = 0;
        for (;;) {
            const size_t bar = line.find('|', start);
            if (bar == std::string::npos) { fields.push_back(line.substr(start)); break; }
            fields.push_back(line.substr(start, bar - start));
            start = bar + 1;
        }
        if (fields.size() != 8) { err = "linha " + std::to_string(lineNo) + ": campos esperados, achados " + std::to_string(fields.size()); items_.clear(); return false; }
        DlItem item;
        std::string text;
        if (!unesc(fields[0], item.id, err) || !unesc(fields[1], item.name, err) ||
            !unesc(fields[2], item.source, err) || !unesc(fields[3], item.destination, err) ||
            !stateFromText(fields[4], item.state) || !unesc(fields[7], item.note, err)) {
            err = "linha " + std::to_string(lineNo) + ": " + err;
            items_.clear();
            return false;
        }
        if (!parseU64(fields[5], item.doneBytes) || !parseU64(fields[6], item.totalBytes)) {
            err = "linha " + std::to_string(lineNo) + ": progresso inválido";
            items_.clear();
            return false;
        }
        // Sessão em execução não sobrevive ao reinício: volta para a fila.
        if (item.state == DlState::Running) item.state = DlState::Pending;
        loaded.push_back(item);
    }
    items_ = std::move(loaded);
    nextId_ = nextId;
    return true;
}

} // namespace sfm::store