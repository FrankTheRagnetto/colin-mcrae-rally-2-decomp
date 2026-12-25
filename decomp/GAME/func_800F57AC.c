/* menu_draw_arcade_standings - Draws the arcade championship table after a race: place, driver, car and points for everyone, with the number of races won shown when two drivers are level on points. */
typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { u8 pad0[4]; s16 w, h; u8 pad8[0x30]; u8 list[4]; } Scr;
extern Scr *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B864[];
extern u8 D_8005B874[];
extern u8 D_8005B8C6[];
extern u8 D_800D7198[];
extern u8 D_800D71A0[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
extern u8 D_800E11E4[];
s32 car_get_model_name(s32);
void text_set_unused_value(s32);
u8 *race_get_player_driver_name(u8);
u8 race_get_player_car(u8);
u8 race_get_arcade_level(void);
u8 race_get_view_count(void);
u8 *race_get_rival_driver_name(s32);
u8 car_get_rival_car(s32);
s32 race_get_arcade_driver_at_place(s32);
s32 race_get_arcade_points(s32);
s32 race_get_arcade_wins(s32);
u8 *text_format(u8 *, s32);
void text_to_uppercase(u8 *);
void sprintf();
u8 *text_get_string(s32);
void strcpy(u8 *, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 race_get_car_count(void);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
void menu_draw_position_box_outline(s32, s32);
void menu_draw_page_heading(s32, s32, u8 *, u8 *, u8 *, s32);
#define X(n) (D_80049A00->w * (n) / 640)
#define Y(n) (D_80049A00->h * (n) / 480)

static inline void clear(void) {
    D_800DED5C.x = 0;
    D_800DED5C.y = 0;
    D_800DED5C.w = D_80049A00->w;
    D_800DED5C.h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A4, 0);
}

void menu_draw_arcade_standings(void) {
    s32 i, j, id;
    u8 human, same;u8 *fl;

    clear();
    fl = D_8005B8C6;
    menu_draw_page_heading(X(30), Y(67), text_format(text_get_string(0x43), 0x62 - race_get_arcade_level()), text_get_string(0x42), text_get_string(0x8D), 0);
    for (i = 0; i < race_get_car_count(); i++) {
        D_800E11E4[i] = race_get_arcade_points(race_get_arcade_driver_at_place(i));
    }
    for (i = 0; i < race_get_car_count(); i++) {
        same = 0;
        id = race_get_arcade_driver_at_place(i);
        human = id < race_get_view_count();
        if (human) {
            strcpy(D_80054B6C, race_get_player_driver_name(id));
        } else {
            strcpy(D_80054B6C, race_get_rival_driver_name(id));
        }
        text_draw_string(1, D_80054B6C, X(92), Y(128) - Y(8) + Y(52) * i, D_800D7198, 9);
        sprintf(D_80054B6C, D_8005B864, race_get_arcade_points(id));
        text_draw_string(1, D_80054B6C, X(542), Y(128) - Y(8) + Y(52) * i, D_800D7198, 9);
        if (*fl != 0 && D_800E11E4[i] != 0) {
            for (j = 0; j < race_get_car_count(); j++) {
                if (j != i && D_800E11E4[i] == D_800E11E4[j]) {
                    if (race_get_arcade_wins(id) == 1) {
                        sprintf(D_80054B6C, text_get_string(0xB8), race_get_arcade_wins(id));
                    } else {
                        sprintf(D_80054B6C, text_get_string(0xB6), race_get_arcade_wins(id));
                    }
                    text_draw_string(1, D_80054B6C, X(510), Y(128) - Y(8) + Y(52) * i, D_800D7198, 0xC);
                    if (i > 0 && race_get_arcade_wins(race_get_arcade_driver_at_place(i - 1)) == race_get_arcade_wins(id) && D_800E11E4[i - 1] == D_800E11E4[i]) {
                        same = 1;
                    }
                    break;
                }
            }
        }
        if (human) {
            strcpy(D_80054B6C, (u8 *)car_get_model_name(race_get_player_car(id)));
            text_to_uppercase(D_80054B6C);
            D_800DED5C.y = Y(128) + Y(52) * i - 1;
            D_800DED5C.h = Y(165) - Y(128) + 1;
            D_800DED5C.x = X(32);
            D_800DED5C.w = X(66) - X(32);
            gfx_draw_color_box(D_80049A00->list, &D_800DED5C, D_800D71A0, 0);
        } else {
            strcpy(D_80054B6C, (u8 *)car_get_model_name(car_get_rival_car(id)));
            text_to_uppercase(D_80054B6C);
            menu_draw_position_box_outline(i, 0);
        }
        text_draw_string(0, D_80054B6C, X(92), Y(165) + Y(52) * i, D_800D7198, 0x21);
        if (same) {
            sprintf(D_80054B6C, D_8005B874);
        } else {
            sprintf(D_80054B6C, D_8005B864, i + 1);
        }
        text_draw_string(1, D_80054B6C, X(32) + (X(66) - X(32)) / 2, Y(128) + Y(52) * i + (Y(165) - Y(128)) / 2 + Y(8), D_800D7198, 0x12);
    }
    text_set_unused_value(0);
}
