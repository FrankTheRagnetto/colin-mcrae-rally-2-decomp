/* ai_set_tyre_grip - Gives a rival car's tyres their grip for the surface under them, counting the tyre type fitted and how far spinning or sliding wheels have dug in. Unlike the player's version it does not blend in a second surface. */
#define X4 d
#define X5 d
#define Y4 g
#define Y5 g
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s32 f0, f4, f8, fC, f10, f14, f18, f1C, f20; } T;
typedef struct { u8 a, b; s32 f4, f8; } W;
typedef struct { s32 a, b; } P;
typedef struct { u8 a, b; } B;
typedef struct { u8 p0[0x60]; T t[4]; u8 pF0[0x90]; W w[4]; u8 p1B0[0x694]; s32 f844[4], f854[4]; u8 p864[0x1B8]; s32 fA1C, fA20; u8 pA24[0x26]; s16 tyre[4]; u8 pA52[0x77]; u8 fAC9; } Car;
extern s32 D_800D7EE8[][9];
extern P D_800D8044[], D_800D81C4[], D_800D8404[];
extern s32 D_800D8344[], D_800D8584[], D_800D8644[], D_800D8704[], D_800D87C4[];
extern B D_800D8884[];
extern u8 D_800D88E4[], D_800D89A4[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void ai_set_tyre_grip(Car *arg0) {
    s32 i, g, x4, x5, y4, y5, d;
    s32 sum = 0;
    s32 t;
    for (i = 3; i >= 0; i -= 2) {
        T *p = &arg0->t[i]; T *q = &arg0->t[i - 1]; t = arg0->tyre[i];
        if (arg0->f844[i]) { X4 = arg0->f844[i]; Y4 = X4;
            if (Y4 > 0x10000) Y4 = 0x10000;
            g = math_mul_fixed(Y4, D_800D8404[t].a);
            p->f0 = g + D_800D8044[t].a;
            p->f8 = g + D_800D81C4[t].a;
            p->f4 = math_div_fixed(math_mul_fixed(D_800D8044[t].a, D_800D8044[t].b), p->f0);
            p->fC = math_div_fixed(math_mul_fixed(D_800D81C4[t].a, D_800D81C4[t].b), p->f8);
        } else {
            p->f0 = D_800D8044[t].a;
            p->f8 = D_800D81C4[t].a;
            p->f4 = D_800D8044[t].b;
            p->fC = D_800D81C4[t].b;
        }
        if (arg0->f854[i]) { X5 = arg0->f854[i]; Y5 = X5;
            if (Y5 > 0x10000) Y5 = 0x10000;
            g = math_mul_fixed(Y5, D_800D8404[t].b);
            p->f4 += g;
            p->fC += g;
        }
        p->f10 = D_800D8704[t];
        p->f14 = D_800D87C4[t];
        p->f18 = D_800D8344[t];
        p->f1C = D_800D8584[t];
        p->f20 = D_800D8644[t];
        q->f8 = p->f8;
        q->fC = p->fC;
        q->f0 = p->f0;
        q->f4 = p->f4;
        q->f10 = p->f10;
        q->f14 = p->f14;
        q->f18 = p->f18;
        q->f1C = p->f1C;
        q->f20 = p->f20;
    }
    for (i = 3; i >= 0; i -= 2) {
        W *p, *q; t = arg0->tyre[i]; p = &arg0->w[i]; q = &arg0->w[i - 1];
        p->a = D_800D8884[t].a;
        p->b = D_800D8884[t].b;
        p->f4 = math_mul_fixed(D_800D7EE8[arg0->fAC9][D_800D89A4[t]], 0x51E);
        p->f8 = 0;
        sum += D_800D88E4[t] * 2;
        q->a = p->a;
        q->b = p->b;
        q->f4 = p->f4;
        q->f8 = p->f8;
    }
    sum >>= 2;
    arg0->fA20 = sum << 16;
    arg0->fA20 = math_mul_fixed(arg0->fA20, 0x28F);
    d = arg0->fA20 - arg0->fA1C;
    if ((d < 0 ? -d : d) < 0x3334) arg0->fA1C = arg0->fA20;
    else arg0->fA1C = d > 0 ? arg0->fA1C + 0x3333 : arg0->fA1C - 0x3333;
}
