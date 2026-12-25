/* gfx_set_effect_step - Sets how far weather, lamps and similar effects advance on each tick, so they run at the same real speed at 30 ticks a second as at 25. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D7288;
extern s32 D_800D728C;

void gfx_set_effect_step(s32 arg0) {
    s32 temp_v0;

    temp_v0 = math_mul_fixed(0xA3D, arg0);
    D_800D728C = temp_v0;
    if (temp_v0 <= 0x9998) {
        D_800D728C = 0x9999;
    }
    D_800D7288 = math_reciprocal_fixed(D_800D728C);
}
