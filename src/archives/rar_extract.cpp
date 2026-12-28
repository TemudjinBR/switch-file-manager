#include "rar_extract.h"
#include <cstring>
#include <cwchar>
#if defined(__SWITCH__) && !defined(_UNIX)
#define _UNIX
#endif
#include "dll.hpp"

using namespace sfm::restore;
struct Context {
    Stage& stage;
    const char* password;
    bool unsupported = false, passwordNeeded = false, missingPart = false;
};
static int CALLBACK callback(UINT msg,LPARAM user,LPARAM data,LPARAM len) {
    auto& c=*reinterpret_cast<Context*>(user);
    if (!c.stage.poll()) return -1;
    if (msg==UCM_CHANGEVOLUME || msg==UCM_CHANGEVOLUMEW) {
        // RAR em várias partes: segue quando a próxima parte está na pasta.
        if (len==RAR_VOL_NOTIFY) return 1;
        c.missingPart = true;
        return -1;
    }
    if (msg==UCM_LARGEDICT) {
        c.unsupported = true;
        return -1;
    }
    if (msg==UCM_PROCESSDATA) return len>=0 && c.stage.write(reinterpret_cast<void*>(data),size_t(len))?1:-1;
    if (msg==UCM_NEEDPASSWORD || msg==UCM_NEEDPASSWORDW) {
        // Host reconstruction accepts ASCII test passwords. Console keyboard adaptation pending.
        if (!c.password || len <= 0 || std::strlen(c.password)>=size_t(len)) {
            c.passwordNeeded = true;
            return -1;
        }
        if (msg==UCM_NEEDPASSWORD) std::memcpy(reinterpret_cast<void*>(data),c.password,std::strlen(c.password)+1);
        else {
            auto* dest=reinterpret_cast<wchar_t*>(data);
            for (auto* p=c.password; *p; ++p) *dest++=static_cast<unsigned char>(*p);
            *dest=0;
        }
    }
    return 1;
}
sfm::restore::Result restoreRar(const fs::path& archive, const fs::path& folder, const std::string& name,
                  const char* suppliedPassword, Count total, Tick tick, Show show, void* state) {
    Stage stage(folder,total,tick,show,state);
    if (!stage.ready()) return sfm::restore::Result::Io;
    if (suppliedPassword) {
        for (const auto* c = reinterpret_cast<const unsigned char*>(suppliedPassword); *c; ++c)
            if (*c < 32 || *c >= 127) return sfm::restore::Result::Unsupported;
    }
    Context ctx{stage,suppliedPassword};
    auto source=archive.string();
    RAROpenArchiveDataEx open{};
    open.ArcName=source.data();
    open.OpenMode=RAR_OM_EXTRACT;
    open.MaxAllocate=64;
    open.Callback=callback;
    open.UserData=reinterpret_cast<LPARAM>(&ctx);
    auto a=RAROpenArchiveEx(&open);
    const auto error = [&](int code) {
        if (stage.cancelled()) return sfm::restore::Result::Cancelled;
        if (ctx.missingPart) return sfm::restore::Result::MissingPart;
        if (ctx.unsupported || code == ERAR_LARGE_DICT || code == ERAR_USER_LIMIT) return sfm::restore::Result::Unsupported;
        if (ctx.passwordNeeded || code == ERAR_MISSING_PASSWORD || code == ERAR_BAD_PASSWORD) return sfm::restore::Result::Password;
        return sfm::restore::Result::Format;
    };
    if (!a) return error(open.OpenResult);
    if ((open.Flags & ROADF_VOLUME) && !(open.Flags & ROADF_FIRSTVOLUME)) {
        // Várias partes: só pela primeira.
        RARCloseArchive(a);
        return sfm::restore::Result::Unsupported;
    }
    int rc=0;
    bool ended=true;
    // >4 GiB por arquivo: a UI avisou e o usuário decidiu (exFAT/FAT32).
    std::error_code spaceError;
    const auto space = fs::space(folder, spaceError);
    if (spaceError || (total && total > space.available)) {
        RARCloseArchive(a);
        return sfm::restore::Result::Io;
    }
    Count budget = space.available;
    unsigned entries=0;
    RARHeaderDataEx h{};
    while (stage.poll() && (rc=RARReadHeaderEx(a,&h))==0) {
        const auto size=(Count(h.UnpSizeHigh)<<32)|h.UnpSize;
        const bool dir=(h.Flags & RHDF_DIRECTORY)!=0;
        if (++entries>4096 || h.RedirType) {
            ended = false;
            ctx.unsupported = true;
            break;
        }
        if (size > budget || !std::memchr(h.FileName,0,sizeof(h.FileName)) || !stage.begin(h.FileName,size,dir)) {
            ended=false; break;
        }
        budget-=size;
        rc=RARProcessFile(a,RAR_TEST,nullptr,nullptr);
        if (rc!=0 || !stage.end()) { ended=false; break; }
    }
    const int closed=RARCloseArchive(a);
    if (stage.cancelled()) return sfm::restore::Result::Cancelled;
    if (!ended || closed!=0 || rc!=ERAR_END_ARCHIVE || !entries) return error(rc);
    return stage.commit(name);
}
