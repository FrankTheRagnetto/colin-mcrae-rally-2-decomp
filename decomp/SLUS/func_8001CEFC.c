/* save_get_total_driving_time - Gives the total time ever spent driving, and optionally where it is kept so that the caller can add to it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004D9E8;

s32 save_get_total_driving_time(s32 **arg0) {
    if (arg0 != NULL) {
        *arg0 = &D_8004D9E8;
    }
    return D_8004D9E8;
}
