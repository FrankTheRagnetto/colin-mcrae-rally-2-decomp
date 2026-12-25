/* gfx_spawn_car_dust_and_smoke - Makes the first car throw up dust, spray and exhaust smoke. Skipped in arcade races with rivals, and cut down in head-to-head stages. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
u8 *save_get_player_race_display();
extern M2C_UNK D_800DE5D0;

void gfx_spawn_car_dust_and_smoke(s32 arg0) {
    s32 temp_s1;

    if (arg0 <= 0) {
        if (arg0 < (race_get_view_count() & 0xFF)) {
            gfx_stub_before_car_dust(arg0);
        }
        temp_s1 = arg0 & 0xFF;
        if ((M2C_FIELD(*((__typeof__(D_800DE5D0) *)((char *)&D_800DE5D0 + (arg0 * 4))), u8 *, 0xB1C) == 0) && ((*save_get_player_race_display(temp_s1) & 0x80) || (sys_is_debug_display_on() == 0))) {
            if (!(race_has_rival_cars() & 0xFF) && !(race_is_head_to_head_stage() & 0xFF)) {
                if (!(track_is_night() & 0xFF) && (cam_get_view_kind(temp_s1) != 3)) {
                    gfx_spawn_wheel_debris(arg0);
                    gfx_spawn_wheel_dust_and_snow(arg0);
                    gfx_spawn_wheel_side_spray(arg0);
                    gfx_spawn_wet_wheel_spray(arg0);
                }
                gfx_spawn_exhaust_and_engine_smoke(arg0);
            }
            if (race_is_head_to_head_stage() & 0xFF) {
                gfx_spawn_wheel_side_spray(arg0);
            }
        }
    }
}
