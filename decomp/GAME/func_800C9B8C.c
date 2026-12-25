/* race_check_checkpoint - Notices when a car reaches the next checkpoint it was due to pass, marks it as passed and sets the one after; checkpoints must be taken in order. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[8]; s16 unk14; u8 unk16; u8 unk17; u8 unk18; u8 unk19; u8 pad1A[2]; } Car;
typedef struct { s32 pad0[3]; s32 n; s32 unk10; s32 pos[1]; } Track;
extern Car D_800E2480[];
extern Track D_800E2530;

void race_check_checkpoint(s32 arg0, s32 arg1) {
    Car *q = D_800E2480;
    Car *p = q + arg0;
    s32 pos, a, b;
    arg1 <<= 16;
    b = p->unk8;
    pos = D_800E2530.pos[p->unkA];
    a = p->unk2;
    if (a == b && arg1 == pos) {
        p->unk17 = 1;
        p->unk4 = p->unk8;
        p->unk6 = p->unkA;
        p->unkA++;
        if (p->unk6 == 0) {
            p->unk19 = 1;
        }
        if (p->unkA == D_800E2530.n) {
            p->unkA = 0;
            p->unk8++;
        }
        p->unk14++;
        if (p->unk14 > D_800E2530.n) {
            p->unk14 = 1;
        }
    }
}
