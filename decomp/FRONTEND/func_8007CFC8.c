/* menu_draw_arcade_records - Draws the records page for arcade championships: the five best results in the chosen race group and difficulty, with name, car, gearbox, final place and points. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 *str; s16 id; s8 u6, sel; s32 alt; } M;
typedef struct { s32 v[8]; } Tab;
typedef struct { u8 name[4]; u32 a : 6, b : 1, c : 3, d : 6, e : 16; s32 f8; } D;
typedef struct { u8 p[0xFF4]; D d[3][3][5]; } Rec;
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B3C4[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern Tab D_8005B3D4;
extern Col D_80091974;
extern Col D_80091978;
extern Col D_80091984;
extern Col D_80091990;
extern Rect D_8009AA90;
u8 *car_get_model_name(s32);
Rec *save_get_records_table(void);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
void menu_draw_path_step(s32, s32, Col *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_draw_option_strip(void *, s32);
void *menu_get_arcade_records_strip(void);
s32 menu_get_records_level(void);
M *menu_get_main_page(void);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, u8 **, s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_arcade_records(M *arg0) {
    s32 k = menu_get_records_level();
    Tab tab = D_8005B3D4;
    s32 hx, hy, i, y;
    Col *hc;

    menu_draw_elapsed_time();
    hx = W(24);
    hy = H(46) + 6;
    if (arg0->alt != 0 && arg0 != menu_get_main_page()) {
        hx = menu_draw_heading_trail(arg0->alt, hx, hy, 0, 1, 0, -1);
    }
    hc = &D_80091974;
    if (arg0->str) {
        strcpy(D_80054B6C, arg0->str);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(hx, hy, hc, 1, D_80054B6C);
    switch (k) {
    case 0:
        text_draw_string(2, text_get_string(0x150), D_80049A00->w / 2, H(75), &D_80091974, 10);
        break;
    case 1:
        text_draw_string(2, text_get_string(0x151), D_80049A00->w / 2, H(75), &D_80091974, 10);
        break;
    case 2:
        text_draw_string(2, text_get_string(0x152), D_80049A00->w / 2, H(75), &D_80091974, 10);
        break;
    }
    D_8009AA90.x = W(30);
    D_8009AA90.y = D_80049A00->h / 3 - H(25);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = H(25);
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, &D_80091984, 1);
    y = H(160) + H(19) - H(25);
    text_draw_string(0, text_get_string(0x153), W(150), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), W(290), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), W(430), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x157), W(540), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x156), W(485), y, &D_80091990, 0x12);
    D_8009AA90.x = W(30);
    D_8009AA90.y = D_80049A00->h / 3;
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < 5; i++) {
        D *p;
        y = H(160) + H(19) + i * H(25);
        p = &save_get_records_table()->d[arg0->sel][k][i];
        sprintf(D_80054B6C, D_8005B3C4, i + 1);
        text_draw_string(3, D_80054B6C, W(100), y, &D_80091978, 0x12);
        text_draw_string(1, p->name, W(150), y, &D_80091974, 0x12);
        text_draw_string(1, car_get_model_name(p->a), W(290), y, &D_80091974, 0x12);
        if (p->b) {
            text_draw_string(1, D_8005B3CC, W(430), y, &D_80091974, 0x12);
        } else {
            text_draw_string(1, D_8005B3D0, W(430), y, &D_80091974, 0x12);
        }
        sprintf(D_80054B6C, D_8005B3C4, p->d);
        text_draw_string(3, D_80054B6C, W(540), y, &D_80091974, 0x12);
        sprintf(D_80054B6C, D_8005B3C4, p->c + 1);
        text_draw_string(3, D_80054B6C, W(485), y, &D_80091974, 0x12);
        D_8009AA90.y = D_80049A00->h / 3 + (i + 1) * H(25);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, &D_80091978, 0);
    }
    menu_draw_option_strip(menu_get_arcade_records_strip(), 1);
    menu_draw_help_line(text_get_string(0x158), 1);
}
