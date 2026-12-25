/* race_start_stopwatch - Notes the present moment as the starting point of a player's stopwatch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA34C;

void race_start_stopwatch(s32 arg0) {
    *((__typeof__(D_800DA34C) *)((char *)(__typeof__(D_800DA34C) *)((char *)&D_800DA34C + (arg0 * 4)))) = race_get_elapsed_time();
}
