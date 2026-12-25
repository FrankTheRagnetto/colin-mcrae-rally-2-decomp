/* menu_draw_cheats - Draws the page of bonus cheats: eight rows with off and on side by side, the current choice lit; a cheat not yet unlocked shows a stand-in text instead of its name. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 pad[0x1C]; s32 f1C; s16 w, h; } Spr;
typedef struct { s16 id; u32 on : 1; u32 vis : 1; u32 pad : 14; u8 p4[3]; u8 flag; s32 p8[3]; } Item;
typedef struct { u8 *text; s16 id; s8 n; s8 cur; void *list; s32 pC[2]; Item it[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B330[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
extern u8 D_80091980[];
extern u8 D_80091984[];
extern u8 D_80091988[];
extern Rect D_8009AA90;
extern Spr *D_8009ADF8;
extern Spr *D_8009ADFC;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, s32 *, Rect *, u8 *, s32, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_main_strip(Menu *, s32, s32);
s32 menu_draw_heading_trail();
Menu *menu_get_main_page(void);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void draw(Menu *arg0, u8 **strs, s32 k, s32 n) {
    s32 x, y;
    u8 *col;

    x = X(24);
    y = Y(46) + 6;
    if (arg0->list != 0 && arg0 != menu_get_main_page())
        x = menu_draw_heading_trail(arg0->list, x, y, 0, k, strs, n);
    col = D_80091974;
    if (arg0->text)
        strcpy(D_80054B6C, arg0->text);
    else
        strcpy(D_80054B6C, text_get_string(arg0->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_cheats(Menu *arg0) {
    Rect r;
    s32 ty, tx, y0;
    s32 max, i, n, w;
    u8 *col, *bc;

    r = (Rect){ X(100), 0, D_8009ADFC->w, D_8009ADFC->h };
    max = 0;
    for (i = 0; i < 8; i++) {
        w = text_measure_width(1, text_get_string(i + 0x132));
        if (w > max) {
            max = w;
        }
    }
    menu_draw_elapsed_time();
    draw(arg0, 0, 1, -1);
    n = 0;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->it[i].vis) {
            n++;
        }
    }
    tx = X(122);
    y0 = Y(46);
    ty = (Y(8) + y0 + Y(384)) / 2 - n * Y(36) / 2;
    if (arg0->cur == 0) {
        bc = D_80091980;
    } else if (*(s32 *)&arg0->it[0] & 0x10000) {
        bc = D_80091984;
    } else {
        bc = D_80091988;
    }
    D_8009AA90.x = X(99);
    D_8009AA90.y = ty;
    D_8009AA90.w = X(282);
    D_8009AA90.h = 2;
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, bc, 0);
    for (i = 0; i < n; i++) {
        r.y = ty + i * Y(36) + Y(20) - D_8009ADFC->h / 2;
        if (arg0->cur == i) {
            col = D_80091974;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->f1C, &r, col, 0, 0);
        } else {
            if (arg0->it[i].on) {
                col = D_80091978;
            } else {
                col = D_8009197C;
            }
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->f1C, &r, col, 0, 0);
        }
        if (arg0->it[i].on) {
            text_draw_string(1, text_get_string(arg0->it[i].id), tx, D_8009AA90.y + Y(24), col, 0x11);
            if (arg0->it[i].flag) {
                text_draw_string(1, text_get_string(0x11C), tx + max + X(15), D_8009AA90.y + Y(24), D_80091978, 0x11);
                text_draw_string(1, text_get_string(0x11D), tx + max + text_measure_width(1, text_get_string(0x11C)) + X(25), D_8009AA90.y + Y(24), D_80091974, 0x11);
            } else {
                text_draw_string(1, text_get_string(0x11C), tx + max + X(15), D_8009AA90.y + Y(24), D_80091974, 0x11);
                text_draw_string(1, text_get_string(0x11D), tx + max + text_measure_width(1, text_get_string(0x11C)) + X(25), D_8009AA90.y + Y(24), D_80091978, 0x11);
            }
        } else {
            text_draw_string(1, D_8005B330, tx, D_8009AA90.y + Y(24), col, 0x11);
        }
        if (arg0->cur == i || arg0->cur == i + 1) {
            bc = D_80091980;
        } else if (arg0->it[i].on || arg0->it[i + 1].on) {
            bc = D_80091984;
        } else {
            bc = D_80091988;
        }
        D_8009AA90.y = ty + (i + 1) * Y(36);
        gfx_draw_color_box(D_80049A00->list, &D_8009AA90, bc, 0);
    }
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}
