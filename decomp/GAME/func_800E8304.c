/* math_wrap_degrees - Brings an angle back into the range from -180 to +180 degrees. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 math_wrap_degrees(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 > 0xB3FFFF) {
        var_a0 -= 0x01680000;
    }
    if (var_a0 < -0xB40000) {
        var_a0 += 0x01680000;
    }
    return var_a0;
}
