/* menu_build_own_arcade_records - Prepares the page with one driver's own best arcade results, with two lines for two groups of races; the button switches the difficulty level. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8007DB68;
extern M2C_UNK D_80085CEC;
extern M2C_UNK D_80085DF0;
extern M2C_UNK D_80086208;
extern M2C_UNK D_8009C06C;
extern M2C_UNK D_8009C7AC;

void menu_build_own_arcade_records(void) {
    menu_init_page(&D_8009C7AC, 0, 0x14E, 0, &D_8009C06C, 0, 1, 0, 0);
    menu_add_action_line(&D_8009C7AC, 0, 0xD2, &D_80086208, -1);
    menu_add_action_line(&D_8009C7AC, 0, 0xD1, &D_80086208, -1);
    menu_set_page_hooks(&D_8009C7AC, &D_80085CEC, &D_80085DF0, &D_8007DB68, 0);
    menu_finish_page(&D_8009C7AC, 0);
}
