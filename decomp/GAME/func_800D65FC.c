/* gfx_set_daylight_color - Sets the colour of the general light on the scene and refreshes what depends on it; in the championship finale it also tints extra effects with it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void gfx_set_daylight_color(s32 arg0) {
    gfx_set_scene_ambient_color();
    gfx_update_particle_tint();
    if (race_is_championship_finale() & 0xFF) {
        gfx_set_firework_base_light(arg0);
    }
}
