/* gfx_set_colour_strength - Sets how colourful the pictures of the next loaded models will be, from black and white to full colour. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049E80;

void gfx_set_colour_strength(s32 arg0) {
    D_80049E80 = arg0 & 0xFF;
}
