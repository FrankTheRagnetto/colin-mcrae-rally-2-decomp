/* trk_get_fixed_objects - Lists the solid roadside objects, the ones a car cannot knock away, in one square of the stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_80049E98;
extern s32 D_800DEAD0;
extern s32 D_800DEAE8;
extern s32 D_800DEAEC;

s32 trk_get_fixed_objects(u32 arg0, s32 *arg1) {
    s16 temp_a0;

    *arg1 = 0;
    if ((D_800DEAE8 != 0) && (arg0 < (u32) D_80049E98)) {
        temp_a0 = *(s16 *)((arg0 * 2) + D_800DEAE8);
        if (temp_a0 != -1) {
            *arg1 = *(u16 *)((temp_a0 * 2) + D_800DEAD0);
            return D_800DEAEC + (temp_a0 * 4);
        }
    }
    return 0;
}
