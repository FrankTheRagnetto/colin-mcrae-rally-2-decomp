/* menu_build_weather_choice - Prepares the page that asks for the weather of a single stage; its lines are rewritten each time with the kinds of weather that rally can have. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80071948;
extern M2C_UNK D_80083500;
extern M2C_UNK D_80084E00;
extern M2C_UNK D_80084F08;
extern M2C_UNK D_800A102C;
extern M2C_UNK D_800A11FC;

void menu_build_weather_choice(void) {
    menu_init_page(&D_800A11FC, 0, 0x13E, 0, &D_800A102C, 0, 1, 0, 1);
    menu_add_action_line(&D_800A11FC, 0, 0xAE, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xAF, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB0, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB1, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB2, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB3, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB4, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB5, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB6, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB7, &D_80084F08, -1);
    menu_add_action_line(&D_800A11FC, 0, 0xB8, &D_80084F08, -1);
    menu_set_page_hooks(&D_800A11FC, &D_80083500, &D_80084E00, &D_80071948, 0);
    menu_finish_page(&D_800A11FC, 0);
}
