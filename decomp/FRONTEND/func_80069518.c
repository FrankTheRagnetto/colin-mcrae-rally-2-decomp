/* menu_draw_driver_details - Draws the first player's personal details: two names and a date with day, month and year. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s32 f0; s16 w, h; } Scr;
typedef struct { u8 p[4]; s16 f4; } Menu;
typedef struct { u32 year : 8; u32 mon : 4; u32 b12 : 4; u32 day : 5; u32 b21 : 11; } Date;
typedef struct { u8 p[0x10]; u8 name[4]; Date d; u8 p2[4]; u8 name2[8]; } Rec;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B144[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_8009ACF8[];
u8 *race_get_player_driver_name(s32);
Rec *save_get_player_profile(s32);
u8 *text_get_string();
u8 *strcpy(u8 *, u8 *);
s32 menu_draw_path_step(s32, s32, u8 *, u8, u8 *);
void menu_draw_elapsed_time(void);
void *menu_get_main_page(void);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);

void menu_draw_driver_details(Menu *arg0) {
    u8 *str[4];
    s32 y = D_80049A00->h / 4;
    s32 i, x, yy, y2, y3;
    u8 last;
    u8 *col;
    u8 **p;
    Rec *r;

    str[0] = text_get_string(0xB);
    str[1] = text_get_string(0x59);
    str[2] = race_get_player_driver_name(0);
    str[3] = text_get_string(arg0->f4);
    yy = D_80049A00->h * 0x2E / 480 + 6;
    x = D_80049A00->w * 0x18 / 640;
    p = str;
    for (i = 0; i < 4;) {
        last = i == 3;
        col = last ? D_80091974 : D_80091978;
        strcpy(D_8009ACF8, p[i]);i++;
        x = menu_draw_path_step(x, yy, col, last, D_8009ACF8);
    }
    r = save_get_player_profile(0);
    menu_draw_elapsed_time();
    text_draw_string(1, text_get_string(0x7E), D_80049A00->w * 0x32 / 640, y, D_80091978, 9);
    text_draw_string(1, r->name, D_80049A00->w * 0x3C / 640, y + 0x14, D_80091974, 9);
    y2 = y + 0x1E;
    y = y2 + D_80049A00->h * 0x24 / 480;
    text_draw_string(1, text_get_string(0x7F, y2), D_80049A00->w * 0x32 / 640, y, D_80091978, 9);
    text_draw_string(1, r->name2, D_80049A00->w * 0x3C / 640, y + 0x14, D_80091974, 9);
    y3 = y + 0x1E;
    y = y3 + D_80049A00->h * 0x24 / 480;
    text_draw_string(1, text_get_string(0x80, y3), D_80049A00->w * 0x32 / 640, y, D_80091978, 9);
    sprintf(D_80054B6C, D_8005B144, r->d.day, r->d.mon, r->d.year + 0x73A);
    text_draw_string(1, D_80054B6C, D_80049A00->w * 0x3C / 640, y + 0x14, D_80091974, 9);
    menu_draw_main_strip(menu_get_main_page(), 0, 0);
}
