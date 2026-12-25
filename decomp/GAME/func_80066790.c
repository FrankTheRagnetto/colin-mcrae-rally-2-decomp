/* race_draw_paused_views - Draws the picture for every view on screen while the race is paused. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_draw_paused_views(u8 *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if (*arg0 != 0) {
        do {
            menu_draw_paused_race(arg0, var_s0 & 0xFF);
            var_s0 += 1;
        } while ((u32) (var_s0 & 0xFF) < (u8) *arg0);
    }
}
