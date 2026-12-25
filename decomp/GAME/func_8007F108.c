/* race_get_car_count - Works out how many cars take part: players plus rivals in a race against rivals, always two in a head-to-head, otherwise just the players on screen. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
u8 race_get_car_count(void) {
    if (race_has_rival_cars() & 0xFF) return race_get_rival_count() + race_get_view_count();
    if (race_is_head_to_head_stage() & 0xFF) return 2;
    return race_get_view_count();
}
