/* race_reset_car_progress - Clears a car's progress for a new run: laps, checkpoints and finished mark, and sets which lap and checkpoint will be its finish. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 f0, f2, f4, f6, f8, fA, fC, fE, f10, f12, f14, f16, f18; s8 f1A, f1B; } Ent;
typedef struct { s32 f0, f4; u8 pad[0x3D]; u8 f45; } Glb;
extern Ent D_800E2480[];
extern Glb D_800E2530;
typedef struct { s32 v; } S1;
extern S1 D_800E253C;
extern u8 D_800E2575;
extern s32 D_800E2580;
extern s16 D_800E25F0[];
extern u16 D_800E2600[];
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
s32 car_get(s32);
s32 trk_get_previous_route_point(s32);
s32 trk_get_next_route_point(s32);
s32 trk_get_car_route_point(s32);
void trk_set_car_route_point(s32, s32);

void race_reset_car_progress(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    s32 c;
    Ent *e, *b;

    c = car_get(arg0);
    b = D_800E2480;
    e = b + arg0;

    e->f1A = 0;
    e->f14 = 0;
    e->f10 = 0;
    e->f12 = 0;
    if (race_is_arcade() || race_is_super_special_stage()) {
        e->f4 = 0;
        e->f8 = 0;
        if (arg3 != 0) {
            e->f0 = trk_get_previous_route_point(trk_get_car_route_point(c));
        } else {
            e->f0 = D_800E25F0[arg0];
            trk_set_car_route_point(c, trk_get_next_route_point(D_800E25F0[arg0]));
            e->f12 = D_800E2600[arg0];
        }
        if (race_is_arcade()) {
            D_800E2480[arg0].f2 = -1;
            D_800E2480[arg0].f6 = 0;
            D_800E2480[arg0].fE = 0;
            if (D_800E2530.f45 == 0) {
                D_800E2480[arg0].fA = 1;
                D_800E2480[arg0].fC = D_800E2530.f4;
            } else {
                D_800E2480[arg0].fA = 0;
                D_800E2480[arg0].fC = 1000;
            }
        } else if (D_800E2575 == 0) {
            if (arg0 == D_800E2580) {
                D_800E2480[arg0].f2 = -1;
                D_800E2480[arg0].f6 = 0;
                D_800E2480[arg0].fA = 1;
                D_800E2480[arg0].fC = 1;
                D_800E2480[arg0].fE = 0;
            } else {
                D_800E2480[arg0].f2 = 0;
                D_800E2480[arg0].f6 = 1;
                D_800E2480[arg0].fA = 0;
                D_800E2480[arg0].f8 = 1;
                D_800E2480[arg0].fC = 1;
                D_800E2480[arg0].fE = 1;
            }
        } else {
            D_800E2480[arg0].f2 = -1;
            D_800E2480[arg0].f6 = 0;
            D_800E2480[arg0].fA = 0;
            D_800E2480[arg0].fC = 1000;
            D_800E2480[arg0].fE = 0;
        }
    } else {
        e->f0 = trk_get_car_route_point(c);
        e->fA = 1;
        e->f2 = 0;
        e->f4 = 0;
        e->f6 = 0;
        e->f8 = 0;
        e->fC = 0;
        e->fE = D_800E253C.v - 1;
    }
}
