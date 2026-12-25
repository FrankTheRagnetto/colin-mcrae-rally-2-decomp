/* menu_draw_own_arcade_records - Draws a player's own best arcade championship result for the chosen race group and difficulty: car, gearbox, final place, points and a code for it, or a plain message if there is none yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 x38[4]; } Scr;
typedef struct { s32 w[8]; } Tab;
typedef struct { u32 name:6; u32 kind:1; u32 used:1; u32 rest:24; } RecA;
typedef struct { u32 lo:3; u32 mid:2; u32 hi:6; u32 rest:21; } RecB;
typedef struct { RecA a; RecB b; u32 c; } Rec;
typedef struct { u8 pad0[0x450]; Rec rec[1][3]; } Save;
typedef struct { u8 pad0[7]; s8 idx; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B3C4[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern Tab D_8005B3D4;
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091984[];
extern u8 D_80091990[];
extern Rect D_8009AA90;
u8 *car_get_model_name(s32);
Save *save_get_player_records(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void sprintf(u8 *, u8 *, s32);
void menu_draw_option_strip(void *, s32);
void menu_draw_player_path(Menu *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void *menu_get_arcade_records_strip(void);
s32 menu_get_records_level(void);
u8 *menu_get_arcade_record_code(s32, s32);

void menu_draw_own_arcade_records(Menu *arg0) {
    Tab tab;
    s32 sel;
    s32 y;
    RecB *b;
    RecA *a;

    sel = menu_get_records_level();
    tab = D_8005B3D4;
    menu_draw_elapsed_time();
    menu_draw_player_path(arg0);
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
    y = D_80049A00->h * 200 / 480 + D_80049A00->h * 19 / 480 - D_80049A00->h * 25 / 480;
    text_draw_string(0, text_get_string(0x154), D_80049A00->w * 190 / 640, y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), D_80049A00->w * 330 / 640, y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x157), D_80049A00->w * 430 / 640, y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x156), D_80049A00->w * 380 / 640, y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x159), D_80049A00->w * 510 / 640, y, D_80091990, 0x12);
    D_8009AA90.x = D_80049A00->w * 30 / 640;
    D_8009AA90.y = D_80049A00->h * 200 / 480;
    D_8009AA90.w = D_80049A00->w - D_80049A00->w * 30 / 640 * 2;
    D_8009AA90.h = 2;
    y = D_80049A00->h * 200 / 480 + D_80049A00->h * 19 / 480;
    b = &save_get_player_records(0)->rec[arg0->idx][sel].b;
    a = &save_get_player_records(0)->rec[arg0->idx][sel].a;
    if (a->used) {
        text_draw_string(1, car_get_model_name(a->name), D_80049A00->w * 190 / 640, y, D_80091974, 0x12);
        if (a->kind) {
            text_draw_string(1, D_8005B3CC, D_80049A00->w * 330 / 640, y, D_80091974, 0x12);
        } else {
            text_draw_string(1, D_8005B3D0, D_80049A00->w * 330 / 640, y, D_80091974, 0x12);
        }
        sprintf(D_80054B6C, D_8005B3C4, b->hi);
        text_draw_string(3, D_80054B6C, D_80049A00->w * 430 / 640, y, D_80091974, 0x12);
        sprintf(D_80054B6C, D_8005B3C4, b->lo + 1);
        text_draw_string(3, D_80054B6C, D_80049A00->w * 380 / 640, y, D_80091974, 0x12);
        text_draw_string(0, menu_get_arcade_record_code(arg0->idx, sel), D_80049A00->w * 510 / 640, y, D_80091974, 0x12);
    } else {
        text_draw_string(1, text_get_string(0x15A), D_80049A00->w / 2, y, D_80091974, 0x12);
    }
    D_8009AA90.y = D_80049A00->h * 200 / 480 + D_80049A00->h * 25 / 480;
    gfx_draw_color_box(D_80049A00->x38, &D_8009AA90, D_80091978, 0);
    menu_draw_option_strip(menu_get_arcade_records_strip(), 1);
    menu_draw_help_line(text_get_string(0x158), 1);
}
