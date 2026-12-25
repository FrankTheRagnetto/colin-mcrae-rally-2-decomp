/* gfx_set_shine_strength - Sets how strong the reflections on shiny things are; at night and in the service area they are switched off. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8001908C;

void gfx_set_shine_strength(s32 arg0) {
    D_8001908C = arg0;
}
