// Switch File Manager — jogos instalados, versões e DLCs (serviço ns do Switch).
#include "games/installed_titles.h"

#include <cstring>
#include <memory>
#include <vector>

#include <switch.h>

namespace sfm::games {

bool listInstalledGames(std::map<std::uint64_t, InstalledGame>& out, std::string& error) {
    out.clear();
    Result rc = nsInitialize();
    if (R_FAILED(rc)) { error = "Não foi possível ler os jogos instalados (código 0x" + std::to_string(rc) + ")."; return false; }
    std::vector<NsApplicationRecord> records(256);
    std::unique_ptr<NsApplicationControlData> control(new (std::nothrow) NsApplicationControlData);
    s32 offset = 0;
    for (;;) {
        s32 count = 0;
        rc = nsListApplicationRecord(records.data(), s32(records.size()), offset, &count);
        if (R_FAILED(rc) || count <= 0) break;
        for (s32 i = 0; i < count; ++i) {
            InstalledGame game;
            game.appId = records[i].application_id;
            NsApplicationContentMetaStatus metas[64];
            s32 metaCount = 0;
            for (s32 index = 0;; index += metaCount) {
                metaCount = 0;
                if (R_FAILED(nsListApplicationContentMetaStatus(game.appId, index, metas, 64, &metaCount)) || metaCount <= 0) break;
                for (s32 m = 0; m < metaCount; ++m) {
                    switch (metas[m].meta_type) {
                        case NcmContentMetaType_Application: game.baseVersion = metas[m].version; break;
                        case NcmContentMetaType_Patch:
                            if (!game.hasUpdate || metas[m].version > game.updateVersion) game.updateVersion = metas[m].version;
                            game.hasUpdate = true;
                            break;
                        case NcmContentMetaType_AddOnContent: game.dlcs.insert(metas[m].application_id); break;
                        default: break;
                    }
                }
                if (metaCount < 64) break;
            }
            if (control) {
                u64 size = 0;
                if (R_SUCCEEDED(nsGetApplicationControlData(NsApplicationControlSource_Storage, game.appId, control.get(),
                                                            sizeof(NsApplicationControlData), &size))) {
                    NacpLanguageEntry* entry = nullptr;
                    if (R_SUCCEEDED(nacpGetLanguageEntry(&control->nacp, &entry)) && entry)
                        game.name.assign(entry->name, strnlen(entry->name, sizeof entry->name));
                }
            }
            out[game.appId] = game;
        }
        offset += count;
        if (count < s32(records.size())) break;
    }
    nsExit();
    return true;
}

} // namespace sfm::games
