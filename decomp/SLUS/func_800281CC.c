/* snd_release_effect - Lets go of a sound just started: it plays to its end, but nobody can control it any more and its voice may be reused. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[7]; s8 unk7; s8 unk8; u8 unk9; u8 padA[2]; s32 id; } Slot;
extern Slot D_80054D44[];

static inline s32 find(s32 id) {
    s32 r = -1;
    u32 i = id & 0x1F;

    if (i < 24) {
        if (id == D_80054D44[i].id) {
            r = i;
        }
    }
    return r;
}

void snd_release_effect(s32 arg0) {
    arg0 = find(arg0);

    if (arg0 != -1) {
        D_80054D44[arg0].unk7 = 1;
        D_80054D44[arg0].unk8 = 0;
        D_80054D44[arg0].unk9 = 0xFF;
        D_80054D44[arg0].id = 0;
    }
}
