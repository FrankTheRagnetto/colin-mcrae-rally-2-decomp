/* trk_get_weather_choice_count - Tells how many different kinds of weather can happen in the current rally. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004FE2C;

s32 trk_get_weather_choice_count(void) {
    return D_8004FE2C;
}
