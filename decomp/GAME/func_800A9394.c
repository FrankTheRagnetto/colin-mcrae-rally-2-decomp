/* gfx_set_exhaust_glow - Remembers the light that goes with one of the car's two exhaust outlets, so it can be lit when a flame comes out. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DEB60[][2];

void gfx_set_exhaust_glow(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 <= 0) {
        D_800DEB60[arg2][arg1] = arg0;
    }
}
