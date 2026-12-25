/* cam_get_trackside_count - Tells how many trackside cameras this stage has. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6E84;

s32 cam_get_trackside_count(void) {
    return D_800D6E84;
}
