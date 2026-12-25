/* menu_get_box_mark_picture - Gives the small picture that can be laid over a framed box on a menu screen. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800D6B54;

s32 menu_get_box_mark_picture(void) {
    return D_800D6B54;
}
