/* gfx_get_setup_scene - Gives the 3D scene of the set-up screens, so that the car can be put into it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80075D88;

s32 gfx_get_setup_scene(void) {
    return D_80075D88;
}
