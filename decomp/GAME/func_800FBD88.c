/* menu_draw_knockout_screen - Draws one picture of the knockout tournament screen: heading, the current menu page, then the fade over each player's view, and puts it on screen. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D724C;

void menu_draw_knockout_screen(void) {
    s32 var_s0;

    menu_draw_knockout_header();
    var_s0 = 0;
    menu_draw_page(D_800D724C);
loop_1:
    if (var_s0 < (race_get_view_count() & 0xFF)) {
        gfx_draw_screen_fade(var_s0 & 0xFF, gfx_get_view_area(var_s0), 0);
        var_s0 += 1;
        goto loop_1;
    }
    gfx_present_frame();
}
