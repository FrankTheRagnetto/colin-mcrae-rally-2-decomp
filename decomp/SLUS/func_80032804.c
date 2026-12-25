/* gfx_get_colour_strength - Tells how colourful newly loaded models are set to be; the car loader notes it before making the ghost car grey, then puts it back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80049E80;

u8 gfx_get_colour_strength(void) {
    return D_80049E80;
}
