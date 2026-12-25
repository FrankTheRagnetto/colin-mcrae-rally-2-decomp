/* gfx_update_car_shadows_and_lights - Before drawing: updates each visible car's shadow and lights, then the weather, and the fireworks when they are switched on. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800E1909;

void gfx_update_car_shadows_and_lights(s16 *arg0, s16 arg1) {

    s32 var_s1;
    void *temp_v0;

    var_s1 = 0;
    { 

        for (; var_s1 < arg1; var_s1++) {
            temp_v0 = car_get(arg0[var_s1]);
            if (M2C_FIELD(temp_v0, u8 *, 0xB1C) == 0) {
                if (M2C_FIELD(temp_v0, u8 *, 0xAF5) == 0) {
                    gfx_update_car_shadow(temp_v0);
                }
                car_fade_lamps(var_s1);
                gfx_update_car_lamps(temp_v0);
            }
        }
    }
    gfx_update_weather();
    if (D_800E1909 != 0) {
        gfx_update_fireworks();
        gfx_update_firework_flash();
    }
}
