/* car_swing_loose_tailgate - Moves the loose rear lid, most likely the boot or tailgate: it flaps open and shut with bumps and braking, bounces when it slams, and opens only so far. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 x, y, z; } V;
typedef struct { s16 x, y, z; } SV;
typedef struct { V r, u, f; } B;
typedef struct { s32 f0; void *out; void *mat; u8 p0[0x10]; V a; V b; u8 p1[0x18]; s32 flags; u8 p2[0x10]; V vel; u8 p3[8]; s32 k; B m; } Door;
typedef struct { u8 p0[0x3C4]; V p; V q; u8 p1[0x72C - 0x3DC]; s32 speed; u8 p2[0xABB - 0x730]; s8 kind; } Car;
typedef struct { u8 p[0x14]; u8 type; } Part;
typedef struct { u8 p[0x3C]; Part *parts[1]; } Set;
extern s32 D_800D6EC0;
extern u8 D_800DA506;
extern s16 D_800DA53C;
extern Car *D_800DA540;
extern Set *D_800DA544;
extern Door *D_800DA548;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V *, V *, void *);
void math_cross_product(V *, V *, V *);
void math_scale_vector(V *, V *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(V *, V *);
s32 math_vector_length(V *);
void math_set_matrix_x_axis(V *, void *);
void math_set_matrix_z_axis(V *, void *);
void math_set_matrix_y_axis(V *, void *);
void car_place_loose_panel(void);
void math_rotate_axes(B *, SV *);

void car_swing_loose_tailgate(void) {
    V a, d, e, t;
    SV rot;
    B m;
    s32 acc, s;
    u8 hit;

    if (D_800DA540->kind != 9 && D_800DA540->kind != 11) {
        a.x = 0;
        a.y = 0;
        a.z = 0;
        d.x = D_800DA540->p.x - D_800DA540->q.x;
        d.y = D_800DA540->p.y - D_800DA540->q.y;
        d.z = D_800DA540->p.z - D_800DA540->q.z;
        math_vector_length(&d);
        math_scale_vector(&d, &d, -0x60000);
        if (D_800DA540->kind != 8 && D_800DA544->parts[D_800DA506]->type == 12) {
            d.x = -d.x;
        }
        a.x += d.x;
        a.y += d.y;
        a.z += d.z;
        a.y -= 0x53F7;
        math_rotate_vector_inverse(&e, &a, D_800DA548->mat);
        d.x = D_800DA548->b.x - D_800DA548->a.x;
        d.y = D_800DA548->b.y - D_800DA548->a.y;
        d.z = D_800DA548->b.z - D_800DA548->a.z;
        if (D_800DA540->kind == 8) {
            d.x = 0;
        }
        d.y = 0x3333;
        math_cross_product(&t, &e, &d);
        if (!(D_800DA548->flags & 8) && t.z > 0) {
            D_800DA548->flags |= 8;
        }
        if (D_800DA548->flags & 8) {
            math_scale_vector(&D_800DA548->vel, &D_800DA548->vel, 0xE49B);
            acc = math_mul_fixed(-math_mul_fixed(t.z, D_800DA548->k), D_800D6EC0);
            D_800DA548->vel.z += acc;
            s = math_mul_fixed(D_800DA548->vel.z, D_800D6EC0);
            acc = math_mul_fixed(acc, D_800D6EC0 / 2);
            s -= acc;
            rot.x = 0;
            rot.y = 0;
            rot.z = math_mul_fixed(s, 0x28B);
            math_rotate_axes(&D_800DA548->m, &rot);
            hit = 0;
            if (D_800DA540->kind == 8) {
                if (D_800DA548->m.r.y < 0) {
                    D_800DA548->m.r.y = 0;
                    hit = 1;
                    if (D_800DA548->vel.z < 0) {
                        if (D_800DA548->vel.z < -0xF5C) {
                            D_800DA548->vel.z = -math_mul_fixed(0x9999, D_800DA548->vel.z);
                        } else {
                            D_800DA548->vel.z = 0;
                            D_800DA548->flags &= ~8;
                        }
                    }
                }
                if (D_800DA548->m.r.x < 0x6666) {
                    D_800DA548->m.r.x = 0x6666;
                    hit = 1;
                    if (D_800DA548->vel.z > 0) {
                        D_800DA548->vel.z = 0;
                    }
                }
            } else {
                if (D_800DA548->m.r.y > 0) {
                    D_800DA548->m.r.y = 0;
                    hit = 1;
                    if (D_800DA548->vel.z > 0) {
                        if (D_800DA548->vel.z > 0xF5C) {
                            D_800DA548->vel.z = -math_mul_fixed(0x9999, D_800DA548->vel.z);
                        } else {
                            D_800DA548->vel.z = 0;
                            D_800DA548->flags &= ~8;
                        }
                    }
                }
                if (D_800DA548->m.r.x < 0xCCCC) {
                    D_800DA548->m.r.x = 0xCCCC;
                    hit = 1;
                    if (D_800DA548->vel.z < 0) {
                        D_800DA548->vel.z = 0;
                    }
                }
            }
            if (hit) {
                math_divide_vector(&D_800DA548->m.r, &D_800DA548->m.r, math_vector_length(&D_800DA548->m.r));
                math_scale_vector(&d, &D_800DA548->m.r, math_dot_product(&D_800DA548->m.r, &D_800DA548->m.f));
                D_800DA548->m.f.x -= d.x;
                D_800DA548->m.f.y -= d.y;
                D_800DA548->m.f.z -= d.z;
                math_divide_vector(&D_800DA548->m.f, &D_800DA548->m.f, math_vector_length(&D_800DA548->m.f));
                math_cross_product(&d, &D_800DA548->m.f, &D_800DA548->m.r);
                math_divide_vector(&D_800DA548->m.u, &d, math_vector_length(&d));
            }
        }
        rot.x = 0;
        rot.y = 0;
        rot.z = -(math_mul_fixed(D_800DA53C * 0x1680, 0x10000) / 360 >> 4);
    } else if (D_800DA540->kind == 9) {
        rot.x = 0;
        rot.y = -(math_mul_fixed(D_800DA53C * 0x1680, 0x10000) / 360 >> 4);
        rot.z = 0;
    } else {
        rot.x = -(math_mul_fixed(D_800DA53C * 0x1680, 0x30000) / 360 >> 4);
        rot.y = 0;
        rot.z = 0;
    }
    m = D_800DA548->m;
    if (D_800DA540->speed >= 0x7AF) {
        math_rotate_axes(&m, &rot);
    }
    math_set_matrix_x_axis(&m.r, D_800DA548->out);
    math_set_matrix_y_axis(&m.u, D_800DA548->out);
    math_set_matrix_z_axis(&m.f, D_800DA548->out);
    car_place_loose_panel();
}
