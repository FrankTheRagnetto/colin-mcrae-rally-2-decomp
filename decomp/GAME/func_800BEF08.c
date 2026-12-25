/* trk_hide_knocked_copies - At the start, forgets any knocked-down objects and moves their four moving copies far below the ground so they are not seen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 pad[0x70]; s32 y; } O;
typedef struct { s32 a; O *o; u8 pad[0x50]; } E;
extern s8 D_800E19D0;
extern E D_800E1A3C[];

void trk_hide_knocked_copies(void) {
    s32 i;

    D_800E19D0 = 0;
    for (i = 0; i < 4; i++) {
        O *o = D_800E1A3C[i].o;
        if (o != NULL) {
            o->y += 0xD8F00000;
        }
    }
}
