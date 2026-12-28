#include "rar_preflight.h"
#include <limits>
#include <filesystem>
#if defined(__SWITCH__) && !defined(_UNIX)
#define _UNIX
#endif
#include "dll.hpp"
namespace sfm::rar {
struct Request {
    Poll poll;
    void* context;
    bool asked = false, cancelled = false, unsupported = false, missingPart = false;
};
static bool keepGoing(Request& r) {
    if (r.poll && !r.poll(r.context)) r.cancelled = true;
    return !r.cancelled;
}
static int CALLBACK inspectCallback(UINT msg, LPARAM user, LPARAM, LPARAM mode) {
    auto& r = *reinterpret_cast<Request*>(user);
    if (!keepGoing(r)) return -1;
    if (msg == UCM_NEEDPASSWORD || msg == UCM_NEEDPASSWORDW) {
        r.asked = true;
        return -1; // Never guess or store a password during inspection.
    }
    if (msg == UCM_CHANGEVOLUME || msg == UCM_CHANGEVOLUMEW) {
        // Próxima parte achada na mesma pasta: segue. Parte faltando: para.
        if (mode == RAR_VOL_NOTIFY) return 1;
        r.missingPart = true;
        return -1;
    }
    if (msg == UCM_LARGEDICT || msg == UCM_PROCESSDATA) {
        r.unsupported = true;
        return -1;
    }
    return 1;
}
Info inspect(const std::string& path, Poll poll, void* context) {
    Request req{poll, context};
    if (!keepGoing(req)) return {Status::Cancelled};
    std::error_code ec;
    const auto fileBytes = std::filesystem::file_size(path, ec);
    if (ec || fileBytes < 8) return {};
    uint64_t packed = 0;
    auto local = path;
    RAROpenArchiveDataEx op{};
    op.ArcName = local.data();
    op.OpenMode = RAR_OM_LIST;
    op.MaxAllocate = 64;
    op.Callback = inspectCallback;
    op.UserData = reinterpret_cast<LPARAM>(&req);
    const auto h = RAROpenArchiveEx(&op);
    Info result{};
    if (h) {
        result.multipart = (op.Flags & ROADF_VOLUME) != 0;
        if (result.multipart && (op.Flags & ROADF_FIRSTVOLUME) == 0) {
            RARCloseArchive(h);
            return {Status::NotFirstPart};
        }
        if ((op.Flags & ROADF_ENCHEADERS) != 0) req.asked = true;
        int code = ERAR_UNKNOWN;
        while (!req.asked && !req.unsupported && keepGoing(req)) {
            RARHeaderDataEx header{};
            code = RARReadHeaderEx(h, &header);
            if (code != ERAR_SUCCESS) break;
            // Em RAR_OM_LIST a UnRAR já pula os pedaços continuados de outra parte.
            if (header.RedirType || result.files + result.dirs >= 4096) {
                req.unsupported = true;
                break;
            }
            const auto nextPacked = (uint64_t(header.PackSizeHigh) << 32) | header.PackSize;
            if (!result.multipart) {
                // Conferência só para arquivo único: em várias partes o tamanho
                // compactado se espalha pelas outras partes.
                if (nextPacked > fileBytes - packed) break;
                packed += nextPacked;
            }
            result.encrypted |= (header.Flags & RHDF_ENCRYPTED) != 0;
            const auto size = (uint64_t(header.UnpSizeHigh) << 32) | header.UnpSize;
            if (header.Flags & RHDF_DIRECTORY) {
                if (size != 0) break;
                ++result.dirs;
            } else {
                if (size > std::numeric_limits<uint64_t>::max() - result.bytes) break;
                ++result.files;
                result.bytes += size;
                if (size > result.maxFileBytes) result.maxFileBytes = size;
            }
            if (RARProcessFile(h, RAR_SKIP, nullptr, nullptr) != ERAR_SUCCESS) break;
        }
        const auto closed = RARCloseArchive(h);
        if (code == ERAR_END_ARCHIVE && closed == ERAR_SUCCESS && (result.files || result.dirs)) result.status = Status::Ok;
        if (code == ERAR_MISSING_PASSWORD) req.asked = true;
    } else if (op.OpenResult == ERAR_MISSING_PASSWORD) req.asked = true;
    if (req.cancelled) return {Status::Cancelled};
    if (req.missingPart) return {Status::MissingPart};
    if (req.unsupported) return {Status::Unsupported};
    if (req.asked) return {Status::PasswordRequired, true};
    // Do not report partial counts or imply absence of a password after a read error.
    return result.status == Status::Ok ? result : Info{};
}
}
