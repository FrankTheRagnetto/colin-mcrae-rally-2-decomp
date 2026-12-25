/* trk_set_full_scenery - Chooses between all the scenery objects and only the ones marked as always present. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80049E38;

void trk_set_full_scenery(s8 arg0) {
    D_80049E38 = arg0;
}
