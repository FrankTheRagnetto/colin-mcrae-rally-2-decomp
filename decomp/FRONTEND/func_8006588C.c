/* car_clear_player_setups - Sets the car set-up of all four players to zero: tyres, gears, springs, power split, brakes and steering. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
u8 *car_get_player_setup(s32);

void car_clear_player_setups(void) {
    s32 i;
    u8 *p;

    for (i = 0; i < 4; i++) {
        p = car_get_player_setup(i);
        p[4] = 0;
        p[5] = 0;
        p[1] = 0;
        p[3] = 0;
        p[2] = 0;
        p[0] = 0;
        p[6] = 0;
    }
}
