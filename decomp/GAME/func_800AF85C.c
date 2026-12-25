/* menu_draw_rally_points - Draws the scrolling table of championship points earned in the rally just finished: position, driver, car and points, with the top six set apart. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
typedef struct { u8 p[0x1B]; u8 sel; } Menu;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B864[];
extern u8 D_800D7198[];
extern u8 D_800D71A0[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
extern s32 D_800E11D0;
extern s32 D_800E11D4;
extern u8 D_800E11D8;
extern u8 D_800E11D9;
u8 *car_get_model_name(u8);
void text_set_unused_value(s32);
u8 race_get_player_count(void);
u8 *race_get_player_driver_name(u8);
u8 race_get_player_car(u8);
u8 track_get_rally(void);
u8 *race_get_rival_driver_name(s32);
u8 car_get_rival_car(s32);
s32 race_get_rally_driver_at_place(s32);
s32 race_get_rally_place(s32);
s32 race_get_last_rally_points(s32, u8);
void text_to_uppercase(u8 *);
void sprintf(u8 *, u8 *, ...);
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void menu_draw_position_box_outline(s32, s32);
void menu_fill_position_box(s32);
void menu_draw_top_six_line(s32);
void menu_draw_page_heading(s32, s32, u8 *, u8 *, u8 *, s32);
s32 race_get_player_competitor_number(s32);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

void menu_draw_rally_points(Menu *arg0) {
    s32 i, k, row, id, pts;
    s32 x = X(30);
    s32 n = 6;
    u8 found;

    if (D_800E11D9 | D_800E11D8) n = 5;
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    menu_draw_page_heading(x, Y(67), text_get_string(track_get_rally()), text_get_string(0x41), text_get_string(0x8D), 0);
    for (i = 0; i < n; i++) {
        if (D_800E11D8) {
            i++;
            row = i + arg0->sel - 1;
        } else if (D_800E11D9) {
            i++;
            row = i + arg0->sel;
        } else {
            row = i + arg0->sel;
        }
        if (row < 6 |\
| arg0->sel >= 6) D_800E11D4 = 0;
        else D_800E11D4 = Y(10);
        id = race_get_rally_driver_at_place(row);
        pts = race_get_last_rally_points(id, track_get_rally());
        found = 0;
        for (k = 0; k < race_get_player_count(); k++) {
            if (race_get_rally_place(race_get_player_competitor_number(k)) == row) {
                found = 1;
                break;
            }
        }
        if (found) strcpy(D_80054B6C, race_get_player_driver_name(k));
        else strcpy(D_80054B6C, race_get_rival_driver_name(id));
        text_draw_string(1, D_80054B6C, X(92), D_800E11D4 + (Y(128) - Y(8) + Y(52) * i - D_800E11D0), D_800D7198, 9);
        sprintf(D_80054B6C, D_8005B864, pts);
        text_draw_string(1, D_80054B6C, X(542), D_800E11D4 + (Y(128) - Y(8) + Y(52) * i - D_800E11D0), D_800D7198, 9);
        if (found) {
            strcpy(D_80054B6C, car_get_model_name(race_get_player_car(k)));
            text_to_uppercase(D_80054B6C);
            D_800DED5C.y = D_800E11D4 + (Y(128) + Y(52) * i - D_800E11D0) - 1;
            D_800DED5C.h = Y(165) - Y(128) + 1;
            D_800DED5C.x = X(32);
            D_800DED5C.w = X(66) - X(32);
            gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A0, 0);
        } else {
            if (row < 6) menu_fill_position_box(i);
            strcpy(D_80054B6C, car_get_model_name(car_get_rival_car(id)));
            text_to_uppercase(D_80054B6C);
            menu_draw_position_box_outline(i, 0);
        }
        text_draw_string(0, D_80054B6C, X(92), D_800E11D4 + (Y(165) + Y(52) * i - D_800E11D0), D_800D7198, 0x21);
        sprintf(D_80054B6C, D_8005B864, row + 1);
        text_draw_string(1, D_80054B6C, X(32) + (X(66) - X(32)) / 2, D_800E11D4 + (Y(128) + Y(52) * i + (Y(165) - Y(128)) / 2 + Y(8) - D_800E11D0), D_800D7198, 0x12);
        if (row == 5 && arg0->sel != 0) menu_draw_top_six_line(i);
        if (D_800E11D8 || D_800E11D9) i--;
    }
    text_set_unused_value(0);
}
