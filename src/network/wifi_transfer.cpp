#include "wifi_transfer.h"
#include "core/paths.h"
#include "network/socket_runtime.h"
#include "security/sha256.h"
#include "sfm_diag.h" // SFM_DIAG_0107
#include <switch.h>
#ifdef HOST_TEST
#include <sys/syscall.h>
#endif
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/select.h>
#include <dirent.h>
#include <errno.h>
#include <atomic>
#include <pthread.h>
#include <thread>
#include <string>
#include <vector>
#include <array>
#include <mutex>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cctype>
#include <algorithm>
#include <ctime>

namespace wifi {
namespace {
#ifdef HOST_TEST
constexpr int PORT = 0;  // porta efêmera; somente loopback nos testes
#else
constexpr int PORT = 2121;
#endif
const std::string ROOT = "sdmc:/";
std::atomic<bool> active{false};
std::atomic<uint64_t> totalBytes{0}, transferBytes{0};
std::atomic<unsigned> transfersDone{0};
constexpr int MAX_CLIENTS = 4;
struct ClientSlot {
    std::atomic<bool> busy{false};
    std::atomic<int> control{-1};
    std::atomic<int> data{-1};
    pthread_t thread{};
    bool joinable = false;
};
std::array<ClientSlot, MAX_CLIENTS> clients;
std::atomic<unsigned> listingsDone{0}, connectedClients{0};
std::atomic<unsigned> changesDone{0};
std::mutex eventLock;
std::string lastEvent = "Aguardando conexao",
            transferResult = "Nenhuma transferência concluída nesta execução",
            filesystemCommand = "Nenhum comando de alteração registrado nesta execução";
void event(const std::string& msg){
    time_t now=time(nullptr);
    struct tm local{};
    localtime_r(&now,&local);
    char stamp[12]; strftime(stamp,sizeof(stamp),"%H:%M:%S",&local);
    std::lock_guard<std::mutex> guard(eventLock);
    lastEvent=std::string(stamp)+" - "+msg;
    sfm_diag::write("FTP", msg);
}
void transferEvent(const std::string &message) {
    {
        std::lock_guard<std::mutex> guard(eventLock);
        transferResult = message;
    }
    event(message);
}
void recordFilesystemCommand(const std::string &text) {
    {
        std::lock_guard<std::mutex> guard(eventLock);
        filesystemCommand = text;
    }
    event("ALTERACAO_FTP " + text);
}
std::string lastFilesystemCommand() {
    std::lock_guard<std::mutex> guard(eventLock);
    return filesystemCommand;
}
int listener = -1;
pthread_t worker{};
bool workerJoinable = false;
std::mutex lifecycleLock;
std::string diagnostic = "etapa=parado";
bool netReady = false;
std::string address;

#ifdef HOST_TEST
std::mutex injectedLock;
std::string injectedStage;
int injectedCode = 0;
#endif
bool before(const char* stage) {
#ifdef HOST_TEST
    std::lock_guard<std::mutex> guard(injectedLock);
    if (injectedStage == stage) { errno = injectedCode; injectedStage.clear(); return false; }
#else
    (void)stage;
#endif
    return true;
}
bool failure(std::string& error, const char* stage, int code) {
    diagnostic = std::string("etapa=") + stage + (strncmp(stage, "thread-", 7) == 0 ? "\npthread=" : "\nerrno=") + std::to_string(code) + " (" + strerror(code) + ")";
    error = diagnostic;
    sfm_diag::write("FTP", diagnostic);
    return false;
}
void join(pthread_t& thread, bool& joinable) { if (joinable) { pthread_join(thread, nullptr); joinable = false; } }
int spawn(pthread_t& thread, void* (*entry)(void*), void* arg, const char* stage) {
    if (!before(stage)) return errno;
    pthread_attr_t attr;
    int code = pthread_attr_init(&attr);
    if (code) return code;
    // Pilha explicita; buffers de transferencia permanecem no heap.
    code = pthread_attr_setstacksize(&attr, 256 * 1024);
    if (!code) code = pthread_create(&thread, &attr, entry, arg);
    pthread_attr_destroy(&attr);
    return code;
}

bool nonblocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    return flags >= 0 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) == 0;
}
bool waitSocket(int fd, bool writing, unsigned timeoutMs = 20000) {
    auto deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(timeoutMs);
    while (active) {
        fd_set set; FD_ZERO(&set); FD_SET(fd, &set);
        timeval instant{0, 0};
        int ready = select(fd + 1, writing ? nullptr : &set, writing ? &set : nullptr, nullptr, &instant);
        if (ready > 0) return true;
        if (ready < 0 && errno != EINTR) return false;
        if (timeoutMs && std::chrono::steady_clock::now() >= deadline) { errno = ETIMEDOUT; return false; }
        // Dormir fora da chamada BSD libera a sessao IPC para outros clientes e Drive.
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    errno = ECANCELED; return false;
}
bool writeAll(int fd, const char* p, size_t n) {
    while (n && active) {
        ssize_t k = send(fd, p, n, 0);
        if (k < 0 && errno == EINTR) continue;
        if (k < 0 && (errno == EAGAIN || errno == EWOULDBLOCK) && waitSocket(fd, true)) continue;
        if (k <= 0) return false;
        p += k; n -= size_t(k);
    }
    return n == 0;
}
bool reply(int fd, int code, const std::string &msg) {
    std::string s = std::to_string(code) + " " + msg + "\r\n";
    return writeAll(fd, s.data(), s.size());
}
std::string joined(const std::string& dir, const std::string& file) {
    return dir + (dir.back() == '/' ? "" : "/") + file;
}
bool resolve(const std::string& cwd, const std::string& arg, std::string& out) {
    std::string logical = arg.empty() ? cwd.substr(5) :
        (arg[0] == '/' ? arg : cwd.substr(5) + (cwd == ROOT ? "" : "/") + arg);
    std::vector<std::string> names;
    std::string name;
    logical += "/";
    for (unsigned char c : logical) {
        if (c == '/') {
            if (name == "..") { if (!names.empty()) names.pop_back(); }
            else if (!name.empty() && name != ".") names.push_back(name);
            name.clear();
        } else {
            if (c == '\\' || c == ':' || c < 32 || c == 127) return false;
            name += char(c);
            if (name.size() > 255) return false;
        }
    }
    out = ROOT;
    for (size_t i = 0; i < names.size(); i++) {
        if (i) out += "/";
        out += names[i];
    }
    return out.size() < 1024;
}
std::string virtualPath(const std::string& real) {
    return real == ROOT ? "/" : "/" + real.substr(ROOT.size());
}
bool exists(const std::string& p) { struct stat st; return stat(p.c_str(), &st) == 0; }
bool isDir(const std::string& p) {
    struct stat st; return stat(p.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
bool isRegular(const std::string& p) {
    struct stat st; return stat(p.c_str(), &st) == 0 && S_ISREG(st.st_mode);
}
bool parentExists(const std::string& p) {
    if (p == ROOT) return false;
    size_t slash = p.find_last_of('/');
    return slash != std::string::npos && isDir(p.substr(0, slash + 1));
}
std::string stamp(time_t timestamp) {
    struct tm tmval{};
    gmtime_r(&timestamp, &tmval);
    char b[24]; strftime(b, sizeof(b), "%Y%m%d%H%M%S", &tmval);
    return b;
}
std::string listing(const std::string& dir, const std::string& kind) {
    std::string result;
    DIR* dp = opendir(dir.c_str());
    if (!dp) return result;
    dirent* ent;
    while ((ent = readdir(dp))) {
        std::string name(ent->d_name);
        if (name == "." || name == "..") continue;
        std::string full = joined(dir, name);
        struct stat st{};
        if (stat(full.c_str(), &st) != 0) continue;
        if (kind == "NLST") { result += name + "\r\n"; continue; }
        if (kind == "MLSD") {
            result += std::string("type=") + (S_ISDIR(st.st_mode) ? "dir" : "file") +
                ";size=" + std::to_string((unsigned long long)st.st_size) +
                ";modify=" + stamp(st.st_mtime) + "; " + name + "\r\n";
        } else {
            struct tm tmval{}; localtime_r(&st.st_mtime, &tmval);
            char ts[24]; strftime(ts, sizeof(ts), "%b %d %H:%M", &tmval);
            result += std::string(S_ISDIR(st.st_mode) ? "drwxr-xr-x" : "-rw-r--r--") +
                " 1 owner group " + std::to_string((unsigned long long)st.st_size) +
                " " + ts + " " + name + "\r\n";
        }
    }
    closedir(dp);
    return result;
}
// File transfers and the listener are interruptible by the UI Stop button.
int passiveListener() {
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) return -1;
    int yes = 1;
    setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    #ifdef HOST_TEST
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
#else
    addr.sin_addr.s_addr = INADDR_ANY;
#endif
    addr.sin_port = 0;
    if (bind(fd, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(fd, 1) != 0) {
        close(fd); return -1;
    }
    if (!nonblocking(fd)) { close(fd); return -1; }
    return fd;
}
int acceptData(int passive, int control) {
    auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(15);
    while (active && std::chrono::steady_clock::now() < deadline) {
        if (!waitSocket(passive, false, 15000)) break;
        sockaddr_in remote{}; socklen_t len = sizeof(remote);
        int data = accept(passive, (sockaddr*)&remote, &len);
        if (data < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
        if (data < 0) return -1;
        if (!nonblocking(data)) { close(data); return -1; }
        sockaddr_in ctrlPeer{}; len = sizeof(ctrlPeer);
        if (getpeername(control, (sockaddr*)&ctrlPeer, &len) != 0 ||
            ctrlPeer.sin_addr.s_addr != remote.sin_addr.s_addr) {
            close(data); continue;
        }
        timeval timeout{20, 0};
        setsockopt(data, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
        setsockopt(data, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
        return data;
    }
    return -1;
}
bool readLine(int fd, std::string& result) {
    result.clear();
    while (active && result.size() < 2048) {
        // Cliente parado 10 min (celular que saiu do Wi-Fi sem avisar) libera a vaga.
        if (!waitSocket(fd, false, 600000)) return false;
        char c;
        ssize_t got = recv(fd, &c, 1, 0);
        if (got < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
        if (got <= 0) return false;
        if (c == '\n') return true;
        if (c != '\r') result += c;
    }
    return false;
}
bool writeFile(int fd, FILE* file) {
    sfm_diag::write("FTP", "Inicio download");
    std::vector<char> buf(131072);
    size_t size;
    while (active && (size = fread(buf.data(), 1, buf.size(), file)) != 0) {
        if (!writeAll(fd, buf.data(), size)) return false;
        totalBytes += size;
        transferBytes += size;
    }
    return active && !ferror(file);
}
unsigned lastFsResult() {
#ifdef HOST_TEST
    return 0;
#else
    return fsdevGetLastResult();
#endif
}
struct TransferFailure {
    std::string stage;
    int code = 0;
    bool local = false;
    unsigned result = 0;
};
bool receiveFile(int fd, FILE *file, uint64_t &received, TransferFailure &failure,
                 sfm::security::Sha256 &digest) {
    sfm_diag::write("FTP", "Inicio upload");
    std::vector<char> buf(131072);
    for (;;) {
        if (!active) {
            failure = {"servico-parando", ECANCELED, false};
            return false;
        }
        ssize_t count = recv(fd, buf.data(), buf.size(), 0);
        if (count == 0) return true;
        if (count < 0 && errno == EINTR) continue;
        if (count < 0 && (errno == EAGAIN || errno == EWOULDBLOCK) && waitSocket(fd, false)) continue;
        if (count < 0) {
            failure = {"receber-upload", errno, false};
            sfm_diag::write("ERRO", "recv errno=" + std::to_string(failure.code));
            return false;
        }
        received += uint64_t(count);
        digest.update(reinterpret_cast<const uint8_t *>(buf.data()), size_t(count));
        size_t remaining = (size_t)count, index = 0;
        while (remaining) {
            size_t n = fwrite(buf.data() + index, 1, remaining, file);
            if (!n) {
                failure = {"gravar-upload", errno ? errno : EIO, true, lastFsResult()};
                sfm_diag::write("ERRO", "fwrite errno=" + std::to_string(failure.code));
                return false;
            }
            remaining -= n; index += n;
        }
        totalBytes += (unsigned long long)count;
        transferBytes += (unsigned long long)count;
    }
}
bool renameExclusive(const std::string &from, const std::string &to) {
#ifdef HOST_TEST
    return syscall(SYS_renameat2, AT_FDCWD, from.c_str(), AT_FDCWD, to.c_str(), 1u) == 0;
#else
    return rename(from.c_str(), to.c_str()) == 0;
#endif
}
// Serializa somente a publicação/verificação FTP; a recepção e o Drive continuam independentes.
std::mutex publicationLock;
std::atomic<uint64_t> uploadSequence{0};

struct DiskProblem {
    std::string stage;
    int code = 0;
    unsigned result = 0;
};
bool diskProblem(DiskProblem &error, const std::string &stage, int code, bool native = false) {
    error = {stage, code ? code : EIO, native ? lastFsResult() : 0};
    return false;
}
struct FileState {
    enum Type { Missing, Regular, Other, Unknown } type = Unknown;
    uint64_t size = 0;
    int code = 0;
    unsigned result = 0;
};
FileState inspectPath(const std::string &path) {
    struct stat info {};
    if (lstat(path.c_str(), &info) != 0) {
        int code = errno;
        unsigned result = lastFsResult();
        return {code == ENOENT ? FileState::Missing : FileState::Unknown, 0, code, result};
    }
    return {S_ISREG(info.st_mode) && info.st_size >= 0 ? FileState::Regular : FileState::Other,
            info.st_size >= 0 ? uint64_t(info.st_size) : 0, 0, 0};
}
std::string stateText(const FileState &state) {
    if (state.type == FileState::Missing)
        return "ausente";
    if (state.type == FileState::Regular)
        return "regular:" + std::to_string(state.size);
    if (state.type == FileState::Other)
        return "tipo-incompatível";
    return "não-confirmado(errno=" + std::to_string(state.code) + ",Result=" + std::to_string(state.result) +
           ")";
}
// Leitura integral com memória limitada. Hash não é gravado no log do usuário.
bool proveFile(const std::string &path, uint64_t &size, std::string &hash, DiskProblem &error,
               const char *stage) {
    int flags = O_RDONLY;
#ifdef O_NOFOLLOW
    flags |= O_NOFOLLOW;
#endif
    int fd = open(path.c_str(), flags);
    if (fd < 0)
        return diskProblem(error, std::string(stage) + "-abrir", errno, true);
    bool ok = true;
    struct stat info {};
    if (fstat(fd, &info) != 0)
        ok = diskProblem(error, std::string(stage) + "-fstat", errno, true);
    else if (!S_ISREG(info.st_mode) || info.st_size < 0)
        ok = diskProblem(error, std::string(stage) + "-tipo", EINVAL);
    if (ok)
        size = uint64_t(info.st_size);
    sfm::security::Sha256 digest;
    uint64_t count = 0;
    std::vector<uint8_t> buffer(65536);
    while (ok) {
        if (!active) {
            ok = diskProblem(error, std::string(stage) + "-cancelado", ECANCELED);
            break;
        }
        ssize_t got = read(fd, buffer.data(), buffer.size());
        if (got < 0 && errno == EINTR)
            continue;
        if (got < 0) {
            ok = diskProblem(error, std::string(stage) + "-ler", errno, true);
            break;
        }
        if (!got)
            break;
        if (uint64_t(got) > size - count) {
            ok = diskProblem(error, std::string(stage) + "-cresceu", EIO);
            break;
        }
        digest.update(buffer.data(), size_t(got));
        count += uint64_t(got);
    }
    if (ok && count != size)
        ok = diskProblem(error, std::string(stage) + "-tamanho", EIO);
    if (ok && fstat(fd, &info) != 0)
        ok = diskProblem(error, std::string(stage) + "-fstat-final", errno, true);
    if (ok && (!S_ISREG(info.st_mode) || info.st_size < 0 || uint64_t(info.st_size) != size))
        ok = diskProblem(error, std::string(stage) + "-mudou", EIO);
    int closed = close(fd);
    int cause = errno;
    unsigned result = closed ? lastFsResult() : 0;
    if (closed && ok) {
        error = {std::string(stage) + "-fechar", cause, result};
        ok = false;
    }
    if (!ok)
        return false;
    FileState named = inspectPath(path);
    if (named.type != FileState::Regular || named.size != size) {
        error = {std::string(stage) + "-caminho", named.code ? named.code : EIO, named.result};
        return false;
    }
    hash = digest.finish();
    return true;
}
struct RenameProof {
    int rc = 1, code = 0;
    unsigned result = 0, collisions = 0;
    std::string text() const {
        return rc == 1 ? "não-executado"
                       : "rc=" + std::to_string(rc) + " errno=" + std::to_string(code) +
                             " Result=" + std::to_string(result) + " colisões=" + std::to_string(collisions);
    }
};
bool moveChecked(const std::string &from, const std::string &to, RenameProof &proof) {
    bool ok = renameExclusive(from, to);
    proof.rc = ok ? 0 : -1;
    proof.code = ok ? 0 : errno;
    proof.result = ok ? 0 : lastFsResult();
    if (!ok && proof.code == EEXIST)
        ++proof.collisions;
    return ok;
}
struct Publication {
    std::string backup;
    RenameProof backupRename, publishRename;
    uint64_t size = 0;
    bool integrity = false, backupIntegrity = false;
};
bool finalizeUpload(const std::string &dest, const std::string &part, uint64_t received,
                    const std::string &digest, Publication &proof, DiskProblem &error) {
    if (!before("renomear-upload"))
        return diskProblem(error, "renomear-upload", errno);
    FileState target = inspectPath(dest);
    if (target.type == FileState::Unknown) {
        error = {"examinar-destino", target.code, target.result};
        return false;
    }
    if (target.type == FileState::Other)
        return diskProblem(error, "tipo-destino", EINVAL);
    if (target.type == FileState::Regular) {
        uint64_t oldSize = 0;
        std::string oldHash;
        event("Verificando arquivo anterior: " + virtualPath(dest));
        if (!proveFile(dest, oldSize, oldHash, error, "verificar-anterior"))
            return false;
        bool moved = false;
        for (unsigned slot = 0; slot < 1024; ++slot) {
            proof.backup = dest + ".sfm-backup" + (slot ? "." + std::to_string(slot) : "");
            if (moveChecked(dest, proof.backup, proof.backupRename)) {
                moved = true;
                break;
            }
            if (proof.backupRename.code != EEXIST) {
                error = {"renomear-backup", proof.backupRename.code, proof.backupRename.result};
                return false;
            }
        }
        if (!moved)
            return diskProblem(error, "reservar-backup", EEXIST);
        uint64_t backupSize = 0;
        std::string backupHash;
        event("Verificando backup: " + virtualPath(proof.backup));
        if (!proveFile(proof.backup, backupSize, backupHash, error, "verificar-backup"))
            return false;
        if (backupSize != oldSize || backupHash != oldHash)
            return diskProblem(error, "integridade-backup", EIO);
        proof.backupIntegrity = true;
        FileState previous = inspectPath(dest);
        if (previous.type != FileState::Missing)
            return diskProblem(error, "origem-backup-ainda-presente", previous.code ? previous.code : EEXIST);
    }
    if (!moveChecked(part, dest, proof.publishRename)) {
        error = {"publicar-upload", proof.publishRename.code, proof.publishRename.result};
        return false;
    }
    event("Verificando publicação por releitura integral: " + virtualPath(dest));
    if (!before("verificar-publicacao"))
        return diskProblem(error, "verificar-publicacao", errno);
    std::string publishedHash;
    if (!proveFile(dest, proof.size, publishedHash, error, "verificar-publicacao"))
        return false;
    if (proof.size != received)
        return diskProblem(error, "tamanho-publicado", EIO);
    if (publishedHash != digest)
        return diskProblem(error, "integridade-publicada", EIO);
    if (!proof.backup.empty()) {
        FileState backup = inspectPath(proof.backup);
        if (backup.type != FileState::Regular)
            return diskProblem(error, "backup-nao-confirmado", backup.code ? backup.code : EIO);
    }
    proof.integrity = true;
    return true;
}

void session(int fd, int slotIndex) {
    ClientSlot& slot = clients[slotIndex];
    connectedClients++;
    sockaddr_in peer{}; socklen_t peerLen=sizeof(peer);
    std::string device="Cliente FTP";
    if (getpeername(fd,(sockaddr*)&peer,&peerLen)==0) {
        char ip[INET_ADDRSTRLEN]={0};
        if (inet_ntop(AF_INET,&peer.sin_addr,ip,sizeof(ip))) device=ip;
    }
    event("Conectado: "+device);
    reply(fd, 220, "Switch File Manager FTP ready");
    std::string cwd = ROOT, pendingRename, cmd;
    bool cwdConfirmed = true;
    int passive = -1;
    bool activeMode=false;
    sockaddr_in activeAddr{};
    uint64_t restartAt = 0;
    uint64_t expectedUpload = UINT64_MAX;
    auto resetPasv = [&]() { if (passive >= 0) { close(passive); passive = -1; } };
    while (active && readLine(fd, cmd)) {
        size_t space = cmd.find(' ');
        std::string op = cmd.substr(0, space);
        std::transform(op.begin(), op.end(), op.begin(), [](unsigned char c) { return (char)std::toupper(c); });
        std::string arg = space == std::string::npos ? "" : cmd.substr(space + 1);
        if (op == "USER") { reply(fd, 331, "Anonymous login, enter any password"); continue; }
        if (op == "PASS") { reply(fd, 230, "Anonymous access granted"); continue; }
        if (op == "QUIT") { reply(fd, 221, "Goodbye"); break; }
        if (op == "NOOP") { reply(fd, 200, "OK"); continue; }
        if (op == "SYST") { reply(fd, 215, "UNIX Type: L8"); continue; }
        if (op == "FEAT") {
            const std::string feat = "211-Features:\r\n UTF8\r\n EPSV\r\n PASV\r\n SIZE\r\n MDTM\r\n MLSD\r\n MLST type*;size*;modify*;\r\n REST STREAM\r\n211 End\r\n";
            writeAll(fd, feat.data(), feat.size()); continue;
        }
        if (op == "ALLO") {
            errno = 0;
            char *end = nullptr;
            unsigned long long size = strtoull(arg.c_str(), &end, 10);
            if (!arg.empty() && end && !*end && errno != ERANGE)
                expectedUpload = size;
            reply(fd, 202, "Allocation recorded when size is valid");
            continue;
        }
        if (op == "OPTS" || op == "TYPE" || op == "MODE" || op == "STRU" || op == "CLNT") {
            reply(fd, 200, "OK"); continue;
        }
        if (op == "PWD" || op == "XPWD") { reply(fd, 257, "\"" + virtualPath(cwd) + "\""); continue; }
        if (op == "REST") {
            if (arg.empty() || arg.find_first_not_of("0123456789") != std::string::npos) {
                reply(fd, 501, "Invalid offset"); continue;
            }
            char* end = nullptr;
            unsigned long long value = strtoull(arg.c_str(), &end, 10);
            if (!end || *end) { reply(fd, 501, "Invalid offset"); continue; }
            restartAt = value;
            reply(fd, 350, "Restart position accepted"); continue;
        }
        if (op == "STAT") { reply(fd, 211, "FTP active; transfers: " + std::to_string(transfersDone.load())); continue; }
        if (op == "PASV" || op == "EPSV") {
            activeMode=false;
            resetPasv();
            passive = passiveListener();
            if (passive < 0) { reply(fd, 425, "Cannot open data port"); continue; }
            sockaddr_in a{}; socklen_t len = sizeof(a);
            getsockname(passive, (sockaddr*)&a, &len);
            unsigned port = ntohs(a.sin_port);
            if (op == "EPSV") reply(fd, 229, "Entering Extended Passive Mode (|||" + std::to_string(port) + "|)");
            else {
                sockaddr_in local{}; len = sizeof(local);
                if (getsockname(fd, (sockaddr*)&local, &len) != 0) { resetPasv(); reply(fd, 425, "IP detection failed"); continue; }
                const auto* p = reinterpret_cast<const unsigned char*>(&local.sin_addr.s_addr);
                reply(fd, 227, "Entering Passive Mode (" + std::to_string(p[0]) + "," + std::to_string(p[1]) + "," + std::to_string(p[2]) + "," + std::to_string(p[3]) + "," + std::to_string(port / 256) + "," + std::to_string(port % 256) + ")");
            }
            continue;
        }
        if (op == "PORT" || op == "EPRT") {
            resetPasv(); activeMode=false;
            sockaddr_in peer{}; socklen_t peerLen=sizeof(peer);
            if(getpeername(fd,(sockaddr*)&peer,&peerLen)!=0){reply(fd,501,"Peer not found");continue;}
            sockaddr_in target{};target.sin_family=AF_INET;
            int port=0;
            if(op=="PORT"){
                unsigned a[6];char extra=0;
                if(sscanf(arg.c_str(),"%u,%u,%u,%u,%u,%u%c",&a[0],&a[1],&a[2],&a[3],&a[4],&a[5],&extra)!=6 ||
                    a[0]>255||a[1]>255||a[2]>255||a[3]>255||a[4]>255||a[5]>255){reply(fd,501,"Invalid PORT");continue;}
                char ip[32];snprintf(ip,sizeof(ip),"%u.%u.%u.%u",a[0],a[1],a[2],a[3]);
                if(inet_pton(AF_INET,ip,&target.sin_addr)!=1){reply(fd,501,"Invalid IP");continue;}
                port=(a[4]<<8)|a[5];
            }else{
                // EPRT |1|ipv4|port|, delimiter can be any printable char
                if(arg.size()<7){reply(fd,501,"Invalid EPRT");continue;}
                char delim=arg[0];size_t b=arg.find(delim,1),c=arg.find(delim,b==std::string::npos?b:b+1),d=arg.find(delim,c==std::string::npos?c:c+1);
                if(b==std::string::npos||c==std::string::npos||d!=arg.size()-1||arg.substr(1,b-1)!="1") {reply(fd,522,"IPv4 only");continue;}
                std::string ip=arg.substr(b+1,c-b-1),num=arg.substr(c+1,d-c-1);
                if(num.empty()||num.find_first_not_of("0123456789")!=std::string::npos||num.size()>5||inet_pton(AF_INET,ip.c_str(),&target.sin_addr)!=1){reply(fd,501,"Invalid EPRT");continue;}
                port=atoi(num.c_str());
            }
            if(port<1024||port>65535||target.sin_addr.s_addr!=peer.sin_addr.s_addr){reply(fd,501,"Active data target denied");continue;}
            target.sin_port=htons(port);activeAddr=target;activeMode=true;
            reply(fd,200,"Active connection configured");continue;
        }
        if (op == "ABOR") { resetPasv(); activeMode=false; reply(fd, 226, "Aborted"); continue; }
        if (op == "CDUP" || op == "XCUP") arg = "..";
        if (op == "LIST" && !arg.empty() && arg[0] == '-') arg.clear();
        std::string path;
        const bool cwdCommand = op == "CWD" || op == "XCWD" || op == "CDUP" || op == "XCUP";
        if (!resolve(cwd, arg, path)) {
            if (cwdCommand) {
                cwdConfirmed = false;
                event("etapa=cwd-rejeitado; caminho inválido; STOR relativo bloqueado");
            }
            reply(fd, 550, "Invalid path");
            continue;
        }
        const bool mutation = op == "STOR" || op == "DELE" || op == "RMD" || op == "XRMD" || op == "RNFR" ||
                              op == "RNTO" || op == "MKD";
        if (sfm::paths::protectedData(path) || (mutation && sfm::paths::protectedExecutable(path))) {
            reply(
                fd, 550,
                "SFM private data or running installation protected; close app before Android installation");
            event("codigo=550 etapa=protecao-instalacao; comando=" + op);
            continue;
        }
        auto mutationReply = [&](int code, const std::string &message) {
            bool sent = reply(fd, code, message);
            recordFilesystemCommand("comando=" + op + " codigo=" + std::to_string(code) +
                                    " origem=" + device + ":" + std::to_string(ntohs(peer.sin_port)) +
                                    " virtual=" + virtualPath(path) + " real=" + path +
                                    (pendingRename.empty() ? "" : " origem-rename=" + pendingRename) +
                                    " resposta=" + (sent ? "enviada" : "não-transmitida"));
        };
        if (cwdCommand) {
            struct stat folder {};
            int rc = stat(path.c_str(), &folder);
            int cause = rc ? errno : ENOTDIR;
            if (rc == 0 && S_ISDIR(folder.st_mode)) {
                cwd = path;
                cwdConfirmed = true;
                event("CWD=" + virtualPath(cwd));
                reply(fd, 250, "Directory changed");
            } else {
                cwdConfirmed = false;
                event("etapa=cwd-falhou destino=" + virtualPath(path) + " errno=" + std::to_string(cause));
                reply(fd, 550, "CWD failed; confirm a valid remote directory before relative STOR");
            }
        } else if (op == "SIZE") {
            struct stat st{};
            if (stat(path.c_str(), &st) == 0 && S_ISREG(st.st_mode)) reply(fd, 213, std::to_string((unsigned long long)st.st_size));
            else reply(fd, 550, "Not a file");
        } else if (op == "MLST") {
            struct stat st{};
            if(stat(path.c_str(),&st)!=0){reply(fd,550,"Not found");continue;}
            std::string facts="type="+std::string(S_ISDIR(st.st_mode)?"dir":"file")+
                ";size="+std::to_string((unsigned long long)st.st_size)+
                ";modify="+stamp(st.st_mtime)+";";
            std::string result="250-Listing\r\n "+facts+" "+virtualPath(path)+"\r\n250 End\r\n";
            writeAll(fd,result.data(),result.size());
            continue;
        } else if (op == "MDTM") {
            struct stat st{};
            if (stat(path.c_str(), &st) == 0) reply(fd, 213, stamp(st.st_mtime));
            else reply(fd, 550, "Not found");
        } else if (op == "MKD" || op == "XMKD") {
            if (path != ROOT && parentExists(path) && mkdir(path.c_str(), 0777) == 0) {
                changesDone++;
                mutationReply(257, "\"" + virtualPath(path) + "\" created");
            } else
                mutationReply(550, "Create failed");
        } else if (op == "RMD" || op == "XRMD") {
            if (path != ROOT && rmdir(path.c_str()) == 0) {
                changesDone++;
                mutationReply(250, "Directory removed");
            } else
                mutationReply(550, "Remove failed");
        } else if (op == "DELE") {
            if (path != ROOT && isRegular(path) && unlink(path.c_str()) == 0) {
                changesDone++;
                mutationReply(250, "File deleted");
            } else
                mutationReply(550, "Delete failed");
        } else if (op == "RNFR") {
            if (path != ROOT && exists(path)) {
                pendingRename = path;
                mutationReply(350, "Ready for RNTO");
            } else
                mutationReply(550, "Not found");
        } else if (op == "RNTO") {
            if (!pendingRename.empty() && path != ROOT && !exists(path) && parentExists(path) &&
                rename(pendingRename.c_str(), path.c_str()) == 0) {
                changesDone++;
                mutationReply(250, "Renamed");
            } else
                mutationReply(550, "Rename failed");
            pendingRename.clear();
        } else if (op == "LIST" || op == "NLST" || op == "MLSD" || op == "RETR" || op == "STOR") {
            if (passive < 0 && !activeMode) { reply(fd, 425, "Use PASV, EPSV or PORT first"); continue; }
            bool isListing = op == "LIST" || op == "NLST" || op == "MLSD";
            const uint64_t uploadId = op == "STOR" ? ++uploadSequence : 0;
            const uint64_t announced = op == "STOR" ? expectedUpload : UINT64_MAX;
            if (op == "STOR") {
                expectedUpload = UINT64_MAX;
                event("STOR origem=" + device + ":" + std::to_string(ntohs(peer.sin_port)) +
                      " argumento=" + arg);
                event("STOR virtual=" + virtualPath(path) + " real=" + path);
                transferEvent("STOR id=" + std::to_string(uploadId) +
                              " codigo=pendente; aguardando dados/verificação; destino=" + virtualPath(path) +
                              " real=" + path);
            }
            if (op == "STOR" && !cwdConfirmed && (arg.empty() || arg[0] != '/')) {
                resetPasv();
                activeMode = false;
                expectedUpload = UINT64_MAX;
                transferEvent(
                    "STOR codigo=553 etapa=destino-nao-confirmado; nenhum arquivo criado após CWD falho");
                reply(fd, 553, "Previous CWD failed; send valid CWD or an absolute STOR path");
                continue;
            }
            if ((isListing && !isDir(path)) || (op == "RETR" && !isRegular(path)) ||
                (op == "STOR" && (path == ROOT || !parentExists(path) || (exists(path) && !isRegular(path))))) {
                if (op == "STOR")
                    transferEvent("STOR id=" + std::to_string(uploadId) +
                                  " codigo=550 etapa=validar-caminho; virtual=" + virtualPath(path) +
                                  " real=" + path + "; nenhum byte recebido");
                resetPasv(); reply(fd, 550, "Unavailable path"); continue;
            }
            FILE* file = nullptr;
            std::string temporary;
            int openCause = 0;
            unsigned openResult = 0;
            if (op == "RETR") {
                file = fopen(path.c_str(), "rb");
                if (file && restartAt && fseeko(file, (off_t)restartAt, SEEK_SET) != 0) { fclose(file); file = nullptr; }
            } else if (op == "STOR") {
                if (restartAt) {
                    resetPasv();
                    transferEvent(
                        "STOR codigo=502; retomada de upload não suportada; nenhum arquivo alterado");
                    reply(fd, 502, "Upload resume not supported");
                    restartAt = 0;
                    continue;
                }
                // Um parcial que sobrou de um envio que falhou é preservado (pode
                // ser o arquivo inteiro), mas não pode travar o reenvio: usa o
                // próximo nome livre "<nome>.N.sfm-part".
                temporary = path + ".sfm-part";
                int out = open(temporary.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
                for (int n = 2; out < 0 && errno == EEXIST && n < 50; ++n) {
                    temporary = path + "." + std::to_string(n) + ".sfm-part";
                    out = open(temporary.c_str(), O_WRONLY | O_CREAT | O_EXCL, 0600);
                }
                if (out >= 0) file = fdopen(out, "wb");
                if (!file) {
                    openCause = errno;
                    openResult = out < 0 ? lastFsResult() : 0;
                }
                if (out >= 0 && !file) close(out);
            }
            restartAt = 0;
            if (file) setvbuf(file, nullptr, _IOFBF, 131072);
            if (!isListing && !file) {
                int cause = op == "STOR" ? openCause : errno;
                resetPasv();
                event("etapa=abrir-arquivo cwd=" + virtualPath(cwd) + " destino=" + virtualPath(path) +
                      " errno=" + std::to_string(cause));
                if (op == "STOR")
                    transferEvent("STOR id=" + std::to_string(uploadId) +
                                  " codigo=" + std::to_string(cause == EEXIST ? 550 : 451) +
                                  " etapa=abrir-arquivo errno=" + std::to_string(cause) +
                                  " Result=" + std::to_string(openResult) + " virtual=" + virtualPath(path) +
                                  " real=" + path + "; dados/parciais preservados");
                reply(fd, cause == EEXIST ? 550 : 451,
                      "stage=abrir-arquivo errno=" + std::to_string(cause) +
                          "; existing files/partials preserved");
                continue;
            }
            transferBytes = 0;
            if (op == "STOR")
                event("STOR cwd=" + virtualPath(cwd) + " destino=" + virtualPath(path));
            else if (op == "RETR") event("Download iniciado por " + device);
            reply(fd, 150, "Opening data connection");
            int data=-1;
            if(activeMode) {
                data=socket(AF_INET,SOCK_STREAM,0);
                if(data>=0){
                    timeval t{4,0};setsockopt(data,SOL_SOCKET,SO_SNDTIMEO,&t,sizeof(t));
                    // Nonblocking connect avoids hanging the Switch when the phone is unreachable.
                    int flags=fcntl(data,F_GETFL,0);
                    if(flags>=0)fcntl(data,F_SETFL,flags|O_NONBLOCK);
                    int rc=connect(data,(sockaddr*)&activeAddr,sizeof(activeAddr));
                    if(rc!=0&&errno==EINPROGRESS){
                        rc = waitSocket(data, true, 3000) ? 1 : -1;
                        int err=0;socklen_t sz=sizeof(err);
                        if(rc>0&&getsockopt(data,SOL_SOCKET,SO_ERROR,&err,&sz)==0&&err==0)rc=0;
                        else rc=-1;
                    }
                    if (data >= 0 && !nonblocking(data)) rc = -1;
                    if(rc!=0){close(data);data=-1;}
                    else{timeval timeout{20,0};setsockopt(data,SOL_SOCKET,SO_RCVTIMEO,&timeout,sizeof(timeout));setsockopt(data,SOL_SOCKET,SO_SNDTIMEO,&timeout,sizeof(timeout));}
                }
            }else data=acceptData(passive, fd);
            resetPasv();activeMode=false;
            // SFM_FTP_PERF_0106: buffers de dados maiores, sem alterar o protocolo.
            if (data >= 0) {
                const int socketBuffer = 262144;
                setsockopt(data, SOL_SOCKET, SO_RCVBUF, &socketBuffer, sizeof(socketBuffer));
                setsockopt(data, SOL_SOCKET, SO_SNDBUF, &socketBuffer, sizeof(socketBuffer));
            }
            slot.data=data;
            bool ok = data >= 0;
            uint64_t received = 0;
            sfm::security::Sha256 incomingDigest;
            unsigned errorResult = 0;
            std::string errorStage;
            int errorCode = 0;
            bool localError = false;
            auto problem = [&](const char *stage, int code, bool local, unsigned native = 0) {
                if (errorStage.empty()) {
                    errorStage = stage;
                    errorCode = code ? code : EIO;
                    localError = local;
                    errorResult = native;
                }
                sfm_diag::write("FTP", "etapa=" + std::string(stage) + " errno=" + std::to_string(code) +
                                           " destino=" + virtualPath(path));
                ok = false;
            };
            if (!ok)
                problem("canal-dados", errno, false);
            if (ok && isListing) {
                std::string contents = listing(path, op);
                ok = writeAll(data, contents.data(), contents.size());
                if(ok){listingsDone++;event("Listagem: " + virtualPath(path));}
            } else if (ok && op == "RETR") {
                ok = writeFile(data, file);
            } else if (ok && op == "STOR") {
                TransferFailure failure;
                ok = receiveFile(data, file, received, failure, incomingDigest);
                if (!ok)
                    problem(failure.stage.c_str(), failure.code, failure.local, failure.result);
                if (ok && announced != UINT64_MAX && received != announced)
                    problem("tamanho-upload", EIO, false);
            }
            if (data >= 0) { shutdown(data, SHUT_RDWR); close(data); }
            slot.data=-1;
            if (file) {
                if (op == "STOR") {
                    if (!before("flush-upload") || fflush(file) != 0)
                        problem("flush-upload", errno, true, lastFsResult());
                    if (!before("sincronizar-upload") || fsync(fileno(file)) != 0)
                        problem("sincronizar-upload", errno, true, lastFsResult());
                }
                const bool closeAllowed = op != "STOR" || before("fechar-upload");
                const int injected = closeAllowed ? 0 : errno;
                const int closed = fclose(file);
                const int closeCode = errno;
                if (closed != 0 || !closeAllowed)
                    problem("fechar-upload", closed ? closeCode : injected, true,
                            closed ? lastFsResult() : 0);
            }
            Publication proof;
            std::unique_lock<std::mutex> publication(publicationLock, std::defer_lock);
            if (op == "STOR") {
                expectedUpload = UINT64_MAX;
                if (ok) {
                    publication.lock();
                    DiskProblem disk;
                    if (!finalizeUpload(path, temporary, received, incomingDigest.finish(), proof, disk))
                        problem(disk.stage.c_str(), disk.code, true, disk.result);
                }
                const std::string id = "STOR id=" + std::to_string(uploadId) + " ";
                const std::string origin = device + ":" + std::to_string(ntohs(peer.sin_port));
                const FileState final = inspectPath(path), partial = inspectPath(temporary);
                const std::string backupState =
                    proof.backup.empty() ? "não-criado" : stateText(inspectPath(proof.backup));
                if (ok && (final.type != FileState::Regular || final.size != received)) {
                    proof.integrity = false;
                    problem("confirmacao-final", final.code ? final.code : EIO, true, final.result);
                }
                const int response = ok ? 226 : (localError ? 451 : 426);
                const std::string counters =
                    "esperados=" +
                    (announced == UINT64_MAX ? std::string("não-anunciado") : std::to_string(announced)) +
                    " recebidos=" + std::to_string(received) + " publicados=" + std::to_string(proof.size) +
                    " integridade=" + (proof.integrity ? "SHA256-ok" : "não-confirmada");
                event(id + "origem=" + origin + " comando=STOR argumento=" + arg +
                      " cwd=" + virtualPath(cwd));
                event(id + "virtual=" + virtualPath(path) + " real=" + path);
                event(id + "parcial_real=" + temporary + " parcial=" + stateText(partial));
                event(id + "backup_real=" + proof.backup + " backup=" + backupState +
                      " integridade-backup=" + (proof.backupIntegrity ? "SHA256-ok" : "não-confirmada"));
                event(id + "rename-backup=" + proof.backupRename.text() +
                      " rename-publicação=" + proof.publishRename.text());
                const std::string details =
                    "STOR codigo=" + std::to_string(response) + " destino=" + virtualPath(path) + "\n" +
                    "id=" + std::to_string(uploadId) + " origem=" + origin + " real=" + path + "\n" +
                    counters + "\nfinal=" + stateText(final) + " parcial=" + stateText(partial) +
                    "\nparcial_real=" + temporary + "\nbackup=" + proof.backup + " estado=" + backupState +
                    " integridade-backup=" + (proof.backupIntegrity ? "SHA256-ok" : "não-confirmada") +
                    "\nrename-backup=" + proof.backupRename.text() +
                    "\nrename-publicação=" + proof.publishRename.text() +
                    "\netapa=" + (errorStage.empty() ? "publicação-verificada" : errorStage) +
                    " errno=" + std::to_string(errorCode) + " Result=" + std::to_string(errorResult);
                // Os campos também ficam em registros separados, evitando cortes de caminho/código no resumo.
                event(id + counters + " codigo=" + std::to_string(response) + " etapa=" + errorStage +
                      " errno=" + std::to_string(errorCode) + " Result=" + std::to_string(errorResult));
                if (ok) {
                    changesDone++;
                    transfersDone++;
                }
                bool sent = reply(fd, response,
                                  ok ? "Published, reopened and SHA256 verified"
                                     : "stage=" + errorStage + " errno=" + std::to_string(errorCode) +
                                           "; publication not confirmed; files preserved");
                int sendCode = sent ? 0 : errno;
                transferEvent(details + "\nresposta=" + (sent ? "enviada" : "não-transmitida") +
                              " errno-controle=" + std::to_string(sendCode));
                event(id + "codigo=" + std::to_string(response) + " resposta=" +
                      (sent ? "enviada" : "não-transmitida") + " errno-controle=" + std::to_string(sendCode));
                transferBytes = 0;
                continue;
            }
            if (ok) {
                if (!isListing) {
                    transfersDone++;
                    transferEvent(op + " codigo=226 destino=" + virtualPath(path));
                }
                sfm_diag::write("FTP", "Concluido: " + op + " " + path);
                reply(fd, 226, "Transfer complete; SD synchronized");
            } else {
                transferEvent(op + " codigo=" + std::to_string(localError ? 451 : 426) +
                              " etapa=" + errorStage + " errno=" + std::to_string(errorCode) +
                              " destino=" + virtualPath(path));
                reply(fd, localError ? 451 : 426,
                      "stage=" + errorStage + " errno=" + std::to_string(errorCode) +
                          "; destination/partial preserved");
            }
            transferBytes = 0;
        } else {
            if (op == "MFMT" || op == "SITE")
                event("Comando " + op +
                      " não implementado; resposta 502, sem alterar o resultado da transferência anterior");
            reply(fd, 502, "Command not supported");
        }
    }
    resetPasv();
    slot.control=-1;
    shutdown(fd, SHUT_RDWR);
    close(fd);
    connectedClients--;
    event("Desconectado: "+device);
}
void serve() {
    while (active) {
        fd_set sockets; FD_ZERO(&sockets); FD_SET(listener, &sockets);
        timeval tv{0, 0};
        int ready = select(listener + 1, &sockets, nullptr, nullptr, &tv);
        if (ready < 0 && errno != EINTR) {
            event("etapa=escutar-select errno=" + std::to_string(errno));
            active = false; break;
        }
        if (!ready) { std::this_thread::sleep_for(std::chrono::milliseconds(10)); continue; }
        if (ready > 0 && active) {
            int fd = accept(listener, nullptr, nullptr);
            if(fd<0)continue;
            if (!nonblocking(fd)) { close(fd); continue; }
            int freeSlot=-1;
            for(int i=0;i<MAX_CLIENTS;i++)if(!clients[i].busy.load()){freeSlot=i;break;}
            if(freeSlot<0){
                const char* msg="421 Too many clients\r\n";
                send(fd,msg,strlen(msg),0);close(fd);continue;
            }
            ClientSlot& slot=clients[freeSlot];
            join(slot.thread, slot.joinable);
            slot.busy=true;slot.control=fd;
            int code = spawn(slot.thread, [](void* arg) -> void* {
                auto index = static_cast<size_t>(reinterpret_cast<uintptr_t>(arg));
                session(clients[index].control.load(), int(index)); clients[index].busy=false;
                return nullptr;
            }, reinterpret_cast<void*>(static_cast<uintptr_t>(freeSlot)), "thread-cliente");
            if (code) {
                slot.busy=false; slot.control=-1;
                // Publicar o diagnostico antes de avisar/fechar o cliente; a UI pode
                // consulta-lo imediatamente apos receber 421.
                event("etapa=thread-cliente pthread=" + std::to_string(code));
                const char* message="421 Thread unavailable\r\n"; send(fd,message,strlen(message),0); close(fd);
            } else slot.joinable = true;
        }
    }
}
} // anonymous namespace

bool running() { return active.load(); }
std::string url() { return address; }
uint64_t bytesTransferred() { return totalBytes.load(); }
unsigned filesCompleted() { return transfersDone.load(); }
uint64_t currentBytes() { return transferBytes.load(); }
unsigned activeClients(){return connectedClients.load();}
unsigned directoryListings(){return listingsDone.load();}
unsigned fileChanges(){return changesDone.load();}
std::string lastActivity(){std::lock_guard<std::mutex> guard(eventLock);return lastEvent;}
std::string lastTransfer() {
    std::lock_guard<std::mutex> guard(eventLock);
    return transferResult;
}
std::string diagnostics() {
    return diagnostic + "\nÚltima transferência: " + lastTransfer() + "\nUltimo evento: " + lastActivity() +
           "\nÚltimo comando de alteração: " + lastFilesystemCommand() + "\n" + sfm::net::diagnostics();
}
#ifdef HOST_TEST
void testFailure(const std::string& stage, int code) { std::lock_guard<std::mutex> guard(injectedLock); injectedStage = stage; injectedCode = code; }
#endif
bool start(std::string& error) {
    std::lock_guard<std::mutex> guard(lifecycleLock);
    error.clear();
    if (active) return true;
    // Limpar somente nossos descritores de uma execucao anterior ja encerrada.
    join(worker, workerJoinable);
    for (auto& slot : clients) join(slot.thread, slot.joinable);
    if (listener >= 0) { close(listener); listener = -1; }
    if (!netReady) {
        if (!sfm::net::acquire(sfm::net::Client::Ftp, error)) { diagnostic = error; return false; }
        netReady = true;
    }
    auto abort = [&]() {
        if (listener >= 0) { close(listener); listener = -1; }
        sfm::net::release(sfm::net::Client::Ftp); netReady = false;
        return false;
    };
    unsigned ip = 0;
    if (!sfm::net::localAddress(ip, error)) { diagnostic = error; return abort(); }
    listener = before("criar-socket") ? socket(AF_INET, SOCK_STREAM, 0) : -1;
    if (listener < 0) { failure(error, "criar-socket", errno); return abort(); }
    int yes = 1;
    if (!before("configurar-socket") || setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) != 0) {
        failure(error, "configurar-socket", errno); return abort();
    }
    sockaddr_in addr{}; addr.sin_family = AF_INET;
#ifdef HOST_TEST
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
#else
    addr.sin_addr.s_addr = INADDR_ANY;
#endif
    addr.sin_port = htons(PORT);
    if (!before("vincular-2121") || bind(listener, (sockaddr*)&addr, sizeof addr) != 0) {
        failure(error, "vincular-2121", errno); return abort();
    }
    if (!before("escutar-2121") || listen(listener, MAX_CLIENTS) != 0) {
        failure(error, "escutar-2121", errno); return abort();
    }
    sockaddr_in local{}; local.sin_addr.s_addr = ip;
    sockaddr_in bound{}; socklen_t boundSize = sizeof bound;
    if (!before("consultar-porta") || getsockname(listener, (sockaddr*)&bound, &boundSize) != 0) {
        failure(error, "consultar-porta", errno); return abort();
    }
    address = "ftp://" + std::string(inet_ntoa(local.sin_addr)) + ":" + std::to_string(ntohs(bound.sin_port));
    transfersDone = 0; totalBytes = 0; transferBytes = 0;listingsDone=0;connectedClients=0;changesDone=0;
    event("Aguardando conexao");
    if (!nonblocking(listener)) { failure(error, "listener-nao-bloqueante", errno); return abort(); }
    active = true;
    int code = spawn(worker, [](void*) -> void* { serve(); return nullptr; }, nullptr, "thread-servidor");
    if (code) { active = false; failure(error, "thread-servidor", code); return abort(); }
    workerJoinable = true;
    diagnostic = "etapa=ativo porta=2121";
    return true;
}
void stop() {
    std::lock_guard<std::mutex> guard(lifecycleLock);
    active = false;
    join(worker, workerJoinable);
    // Descritores nao bloqueantes pertencem ao worker. Evitar shutdown pela UI:
    // o numero pode ter sido fechado/reutilizado por outra conexao concorrente.
    for(auto& slot:clients) join(slot.thread, slot.joinable);
    if (listener >= 0) { close(listener); listener = -1; }
    if (netReady) { sfm::net::release(sfm::net::Client::Ftp); netReady = false; }
    address.clear();
}
} // namespace wifi
