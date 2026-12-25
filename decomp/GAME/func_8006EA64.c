/* race_prepare_start - Gets everything ready once before a race starts: cameras, recordings, rival cars, clock and finishing order, route tracking, race screen and co-driver calls. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_prepare_start(void) {
    s32 var_s0;

    gfx_clear_glows();
    cam_init_all();
    race_stub_prepare_start();
    gfx_init_skid_marks();
    gfx_init_race_effects();
    if (sys_is_attract_demo() & 0xFF) {
        replay_load_demo_run();
    } else {
        if ((race_get_game_mode() & 0xFF) == 4) {
            race_setup_knockout_players();
        } else {
            for (var_s0 = 0; var_s0 < 2; var_s0++) {
                if ((race_is_super_special_stage() & 0xFF) && (var_s0 >= (race_get_view_count() & 0xFF))) {
                    car_set_pad_port(var_s0, -1);
                }
            }
        }
        if ((race_get_game_mode() & 0xFF) != 3) {
            replay_prepare_recordings();
        }
    }
    if (race_has_rival_cars() & 0xFF) {
        ai_init_rivals();
    }
    race_reset_timing();
    race_reset_all_progress(1);
    race_clear_split_recording_flags();
    hud_reset_race_info(1);
    hud_layout_progress_bar();
    snd_reset_codriver();
}
