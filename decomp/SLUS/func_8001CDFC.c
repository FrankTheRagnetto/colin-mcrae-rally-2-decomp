/* sys_set_attract_demo - Notes whether the game is now running the self-playing demo or a real game. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004925E;

void sys_set_attract_demo(s8 arg0) {
    D_8004925E = arg0;
}
