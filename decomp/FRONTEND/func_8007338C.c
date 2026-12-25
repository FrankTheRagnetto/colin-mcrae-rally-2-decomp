/* menu_draw_arcade_group_select - Draws the page for choosing the group of an arcade championship: each line has the group's name and, in brackets, the three countries it visits. Locked groups are not lit. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { s32 f0; s16 id; u16 fl; s16 v; u8 n, sel; s32 fC, f10; } I;
typedef struct { u8 *str; s16 id; s8 count, sel; s32 alt, uC; I it[1]; } M;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern Col D_80091974;
extern Col D_80091978;
extern Col D_80091980;
extern Col D_80091984;
#define S0
extern Rect D_8009AA90;
extern Col D_8009197C;
extern Col D_80091988;
extern u8 D_8005B2FC[];
extern Tex *D_8009ADF8;
extern Tex *D_8009ADFC;
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
void menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);

void menu_draw_arcade_group_select(M *arg0) {
    u8 *lab[2];
    s32 w0 = D_80049A00->w * 100 / 640;
    Rect dst = { w0, 0, D_8009ADFC->r.w, D_8009ADFC->r.h };
    s32 off;
    s32 n;
    s32 hx, hy, i, y0;
    Col *hc;
    Col *c;
    Col *col;
    u8 **p;

    off = 0;
    off = 0;
    n = 2;
    menu_draw_elapsed_time();
    lab[0] = text_get_string(0x94);
    lab[1] = text_get_string(0xC);
    hx = D_80049A00->w * 24 / 640;
    hy = D_80049A00->h * 46 / 480 + 6;
    p = lab;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        hx = menu_draw_heading_trail(arg0->alt, hx, hy, 0, n, p, n);
    }
    hc = &D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(hx, hy, hc, 1, D_80054B6C);
    menu_draw_help_line(text_get_string(0xE2), 1);
    y0 = (D_80049A00->h * 56 / 480 + D_80049A00->h * 374 / 480) / 2 - (arg0->count + off) * (D_80049A00->h * 36 / 480) / 2;
    { c = arg0->sel == 0 ? &D_80091980 : &D_80091984;
    D_8009AA90.x = D_80049A00->w * 99 / 640;
    D_8009AA90.y = y0;
    D_8009AA90.w = D_80049A00->w * 282 / 640;
    D_8009AA90.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0); } 
    for (i = 0; i < arg0->count + off; i++) {
        dst.y = y0 + i * (D_80049A00->h * 36 / 480) + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
        if (arg0->sel == i + off) {
            col = &D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &dst, col, 0, 0);
        } else {
            col = (arg0->it[i].fl & 1) ? &D_80091978 : &D_8009197C;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &dst, col, 0, 0);
        }
        switch (arg0->it[i].v) {
        case 1:
            sprintf(D_80054B6C, D_8005B2FC, text_get_string(0xD2), text_get_string(0x2D), text_get_string(0x2A), text_get_string(0x28));
            text_draw_string(1, D_80054B6C, D_80049A00->w * 122 / 640, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        case 0:
            sprintf(D_80054B6C, D_8005B2FC, text_get_string(0xD1), text_get_string(0x2B), text_get_string(0x27), text_get_string(0x29));
            text_draw_string(1, D_80054B6C, D_80049A00->w * 122 / 640, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        default:
            text_draw_string(1, text_get_string(arg0->it[i].id), D_80049A00->w * 122 / 640, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        }
        {
            if (arg0->sel == i || arg0->sel == i + 1) {
                c = &D_80091980;
            } else if ((arg0->it[i].fl & 1) || (arg0->it[i + 1].fl & 1)) {
                c = &D_80091984;
            } else {
                c = &D_80091988;
            }
            D_8009AA90.y = y0 + (i + 1) * (D_80049A00->h * 36 / 480);
            gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
        }
    }
}
