/* car_prepare_for_race - Gets the cars ready when a race loads: frees the drawing buffers to make room, loads and sets up every car, then reserves the drawing buffers again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DAEC8;
extern s32 D_800DAECC;

s32 car_prepare_for_race(void) {
    s32 var_s0;

    var_s0 = 1;
    gfx_free_polygon_buffers();
    D_800DAECC = 0;
    D_800DAEC8 = sys_get_cleanup_count();
    car_alloc_lamp_records(car_count_needed());
    car_alloc_model_parts(car_count_needed());
    car_disable_all_damage();
    if (car_create_all() & 0xFF) {
        snd_load_engine_sounds();
    } else {
        var_s0 = 0;
    }
    if (((u32) (race_get_view_count() & 0xFF) >= 2U) && !(race_is_taking_turns() & 0xFF) && (race_is_head_to_head_stage() & 0xFF)) {
        gfx_set_polygon_buffer_size(0x1B5E0);
        return var_s0;
    }
    gfx_restore_polygon_buffers();
    return var_s0;
}
