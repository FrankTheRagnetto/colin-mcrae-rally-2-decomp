/* race_reset_stage_win_count - Sets a player's count of stages won in the current rally back to zero, done after the first stage and before that stage is counted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_reset_stage_win_count(void) {
    s32 *temp_v0;

    temp_v0 = race_get_player_rally_result();
    if (temp_v0 != NULL) {
        *temp_v0 &= ~0x3C00;
    }
}
