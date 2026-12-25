/* race_get_time_since_finish - Tells how long the after-finish phase has lasted, as a counter that stops at 100; the race screen uses it to wait before showing the result message. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6BC5;

u8 race_get_time_since_finish(void) {
    return D_800D6BC5;
}
