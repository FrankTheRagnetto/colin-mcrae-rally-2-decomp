/* menu_get_setup_time - Tells how much service time it costs to change one item of the car set-up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80075D0C;

s32 menu_get_setup_time(s32 arg0) {
    return *((__typeof__(D_80075D0C) *)((char *)(__typeof__(D_80075D0C) *)((char *)&D_80075D0C + (arg0 * 4))));
}
