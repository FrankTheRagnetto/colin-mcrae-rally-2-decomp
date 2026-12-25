/* menu_build_pause_menus - Prepares the whole pause menu before a run: clears the pause, then builds the main page and the pages for restart, quit, options, camera, race screen, sound and vibration. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80061FCC;
extern M2C_UNK D_80062A1C;
extern M2C_UNK D_80066E04;
extern M2C_UNK D_800670D8;
extern M2C_UNK D_8006715C;
extern M2C_UNK D_800671DC;
extern M2C_UNK D_8006721C;
extern s8 D_800D6B48;
extern s8 D_800D6B78;
extern M2C_UNK D_800D91AC;
extern M2C_UNK D_800D971C;
extern M2C_UNK D_800DA02C;

void menu_build_pause_menus(void) {
    D_800D6B48 = 0;
    D_800D6B78 = 0;
    menu_build_restart_confirm();
    menu_init_page(&D_800DA02C, 0, 0, 0, &D_800D91AC, 0, 1, 0, 1);
    menu_add_action_line(&D_800DA02C, 0, 0xA8, &D_80066E04, 3);
    menu_add_back_line(&D_800DA02C, 0, 0xAA, 0, -1);
    menu_set_page_hooks(&D_800DA02C, &D_8006721C, NULL, &D_80061FCC, 0);
    menu_finish_page(&D_800DA02C, 0);
    menu_build_pause_main();
    menu_build_pause_options();
    menu_build_custom_camera();
    menu_build_race_display();
    menu_build_sound_options();
    menu_init_page(&D_800D971C, 0, 0, 0, &D_800D91AC, 0, 1, 0, 1);
    menu_add_value_line(&D_800D971C, 0, 0x3C, 2, 0, 0, 0, 0, 0);
    menu_add_action_line(&D_800D971C, 0, 0x3B, &D_8006715C, -1);
    menu_set_page_hooks(&D_800D971C, &D_800670D8, &D_800671DC, &D_80062A1C, 0);
    menu_finish_page(&D_800D971C, 0);
}
