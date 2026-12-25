/* save_load_settings - Loads the game settings from the memory card and, if that worked, applies them at once: screen position, effects volume and music volume. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80054B6C;
extern M2C_UNK D_8005B454;
extern M2C_UNK D_8005B474;
extern M2C_UNK D_8005B480;
extern M2C_UNK D_8005B490;
extern M2C_UNK save_check_settings_file;

void save_load_settings(void) {
    char sp20[0x20];
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_v1;

    temp_s2 = save_get_settings_block();
    temp_s1 = menu_get_active_pad();
    sprintf(&D_80054B6C, &D_8005B454, (M2C_UNK *)0x13A8);
    puts(&D_80054B6C);
    sprintf(sp20, &D_8005B474, &D_8005B480);
    temp_s0 = save_load_file_window(sp20, -1, temp_s2, 0, 0x13A8, temp_s1, &save_check_settings_file, text_get_string(0xFB));
    puts(&D_8005B490);
    if (temp_s0 & 0xFF) {
        temp_s0_2 = gfx_get_screen_offset_x() & 0xFF;
        gfx_set_screen_position(temp_s0_2, gfx_get_screen_offset_y() & 0xFF);
        temp_v1 = (snd_get_effects_volume() << 0x10) / 100;
        temp_v1 = temp_v1 / 4;
        menu_set_sound_volume(temp_v1);
        snd_set_disc_volume((snd_get_music_volume() << 0x10) / 100);
    }
}
