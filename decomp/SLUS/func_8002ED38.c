/* gfx_set_triangle_depth_offset - Sets how far forward or back the next loose triangles are sorted against the rest of the scene, and returns the previous value. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049D74;

s32 gfx_set_triangle_depth_offset(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80049D74;
    D_80049D74 = arg0;
    return temp_v0;
}
