/* menu_draw_map_stage_markers - Draws the box of the chosen stage on the map with a ring that keeps spreading out from it, plus dimmer boxes for the other stages; all fade away as the map zooms in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s32 x, y; } P2;
typedef struct { s32 f0; s16 w, h; u8 p8[0x30]; u8 list[4]; } Scr;
typedef struct { s32 f0, f4; Rect src, dst; s32 f18, f1C, t; u8 p24[0x2C]; } Item;
extern Scr *D_80049A00;
extern Col D_80077D60;
extern Col D_80077D64;
extern s32 D_8007C868;
extern s8 D_8007C91C;
extern s32 D_8007C920;
extern Item D_8007C95C[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void gfx_draw_color_box(u8 *, Rect *, Col *, s32);
void menu_draw_map_box_outline(Rect *, Col *, s32);
#define MUL(c, k) (math_mul_fixed((c) << 16, k) >> 16)
#define FIT(r) (r).x = (r).x * D_80049A00->w / 640; (r).y = (r).y * D_80049A00->h / 480 - 10; \
    (r).w = (r).w * D_80049A00->w / 640; (r).h = (r).h * D_80049A00->h / 480

void menu_draw_map_stage_markers(void) {
    Col a, b, c;
    P2 v;
    Rect r;
    Item *cur, *it;
    s32 k, sx, sy, i, g;

    if (D_8007C91C != -1) {
        cur = &D_8007C95C[D_8007C91C];
        k = 0x10000 - cur->t;
        a = D_80077D64;
        b = D_80077D60;
        c = D_80077D64;
        a.r = MUL(a.r, k);
        a.g = MUL(a.g, k);
        a.b = MUL(a.b, k);
        c.r = MUL(a.r, math_mul_fixed(k, 0x4000));
        c.g = MUL(a.g, math_mul_fixed(k, 0x4000));
        c.b = MUL(a.b, math_mul_fixed(k, 0x4000));
        b.r = MUL(b.r, k);
        b.g = MUL(b.g, k);
        b.b = MUL(b.b, k);
        if (k != 0) {
            sx = math_div_fixed(cur->dst.w << 16, cur->src.w << 16);
            sy = math_div_fixed(cur->dst.h << 16, cur->src.h << 16);
            for (i = 0; i < D_8007C868; i++) {
                if (i != D_8007C91C) {
                    it = &D_8007C95C[i];
                    v.x = (it->src.x - cur->src.x) << 16;
                    v.y = (it->src.y - cur->src.y) << 16;
                    v.x = math_mul_fixed(v.x, sx);
                    v.y = math_mul_fixed(v.y, sy);
                    r.x = cur->dst.x + (v.x >> 16);
                    r.y = cur->dst.y + (v.y >> 16);
                    r.w = math_mul_fixed(it->src.w << 16, sx) >> 16;
                    r.h = math_mul_fixed(it->src.h << 16, sy) >> 16;
                    FIT(r);
                    menu_draw_map_box_outline(&r, &c, 1);
                }
            }
            r.x = cur->dst.x * D_80049A00->w / 640;
            r.y = cur->dst.y * D_80049A00->h / 480 - 10;
            r.w = cur->dst.w * D_80049A00->w / 640;
            r.h = cur->dst.h * D_80049A00->h / 480;
            gfx_draw_color_box(D_80049A00->list, &r, &b, 0);
            menu_draw_map_box_outline(&r, &a, 0);
            r = cur->dst;
            g = math_mul_fixed(D_8007C920, 0x80000) >> 16;
            r.x -= g;
            r.w += g * 2;
            r.y -= g;
            r.h += g * 2;
            FIT(r);
            k = math_mul_fixed(k, 0x10000 - D_8007C920);
            a.r = MUL(D_80077D64.r, k);
            a.g = MUL(D_80077D64.g, k);
            a.b = MUL(D_80077D64.b, k);
            menu_draw_map_box_outline(&r, &a, 0);
        }
    }
}
