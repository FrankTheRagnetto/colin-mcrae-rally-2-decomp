/* sys_run_boot_sequence - The whole power-on sequence in order: prepare the game and show the legal notice, set default options, play the Codemasters clip and the intro film, read the saved settings, then move to the next stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8005AE24;
extern M2C_UNK D_8005AE38;

void sys_run_boot_sequence(s32 arg0, s32 arg1) {
    sys_init_engine_at_boot();
    text_init_boot_fonts();
    text_load_boot_text();
    save_set_default_settings();
    loading_index_movies_folder();
    loading_index_setup_and_sounds();
    movie_play_file(&D_8005AE24, 0x228, 0x1E, 0x64, 0);
    func_8002A944(0);
    gfx_clear_after_movie();
    gfx_change_screen_mode(1);
    loading_index_cars_folder();
    movie_play_file(&D_8005AE38, 0xABE, 0x1E, 0x64, 1);
    func_8002A944(0);
    gfx_clear_after_movie();
    gfx_change_screen_mode(1);
    save_load_settings_at_boot();
    sys_request_state_change(arg0, arg1 & 0xFF, 0, 2);
}
