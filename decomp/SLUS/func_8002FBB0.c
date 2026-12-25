/* gfx_alloc_glows - Reserves room for the glowing lamps of a race, as many as asked, and arranges for it to be given back at the end. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80049DDC;
extern s32 D_80057E78;
extern M2C_UNK gfx_free_glows;

void gfx_alloc_glows(s32 arg0) {
    s32 temp_s0;

    if (D_80057E78 != 0) {
        sys_free_memory(D_80057E78);
        D_80057E78 = 0;
    }
    temp_s0 = arg0 & 0xFF;
    D_80057E78 = sys_alloc_memory(temp_s0 * 0x58);
    D_80049DDC = temp_s0;
    sys_register_cleanup(&gfx_free_glows, 0);
}
