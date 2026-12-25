/* gfx_init_race_effects - Prepares the visual effects before a race: per-car effects, weather and trackside effects, plus fireworks when that extra is on and special ones for the championship's closing scene. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E1909;

void gfx_init_race_effects(void) {
    s16 *list;
    s16 n;
    s32 i;
    s32 id;

    gfx_set_effects_ready_flag();
    if (race_is_championship_finale() != 0) {
        D_800E1909 = 1;
    } else {
        D_800E1909 = 0;
    }
    if (((race_is_championship_finale() != 0) || (race_is_arcade() != 0) || (race_is_head_to_head_stage() != 0)) && (race_is_cheat_on(0) & 0xFF)) {
        car_reset_cheat_shots();
    }
    list = car_get_active_list();
    n = car_get_count();
    for (i = 0; i < n; i++) {
        id = list[i];
        gfx_set_exhaust_position(0, 0, i);
        gfx_set_exhaust_position(0, 1, i);
        gfx_set_exhaust_glow(0, 0, i);
        gfx_set_exhaust_glow(0, 1, i);
        if (M2C_FIELD(car_get(id), u8 *, 0xB1C) == 0) {
            gfx_create_car_lamps(car_get(id));
        }
    }
    gfx_stub_effects_setup();
    gfx_reset_car_shadows();
    gfx_start_weather();
    gfx_prepare_paint_flakes();
    trk_create_start_lights();
    gfx_setup_particle_kinds();
    if (D_800E1909 != 0) {
        gfx_init_fireworks(0xA);
    }
}
