/* race_get_saved_duel_time_gap - Tells the winning time gap last chosen for two-player races, so the option page shows it again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8004C668;

s32 race_get_saved_duel_time_gap(void) {
    return ((u32) D_8004C668 >> 0xA) & 0xF;
}
