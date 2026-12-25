/* race_get_car_progress_point - Tells which point of the route a car has been counted up to. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800E2480;

s16 race_get_car_progress_point(s32 arg0) {
    return *((__typeof__(D_800E2480) *)((char *)(__typeof__(D_800E2480) *)((char *)&D_800E2480 + (arg0 * 0x1C))));
}
