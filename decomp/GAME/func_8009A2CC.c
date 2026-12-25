/* gfx_is_fading_to_black - Says whether a player's screen is still in the darkening half of a fade. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DB728[];
extern s32 D_800DB7A8[];

s32 gfx_is_fading_to_black(u8 arg0) {
    s32 ret;

    ret = 0;
    if (D_800DB7A8[arg0] != 0) {
        ret = D_800DB728[arg0] > 0;
    }
    return ret;
}
