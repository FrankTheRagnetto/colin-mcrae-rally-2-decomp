/* menu_build_knockout_setup - Prepares the set-up page of the knockout tournament: level of the computer drivers, number of rounds and which special stage to use, then a line to go on. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { s32 flags; u8 pad18[0x10]; } Ent;
typedef struct { u8 pad0[0x14]; Ent e[3]; } Obj;
extern Obj D_800A13CC;
extern M2C_UNK D_800A159C;
extern M2C_UNK menu_draw_knockout_setup;
extern M2C_UNK menu_open_challenge_setup;
extern M2C_UNK menu_start_knockout;
extern M2C_UNK menu_update_knockout_setup;

void menu_build_knockout_setup(void) {
    menu_init_page(&D_800A13CC, 0, 0x46, 0, &D_800A159C, 0, 1, 3, 1);
    menu_add_value_line(&D_800A13CC, 0, -1, 4, 0, 0, 0, 0, 0);
    menu_add_value_line(&D_800A13CC, 0, -1, 4, 0, 0, 0, 0, 1);
    menu_add_value_line(&D_800A13CC, 0, -1, 5, 0, 0, 0, 0, 2);
    menu_add_action_line(&D_800A13CC, 0, -1, &menu_start_knockout, 3);
    menu_set_page_hooks(&D_800A13CC, &menu_open_challenge_setup, &menu_update_knockout_setup, &menu_draw_knockout_setup, 0);
    menu_finish_page(&D_800A13CC, 0);
    D_800A13CC.e[0].flags |= 0x80000;
    D_800A13CC.e[1].flags |= 0x80000;
    D_800A13CC.e[2].flags |= 0x80000;
}
