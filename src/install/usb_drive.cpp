// Switch File Manager — HD/pendrive pela porta USB (libusbhsfs, versão ISC:
// FAT32 e exFAT; EXT2/3/4 e NTFS só leitura pelo leitor próprio do SFM em
// src/storage/rofs). Monta as unidades como "ums0:/", "ums1:/"..., que o
// resto do app lê como qualquer pasta. Sem exceções.
#include "games/game_install.h"

#include <switch.h>
#include <usbhsfs.h>

namespace sfm::games {
namespace {
bool g_started = false;
}

bool usbDrivesOpen(std::vector<UsbDrive>& drives, const std::function<bool(const std::string&)>& keepWaiting,
                   std::string& error) {
    drives.clear();
    if (!g_started) {
        const Result rc = usbHsFsInitialize(0);
        if (R_FAILED(rc)) { error = "Não foi possível iniciar o USB (código 0x" + std::to_string(rc) + ")."; return false; }
        g_started = true;
    }
    // Montar leva alguns segundos depois de ligar o HD.
    UEvent* changed = usbHsFsGetStatusChangeUserEvent();
    for (;;) {
        const u32 count = usbHsFsGetMountedDeviceCount();
        if (count) {
            std::vector<UsbHsFsDevice> list(count);
            const u32 listed = usbHsFsListMountedDevices(list.data(), count);
            for (u32 i = 0; i < listed; ++i) {
                UsbDrive drive;
                drive.mount = std::string(list[i].name) + "/";
                std::string label = list[i].product_name[0] ? list[i].product_name : list[i].manufacturer;
                if (label.empty()) label = "Unidade USB";
                drive.label = label + " (" + LIBUSBHSFS_FS_TYPE_STR(list[i].fs_type) +
                              ((list[i].flags & UsbHsFsMountFlags_ReadOnly) ? ", só leitura)" : ")");
                drives.push_back(drive);
            }
            if (!drives.empty()) return true;
        }
        const std::string status = usbHsFsGetPhysicalDeviceCount()
            ? "Unidade encontrada, mas não foi possível abrir.\nO app lê HD e pendrive em FAT32, exFAT, NTFS e EXT2/3/4. Confira se a unidade está formatada em um desses.\nB volta."
            : "Ligue o HD ou pendrive na porta USB-C do Switch (com adaptador OTG, se precisar).\nB cancela.";
        if (!keepWaiting(status)) { error = "Cancelado."; return false; }
        waitSingle(waiterForUEvent(changed), 250000000ULL);
    }
}

void usbDrivesClose() {
    if (!g_started) return;
    usbHsFsExit();
    g_started = false;
}
} // namespace sfm::games
