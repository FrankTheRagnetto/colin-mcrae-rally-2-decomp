/* gfx_set_before_draw_hooks - Registers two optional routines the drawing code calls just before each piece: one for models such as cars, one for pieces of the stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049C80;
extern s32 D_80049C84;

void gfx_set_before_draw_hooks(s32 arg0, s32 arg1) {
    D_80049C80 = arg0;
    D_80049C84 = arg1;
}
