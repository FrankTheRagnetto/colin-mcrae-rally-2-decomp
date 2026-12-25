/* car_get_arcade_setup - Picks the ready-made car set-up (tyres, gears, springs, power split, brakes, steering) for the arcade race being run. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern u8 D_800D6EFC[][3][7];
u32 race_get_arcade_level(void);
s32 race_get_arcade_race(void);

u8 *car_get_arcade_setup(void) {
    s32 a = race_get_arcade_level();

    return D_800D6EFC[a & 0xFF][race_get_arcade_race() & 0xFF];
}
