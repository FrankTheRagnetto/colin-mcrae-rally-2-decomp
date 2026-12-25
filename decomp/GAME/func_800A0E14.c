/* math_rotate_axes - Turns an object, such as a car, wheel or flying part, by three small angles about its own axes and keeps its shape true. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s32 x, y, z; } V3;
typedef struct { s16 x, y, z, w; } SV;
typedef struct { s32 m[3][3]; s32 t[3]; } MX;
typedef struct { V3 r[3]; } M3;
extern s16 D_80013140[];
s32 math_mul_fixed(s32, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_vector_length(V3 *);
#define MUL math_mul_fixed
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define ROT(A, ang) \
    sn = SIN(-(ang)); \
    cs = SIN(-(ang) + 0x400); \
    ic = 0x10000 - cs; \
    xx = MUL(A.x, A.x); \
    yy = MUL(A.y, A.y); \
    zz = MUL(A.z, A.z); \
    xs = MUL(A.x, sn); \
    ys = MUL(A.y, sn); \
    zs = MUL(A.z, sn); \
    xy = MUL(MUL(A.x, A.y), ic); \
    xz = MUL(MUL(A.x, A.z), ic); \
    yz = MUL(MUL(A.z, A.y), ic); \
    m.m[0][0] = xx + MUL(cs, 0x10000 - xx); \
    m.m[1][0] = xy - zs; \
    m.m[2][0] = xz + ys; \
    m.m[0][1] = xy + zs; \
    m.m[1][1] = yy + MUL(cs, 0x10000 - yy); \
    m.m[2][1] = yz - xs; \
    m.m[0][2] = xz - ys; \
    m.m[1][2] = yz + xs; \
    m.m[2][2] = zz + MUL(cs, 0x10000 - zz); \
    m.t[0] = 0; m.t[1] = 0; m.t[2] = 0;
#define APPLY(V) \
    v.x = MUL(m.m[0][0], V.x) + MUL(m.m[0][1], V.y) + MUL(m.m[0][2], V.z); \
    v.y = MUL(m.m[1][0], V.x) + MUL(m.m[1][1], V.y) + MUL(m.m[1][2], V.z); \
    v.z = MUL(m.m[2][0], V.x) + MUL(m.m[2][1], V.y) + MUL(m.m[2][2], V.z); \
    math_divide_vector(&V, &v, math_vector_length(&v));

void math_rotate_axes(M3 *o, SV *a) {
    MX m;
    V3 v;
    s32 sn, cs, ic, xx, yy, zz, xs, ys, zs, xy, xz, yz;

    if (a->y) {
        ROT(o->r[1], a->y)
        APPLY(o->r[0])
        APPLY(o->r[2])
    }
    if (a->z) {
        ROT(o->r[2], a->z)
        APPLY(o->r[0])
        APPLY(o->r[1])
    }
    if (a->x) {
        ROT(o->r[0], a->x)
        APPLY(o->r[1])
        APPLY(o->r[2])
    }
}
