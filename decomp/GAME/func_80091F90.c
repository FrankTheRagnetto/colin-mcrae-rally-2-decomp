/* race_has_codriver - Tells whether this race has a co-driver: yes everywhere except in arcade. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

s32 race_has_codriver(void) {
    return (race_is_arcade() & 0xFF) == 0;
}
