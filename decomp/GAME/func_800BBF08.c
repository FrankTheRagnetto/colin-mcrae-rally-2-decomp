/* gfx_fit_car_shadow - Finds the four corners of a car's shadow on the ground: straight under the car when it is upright, or fitted round its whole outline when it is rolling over. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 x, y, z; } V3;
typedef struct { V3 u, v; s32 hw, hh; } Box;
typedef struct { u8 pad0[0xC0]; V3 c[4]; u8 padF0[0x16]; u8 b106; } Shadow;
typedef struct {
    u8 pad0[0x1D8]; V3 size; u8 pad1E4[0x60]; V3 w[8]; V3 pos; u8 pad2B0[0x6C]; V3 m[3]; u8 pad340[0x108]; V3 n;
    u8 pad454[0x43C]; s32 h0, h1, h3, h2; u8 pad8A0[0x6C]; s32 drop; u8 pad910[0x1AA]; s8 bABA, bABB; u8 padABC[0x36]; u8 bAF2; u8 padAF3[0x26]; u8 bB19;
} Car;
extern s32 D_800D72AC[], D_800D72E0[];
extern u8 D_800D7314[][2];
extern V3 D_800E190C;
extern Box D_800E1990;
u8 race_is_head_to_head_stage(void);
u8 race_has_rival_cars(void);
u8 *car_get_model_info(s32);
s32 math_dot_product(V3 *, V3 *);
void math_scale_vector(V3 *, V3 *, s32);
void math_divide_vector(V3 *, V3 *, s32);
s32 math_vector_length(V3 *);
void math_cross_product(V3 *, V3 *, V3 *);
#define ADD(o, a, b) (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z
#define SUB(o, a, b) (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z


void gfx_fit_car_shadow(Car *c, Shadow *s) {
    V3 d, a, b, mid;
    s32 i, k, l, m;
    V3 *n;
    u8 type;

    type = c->bABB;
    if (race_is_head_to_head_stage() || race_has_rival_cars()) {
        if (c->bABA > 0) type = *car_get_model_info(c->bABA);
    }
    D_800E1990.hh = 0;
    D_800E1990.hw = 0;
    if (s->b106 != 0 && c->bB19 == 0) {
        s->c[0] = c->w[0];
        s->c[1] = c->w[1];
        s->c[2] = c->w[3];
        s->c[3] = c->w[2];
        if (c->bAF2) {
            s->c[0].y += c->drop;
            s->c[1].y += c->drop;
            s->c[2].y += c->drop;
            s->c[3].y += c->drop;
        } else {
            s->c[0].y = c->h0;
            s->c[1].y = c->h1;
            s->c[2].y = c->h2;
            s->c[3].y = c->h3;
        }
        if (type != c->bABB) {
            for (i = 0; i < 4; i++) {
                SUB(&d, &s->c[D_800D7314[i][0]], &s->c[D_800D7314[i][1]]);
                math_scale_vector(&d, &d, 0x8000);
                ADD(&mid, &d, &s->c[D_800D7314[i][1]]);
                if (i < 2) math_scale_vector(&d, &d, D_800D72AC[type]);
                else math_scale_vector(&d, &d, D_800D72E0[type]);
                 ADD(&s->c[D_800D7314[i][0]], &mid, &d);
                SUB(&s->c[D_800D7314[i][1]], &mid, &d);
            }
        }
    } else if (c->bAF2 == 0) {
        n = &c->n;
        m = math_dot_product(n, &c->m[0]);
        if ((m < 0 ? -m : m) > 0xFD70) {
            math_scale_vector(&d, n, math_dot_product(n, &c->m[1]));
            SUB(&D_800E1990.u, &c->m[1], &d);
            math_divide_vector(&D_800E1990.u, &D_800E1990.u, math_vector_length(&D_800E1990.u));
            math_cross_product(&D_800E1990.v, &D_800E1990.u, n);
        } else {
            math_scale_vector(&d, n, m);
            SUB(&D_800E1990.u, &c->m[0], &d);
            math_divide_vector(&D_800E1990.u, &D_800E1990.u, math_vector_length(&D_800E1990.u));
            math_cross_product(&D_800E1990.v, &D_800E1990.u, n);
        }
         for (i = 0; i < 8; i++) {
            SUB(&d, &c->w[i], &c->pos);
            k = math_dot_product(&d, &D_800E1990.u);
            l = math_dot_product(&d, &D_800E1990.v);
            if (k > 0 && k > D_800E1990.hw) D_800E1990.hw = k;
            if (l > 0 && l > D_800E1990.hh) D_800E1990.hh = l;
        }
        math_scale_vector(&a, &D_800E1990.u, D_800E1990.hw);
        math_scale_vector(&b, &D_800E1990.v, D_800E1990.hh);
        ADD(&s->c[1], &a, &b);
        SUB(&s->c[0], &a, &b);
        math_scale_vector(&a, &a, -0x10000);
        ADD(&s->c[2], &a, &b);
        SUB(&s->c[3], &a, &b);
        for (i = 0; i < 4; i++) {
            ADD(&s->c[i], &s->c[i], &D_800E190C);
        }
    } else {
        D_800E1990.u = c->m[0];
        D_800E1990.v = c->m[2];
        D_800E1990.hw = c->size.x;
        D_800E1990.hh = c->size.z;
        SUB(&d, &D_800E190C, &c->pos);
        math_scale_vector(&mid, &c->m[1], c->size.y);
        ADD(&d, &d, &mid);
        for (i = 0; i < 4; i++) {
            ADD(&s->c[i], &c->w[i], &d);
         }
        d = s->c[2];
        s->c[2] = s->c[3];
        s->c[3] = d;
    }
}
