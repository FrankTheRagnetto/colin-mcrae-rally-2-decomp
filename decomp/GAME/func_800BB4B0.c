/* gfx_draw_car_shadows - Draws the shadow of every car that can be seen in this view, then the fireworks when they are in use. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 p[0xAF3]; u8 a[0x29]; u8 b; } C;
extern u8 D_800E1909;
C *car_get(s32);
u8 race_is_shared_results_stage(void);
s32 race_is_head_to_head_stage(void);
s32 race_has_rival_cars(void);
s32 race_is_arcade(void);
s32 race_is_championship_finale(void);
u8 cam_get_watched_car(s32);
u8 gfx_should_draw_car_shadow(s32, s32);
u8 race_is_cheat_on(s32);
void gfx_draw_car_shadow(C *, s32);
void gfx_draw_fireworks(void);
void car_draw_cheat_shots_empty(void);

void gfx_draw_car_shadows(s16 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 i;
    C *c;

    for (i = 0; i < arg1; i++) {
        c = car_get(arg0[i]);
        if (c->b == 0 && c->a[arg3] == 0) {
            if (race_is_shared_results_stage()) {
                if (race_is_head_to_head_stage() || race_has_rival_cars()) {
                    gfx_draw_car_shadow(c, 1);
                } else if (i == cam_get_watched_car(1)) {
                    gfx_draw_car_shadow(c, 1);
                }
            } else if (gfx_should_draw_car_shadow(arg3, i)) {
                gfx_draw_car_shadow(c, arg3);
            }
        }
    }
    if (D_800E1909 != 0) {
        gfx_draw_fireworks();
    }
    if (race_is_championship_finale() || race_is_arcade() || race_is_head_to_head_stage()) {
        if (race_is_cheat_on(0)) {
            car_draw_cheat_shots_empty();
        }
    }
}

