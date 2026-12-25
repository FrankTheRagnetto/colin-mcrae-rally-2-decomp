/* menu_build_custom_camera - Builds the pause page where a player adjusts the chase camera: four 21-step sliders (height, distance, follow delay, tilt), a default line and a way back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800D937C;
extern M2C_UNK D_800D9ABC;
extern M2C_UNK menu_reset_custom_camera;
extern M2C_UNK menu_open_custom_camera;
extern M2C_UNK menu_close_custom_camera;
extern M2C_UNK menu_draw_custom_camera;
extern M2C_UNK menu_apply_custom_camera;

void menu_build_custom_camera(void) {
    menu_init_page(&D_800D9ABC, 0, 0, 0, &D_800D937C, 0, 1, 0, 1);
    menu_add_value_line(&D_800D9ABC, 0, 0x5E, 0x15, 0xA, 0, 0, 0, 0);
    menu_add_value_line(&D_800D9ABC, 0, 0x5F, 0x15, 0xA, 0, 0, 0, 1);
    menu_add_value_line(&D_800D9ABC, 0, 0x60, 0x15, 0xA, 0, 0, 0, 2);
    menu_add_value_line(&D_800D9ABC, 0, 0x61, 0x15, 0xA, 0, 0, 0, 3);
    menu_add_action_line(&D_800D9ABC, 0, 0x62, &menu_reset_custom_camera, 4);
    menu_add_page_line(&D_800D9ABC, 0, 0x3B, &D_800D937C, 0, 5);
    menu_set_page_hooks(&D_800D9ABC, &menu_open_custom_camera, &menu_apply_custom_camera, &menu_draw_custom_camera, &menu_close_custom_camera);
    menu_finish_page(&D_800D9ABC, 0);
}
