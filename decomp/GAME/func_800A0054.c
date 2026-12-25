/* car_brake_to_stop - Brings a car to rest after the finish: throttle off, brakes on, and its speed cut a little every tick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_800DE430;

void car_brake_to_stop(s32 arg0) {
    void *temp_a0;
    void *temp_v0;

    temp_v0 = car_get(*(s16 *)((arg0 * 2) + car_get_active_list()));
    D_800DE430 = temp_v0;
    M2C_FIELD(temp_v0, s8 *, 0x1B6) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B5) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B4) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B3) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B2) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B1) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x1B0) = 0;
    if (M2C_FIELD(D_800DE430, u8 *, 0xAFE) != 0) {
        M2C_FIELD(D_800DE430, s8 *, 0x1B3) = 0;
    } else {
        M2C_FIELD(D_800DE430, s8 *, 0x1B3) = 1;
    }
    M2C_FIELD(D_800DE430, s8 *, 0x1B2) = 0;
    M2C_FIELD(D_800DE430, s8 *, 0x1B5) = 1;
    M2C_FIELD(D_800DE430, s8 *, 0xB00) = 0;
    M2C_FIELD(D_800DE430, s8 *, 0x1B8) = 0;
    temp_a0 = D_800DE430 + 0x3C4;
    math_scale_vector(temp_a0, temp_a0, 0xF851);
}
