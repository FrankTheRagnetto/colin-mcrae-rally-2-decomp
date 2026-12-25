/* menu_draw_own_championship_record - Draws a player's own best championship result at the chosen difficulty: car, gearbox, final place, points and a number code for that result, or a plain message if there is none yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } RC;
typedef struct {
    u8 p0[0x4];
    s16 w;
    s16 h;
    u8 p1[0x30];
    s32 f38;
} SC;
typedef struct { u32 name : 6; u32 b6 : 1; u32 used : 1; u32 b8 : 24; } R0;
typedef struct { u32 lvl : 4; u32 b4 : 2; u32 pct : 8; u32 b14 : 18; } R1;
typedef struct { R0 a; R1 b; s32 c, d; } Rec;
extern SC *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B3C4[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern u8 D_80091974[];
extern u8 D_80091978[];
extern u8 D_80091984[];
extern u8 D_80091990[];
extern RC D_8009AA90;
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
u8 *car_get_model_name(s32);
Rec *save_get_player_records(s32);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, RC *, u8 *, s32);
void menu_draw_player_path(s32);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
s32 menu_get_records_level(void);
u8 *menu_get_championship_record_code(s32);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_own_championship_record(s32 arg0) {
    s32 sel = menu_get_records_level();
    s32 y;
    R0 *a;
    R1 *b;
    Rec *r;

    menu_draw_elapsed_time();
    menu_draw_player_path(arg0);
    switch (sel) {
    case 0:
        text_draw_string(2, text_get_string(0x150), D_80049A00->w / 2, H(100), D_80091974, 0xA);
        break;
    case 1:
        text_draw_string(2, text_get_string(0x151), D_80049A00->w / 2, H(100), D_80091974, 0xA);
        break;
    case 2:
        text_draw_string(2, text_get_string(0x152), D_80049A00->w / 2, H(100), D_80091974, 0xA);
        break;
    }
    D_8009AA90.x = W(30);
    D_8009AA90.y = H(200) - H(25);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = H(25);
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, D_80091984, 1);
    y = H(200) + H(19) - H(25);
    text_draw_string(0, text_get_string(0x154), W(180), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), W(310), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x156), W(370), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x157), W(435), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x159), W(520), y, D_80091990, 0x12);
    D_8009AA90.x = W(30);
    D_8009AA90.y = H(200);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = 2;
    y = H(200) + H(19);
    r = save_get_player_records(0) + sel;
    if (r->a.used) {
        b = &save_get_player_records(0)[sel].b;
        a = &save_get_player_records(0)[sel].a;
        text_draw_string(1, car_get_model_name(a->name), W(180), y, D_80091974, 0x12);
        if (a->b6) {
            text_draw_string(1, D_8005B3CC, W(310), y, D_80091974, 0x12);
        } else {
            text_draw_string(1, D_8005B3D0, W(310), y, D_80091974, 0x12);
        }
        sprintf(D_80054B6C, D_8005B3C4, b->lvl + 1);
        text_draw_string(3, D_80054B6C, W(370), y, D_80091974, 0x12);
        sprintf(D_80054B6C, D_8005B3C4, b->pct);
        text_draw_string(3, D_80054B6C, W(435), y, D_80091974, 0x12);
        text_draw_string(0, menu_get_championship_record_code(sel), W(520), y, D_80091974, 0x12);
    } else {
        text_draw_string(1, text_get_string(0x15A), D_80049A00->w / 2, y, D_80091974, 0x12);
    }
    D_8009AA90.y = H(200) + H(25);
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, D_80091978, 0);
    menu_draw_help_line(text_get_string(0x158), 1);
}
