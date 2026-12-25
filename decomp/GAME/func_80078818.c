/* cam_set_custom_tilt - Stores the tilt a player chose for the adjustable chase camera, and reduces the tilt really used as the camera gets farther from the car. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
extern s16 D_800DA6BC[];
extern s16 D_800DA6C0[];
extern Vec D_800DA6D8[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);

void cam_set_custom_tilt(u8 arg0, s16 arg1) {
    D_800DA6BC[arg0] = arg1;
    D_800DA6C0[arg0] = math_mul_fixed(0x10000 - math_mul_fixed(math_div_fixed(D_800DA6D8[arg0].z - 0x50000, 0x50000), 0xCCCC), arg1);
}
