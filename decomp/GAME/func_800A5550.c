/* gfx_setup_particle_kinds - Before the race, prepares the flying effects (smoke, dust, snow, flames): how many can exist at once, and the picture and movement of each kind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 GetVideoMode_v2();                              /* extern */
extern void *D_800DE5D0;
extern s32 D_800DEAA4;
extern s32 D_800DEB78;
extern s32 D_800DEB7C;
extern s32 D_800DEB80;
extern s32 D_800DEB84;
extern s32 D_800DEB88;
extern s32 D_800DEB8C;
extern s32 D_800DEB90;
extern s32 D_800DEB94;
extern s32 D_800DEB98;
extern M2C_UNK D_800DEBB0;
extern M2C_UNK D_800DEBC8;
extern M2C_UNK D_800DEBD0;
extern M2C_UNK D_800DEBE0;
extern s32 D_800DEBF0;
extern M2C_UNK D_800DEC00;
extern M2C_UNK D_800DEC20;
extern M2C_UNK gfx_draw_impact_spark;
extern M2C_UNK gfx_draw_paint_chip;
extern M2C_UNK gfx_hold_spark_brightness;
extern M2C_UNK gfx_init_paint_chip;
extern M2C_UNK gfx_draw_effect_28_stub;
extern M2C_UNK gfx_init_effect_28_stub;
extern M2C_UNK gfx_move_exhaust_flame;
extern M2C_UNK gfx_swirl_wheel_debris;
extern M2C_UNK gfx_raise_particle;
extern M2C_UNK gfx_move_puff_with_car;
extern M2C_UNK gfx_set_particle_car;
extern M2C_UNK gfx_move_particle_with_car;

void gfx_setup_particle_kinds(void) {
    M2C_UNK var_s0;

    var_s0 = 0x64;
    if (M2C_FIELD(D_800DE5D0, u8 *, 0xAEF) != 0) {
        var_s0 = 0x5A;
    }
    if ((gfx_get_falling_weather(0) & 0xFF) == 2) {
        if ((gfx_get_start_rain_amount() >= 0x3334) || (GetVideoMode_v2() >= 0x3334)) {
            var_s0 = 0xF;
        }
    }
    gfx_create_particle_pool(0x20, var_s0);
    gfx_set_particle_limit(var_s0);
    gfx_init_wheel_spray(0x10000, 0x190000);
    gfx_set_particle_kind_look(0, D_800DEB84, NULL, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(1, D_800DEB88, NULL, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(2, D_800DEB8C, NULL, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(3, 0, &D_800DEC20, NULL, 0, &gfx_move_exhaust_flame, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(6, D_800DEB94, NULL, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(4, D_800DEB94, NULL, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(7, D_800DEB94, NULL, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0xA, 0, &D_800DEC00, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(8, 0, &D_800DEC00, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0xB, 0, &D_800DEC00, NULL, 0, &gfx_raise_particle, NULL, 0);
    gfx_set_particle_kind_look(5, D_800DEB94, NULL, NULL, 0, &gfx_move_puff_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0xC, D_800DEB90, NULL, NULL, 0, &gfx_move_particle_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0xD, D_800DEB90, NULL, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(0xE, D_800DEB98, NULL, NULL, 0, &gfx_move_particle_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0xF, D_800DEB98, NULL, NULL, 0, &gfx_move_particle_with_car, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x10, 0, &D_800DEBB0, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x11, 0, &D_800DEBB0, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x12, 0, &D_800DEBC8, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x13, 0, &D_800DEBC8, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x14, 0, &D_800DEBD0, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x15, 0, &D_800DEBD0, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x17, 0, &D_800DEBC8, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x16, 0, &D_800DEBC8, NULL, 0, &gfx_swirl_wheel_debris, &gfx_set_particle_car, 0);
    gfx_set_particle_kind_look(0x1A, D_800DEB78, NULL, &gfx_draw_impact_spark, 0, &gfx_hold_spark_brightness, NULL, 0);
    gfx_set_particle_kind_look(0x1B, D_800DEB7C, NULL, &gfx_draw_paint_chip, 0, NULL, &gfx_init_paint_chip, 0);
    gfx_set_particle_kind_look(0x1C, D_800DEB80, NULL, &gfx_draw_effect_28_stub, 0, NULL, &gfx_init_effect_28_stub, 0);
    gfx_set_particle_kind_look(0x1D, 0, &D_800DEBE0, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(0x1E, D_800DEBF0, NULL, NULL, 0, NULL, NULL, 0);
    gfx_set_particle_kind_look(0x1F, D_800DEAA4, NULL, NULL, 0, NULL, NULL, 0);
}
