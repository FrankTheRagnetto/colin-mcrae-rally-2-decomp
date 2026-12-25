/* car_update_rolling_over - Handles a car that is rolling or crashing: hits of body corners on the ground, a car stuck on its roof, side or nose, the request to put it back on the road, and the return to normal driving once upright. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 a, b, c; } M33;
typedef struct {
    u8 p0[0x1D8]; V3 lim;               /* 1D8 */
    u8 p1[0x60]; V3 w[8];               /* 244 */
    V3 pos, oldpos; u8 p2[0x60];        /* 2A4 2B0 */
    M33 m, oldm;                        /* 31C 340 */
    u8 p3[0x60]; V3 vel;                /* 3C4 */
    u8 p4[0xC]; V3 spin; V3 arm[8];     /* 3DC 3E8 */
    V3 up, oldup; V3 a[8], b[8];        /* 448 454 460 4C0 */
    u8 p5[0x60]; V3 f; u8 p6[0xC]; V3 g; /* 580 598 */
    u8 p7[0x14C]; void *mtx; u8 p8[0x30]; /* 6F0 */
    s32 h724, h728, p72C, h730; u8 p9[0x15C]; /* 724.. */
    s32 gnd[8]; u8 p10[0x20];           /* 890 */
    s32 dx, dy, dz; u8 p11[0x30];       /* 8D0 */
    s32 depth, time, t914; u8 p12[0x132]; /* 90C 910 914 */
    u16 sus[4]; u8 p13[0x66]; s16 fAB8; s8 id; u8 p14[0xA]; /* A4A AB8 ABA */
    u8 AC5, AC6, AC7, AC8, p15[2]; s8 low; s8 st[8]; s8 cnt; u8 p16[0x2C]; /* ACC AD4 */
    s8 B01, B02, B03; u8 p17[0xC]; u8 B10, B11, B12, p18[4]; s8 B17; u8 B18; s8 B19; u8 B1A, p19[2], B1D;
} Car;
extern s32 D_800D6EC0;
extern V3 D_800DB0B8, D_800DB0C8, D_800DB0D8, D_800DB0E8, D_800DB0F8, D_800DB108, D_800DB118;
extern u16 D_800DB128[];
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V3 *, V3 *, void *);
void math_rotate_vector_inverse(V3 *, V3 *, void *);
void math_scale_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
void car_find_ground_slope(void);
void car_follow_ground_with_wheels(void);
void car_find_touching_corners(void);
void car_rest_on_ground(void);
void car_handle_rolling_contact(void);
void car_smooth_rolling_attitude(u8);
void car_sample_ground(Car *, s32);
void car_handle_impact(Car *, V3 *, V3 *, s32, s32, s32);
u8 gfx_is_fading_to_black(u8);
#define C D_800DB1CC
#define ABS(v) ((v) >= 0 ? (v) : -(v))
#define ADD(a, b, d) (d)->x = (a)->x + (b)->x; (d)->y = (a)->y + (b)->y; (d)->z = (a)->z + (b)->z
#define SUB(a, b, d) (d)->x = (a)->x - (b)->x; (d)->y = (a)->y - (b)->y; (d)->z = (a)->z - (b)->z
#define FADE(v) { u8 k = math_mul_fixed(0xA0000, D_800D6EC0) >> 16; if (v < k) v = 0; else v -= k; if (v == 0) C->B18 = 0; }
#define CLAMP(v, l) { s32 a = v, m = l; if (a >= 0 ? a > m : -a > m) { if (v < 0) v = -l; else v = l; } }

