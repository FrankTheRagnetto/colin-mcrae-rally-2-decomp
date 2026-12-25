/* replay_start_playback - Starts playing a recording on a car: puts the car back in its saved starting state, resets weather and roadside objects, and resets the rivals too when there are any. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

typedef struct { s32 v[6]; } S24;
typedef struct { s32 f0; S24 f4; u8 f1C[4]; u8 f20; u8 p[0x3B]; } E1;
typedef struct { u8 p0[0x27C0]; u8 f27C0; u8 p1[0x3B]; } E2;
typedef struct { u8 p0[0x758]; s32 f758; u8 p1[0xAE8 - 0x75C]; s32 fAE8; u8 p2[0xB00 - 0xAEC]; u8 fB00; } Car;
typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, fA, fB;
    E2 *fC; s32 f10, f14; E1 *f18; u8 p1[0x10];
    s16 f2C, f2E; s32 f30; s16 f34, f36; u8 f38;
} Obj;
u8 race_get_view_count(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
void cam_reset_draw_distance(u8);
void car_engage_first_gear(Car *);
Car *car_get(u8);
s16 car_get_count(void);
void car_stub_on_restart(u8);
void trk_reset_knocked_objects(void);
void race_reset_all_progress(s32);
void trk_set_cars_start_route_point(void);
void trk_reset_all_route_progress(void);
S24 *trk_get_car_route_record(u8);
void trk_reset_weather(void);
void ai_launch_rivals(s32);
void car_reset_for_new_run(u8, s32, s32);
void replay_restore_start_state(E2 *, u8);

s32 replay_start_playback(Obj *o, s16 arg1, s16 arg2, u8 arg3) {
    if (o != NULL) {
    if (o->f3 != 0) {
        return 0;
    }
    if (o->f1 != 0) {
        return 0;
    }
    if (arg1 < o->f2C) {
    o->f1 = 1;
    o->f2 = 1;
    o->f8 = arg3;
    o->f34 = arg1;
    if (arg2 == 0) {
        o->f36 = 0;
    } else {
        o->f36 = -arg2;
    }
    o->f9 = 0;
    if (o->f7 != 0) {
        replay_restore_start_state(&o->fC[arg1], arg3);
    } else {
        E1 *e = (E1 *)(arg1 * sizeof(E1) + (u32)o->f18);
        Car *c = car_get(arg3);
        car_reset_for_new_run(arg3, 1, 1);
        car_stub_on_restart(arg3);
        c->f758 = e->f0;
        if (c->fAE8 != 1) {
            car_engage_first_gear(c);
        }
        c->fB00 = 1;
        *trk_get_car_route_record(arg3) = e->f4;
        trk_reset_weather();
        trk_reset_knocked_objects();
        cam_reset_draw_distance(arg3);
    }
    o->f5 = 0;
    if (o->f7 != 0) {
        o->f38 = o->fC[arg1].f27C0;
    } else {
        o->f38 = o->f18[arg1].f20;
    }
    if (arg3 == 0 && (race_has_rival_cars() || race_is_head_to_head_stage())) {
        trk_reset_all_route_progress();
        race_place_starting_grid(1);
        if (race_has_rival_cars()) {
            s32 n = race_get_view_count();
            s16 m = car_get_count();
            car_reset_for_new_run(n, m - race_get_view_count(), 1);
            ai_launch_rivals(0);
        }
        trk_set_cars_start_route_point();
        race_reset_all_progress(0);
    }
    return 1;
    }
    }
    return 0;
}
