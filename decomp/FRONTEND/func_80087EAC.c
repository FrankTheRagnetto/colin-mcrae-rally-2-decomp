/* menu_build_challenge_rivals_page - Sets up a page with four choices for the computer rivals of the challenge: one extra choice, then the three difficulty levels. No other menu seems to lead to it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8006B604;
extern M2C_UNK D_80084388;
extern M2C_UNK D_800843B0;
extern M2C_UNK D_8009CD1C;
extern M2C_UNK D_8009FA6C;
extern M2C_UNK D_800A13CC;

void menu_build_challenge_rivals_page(void) {
    menu_init_page(&D_8009FA6C, 0, 0x41, 0, &D_8009CD1C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009FA6C, 0, 0x42, &D_800A13CC, &D_800843B0, -1);
    menu_add_page_line(&D_8009FA6C, 0, 0xB9, &D_800A13CC, &D_800843B0, -1);
    menu_add_page_line(&D_8009FA6C, 0, 0xBA, &D_800A13CC, &D_800843B0, -1);
    menu_add_page_line(&D_8009FA6C, 0, 0xBB, &D_800A13CC, &D_800843B0, -1);
    menu_set_page_hooks(&D_8009FA6C, &D_80084388, 0, &D_8006B604, 0);
    menu_finish_page(&D_8009FA6C, 0);
}
