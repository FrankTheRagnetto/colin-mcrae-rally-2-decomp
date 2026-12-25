/* car_take_cheat_shot_hit - Checks whether a shot fired by another car has reached this one; if so the car is thrown up and spun, its bodywork is damaged and the shot disappears. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s32 hx, hy, top, bottom; V ax; V ay; u8 p0[0x90 - 0x28]; V *pos; } Box;
typedef struct {
    u8 p0[0x3C8]; s32 f3C8;
    u8 p1[0x580 - 0x3CC]; V force; V torque;
    u8 p2[0x6F0 - 0x598]; void *mat;
    u8 p3[0x914 - 0x6F4]; s32 f914;
    u8 p4[0xABA - 0x918]; s8 who;
    u8 p5[0xB19 - 0xABB]; s8 hit;
} Car;
extern u8 D_800EFA70[];
extern s32 D_800EFA9C[];
extern V D_800EFAE4[];
extern V D_800EFBBC[];
s32 math_dot_product(V *, V *);
void math_scale_vector(V *, V *, s32);
s32 math_vector_length(V *);
void math_divide_vector(V *, V *, s32);
void math_rotate_vector_inverse(V *, V *, void *);
void math_cross_product(V *, V *, V *);
void car_handle_impact(Car *, V *, V *, s32, s32, s32);
#define abs(x) __builtin_abs(x)

static __inline__ s32 out(s32 v, s32 h) { if (v >= 0) { if (h < v) return 1; } else if (h < -v) return 1; return 0; }
static __inline__ s32 in(s32 v, s32 h) { if (v >= 0) { if (h < v) return 0; } else if (h < -v) return 0; return 1; }
void car_take_cheat_shot_hit(Car *car, Box *box) {
    V d, dl, fl, f, t;
    s32 i, a, b, h, b2;

    for (i = 0; i < 18; i++) {
        if (D_800EFA70[i] && i / 3 != car->who) {
            d.x = D_800EFAE4[i].x - box->pos->x;
            d.y = D_800EFAE4[i].y - box->pos->y;
            d.z = D_800EFAE4[i].z - box->pos->z;
            if (abs(d.x) < 0x640000 && abs(d.y) < 0x640000 && abs(d.z) < 0x640000 && D_800EFAE4[i].y >= box->bottom && D_800EFAE4[i].y <= box->top) {
                a = math_dot_product(&d, &box->ax);
                b = math_dot_product(&d, &box->ay);
h = box->hx; if ((a >= 0 && a <= h) || (a < 0 && -a <= h)) { h = box->hy; if ((b >= 0 && b <= h) || (b < 0 && -b <= h)) {
                    math_scale_vector(&f, &D_800EFBBC[i], 0x20000);
                    math_divide_vector(&f, &f, math_vector_length(&f));
                    f.y += 0x6666;
                    math_scale_vector(&f, &f, 0x60000);
                    d.y -= 0x38000;
                    car->f3C8 += 0x4000;
                    math_rotate_vector_inverse(&dl, &d, car->mat);
                    math_rotate_vector_inverse(&fl, &f, car->mat);
                    math_cross_product(&t, &fl, &dl);
                    car->force.x += f.x;
                    car->force.y += f.y;
                    car->force.z += f.z;
                    car->torque.x += t.x;
                    car->torque.y += t.y;
                    car->torque.z += t.z;
                    car->hit = 1;
                    car->f914 = 0x10000;
                    math_divide_vector(&f, &f, math_vector_length(&f));
                    car_handle_impact(car, &D_800EFAE4[i], &f, 0, 2, 0);
                    D_800EFA70[i] = 0;
                    D_800EFA9C[i] = 0;
}}
            }
        }
    }
}
