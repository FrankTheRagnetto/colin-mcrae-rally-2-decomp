/* trk_set_object_shapes - Remembers where the stage file keeps the collision shapes of the roadside objects, and how many there are. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DEAC8;
extern s32 D_800DEAF4;

void trk_set_object_shapes(s32 arg0, s32 arg1) {
    D_800DEAC8 = arg0;
    D_800DEAF4 = arg1;
}
