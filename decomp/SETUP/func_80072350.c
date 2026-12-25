/* menu_draw_overview_map - Draws the map of the whole area in its window, enlarging the part around the chosen stage in step with the zoom. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct { s32 p0; s16 w, h; } Scr;
typedef struct { Spr *spr; Rect scr, uv, src; } Win;
typedef struct { s32 row, x4; Rect r, cur; s32 x18[6]; s32 u0, u1, v0, v1, x40[4]; } Item;
extern Scr *D_80049A00;
extern u8 D_80077D58[];
extern s8 D_8007C91C;
extern Win D_8007C928;
extern Item D_8007C95C[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);

void menu_draw_overview_map(void) {
    Rect src, dst;
    Item *e;
    s32 a, b, k, m;

    if (D_8007C91C != -1) {
        e = &D_8007C95C[D_8007C91C];
        b = (e->cur.x + e->cur.w) << 16;
        a = math_div_fixed((e->cur.x - D_8007C928.scr.x) << 16, D_8007C928.scr.w << 16);
        k = math_div_fixed(e->u0 - e->u1, a - math_div_fixed(b - (D_8007C928.scr.x << 16), D_8007C928.scr.w << 16));
        m = math_mul_fixed(a, k);
        m = e->u0 - m;
        src.w = k >> 16;
        src.x = m >> 16;
        b = (e->cur.y + e->cur.h) << 16;
        a = math_div_fixed((e->cur.y - D_8007C928.scr.y) << 16, D_8007C928.scr.h << 16);
        k = math_div_fixed(e->v0 - e->v1, a - math_div_fixed(b - (D_8007C928.scr.y << 16), D_8007C928.scr.h << 16));
        m = math_mul_fixed(a, k);
        m = e->v0 - m;
        src.h = k >> 16;
        src.y = m >> 16;
    } else {
        src = D_8007C928.uv;
    }
    dst.x = D_8007C928.scr.x * D_80049A00->w / 640;
    dst.y = D_8007C928.scr.y * D_80049A00->h / 480 - 10;
    dst.w = D_8007C928.scr.w * D_80049A00->w / 640;
    dst.h = D_8007C928.scr.h * D_80049A00->h / 480;
    gfx_draw_picture_part(D_8007C928.spr, &src, &dst, D_80077D58, 0, 1);
}
