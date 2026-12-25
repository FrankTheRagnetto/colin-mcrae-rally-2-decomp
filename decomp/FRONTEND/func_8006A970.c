/* menu_draw_player_figure - Draws one small figure made of 7 by 15 grey tiles with a wave of light running across it, used to show the number of players. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 r, g, b, cd; } C;
typedef struct { s32 x, y, z; } V3;
typedef struct { u16 a, b; s16 w, h; } Mode;
typedef struct { u8 p[0x1C]; R r; } Spr;
extern s16 D_80013140[];
extern Mode *D_80049A00;
extern C D_8005B130;
extern s8 D_80090F3C[][7];
extern R D_8009AA90;
extern Spr *D_8009ACF4;
void sys_fill_memory(void *, s32, s32);
s32 math_mul_fixed(s32, s32);
s32 gfx_draw_solid_picture(Spr *, R *, R *, C *);
static inline s32 sn(s32 a) { return D_80013140[a & 0xFFF] * 4; }
static inline s32 phase(s32 d, s32 span) { return math_div_fixed(d % span, span); }
static inline s32 dist(s32 *m, s32 x, s32 y) { V3 v; v.x = x - m[0]; v.y = y - m[1]; v.z = 0; return math_vector_length(&v); }
static inline s32 wave(s32 *m, s32 x, s32 y, s32 a, s32 k) { V3 v; v.x = x - m[0]; v.y = y - m[1]; v.z = 0; return D_80013140[(a + math_div_fixed(math_vector_length(&v) % k, k)) & 0xFFF] * 4; }
static inline s32 wave2(s32 *m, s32 x, s32 y, s32 a, s32 k) { V3 v; v.x = x - m[0]; v.y = y - m[1]; v.z = 0; return sn(a + math_div_fixed(math_vector_length(&v) % k, k)); }
static inline s32 wave3(s32 *m, s32 x, s32 y, s32 a, s32 k) { s32 d = dist(m, x, y); return D_80013140[(a + math_div_fixed(d % k, k)) & 0xFFF] * 4; }
static inline s32 wave4(s32 x, s32 y, s32 *m, s32 a, s32 k) { return sn(a + phase(dist(m, x, y), k)); }
static inline s32 wave5(s32 *m, s32 x, s32 y, s32 a, s32 k) { V3 v; v.x = x - m[0]; v.y = y - m[1]; v.z = 0; a += math_div_fixed(math_vector_length(&v) % k, k); return D_80013140[a & 0xFFF] * 4; }
static inline s32 sn2(s16 a) { return D_80013140[a & 0xFFF] * 4; }
static inline s32 sn3(u16 a, s32 b) { return D_80013140[(a + b) & 0xFFF] * 4; }
static inline s32 dist2(s32 x, s32 y, s32 *m) { V3 v; v.x = x - m[0]; v.y = y - m[1]; v.z = 0; return math_vector_length(&v); }
static inline s32 dist3(V3 *v, s32 *m, s32 x, s32 y) { v->x = x - m[0]; v->y = y - m[1]; v->z = 0; return math_vector_length(v); }
static inline s32 dist4(s32 *m, s32 x, s32 y) { V3 v; v.x = x - *m++; v.y = y - *m; v.z = 0; return math_vector_length(&v); }
static inline s32 sn4(s16 a) { return D_80013140[a & 0xFFF] << 2; }
static inline s32 sx(s32 v) { return D_80049A00->w * v / 640; }
static inline s32 sy(s32 v) { return D_80049A00->h * v / 480; }
static inline void grey(C *c, s32 g) { c->r = g; c->g = g; c->b = g; }
static inline s32 sx2(s32 v) { return v * D_80049A00->w / 640; }
static inline s32 sy2(s32 v) { return v * D_80049A00->h / 480; }
static inline s32 sy3(s32 v) { s32 h = D_80049A00->h; return h * v / 480; }
static inline s32 sy4(s32 v) { s32 h = D_80049A00->h * v; return h / 480; }
static inline s32 sy5(s32 v) { s32 h = D_80049A00->h * v; h /= 480; return h; }
#define SX(v) (D_80049A00->w * v / 640)
#define SY(v) (D_80049A00->h * v / 480)
void menu_draw_player_figure(s32 arg0, s32 arg1, u16 arg2) {
    s32 mid[2];
    C c;
    s32 i, j, x, y, g, k; s32 *m; s32 mx; s16 *sq = D_80013140; V3 v; s8 (*tab)[7]; s8 *p;
    sys_fill_memory(mid, 0, 8);
    c = D_8005B130;
    D_8009AA90.w = D_8009ACF4->r.w;
    D_8009AA90.h = D_8009ACF4->r.h;
    mid[0] = 0; mid[1] = 0; D_8009AA90.x = arg0;
    tab = D_80090F3C; p = (s8 *)D_80090F3C;
    
    for (i = 0; i < 7; i++) {
        x = ((arg0 + i * SX(18)) << 16) / D_80049A00->w;
        D_8009AA90.y = arg1;
        for (j = 0; j < 15; j++) {
            if (p[j * 7 + i] != 0) {
                y = ((arg1 + j * SY(18)) << 16) / D_80049A00->w;
                k = 0x140000;
                g = phase(dist3(&v, mid, x, y), k); g = sn2(arg2 + g);
                c.b = c.g = c.r = math_mul_fixed(0xFF0000, g / 4 + 0xC000) >> 16;
                gfx_draw_solid_picture(D_8009ACF4, NULL, &D_8009AA90, &c);
            }
            D_8009AA90.y += SY(8);
        }
        D_8009AA90.x += SX(8);
    }
}
