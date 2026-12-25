/* gfx_get_view_draw_area - Gives the drawing set-up of one screen area: 0 the whole screen, 1 and 2 the halves one above the other, 3 and 4 the halves side by side. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80056BB0;

void *gfx_get_view_draw_area(s32 arg0) {
    return (__typeof__(D_80056BB0) *)((char *)(__typeof__(D_80056BB0) *)((char *)&D_80056BB0 + (arg0 * 0x98)));
}
