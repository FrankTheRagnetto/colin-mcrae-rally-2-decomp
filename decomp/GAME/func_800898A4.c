/* car_smooth_rolling_attitude - Softens sudden changes in how a rolling car is tilted, by moving only part of the way from the old tilt to the new one, then squares up the car's three directions. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { s32 m[3][3]; V3 t; } M34;
typedef struct {
    u8 pad0[0x2A4]; V3 pos;            /* 0x2A4 */
    u8 pad2B0[0x6C]; V3 a; V3 b; V3 c; /* 0x31C 0x328 0x334 */
    u8 pad340[0xC]; V3 oldB; V3 oldC;  /* 0x34C 0x358 */
    u8 pad364[0x38C]; M34 *m;          /* 0x6F0 */
    u8 pad6F4[0x1DC]; s32 unk8D0; s32 unk8D4; s32 unk8D8;
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
s32 math_mul_fixed(s32, s32);
s32 math_vector_length(V3 *);
s32 math_dot_product(V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
void math_cross_product(V3 *, V3 *, V3 *);

void car_smooth_rolling_attitude(u8 arg0) {
    V3 d;
    V3 e;
    s32 k, base, lim, n, t;

    if (arg0) {
        base = 0x8000;
        k = 0x8000;
    } else {
        base = 0x1999;
        k = 0x4CCC;
    }
    lim = math_mul_fixed(0xC0000, D_800D6EC0);
    if (__builtin_abs(D_800DB1CC->unk8D4) > 0xFAE1) {
        d.x = D_800DB1CC->b.x - D_800DB1CC->oldB.x;
        d.y = D_800DB1CC->b.y - D_800DB1CC->oldB.y;
        d.z = D_800DB1CC->b.z - D_800DB1CC->oldB.z;
        t = math_vector_length(&d);
        if (t > 0) {
            n = math_mul_fixed(t, lim);
            if (n > 0x10000) n = 0x10000;
            math_scale_vector(&d, &d, math_mul_fixed(n, k) + base);
            D_800DB1CC->b.x = D_800DB1CC->oldB.x + d.x;
            D_800DB1CC->b.y = D_800DB1CC->oldB.y + d.y;
            D_800DB1CC->b.z = D_800DB1CC->oldB.z + d.z;
            math_divide_vector(&D_800DB1CC->b, &D_800DB1CC->b, math_vector_length(&D_800DB1CC->b));
        }
    }
    if (__builtin_abs(D_800DB1CC->unk8D8) >= 0x3334 && __builtin_abs(D_800DB1CC->unk8D0) < 0x1999) {
        d.x = D_800DB1CC->c.x - D_800DB1CC->oldC.x;
        d.y = D_800DB1CC->c.y - D_800DB1CC->oldC.y;
        d.z = D_800DB1CC->c.z - D_800DB1CC->oldC.z;
        math_scale_vector(&e, &D_800DB1CC->b, math_dot_product(&D_800DB1CC->b, &d));
        d.x -= e.x;
        d.y -= e.y;
        d.z -= e.z;
        t = math_vector_length(&d);
        if (t > 0) {
            n = math_mul_fixed(t, lim);
            if (n > 0x10000) n = 0x10000;
            math_scale_vector(&d, &d, math_mul_fixed(n, k) + base - 0x10000);
            D_800DB1CC->c.x += d.x;
            D_800DB1CC->c.y += d.y;
            D_800DB1CC->c.z += d.z;
            math_divide_vector(&D_800DB1CC->c, &D_800DB1CC->c, math_vector_length(&D_800DB1CC->c));
        }
    }
    math_scale_vector(&d, &D_800DB1CC->b, math_dot_product(&D_800DB1CC->b, &D_800DB1CC->c));
    D_800DB1CC->c.x -= d.x;
    D_800DB1CC->c.y -= d.y;
    D_800DB1CC->c.z -= d.z;
    math_divide_vector(&D_800DB1CC->c, &D_800DB1CC->c, math_vector_length(&D_800DB1CC->c));
    math_cross_product(&D_800DB1CC->a, &D_800DB1CC->b, &D_800DB1CC->c);
    math_divide_vector(&D_800DB1CC->a, &D_800DB1CC->a, math_vector_length(&D_800DB1CC->a));
    D_800DB1CC->m->m[0][0] = D_800DB1CC->a.x;
    D_800DB1CC->m->m[1][0] = D_800DB1CC->a.y;
    D_800DB1CC->m->m[2][0] = D_800DB1CC->a.z;
    D_800DB1CC->m->m[0][1] = D_800DB1CC->b.x;
    D_800DB1CC->m->m[1][1] = D_800DB1CC->b.y;
    D_800DB1CC->m->m[2][1] = D_800DB1CC->b.z;
    D_800DB1CC->m->m[0][2] = D_800DB1CC->c.x;
    D_800DB1CC->m->m[1][2] = D_800DB1CC->c.y;
    D_800DB1CC->m->m[2][2] = D_800DB1CC->c.z;
    D_800DB1CC->m->t.x = D_800DB1CC->pos.x;
    D_800DB1CC->m->t.y = D_800DB1CC->pos.y;
    D_800DB1CC->m->t.z = D_800DB1CC->pos.z;
}
