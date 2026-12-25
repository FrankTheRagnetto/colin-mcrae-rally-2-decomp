/* trk_cleanup_route - An empty clean-up step for the stage's route: it does nothing and says all went well. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 trk_cleanup_route(void) {
    return 1;
}
