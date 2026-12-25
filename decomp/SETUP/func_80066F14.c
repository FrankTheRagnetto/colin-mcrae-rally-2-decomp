/* text_register_setup_fonts - Makes the six letter styles of the set-up screens ready for writing, joining each letter table to its picture. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007BF50;
extern M2C_UNK D_80088300;

void text_register_setup_fonts(void) {
    text_init_fonts(7);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 0), M2C_FIELD(&D_8007BF50, s32 *, 0), 0);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 4), M2C_FIELD(&D_8007BF50, s32 *, 4), 1);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 8), M2C_FIELD(&D_8007BF50, s32 *, 8), 2);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 0xC), M2C_FIELD(&D_8007BF50, s32 *, 0xC), 3);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 0x10), M2C_FIELD(&D_8007BF50, s32 *, 0x10), 4);
    text_register_font(M2C_FIELD(&D_80088300, s32 *, 0x14), M2C_FIELD(&D_8007BF50, s32 *, 0x14), 5);
}
