/* menu_get_credits_start_offset - Tells the starting height of the long scrolling text page; the game always leaves it at zero. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098838;

s32 menu_get_credits_start_offset(void) {
    return D_80098838;
}
