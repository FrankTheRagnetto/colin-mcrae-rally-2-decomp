/* menu_draw_rally_standings - Draws the scrolling overall table of the rally: 16 drivers ranked by total time over the stages driven so far, with car and time, the top six set apart. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B864[];
extern u8 D_800D7198[];
extern u8 D_800D71A0[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
extern u8 D_800E119D;
extern u8 D_800E119E;
extern s32 D_800E11D0;
extern s32 D_800E11D4;
extern u8 D_800E11D8;
extern u8 D_800E11D9;
typedef struct { u8 pad[0x1B]; u8 first; } Menu;
s32 car_get_model_name(s32);
void text_set_unused_value(s32);
u8 *race_get_player_driver_name(u8);
u8 race_get_player_car(u8);
u8 *race_get_rival_driver_name(s32);
u8 car_get_rival_car(s32);
void text_to_uppercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void menu_draw_position_box_outline(s32, s32);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

u8 race_get_player_count(void);
u8 track_get_rally(void);
s32 race_get_rally_driver_at_place(s32);
s32 race_get_rally_place(s32);
s32 race_get_rally_time_at_place(s32);
void menu_fill_position_box(s32);
void menu_draw_top_six_line(s32);
void menu_draw_page_heading();
void text_format_race_time(s32, u8 *);
#define YY(e) (D_800E11D4 + ((e) - D_800E11D0))

static inline void clear(void) {
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
}

void menu_draw_rally_standings(Menu *arg0) {
    s32 i, k, idx, id, n, time, x;
    u8 found;

    x = X(30);
    n = 6;
    if (D_800E11D9 | D_800E11D8) {
        n = 5;
    }
    clear();
    if (D_800E119D != 0 && D_800E119E != 0) {
        menu_draw_page_heading(x, Y(67), text_get_string(track_get_rally()), text_get_string(0x41), text_get_string(0xD8), 0);
    } else {
        menu_draw_page_heading(x, Y(67), text_get_string(track_get_rally()), text_get_string(0x41), 0);
    }
    for (i = 0; i < n; i++) {
        if (D_800E11D8) {
            i++;
            idx = i + arg0->first - 1;
        } else if (D_800E11D9) {
            i++;
            idx = i + arg0->first;
        } else {
            idx = i + arg0->first;
        }
        if (idx < 6 || arg0->first >= 6) {
            D_800E11D4 = 0;
        } else {
            D_800E11D4 = Y(10);
        }
        id = race_get_rally_driver_at_place(idx);
        time = race_get_rally_time_at_place(idx);
        found = 0;
        for (k = 0; k < race_get_player_count(); k++) {
            if (race_get_rally_place(15 - k) == idx) {
                found = 1;
                break;
            }
        }
        if (found) {
            strcpy(D_80054B6C, race_get_player_driver_name(k));
        } else {
            strcpy(D_80054B6C, race_get_rival_driver_name(id));
        }
        text_draw_string(1, D_80054B6C, X(92), YY(Y(128) - Y(8) + Y(52) * i), D_800D7198, 9);
        text_format_race_time(time, D_80054B6C);
        text_draw_string(1, D_80054B6C, X(542), YY(Y(128) - Y(8) + Y(52) * i), D_800D7198, 9);
        if (found) {
            strcpy(D_80054B6C, (u8 *)car_get_model_name(race_get_player_car(k)));
            text_to_uppercase(D_80054B6C);
            D_800DED5C.y = YY(Y(128) + Y(52) * i) - 1;
            D_800DED5C.h = Y(165) - Y(128) + 1;
            D_800DED5C.x = X(32);
            D_800DED5C.w = X(66) - X(32);
            gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A0, 0);
        } else {
            if (idx < 6) {
                menu_fill_position_box(i);
            }
            strcpy(D_80054B6C, (u8 *)car_get_model_name(car_get_rival_car(id)));
            text_to_uppercase(D_80054B6C);
            menu_draw_position_box_outline(i, 0);
        }
        text_draw_string(0, D_80054B6C, X(92), YY(Y(165) + Y(52) * i), D_800D7198, 0x21);
        sprintf(D_80054B6C, D_8005B864, idx + 1);
        text_draw_string(1, D_80054B6C, X(32) + (X(66) - X(32)) / 2, YY(Y(128) + Y(52) * i + (Y(165) - Y(128)) / 2 + Y(8)), D_800D7198, 0x12);
        if (idx == 5 && arg0->first != 0) {
            menu_draw_top_six_line(i);
        }
        if (D_800E11D8 || D_800E11D9) {
            i--;
        }
    }
    text_set_unused_value(0);
}
