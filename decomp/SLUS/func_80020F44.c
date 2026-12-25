/* race_get_rival_count - Tells how many computer-driven cars are on the road in an arcade race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u16 D_800504C2;

s32 race_get_rival_count(void) {
    return D_800504C2 & 0xF;
}
