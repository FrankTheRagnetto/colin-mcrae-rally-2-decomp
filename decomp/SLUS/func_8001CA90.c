/* sys_set_program - Chooses which big part of the game runs next, such as the menus or the race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049258;

void sys_set_program(s32 arg0) {
    D_80049258 = arg0;
}
