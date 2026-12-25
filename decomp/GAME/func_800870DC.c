/* car_update_on_wheels - Keeps a normally driving car on the road: finds the ground under the wheels, tilts the body to the slope, lets it take off over crests, and declares it rolling over if it leans too far from the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 r[3]; } M3; //=24
typedef struct { s32 m[3][3]; s32 t[3]; } MX;
typedef struct {
    u8 p0[0x244];
    V3 pt[8];
    V3 pos;
    u8 p1[0x6C];
    M3 rot;
    M3 rotOld;
    u8 p2[0x60];
    V3 vel;
    u8 p3[0xC];
    V3 w;
    u8 p4[0x60];
    V3 up;
    V3 upOld;
    V3 f460[8];
    V3 f4C0[8];
    u8 p5[0x6C];
    V3 spin;
    u8 p6[0x158];
    MX *m;
    u8 p7[0x38];
    s32 speed;
    u8 p8[0x160];
    s32 ground[8];
    u8 p9[0x20];
    V3 dot;
    u8 pA[0x30];
    s32 f90C;
    u8 pB[0x4];
    s32 f914;
    u8 pC[0x1A0];
    s16 fAB8;
    u8 pD[0x10];
    u8 fACA;
    u8 pE[0x1];
    s8 fACC[4];
    u8 pF[0x5];
    s8 fAD5;
    u8 p10[0x1B];
    u8 fAF1;
    u8 p11[0xF];
    u8 lx;
    u8 ly;
    u8 lz;
    u8 p12[0x15];
    u8 fB19;
    u8 fB1A;
    u8 p13[0x5];
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V3 *, V3 *, MX *);
void math_rotate_vector_inverse(V3 *, V3 *, MX *);
void func_80016300(MX *, V3 *, s32);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
void car_find_ground_slope(void);
void car_update_body_corners(Car *);
void car_follow_ground_with_wheels(void);
void car_find_touching_corners(void);
void car_lift_out_of_ground(void);
void car_sample_ground(Car *, s32);
#define C D_800DB1CC
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z;
#define ADD(d, a) d.x += a.x; d.y += a.y; d.z += a.z;
#define COL(n, v) C->m->m[0][n] = v.x; C->m->m[1][n] = v.y; C->m->m[2][n] = v.z;
#define POS C->m->t[0] = C->pos.x; C->m->t[1] = C->pos.y; C->m->t[2] = C->pos.z;

static inline u8 tilt(s32 k) {
    if (C->fAF1) return k <= 0xFD6F;
    return 1;
}

void car_update_on_wheels(void) {
    V3 v;
    MX mat;
    V3 d, l, g, q;
    s32 i, k, n, j, h, e;
    u8 fast;

    C->upOld = C->up;
    for (i = 0; i < 8; i++) C->f4C0[i] = C->f460[i];
    C->lx = C->ly = C->lz = 0;
    car_sample_ground(C, 4);
    fast = 0;
    if (C->fAD5 == 1) car_find_touching_corners();
    if (C->fAD5 == 0) {
        v = C->up;
        car_find_ground_slope();
        n = math_dot_product(&C->up, &C->vel);
        e = C->speed;
        if (e > 0x1570A) e = 0x1570A;
        e = math_mul_fixed(e, 0x8000);
        if (e > 0x10000) e = 0x10000;
        if (math_mul_fixed(0x10000 - e, 0x1999) >= n) {
            h = math_dot_product(&C->rot.r[1], &C->up);
            if (h > 0xB333) {
                if (!tilt(h)) {
                    C->rot = C->rotOld;
                } else {
                    if (!C->fACA) {
                        SUB(v, C->up, C->rot.r[1])
                        math_scale_vector(&v, &v, 0x8000);
                        v.x = C->rot.r[1].x + v.x;
                        v.y = C->rot.r[1].y + v.y;
                        v.z = C->rot.r[1].z + v.z;
                        fast = 1;
                        math_divide_vector(&C->rot.r[1], &v, math_vector_length(&v));
                    } else {
                        fast = 1;
                        C->rot.r[1] = C->up;
                    }
                    math_scale_vector(&v, &C->rot.r[1], math_dot_product(&C->rot.r[1], &C->rot.r[0]));
                    SUB(v, C->rot.r[0], v)
                    math_divide_vector(&C->rot.r[0], &v, math_vector_length(&v));
                    math_cross_product(&v, &C->rot.r[0], &C->rot.r[1]);
                    math_divide_vector(&C->rot.r[2], &v, math_vector_length(&v));
                }
            } else {
                C->fB19 = 1;
                C->f914 = 0x10000;
                C->fB1A = 1;
            }
            C->dot.x = math_dot_product(&C->rot.r[0], &C->up);
            C->dot.y = math_dot_product(&C->rot.r[1], &C->up);
            C->dot.z = math_dot_product(&C->rot.r[2], &C->up);
            COL(0, C->rot.r[0])
            COL(1, C->rot.r[1])
            COL(2, C->rot.r[2])
            POS
            car_update_body_corners(C);
            if (C->fB19) car_sample_ground(C, 8);
            else car_sample_ground(C, 4);
        } else {
            SUB(d, C->up, v)
            h = math_vector_length(&d);
            if (h > 0) {
                math_divide_vector(&d, &d, h);
                g.x = 0;
                g.y = 0x10000;
                g.z = 0;
                math_rotate_vector_inverse(&l, &d, C->m);
                math_cross_product(&q, &l, &g);
                q.x = math_mul_fixed(q.x, 0x14CCC);
                q.z = math_mul_fixed(q.z, 0xE666);
                q.y = 0;
                ADD(C->spin, q)
            }
            C->up = v;
        }
        car_lift_out_of_ground();
        car_find_touching_corners();
        if (C->fAD5 == 0) {
            j = math_mul_fixed(0x1EB8, D_800D6EC0);
            if (n < 0) {
                math_scale_vector(&v, &C->up, n);
                C->vel.x -= v.x;
                C->vel.y -= v.y;
                C->vel.z -= v.z;
            }
            C->w.x = math_mul_fixed(C->w.x, j);
            C->w.z = math_mul_fixed(C->w.z, j);
        }
    }
    car_follow_ground_with_wheels();
    C->fACA = fast;
    if (C->fAB8) {
        COL(0, C->rot.r[0])
        func_80016300(&mat, &C->rot.r[0], C->fAB8);
        math_rotate_vector(&v, &C->rot.r[1], &mat);
        math_divide_vector(&v, &v, math_vector_length(&v));
        COL(1, v)
        math_rotate_vector(&v, &C->rot.r[2], &mat);
        math_divide_vector(&v, &v, math_vector_length(&v));
        COL(2, v)
    } else {
        COL(0, C->rot.r[0])
        COL(1, C->rot.r[1])
        COL(2, C->rot.r[2])
    }
    POS
    C->f90C = 0x1999;
    for (i = 0; i < 4; i++) {
        if (C->fACC[i] == 0) {
            h = C->pt[i].y - C->ground[i];
            if (h < C->f90C) {
                if (h > 0) C->f90C = h;
                else C->f90C = 0;
            }
        }
    }
    C->f90C = -C->f90C;
}
