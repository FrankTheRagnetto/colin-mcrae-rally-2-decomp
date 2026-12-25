/* car_move_body - Adds up everything pushing on the car, gravity, grip, air drag, knocks and slopes, then changes its speed and spin and moves and turns it for this tick. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z; } S3;
typedef struct { s32 m[3][3]; V3 t; } Mtx;
typedef struct {
    u8 pad0[0x1B0]; u16 h1B0; u8 pad1B2[0x32]; V3 lever[16]; V3 pos; u8 pad2B0[0x6C]; V3 m[3]; u8 pad340[0x78];
    V3 inv, vel, old, w; u8 pad3E8[0x60]; V3 up; u8 pad454[0x12C]; V3 force, torque; u8 pad598[0xC];
    V3 fa[8], fb[8]; V3 v664; u8 pad670[0x80]; Mtx *mtx; u8 pad6F4[0x1C]; s32 k710, k714; u8 pad718[0x14]; s32 spd;
    u8 pad730[0x28]; s32 k758, k75C; u8 pad760[0x170]; s32 d8D0[3]; u8 pad8DC[0x38]; s32 k914; u8 pad918[0x120];
    u16 hA38; u8 padA3A[0x8E]; u8 bAC8; u8 padAC9[0xB]; s8 nAD4, bAD5; s8 idx[8]; u8 padADE[0x13]; s8 bAF1; u8 padAF2[4]; u8 bAF6;
    u8 padAF7[0xD]; u8 b04[8]; u8 padB0C[4]; u8 bB10, bB11; u8 padB12[6]; u8 bB18, bB19, bB1A;
} Car;
typedef struct { u8 pad[0x408]; s32 k408; } Set;
extern s32 D_800D6EBC, D_800D6EC0;
extern Car *D_800DB1CC;
extern Set *D_800DB1D0;
void car_apply_steering(void);
void car_check_rollover(void);
s32 math_mul_fixed(s32, s32);
void math_rotate_vector_inverse(V3 *, V3 *, Mtx *);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
u8 race_is_cheat_on(s32);
void car_update_body_corners(Car *);
void math_rotate_axes(V3 *, S3 *);
#define C D_800DB1CC
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define ADD(o, a, b) (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z
#define ZERO(o) (o).x = 0; (o).y = 0; (o).z = 0
#define DAMP(t, v, k) if (((t) > 0 && (v) < 0) || ((t) < 0 && (v) > 0)) { \
    s = math_mul_fixed(ABS(v), 0x50000); if (s > 0x10000) s = 0x10000; \
    (t) = math_mul_fixed(t, math_mul_fixed(0x10000 - s, k)); }
#define LIM(v) if (ABS(v) > 0x3333) { if ((v) > 0) (v) = 0x3333; else (v) = -0x3333; } 

void car_move_body(void) {
    V3 acc, z20, c, tq, dp, dw, dv, t, r, v;
    S3 rot;
    s32 i, k, f, s, a, b, q;

    car_apply_steering();
    car_check_rollover();
    if (C->bAC8 == 0 && C->bAF6 != 0) C->torque.z -= math_mul_fixed(0x1999, C->k758 - C->k75C);
    acc.x = C->v664.x;
    acc.y = C->v664.y;
    acc.z = C->v664.z;
    ZERO(tq);
    if (race_is_cheat_on(1)) math_scale_vector(&acc, &acc, 0x6666);
    else math_scale_vector(&acc, &acc, 0xCCCC);
    if (C->nAD4 > 0) {
        ZERO(z20);
        f = math_mul_fixed(C->spd, math_mul_fixed(0x10000, 0x13333));
        if (f > 0x13333) f = 0x13333;
        f += 0x10000;
        i = C->nAD4; for (i--; i >= 0; i--) { 
            k = C->idx[i];
            if (k >= 4) {
                math_scale_vector(&t, &C->fb[k], f);
                ADD(&t, &C->fa[k], &t);
                ADD(&acc, &acc, &C->fb[k]);
            } else if (C->bB19 != 0) {
                if (C->bAF6 != 0) {
                    ADD(&t, &C->fa[k], &C->fb[k]);
                } else {
                    math_scale_vector(&t, &C->fb[k], f);
                    ADD(&t, &C->fa[k], &t);
                }
            } else {
                t = C->fa[k];
                ZERO(t);
            }
            math_rotate_vector_inverse(&r, &t, C->mtx);
            math_cross_product(&c, &r, &C->lever[k]);
            ADD(&tq, &tq, &c);
        }
        if (C->bB19 != 0) {
            DAMP(tq.x, C->w.x, 0xF333);
            DAMP(tq.y, C->w.y, 0xCCCC);
            DAMP(tq.z, C->w.z, 0xF333);
        }
        for (i = 3; i >= 0; i--) {
            if (C->b04[i] != 0) {
                t = C->fb[i];
                ADD(&acc, &acc, &t);
                if (C->bB19 == 0) {
                    math_rotate_vector_inverse(&r, &t, C->mtx);
                    math_cross_product(&c, &r, &C->lever[i]);
                    ADD(&tq, &tq, &c);
                }
            }
        }
    }
    if (C->bB19 == 0) {
        a = __builtin_abs(C->torque.x);
        b = C->torque.z;
        if (b < 0) q = a - b;
        else q = a + b;
        if (math_mul_fixed(q, C->k710) > 0x0BB80000) {
            C->bB19 = 1;
            C->k914 = 0x10000;
            C->bB1A = 1;
            C->d8D0[0] = math_dot_product(&C->m[0], &C->up);
            C->d8D0[1] = math_dot_product(&C->m[1], &C->up);
            C->d8D0[2] = math_dot_product(&C->m[2], &C->up);
        }
    }
    math_scale_vector(&t, &C->vel, math_mul_fixed(ABS(C->spd), D_800D6EBC + D_800DB1D0->k408));
    SUB(&acc, &acc, &t);
    math_scale_vector(&dv, &acc, C->k714);
    ADD(&dv, &dv, &C->force);
    dw.x = -math_mul_fixed(tq.x, C->inv.x);
    dw.y = -math_mul_fixed(tq.y, C->inv.y);
    dw.z = -math_mul_fixed(tq.z, C->inv.z);
    dw.x -= math_mul_fixed(C->torque.x, math_mul_fixed(C->inv.x, C->k710));
    dw.y -= math_mul_fixed(C->torque.y, math_mul_fixed(C->inv.y, C->k710));
    dw.z -= math_mul_fixed(C->torque.z, math_mul_fixed(C->inv.z, C->k710));
    math_scale_vector(&dv, &dv, 0x3333);
    C->old = C->vel;
    math_scale_vector(&dv, &dv, D_800D6EC0);
    ADD(&C->vel, &C->vel, &dv);
    C->spd = math_vector_length(&C->vel);
    math_scale_vector(&dw, &dw, D_800D6EC0);
    ADD(&C->w, &C->w, &dw);
    math_scale_vector(&dp, &C->vel, D_800D6EC0);
    math_scale_vector(&dv, &dv, D_800D6EC0 / 2);
    SUB(&dp, &dp, &dv);
    if (C->hA38 != 0) {
        LIM(C->w.x);
        LIM(C->w.y);
        LIM(C->w.z);
    }
    if (C->bB19 == 0) {
        math_scale_vector(&v, &C->w, D_800D6EC0);
        math_scale_vector(&dw, &dw, D_800D6EC0 / 2);
        SUB(&v, &v, &dw);
        rot.x = math_mul_fixed(v.x, 0x28B);
        rot.y = math_mul_fixed(v.y, 0x28B);
        rot.z = math_mul_fixed(v.z, 0x28B);
    } else {
        rot.x = math_mul_fixed(math_mul_fixed(C->w.x, D_800D6EC0), 0x28B);
        rot.y = math_mul_fixed(math_mul_fixed(C->w.y, D_800D6EC0), 0x28B);
        rot.z = math_mul_fixed(math_mul_fixed(C->w.z, D_800D6EC0), 0x28B);
    }
    if (C->nAD4 > 0) {
        { s32 d = math_dot_product(&C->m[1], &C->up);
        if (ABS(rot.x) < 10 && (s = __builtin_abs(d)) > 0xCCCC) rot.x = 0; }
        if ((C->h1B0 == 0 || ABS(C->spd) < 0x28F || C->bAF6 == 0) && ABS(rot.y) < 10) rot.y = 0;
        if (ABS(rot.z) < 10) rot.z = 0;
        if (C->spd < 0xCCC) {
            ZERO(dp);
        }
    }
    if (C->bB18 != 0) {
        if (C->bB10 != 0) {
            C->w.z = 0;
            C->w.x = 0;
            rot.z = 0;
            rot.x = 0;
        } else if (C->bB11 != 0) {
            C->w.y = 0;
            C->w.x = 0;
            rot.y = 0;
            rot.x = 0;
        }
    }
    b = dp.x;
    C->pos.x = C->pos.x + b;
    C->pos.y = C->pos.y + dp.y;
    C->pos.z = C->pos.z + dp.z;
    C->bAF1 = 0;
    if (rot.x != 0 || rot.y != 0 || rot.z != 0) {
        math_rotate_axes(C->m, &rot);
    } else if (C->spd < 0x51E) {
        C->bAF1 = 1;
    }
    C->mtx->m[0][0] = C->m[0].x;
    C->mtx->m[1][0] = C->m[0].y;
    C->mtx->m[2][0] = C->m[0].z;
    C->mtx->m[0][1] = C->m[1].x;
    C->mtx->m[1][1] = C->m[1].y;
    C->mtx->m[2][1] = C->m[1].z;
    C->mtx->m[0][2] = C->m[2].x;
    C->mtx->m[1][2] = C->m[2].y;
    C->mtx->m[2][2] = C->m[2].z;
    C->mtx->t.x = C->pos.x;
    C->mtx->t.y = C->pos.y;
    C->mtx->t.z = C->pos.z;
    car_update_body_corners(C);
}
