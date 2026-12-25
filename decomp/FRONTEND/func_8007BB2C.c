/* menu_draw_stage_records - Draws the records page for single stages: for the chosen country, one line per stage with the fastest time and the name, car and gearbox of who set it. Every second country shows 11 lines, the others 10. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad[4]; s16 w, h; u8 pad8[0x30]; u8 vp[4]; } Screen;
typedef struct Menu { u8 *name; s16 id; s8 p6; s8 sel; struct Menu *parent; } Menu;
typedef struct { u8 name[4]; u32 who : 6; u32 gear : 1; u32 time : 16; } Rec;
typedef struct { u8 pad[0x654]; Rec r[1][11]; } Recs;
extern Screen *D_80049A00;
extern u8 D_80054B6C[], D_8005B134[], D_8005B3C4[], D_8005B3CC[], D_8005B3D0[];
extern u8 D_80091974[], D_80091978[], D_80091984[], D_80091990[];
extern Rect D_8009AA90;
void menu_get_records_level(void);
void menu_draw_elapsed_time(void);
Menu *menu_get_main_page(void);
s32 menu_draw_heading_trail(Menu *, s32, s32, s32, s32, s32, s32);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void gfx_draw_color_box();
void text_draw_string(u8, void *, s16, s16, u8 *, s32);
Recs *save_get_records_table(void);
void sprintf();
u8 *car_get_model_name(s32);
void *menu_get_stage_records_strip(void);
void menu_draw_option_strip(void *, s32);
void menu_draw_help_line(u8 *, s32);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_stage_records(Menu *m) {
    s32 n, x, y, i, t;
    s32 ty;
    u8 *col;
    Rec *r;

    menu_get_records_level();
    menu_draw_elapsed_time();
    x = W(0x18);
    y = H(0x2E) + 6;
    if (m->parent != 0 && m != menu_get_main_page()) x = menu_draw_heading_trail(m->parent, x, y, 0, 1, 0, -1);
    col = D_80091974;
    if (m->name != 0) strcpy(D_80054B6C, m->name);
    else strcpy(D_80054B6C, text_get_string(m->id));
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    n = 10;
    if (m->sel & 1) n = 11;
    D_8009AA90.x = W(0x1E);
    D_8009AA90.y = H(0x5A) - H(0x19);
    D_8009AA90.w = D_80049A00->w - W(0x1E) * 2;
    D_8009AA90.h = H(0x19);
    gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, D_80091984, 1);
    ty = H(0x5A) + H(0x13) - H(0x19);
    text_draw_string(0, text_get_string(0x166), W(0x64), ty, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x153), W(0x96), ty, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), W(0x122), ty, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), W(0x1B8), ty, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x15D), W(0x208), ty, D_80091990, 0x12);
    D_8009AA90.x = W(0x1E);
    D_8009AA90.y = H(0x5A);
    D_8009AA90.w = D_80049A00->w - W(0x1E) * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < n; i++) {
        ty = H(0x5A) + H(0x13) + i * H(0x19);
        r = &save_get_records_table()->r[m->sel][i];
        sprintf(D_80054B6C, D_8005B3C4, i + 1);
        text_draw_string(3, D_80054B6C, W(0x64), ty, D_80091978, 0x12);
        text_draw_string(1, r, W(0x96), ty, D_80091974, 0x12);
        text_draw_string(1, car_get_model_name(r->who), W(0x122), ty, D_80091974, 0x12);
        if (r->gear) text_draw_string(1, D_8005B3CC, W(0x1B8), ty, D_80091974, 0x12);
        else text_draw_string(1, D_8005B3D0, W(0x1B8), ty, D_80091974, 0x12);
        t = r->time;
        sprintf(D_80054B6C, D_8005B134, t / 6000, t / 100 - t / 6000 * 60, t % 100);
        text_draw_string(3, D_80054B6C, W(0x208), ty, D_80091974, 0x12);
        D_8009AA90.y = H(0x5A) + (i + 1) * H(0x19);
        gfx_draw_color_box(D_80049A00->vp, &D_8009AA90, D_80091978, 0);
    }
    menu_draw_option_strip(menu_get_stage_records_strip(), 1);
    menu_draw_help_line(text_get_string(0x15B), 1);
}
