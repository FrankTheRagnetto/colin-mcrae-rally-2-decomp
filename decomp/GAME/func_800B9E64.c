/* replay_free_all_recordings - Frees every recording and empties the list when the race is taken down. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
extern u8 D_800D7248;
extern s32 D_800E14D4;
extern s32 D_800E14E4[5];
extern s32 D_800E14F8;
extern s32 D_800E1504[5];
s32 replay_free_all_recordings(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (D_800E14E4[i] != 0) { sys_free_memory(D_800E14E4[i]); D_800E14E4[i] = 0; }
        if (D_800E1504[i] != 0) { sys_free_memory(D_800E1504[i]); D_800E1504[i] = 0; }
    }
    D_800E14D4 = 0;
    D_800E14F8 = 0;
    D_800D7248 = 0;
    return 1;
}
