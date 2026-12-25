/* sys_is_attract_demo - Tells whether the game is running the self-playing demo that starts when nobody touches the menus. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004925E;

u8 sys_is_attract_demo(void) {
    return D_8004925E;
}
