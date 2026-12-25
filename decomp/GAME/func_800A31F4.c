/* car_get_count - Tells how many cars are in this race, players and rivals together. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s16 D_800DE868;

s16 car_get_count(void) {
    return D_800DE868;
}
