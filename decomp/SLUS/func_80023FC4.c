/* race_get_arcade_total_time - Tells a driver's total time over the arcade championship races driven so far. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050720;

s32 race_get_arcade_total_time(s32 arg0) {
    return ((struct { u8 p[44]; s32 a[1]; } *)&D_80050720)->a[arg0];
}
