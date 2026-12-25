/* gfx_set_sky_rotation - Sets how far three parts of the sky are turned: dome, horizon strip and drifting layer; a special value leaves the dome as it is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s16 D_800D6AA8;
extern s16 D_800D6AAA;
extern s16 D_800D6AAC;

void gfx_set_sky_rotation(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 != 0xFC190000) {
        D_800D6AA8 = -arg0 / 360 >> 4;
    }
    D_800D6AAA = -arg1 / 360 >> 4;
    D_800D6AAC = -arg2 / 360 >> 4;
}
