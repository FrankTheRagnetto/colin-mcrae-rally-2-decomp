/* cd_select_file - Makes one disc file the current one, by name or from a ready position, can already send the drive towards it, and returns its size in bytes. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pos[4]; s32 size; u8 name[16]; } CdFile;
extern s8 D_80049A70;
extern u8 D_80054B4C[];
extern CdFile D_80054B54;
extern s32 D_80054B58;

s32 cd_select_file(s32 arg0, CdFile *arg1, u8 arg2) {
    s32 i;

    if (arg0 == 0) {
        D_80054B54 = *arg1;
    } else {
        cd_find_file(arg0, &D_80054B54);
    }
    if (arg2) {
        sys_copy_memory(D_80054B4C, &D_80054B54, 4);
        D_80049A70 = 1;
        while (CdControlF_v4(2, &D_80054B54) == 0) {
            CdInit_v4();
            CdReadCallback(0);
            CdSyncCallback(0);
            for (i = 0; i < 0xFFFF; i++) {
            }
        }
    }
    return D_80054B58;
}
