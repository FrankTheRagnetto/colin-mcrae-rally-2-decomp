/* sys_is_debug_display_on - Always answers no: a switch left off in the finished game, which keeps some extra test numbers from being written on the race screen. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 sys_is_debug_display_on(void) {
    return 0;
}
