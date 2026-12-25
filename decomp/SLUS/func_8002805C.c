/* snd_stop_effect - Silences and stops one sound started earlier, freeing its voice. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 unk0; u8 pad4[3]; u8 unk7; u8 unk8; u8 unk9; s32 unkC; } Voice;
typedef struct { s32 mask; s32 unk4; s16 unk8; s16 unkA; } Attr;
extern Attr D_80054C64;
extern Voice D_80054D44[];
extern s32 D_80054EC4[];

static inline s32 find(s32 id) {
    s32 r = -1;
    u32 v = id & 0x1F;
    if (v < 0x18 && id == D_80054D44[v].unkC) {
        r = v;
    }
    return r;
}

void snd_stop_effect(s32 arg0) {
    arg0 = find(arg0);
    if (arg0 != -1) {
        D_80054C64.mask = 1 << arg0;
        D_80054C64.unk4 = 3;
        D_80054C64.unk8 = 0;
        D_80054C64.unkA = 0;
        SpuSetVoiceAttr(&D_80054C64);
        D_80054EC4[arg0] = 2;
        D_80054D44[arg0].unk7 = 0;
        D_80054D44[arg0].unk8 = 0;
        D_80054D44[arg0].unk9 = 0xFF;
        D_80054D44[arg0].unkC = 0;
    }
}
