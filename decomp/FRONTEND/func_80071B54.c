/* menu_draw_arcade_race_options - Draws the options of a single arcade race for one player: number of laps, number of rival cars and the line that goes on. It can also draw a two-way choice for two players. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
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
extern Rect D_8009AA90;
extern Col D_8009197C;
extern u8 D_8005B1C4[];
extern u8 D_8005B2D8[];
extern u8 D_8005B2E0[];
extern Tex *D_8009ADF8;
extern Tex *D_8009ADFC;
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
void menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_draw_option_strip(void *, s32);
void *menu_get_arcade_track_strip(void);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);

#define LY D_8009AA90.y + D_80049A00->h / 20
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_arcade_race_options(M *arg0) {
    u8 *lab[2];
    s32 w0 = W(100);
    Rect dst = { w0, 0, D_8009ADFC->r.w, D_8009ADFC->r.h };
    s32 n;
    s32 hx, hy, i, y0;
    Col *hc;
    Col *c;
    Col *col;
    u8 **p;

    lab[0] = text_get_string(0x94);
    lab[1] = text_get_string(0xCB);
    menu_draw_elapsed_time();
    hx = W(24);
    hy = H(46) + 6;
    n = 2;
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
    D_8009AA90.x = W(440);
    D_8009AA90.h = H(100);
    D_8009AA90.y = (H(56) + H(374)) / 2 - D_8009AA90.h / 2;
    D_8009AA90.w = W(160);
    y0 = (H(56) + H(374)) / 2 - arg0->count * H(36) / 2;
    c = arg0->sel == 0 ? &D_80091980 : &D_80091984;
    D_8009AA90.x = W(99);
    D_8009AA90.y = y0;
    D_8009AA90.w = W(282);
    D_8009AA90.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    for (i = 0; i < arg0->count; i++) {
        dst.y = y0 + i * H(36) + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
        if (arg0->sel == i) {
            col = &D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &dst, col, 0, 0);
        } else {
            col = (arg0->it[i].fl & 1) ? &D_80091978 : &D_8009197C;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &dst, col, 0, 0);
        }
        switch (arg0->it[i].v) {
        case 0:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x17E), arg0->it[0].sel + 1);
            text_draw_string(1, D_80054B6C, W(122), LY, col, 0x11);
            break;
        case 1:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x17F), arg0->it[1].sel + 1);
            text_draw_string(1, D_80054B6C, W(122), LY, col, 0x11);
            break;
        case 2:
            sprintf(D_80054B6C, D_8005B2E0, text_get_string(0x187));
            text_draw_string(1, D_80054B6C, W(122), LY, col, 0x11);
            if (arg0->it[i].sel) {
                text_draw_string(1, text_get_string(0x11C), W(122) + text_measure_width(1, D_80054B6C) + W(10), LY, &D_80091978, 0x11);
                text_draw_string(1, text_get_string(0x11D), W(122) + text_measure_width(1, D_80054B6C) + text_measure_width(1, text_get_string(0x11C)) + W(20), LY, &D_80091974, 0x11);
            } else {
                text_draw_string(1, text_get_string(0x11C), W(122) + text_measure_width(1, D_80054B6C) + W(10), LY, &D_80091974, 0x11);
                text_draw_string(1, text_get_string(0x11D), W(122) + text_measure_width(1, D_80054B6C) + text_measure_width(1, text_get_string(0x11C)) + W(20), LY, &D_80091978, 0x11);
            }
            break;
        default:
            sprintf(D_80054B6C, D_8005B1C4, text_get_string(arg0->it[i].id), arg0->it[1].sel + 1);
            text_draw_string(1, D_80054B6C, W(122), LY, col, 0x11);
            break;
        }
        c = (arg0->sel == i || arg0->sel == i + 1) ? &D_80091980 : &D_80091984;
        D_8009AA90.y = y0 + (i + 1) * H(36);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
    menu_draw_option_strip(menu_get_arcade_track_strip(), 0);
}
