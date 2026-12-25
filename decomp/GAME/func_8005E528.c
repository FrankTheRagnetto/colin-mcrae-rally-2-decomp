/* gfx_set_night_light - Sets the fixed lighting of a night stage: 40 percent general light and 60 percent directional light. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void gfx_set_night_light(void) {
    gfx_set_ambient_level(0x6666);
    gfx_set_sun_share(0x9999);
    gfx_set_shine_strength(0);
    gfx_set_sun_brightness(0);
}
