/* sys_get_program - Tells which big part of the game is meant to be running: start-up, menus, service area or race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049258;

s32 sys_get_program(void) {
    return D_80049258;
}
