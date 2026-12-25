/* race_get_tracked_car_count - Tells how many cars are being timed on this stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E2530;

s32 race_get_tracked_car_count(void) {
    return D_800E2530;
}
