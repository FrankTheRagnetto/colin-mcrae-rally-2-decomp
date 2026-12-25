/* menu_draw_profile_date_entry - Draws the screen where a new profile gets its date: three lines for year, month and day, starting from 1850, with the chosen line lit. It is most likely the player's date of birth. (a best reading, not sure) */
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
extern u8 D_8009AAA0[];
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

#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_profile_date_entry(M *arg0) {
    u8 *lab[2];
    s32 w0 = W(100);
    Rect dst = { w0, 0, D_8009ADFC->r.w, D_8009ADFC->r.h };
    s32 off;
    s32 n;
    s32 hx, hy, i, y0, x;
    Col *hc;
    Col *c;
    Col *col;
    u8 **p;

    lab[0] = D_8009AAA0;
    lab[1] = text_get_string(0x164);
    hx = W(24);
    hy = H(46) + 6;
    off = 0;
    n = 2;
    p = lab;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        hx = menu_draw_heading_trail(arg0->alt, hx, hy, off, n, p, n);
    }
    hc = &D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(hx, hy, hc, 1, D_80054B6C);
    
    menu_draw_elapsed_time();
    y0 = (H(56) + H(374)) / 2 - (arg0->count + off) * H(36) / 2;
    c = arg0->sel == 0 ? &D_80091980 : &D_80091984;
    D_8009AA90.x = W(99);
    D_8009AA90.y = y0;
    D_8009AA90.w = W(282);
    D_8009AA90.h = 2;
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    for (i = 0; i < arg0->count + off; i++) {
        dst.y = y0 + i * H(36) + D_80049A00->h / 24 - D_8009ADFC->r.h / 2;
        if (arg0->sel == i - off) {
            col = &D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &dst, col, 0, 0);
        } else {
            col = &D_80091978;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &dst, col, 0, 0);
        }
        switch (arg0->it[i].v) {
        case 2:
            sprintf(D_80054B6C, text_get_string(0xD3), arg0->it[2 + off].sel + 1);
            x = W(122);
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        case 1:
            sprintf(D_80054B6C, text_get_string(0xD4), text_get_string(arg0->it[1].sel + 0xD6));
            x = W(122);
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        case 0:
            sprintf(D_80054B6C, text_get_string(0xD5), arg0->it[0].sel + 0x73A);
            x = W(122);
            text_draw_string(1, D_80054B6C, x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        default:
            x = W(122);
            text_draw_string(1, text_get_string(arg0->it[i].id), x, D_8009AA90.y + D_80049A00->h / 20, col, 0x11);
            break;
        }
        c = (arg0->sel == i - off || arg0->sel == i + 1) ? &D_80091980 : &D_80091984;
        D_8009AA90.y = y0 + (i + 1) * H(36);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, c, 0);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
}
