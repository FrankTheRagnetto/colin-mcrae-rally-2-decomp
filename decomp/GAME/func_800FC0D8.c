/* race_get_knockout_side_of_car - Tells which of the two drivers in a knockout match belongs to a given car, putting the human player in the first car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
s8 ai_get_computer_driver(s32);

s32 race_get_knockout_side_of_car(s32 *arg0, s32 arg1) {
    u8 v = 0;
    s32 n = *arg0 & 0x1F;

    if (n != 0x1F) {
        v = ai_get_computer_driver(n) == -1;
    }
    if (v) {
        return arg1 != 0;
    }
    return arg1 == 0;
}
