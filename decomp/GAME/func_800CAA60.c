/* car_snap_surface_smoothing - Makes the car's smoothed ground value jump straight to its target, used when a car is placed on the track so nothing drifts in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void car_snap_surface_smoothing(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0xA1C) = (s32) M2C_FIELD(arg0, s32 *, 0xA20);
}
