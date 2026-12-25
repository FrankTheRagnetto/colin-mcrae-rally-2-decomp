/* race_draw_ready_state - Draws the race in the short moment after loading, just before the countdown; draws nothing in the knock-out tournament, which has its own introduction screen. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void text_set_unused_value(s32);

void race_draw_ready_state(s32 arg0, u8 arg1) {
    text_set_unused_value(0);
    if ((race_get_game_mode() & 0xFF) != 4) {
        gfx_prepare_player_view(arg0, arg1, 1);
        gfx_draw_player_view(arg0, arg1);
    }
}
