/* gfx_clear_part_draw_flags - Switches off drawing options for one 3D part; the car set-up uses it so that some parts are drawn only from their front side. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
void gfx_clear_part_draw_flags(void *arg0, M2C_UNK arg1) {
    void *temp_a0;
    void *temp_v0;

    if ((arg0 != NULL) && (M2C_FIELD(arg0, u8 *, 0xB4) == 0)) {
        temp_a0 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_a0 != NULL) {
            temp_v0 = temp_a0 + ((M2C_FIELD(temp_a0, u8 *, 0x48) * 0x10) + 0x18);
            M2C_FIELD(temp_v0, u8 *, 0xC) = (u8) (M2C_FIELD(temp_v0, u8 *, 0xC) & ~arg1);
        }
    }
}
