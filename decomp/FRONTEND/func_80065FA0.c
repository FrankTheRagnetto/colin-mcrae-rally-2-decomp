/* menu_free_scene - Throws away the 3D scene of the menus when they close. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090E80;

s32 menu_free_scene(void) {
    if (D_80090E80 != 0) {
        gfx_free_scene_node(D_80090E80);
    }
    return 1;
}
