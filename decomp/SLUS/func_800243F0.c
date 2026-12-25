/* race_time_to_hundredths - Turns a time in seconds, with its fraction, into a whole number of hundredths of a second, rounded to the nearest. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_time_to_hundredths(s32 arg0) {
    math_div_fixed(arg0 + 0x147, 0x028F5C28);
}
