/* menu_leave - Closes the menus and gets the game ready for what was chosen: draws the weather, sets the cars up for the rally, frees the menus' memory and notes which part comes next. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80090EF8;
extern u8 D_80090EF9;
extern u8 D_80090EFA;
extern s32 D_8009A800;

void menu_leave(s32 arg0) {
    s32 temp_s0;

    if ((race_get_game_mode() & 0xFF) != 4) {
        save_reset_new_records();
    }
    race_apply_allowed_cheats();
    if (D_80090EF9 == 0) {
        trk_generate_rally_weather();
        car_set_rally_default_setups();
        trk_set_prepared_rally(-1);
        temp_s0 = track_get_rally() & 0xFF;
        menu_remember_rally_and_stage(temp_s0, track_get_stage() & 0xFF);
    }
    sys_run_cleanups(D_8009A800);
    if ((race_get_game_mode() & 0xFF) != 4) {
        save_count_profile_use();
    }
    if (D_80090EF8 != 0) {
        sys_request_state_change(arg0, 0, 0, 2);
        if (!(race_get_game_mode() & 0xFF) || ((race_get_game_mode() & 0xFF) == 1)) {
            sys_set_program(2);
            return;
        }
        if (((race_get_game_mode() & 0xFF) != 2) && ((race_get_game_mode() & 0xFF) != 3)) {
            goto block_18;
        }
        goto block_15;
    }
    if (D_80090EF9 != 0) {
        sys_request_state_change(arg0, 0, 0, 2);
block_15:
        sys_set_program(3);
        return;
    }
    if (D_80090EFA != 0) {
        sys_request_state_change(arg0, 0, 0, 2);
block_18:
        sys_set_program(4);
        return;
    }
    sys_request_state_change(arg0, 0, 0, 2);
}
