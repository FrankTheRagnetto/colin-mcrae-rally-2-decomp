/* gfx_is_sky_hidden - Tells whether the sky is switched off because the stage is in fog. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E41D4;

u8 gfx_is_sky_hidden(void) {
    return D_800E41D4;
}
