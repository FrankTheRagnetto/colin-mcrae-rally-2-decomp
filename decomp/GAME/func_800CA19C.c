/* race_get_first_lane_car - On a head-to-head stage, tells which of the two cars starts from the stage's normal start line; the other takes the second lane. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E2580;

s32 race_get_first_lane_car(void) {
    return D_800E2580;
}
