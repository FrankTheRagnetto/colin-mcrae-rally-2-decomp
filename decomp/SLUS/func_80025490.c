/* gfx_set_draw_list_shortening - Turns on or off a clean-up that removes the empty steps from the drawing list before it is sent to the graphics chip. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049A5E;

void gfx_set_draw_list_shortening(s8 arg0) {
    D_80049A5E = arg0;
}
