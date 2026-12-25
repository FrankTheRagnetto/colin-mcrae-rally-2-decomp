/* race_add_stopwatch_seconds - Adds a number of whole seconds to a player's stopwatch; the results code uses it to add 3 minutes to the player marked as beaten in a two-car stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA36C[];

void race_add_stopwatch_seconds(s32 arg0, s32 arg1) {
    D_800DA36C[arg0] += arg1 * 100;
}
