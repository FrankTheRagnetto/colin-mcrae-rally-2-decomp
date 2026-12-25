/* gfx_load_effect_textures - Loads the file with the small pictures used during a race and hands them out in order to each part that needs them: tyre marks, weather, speedometer, pause menu and so on. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80054B6C;
extern M2C_UNK D_8005AF68;

void gfx_load_effect_textures(void) {
    s32 temp_s0;

    sprintf(&D_80054B6C, &D_8005AF68, loading_get_main_folder());
    temp_s0 = cd_open_pack(&D_80054B6C);
    gfx_load_lamp_textures();
    trk_load_start_light_textures();
    gfx_load_weather_pictures();
    gfx_load_particle_textures();
    hud_load_pace_note_pictures();
    race_stub_setup();
    hud_load_speedo_images();
    menu_load_race_pictures();
    gfx_load_shadow_pictures();
    gfx_load_sun_test_spot();
    gfx_load_skid_textures();
    sys_free_memory(temp_s0);
}
