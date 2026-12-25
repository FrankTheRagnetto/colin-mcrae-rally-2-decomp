/* car_get_loose_panel_node - Hands back the piece of the 3D model that is a given loose panel of a given car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s32 D_800DA414[][6];

s32 car_get_loose_panel_node(void *arg0, s32 arg1) {
    return D_800DA414[arg1][M2C_FIELD(arg0, s8 *, 0xABA)];
}
