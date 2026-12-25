/* menu_draw_split_times - Draws the first page after a run: split times and total for each player, or for one player next to the stage's record holder; in arcade races, the lap times, their total and the record. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 r, g, b, a; } Col;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 p; s16 w, h; u8 q[0x30]; s32 f38; } G;
typedef struct { u8 p[0x1C]; Rect r; } Tex;
typedef struct { u8 p[0x14]; u32 b0 : 3, mode : 7, rest : 22; } Cfg;
typedef struct { u8 name[4]; u32 a : 6, b : 1, c : 16, d : 9; } C;
typedef struct { u8 p[0x1210]; C e[3][3]; } Rec;
extern G *D_80049A00;
extern Cfg D_8004C64C;
extern u8 D_80054B6C[];
extern u8 D_8005B83C[];
extern u8 D_8005B84C[];
extern u8 D_8005B854[];
extern Col D_800D7198;
extern Col D_800D719C;
extern Col D_800D71A4;
extern u8 D_800D71C4[];
extern Rect D_800DED5C;
extern s32 D_800E11A4[];
s32 text_measure_width(s32, u8 *);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void text_set_unused_value(s32);
Rec *save_get_records_table(void);
u8 *race_get_player_driver_name(s32);
s32 race_get_arcade_level(void);
s32 race_get_arcade_race(void);
s32 race_get_lap_count(void);
s32 race_get_view_count(void);
void text_to_uppercase(u8 *);
void text_to_lowercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void gfx_draw_color_box(s32 *, Rect *, Col *, s32);
void gfx_draw_picture_part(Tex *, Rect *, Rect *, Col *, s32, s32);
Tex *menu_get_results_picture(void);
s32 race_get_current_turn(void);
s32 race_get_split_time(s32, s32);
s32 race_get_finish_time(s32);
void menu_draw_page_heading(s32, s32, u8 *, ...);
s32 race_get_final_split_number(void);
void text_format_race_time(s32, u8 *);
s32 race_get_lap_time(s32, s32);
void menu_draw_duel_split_times(void);
void menu_draw_arcade_results_title(s32);
#define TDEF t = -D_800E11A4[j] + D_800E11A4[j + 1];
#define BUF D_80054B6C
#define COL &D_800D7198
#define W(n) (D_80049A00->w * (n) / 640)
#define H(n) (D_80049A00->h * (n) / 480)
#define PUT(s, extra) text_draw_string(1, s, x, (D_8004C64C.mode == 4 ? H(230) : H(145)) + extra, col, 0x11);

static __inline__ s32 Mul(s32 a, s32 b) { return a * b; }
static __inline__ s32 Sc(s32 a, s32 b) { return a * (D_80049A00->h * b) / 480; }
void menu_draw_split_times(s32 arg0) {
    Rect r;
    s32 dy;
    u8 hl;
    Col *col;
    s32 n;
    s32 y0, x, i, j, t;

    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    dy = 0;
    y0 = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    gfx_draw_color_box(&D_80049A00->f38, &D_800DED5C, &D_800D71A4, 0);
    if (menu_get_results_picture()) {
        r.w = menu_get_results_picture()->r.w;
        r.h = menu_get_results_picture()->r.h;
        r.x = 0x1E8 - r.w;
        r.y = 0x10;
        gfx_draw_picture_part(menu_get_results_picture(), &menu_get_results_picture()->r, &r, COL, 0, 0);
    }
    if (D_8004C64C.mode == 4) {
        menu_draw_page_heading(W(30), H(67), text_get_string(0x48), 0);
        menu_draw_duel_split_times();
    } else if (D_8004C64C.mode == 5 || D_8004C64C.mode == 6 || D_8004C64C.mode == 7) {
        
        menu_draw_arcade_results_title(arg0);
        x = W(30);
        sprintf(BUF, D_8005B84C, text_get_string(0x6D));
        text_to_uppercase(BUF);
        text_draw_string(0, BUF, x, H(145) - H(50), COL, 0x11);
        x += text_measure_width(0, BUF);
        text_to_uppercase(BUF);
        sprintf(BUF, D_8005B854, save_get_records_table()->e[(u8)race_get_arcade_level()][(u8)race_get_arcade_race()].name);
        text_draw_string(0, BUF, x, H(145) - H(50), COL, 0x11);
        x += text_measure_width(0, BUF);
        text_to_uppercase(BUF);
        text_format_race_time(save_get_records_table()->e[(u8)race_get_arcade_level()][(u8)race_get_arcade_race()].c, BUF);
        text_draw_string(0, BUF, x, H(145) - H(50), COL, 0x11);
        y0 = H(10) * (10 - (u8)race_get_lap_count()) - H(18);
        if ((u8)race_get_lap_count() == 10) y0 -= H(10);
        for (i = 0; i < (u8)race_get_view_count(); i++) {
            
            x = W(30) + W(358) * i;
            if ((u8)race_get_lap_count() != 10) {
                text_draw_string(1, text_get_string(0xAC), x, H(145) + y0, COL, 0x11);
            }
            sprintf(BUF, text_get_string(0x9B), race_get_player_driver_name((u8)(race_get_current_turn() + i)));
            text_draw_string(1, BUF, x, H(145) + H(30) + y0, COL, 0x11);
            text_draw_string(1, text_get_string(0x8A), x, H(145) + H(30) * ((u8)race_get_lap_count() + 1) + y0, COL, 0x11);
            x = W(177) + W(358) * i;
            t = 0;
            for (j = 1; j < (u8)race_get_lap_count() + 1; j++) {
                text_format_race_time(race_get_lap_time(i, j), BUF);
                text_draw_string(1, BUF, x, H(145) + H(30) * j + y0, COL, 0x11);
                t += race_get_lap_time(i, j);
            }
            text_format_race_time(t, BUF);
            text_draw_string(1, BUF, x, H(145) + H(30) * j + y0, COL, 0x11);
        }
    } else {
        s32 j, t;
        menu_draw_page_heading(W(30), H(67), text_get_string(0x48), 0);
        for (i = 0; i < 2; i++) {
            
            hl = 0;
            if ((u8)race_get_view_count() == 1) hl = i == 1;
            col = hl ? &D_800D719C : &D_800D7198;
            x = W(30) + W(358) * i;
            if (race_get_final_split_number() == 2) {
                dy = -H(30);
                y0 = H(230) - H(145);
            }
            if (hl) {
                sprintf(BUF, text_get_string(0x6D));
                text_to_lowercase(BUF);
                PUT(BUF, dy + y0)
                sprintf(BUF, text_get_string(0x9B), D_800D71C4);
                PUT(BUF, H(30) + dy + y0)
            } else {
                PUT(text_get_string(0x89), dy + y0)
                sprintf(BUF, text_get_string(0x9B), race_get_player_driver_name((u8)(race_get_current_turn() + i)));
                PUT(BUF, H(30) + dy + y0)
            }
            PUT(text_get_string(0x8A), Mul(race_get_final_split_number(), D_80049A00->h * 30) / 480 + H(25) + y0)
            x = W(177) + W(358) * i;
            for (j = 0; j < race_get_final_split_number(); j++) {
                if (hl) {
                    text_format_race_time(D_800E11A4[j + 1] - D_800E11A4[j], BUF);
                } else {
                    text_format_race_time(race_get_split_time(i, j + 1) - race_get_split_time(i, j), BUF);
                }
                text_draw_string(1, BUF, x, H(145) + H(30) * j + y0, col, 0x11);
            }
            if (hl) {
                sprintf(BUF, D_8005B83C, D_800E11A4[race_get_final_split_number()] / 6000, D_800E11A4[race_get_final_split_number()] / 100 % 60, D_800E11A4[race_get_final_split_number()] % 100);
                text_draw_string(1, BUF, x, H(145) + H(30) * j + H(25) + y0, col, 0x11);
            } else {
                sprintf(BUF, D_8005B83C, race_get_finish_time(i) / 6000, race_get_finish_time(i) / 100 % 60, race_get_finish_time(i) % 100);
                text_draw_string(1, BUF, x, H(145) + H(30) * j + H(25) + y0, col, 0x11);
            }
        }
    }
    text_set_unused_value(0);
}
