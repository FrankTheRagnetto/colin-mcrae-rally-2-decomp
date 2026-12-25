/* menu_build_rally_choice - Prepares the page for choosing the rally, with its eight countries. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800707B4;
extern M2C_UNK D_800804D4;
extern M2C_UNK D_80084DA4;
extern M2C_UNK D_80086034;
extern M2C_UNK D_800A0E5C;

void menu_build_rally_choice(void) {
    menu_init_page(&D_800A0E5C, 0, 0x24, 0, 0, 0, 1, 0, 0);
    menu_add_action_line(&D_800A0E5C, 0, 0x27, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x28, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x29, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x2A, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x2B, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x2C, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x2D, &D_800804D4, -1);
    menu_add_action_line(&D_800A0E5C, 0, 0x2E, &D_800804D4, -1);
    menu_set_page_hooks(&D_800A0E5C, &D_80086034, &D_80084DA4, &D_800707B4, 0);
    menu_finish_page(&D_800A0E5C, 0);
}
