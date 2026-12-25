/* gfx_add_part_draw_order - Moves one piece of a 3D model forward or back in the drawing order by a given amount. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void gfx_add_part_draw_order(void *arg0, s32 arg1) {
    void *temp_a0;

    if ((arg0 != NULL) && (M2C_FIELD(arg0, u8 *, 0xB4) == 0)) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_a0 != NULL) {
            M2C_FIELD(temp_a0, u16 *, 0x4A) = (u16) (M2C_FIELD(temp_a0, u16 *, 0x4A) + arg1);
        }
    }
}
