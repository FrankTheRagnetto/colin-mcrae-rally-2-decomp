/* menu_draw_own_stage_records - Draws a player's own fastest time on every stage of the chosen country, with car, gearbox and a number code for each time; stages not driven yet get a plain message instead. */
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
typedef struct { R0 a; u32 time; } Rec;
typedef struct { u8 p[0x150]; Rec r[8][12]; } Save;
typedef struct { u8 *str; s16 id; s8 u6, sel; } M;
extern SC *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B134[];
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
Save *save_get_player_records(s32);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, RC *, u8 *, s32);
void menu_draw_player_path(M *);
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
s32 menu_get_records_level(void);
u8 *menu_get_stage_record_code(s32, s32);
void *menu_get_stage_records_strip(void);
void menu_draw_option_strip(void *, s32);
#define W(n) (D_80049A00->w * n / 640)
#define H(n) (D_80049A00->h * n / 480)

void menu_draw_own_stage_records(M *arg0) {
    s32 n, i, y;
    R0 *a;
    u32 *b;

    menu_get_records_level();
    menu_draw_elapsed_time();
    menu_draw_player_path(arg0);
    n = 10;
    if (arg0->sel & 1) n = 11;
    D_8009AA90.x = W(30);
    D_8009AA90.y = H(90) - H(25);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = H(25);
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, D_80091984, 1);
    y = H(90) + H(19) - H(25);
    text_draw_string(0, text_get_string(0x166), W(100), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), W(230), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), W(355), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x15D), W(415), y, D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x159), W(520), y, D_80091990, 0x12);
    D_8009AA90.x = W(30);
    D_8009AA90.y = H(90);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < n; i++) {
        y = H(90) + H(19) + i * H(25);
        b = &save_get_player_records(0)->r[arg0->sel][i].time;
        a = &save_get_player_records(0)->r[arg0->sel][i].a;
        sprintf(D_80054B6C, D_8005B3C4, i + 1);
        text_draw_string(3, D_80054B6C, W(100), y, D_80091978, 0x12);
        if (a->used) {
            text_draw_string(1, car_get_model_name(a->name), W(230), y, D_80091974, 0x12);
            if (a->b6) {
                text_draw_string(1, D_8005B3CC, W(355), y, D_80091974, 0x12);
            } else {
                text_draw_string(1, D_8005B3D0, W(355), y, D_80091974, 0x12);
            }
            sprintf(D_80054B6C, D_8005B134, *b / 6000, *b / 100 - *b / 6000 * 60, *b % 100);
            text_draw_string(3, D_80054B6C, W(415), y, D_80091974, 0x12);
            text_draw_string(0, menu_get_stage_record_code(arg0->sel, i), W(520), y, D_80091974, 0x12);
        } else {
            text_draw_string(1, text_get_string(0x15A), D_80049A00->w / 2, y, D_80091974, 0x12);
        }
        D_8009AA90.y = H(90) + (i + 1) * H(25);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, D_80091978, 0);
    }
    menu_draw_option_strip(menu_get_stage_records_strip(), 1);
    menu_draw_help_line(text_get_string(0x15B), 1);
}
