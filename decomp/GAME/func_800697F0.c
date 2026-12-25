/* gfx_set_sun_brightness - Changes how bright the sun of the race scene is; used to dim it for darker conditions or switch it off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6BA0;

void gfx_set_sun_brightness(s32 arg0) {
    gfx_set_light_color(D_800D6BA0, arg0, arg0, arg0);
}
