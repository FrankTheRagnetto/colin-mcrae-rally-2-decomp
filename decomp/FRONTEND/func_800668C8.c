/* menu_draw_waving_flag - Draws a country flag made of 18 by 12 small coloured tiles that ripple and change brightness like cloth in the wind. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 x, y; } Pair;
typedef struct { s32 x, y, z; } V;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad0[4]; s16 w, h; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
extern s16 D_80013140[];
extern Scr *D_80049A00;
extern Col D_8005B130;
extern Col D_80090EFC[];
extern u16 D_800987D8, D_800987DA;
#define A0 D_800987D8
#define A1 D_800987DA
extern Rect D_8009AA90;
extern Spr *D_8009AE70;
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
s32 math_vector_length(V *);
void sys_fill_memory(void *, s32, s32);
void gfx_draw_solid_picture(Spr *, Rect *, Rect *, Col *);
u32 sys_get_clock_hundredths(void);

static inline s32 sn(s32 a) { return D_80013140[a & 0xFFF] * 4; }
static inline s32 frac(s32 v, s32 k) { return math_div_fixed(v % k, k); }
static inline s32 wave(V *d, s32 x, s32 y, Pair *p, s32 a, s32 k) {
    d->x = x - p->x; d->y = y - p->y; d->z = 0;
    return D_80013140[(a + math_div_fixed(math_vector_length(d) % k, k)) & 0xFFF] * 4;
}
static inline s32 wave2(V *d, s32 x, s32 y, s32 px, s32 py, s32 a, s32 k) {
    d->x = x - px; d->y = y - py; d->z = 0;
    return D_80013140[(a + math_div_fixed(math_vector_length(d) % k, k)) & 0xFFF] * 4;
}

static inline void scale(Col *c, s32 k) {
    c->r = math_mul_fixed(c->r << 16, k) >> 16;
    c->g = math_mul_fixed(c->g << 16, k) >> 16;
    c->b = math_mul_fixed(c->b << 16, k) >> 16;
}
static inline void shade2(Col *c, s32 k) {
    c->r = math_mul_fixed(c->r << 16, k / 4 + 0xC000) >> 16;
    c->g = math_mul_fixed(c->g << 16, k / 4 + 0xC000) >> 16;
    c->b = math_mul_fixed(c->b << 16, k / 4 + 0xC000) >> 16;
}
static inline void shade(Col *c, s32 k) {
    k = k / 4 + 0xC000;
    c->r = math_mul_fixed(c->r << 16, k) >> 16;
    c->g = math_mul_fixed(c->g << 16, k) >> 16;
    c->b = math_mul_fixed(c->b << 16, k) >> 16;
}

static inline void bend(Rect *r, s32 k) { r->x -= math_mul_fixed(0x30000, k) >> 16; r->y -= math_mul_fixed(0x30000, k) >> 16; }
static inline void shade3(Col *c, s32 k) {
    c->r = math_mul_fixed(c->r << 16, k) >> 16; c->g = math_mul_fixed(c->g << 16, k) >> 16; c->b = math_mul_fixed(c->b << 16, k) >> 16;
}

void menu_draw_waving_flag(s32 arg0, s32 arg1, s8 *arg2) {
    Pair o;
    Col c;
    Pair q;
    V d;
    
    s32 i, j, x, y, v, t, w;

    sys_fill_memory(&o, 0, 8);
    c = D_8005B130;
    q.x = D_80049A00->w;
    q.y = 0;
    A0 = ~sys_get_clock_hundredths() * 0x6000 / 360;
    A1 = ~sys_get_clock_hundredths() * 0x3000 / 360;
    D_8009AA90.w = D_8009AE70->r.w;
    D_8009AA90.h = D_8009AE70->r.h;
    for (i = 0; i < 18; i++) {
        for (j = 0; j < 12; j++) {
            D_8009AA90.x = arg0 + i * (D_80049A00->w * 18 / 640);
            D_8009AA90.y = arg1 + j * (D_80049A00->h * 18 / 480);
            x = math_div_fixed(D_8009AA90.x << 16, D_80049A00->w << 16);
            y = math_div_fixed(D_8009AA90.y << 16, D_80049A00->w << 16);
            v = wave(&d, x, y, &o, A0, 0x20000); v += wave(&d, x, y, &q, A1, 0x140000);
            v /= 2; bend(&D_8009AA90, v); w = v;
            c = D_80090EFC[arg2[j * 18 + i]];
            #define K v / 4 + 0xC000
            c.r = math_mul_fixed(c.r << 16, K) >> 16; c.g = math_mul_fixed(c.g << 16, K) >> 16; c.b = math_mul_fixed(c.b << 16, K) >> 16;
            gfx_draw_solid_picture(D_8009AE70, &D_8009AE70->r, &D_8009AA90, &c);
        }
    }
}
