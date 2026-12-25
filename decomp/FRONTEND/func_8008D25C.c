/* menu_get_car_picture_middle - Gives the middle of the three pictures on the car choice page, first swapping all three if another car is now selected. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009885C;
extern s32 D_80098864;
extern s32 D_8015922C[];
extern s32 D_80159260[];
extern s32 D_80159294[];

s32 menu_get_car_picture_middle(s32 arg0) {
    s32 temp_s0;

    if (arg0 != D_80098864) {
        temp_s0 = car_get_base_model();
        gfx_load_picture(D_80159260[temp_s0], 0x400);
        gfx_load_picture(D_8015922C[temp_s0], 0x400);
        gfx_load_picture(D_80159294[arg0], 0x400);
        D_80098864 = arg0;
    }
    return D_8009885C;
}
