/* gfx_get_scene_root - Hands back the top of the 3D scene created at race start, so other pieces can add things to it or draw it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B98;

s32 gfx_get_scene_root(void) {
    return D_800D6B98;
}
