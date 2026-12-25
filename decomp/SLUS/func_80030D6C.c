/* trk_count_scenery_objects - Tells how many scenery objects are in the list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049E34;

s32 trk_count_scenery_objects(void) {
    return D_80049E34;
}
