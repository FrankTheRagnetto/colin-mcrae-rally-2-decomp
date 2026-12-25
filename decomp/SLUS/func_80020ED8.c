/* race_get_arcade_level - Tells which of the three arcade groups of races is being played, counting from 0. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_800504C0;

u32 race_get_arcade_level(void) {
    return (u32) D_800504C0 >> 0x1E;
}
