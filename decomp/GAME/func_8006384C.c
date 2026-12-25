/* menu_build_pause_main - Builds the main pause menu: options, sound, vibration, restart, quit and continue, with the restart wording changed to suit the kind of race. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s8 unk0[0xC]; s16 unkC; s8 unkE[6]; } Entry; /* 0x14 */
typedef struct { s8 pad[8]; Entry e[1]; } Obj;
extern Obj D_800D91AC;
extern M2C_UNK D_800D937C;
extern M2C_UNK D_800D954C;
extern M2C_UNK D_800D971C;
extern Obj D_800D9E5C;
extern M2C_UNK D_800DA02C;
extern M2C_UNK menu_draw_pause_main;
extern M2C_UNK menu_choose_resume_race;
extern M2C_UNK menu_open_pause_page;
extern M2C_UNK menu_skip_missing_pause_line;

void menu_build_pause_main(void) {
    s16 var_s2;
    u32 temp_v1;

    menu_init_page(&D_800D91AC, 0, 0, 0, 0, 0, 1, 0, 1);
    menu_add_page_line(&D_800D91AC, 0, 9, &D_800D937C, 0, 0);
    menu_add_page_line(&D_800D91AC, 0, 0xB, &D_800D954C, 0, 1);
    menu_add_page_line(&D_800D91AC, 0, 0xD, &D_800D971C, 0, 2);
    menu_add_page_line(&D_800D91AC, 0, 0xF, &D_800D9E5C, 0, 3);
    menu_add_page_line(&D_800D91AC, 0, 0x11, &D_800DA02C, 0, 5);
    menu_add_action_line(&D_800D91AC, 0, 0x13, &menu_choose_resume_race, 6);
    menu_set_page_hooks(&D_800D91AC, &menu_open_pause_page, &menu_skip_missing_pause_line, &menu_draw_pause_main, 0);
    menu_finish_page(&D_800D91AC, 0);
    temp_v1 = race_get_game_mode() & 0xFF;
    switch (temp_v1) {
    case 0:
    case 1:
        var_s2 = 0x25;
        break;
    case 2:
    case 3:
        var_s2 = 0x23;
        break;
    case 4:
        var_s2 = 0x27;
        break;
    case 5:
        var_s2 = 0x2B;
        break;
    case 6:
    case 7:
        var_s2 = 0x29;
        break;
    }
    D_800D91AC.e[menu_find_line_index(&D_800D91AC, 3)].unkC = var_s2;
    D_800D9E5C.e[menu_find_line_index(&D_800D9E5C, 3)].unkC = var_s2;
}
