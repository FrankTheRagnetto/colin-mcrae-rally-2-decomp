/* menu_draw_race_results_table - Draws the table of finishers after an arcade race: place, driver, car, and the time, or the points won, the time gap or the laps led, depending on the page and the rules. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
extern Screen *D_80049A00;
extern u8 D_80054B6C[];
extern u8 D_8005B864[];
extern u8 D_8005B874[];
extern u8 D_8005B8B0[];
extern u8 D_8005B8B8[];
extern void *D_800D718C;
extern u8 D_800D7198[];
extern u8 D_800D71A0[];
extern u8 D_800D71A4[];
extern Rect D_800DED5C;
extern u8 D_800E0324[];
void text_set_unused_value(s32);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
void menu_draw_arcade_results_title(s32);
u8 race_get_car_count(void);
s32 race_get_finisher_at_place(s32);
s32 race_get_finish_time(s32);
u8 race_get_view_count(void);
u8 *race_get_player_driver_name(u8);
u8 *race_get_rival_driver_name(s32);
void strcpy(u8 *, u8 *);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 race_get_arcade_points_for_place(s32);
void sprintf();
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
s32 race_get_winning_time_gap(void);
void text_format_race_time(s32, u8 *);
s32 race_get_laps_led(s32);
u8 race_get_player_car(u8);
u8 *car_get_model_name(u8);
u8 car_get_rival_car(s32);
void text_to_uppercase(u8 *);
void menu_draw_position_box_outline(s32, s32);
#define PX(n) (D_80049A00->w * (n) / 640)
#define PY(n) (D_80049A00->h * (n) / 480)

void menu_draw_race_results_table(s32 arg0) {
    u8 buf[16];
    u8 human;
    s32 i;
    s32 id;
    s32 time;
    s32 font;
    Rect *rp;

    rp = &D_800DED5C;
    rp->x = 0;
    rp->y = 0;
    rp->w = D_80049A00->w;
    rp->h = D_80049A00->h;
    text_set_unused_value(0);
    gfx_draw_color_box(D_80049A00->ot, rp, D_800D71A4, 0);
    gfx_draw_color_box(D_80049A00->ot, rp, D_800D71A4, 0);
    menu_draw_arcade_results_title(arg0);
    for (i = 0; i < race_get_car_count(); i++) {
        id = race_get_finisher_at_place(i);
        time = race_get_finish_time(id);
        human = id < race_get_view_count();
        if (human) {
            strcpy(D_80054B6C, race_get_player_driver_name(id));
        } else {
            strcpy(D_80054B6C, race_get_rival_driver_name(id));
        }
        text_draw_string(1, D_80054B6C, PX(92), PY(128) - PY(8) + PY(52) * i, D_800D7198, 9);
        font = 9;
        if (D_800D718C == D_800E0324) {
            sprintf(D_80054B6C, D_8005B864, race_get_arcade_points_for_place(i));
        } else if (race_is_duel_rule_on() && (race_get_duel_rule() == 1 || race_get_duel_rule() == 2)) {
            if (race_get_duel_rule() == 1) {
                font = 12;
                if (i == 0) {
                    text_format_race_time(time - race_get_winning_time_gap() * 100, D_80054B6C);
                } else {
                    text_format_race_time(race_get_winning_time_gap() * 100, buf);
                    sprintf(D_80054B6C, D_8005B8B0, buf);
                }
            } else {
                sprintf(D_80054B6C, D_8005B8B8, race_get_laps_led(id));
            }
        } else {
            text_format_race_time(time, D_80054B6C);
        }
        text_draw_string(1, D_80054B6C, PX(542), PY(128) - PY(8) + PY(52) * i, D_800D7198, font);
        if (human) {
            strcpy(D_80054B6C, car_get_model_name(race_get_player_car(id)));
            text_to_uppercase(D_80054B6C);
            D_800DED5C.y = PY(128) + PY(52) * i - 1;
            D_800DED5C.h = PY(165) - PY(128) + 1;
            D_800DED5C.x = PX(32);
            D_800DED5C.w = PX(66) - PX(32);
            gfx_draw_color_box(D_80049A00->ot, &D_800DED5C, D_800D71A0, 0);
        } else {
            strcpy(D_80054B6C, car_get_model_name(car_get_rival_car(id)));
            text_to_uppercase(D_80054B6C);
            menu_draw_position_box_outline(i, 0);
        }
        text_draw_string(0, D_80054B6C, PX(92), PY(165) + PY(52) * i, D_800D7198, 0x21);
        if (race_get_duel_rule() != 1 && race_get_duel_rule() != 2) {
            if (race_get_finish_time(race_get_finisher_at_place(i)) == race_get_finish_time(race_get_finisher_at_place(i - 1))) {
                sprintf(D_80054B6C, D_8005B874, i + 1);
            } else {
                sprintf(D_80054B6C, D_8005B864, i + 1);
            }
        } else {
            sprintf(D_80054B6C, D_8005B864, i + 1);
        }
        text_draw_string(1, D_80054B6C, PX(32) + (PX(66) - PX(32)) / 2, PY(128) + PY(52) * i + (PY(165) - PY(128)) / 2 + PY(8), D_800D7198, 0x12);
    }
    text_set_unused_value(0);
}
