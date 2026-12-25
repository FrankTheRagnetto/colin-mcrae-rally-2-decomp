/* race_load_track_state - Loading step before a race: loads the stage and then its sounds, moving the loading bar to 70 and then 85 percent; if the stage cannot be loaded it gives the race up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void race_load_track_state(u8 *arg0, s32 arg1) {
    s32 var_s0;

    if (!(arg1 & 0xFF)) {
        if (!(trk_load_stage() & 0xFF)) {
            var_s0 = 0;
            if (*arg0 != 0) {
                do {
                    sys_request_state_change(arg0, var_s0 & 0xFF, 1, 3);
                    var_s0 += 1;
                } while (var_s0 < (s32) *arg0);
            }
            sys_set_program(1);
            race_close_down();
            race_mark_not_set_up();
            return;
        }
        menu_draw_loading_bar(0x46, 1);
        snd_load_surface_bank();
        snd_init_crash_effects();
        snd_load_race_speech_safely();
        menu_draw_loading_bar(0x55, 1);
        goto block_7;
    }
block_7:
    sys_request_state_change(arg0, arg1 & 0xFF, 0, 2);
}
