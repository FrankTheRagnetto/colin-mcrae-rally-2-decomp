/* gfx_set_screen_offset_y - Stores the up-down position of the picture on the TV in the settings, as adjusted on the screen-position page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8004C671;

void gfx_set_screen_offset_y(s8 arg0) {
    D_8004C671 = arg0;
}
