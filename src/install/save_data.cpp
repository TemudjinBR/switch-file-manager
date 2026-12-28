// Switch File Manager — saves do console (fs + acc + ns).
#include "games/save_backup.h"

#include <cstring>
#include <map>
#include <memory>

#include <switch.h>

namespace sfm::games {

bool listSaves(std::vector<SaveEntry>& out, std::string& error) {
    out.clear();
    FsSaveDataInfoReader reader;
    Result rc = fsOpenSaveDataInfoReader(&reader, FsSaveDataSpaceId_User);
    if (R_FAILED(rc)) { error = "Não foi possível listar os saves (" + std::to_string(R_DESCRIPTION(rc)) + ")."; return false; }
    std::vector<FsSaveDataInfo> infos;
    for (;;) {
        FsSaveDataInfo batch[32];
        s64 n = 0;
        if (R_FAILED(fsSaveDataInfoReaderRead(&reader, batch, 32, &n)) || n <= 0) break;
        for (s64 i = 0; i < n; ++i)
            if (batch[i].save_data_type == FsSaveDataType_Account) infos.push_back(batch[i]);
    }
    fsSaveDataInfoReaderClose(&reader);

    std::map<std::uint64_t, std::string> gameNames;
    std::map<std::string, std::string> userNames;
    const bool ns = R_SUCCEEDED(nsInitialize());
    const bool acc = R_SUCCEEDED(accountInitialize(AccountServiceType_Application)) ||
                     R_SUCCEEDED(accountInitialize(AccountServiceType_System));
    std::unique_ptr<NsApplicationControlData> control(new (std::nothrow) NsApplicationControlData);
    for (const auto& info : infos) {
        SaveEntry e;
        e.appId = info.application_id;
        std::memcpy(e.uid, &info.uid, 16);
        e.size = info.size;
        auto g = gameNames.find(e.appId);
        if (g == gameNames.end()) {
            std::string name;
            u64 size = 0;
            NacpLanguageEntry* lang = nullptr;
            if (ns && control &&
                R_SUCCEEDED(nsGetApplicationControlData(NsApplicationControlSource_Storage, e.appId, control.get(),
                                                        sizeof(NsApplicationControlData), &size)) &&
                R_SUCCEEDED(nacpGetLanguageEntry(&control->nacp, &lang)) && lang)
                name.assign(lang->name, strnlen(lang->name, sizeof lang->name));
            g = gameNames.emplace(e.appId, name).first;
        }
        e.gameName = g->second;
        const std::string key(reinterpret_cast<const char*>(e.uid), 16);
        auto u = userNames.find(key);
        if (u == userNames.end()) {
            std::string nick;
            AccountProfile profile;
            AccountProfileBase base;
            if (acc && R_SUCCEEDED(accountGetProfile(&profile, info.uid))) {
                if (R_SUCCEEDED(accountProfileGet(&profile, nullptr, &base)))
                    nick.assign(base.nickname, strnlen(base.nickname, sizeof base.nickname));
                accountProfileClose(&profile);
            }
            u = userNames.emplace(key, nick.empty() ? "Usuário" : nick).first;
        }
        e.userName = u->second;
        out.push_back(e);
    }
    if (acc) accountExit();
    if (ns) nsExit();
    return true;
}

bool mountSave(const SaveEntry& save, bool writable, const char* device, std::string& error) {
    FsFileSystem fs;
    AccountUid uid;
    std::memcpy(&uid, save.uid, 16);
    Result rc = writable ? fsOpen_SaveData(&fs, save.appId, uid) : fsOpen_SaveDataReadOnly(&fs, save.appId, uid);
    if (R_FAILED(rc) && !writable) rc = fsOpen_SaveData(&fs, save.appId, uid); // somente leitura exige 2.0.0+
    if (R_FAILED(rc)) {
        error = "O console não abriu o save (" + std::to_string(2000 + R_MODULE(rc)) + "-" + std::to_string(R_DESCRIPTION(rc)) +
                "). Feche o jogo e tente de novo.";
        return false;
    }
    if (fsdevMountDevice(device, fs) < 0) { error = "Não foi possível abrir o save."; return false; }
    return true;
}

bool commitSave(const char* device) { return R_SUCCEEDED(fsdevCommitDevice(device)); }

void unmountSave(const char* device) { fsdevUnmountDevice(device); }

} // namespace sfm::games
