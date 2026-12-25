/* hud_draw_rev_needle - Draws the needle of the rev counter as a thin pointed shape turned to a given angle, sized to fit the screen. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 x, y; } P2;
typedef struct { u8 r, g, b, cd; } Col;
typedef struct { s32 unk0; s16 w, h; } Scr;
extern s16 D_80013140[];
extern Scr *D_80049A00;
extern s32 D_800E2468;
s32 math_mul_fixed(s32, s32);
void gfx_draw_screen_triangle(P2 *, P2 *, P2 *, Col *);
#define SIN(a) (D_80013140[(a) & 0xFFF] * 4)
#define COS(a) (D_80013140[((a) + 0x400) & 0xFFF] * 4)

void hud_draw_rev_needle(P2 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, Col *arg7) {
    P2 pos, a, b, c, d, e, v1, v2, v3, v4, v5;
    Col c1, c2, c3;
    s32 w, h;

    c1.r = 0xF6;
    c1.g = 0xF6;
    c1.b = 0xF6;
    c1.cd = arg7->cd;
    c2.r = 0xFA;
    c2.g = 0xFA;
    c2.b = 0xFA;
    c2.cd = arg7->cd;
    c3.r = 0xF6;
    c3.g = 0xF6;
    c3.b = 0xF6;
    c3.cd = arg7->cd;
    w = D_80049A00->w << 16;
    h = D_80049A00->h << 16;
    pos.x = math_mul_fixed(arg0->x, w);
    pos.y = math_mul_fixed(arg0->y, h);
    v1.x = math_mul_fixed(arg1, SIN(arg6));
    v1.y = math_mul_fixed(arg1, COS(arg6));
    v1.x = math_mul_fixed(v1.x, w);
    v1.y = math_mul_fixed(v1.y, h);
    v1.y = math_mul_fixed(v1.y, D_800E2468);
    v2.x = math_mul_fixed(arg2, SIN(arg6));
    v2.y = math_mul_fixed(arg2, COS(arg6));
    v2.x = math_mul_fixed(v2.x, w);
    v2.y = math_mul_fixed(v2.y, h);
    v2.y = math_mul_fixed(v2.y, D_800E2468);
    v3.x = -math_mul_fixed(arg5, COS(arg6));
    v3.y = math_mul_fixed(arg5, SIN(arg6));
    v3.x = math_mul_fixed(v3.x, w);
    v3.y = math_mul_fixed(v3.y, h);
    v3.y = math_mul_fixed(v3.y, D_800E2468);
    v5.x = -math_mul_fixed(arg4, COS(arg6));
    v5.y = math_mul_fixed(arg4, SIN(arg6));
    v5.x = math_mul_fixed(v5.x, w);
    v5.y = math_mul_fixed(v5.y, h);
    v5.y = math_mul_fixed(v5.y, D_800E2468);
    v4.x = -math_mul_fixed(arg3, COS(arg6));
    v4.y = math_mul_fixed(arg3, SIN(arg6));
    v4.x = math_mul_fixed(v4.x, w);
    v4.y = math_mul_fixed(v4.y, h);
    v4.y = math_mul_fixed(v4.y, D_800E2468);
    a.x = pos.x + v4.x + v1.x;
    a.y = pos.y + v4.y + v1.y;
    b.x = pos.x + v4.x - v1.x;
    b.y = pos.y + v4.y - v1.y;
    c.x = pos.x + v5.x + v2.x;
    c.y = pos.y + v5.y + v2.y;
    d.x = pos.x + v5.x - v2.x;
    d.y = pos.y + v5.y - v2.y;
    e.x = pos.x + v3.x;
    e.y = pos.y + v3.y;
    gfx_draw_screen_triangle(&a, &c, &e, &c1);
    gfx_draw_screen_triangle(&a, &e, &b, &c2);
    gfx_draw_screen_triangle(&d, &b, &e, &c3);
}
