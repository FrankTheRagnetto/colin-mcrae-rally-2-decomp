/* gfx_is_sun_hidden - Tells whether something is covering the sun, so its glare can fade out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6AE4;

s32 gfx_is_sun_hidden(void) {
    return D_800D6AE4 == 0;
}
