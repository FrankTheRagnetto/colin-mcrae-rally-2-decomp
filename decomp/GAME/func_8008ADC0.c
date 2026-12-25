/* car_lean_body_on_suspension - Makes the car lean and dive: speeding up, braking and cornering push against the springs, giving the tilt of the body and the weight pressing on each wheel. It also shakes the body when the engine hits its rev limit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; } M3; //=24
typedef struct {
    u8 p0[0x1D8];
    V3 box;
    u8 p1[0x1E0];
    V3 f3C4;
    V3 f3D0;
    u8 p2[0x2C4];
    V3 f6A0;
    V3 f6AC;
    u8 p3[0x38];
    M3 *m;
    u8 p4[0x7C];
    s32 f770[4];
    u8 p5[0xE8];
    s32 f868;
    s32 f86C[8];
    u8 p6[0xB4];
    s32 f940[4];
    s32 f950[4];
    s32 f960;
    s32 f964;
    u8 p7[0x155];
    s8 fABD;
    s8 fABE;
    u8 p8[0x9];
    u8 nOn;
    u8 p9[0x28];
    u8 fAF1;
    u8 pA[0x4];
    u8 on;
    u8 pB[0x29];
} Car;
typedef struct {
    u8 p0[0x3DC];
    s32 f3DC[4];
} Setup;
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern Car *D_800DB1CC;
extern Setup *D_800DB1D0;
s32 math_mul_fixed(s32, s32);
void math_rotate_vector(V3 *, V3 *, M3 *);
void math_rotate_vector_inverse(V3 *, V3 *, M3 *);
void func_80016300(M3 *, V3 *, s32);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
void car_split_weight_on_wheels(void);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define ZERO(v) v.x = 0; v.y = 0; v.z = 0;
#define SPRING(F, K, ADD, LIM1, LIM2) \
    n = math_vector_length(&D_800DB1CC->F); \
    if (n > 0) { \
        k = -math_mul_fixed(n, D_800DB1CC->K); \
        math_divide_vector(&c, &D_800DB1CC->F, n); \
        math_scale_vector(&c, &c, k); \
    } else { \
        ZERO(c) \
    } \
    sum.x = c.x + ADD.x; \
    sum.y = c.y + ADD.y; \
    sum.z = c.z + ADD.z; \
    math_scale_vector(&sum, &sum, math_mul_fixed(D_800D6EC0, 0x13333)); \
    t = sum; \
    t.y = 0; \
    n = math_vector_length(&t); \
    if (n > LIM1) { \
        math_divide_vector(&t, &t, n); \
        math_scale_vector(&t, &t, LIM2); \
        sum.x = t.x; \
        sum.z = t.z; \
    } \
    D_800DB1CC->F.x += sum.x; \
    D_800DB1CC->F.y += sum.y; \
    D_800DB1CC->F.z += sum.z; \
    a = D_800DB1CC->F; \
    if (ABS(a.x) > 0x170A) a.x = a.x <= 0 ? -0x170A : 0x170A; \
    if (ABS(a.z) > 0x170A) a.z = a.z <= 0 ? -0x170A : 0x170A; \
    a.y = 0x10000; \
    math_divide_vector(&m[1], &a, math_vector_length(&a)); \
    m[0].x = 0x10000; \
    m[0].y = 0; \
    m[0].z = 0; \
    math_scale_vector(&t, &m[1], math_dot_product(&m[0], &m[1])); \
    t.x = m[0].x - t.x; \
    t.y = m[0].y - t.y; \
    t.z = m[0].z - t.z; \
    math_divide_vector(&m[0], &t, math_vector_length(&t)); \
    math_cross_product(&m[2], &m[0], &m[1]); \
    math_divide_vector(&m[2], &m[2], math_vector_length(&m[2])); \
    MAT
#define MAT \
    mat.m[0][0] = m[0].x; \
    mat.m[1][0] = m[0].y; \
    mat.m[2][0] = m[0].z; \
    mat.m[0][1] = m[1].x; \
    mat.m[1][1] = m[1].y; \
    mat.m[2][1] = m[1].z; \
    mat.m[0][2] = m[2].x; \
    mat.m[1][2] = m[2].y; \
    mat.m[2][2] = m[2].z;

void car_lean_body_on_suspension(void) {
    V3 d, a, c, b, sum, t;
    V3 m[3];
    V3 w[4];
    M3 mat;
    s32 pad[2];
    s32 i, n, k;

    if (D_800DB1CC->nOn && D_800DB1CC->on) {
        d.x = D_800DB1CC->f3D0.x - D_800DB1CC->f3C4.x;
        d.y = D_800DB1CC->f3D0.y - D_800DB1CC->f3C4.y;
        d.z = D_800DB1CC->f3D0.z - D_800DB1CC->f3C4.z;
        math_rotate_vector_inverse(&a, &d, D_800DB1CC->m);
        n = math_vector_length(&a);
        a.y = 0;
        if (n == 0 || D_800DB1CC->fAF1) {
            ZERO(a)
        }
        math_scale_vector(&b, &a, D_800D6EC4);
    } else {
        ZERO(a)
        b = a;
    }
    SPRING(f6A0, f960, a, 0x312, 0x312)
    w[0].x = D_800DB1CC->box.x;
    w[0].y = 0;
    w[0].z = D_800DB1CC->box.z;
    w[1].x = D_800DB1CC->box.x;
    w[1].y = 0;
    w[1].z = -D_800DB1CC->box.z;
    w[2].x = -D_800DB1CC->box.x;
    w[2].y = 0;
    w[2].z = D_800DB1CC->box.z;
    w[3].x = -D_800DB1CC->box.x;
    w[3].y = 0;
    w[3].z = -D_800DB1CC->box.z;
    for (i = 0; i < 4; i++) {
        math_rotate_vector(&t, &w[i], &mat);
        D_800DB1CC->f940[i] = t.y;
        D_800DB1CC->f940[i] += D_800DB1D0->f3DC[i];
    }
    b.z = math_mul_fixed(b.z, 0x20000);
    SPRING(f6AC, f964, b, math_mul_fixed(0x312, D_800D6EC0), math_mul_fixed(0x312, D_800D6EC0))
    if (D_800DB1CC->fABD && D_800DB1CC->f770[D_800DB1CC->fABE]) {
        t.x = 0;
        t.y = 0;
        t.z = 0x10000;
        func_80016300(&mat, &t, (math_mul_fixed(D_800DB1CC->fABD << 16, 0x3333) / 360 << 12) >> 16);
        for (i = 0; i < 3; i++) {
            math_rotate_vector(&t, &m[i], &mat);
            math_divide_vector(&m[i], &t, math_vector_length(&t));
        }
        MAT
    }
    for (i = 0; i < 4; i++) {
        math_rotate_vector(&t, &w[i], &mat);
        D_800DB1CC->f950[i] = t.y;
        D_800DB1CC->f950[i] += D_800DB1D0->f3DC[i];
    }
    if (D_800DB1CC->nOn == 4) {
        car_split_weight_on_wheels();
    } else {
        for (i = 7; i >= 0; i--) D_800DB1CC->f86C[i] = D_800DB1CC->f868;
    }
}
