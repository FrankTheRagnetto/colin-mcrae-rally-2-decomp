/* trk_free_ground_map - Gives back the memory of the stage's ground map when the race closes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DE3E8;

s32 trk_free_ground_map(void) {
    sys_free_memory(D_800DE3E8);
    return 1;
}
