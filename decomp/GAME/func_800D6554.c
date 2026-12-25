/* trk_get_wetness_at_car - Tells how far the road under a car has changed from its dry to its wet state, which decides the grip there. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800E3D30;

s32 trk_get_wetness_at_car(void *arg0) {
    return M2C_FIELD(((M2C_FIELD(arg0, s8 *, 0xABA) * 0xC) + D_800E3D30), s32 *, 8);
}
