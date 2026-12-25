/* menu_draw_zoomed_stage_map - Draws the zoomed map of the chosen stage, with the row of weather pictures along the bottom and a small overview map in the corner where a box marks the stage. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { u8 pad[0x1C]; Rect r; } Spr;
typedef struct {
    u8 p0[0x4];
    s16 w;
    s16 h;
    u8 p1[0x30];
    s32 f38;
} Scr;
typedef struct {
    Spr *spr;
    s16 sx;
    s16 sy;
    s16 sw;
    s16 sh;
    s16 uv;
    u8 p0[0x4];
    s16 uvh;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 icon[20];
    u8 n;
} Win;
typedef struct { s32 row; Spr *spr; Rect r, cur; s32 f18, f1C, f20, f24, f28, f2C; s32 p30[8]; } Item;
extern Scr *D_80049A00;
extern Col D_80077D58;
extern Col D_80077D5C;
extern Col D_80077D60;
extern Col D_80077D6C;
extern Col D_80077D74;
extern Col D_80077D78[];
extern s8 D_80077EB0[];
extern Spr *D_8007C844[];
extern Spr *D_8007C924;
extern Win D_8007C928;
extern Item D_8007C95C[];
s32 math_mul_fixed(s32, s32);
s32 math_div_fixed(s32, s32);
u8 track_get_rally(void);
u8 *text_get_string(s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, Col *, s32, s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void menu_map_point_to_screen(Item *, s16 *, s16 *);
void menu_draw_map_box_outline(Rect *, Col *, s32);
void text_draw_typed(s32, s32, s32, u8 *, s16, s16, Col *, Col *, s32);
#define WW D_8007C928
#define SX(v) ((v) * D_80049A00->w / 640)
#define SY(v) ((v) * D_80049A00->h / 480)
#define MUL(a, b) (math_mul_fixed(a, b) >> 16)

void menu_draw_zoomed_stage_map(s32 id) {
    Rect a, b, c;
    Item *e;
    s32 i, k, m, x, y, gap;

    if (id != -1) {
        e = &D_8007C95C[id];
        a.x = SX(e->cur.x);
        a.y = SY(e->cur.y) - 10;
        a.w = SX(e->cur.w);
        a.h = SY(e->cur.h);
        {
        Col c40 = D_80077D58, c48, c50 = D_80077D6C, c58 = D_80077D74, c60;
        if (e->f20 != 0) {
            b = e->spr->r;
            b.h = WW.uvh;
            gfx_draw_picture_part(e->spr, &b, &a, &c40, 0, 1);
            a.h = 40;
            a.x = 41;
            a.w = 98;
            a.y = WW.y + WW.h - 40;
            gap = 30;
            x = 60;
            y = a.y + 20;
            if (e->f20 == 0x10000) {
                text_draw_typed(3, 5, 5, text_get_string(0x132), SX(a.x), D_80049A00->h * 137 / 480 - 10, &c50, &c58, 0x11);
            }
            a.x += id * gap * 2;
            a.x = SX(a.x);
            a.w = SX(a.w);
            a.y = SY(a.y) - 10;
            a.h = SY(a.h);
            k = math_mul_fixed(e->f2C, 0x20000);
            if (k > 0x10000) k = 0x10000;
            a.w = MUL(a.w << 16, k);
            a.h = MUL(a.h << 16, k);
            c60 = D_80077D78[track_get_rally()];
            c60.r = (c60.r >> 2) * 3;
            c60.g = (c60.g >> 2) * 3;
            c60.b = (c60.b >> 2) * 3;
            gfx_draw_color_box(&D_80049A00->f38, &a, &c60, 0);
            k = math_div_fixed(e->cur.w << 16, WW.sw << 16);
            for (i = 0; i < WW.n; i++) {
                a.x = x;
                a.y = y;
                menu_map_point_to_screen(e, &a.x, &a.y);
                if (WW.icon[i] == 100) {
                    if (e->f20 == 0x10000) {
                        a.y -= 6;
                        text_draw_typed(3, 5, 5, text_get_string(0xFA), SX(a.x), SY(a.y) - 10, &c50, &c58, 0x12);
                    }
                } else {
                    a.w = MUL(k, D_8007C844[WW.icon[i]]->r.w << 16);
                    a.h = MUL(k, D_8007C844[WW.icon[i]]->r.h << 16);
                    a.x -= a.w / 2;
                    a.y += MUL(k, D_80077EB0[WW.icon[i]] << 16);
                    gfx_draw_picture_part(D_8007C844[WW.icon[i]], &D_8007C844[WW.icon[i]]->r, &a, &c40, 0, 0);
                }
                x += gap;
                if (i != WW.n - 1) {
                    a.x = x;
                    a.y = y;
                    menu_map_point_to_screen(e, &a.x, &a.y);
                    a.w = MUL(k, D_8007C924->r.w << 16);
                    a.h = MUL(k, D_8007C924->r.h << 16);
                    a.x -= a.w / 2;
                    a.y -= a.h / 2;
                    x += gap;
                    gfx_draw_picture_part(D_8007C924, &D_8007C924->r, &a, &c40, 0, 0);
                }
            }
            if (e->f2C != 0) {
                k = math_mul_fixed(e->f2C, 0x20000);
                m = k - 0x10000;
                if (k > 0x10000) k = 0x10000;
                a.x = SX(WW.x);
                a.y = SY(WW.y) - 10;
                a.w = SX(MUL(WW.w << 16, k));
                a.h = SY(MUL(WW.h << 16, k));
                gfx_draw_picture_part(WW.spr, (Rect *)&WW.uv, &a, &c40, 0, 1);
                if (m >= 0) {
                    c.x = MUL(math_div_fixed((e->r.x - WW.sx) << 16, WW.sw << 16), WW.w << 16);
                    c.x += WW.x;
                    c.y = MUL(math_div_fixed((e->r.y - WW.sy) << 16, WW.sh << 16), WW.h << 16);
                    c.y += WW.y;
                    c.w = MUL(e->r.w << 16, math_div_fixed(WW.w << 16, WW.sw << 16));
                    c.h = MUL(e->r.h << 16, math_div_fixed(WW.h << 16, WW.sh << 16));
                    c.w = SX(c.w * 2);
                    c.h = SY(c.h * 2);
                    c.x = SX(c.x);
                    c.y = SY(c.y) - 10;
                    c48 = D_80077D60;
                    k = math_mul_fixed(e->f20, m);
                    c48.r = MUL(D_80077D60.r << 16, k);
                    c48.g = MUL(D_80077D60.g << 16, k);
                    c48.b = MUL(D_80077D60.b << 16, k);
                    gfx_draw_color_box(&D_80049A00->f38, &c, &c48, 0);
                }
                menu_draw_map_box_outline(&a, &D_80077D5C, 0);
            }
        }
        }
    }
}
