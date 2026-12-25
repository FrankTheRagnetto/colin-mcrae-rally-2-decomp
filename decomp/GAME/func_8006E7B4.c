/* race_request_knockout_match - In the knock-out, asks for the race phases to be set up again for the match about to be driven. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BF4;

void race_request_knockout_match(void) {
    D_800D6BF4 = 1;
}
