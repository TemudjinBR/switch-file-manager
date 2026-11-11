#pragma once
#include <string>
namespace sfm::paths {
inline constexpr char kAppRoot[] = "sdmc:/switch/SwitchFileManager";
inline constexpr char kConfigDir[] = "sdmc:/switch/SwitchFileManager/config";
inline constexpr char kDownloadDir[] = "sdmc:/switch/SwitchFileManager/downloads";
inline constexpr char kBackupDir[] = "sdmc:/switch/SwitchFileManager/backups";
inline constexpr char kUpdateDir[] = "sdmc:/switch/SwitchFileManager/backups/updates";
inline constexpr char kCacheDir[] = "sdmc:/switch/SwitchFileManager/cache";
inline constexpr char kMainNro[] = "sdmc:/switch/SwitchFileManager/SwitchFileManager.nro";
inline constexpr char kHelperNro[] = "sdmc:/switch/SwitchFileManager/SfmUpdateHelper.nro";
inline constexpr char kLogDirectory[] = "sdmc:/switch/SwitchFileManager/logs";
inline constexpr char kLogFile[] = "sdmc:/switch/SwitchFileManager/logs/sfm.log";
inline constexpr char kLegacyConfigDir[] = "sdmc:/switch/switch-manager";
inline constexpr char kLegacyAppRoot[] = "sdmc:/switch/Switch File Manager";
#ifdef HOST_TEST
inline bool storageReady = true;
#else
inline bool storageReady = false;
#endif
inline std::string executingNro;
inline void setExecutable(const std::string &path) { executingNro = path; }
inline std::string fatKey(std::string value) {
    for (char &c : value)
        if (c >= 'A' && c <= 'Z')
            c = char(c - 'A' + 'a');
    while (value.size() > 6 && value.back() == '/')
        value.pop_back();
    return value;
}
inline bool contained(const std::string &path, const std::string &root) {
    const auto candidate = fatKey(path), base = fatKey(root);
    return candidate == base || candidate.compare(0, base.size() + 1, base + "/") == 0;
}
inline bool protectedData(const std::string &path) {
    return contained(path, kConfigDir) || contained(path, kDownloadDir) || contained(path, kLegacyAppRoot) ||
           contained(path, kBackupDir) || contained(path, kCacheDir) || contained(path, kLegacyConfigDir);
}
inline bool protectedExecutable(const std::string &path) {
    return contained(kMainNro, path) || contained(kHelperNro, path) ||
           (!executingNro.empty() && contained(executingNro, path));
}
std::string join(const std::string& a, const std::string& b);
std::string baseName(std::string path);
std::string parentOf(std::string path);
}
