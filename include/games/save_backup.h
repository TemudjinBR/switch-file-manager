// Switch File Manager — backup e restauração de saves.
// Backups ficam em sdmc:/switch/SwitchFileManager/saves/<Jogo> [ID]/<Usuário>/<data>/
// e, nas builds oficiais, podem ir também para o Google Drive como ZIP.
// Restaurar sempre pede confirmação na tela e troca o save inteiro.
#pragma once
#include <cstdint>
#include <ctime>
#include <functional>
#include <string>
#include <vector>

namespace sfm::games {

struct SaveEntry {
    std::uint64_t appId = 0;
    std::string gameName;     // pode vir vazio (jogo desinstalado)
    std::uint8_t uid[16] = {};
    std::string userName;     // apelido do perfil
    std::uint64_t size = 0;
};

using CopyProgress = std::function<bool(std::uint64_t done, std::uint64_t total, const std::string& name)>;

// --- parte portátil (testada no computador) ---
std::string safeFolderName(const std::string& raw);   // tira / \ : * ? " < > | e controles
std::string backupGameFolder(const std::string& gameName, std::uint64_t appId);
std::string backupStamp(std::time_t when);            // AAAA-MM-DD_HH-MM-SS (hora local)
// Copia a árvore `src` para `dst` (criando pastas). `afterFile` roda depois de
// cada arquivo gravado (no save do console: confirma a gravação). Falso se
// cancelado ou com erro em `error`.
bool copyTree(const std::string& src, const std::string& dst, const CopyProgress& progress,
              const std::function<bool()>& afterFile, std::string& error);
bool treeSize(const std::string& path, std::uint64_t& bytes, std::size_t& files);
// Apaga tudo DENTRO de `dir` (não a pasta).
bool clearTree(const std::string& dir, std::string& error);
// Backups existentes de um jogo (mais novo primeiro), como "Usuário/data".
std::vector<std::string> listBackups(const std::string& gameFolder);

// --- parte do console ---
bool listSaves(std::vector<SaveEntry>& out, std::string& error);
// Monta o save como dispositivo `device:` (somente leitura no backup).
bool mountSave(const SaveEntry& save, bool writable, const char* device, std::string& error);
bool commitSave(const char* device);
void unmountSave(const char* device);

} // namespace sfm::games
