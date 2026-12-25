/* cd_read_sectors - Asks the drive to read as many disc blocks as the file needs into memory; if the drive refuses, it restarts it and begins the load again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
M2C_UNK CdInit_v4();                                /* extern */
s32 CdRead_v6(u32, s32, M2C_UNK);                   /* extern */
extern s32 D_80054A74;
extern M2C_UNK D_80054B4C;
extern s32 D_80054B50;
extern M2C_UNK D_80054B54;

s32 cd_read_sectors(s32 arg0) {
    s32 i;

    if (CdRead_v6((u32) (D_80054A74 + 0x7FF) >> 0xB, arg0, 0x82) != 0) {
        return 1;
    }
    sys_copy_memory(&D_80054B54, &D_80054B4C, 4);
    CdInit_v4();
    CdReadCallback(0);
    CdSyncCallback(0);
    for (i = 0; i < 0xFFFF; i++) {
    }
    cd_start_read(D_80054A74, D_80054B50);
    return 0;
}
