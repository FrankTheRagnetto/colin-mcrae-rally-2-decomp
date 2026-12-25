/* race_cars_can_collide - Tells whether cars can bump into each other: always in arcade and challenge, but in rally modes only when two race head to head. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 race_cars_can_collide(void) {
    if (!(race_get_game_mode() & 0xFF) || ((race_get_game_mode() & 0xFF) == 1) || ((race_get_game_mode() & 0xFF) == 2) || ((race_get_game_mode() & 0xFF) == 3)) {
        return (race_is_head_to_head_stage() & 0xFF) != 0;
    }
    return 1;
}
