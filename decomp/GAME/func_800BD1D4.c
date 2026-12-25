/* gfx_load_shadow_pictures - Takes the two shadow pictures, one for the car and one for the wheels, from the loaded picture pack and sets them to darken what is behind them. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D72A4;
extern s32 D_800D72A8;

void gfx_load_shadow_pictures(void) {
    s32 temp_s0;
    s32 temp_s1;

    temp_s0 = cd_take_next_pack_item();
    temp_s1 = cd_take_next_pack_item();
    if (temp_s0 != 0) {
        D_800D72A4 = gfx_load_picture(temp_s0, 0);
        D_800D72A8 = gfx_load_picture(temp_s1, 0);
        gfx_set_picture_blend(D_800D72A4, 2);
        gfx_set_picture_blend(D_800D72A8, 2);
    }
}
