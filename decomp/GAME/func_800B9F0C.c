/* replay_link_recording - Works out where each part of a recording sits in memory (starting states, control entries, lengths) and, for a ready-made one, adds it to the list. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad0[7]; u8 type; s32 pad8; void *unkC; u8 pad10[8]; void *unk18; u8 pad1C[8]; void *unk24; s16 n; s16 m; s32 pad2C; void *unk30; u8 pad34[8]; } P;
extern s32 D_800E14F8;
extern P *D_800E1504[];

void replay_link_recording(P *arg0, u8 arg1) {
    u8 *base = (u8 *)arg0;
    s32 size;
    if (arg0->type != 0) {
        arg0->unkC = base + 0x3C;
        size = 0x27FC;
    } else {
        arg0->unk18 = base + 0x3C;
        size = 0x5C;
    }
    arg0->unk24 = base + (arg0->n * size + 0x3C);
    arg0->unk30 = base + (arg0->n * (u16)size + 0x3C) + arg0->n * arg0->m * 4;

    if (arg1) {
        D_800E1504[D_800E14F8] = arg0;
        D_800E14F8++;
    }
}
