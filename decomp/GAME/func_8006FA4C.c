/* car_update_panel_visibility - Decides in which player's view one of a car's four loose body panels is drawn, and hides it for good once it has fallen off. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { u8 p[0xABA]; s8 id; } Car;
typedef struct { u8 p[0xB5]; u8 lum; } Obj;
extern Obj *D_800DA414[][6];
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_shared_results_stage(void);
s32 cam_get_view_kind(u8);
u8 cam_get_watched_car(u8);
u8 gfx_get_car_view_mask(s32, s32);
u8 gfx_get_own_view_mask(s32, s32);

void car_update_panel_visibility(Car *c, s32 arg1, u8 arg2) {
    s32 k;

    if (race_is_shared_results_stage()) {
        if (c->id == cam_get_watched_car(1) || race_is_arcade() || race_is_super_special_stage()) {
            k = 1;
        } else {
            arg2 = 1;
            k = 0;
        }
    } else {
        k = c->id;
    }
    if (D_800DA414[arg1][c->id] != 0) {
        if (arg2) {
            D_800DA414[arg1][c->id]->lum = 0;
        } else if (cam_get_view_kind(c->id) == 3) {
            if (arg1 == 0) {
                D_800DA414[0][c->id]->lum = gfx_get_own_view_mask(1, k);
            } else {
                D_800DA414[arg1][c->id]->lum = gfx_get_own_view_mask(0, k);
            }
        } else {
            D_800DA414[arg1][c->id]->lum = gfx_get_car_view_mask(1, k);
        }
    }
}
