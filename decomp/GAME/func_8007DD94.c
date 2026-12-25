/* cam_snap_trackside_aim - Points a trackside camera straight at its target with no smoothing: at the car if it is in range, otherwise along the camera's own fixed direction. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s16 a, type; u8 p0[0x18]; V dir; V pos; u8 p1[0xC]; s32 dist; u8 p2[0x10]; s32 v54; u8 p3[0x14]; } N;
extern u8 D_800DADA4[];
extern u8 D_800DADA8[];
extern s32 D_800DADB4[];
extern s32 D_800DADC4[];
extern s32 D_800DADE4[];
extern s32 D_800DADF4[];
extern s32 D_800DAE04[];
extern V D_800DAE24[];
extern V D_800DAE54[];
extern V D_800DAE84[];
extern s32 D_800DAEB4[];
extern N *D_800DAEC4;
void math_get_matrix_position(V *, void *);
void cam_snap_on_car_view(u8 *, void *);
void cam_aim_trackside_at_car(u8 *, void *);
s32 car_get(s32);
void cam_get_slide_offset(V *, u8 *, s32, void *);
void cam_build_trackside_view(u8 *, void *);
s32 math_get_vector_length(V *);
s32 math_dot_product(V *, V *);
void math_scale_vector(V *, V *, s32);

void cam_snap_trackside_aim(u8 *arg0, void *arg1) {
    V d;
    V p;
    u8 i = arg0[0];
    N *n = &D_800DAEC4[D_800DAEB4[i]];

    if (n->type >= 0x3F5 && n->type <= 0x40A) {
        cam_snap_on_car_view(arg0, arg1);
        return;
    }
    if (n->type < -0x3F5) {
        if (n->type >= -0x40B) {
            cam_snap_on_car_view(arg0, arg1);
            return;
        }
    }
    D_800DADF4[i] = 0;
    if (D_800DADA8[i]) {
        cam_get_slide_offset(&D_800DAE84[i], arg0, car_get(arg0[2]), arg1);
        cam_aim_trackside_at_car(arg0, arg1);
        if (D_800DADE4[i] > 0) {
            D_800DADF4[i] = 0x10000;
        }
        D_800DADA4[i] = 1;
    } else {
        math_get_matrix_position(&p, arg1);
        d.x = p.x - n->pos.x;
        d.y = p.y - n->pos.y;
        d.z = p.z - n->pos.z;
        if (math_get_vector_length(&d) < n->dist || (math_dot_product(&d, &n->dir) < 0 && n->dist > 0)) {
            cam_aim_trackside_at_car(arg0, arg1);
        } else {
            math_scale_vector(&D_800DAE54[i], &n->dir, n->dist);
            D_800DAE54[i].x += n->pos.x;
            D_800DAE54[i].y += n->pos.y;
            D_800DAE54[i].z += n->pos.z;
            D_800DADC4[i] = n->v54;
        }
{ s32 k = i; D_800DAE84[k].x = 0; D_800DAE84[k].y = 0; D_800DAE84[k].z = 0; }    }
    D_800DAE24[i] = D_800DAE54[i];
    D_800DADB4[i] = D_800DADC4[i];
    D_800DAE04[i] = 0;
    cam_build_trackside_view(arg0, arg1);
}