void car_update_rolling_over(void) {
    s32 i, j, k, t, dy, low;
    s16 was;
    u8 hit, ok;

    hit = 0;
    C->fAB8 = 0;
    C->h730 = 0;
    C->oldup = C->up;
    for (i = 0; i < 8; i++) {
        C->b[i] = C->a[i];
    }
    if (C->B18 != 0) {
        if (C->B10 != 0) {
            FADE(C->AC5);
        } else if (C->B11 != 0) {
            FADE(C->AC6);
        } else {
            FADE(C->AC7);
        }
        if (C->B18 == 0) {
            C->B10 = C->B11 = C->B12 = 0;
            C->AC6 = C->AC5 = C->AC7 = 0;
            C->B17 = 1;
        }
    } else if (gfx_is_fading_to_black(C->id)) {
        C->m = C->oldm;
        C->pos = C->oldpos;
    } else {
        for (i = 4; i < 8; i++) {
            if (C->st[i] == 0) {
                if (C->time <= 0x63FFFF) {
                    C->time += D_800D6EC0;
                } else {
                    C->B17 = 1;
                }
                break;
            }
        }
    }
    was = C->cnt;
    for (i = 3; i >= 0; i--) {
        D_800DB128[i] = C->sus[i];
    }
    car_sample_ground(C, 8);
    car_find_touching_corners();
    ok = 1;
    if (C->cnt != 0) {
        car_find_ground_slope();
        car_rest_on_ground();
        car_find_touching_corners();
        if (was != 0) {
            hit = 1;
            car_handle_rolling_contact();
        } else {
            for (i = 0; i < 8; i++) {
                if (C->st[i] == 0) {
                    t = math_dot_product(&C->arm[i], &C->up);
                    D_800DB108 = C->f;
                    C->f.x = t;
                    C->f.y = 0;
                    C->f.z = 0;
                    D_800DB0F8.x = -(C->up.x * 2);
                    D_800DB0F8.y = -(C->up.y * 2);
                    D_800DB0F8.z = -(C->up.z * 2);
                    math_rotate_vector_inverse(&C->g, &D_800DB0F8, C->mtx);
                    CLAMP(C->g.x, C->lim.x);
                    CLAMP(C->g.y, C->lim.y);
                    CLAMP(C->g.z, C->lim.z);
                    D_800DB0C8.x = 0;
                    D_800DB0C8.y = 0x7D000000;
                    D_800DB0C8.z = 0;
                    D_800DB0E8.x = 0;
                    D_800DB0E8.y = 0x10000;
                    D_800DB0E8.z = 0;
                    for (j = 0; j < 4; j++) {
                        if (C->w[j].y < D_800DB0C8.y) {
                            D_800DB0C8 = C->w[j];
                        }
                    }
                    if (C->m.b.y < 0) {
                        math_scale_vector(&D_800DB0D8, &C->m.b, math_mul_fixed(0x20000, C->lim.y));
                        ADD(&D_800DB0C8, &D_800DB0D8, &D_800DB0C8);
                    }
                    car_handle_impact(C, &D_800DB0C8, &D_800DB0E8, 0, 0, 0);
                    math_rotate_vector(&D_800DB118, &C->g, C->mtx);
                    ADD(&D_800DB118, &C->pos, &D_800DB118);
                    C->f = D_800DB108;
                    break;
                }
            }
        }
        t = math_dot_product(&C->up, &C->vel);
        if (t < 0) {
            math_scale_vector(&D_800DB0B8, &C->up, t);
            SUB(&C->vel, &D_800DB0B8, &C->vel);
        }
        C->dx = math_dot_product(&C->m.a, &C->up);
        C->dy = math_dot_product(&C->m.b, &C->up);
        C->dz = math_dot_product(&C->m.c, &C->up);
    } else {
        for (i = 0; i < 8; i++) {
            t = C->w[i].y - C->gnd[i];
            if (t < 0) {
                t = C->gnd[i] - C->w[i].y;
            }
            if (t < 0x3333) {
                ok = 0;
                break;
            }
        }
        if (!ok) {
            hit = 1;
            car_find_ground_slope();
            car_handle_rolling_contact();
        }
        C->dx = math_dot_product(&C->m.a, &C->up);
        C->dy = math_dot_product(&C->m.b, &C->up);
        C->dz = math_dot_product(&C->m.c, &C->up);
    }
    if (!hit) {
        C->B01 = C->B02 = C->B03 = 0;
    }
    low = C->low;
    C->depth = 0;
    C->low = -1;
    for (i = 0; i < 4; i++) {
        if (i < 2) {
            math_scale_vector(&D_800DB0F8, &C->m.b, C->h728);
        } else {
            math_scale_vector(&D_800DB0F8, &C->m.b, C->h724);
        }
        ADD(&D_800DB0F8, C->w + i, &D_800DB0F8);
        t = math_mul_fixed(C->gnd[i] + C->gnd[(k = i + 4)], 0x8000) - D_800DB0F8.y;
        if (t > C->depth) {
            C->depth = t;
            C->low = i;
        }
    }
    if (C->depth == 0) {
        C->depth = 0x1999;
        for (i = 0; i < 4; i++) {
            if (C->st[i] == 0) {
                t = C->w[i].y - C->gnd[i];
                if (t < C->depth) {
                    if (t > 0) {
                        C->depth = t;
                    } else {
                        C->depth = 0;
                    }
                }
            }
        }
        C->depth = -C->depth;
    }
    if (C->low != -1 && C->low != low) {
        math_rotate_vector_inverse(&D_800DB0F8, &C->up, C->mtx);
        math_scale_vector(&D_800DB0F8, &D_800DB0F8, math_dot_product(&D_800DB0F8, &C->spin));
        SUB(&C->spin, &D_800DB0F8, &D_800DB0F8);
        math_scale_vector(&D_800DB0F8, &D_800DB0F8, math_mul_fixed(0xCCC, D_800D6EC0));
        SUB(&C->spin, &D_800DB0F8, &C->spin);
    }
    car_smooth_rolling_attitude(1);
    car_follow_ground_with_wheels();
    dy = C->dy;
    if (C->B1A == 0 && dy < 0) {
        C->B1A = 1;
    }
    if (dy < 0) {
        C->B1D = 1;
    }
    C->t914 -= math_mul_fixed(0x1EB8, D_800D6EC0);
    if (C->t914 < 0) {
        C->t914 = 0;
    }
    if (C->t914 <= 0 && dy > 0xFC28) {
        if (C->B1D == 0 || (__builtin_abs(C->spin.x) < 0x28F && __builtin_abs(C->spin.z) < 0x28F)) {
            if (C->AC8 != 0) {
                C->B19 = 0;
                C->t914 = C->B1A = 0;
                C->B1D = 0;
            }
        }
    }
}
