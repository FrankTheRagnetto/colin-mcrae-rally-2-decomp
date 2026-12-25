/* race_get_unlocked_extra - Tells which extra, numbered 1 to 8, a player has just unlocked, so the end screen can name it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA310;

s32 race_get_unlocked_extra(s32 arg0) {
    return *((__typeof__(D_800DA310) *)((char *)(__typeof__(D_800DA310) *)((char *)&D_800DA310 + (arg0 * 4))));
}
