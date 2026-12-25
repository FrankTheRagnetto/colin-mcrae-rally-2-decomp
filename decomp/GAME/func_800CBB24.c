/* race_score_drivers_for_conditions - Gives each of the 16 drivers a score for the stage: a base value plus their dry and wet skill, weighed by how much of the route is dry or wet. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s8 v, p1, p2, a, b; } Row;
typedef struct { u8 pad[0xA0]; s32 in, out, k0, k1; } Curve;
extern Row *D_800E2B6C;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 trk_get_route_point_count(void);

typedef unsigned int u32;
static inline Row *row1(s32 i) { return &D_800E2B6C[i]; }
static inline Row *row2(s32 i) { Row *t = D_800E2B6C; return t + i; }
static inline Row *row3(s32 i) { Row *t = D_800E2B6C; t += i; return t; }
static inline Row *row4(Row *t, s32 i) { return t + i; }
static inline Row *row5(u32 i) { return D_800E2B6C + i; }
void race_score_drivers_for_conditions(Curve *o, s32 *dst) {
    Row *t;
    s32 total, a0, b0, a1, b1; 
    s32 n; Row *u; s32 i, v, a, b, p, q, r, e, g, h, m;

    total = trk_get_route_point_count() << 16;
    math_mul_fixed(0x20000, total);
    a0 = 0x10000 - o->k0;
    b0 = o->k0;
    a1 = 0x10000 - o->k1;
    b1 = o->k1;
     for (i = 0; i < 16; i++) {
        t = row2(i);
        v = t->v << 16; a = t->a << 16; b = t->b << 16;
         p = math_div_fixed(o->in, total);
        q = math_div_fixed(total - o->out, total);
        r = 0x10000 - (p + q);
        e = math_mul_fixed(p, math_mul_fixed(a0, a)) + math_mul_fixed(p, math_mul_fixed(b0, b));
        g = math_mul_fixed(q, math_mul_fixed(a1, a)) + math_mul_fixed(q, math_mul_fixed(b1, b));
        h = math_div_fixed(a0 + a1, 0x20000);
        m = math_mul_fixed(r, math_mul_fixed(h, a)) + math_mul_fixed(r, math_mul_fixed(0x10000 - h, b));
        dst[i] = v + (e + m + g);
    }
}
