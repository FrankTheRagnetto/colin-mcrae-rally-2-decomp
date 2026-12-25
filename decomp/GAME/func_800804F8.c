/* car_count_needed - Counts how many cars the race needs: the players, any rivals or head-to-head opponent, plus one for the ghost car in a time trial. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 race_is_ghost_enabled(void);
s32 race_get_rival_count(void);
s32 race_get_view_count(void);
s32 race_has_rival_cars(void);
s32 race_is_time_trial(void);

s32 car_count_needed(void) {
    s32 n;
    s32 t;

    if (race_has_rival_cars() & 0xFF) {
        n = race_get_rival_count();
        t = race_get_view_count();
        n &= 0xFF;
        n += t & 0xFF;
    } else {
        n = race_get_car_count() & 0xFF;
    }
    if (race_is_time_trial() & 0xFF) {
        if (race_is_ghost_enabled() & 0xFF) {
            n++;
        }
    }
    return n;
}
