/* menu_setup_knockout_board - Sets up the two menu pages of the knockout tournament board: the board itself with continue and quit, and the question that confirms quitting. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK *D_800D724C;
extern s8 D_800D7252;
extern M2C_UNK D_800E1558;
extern M2C_UNK D_800E1728;
extern M2C_UNK menu_draw_knockout_quit_confirm;
extern M2C_UNK menu_draw_knockout_board_menu;
extern M2C_UNK menu_confirm_knockout_step;
extern M2C_UNK menu_leave_knockout;

void menu_setup_knockout_board(void) {
    D_800D724C = &D_800E1558;
    menu_init_page(&D_800E1558, 0, 0, 0, 0, 0, 1, 0, 1);
    menu_add_action_line(&D_800E1558, 0, 0x13, &menu_confirm_knockout_step, 0);
    menu_add_page_line(&D_800E1558, 0, 0x63, &D_800E1728, 0, 1);
    menu_set_page_hooks(&D_800E1558, 0, 0, &menu_draw_knockout_board_menu, 0);
    menu_finish_page(&D_800E1558, 0);
    menu_init_page(&D_800E1728, 0, 0, 0, 0, 0, 1, 0, 1);
    menu_add_action_line(&D_800E1728, 0, 0x72, &menu_leave_knockout, 0);
    menu_add_page_line(&D_800E1728, 0, 0x73, &D_800E1558, 0, 1);
    menu_set_page_hooks(&D_800E1728, 0, 0, &menu_draw_knockout_quit_confirm, 0);
    menu_finish_page(&D_800E1728, 0);
    D_800D7252 = 1;
}
