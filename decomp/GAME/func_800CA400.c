/* car_update_surface_grip - Sets each wheel's grip, drag and tipping limits from the ground under it and the tyre fitted, blending towards the second version of that ground as conditions change. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
#define D y3
typedef struct { s32 a, b; } P;
typedef struct { s32 a, b, c, d, e, f, g, h, i; } Wh; //=24
typedef struct { u8 a, b; s32 x4, x8; } Rec; //=C
typedef struct {
    u8 p0[0x60];
    Wh w[8];
    Rec r[4];
    u8 p1[0x694];
    s32 f844[4];
    s32 f854[4];
    u8 p2[0x1B8];
    s32 fA1C;
    s32 fA20;
    u8 p3[0x26];
    s16 surf[8];
    u8 p4[0x6F];
    u8 tyre;
    u8 p5[0x56];
} Car;
extern s32 D_800D7EE8[][9];
extern P D_800D8044[];
extern P D_800D81C4[];
extern s32 D_800D8344[];
extern P D_800D8404[];
extern s32 D_800D8584[];
extern s32 D_800D8644[];
extern s32 D_800D8704[];
extern s32 D_800D87C4[];
extern u8 D_800D8884[][2];
extern u8 D_800D88E4[];
extern u8 D_800D8974[];
extern u8 D_800D89A4[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
#define ABS(v) ((v) < 0 ? -(v) : (v))
#define MIN(a, b) ((a) > (b) ? (b) : (a))
#define LERP(a, b) ((a) + math_mul_fixed((b) - (a), t))

void car_update_surface_grip(Car *car, s32 t) {
    P p, q, r;
    s16 sum = 0, sum2 = 0;
    s32 i, s, n, a, b, g38, g3C, g40, k, x, y, d, x3, y3, k3;
    s32 s2, j;
    s16 n2;
    Wh *w;
    Rec *rec;
    u8 *tab;

    for (i = 7; i >= 0; i--) {
        s = car->surf[i];
        n = D_800D8974[s];
        w = &car->w[i];
        p.a = LERP(D_800D8044[s].a, D_800D8044[n].a);
        p.b = LERP(D_800D8044[s].b, D_800D8044[n].b);
        q.a = LERP(D_800D81C4[s].a, D_800D81C4[n].a);
        q.b = LERP(D_800D81C4[s].b, D_800D81C4[n].b);
        g38 = LERP(D_800D8344[s], D_800D8344[n]);
        g3C = LERP(D_800D8584[s], D_800D8584[n]);
        g40 = LERP(D_800D8644[s], D_800D8644[n]);
        b = LERP(D_800D87C4[s], D_800D87C4[n]);
        r.a = LERP(D_800D8404[s].a, D_800D8404[n].a);
        r.b = LERP(D_800D8404[s].b, D_800D8404[n].b);
        a = LERP(D_800D8704[s], D_800D8704[n]);
        if (i >= 4) {
            w->a = p.a;
            w->b = p.b;
            w->c = q.a;
            w->d = q.b;
        } else {
            if (car->f844[i]) {
                k = car->f844[i];
                if (k > 0x10000) k = 0x10000;
                k = math_mul_fixed(k, r.a);
                w->a = k + p.a;
                w->c = k + q.a;
                w->b = math_div_fixed(math_mul_fixed(p.a, p.b), w->a);
                w->d = math_div_fixed(math_mul_fixed(q.a, q.b), w->c);
            } else {
                w->a = p.a;
                w->c = q.a;
                w->b = p.b;
                w->d = q.b;
            }
            if (car->f854[i]) {
                k = car->f854[i];
                if (k > 0x10000) k = 0x10000;
                k = math_mul_fixed(k, r.b);
                w->b += k;
                w->d += k;
            }
        }
        w->e = a;
        w->f = b;
        w->g = g38;
        w->h = g3C;
        w->i = g40;
    }
    for (i = 3, j = 3; i >= 0; i--) {
        s2 = car->surf[i];
        n2 = D_800D8974[s2];
        rec = &car->r[j];
j--;
        rec->a = D_800D8884[s2][0];
        rec->b = D_800D8884[s2][1];
        x = math_mul_fixed(D_800D7EE8[car->tyre][D_800D89A4[s2]], 0x51E);
do { } while (0);
        y = math_mul_fixed(D_800D7EE8[car->tyre][D_800D89A4[n2]], 0x51E);
        x += math_mul_fixed(y - x, t);
        rec->x4 = x;
        rec->x8 = 0;
        y = D_800D88E4[n2];
        sum += D_800D88E4[s2];
        sum2 += y;
    }
    x3 = sum >> 2;
    x3 <<= 16;
    y3 = (sum2 >> 2) << 16;
    k3 = math_mul_fixed(x3 + math_mul_fixed(y3 - x3, t), 0x28F);
    car->fA20 = k3;
    D = k3 - car->fA1C;
    if (ABS(D) < 0x3334) car->fA1C = k3;
    else if (D > 0) car->fA1C += 0x3333;
    else car->fA1C -= 0x3333;
}
