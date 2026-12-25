/* menu_draw_own_arcade_track_records - Draws a player's own best time on each of the eight arcade tracks, with car, gearbox and a code for each; tracks not driven yet get a plain message. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 *str; s16 id; s8 u6, sel; s32 alt; } M;
typedef struct { s32 v[8]; } Tab;
typedef struct { u8 name[4]; u32 a : 6, b : 1, c : 3, d : 6, e : 16; s32 f8; } D;
typedef struct { u32 who : 6, gear : 1, set : 1, rest : 24; u32 time; } R;
typedef struct { u8 p[0x4BC]; R r[3][3]; } Rec;
extern u8 D_8005B134[];
u8 *menu_get_arcade_lap_code(s32);
void menu_draw_player_path(s32);
extern G *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B3CC[];
extern u8 D_8005B3D0[];
extern Tab D_8005B3D4;
extern Col D_80091974;
extern Col D_80091978;
extern Col D_80091984;
extern Col D_80091990;
extern Rect D_8009AA90;
u8 *car_get_model_name(s32);
Rec *save_get_player_records(s32);
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void sprintf();
void menu_draw_elapsed_time(void);
void menu_draw_help_line(u8 *, s32);
void menu_get_records_level(void);
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)

void menu_draw_own_arcade_track_records(s32 arg0) {
    Tab tab;
    s32 i, y;

    menu_get_records_level();
    tab = D_8005B3D4;
    menu_draw_elapsed_time();
    menu_draw_player_path(arg0);
    D_8009AA90.x = W(30);
    D_8009AA90.y = D_80049A00->h / 3 - H(25);
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = H(25);
    gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, &D_80091984, 1);
    y = H(160) + H(19) - H(25);
    text_draw_string(0, text_get_string(0x15C), W(100), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x154), W(265), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x155), W(385), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x15D), W(440), y, &D_80091990, 0x12);
    text_draw_string(0, text_get_string(0x159), W(540), y, &D_80091990, 0x12);
    D_8009AA90.x = W(30);
    D_8009AA90.y = D_80049A00->h / 3;
    D_8009AA90.w = D_80049A00->w - W(30) * 2;
    D_8009AA90.h = 2;
    for (i = 0; i < 8; i++) {
        u32 *t;
        R *p;
        y = H(160) + H(19) + i * H(25);
        t = &save_get_player_records(0)->r[i / 3][i % 3].time;
        p = &save_get_player_records(0)->r[i / 3][i % 3];
        text_draw_string(1, text_get_string(tab.v[i] + 0x27), W(100), y, &D_80091978, 0x12);
        if (p->set) {
            text_draw_string(1, car_get_model_name(p->who), W(265), y, &D_80091974, 0x12);
            if (p->gear) {
                text_draw_string(1, D_8005B3CC, W(385), y, &D_80091974, 0x12);
            } else {
                text_draw_string(1, D_8005B3D0, W(385), y, &D_80091974, 0x12);
            }
            sprintf(D_80054B6C, D_8005B134, *t / 6000, *t / 100 - *t / 6000 * 60, *t % 100);
            text_draw_string(3, D_80054B6C, W(440), y, &D_80091974, 0x12);
            text_draw_string(0, menu_get_arcade_lap_code(i), W(540), y, &D_80091974, 0x12);
        } else {
            text_draw_string(1, text_get_string(0x15A), D_80049A00->w / 2, y, &D_80091974, 0x12);
        }
        D_8009AA90.y = D_80049A00->h / 3 + (i + 1) * H(25);
        gfx_draw_color_box(&D_80049A00->f38, &D_8009AA90, &D_80091978, 0);
    }
    menu_draw_help_line(text_get_string(0x15B), 1);
}
