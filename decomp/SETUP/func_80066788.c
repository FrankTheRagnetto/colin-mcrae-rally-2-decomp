/* car_straighten_suspension - Puts the four corners of the shown car back level after the player has the suspension repaired. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 unk0[0x22C]; s32 unk22C[4]; u8 unk23C[0x40]; } Unk8007A150;
extern Unk8007A150 D_8007A150[];

void car_straighten_suspension(s32 arg0) {
    s32 i;
    Unk8007A150 *p = &D_8007A150[arg0];

    for (i = 3; i >= 0; i--) {
        p->unk22C[i] = 0;
    }
}
