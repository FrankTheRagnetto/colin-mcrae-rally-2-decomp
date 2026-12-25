/* menu_draw_sound_options - Draws the sound options page: three volumes shown as numbers from 0 to 100, and a two-way choice between stereo and mono. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 pad0[0x1C]; Rect r; } Spr;
typedef struct { s16 id; s16 x2; s16 type; u8 x6; u8 val; u8 pad8[12]; } Item;
typedef struct { u8 *title; s16 id; s8 n; s8 cur; s32 x8; u8 padC[8]; Item item[1]; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B374[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009197C[];
extern u8 D_80091980[];
extern u8 D_80091984[];
extern Rect D_8009AA90;
extern Spr *D_8009ADF8;
extern Spr *D_8009ADFC;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
void sprintf(u8 *, u8 *, u8 *, s32);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void gfx_draw_picture_part(Spr *, Rect *, Rect *, u8 *, s32, s32);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_main_strip(void *, s32, s32);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, s32, s32);
void *menu_get_main_page(void);

#define X (D_80049A00->w * 122 / 640)
#define Y (D_8009AA90.y + D_80049A00->h * 24 / 480)

void menu_draw_sound_options(Menu *arg0) {
    Rect r;
    Rect t;
    s32 y0, x, y, i, top;
    u8 *c1, *c2, *col;

    t.x = D_80049A00->w * 100 / 640;
    t.y = 0;
    t.w = D_8009ADFC->r.w;
    t.h = D_8009ADFC->r.h;
    r = t;
    top = D_80049A00->h * 46 / 480;
    y0 = (D_80049A00->h * 8 / 480 + top + D_80049A00->h * 384 / 480) / 2 - arg0->n * (D_80049A00->h * 36 / 480) / 2;
    menu_draw_elapsed_time();
    x = D_80049A00->w * 24 / 640;
    y = D_80049A00->h * 46 / 480 + 6;
    if (arg0->x8 != 0 && arg0 != menu_get_main_page()) {
        x = menu_draw_heading_trail(arg0->x8, x, y, 0, 1, 0, -1);
    }
    col = D_80091974;
    if (arg0->title != 0) {
        strcpy(D_80054B6C, arg0->title);
    } else {
        strcpy(D_80054B6C, text_get_string(arg0->id));
    }
    menu_draw_path_step(x, y, col, 1, D_80054B6C);
    if (arg0->cur == 0) {
        c2 = D_80091980;
    } else {
        c2 = D_80091984;
    }
    D_8009AA90.x = D_80049A00->w * 99 / 640;
    D_8009AA90.y = y0;
    D_8009AA90.w = D_80049A00->w * 282 / 640;
    D_8009AA90.h = 2;
    gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, c2, 0);
    for (i = 0; i < arg0->n; i++) {
        r.y = y0 + D_80049A00->h * 2 / 480 + i * (D_80049A00->h * 36 / 480) + D_80049A00->h * 18 / 480 - D_8009ADFC->r.h / 2;
        if (arg0->cur == i) {
            c1 = D_80091974;
            c2 = D_80091978;
            gfx_draw_picture_part(D_8009ADFC, &D_8009ADFC->r, &r, c1, 0, 0);
        } else {
            c1 = D_80091978;
            c2 = D_8009197C;
            gfx_draw_picture_part(D_8009ADF8, &D_8009ADF8->r, &r, c1, 0, 0);
        }
        switch (arg0->item[i].type) {
        case 0:
        case 1:
        case 2:
            sprintf(D_80054B6C, D_8005B374, text_get_string(arg0->item[i].id), arg0->item[i].val * 10);
            text_draw_string(1, D_80054B6C, X, Y, c1, 0x11);
            break;
        case 3:
            if (arg0->item[i].val == 0) {
                text_draw_string(1, text_get_string(0x63), X, Y, c1, 0x11);
                text_draw_string(1, text_get_string(0x62), D_80049A00->w * 132 / 640 + text_measure_width(1, text_get_string(0x63)), Y, c2, 0x11);
            } else {
                text_draw_string(1, text_get_string(0x63), X, Y, c2, 0x11);
                text_draw_string(1, text_get_string(0x62), D_80049A00->w * 132 / 640 + text_measure_width(1, text_get_string(0x63)), Y, c1, 0x11);
            }
            break;
        case 4:
            text_draw_string(1, text_get_string(arg0->item[i].id), X, Y, c1, 0x11);
            break;
        }
        if (arg0->cur == i + 1 || arg0->cur == i) {
            c2 = D_80091980;
        } else {
            c2 = D_80091984;
        }
        D_8009AA90.y = y0 + (i + 1) * (D_80049A00->h * 36 / 480);
        gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, c2, 0);
    }
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}
