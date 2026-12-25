/* menu_draw_paused_race - Draws one player's view of the frozen race and puts the pause menu on top once the last view is done. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void menu_draw_pause(void);

void menu_draw_paused_race(u8 *arg0, s32 arg1) {
    s32 temp_s0;

    temp_s0 = arg1 & 0xFF;
    gfx_prepare_player_view(arg0, temp_s0, 1);
    if (temp_s0 == (*arg0 - 1)) {
        menu_draw_pause();
    }
    gfx_draw_player_view(arg0, temp_s0);
}
