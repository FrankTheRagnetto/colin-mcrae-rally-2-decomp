/* menu_build_championship_start - Prepares the page that opens a championship, with two choices: start a new one, or go on with the one saved on the memory card. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007744C;
extern M2C_UNK D_80086144;
extern M2C_UNK D_8009CD1C;
extern M2C_UNK D_8009CEEC;
extern M2C_UNK D_8009F4FC;

void menu_build_championship_start(void) {
    menu_init_page(&D_8009CEEC, 0, 0xC3, 0, &D_8009CD1C, 0, 1, 0, 1);
    menu_add_page_line(&D_8009CEEC, 0, 0x95, &D_8009F4FC, 0, 0);
    menu_add_action_line(&D_8009CEEC, 0, 0x8A, &D_80086144, -1);
    menu_set_page_hooks(&D_8009CEEC, 0, 0, &D_8007744C, 0);
    menu_finish_page(&D_8009CEEC, 0);
}
