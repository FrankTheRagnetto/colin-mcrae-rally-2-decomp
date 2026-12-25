/* car_straighten_wheels - Clears the bend of the four wheels of the shown car after the player has the wheels repaired. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 pad0[0x23C];
    s32 unk23C[4];
    u8 pad24C[0x30];
} Entry; /* 0x27C */

extern Entry D_8007A150[];

void car_straighten_wheels(s32 arg0) {
    s32 i;
    Entry *e = &D_8007A150[arg0];

    for (i = 0; i < 4; i++) {
        e->unk23C[i] = 0;
    }
}
