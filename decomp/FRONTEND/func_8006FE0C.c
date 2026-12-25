/* menu_draw_knockout_gearbox - Draws the page of the knockout challenge where a driver picks the gearbox: one label with its two choices side by side, the current one highlighted. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 p[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { u8 *text; s16 id; s8 n; s8 x7; s32 sub; u8 padC[8]; s16 id2; u8 pad16[4]; u8 cnt, cur; } Arg;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091980[];
extern Rect D_8009AA90;
extern Spr *D_8009ADFC;
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void menu_draw_elapsed_time(void);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, s32, s32);
Arg *menu_get_main_page(void);

static inline void title(Arg *arg0) {
    s32 x, y;
    u8 *col;

    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (arg0->sub != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->sub, x, y, 0, 1, 0, -1);
    }
    col = D_80091974;
    if (arg0->text) {
        strcpy(D_80054B6C, arg0->text);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
}

void menu_draw_knockout_gearbox(Arg *arg0) {
    Rect r;
    s32 x, y, i, tx, top;
    u8 *col, *tcol;

    r = (Rect){D_80049A00->w * 100 / 640, 0, D_8009ADFC->r.w, D_8009ADFC->r.h};
    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (arg0->sub != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->sub, x, y, 0, 1, 0, -1);
    }
    tcol = D_80091974;
    if (arg0->text) {
        strcpy(D_80054B6C, arg0->text);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, tcol, 1, D_80054B6C);
    top = (D_80049A00->h * 56 / 480 + D_80049A00->h * 374 / 480) / 2 - arg0->n * (D_80049A00->h * 36 / 480) / 2;
    D_8009AA90.x = D_80049A00->w * 99 / 640;
    D_8009AA90.y = top;
    D_8009AA90.w = D_80049A00->w * 282 / 640;
    D_8009AA90.h = 2;
    col = D_80091974;
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_80091980, 0);
    
    r.y = top + D_80049A00->h * 20 / 480 - D_8009ADFC->r.h / 2;
    gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &r, col, 0, 0);
    strcpy(D_80054B6C, text_get_string(arg0->id2));
    tx = D_80049A00->w * 122 / 640;
    text_draw_string(1, D_80054B6C, tx, D_8009AA90.y + D_80049A00->h * 24 / 480, col, 0x11);
    for (i = 0; i < arg0->cnt; i++) {
        col = arg0->cur == i ? D_80091974 : D_80091978;
        tx += D_80049A00->w * 10 / 640 + text_measure_width(1, D_80054B6C);
        text_draw_string(1, text_get_string(i + 0x11A), tx, D_8009AA90.y + D_80049A00->h * 24 / 480, col, 0x11);
        strcpy(D_80054B6C, text_get_string(i + 0x11A));
    }
    D_8009AA90.y = top + D_80049A00->h * 36 / 480;
    gfx_draw_color_box(D_80049A00->list, &D_8009AA90, D_80091980, 0);
}
