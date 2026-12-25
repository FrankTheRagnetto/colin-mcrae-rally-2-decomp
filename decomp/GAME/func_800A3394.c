/* car_free_records - Gives back the memory of all the cars when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D7064;
extern s32 D_800DE5C8;

s32 car_free_records(void) {
    if (D_800D7064 != 0) {
        sys_free_memory(D_800D7064);
    }
    D_800DE5C8 = 0;
    return 1;
}
