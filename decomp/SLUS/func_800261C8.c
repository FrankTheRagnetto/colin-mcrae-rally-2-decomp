/* cd_find_file - Looks up a file on the disc by name; if it is missing it prints an error, restarts the drive and tries again for ever. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
extern u8 D_80048394[];
extern u8 D_800483AC[];
extern u8 D_80054A84[];
extern u8 D_80054B54[];
u8 cd_find_file_in_index(u8 *, u8 *);

void cd_find_file(s32 arg0, u8 *arg1) {
    s32 i;
    u8 *p = D_80054A84;

    strcpy(p, arg0);
    cd_fix_file_name(p);
    if (arg1 == 0) {
        arg1 = D_80054B54;
    }
    while (cd_find_file_in_index(arg1, p) == 0) {
        puts(D_80048394);
        puts(p);
        puts(D_800483AC);
        CdInit_v4();
        CdReadCallback(0);
        CdSyncCallback(0);
        for (i = 0; i < 0xFFFF; i++) {
        }
    }
}
