/* trk_update_start_lights - Updates the starting lights beside the road, fading them on and off; in arcade, head-to-head and the championship finale it also moves the trackside smoke or spark effects. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void trk_update_start_lights(void) {
    trk_fade_start_lights();
    if (((race_is_championship_finale() != 0) || (race_is_arcade() != 0) || (race_is_head_to_head_stage() != 0)) && (race_is_cheat_on(0) & 0xFF)) {
        car_move_cheat_shots();
    }
}
