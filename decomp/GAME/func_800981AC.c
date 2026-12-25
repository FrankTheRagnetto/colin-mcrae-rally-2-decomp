/* car_restore_body_shape - Puts the bodywork back to its original shape, clears the area damage and makes the small breakable parts look whole again. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, nz, nx, ny; } P12;
typedef struct { s16 x, y, z; s8 nx, ny, nz; s8 p[7]; } P16;
typedef struct { s32 f0, f4; P12 *v; } Mesh;
typedef struct {
    Mesh *m[30]; P16 *p[30]; u8 p0[0x21C - 0xF0]; s32 f21C[9]; u8 p1[0x350 - 0x240];
    s32 f350[34]; u8 p2[0x420 - 0x3D8]; s32 n[15]; s32 cnt; u8 p3[9];
    u8 f469, f46A, f46B[8], f473[8]; u8 p4[9];
} Obj;
typedef struct { u8 pad[0xABA]; s8 id; } Car;
extern Obj *D_800D6F60;
extern u8 D_800DB6E0[];
void car_set_lights(s32, u8, u8, s32);
void car_set_glass_state(Car *, s32, s32);

void car_restore_body_shape(Car *arg0) {
    V3 v, n;
    Obj *o;
    s32 i, j;

    if (D_800DB6E0[arg0->id] != 0) {
        o = &D_800D6F60[arg0->id];
        for (i = 0; i < o->cnt; i++) {
            for (j = 0; j < o->n[i]; j++) {
                v.x = o->p[i][j].x << 11;
                v.y = o->p[i][j].y << 11;
                v.z = o->p[i][j].z << 11;
                o->m[i]->v[j].x = v.x / 2048;
                o->m[i]->v[j].y = v.y / 2048;
                o->m[i]->v[j].z = v.z / 2048;
                n.x = o->p[i][j].nx << 9;
                n.y = o->p[i][j].ny << 9;
                n.z = o->p[i][j].nz << 9;
                o->m[i]->v[j].nx = n.x / 16;
                o->m[i]->v[j].ny = n.y / 16;
                o->m[i]->v[j].nz = n.z / 16;
            }
        }
        for (i = 0; i < 9; i++) {
            o->f21C[i] = 0;
        }
        o->f469 = 0;
        o->f46A = 0;
        for (i = 0; i < 34; i++) {
            o->f350[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            o->f473[i] = 0;
            o->f46B[i] = 0;
            car_set_glass_state(arg0, 0, i);
        }
        car_set_lights(arg0->id, 0, 0, 4);
    }
}
