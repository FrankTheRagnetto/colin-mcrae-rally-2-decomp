/* menu_always_allow - Always answers yes; the menus ask it before restoring their earlier state, so it looks like a check that was removed. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 menu_always_allow(void) {
    return 1;
}
