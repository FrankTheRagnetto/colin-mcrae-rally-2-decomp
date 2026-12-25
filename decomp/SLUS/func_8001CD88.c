/* hud_is_speed_in_mph - Tells whether speeds and distances are shown in miles instead of kilometres. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004C664;

s32 hud_is_speed_in_mph(void) {
    s32 zero = 0;

    return D_8004C664 < zero;
}
