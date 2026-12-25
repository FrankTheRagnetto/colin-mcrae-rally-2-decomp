/* race_has_personal_best_lap - Tells whether a player beat their own best lap during this arcade race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E9C34[];

u8 race_has_personal_best_lap(s32 arg0) {
    return *(arg0 + D_800E9C34);
}
