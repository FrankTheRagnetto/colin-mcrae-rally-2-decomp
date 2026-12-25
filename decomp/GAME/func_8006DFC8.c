/* race_reset_cleanup_mark - Notes that, when the race closes, every waiting clean-up job must be run, none kept back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA2A0;

void race_reset_cleanup_mark(void) {
    D_800DA2A0 = 0;
}
