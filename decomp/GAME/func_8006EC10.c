/* sys_stub_race_startup_yes - Does nothing and always answers yes; it is called once while the race program starts up, so it looks like an emptied step. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 sys_stub_race_startup_yes(void) {
    return 1;
}
