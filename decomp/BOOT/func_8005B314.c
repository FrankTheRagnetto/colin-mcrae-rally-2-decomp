/* text_init_boot_fonts - Sets up the two lettering styles available during start-up, joining each one's letter table with its picture. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80075A68;
extern M2C_UNK D_80075A70;

void text_init_boot_fonts(void) {
    s32 temp_s0;
    s32 temp_s1;

    text_init_fonts(2);
    temp_s0 = gfx_load_picture(M2C_FIELD(&D_80075A70, s32 *, 0), 0);
    temp_s1 = gfx_load_picture(M2C_FIELD(&D_80075A70, s32 *, 4), 0);
    text_register_font(M2C_FIELD(&D_80075A68, s32 *, 0), temp_s0, 0);
    text_register_font(M2C_FIELD(&D_80075A68, s32 *, 4), temp_s1, 1);
}
