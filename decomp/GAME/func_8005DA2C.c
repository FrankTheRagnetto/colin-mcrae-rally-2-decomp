/* gfx_get_sky_heights - Hands back the three heights at which the parts of the sky sit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6A9C;
extern s32 D_800D6AA0;
extern s32 D_800D6AA4;

void gfx_get_sky_heights(s32 *arg0, s32 *arg1, s32 *arg2) {
    *arg0 = D_800D6A9C;
    *arg1 = D_800D6AA0;
    *arg2 = D_800D6AA4;
}
