/* gfx_draw_sun_glare - Draws the glow around the sun on the screen, fading it in when the sun is visible and out when something covers it; no glow during heavy rain. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 x, y; } Pair;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x0; u16 cur; s16 w, h; } Scr;
typedef struct { u8 pad0[0x78]; u8 *ot[2]; } Disp;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { s32 state; u8 pad4[0x50]; s32 speed; u8 pad58[0x10]; s32 fade; u8 pad6C[0x10]; } O;
extern Scr *D_80049A00;
extern Disp D_80056BB0;
extern Spr *D_800D8DA0;
extern u8 D_800E41D4;
extern O *D_800E422C;
extern Col D_800E4240;
extern Pair D_800E4244;
s32 math_mul_fixed(s32, s32);
void gfx_draw_stretched_picture(Spr *, Rect *, Rect *, Col *, s32, u8 *);
void gfx_copy_sun_pixels(s32, s32);
void gfx_get_sun_screen_position(Pair *);
s32 gfx_is_sun_hidden(void);

void gfx_draw_sun_glare(Scr *arg0, s32 arg1) {
    Rect a, b;
    Pair p;
    s32 pad[4];
    Col c;
    u8 *ot;
    u8 fast;

    if (D_800D8DA0 != 0) {
        a.x = D_800D8DA0->r.x;
        a.y = D_800D8DA0->r.y;
        a.w = D_800D8DA0->r.w;
        a.h = D_800D8DA0->r.h;
        if (D_800E41D4 == 0) {
            gfx_get_sun_screen_position(&p);
            p.x = p.x + arg0->w / 2 - D_80049A00->w / 2;
            p.y = p.y + arg0->h / 2 - D_80049A00->h / 2;
            gfx_copy_sun_pixels(p.x, p.y);
            b.w = math_mul_fixed(math_mul_fixed(D_800E4244.x, 0x8000), D_80049A00->w << 16) >> 16;
            b.h = math_mul_fixed(math_mul_fixed(D_800E4244.y, 0x8000), D_80049A00->h << 16) >> 16;
            ot = D_80056BB0.ot[D_80049A00->cur] + 0xA4;
            fast = D_800E422C[arg1].speed > 0xCCCC && D_800E422C[arg1].state == 1;
            a.x++;
            a.w--;
            if (gfx_is_sun_hidden() != 0) {
                D_800E422C[arg1].fade -= 0x4CCC;
                if (D_800E422C[arg1].fade < 0) D_800E422C[arg1].fade = 0;
            } else {
                D_800E422C[arg1].fade += 0x4CCC;
                if (D_800E422C[arg1].fade > 0x10000) D_800E422C[arg1].fade = 0x10000;
            }
            if (D_800E422C[arg1].fade != 0 && !fast) {
                if (D_800E422C[arg1].fade == 0x10000) {
                    c = D_800E4240;
                } else {
                    c.r = math_mul_fixed(D_800E422C[arg1].fade, D_800E4240.r << 16) >> 16;
                    c.g = math_mul_fixed(D_800E422C[arg1].fade, D_800E4240.g << 16) >> 16;
                    c.b = math_mul_fixed(D_800E422C[arg1].fade, D_800E4240.b << 16) >> 16;
                    c.a = 1;
                }
                b.x = p.x - b.w;
                b.y = p.y - b.h + 1;
                gfx_draw_stretched_picture(D_800D8DA0, &a, &b, &c, 0, ot);
                b.x = p.x;
                gfx_draw_stretched_picture(D_800D8DA0, &a, &b, &c, 1, ot);
                b.y = p.y;
                gfx_draw_stretched_picture(D_800D8DA0, &a, &b, &c, 3, ot);
                b.x = p.x - b.w;
                gfx_draw_stretched_picture(D_800D8DA0, &a, &b, &c, 2, ot);
            }
        }
    }
}
