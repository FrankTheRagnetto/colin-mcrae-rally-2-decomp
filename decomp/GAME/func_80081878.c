/* car_check_rollover - Decides whether the car tips over: sliding sideways too fast for the surface makes it lean, and beyond a limit it starts to roll; standing on ground steeper than 30 degrees tips it too. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 x, y, z, w; } V;
typedef struct { u8 a, b; u8 p[10]; } Wheel;
typedef struct {
    u8 p0[0x180]; Wheel w[4]; u8 p1B0[0x16C]; V3 ax, ay, az; u8 p340[0x84]; V3 dir; u8 p3D0[0x78]; V3 vel; u8 p454[0x138]; V3 force; u8 p598[0xCC]; V3 up; u8 p670[0x80];
    s32 mat; u8 p6F4[0x20]; s32 f714; u8 p718[0x18]; s32 slip; u8 p734[0x19C]; s32 v0, v1, v2; u8 p8DC[0x38]; s32 f914; u8 p918[0x120]; u16 count; u8 pA3A[0x7E]; s16 ang; u8 pABA[0xE];
    u8 fAC8; u8 pAC9[0xB]; s8 fAD4; u8 pAD5[0xD]; s8 fAE2; u8 pAE3[0x36]; u8 slide;
} Car;
extern s32 D_800D6EC0;
extern s32 D_800D6EC4;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
s32 math_reciprocal_fixed(s32);
void math_rotate_vector_inverse(V *, V *, s32);
void math_cross_product(V *, V *, V *);
void math_scale_vector(void *, void *, s32);
void math_divide_vector(V *, V *, s32);
s32 math_dot_product(void *, V3 *);
s32 math_vector_length(V *);
s32 func_80047868(s32, s32);
static inline s16 tilt(s32 x) {
    if (x > 0xFFFF) return 0;
    return math_arccosine(x);
}
static inline s32 gt(s32 a, s32 b) { if (a >= 0) return a > b; return -a > b; }
static inline s32 gt2(s32 a, s32 b) { return a >= 0 ? a > b : -a > b; }
static inline void start(void) {
    D_800DB1CC->slide = 1;
    D_800DB1CC->f914 = 0x10000;
    D_800DB1CC->v0 = math_dot_product(&D_800DB1CC->ax, &D_800DB1CC->vel);
    D_800DB1CC->v1 = math_dot_product(&D_800DB1CC->ay, &D_800DB1CC->vel);
    D_800DB1CC->v2 = math_dot_product(&D_800DB1CC->az, &D_800DB1CC->vel);
}
void car_check_rollover(void) {
    V a, b, c, d;
    s32 i, s, t, r, e, lim, x;
    s32 k = 0;
    u8 on;
    if (D_800DB1CC->fAC8 == 0 && D_800DB1CC->fAD4 == 0) return;
    if (tilt(D_800DB1CC->vel.y) > 0x155 && D_800DB1CC->fAE2 <= 0) {
        a.x = D_800DB1CC->vel.x * 40;
        a.y = D_800DB1CC->vel.y * 40;
        a.z = D_800DB1CC->vel.z * 40;
        math_rotate_vector_inverse(&b, &a, D_800DB1CC->mat);
        math_scale_vector(&a, &D_800DB1CC->up, math_mul_fixed(D_800DB1CC->count << 16, math_mul_fixed(math_reciprocal_fixed(0xC80000), 0x8000)));
        math_rotate_vector_inverse(&c, &a, D_800DB1CC->mat);
        math_cross_product(&d, &c, &b);
        math_scale_vector(&d, &d, D_800DB1CC->f714);
        if (D_800DB1CC->slide == 0) start();
        D_800DB1CC->force.x += d.x;
        D_800DB1CC->force.y += d.y;
        D_800DB1CC->force.z += d.z;
        if (D_800DB1CC->count < 200) D_800DB1CC->count++;
    } else D_800DB1CC->count = 0;
    if (D_800DB1CC->slide != 0) return;
    s = 0;
    for (i = 0; i < 4; i++) s += D_800DB1CC->w[i].a << 16;
    s = math_mul_fixed(s, 0x4000);
    s = math_mul_fixed(s, math_reciprocal_fixed(0x431168));
    math_scale_vector(&a, &D_800DB1CC->vel, math_dot_product(&D_800DB1CC->az, &D_800DB1CC->vel));
    a.x = D_800DB1CC->az.x - a.x;
    a.y = D_800DB1CC->az.y - a.y;
    a.z = D_800DB1CC->az.z - a.z;
    math_divide_vector(&a, &a, math_vector_length(&a));
    t = math_dot_product(&a, &D_800DB1CC->dir);
    if (t >= 0 ? t > s : -t > s) { r = 0;
        for (i = 0; i < 4; i++) r += D_800DB1CC->w[i].b << 16;
        r = math_mul_fixed(r, 0x4000);
        r = math_mul_fixed(r, math_reciprocal_fixed(0x431168));
        if (s != 0) k = math_reciprocal_fixed(r - s);
        r = t > 0 ? t - s : t + s;
        r = math_mul_fixed(r, k);
        if (__builtin_abs(r) > 0x10000) { if (r <= 0) r = -0x10000; else r = 0x10000; }
 } else r = 0;
    s = math_mul_fixed(r, 0x10000);
    e = s - D_800DB1CC->slip; do { lim = math_mul_fixed(0x1999, D_800D6EC0); } while (0);
    if (e >= 0 ? e < lim : -e < lim) D_800DB1CC->slip = s;
    else if (e > 0) D_800DB1CC->slip += lim;
    else D_800DB1CC->slip -= lim;
    lim = math_mul_fixed(0xCCCC, 0x10000);
    x = D_800DB1CC->slip;
    if (x >= 0 ? x > lim : -x > lim) on = 1;
    else on = 0;
    D_800DB1CC->ang = func_80047868(D_800DB1CC->slip >> 4, 0x2000);
    if (on) {
        D_800DB1CC->ang = 0;
        start();
        D_800DB1CC->force.x += math_mul_fixed(math_mul_fixed(t, D_800D6EC4), -0xA0000);
    }
    }
