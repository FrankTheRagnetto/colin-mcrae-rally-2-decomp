/* trk_set_object_standing - Marks a knock-down roadside object as standing or knocked down for a given car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_800DEAC4;
extern u8 *D_800DEADC;
extern s32 D_800DEAE4;

void trk_set_object_standing(s32 *arg0, s32 arg1, u8 arg2) {
    s32 off;
    s32 idx;
    s32 bit;

    off = *arg0 - D_800DEAE4;
    idx = (u32)off >> 3;
    off = idx;
    if (idx < D_800DEAC4 && idx >= 0) {
        bit = 1 << arg1;
        if (!arg2) {
            D_800DEADC[off] &= ~bit;
        } else {
            D_800DEADC[off] |= bit;
        }
    }
}
