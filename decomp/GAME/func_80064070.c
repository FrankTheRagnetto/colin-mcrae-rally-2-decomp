/* menu_close_custom_camera - Leaves the adjustable camera page: either puts the old camera back, or keeps the new one and stores it in the general settings and in the player's profile. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6B78;
extern M2C_UNK D_800D6B7C;
extern s32 D_800DA250;
extern s16 D_800DA254;
extern M2C_UNK D_800DA25C;
extern s32 D_800DA268;
extern s16 D_800DA26C;

void menu_close_custom_camera(s32 arg0, s32 arg1) {
    if (arg1 & 0xFF) {
        cam_set_custom_offset(D_800D6B78, &D_800D6B7C);
        cam_set_custom_follow_time(D_800D6B78, D_800DA250);
        cam_set_custom_tilt(D_800D6B78, D_800DA254);
        return;
    }
    cam_set_custom_follow_time(D_800D6B78, D_800DA268);
    cam_set_custom_offset(D_800D6B78, &D_800DA25C);
    cam_set_custom_tilt(D_800D6B78, D_800DA26C);
    cam_set_default_custom_view(&D_800DA25C, D_800DA26C, D_800DA268);
    save_store_player_custom_camera(&D_800DA25C, D_800DA26C, D_800DA268, D_800D6B78 + (race_get_current_turn() & 0xFF));
}
