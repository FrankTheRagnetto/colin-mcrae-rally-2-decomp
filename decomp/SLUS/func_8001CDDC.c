/* gfx_get_screen_offset_y - Gives the saved up-down position of the picture on the TV. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004C671;

u8 gfx_get_screen_offset_y(void) {
    return D_8004C671;
}
