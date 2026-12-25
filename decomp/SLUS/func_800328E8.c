/* trk_get_knockable_model_size - Tells how much memory the last movable copy of a roadside object took; the game asks but does nothing with the answer. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049E84;

s32 trk_get_knockable_model_size(void) {
    return D_80049E84;
}
