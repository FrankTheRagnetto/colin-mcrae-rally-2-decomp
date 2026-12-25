/* gfx_draw_sky - Draws the sky around the camera: coloured dome, extra tinted layers, drifting layer and horizon strip; one more horizon layer appears only when the view is still or zoomed in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 m[9]; s32 t[3]; } M;
typedef struct { M m; u8 p[0x50]; s32 shift; } Cam;
typedef struct { s32 n; s32 p[3]; u8 data[4]; } Mesh;
typedef struct { u8 p[0x48]; s32 v[12]; } Obj;
extern M D_80056EA8;
extern V D_8005AE0C;
extern V D_800D6A4C;
extern V D_800D6A64;
extern s32 D_800D6A78;
extern Mesh *D_800D6A84;
extern Mesh *D_800D6A88;
extern Mesh *D_800D6A8C;
extern Mesh *D_800D6A90;
extern Mesh *D_800D6A94;
extern Mesh *D_800D6A98;
extern s32 D_800D6A9C;
extern s32 D_800D6AA0;
extern s32 D_800D6AA4;
extern s16 D_800D6AA8;
extern s16 D_800D6AAA;
extern s16 D_800D6AAC;
extern s32 D_800D6ABC;
extern s32 D_800D6AC0;
extern s32 D_800D6AC4;
extern s32 D_800D6AC8;
s32 gfx_get_zoom(void);
void gfx_set_zoom(s32);
void func_80016300(M *, V *, s16);
void math_combine_transforms(M *, M *, M *);
void gfx_load_object_transform(M *);
void gfx_load_object_position(s32, s32, s32);
void gfx_draw_sky_dome(u8 *, s32, s32);
void gfx_project_point(V *, V *);
void gfx_draw_sky_layer(u8 *, s32, s32, s32);

void gfx_draw_sky(Obj *obj, Cam *cam) {
    M m;
    V axis = D_8005AE0C;
    s32 speed, sum;
    u8 fast;

    speed = gfx_get_zoom();
    fast = speed > 0x2E666;
    if (fast) {
        gfx_set_zoom(0x2E666);
    }
    func_80016300(&m, &axis, D_800D6AA8);
    math_combine_transforms(&m, &m, &D_80056EA8);
    math_combine_transforms(&m, &m, &cam->m);
    gfx_load_object_transform(&m);
    gfx_load_object_position(0, -D_800D6A9C, 0);
    gfx_draw_sky_dome(D_800D6A84->data, (1 << cam->shift) - 1, D_800D6A84->n);
    gfx_project_point(&D_800D6A64, &D_800D6A4C);
    if (D_800D6AC4 & 0xFFFFFF) {
        gfx_draw_sky_layer(D_800D6A94->data, (1 << cam->shift) - 2, D_800D6A94->n, D_800D6AC4);
    }
    if (D_800D6AC8 & 0xFFFFFF) {
        gfx_draw_sky_layer(D_800D6A98->data, (1 << cam->shift) - 2, D_800D6A98->n, D_800D6AC8);
    }
    if (D_800D6AC0 & 0xFFFFFF) {
        func_80016300(&m, &axis, D_800D6AAC);
        math_combine_transforms(&m, &m, &D_80056EA8);
        math_combine_transforms(&m, &m, &cam->m);
        gfx_load_object_transform(&m);
        D_800D6AAC++;
        gfx_load_object_position(0, -D_800D6AA4, 0);
        gfx_draw_sky_layer(D_800D6A90->data, (1 << cam->shift) - 3, D_800D6A90->n, D_800D6AC0);
    }
    func_80016300(&m, &axis, D_800D6AAA);
    math_combine_transforms(&m, &m, &D_80056EA8);
    math_combine_transforms(&m, &m, &cam->m);
    gfx_load_object_transform(&m);
    gfx_load_object_position(0, -D_800D6AA0, 0);
    gfx_draw_sky_layer(D_800D6A88->data, (1 << cam->shift) - 4, D_800D6A88->n, D_800D6ABC);
    sum = obj->v[0];
    sum ^= obj->v[3];
    sum ^= obj->v[6];
    sum ^= obj->v[1];
    sum ^= obj->v[4];
    sum ^= obj->v[7];
    sum ^= obj->v[2];
    sum ^= obj->v[5];
    sum ^= obj->v[9];
    sum ^= obj->v[10];
    sum ^= obj->v[11];
    if (D_800D6A78 == sum || fast) {
        gfx_draw_sky_layer(D_800D6A8C->data, (1 << cam->shift) - 4, D_800D6A8C->n, D_800D6ABC);
    }
    D_800D6A78 = sum;
    gfx_load_object_position(0, 0, 0);
    if (fast) {
        gfx_set_zoom(speed);
    }
}
