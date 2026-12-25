/* gfx_set_line_depth_offset - Sets a shift in the drawing order for the next lines, on top of their real distance, and gives back the old value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004B394;

s32 gfx_set_line_depth_offset(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8004B394;
    D_8004B394 = arg0;
    return temp_v0;
}
