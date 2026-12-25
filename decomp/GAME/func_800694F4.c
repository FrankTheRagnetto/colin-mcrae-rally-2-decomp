/* race_draw_countdown_state - Draws the race during the countdown; when two drivers race head to head it also shows who is against whom. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_draw_countdown_state(s32 arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 & 0xFF;
    gfx_prepare_player_view(arg0, temp_s0, 1);
    if (race_is_head_to_head_stage() & 0xFF) {
        hud_draw_versus_names(0, temp_s0);
    }
    gfx_draw_player_view(arg0, temp_s0);
}
