/* race_request_restart_via_setup - Adds to a restart request that the game must first go back to the set-up part instead of starting again at once; only used in single-rally and time-trial modes. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800DA2C8;

void race_request_restart_via_setup(void) {
    D_800DA2C8 = 1;
}
