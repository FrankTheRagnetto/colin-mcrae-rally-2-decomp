/* hud_setup_stage_map - Measures how wide and long the stage's route is, to find the centre and the scale of the small map drawn on the race screen. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s32 vx, vy, vz; } Vec;
extern s8 D_800E147C;
extern Vec D_800F88A4;
extern s32 D_800F88B0;
extern s32 D_800F88B4;
u32 trk_get_route_point_count(void);

void hud_setup_stage_map(void) {
    VECTOR p;
    s32 i;
    s32 x0, x1, z0, z1;
    s32 dx, dz;

    x1 = 0x83000000;
    z1 = 0x83000000;
    x0 = 0x7D000000;
    z0 = 0x7D000000;
    D_800E147C = 0;
    if (trk_get_route_point_count() < 100) {
        D_800F88B4 = 1;
    } else {
        D_800F88B4 = trk_get_route_point_count() / 100 + 1;
    }
    for (i = 0; i < (s32)trk_get_route_point_count(); i++) {
        trk_get_route_point_position(i, &p);
        if (x1 < p.vx) {
            x1 = p.vx;
        }
        if (p.vx < x0) {
            x0 = p.vx;
        }
        if (z1 < p.vz) {
            z1 = p.vz;
        }
        if (p.vz < z0) {
            z0 = p.vz;
        }
    }
    dx = x1 - x0;
    dz = z1 - z0;
    if (dx < dz) {
        D_800F88B0 = math_div_fixed(0xA3D7, dz);
    } else {
        D_800F88B0 = math_div_fixed(0xA3D7, dx);
    }
    D_800F88A4.vx = (x1 + x0) / 2;
    D_800F88A4.vy = 0;
    D_800F88A4.vz = (z1 + z0) / 2;
}
