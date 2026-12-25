/* car_needs_narrow_tyres - Tells whether the shown wheels must be drawn narrow: yes with one special kind of tyre, except on three of the cars. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
s32 car_needs_narrow_tyres(s32 arg0, s32 arg1) {
    if (arg1 == 6 && arg0 != 0xB && arg0 != 8 && arg0 != 0xA) {
        return 1;
    }
    return 0;
}
