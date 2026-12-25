/* hud_update_time_gap - Refreshes the time gap on the race screen: against the opponents in races with other cars and head-to-heads, against the times to beat on other stages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void hud_update_time_gap(s32 arg0) {
    if (((race_get_game_mode() & 0xFF) == 6) || ((race_get_game_mode() & 0xFF) == 5) || (race_is_head_to_head_stage() & 0xFF)) {
        hud_update_rival_gap(arg0);
        return;
    }
    hud_record_checkpoint_split(arg0);
}
