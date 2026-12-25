/* ai_settle_car_on_ground - Keeps a rival car on the road with a single ground check under its middle: finds the ground height and slope, lines the car up with it, lifts it out if it sinks, or lets it fall and tip when airborne. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } Vec;
typedef struct { s32 m[3][3]; Vec t; } Frame;
typedef struct {
    u8 p0[0x1D8];
    Vec v1D8;
    u8 p1E4[0xC0];
    Vec v2A4;
    u8 p2B0[0x6C];
    Vec v31C;
    Vec v328;
    Vec v334;
    u8 p340[0x84];
    Vec v3C4;
    u8 p3D0[0xC];
    Vec v3DC;
    u8 p3E8[0x60];
    Vec v448;
    Vec v454;
    Vec a460[8];
    Vec a4C0[8];
    Vec v520;
    u8 p52C[0x138];
    Vec v664;
    u8 p670[0x80];
    Frame *f6F0;
    u8 p6F4[0x1C];
    s32 f710;
    u8 p714[0x18];
    s32 f72C;
    u8 p730[0x160];
    s32 a890[4];
    u8 p8A0[0x10];
    s32 f8B0;
    u8 p8B4[0x58];
    s32 f90C;
    u8 p910[0x114];
    s32 fA24;
    u8 pA28[0x12];
    s16 aA3A[4];
    u8 pA42[0x8];
    s16 aA4A[4];
    u8 pA52[0x7A];
    s8 aACC[14];
    u8 pADA[0x1C];
    u8 fAF6;
    u8 pAF7[0x11];
    u8 fB08;
    u8 pB09[0xE];
    u8 fB17;
} Car;
extern s32 D_800D6EC0;
extern Car *D_800DB1CC;
extern s32 D_800DB208;
s32 trk_get_ground_at_point(Vec *, Vec *, s16 *, s16 *, s16 *, s32);
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_dot_product(Vec *, Vec *);
void math_scale_vector(Vec *, Vec *, s32);
s32 math_vector_length(Vec *);
void math_divide_vector(Vec *, Vec *, s32);
void math_cross_product(Vec *, Vec *, Vec *);
void math_rotate_vector_inverse(Vec *, Vec *, Frame *);
void math_rotate_vector(Vec *, Vec *, Frame *);

#define SET(v, a, b, c) ((v)->x = (a), (v)->y = (b), (v)->z = (c))

void ai_settle_car_on_ground(void) {
    Vec a, b, c, d, e, f, g, h, o, j, k;
    s16 buf[4];
    s32 i, dist, up, lim;

    D_800DB1CC->a890[0] = trk_get_ground_at_point(&D_800DB1CC->v2A4, &e, D_800DB1CC->aA3A, D_800DB1CC->aA4A, buf, D_800DB1CC->a890[0]);
    if (D_800DB1CC->fB08) {
        D_800DB1CC->a890[0] += D_800DB1CC->f8B0;
        e = D_800DB1CC->v520;
        D_800DB1CC->aA4A[0] = 0x2F;
    }
    if (D_800DB1CC->aA4A[0] == 0xF && D_800DB1CC->fA24 == 0 && D_800DB1CC->fB17 == 0) {
        D_800DB1CC->fA24 = 0x190000;
    }
    o = D_800DB1CC->v448;
    h.x = e.x - D_800DB1CC->v448.x;
    h.y = e.y - D_800DB1CC->v448.y;
    h.z = e.z - D_800DB1CC->v448.z;
    { s32 t = math_mul_fixed(0x8000, D_800D6EC0);
    if (t > 0x8000) t = 0x8000;
    math_scale_vector(&d, &h, t); }
    h.x -= d.x;
    h.y -= d.y;
    h.z -= d.z;
    e.x = D_800DB1CC->v448.x + h.x;
    e.y = D_800DB1CC->v448.y + h.y;
    e.z = D_800DB1CC->v448.z + h.z;
    math_divide_vector(&D_800DB1CC->v448, &e, math_vector_length(&e));
    dist = math_dot_product(&D_800DB1CC->v448, &D_800DB1CC->v3C4);
    lim = math_mul_fixed(D_800DB1CC->f72C, 0x8000);
    if (lim > 0x10000) lim = 0x10000;
    lim = math_mul_fixed(0x10000 - lim, 0x1999);
    if (D_800DB1CC->fAF6) {
        if (lim >= dist) {
            D_800DB1CC->v328 = D_800DB1CC->v448;
            math_scale_vector(&a, &D_800DB1CC->v328, math_dot_product(&D_800DB1CC->v328, &D_800DB1CC->v31C));
    a.x = D_800DB1CC->v31C.x - a.x;
    a.y = D_800DB1CC->v31C.y - a.y;
    a.z = D_800DB1CC->v31C.z - a.z;
            math_divide_vector(&D_800DB1CC->v31C, &a, math_vector_length(&a));
            math_cross_product(&a, &D_800DB1CC->v31C, &D_800DB1CC->v328);
            math_divide_vector(&D_800DB1CC->v334, &a, math_vector_length(&a));
        } else {
            D_800DB1CC->v448 = o;
        }
    }
    D_800DB1CC->f6F0->m[0][0] = D_800DB1CC->v31C.x;
    D_800DB1CC->f6F0->m[1][0] = D_800DB1CC->v31C.y;
    D_800DB1CC->f6F0->m[2][0] = D_800DB1CC->v31C.z;
    D_800DB1CC->f6F0->m[0][1] = D_800DB1CC->v328.x;
    D_800DB1CC->f6F0->m[1][1] = D_800DB1CC->v328.y;
    D_800DB1CC->f6F0->m[2][1] = D_800DB1CC->v328.z;
    D_800DB1CC->f6F0->m[0][2] = D_800DB1CC->v334.x;
    D_800DB1CC->f6F0->m[1][2] = D_800DB1CC->v334.y;
    D_800DB1CC->f6F0->m[2][2] = D_800DB1CC->v334.z;
    D_800DB1CC->f6F0->t.x = D_800DB1CC->v2A4.x;
    D_800DB1CC->f6F0->t.y = D_800DB1CC->v2A4.y;
    D_800DB1CC->f6F0->t.z = D_800DB1CC->v2A4.z;
    a.x = -D_800DB1CC->v448.x;
    a.y = -D_800DB1CC->v448.y;
    a.z = -D_800DB1CC->v448.z;
    math_rotate_vector_inverse(&b, &a, D_800DB1CC->f6F0);
    a.x = D_800DB1CC->v1D8.x;
    a.y = -D_800DB1CC->v1D8.y;
    a.z = D_800DB1CC->v1D8.z;
    if (b.y >= 0) a.y = D_800DB1CC->v1D8.y;
    if (b.x < 0) a.x = -D_800DB1CC->v1D8.x;
    if (b.z < 0) a.z = -D_800DB1CC->v1D8.z;
    math_rotate_vector(&g, &a, D_800DB1CC->f6F0);
    g.x += D_800DB1CC->v2A4.x;
    g.y += D_800DB1CC->v2A4.y;
    g.z += D_800DB1CC->v2A4.z;
    c = D_800DB1CC->v2A4;
    c.y = D_800DB1CC->a890[0];
    f.x = c.x - g.x;
    f.y = c.y - g.y;
    f.z = c.z - g.z;
    up = math_div_fixed(math_dot_product(&f, &D_800DB1CC->v448), D_800DB1CC->v448.y);
    for (i = 0; i < 8; i++) {
        SET(&D_800DB1CC->a460[i], 0, 0x10000, 0);
        *(&D_800DB1CC->a4C0[i]) = *(&D_800DB1CC->a460[i]);
    }
    D_800DB1CC->v454 = D_800DB1CC->v448;
    for (i = 1; i < 4; i++) {
        D_800DB1CC->a890[i] = D_800DB1CC->a890[0];
        D_800DB1CC->aA4A[i] = D_800DB1CC->aA4A[0];
    }
    D_800DB1CC->aACC[9] = 0;
    D_800DB1CC->aACC[8] = 4;
    D_800DB1CC->aACC[10] = 0;
    D_800DB1CC->aACC[11] = 1;
    D_800DB1CC->aACC[12] = 2;
    D_800DB1CC->aACC[13] = 3;
    D_800DB1CC->aACC[0] = 0;
    D_800DB1CC->aACC[1] = 0;
    D_800DB1CC->aACC[2] = 0;
    D_800DB1CC->aACC[3] = 0;
    D_800DB1CC->aACC[4] = 1;
    D_800DB1CC->aACC[5] = 1;
    D_800DB1CC->aACC[6] = 1;
    D_800DB1CC->aACC[7] = 1;
    if (up > 0) {
        D_800DB1CC->v2A4.y += up;
    D_800DB1CC->f6F0->t.x = D_800DB1CC->v2A4.x;
    D_800DB1CC->f6F0->t.y = D_800DB1CC->v2A4.y;
    D_800DB1CC->f6F0->t.z = D_800DB1CC->v2A4.z;
    }
    if (up >= -0x1999) {
        if (up < 0) {
            D_800DB1CC->f90C = up;
        } else {
            D_800DB1CC->f90C = 0;
        }
        math_mul_fixed(0x1EB8, D_800D6EC0);
        if (dist < 0) {
            math_scale_vector(&a, &D_800DB1CC->v448, dist);
    D_800DB1CC->v3C4.x -= a.x;
    D_800DB1CC->v3C4.y -= a.y;
    D_800DB1CC->v3C4.z -= a.z;
        }
        D_800DB1CC->v664.x = 0;
        D_800DB1CC->v664.y = 0;
        D_800DB1CC->v664.z = 0;
        D_800DB1CC->v3DC.z = 0;
        D_800DB1CC->v3DC.x = 0;
    } else {
        D_800DB1CC->f90C = -0x1999;
        D_800DB1CC->v664.x = 0;
        D_800DB1CC->v664.y = -math_mul_fixed(D_800DB1CC->f710, math_mul_fixed(0x8000, D_800DB208));
        D_800DB1CC->v664.z = 0;
    }
    if (up >= -0xCCCC) {
        D_800DB1CC->fAF6 = 1;
        return;
    }
    if (D_800DB1CC->fAF6) {
        math_rotate_vector_inverse(&j, &h, D_800DB1CC->f6F0);
        j.y = 0;
        { s32 t = math_vector_length(&j);
        if (t > 0x2710) {
            math_scale_vector(&j, &j, math_div_fixed(0x2710, t));
        } }
        { s32 t = -math_mul_fixed(D_800DB1CC->v1D8.y, math_mul_fixed(0x4CCC, D_800D6EC0));
        k.x = -math_mul_fixed(j.z, t);
        k.y = 0;
        k.z = math_mul_fixed(j.x, t); }
    D_800DB1CC->v3DC.x += k.x;
    D_800DB1CC->v3DC.y += k.y;
    D_800DB1CC->v3DC.z += k.z;
    }
    D_800DB1CC->fAF6 = 0;
}
