/* race_is_duel_gap_running - Tells whether the time gap clock is running: the leader has crossed the line and the other driver has not yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E9C2E;

u8 race_is_duel_gap_running(void) {
    return D_800E9C2E;
}
