/* menu_build_driver_rally_records_page - Sets up the page of one driver's own best overall time in each of the eight rallies. Choosing a line changes which of three categories is shown. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_open_rally_records_page;
extern M2C_UNK D_8007B098;
extern M2C_UNK D_80085BA0;
extern M2C_UNK D_80086208;
extern M2C_UNK D_8009C06C;
extern M2C_UNK D_8009C40C;

void menu_build_driver_rally_records_page(void) {
    menu_init_page(&D_8009C40C, 0, 0x14C, 0, &D_8009C06C, 0, 1, 0, 0);
    menu_add_action_line(&D_8009C40C, 0, 0x27, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x28, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x29, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x2A, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x2B, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x2C, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x2D, &D_80086208, -1);
    menu_add_action_line(&D_8009C40C, 0, 0x2E, &D_80086208, -1);
    menu_set_page_hooks(&D_8009C40C, &menu_open_rally_records_page, &D_80085BA0, &D_8007B098, 0);
    menu_finish_page(&D_8009C40C, 0);
}
