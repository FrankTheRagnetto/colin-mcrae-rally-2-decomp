/* menu_draw_rally_records - Draws the records page for whole rallies: the five best results in the chosen country and difficulty, with name, car, gearbox, final place and total time. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { u8 name[4]; u32 who:6; u32 kind:1; u32 car:4; u32 rest:21; u32 x8; } Rec;
typedef struct { Rec best[3][5]; Rec rec[1][3][5]; } Save;
typedef struct { u8 *title; s16 id; s8 n; s8 idx; s32 x8; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B134[];
extern u8 D_8005B3C4[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091984[];
extern u8 D_80091990[];
extern Rect D_8009AA90;
u8 *car_get_model_name(s32);
Save *save_get_records_table(void);
u8 *text_get_string(s32);
u8 *strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void sprintf();
void menu_draw_option_strip(void *, s32);
void *menu_get_rally_records_strip(void);
void menu_draw_path_step(s32, s32, u8 *, s32, u8 *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
s32 menu_draw_heading_trail(s32, s32, s32, s32, s32, s32, s32);
s32 menu_get_records_level(void);
void *menu_get_main_page(void);

void menu_draw_rally_records(Menu *arg0) {
    s32 sel, x, y, y2, i;
    u8 *col;
    Rec *r;

    sel = menu_get_records_level();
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
    switch (sel) {
    case 0:
        text_draw_string(2, text_get_string(0x150), D_80049A00->w / 2, D_80049A00->h * 100 / 480, D_80091974, 10);
        break;
    case 1:
        text_draw_string(2, text_get_string(0x151), D_80049A00->w / 2, D_80049A00->h * 100 / 480, D_80091974, 10);
        break;
    case 2:
        text_draw_string(2, text_get_string(0x152), D_80049A00->w / 2, D_80049A00->h * 100 / 480, D_80091974, 10);
        break;
    }
    D_8009AA90.x = D_80049A00->w * 30 / 640;
    D_8009AA90.y = D_80049A00->h * 200 / 480 - D_80049A00->h * 25 / 480;
    D_8009AA90.w = D_80049A00->w - D_80049A00->w * 30 / 640 * 2;
    D_8009AA90.h = D_80049A00->h * 25 / 480;
    gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_80091984, 1);
    y2 = D_80049A00->h * 200 / 480 + D_80049A00->h * 19 / 480 - D_80049A00->h * 25 / 480;
    text_draw_string(0, text_get_string(0x153), D_80049A00->w * 140 / 640, y2, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), D_80049A00->w * 270 / 640, y2, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), D_80049A00->w * 395 / 640, y2, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x156), D_80049A00->w * 445 / 640, y2, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x15D), D_80049A00->w * 520 / 640, y2, D_80091990, 0x12);
    D_8009AA90.x = D_80049A00->w * 30 / 640;
    D_8009AA90.y = D_80049A00->h * 200 / 480;
    D_8009AA90.w = D_80049A00->w - D_80049A00->w * 30 / 640 * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < 5; i++) {
        y2 = D_80049A00->h * 200 / 480 + D_80049A00->h * 19 / 480 + i * (D_80049A00->h * 25 / 480);
        r = &save_get_records_table()->rec[arg0->idx][sel][i];
        sprintf(D_80054B6C, D_8005B3C4, i + 1);
        text_draw_string(3, D_80054B6C, D_80049A00->w * 100 / 640, y2, D_80091978, 0x12);
        text_draw_string(1, r->name, D_80049A00->w * 140 / 640, y2, D_80091974, 0x12);
        text_draw_string(1, car_get_model_name(r->who), D_80049A00->w * 270 / 640, y2, D_80091974, 0x12);
        if (r->kind) {
            text_draw_string(1, D_8005B3CC, D_80049A00->w * 395 / 640, y2, D_80091974, 0x12);
        } else {
            text_draw_string(1, D_8005B3D0, D_80049A00->w * 395 / 640, y2, D_80091974, 0x12);
        }
        sprintf(D_80054B6C, D_8005B3C4, r->car + 1);
        text_draw_string(3, D_80054B6C, D_80049A00->w * 445 / 640, y2, D_80091974, 0x12);
        sprintf(D_80054B6C, D_8005B134, r->x8 / 6000, r->x8 / 100 - r->x8 / 6000 * 60, r->x8 % 100);
        text_draw_string(3, D_80054B6C, D_80049A00->w * 520 / 640, y2, D_80091974, 0x12);
        D_8009AA90.y = D_80049A00->h * 200 / 480 + (i + 1) * (D_80049A00->h * 25 / 480);
        gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_80091978, 0);
    }
    menu_draw_option_strip(menu_get_rally_records_strip(), 1);
    menu_draw_help_line(text_get_string(0x158), 1);
}
