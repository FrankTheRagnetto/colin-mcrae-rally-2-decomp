/* race_store_lap_time - Writes the time of the lap a player has just completed into that player's latest results, in arcade races. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_store_lap_time(s32 arg0, s32 arg1) {
    void *temp_v0;

    race_refresh_record_selection();
    temp_v0 = race_get_player_results(arg0);
    if ((temp_v0 + 0x20) != 0) {
        M2C_FIELD(temp_v0, s32 *, 0x20) = arg1;
    }
}
