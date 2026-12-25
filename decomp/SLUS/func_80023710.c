/* race_get_player_stage_time_slot - Finds where a player's latest stage time is kept; gives nothing in modes that have no stage time, such as arcade and knockout. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_80050588;

s32 race_get_player_stage_time_slot(void) {
    s32 p = race_get_player_results();

    switch (D_80050588) {
    case 0:
    case 1:
    case 2:
        return p + 0x14;
    case 3:
        return p + 0x14;
    default:
        return 0;
    }
}
