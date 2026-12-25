/* gfx_set_part_draw_order - Sets the drawing order of one piece of a 3D model, so for example wheels and glass come out in front of or behind the body. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void gfx_set_part_draw_order(void *arg0, s16 arg1) {
    void *temp_a0;

    if ((arg0 != NULL) && (M2C_FIELD(arg0, u8 *, 0xB4) == 0)) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_a0 != NULL) {
            M2C_FIELD(temp_a0, s16 *, 0x4A) = arg1;
        }
    }
}
