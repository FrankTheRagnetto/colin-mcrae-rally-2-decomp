/* menu_draw_main_strip - Draws the sliding row of main menu choices at the bottom of the screen together with the help line, bright when it is in use and dim when another list is. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { s16 id; u8 p2[18]; } Item;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; s32 p8[3]; Item it[1]; } Menu;
typedef struct { s32 off; s32 p4[2]; s32 w[21]; s32 gap; } List;
extern Scr *D_80049A00;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
extern u8 D_80091980[];
extern u8 D_80091984[];
extern u8 D_80091988[];
extern Rect D_8009AA90;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
s32 sys_get_clock_hundredths(void);
void menu_draw_help_line(u8 *, s32);
void menu_get_previous_main_choice(s32 *, s32 *);
List *menu_get_main_menu_strip(void);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void label(u8 *str, s32 x, u8 *col) {
    s32 y = Y(384);
    s32 m = Y(32) - 6;

    text_draw_string(2, str, x, y + m, col, 0x11);
}

void menu_draw_main_strip(Menu *arg0, u8 arg1, u8 *arg2) {
    s32 a, b;
    s32 i, x, x0, t, t0, x2, i2, w, *p;
    u8 *d1, *d2;
    List *l;
    u8 *c1, *c2, *c3;

    l = menu_get_main_menu_strip();
    D_8009AA90.y = Y(384) - 6;
    D_8009AA90.w = 1;
    D_8009AA90.h = Y(45);
    t0 = sys_get_clock_hundredths();
    menu_get_previous_main_choice(&a, &b);
    t = t0 - b;
    if (arg2) {
        menu_draw_help_line(arg2, 1);
    } else {
        menu_draw_help_line(text_get_string(0xE2), 1);
    }
    text_get_string(arg0->it[arg0->cur].id);
    x0 = X(102) + l->off;
    if (t < 0) {
        i = 5;
    } else if (t > 0) {
        i = 6;
    }
    if (l->off == 0 && arg1) {
        label(text_get_string(arg0->it[arg0->cur].id), x0, D_80091974);
    } else {
        label(text_get_string(arg0->it[arg0->cur].id), x0, D_80091978);
    }
    if (arg1) {
        c1 = D_80091974;
        c2 = D_80091980;
    } else {
        c1 = D_80091978;
        c2 = D_80091984;
    }
    D_8009AA90.x = x0 + l->gap / 2 + l->w[arg0->cur];
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c1, 0);
    D_8009AA90.x++;
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
    x = x0 + l->gap + l->w[arg0->cur];
    i = arg0->cur;
    if (arg1) {
        c1 = D_80091978;
        c2 = D_80091984;
    } else {
        c1 = D_8009197C;
        c2 = D_80091988;
    }
    while (x < D_80049A00->w) {
        i++;
        if (i >= arg0->n) {
            i = 0;
        }
        label(text_get_string(arg0->it[i].id), x, c1);
        D_8009AA90.x = l->w[i] + (x + l->gap / 2);
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c1, 0);
        D_8009AA90.x++;
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
        x += l->gap + l->w[i];
    }
    i = arg0->cur - 1;
    if (i < 0) {
        i = arg0->n - 1;
    }
    x2 = x0 - (l->gap + text_measure_width(2, text_get_string(arg0->it[i].id)));
    if (arg1) {
        c1 = D_80091978;
        c3 = D_80091974;
        c2 = D_80091980;
    } else {
        c1 = D_8009197C;
        c3 = D_80091978;
        c2 = D_80091984;
    }
    while (x2 + text_measure_width(2, text_get_string(arg0->it[i].id)) > 0) {
        label(text_get_string(arg0->it[i].id), x2, c1);
        D_8009AA90.x = x2 + l->gap / 2 + l->w[i];
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c3, 0);
        D_8009AA90.x++;
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
        do { i--; } while (0);
        do { if (i < 0) {
            i = arg0->n - 1;
        } } while (0);
        x2 -= l->gap + l->w[i];
        if (arg1) {
            c1 = D_80091978;
            c3 = D_80091978;
            do { c2 = D_80091984; } while (0);
        } else {
            c1 = D_8009197C;
            c3 = D_8009197C;
            do { do { c2 = D_80091988; } while (0); } while (0);
        }
    }
}
