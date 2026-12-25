/* race_set_up_new_race - First step of every race: clears the old sounds and, at the start of a championship, rally or arcade series, the standings; then builds the scene, the pause menu and the empty recordings. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800D6BC0;
extern s8 D_800D6BC1;
extern s8 D_800DA2A4;
extern s8 D_800DA2B4;
extern s8 D_800DA2C8;
extern s32 D_800DA2CC;
extern s8 D_800DA2E6;
extern s32 D_800DA2E8;

void race_set_up_new_race(s32 arg0, u8 arg1) {
    s32 temp_v1;

    D_800DA2CC = arg0;
    D_800D6BC0 = 0;
    D_800DA2C8 = 0;
    D_800D6BC1 = 0;
    if (arg1 == 0) {
        snd_start_up();
        menu_set_sounds_enabled(0);
        menu_set_sounds(-1, -1, -1, -1, -1);
        if ((race_get_game_mode() & 0xFF) == 4) {
            race_clear_knockout_rerun();
        }
        temp_v1 = race_get_game_mode() & 0xFF;
        switch (temp_v1) {                          /* irregular */
        case 0:
            if (!(track_get_stage() & 0xFF)) {
                if (!(track_get_rally() & 0xFF)) {
                    race_reset_championship_standings();
                }
                race_reset_rally_standings();
            }
            break;
        case 1:
            if (!(track_get_stage() & 0xFF)) {
                race_reset_rally_standings();
            }
            break;
        case 5:
            if (!(race_get_arcade_race() & 0xFF)) {
                race_reset_arcade_standings();
            }
            race_store_arcade_grid_order();
            break;
        }
        if ((race_get_game_mode() & 0xFF) != 4) {
            race_clear_new_record_marks();
        }
        snd_apply_volume_settings();
        trk_build_stage_paths();
        gfx_create_race_scene();
        snd_start_up();
        sys_stub_race_startup_yes();
        snd_apply_race_volumes();
        text_load_race_fonts();
        text_load_race_texts();
        D_800DA2A4 = 0;
        menu_build_pause_menus();
        replay_reset_recording_slots();
        D_800DA2E8 = sys_get_clock_hundredths();
    }
    sys_request_state_change(arg0, arg1, 0, 2);
    D_800DA2B4 = 1;
    D_800DA2E6 = 0;
}
