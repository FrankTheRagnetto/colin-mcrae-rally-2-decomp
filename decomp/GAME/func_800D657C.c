/* gfx_get_rain_amount - Tells how heavily it is raining or snowing in a player's view, from 0 to 1. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E422C;

s32 gfx_get_rain_amount(s32 arg0) {
    return M2C_FIELD(((arg0 * 0x7C) + D_800E422C), s32 *, 0x54);
}
