/* trk_get_all_knockable_objects - Gives the full list of knock-down roadside objects on the stage and how many there are. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DEAC4;
extern s32 D_800DEAE4;

s32 trk_get_all_knockable_objects(s32 *arg0) {
    *arg0 = D_800DEAE4;
    return D_800DEAC4;
}
