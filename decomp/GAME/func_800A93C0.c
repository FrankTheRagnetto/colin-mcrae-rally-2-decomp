/* car_clear_tyre_dirt - Makes one tyre of a player's car clean again by wiping all its dust and splash counters. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void car_clear_tyre_dirt(s32 arg0, s32 arg1) {
    s32 temp_v0;
    void *temp_v0_2;

    temp_v0 = car_get_tyre_dirt_record((race_get_current_turn() + arg0) & 0xFF);
    if (temp_v0 != 0) {
        temp_v0_2 = temp_v0 + (arg1 * 4);
        M2C_FIELD(temp_v0_2, s32 *, 0x80) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x60) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x70) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x10) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x50) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x40) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x30) = 0;
        save_mark_profile_changed(arg0 + (race_get_current_turn() & 0xFF));
        car_add_tyre_dirt(arg0, arg1, 0, 0);
    }
}
