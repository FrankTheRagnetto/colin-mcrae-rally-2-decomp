/* sys_reset_boot_cleanup_level - Notes that, when start-up ends, every registered clean-up job must be run. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8006E09C;

void sys_reset_boot_cleanup_level(void) {
    D_8006E09C = 0;
}
