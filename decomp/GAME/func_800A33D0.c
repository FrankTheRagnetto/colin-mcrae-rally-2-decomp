/* car_get_extra_part - Would hand back an extra part of a car to be saved in a recording, but in this version there are none, so it always answers nothing. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 car_get_extra_part(void) {
    return 0;
}
