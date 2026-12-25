/* gfx_should_draw_car_shadow - Decides whether a car's shadow is drawn in a player's view: always for your own car, for the others only in arcade and challenge, in head-to-head stages, or when racing a ghost. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 gfx_should_draw_car_shadow(s32 arg0, s32 arg1) {
    if ((!(race_is_time_trial() & 0xFF) || !(race_is_ghost_enabled() & 0xFF)) && (!(race_get_game_mode() & 0xFF) || ((race_get_game_mode() & 0xFF) == 1) || ((race_get_game_mode() & 0xFF) == 2) || ((race_get_game_mode() & 0xFF) == 3))) {
        if (arg0 != arg1) {
            return (race_is_head_to_head_stage() & 0xFF) != 0;
        }
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return 1;
    }
    return 1;
}
