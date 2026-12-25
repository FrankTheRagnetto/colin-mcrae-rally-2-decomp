/* car_apply_hit - Gives a car the push and the spin of a crash; a hard enough hit sends it tumbling. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
s32 math_mul_fixed(s32, s32);
typedef struct { s32 m[3][3]; } M3; //=24
typedef struct {
    u8 p0[0x1D8];
    V3 box;
    u8 p1[0xC0];
    V3 pos;
    u8 p2[0x114];
    V3 vel;
    u8 p3[0x1BC];
    V3 spin;
    V3 hit;
    u8 p4[0x14C];
    M3 *m;
    u8 p5[0x220];
    s32 f914;
    u8 p6[0x1DA];
    u8 fAF2;
    u8 p7[0x26];
    u8 fB19;
    u8 fB1A;
    u8 p8[0x5];
} Car;
extern s32 D_800D6EC4;
extern Car *D_800DA5B8;
extern V3 D_800DA60C;
extern V3 D_800DA62C;
void math_rotate_vector_inverse(V3 *, V3 *, M3 *);
void math_cross_product(V3 *, V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_dot_product(V3 *, V3 *);
s32 math_vector_length(V3 *);
u8 race_is_cheat_on(s32);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define CLIP(c) if (D_800DA5B8->box.c < (D_800DA5B8->hit.c < 0 ? -D_800DA5B8->hit.c : D_800DA5B8->hit.c)) { \
        if (D_800DA5B8->hit.c < 0) D_800DA5B8->hit.c = -D_800DA5B8->box.c; else D_800DA5B8->hit.c = D_800DA5B8->box.c; }
#define LIM(v) if (ABS(v) > 0x80000) { if (v > 0) v = 0x80000; else v = -0x80000; }

void car_apply_hit(V3 *imp, V3 *pt, u8 wall) {
    V3 v, loc, d, l, tq;
    s32 n;
    u8 kind = 0;

    if (!wall) {
        d.x = D_800DA60C.x - D_800DA5B8->pos.x;
        d.y = D_800DA60C.y - D_800DA5B8->pos.y;
        d.z = D_800DA60C.z - D_800DA5B8->pos.z;
        if (math_dot_product(&d, &D_800DA62C) > 0) math_scale_vector(&d, &D_800DA62C, 0x20000);
        else math_scale_vector(&d, &D_800DA62C, -0x20000);
        math_rotate_vector_inverse(&D_800DA5B8->hit, &d, D_800DA5B8->m);
    } else {
        d.x = pt->x - D_800DA5B8->pos.x;
        d.y = pt->y - D_800DA5B8->pos.y;
        d.z = pt->z - D_800DA5B8->pos.z;
        math_rotate_vector_inverse(&D_800DA5B8->hit, &d, D_800DA5B8->m);
    }
    CLIP(x)
    CLIP(y)
    CLIP(z)
    D_800DA5B8->vel.x += imp->x;
    D_800DA5B8->vel.y += imp->y;
    D_800DA5B8->vel.z += imp->z;
    if (race_is_cheat_on(4)) {
        D_800DA5B8->vel.x += imp->x;
        D_800DA5B8->vel.y += imp->y;
        D_800DA5B8->vel.z += imp->z;
    }
    if (!D_800DA5B8->fB19) {
        n = math_vector_length(imp);
        if (!D_800DA5B8->fAF2) {
            if (n > 0x13333) kind = 1;
            else if (n > 0xE666) kind = 2;
        }
        math_scale_vector(&v, imp, 0x28000);
        n = math_mul_fixed(n, 0x28000);
        if (n > 0x34CCC) {
            math_divide_vector(&v, &v, n);
            math_scale_vector(&v, &v, 0x34CCC);
        }
        math_rotate_vector_inverse(&loc, &v, D_800DA5B8->m);
        d = *pt;
        if (kind == 1) {
            d.y -= 0x40000;
            d.x -= D_800DA5B8->pos.x;
            d.y -= D_800DA5B8->pos.y;
            d.z -= D_800DA5B8->pos.z;
            math_rotate_vector_inverse(&l, &d, D_800DA5B8->m);
            math_cross_product(&tq, &loc, &l);
            math_scale_vector(&tq, &tq, 0x40000);
            D_800DA5B8->vel.y += 0x4000;
        } else {
            if (kind == 2) d.y -= 0x40000;
            d.x -= D_800DA5B8->pos.x;
            d.y -= D_800DA5B8->pos.y;
            d.z -= D_800DA5B8->pos.z;
            math_rotate_vector_inverse(&l, &d, D_800DA5B8->m);
            math_cross_product(&tq, &loc, &l);
        }
        if (kind == 1 || kind == 2) {
            D_800DA5B8->fB19 = 1;
            D_800DA5B8->f914 = 0x10000;
            D_800DA5B8->fB1A = 1;
        }
        LIM(tq.x)
        LIM(tq.y)
        LIM(tq.z)
        math_scale_vector(&tq, &tq, D_800D6EC4);
        D_800DA5B8->spin.x += tq.x;
        D_800DA5B8->spin.y += tq.y;
        D_800DA5B8->spin.z += tq.z;
    }
}
