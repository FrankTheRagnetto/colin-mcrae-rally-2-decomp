/* race_request_clock_reset - Asks for the race clock to be set back to zero when the next countdown begins. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800DA2B4;

void race_request_clock_reset(void) {
    D_800DA2B4 = 1;
}
