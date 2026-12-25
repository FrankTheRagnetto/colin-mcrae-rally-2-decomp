/* gfx_create_night_headlight - On night stages, adds the extra light that shines ahead of the car and, with one view on screen, switches on the routine that brightens the road and scenery near the car. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
u8 race_get_view_count(void);
extern u8 D_800D6B14;
extern s32 D_800D6B18;
extern s32 D_800E50FC;
extern M2C_UNK D_800E5104;
extern M2C_UNK gfx_free_night_buffer;
extern M2C_UNK gfx_stub_before_model_draw;

void gfx_create_night_headlight(void) {
    s16 sp20[4];
    s32 sp28[3];

    s32 temp_s0;

    sys_fill_memory(sp20, 0, 8);
    sys_fill_memory(sp28, 0, 0xC);
    D_800D6B18 = gfx_create_light(0, 0x10000, 0x10000, 0x10000, sp28, sp20, gfx_get_scene_root());
    gfx_set_light_color(D_800D6B18, 0x10000, 0x10000, 0x10000);
    temp_s0 = race_get_view_count();
    if (temp_s0 == 1) {
        gfx_set_before_draw_hooks(&gfx_stub_before_model_draw, &D_800E5104);
        if (D_800D6B14 == 0) {
            D_800E50FC = sys_alloc_memory(0x800);
            sys_register_cleanup(&gfx_free_night_buffer, 0);
            D_800D6B14 = temp_s0;
        }
    }
}
