/* car_get_player_setup - Finds the car set-up of one player: tyres, gears, springs, power split, brakes and steering. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050374;

void *car_get_player_setup(s32 arg0) {
    return (__typeof__(D_80050374) *)((char *)&D_80050374 + (arg0 * 7));
}
