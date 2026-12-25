/* menu_draw_option_strip - Draws the sliding row of choices along the bottom of a menu screen, repeating to both edges, with dividers and greyed-out choices that are not available. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { s16 id; u16 on : 1; u16 pad : 15; u8 p4[16]; } Item;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; s32 p8[3]; Item it[1]; } Menu;
typedef struct { s32 off; s32 p4[2]; s32 w[21]; s32 gap; s32 p64[2]; s32 t0; Menu *menu; } List;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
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
void text_to_lowercase(u8 *);
void strcpy(u8 *, u8 *);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void label(s32 x, u8 *col) {
    s32 y = Y(384);
    s32 m = Y(32) - 6;

    text_draw_string(2, D_80054B6C, x, y + m, col, 0x11);
}

void menu_draw_option_strip(List *l, u8 arg1) {
    s32 i, x, x0, x2, t, j, k;
    Item *it;
    Menu *m;
    s32 i2;
    u8 *c4, *c5, *c1, *c2, *c3, *d1, *d2, *d3, *e1, *e2;

    m = l->menu;
    D_8009AA90.y = Y(384) - 6;
    D_8009AA90.w = 1;
    D_8009AA90.h = Y(45);
    t = sys_get_clock_hundredths() - l->t0;
    
if (t) {it = (Item *)((u8 *)m + m->cur * 20); if (t > 0) { x = 3; j = 4; } text_get_string(((Menu *)it)->it[0].id); x0 = X(102) + l->off;} else {text_get_string(m->it[m->cur].id); x0 = X(102) + l->off;}
    strcpy(D_80054B6C, text_get_string(m->it[m->cur].id));
    text_to_lowercase(D_80054B6C);
    if (l->off == 0 && arg1) {
        label(x0, D_80091974);
    } else {
        label(x0, D_80091978);
    }
    if (arg1) {
        c1 = D_80091974;
    c2 = D_80091980;
    } else {
        c1 = D_80091978;
    c2 = D_80091984;
    }
    D_8009AA90.x = x0 + l->gap / 2 + l->w[m->cur];
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c1, 0);
    D_8009AA90.x++;
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
    x = x0 + l->gap + l->w[m->cur];
    i = m->cur;
    if (arg1) {
        c1 = D_80091978;
    c2 = D_80091984;
    } else {
        c1 = D_8009197C;
    c2 = D_80091988;
    }
    while (x < D_80049A00->w) {
        i++;
        if (i >= m->n) {
            i = 0;
        }
        strcpy(D_80054B6C, text_get_string(m->it[i].id));
        text_to_lowercase(D_80054B6C);
        if (m->it[i].on) {
            label(x, c1);
        } else {
            c4 = D_8009197C; label(x, c4);
        }
        if (m->it[i].on) {
            D_8009AA90.x = l->w[i] + (x + l->gap / 2);
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c1, 0);
            D_8009AA90.x++;
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
        } else {
            D_8009AA90.x = x + l->gap / 2 + l->w[i];
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_8009197C, 0);
            D_8009AA90.x++;
            c4 = D_80091988; gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c4, 0);
        }
        x += l->gap + l->w[i];
    }
    i = m->cur - 1;
    if (i < 0) {
        i = m->n - 1;
    }
    x2 = x0 - (l->gap + l->w[i]);
    if (arg1) {
        c1 = D_80091978;
    do { c2 = D_80091974; } while (0);
        c3 = D_80091980;
    } else {
        c1 = D_8009197C;
    do { c2 = D_80091978; } while (0);
        c3 = D_80091984;
    }
    while (x2 + l->w[i] + l->gap > 0) {
        strcpy(D_80054B6C, text_get_string(m->it[i].id));
        text_to_lowercase(D_80054B6C);
        if (m->it[i].on) {
            label(x2, c1);
        } else {
            label(x2, D_8009197C);
        }
        j = i + 1;
        if (j >= m->n) {
            j = 0;
        }
        if (m->it[j].on) {
            D_8009AA90.x = x2 + l->gap / 2 + l->w[i];
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c2, 0);
            D_8009AA90.x++;
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, c3, 0);
        } else {
            D_8009AA90.x = x2 + l->gap / 2 + l->w[i];
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_8009197C, 0);
            D_8009AA90.x++;
            gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_80091988, 0);
        }
        i--;
        if (i < 0) {
            i = m->n - 1;
        }
        x2 -= l->gap + l->w[i];
        if (arg1) {
            c1 = D_80091978;
    do { c2 = D_80091978; } while (0);
            c3 = D_80091984;
        } else {
            c1 = D_8009197C;
    do { c2 = D_8009197C; } while (0);
            c3 = D_80091988;
        }
    }
}
