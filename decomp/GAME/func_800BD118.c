/* gfx_get_car_shadow - Gives the shadow record of a car, so other pieces can use the wheel patches already placed on the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D729C;

s32 gfx_get_car_shadow(s32 arg0) {
    return D_800D729C + (arg0 * 0x108);
}
