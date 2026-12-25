/* race_is_time_trial - Tells whether this is a time trial, in rally or arcade. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_800504C6;

s32 race_is_time_trial(void) {
    return D_800504C6 & 1;
}
