/* car_measure_body_dents - Measures how bent the whole body is, from 0 (new) to 1 (wrecked), by comparing every body point with its original place. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, w, p[2]; } P12;
typedef struct { s16 x, y, z, w, p[4]; } P16;
typedef struct { s32 f0, f4; P12 *v; } Mesh;
typedef struct { Mesh *m[30]; P16 *p[30]; u8 pad[0x420 - 0xF0]; s32 n[15]; s32 cnt; } Obj;
typedef struct { u8 pad[0xABA]; s8 id; } Car;
extern u8 D_800DB6E0[];
s32 car_get_loose_panel_piece(s32);
u8 car_is_body_part_lost(Car *, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))

s32 car_measure_body_dents(Car *arg0, Obj *arg1) {
    V3 d, a, b;
    s32 i, j, n, sum, one, two, t;
    u8 on;

    if (D_800DB6E0[arg0->id] == 0) {
        return 0;
    }
    one = car_get_loose_panel_piece(1);
    two = car_get_loose_panel_piece(3);
    n = 0;
    sum = 0;
    for (i = 0; i < arg1->cnt; i++) {
        on = 1;
        if (i == one) {
            on = car_is_body_part_lost(arg0, 1) == 0;
        } else if (i == two) {
            if (car_is_body_part_lost(arg0, 3)) {
                on = 0;
            }
        }
        if (on) {
            for (j = 0; j < arg1->n[i]; j++) {
                a.x = arg1->m[i]->v[j].x << 11;
                a.y = arg1->m[i]->v[j].y << 11;
                a.z = arg1->m[i]->v[j].z << 11;
                b.x = arg1->p[i][j].x << 11;
                b.y = arg1->p[i][j].y << 11;
                b.z = arg1->p[i][j].z << 11;
                d.x = a.x - b.x;
                d.y = a.y - b.y;
                d.z = a.z - b.z;
                t = ABS(d.x) + ABS(d.y) + ABS(d.z);
                t = math_mul_fixed(t, 0x50000);
                if (t > 0x10000) {
                    t = 0x10000;
                }
                sum += t;
                n++;
            }
        } else {
            n += arg1->n[i];
        }
    }
    return math_div_fixed(sum, n << 16);
}
