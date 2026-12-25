/* car_handle_rolling_contact - While a car rolls along the ground, notices each time it turns over onto its nose, side or roof, slows its spin, lets it settle in that position, and applies the knock and damage of hitting the ground. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 r[3]; } M3; //=24
typedef struct {
    u8 p0[0x1D8];
    V3 box;
    u8 p1[0x60];
    V3 pt[8];
    V3 pos;
    u8 p2[0x6C];
    M3 rot;
    u8 p3[0x84];
    V3 vel;
    u8 p4[0xC];
    V3 spin;
    V3 hub[8];
    V3 up;
    u8 p5[0x12C];
    V3 f580;
    u8 p6[0xC];
    V3 hit;
    u8 p7[0x14C];
    void *m;
    u8 p8[0x38];
    s32 speed;
    u8 p9[0x1A0];
    V3 dot;
    u8 pA[0x1E9];
    u8 cy;
    u8 cz;
    u8 cx;
    u8 pB[0x39];
    u8 lx;
    u8 ly;
    u8 lz;
    u8 pC[0xC];
    u8 ey;
    u8 ez;
    u8 ex;
    u8 pD[0xD];
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V3 *, V3 *, void *);
void math_rotate_vector_inverse(V3 *, V3 *, void *);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
s32 func_8003E284(s32);
void car_handle_impact(Car *, V3 *, V3 *, s32, s32, s32);
#define C D_800DB1CC
#define NF n
#define ND n2
#define NL n
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define SUB(d, a, b) d.x = a.x - b.x; d.y = a.y - b.y; d.z = a.z - b.z;
#define ADD(d, a) d.x += a.x; d.y += a.y; d.z += a.z;
#define FLIP(c, r_, f, e, cnt, TEST) \
    q = math_dot_product(&C->rot.r[r_], &C->up); \
    if ((C->dot.c > 0 && q < 0) || (C->dot.c < 0 && q > 0)) f = 1; \
    C->dot.c = q; \
    if (!C->e) { \
        if (TEST) C->cnt += math_mul_fixed(0xA0000, D_800D6EC0) >> 16; \
        else C->cnt = 0; \
        if (C->cnt > 100) C->e = 1; \
    }
#define FREE(l, a, b) \
    if (C->l) { \
        NF = math_mul_fixed(C->spin.a, C->spin.a); \
        if (func_8003E284(NF + math_mul_fixed(C->spin.b, C->spin.b)) MUL4 >= 0xF5C) C->l = 0; \
    }
#define MUL4 * 4
#define DAMP(c, N) \
    math_rotate_vector_inverse(&v, &C->up, C->m); \
    N \
    SUB(v, v, C->spin) \
    math_scale_vector(&v, &v, g); \
    v.c = 0; \
    ADD(C->spin, v)
#define N1 ND = math_dot_product(&v, &C->spin); math_scale_vector(&v, &v, ND);
#define N2 math_scale_vector(&v, &v, math_dot_product(&v, &C->spin));
#define LOCK(l, c, r_, a, b) \
    if (C->l) { \
        math_scale_vector(&v, &C->up, C->dot.c); \
        SUB(v, C->rot.r[r_], v) \
        math_divide_vector(&v, &v, math_vector_length(&v)); \
        C->rot.r[r_] = v; \
        C->spin.a = math_mul_fixed(C->spin.a, 0xE666); \
        C->spin.b = math_mul_fixed(C->spin.b, 0xE666); \
    }
#define CLIP(c) if (C->box.c < ABS(C->hit.c)) { if (C->hit.c < 0) C->hit.c = -C->box.c; else C->hit.c = C->box.c; }

void car_handle_rolling_contact(void) {
    V3 v, r, low, d, up;
    s32 i, j, n, g, q, n2, n3, n4;
    u8 fx = 0, fy = 0, fz = 0;

    n = math_mul_fixed(math_vector_length(&C->spin), 0x50000);
    if (n > 0xCCCC) n = 0xCCCC;
    g = math_mul_fixed(0x8000, 0x10000 - n);
    n = ABS(math_dot_product(&C->up, &C->vel));
    n = C->speed - n;
    if (n <= 0x7FFF) g = 0x8000;
    g = math_mul_fixed(g, D_800D6EC0);
    if (g > 0x10000) g = 0x10000;
    FLIP(x, 0, fx, ex, cx, q > 0xE666 || q < -0xE666)
    FLIP(y, 1, fy, ey, cy, q < -0xF333)
    FLIP(z, 2, fz, ez, cz, q > 0xF333 || q < -0xF333)
    FREE(lx, y, z)
    FREE(ly, x, z)
    FREE(lz, x, y)
    if (fx && !C->lx) {
        DAMP(x, N1)
        if (ABS(ND) < 0xF5C && C->speed <= 0x7FFF) C->lx = 1;
    }
    if (fy && !C->ly) {
        DAMP(y, N2)
    }
    if (fz && !C->lz) {
        DAMP(z, N1)
        if (ABS(ND) < 0xF5C && C->speed <= 0x7FFF) C->lz = 1;
    }
    if (C->lx || C->ly || C->lz) {
        LOCK(lx, x, 0, y, z)
        LOCK(ly, y, 1, x, z)
        LOCK(lz, z, 2, x, y)
        math_scale_vector(&v, &C->rot.r[0], math_dot_product(&C->rot.r[0], &C->rot.r[1]));
        SUB(v, C->rot.r[1], v)
        math_divide_vector(&C->rot.r[1], &v, math_vector_length(&v));
        math_cross_product(&v, &C->rot.r[0], &C->rot.r[1]);
        math_divide_vector(&C->rot.r[2], &v, math_vector_length(&v));
    }
    if (fx || fy || fz) {
        for (i = 0; i < 8; i++) {
            NL = math_dot_product(&C->hub[i], &C->up);
            if (NL < -0x3333) {
                C->f580.x = NL;
                C->f580.y = 0;
                C->f580.z = 0;
                v.x = -(C->up.x * 3);
                v.y = -(C->up.y * 3);
                v.z = -(C->up.z * 3);
                math_rotate_vector_inverse(&C->hit, &v, C->m);
                CLIP(x)
                CLIP(y)
                CLIP(z)
                low.x = 0;
                low.y = 0x7D000000;
                low.z = 0;
                up.x = 0;
                up.y = 0x10000;
                up.z = 0;
                for (j = 0; j < 4; j++) {
                    if (C->pt[j].y < low.y) low = C->pt[j];
                }
                if (C->rot.r[1].y < 0) {
                    math_scale_vector(&d, &C->rot.r[1], math_mul_fixed(0x20000, C->box.y));
                    ADD(low, d)
                }
                car_handle_impact(C, &low, &up, 0, 0, 0);
                math_rotate_vector(&r, &C->hit, C->m);
                ADD(r, C->pos)
                break;
            }
        }
    }
}
