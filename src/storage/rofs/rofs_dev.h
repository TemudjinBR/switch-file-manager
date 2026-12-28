/* Switch File Manager — ponte entre a libusbhsfs (ISC) e o leitor só leitura (MIT). */
#pragma once
#include "usbhsfs_drive_datatypes.h"

void* sfm_rofsdev_mount(UsbHsFsDriveLogicalUnitContext* lun, u64 first_block, u64 block_count, int type);
void sfm_rofsdev_umount(void* volume);
int sfm_rofsdev_ext_version(void* volume);
const devoptab_t* sfm_rofsdev_get_devoptab(void);
