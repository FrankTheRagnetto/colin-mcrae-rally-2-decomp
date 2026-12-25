/* race_update_stopwatch - Brings a player's stopwatch up to date: time now minus the moment it was started, in hundredths of a second. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA34C[];
extern s32 D_800DA36C[];
s32 race_get_elapsed_time();

void race_update_stopwatch(s32 arg0) {
    D_800DA36C[arg0] = race_get_elapsed_time() - D_800DA34C[arg0];
}
