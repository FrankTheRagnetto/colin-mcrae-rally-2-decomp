/* race_get_won_car - Tells which car a player has just won, so the end screen can name it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA300;

s32 race_get_won_car(s32 arg0) {
    return *((__typeof__(D_800DA300) *)((char *)(__typeof__(D_800DA300) *)((char *)&D_800DA300 + (arg0 * 4))));
}
