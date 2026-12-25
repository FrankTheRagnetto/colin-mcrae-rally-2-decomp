/* menu_draw_duel_options - Draws the options of a two-player arcade race: the winning rule, the number that goes with it (laps, time gap or laps to lead) and the switch that helps the car behind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 *text; s32 id : 16; u32 f0 : 1; u32 on : 1; s16 kind; u8 n; u8 sel; s32 pad[2]; } Item;
typedef struct Menu { u8 *name; s16 id; s8 n, sel; struct Menu *parent; s32 pC; Item it[1]; } Menu;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct { u8 pad[0x1C]; u8 r[4]; s16 w, h; } Img;
extern Screen *D_80049A00;
extern u8 D_80054B6C[], D_8005B1C4[], D_8005B298[], D_8005B2D8[], D_8005B2E0[];
extern u8 D_80091974[], D_80091978[], D_8009197C[], D_80091980[], D_80091984[];
extern Rect D_8009AA90;
extern Img *D_8009ADF8, *D_8009ADFC;
void text_draw_string(u8, u8 *, s16, s16, u8 *, s32);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box();
void gfx_draw_picture_part();
s32 text_measure_width(u8, u8 *);
void menu_draw_option_strip(void *, s32);
void menu_draw_help_line(u8 *, s32);
void *menu_get_arcade_track_strip(void);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
s32 menu_draw_heading_trail(Menu *, s32, s32, s32, s32, u8 **, s32);
Menu *menu_get_main_page(void);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define DRAW(s, x, c) text_draw_string(1, s, x, D_8009AA90.y + H(0x18), c, 0x11)
#define TEXT(s) DRAW(s, W(0x7A), col)

void menu_draw_duel_options(Menu *m) {
    u8 *opt[2];
    Rect a, b;
    s32 top, x, y, i;
    u8 *col, *bar, *tc;
    u8 **op;
    s32 n;
 
    b.x = W(0x64);
    b.y = 0;
    b.w = D_8009ADFC->w;
    b.h = D_8009ADFC->h;
    a = b;
    opt[0] = text_get_string(0x94);
    opt[1] = text_get_string(0xCB);
    menu_draw_elapsed_time();
    x = W(0x18);
    y = H(0x2E) + 6;
    n = 2;
    op = opt;
    if (m->parent != 0 && m != menu_get_main_page()) x = menu_draw_heading_trail(m->parent, x, y, 0, n, op, n);
     tc = D_80091974;
    if (m->name != 0) strcpy(D_80054B6C, m->name);
    else strcpy(D_80054B6C, text_get_string(m->id));
    menu_draw_path_step(x, y, tc, 1, D_80054B6C);
    menu_draw_help_line(text_get_string(0xE2), 1);
    D_8009AA90.x = W(0x1B8);
    D_8009AA90.h = H(0x64);
    D_8009AA90.y = (H(0x38) + H(0x176)) / 2 - D_8009AA90.h / 2;
    D_8009AA90.w = D_80049A00->w / 4;
    top = (H(0x38) + H(0x176)) / 2 - m->n * H(0x24) / 2;
    if (m->sel == 0) bar = D_80091980;
    else bar = D_80091984;
    D_8009AA90.x = W(0x63);
    D_8009AA90.y = top;
    D_8009AA90.w = W(0x11A);
    D_8009AA90.h = 2;
    gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
    for (i = 0; i < m->n; i++) {
        a.y = top + i * H(0x24) + H(0x14) - D_8009ADFC->h / 2;
        if (m->sel == i) {
            col = D_80091974;
            gfx_draw_picture_part(D_8009ADFC, D_8009ADFC->r, &a, col, 0, 0); 
        } else {
            if (m->it[i].f0) col = D_80091978;
            else col = D_8009197C;
             gfx_draw_picture_part(D_8009ADF8, D_8009ADF8->r, &a, col, 0, 0);
        }
        switch (m->it[i].kind) {
        case 3:
            sprintf(D_80054B6C, D_8005B298, text_get_string(0x18C), text_get_string(m->it[i].sel + 0x18D));
            TEXT(D_80054B6C);
            break;
        case 4:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x17E), m->it[i].sel + 1);
            TEXT(D_80054B6C);
            break;
        case 6:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x18A), m->it[i].sel + 1);
            TEXT(D_80054B6C);
            break;
        case 5:
            sprintf(D_80054B6C, D_8005B2D8, text_get_string(0x18B), m->it[i].sel + 1);
            TEXT(D_80054B6C);
            break;
        case 2:
            sprintf(D_80054B6C, D_8005B2E0, text_get_string(0x187));
            TEXT(D_80054B6C);
            if (m->it[i].sel != 0) {
{ u8 *s = text_get_string(0x11C); s32 x = W(0x7A) + text_measure_width(1, D_80054B6C) + W(10); u8 *c = D_80091978; DRAW(s, x, c); }{ u8 *s = text_get_string(0x11D); s32 x = W(0x7A) + text_measure_width(1, D_80054B6C) + text_measure_width(1, text_get_string(0x11C)) + W(20); u8 *c = D_80091974; DRAW(s, x, c); }
} else {
{ u8 *s = text_get_string(0x11C); s32 x = W(0x7A) + text_measure_width(1, D_80054B6C) + W(10); u8 *c = D_80091974; DRAW(s, x, c); }{ u8 *s = text_get_string(0x11D); s32 x = W(0x7A) + text_measure_width(1, D_80054B6C) + text_measure_width(1, text_get_string(0x11C)) + W(20); u8 *c = D_80091978; DRAW(s, x, c); }
}
            break;
        default:
            sprintf(D_80054B6C, D_8005B1C4, text_get_string(m->it[i].id), m->it[1].sel + 1);
            TEXT(D_80054B6C);
            break;
        }
        if (m->sel == i || m->sel == i + 1) bar = D_80091980;
        else bar = D_80091984;
        D_8009AA90.y = top + (i + 1) * H(0x24);
        gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, bar, 0);
    }
    menu_draw_help_line(text_get_string(0xE2), 1);
    menu_draw_option_strip(menu_get_arcade_track_strip(), 0);
}
