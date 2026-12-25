/* menu_build_stage_choice - Prepares the page for choosing a stage of the rally, with eleven lines: ten stages and the special stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80070A98;
extern M2C_UNK D_80083378;
extern M2C_UNK D_80084DD8;
extern M2C_UNK D_80084E28;
extern M2C_UNK D_800A0E5C;
extern M2C_UNK D_800A102C;

void menu_build_stage_choice(void) {
    menu_init_page(&D_800A102C, 0, 0x25, 0, &D_800A0E5C, 0, 1, 0, 0);
    menu_add_action_line(&D_800A102C, 0, 0xAE, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xAF, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB0, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB1, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB2, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB3, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB4, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB5, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB6, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB7, &D_80084E28, -1);
    menu_add_action_line(&D_800A102C, 0, 0xB8, &D_80084E28, -1);
    menu_set_page_hooks(&D_800A102C, &D_80083378, &D_80084DD8, &D_80070A98, 0);
    menu_finish_page(&D_800A102C, 0);
}
