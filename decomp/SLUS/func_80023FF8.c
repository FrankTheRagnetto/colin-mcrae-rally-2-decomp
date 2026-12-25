/* race_get_arcade_points_for_place - Gives the points for a finishing place in an arcade championship race: 6, 4, 3, 2, 1 and 0 for the last. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 race_get_arcade_points_for_place(u32 arg0) {
    switch (arg0) {
    case 0:
        return 6;
    case 1:
        return 4;
    case 2:
        return 3;
    case 3:
        return 2;
    case 4:
        return 1;
    case 5:
        return 0;
    default:
        return 0;
    }
}
