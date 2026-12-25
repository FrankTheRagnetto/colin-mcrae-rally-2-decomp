/* menu_draw_watched_driver - Draws the heading of the first page after a stage: a fixed title, a thin bar and the name of the driver whose car is being watched. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { s32 unk0; s16 w; s16 h; u8 pad[0x30]; u8 ot[4]; } Screen;
typedef struct { u32 lo : 3; u32 mode : 7; u32 hi : 22; } Conf;
extern Screen *D_80049A00;
extern Conf D_8004C660;
extern u8 D_80054B6C[];
extern u8 D_8005B834[];
extern void *D_800D7194;
extern u8 D_800D7198[];
extern void *D_800DE5D0;
extern Rect D_800DED5C;
u8 *text_get_string(s32);
void text_draw_string(s32, u8 *, s16, s16, u8 *, s32);
s32 text_measure_width(s32, u8 *);
void gfx_draw_color_box(u8 *, Rect *, u8 *, s32);
u8 race_is_shared_results_stage(void);
u8 cam_get_watched_car(s32);
u8 *race_get_knockout_short_name(void *, s32);
u8 *race_get_knockout_driver_name(void *, s32);
u8 *race_get_player_driver_name(u8);
u8 race_has_rival_cars(void);
u8 race_get_view_count(void);
s8 ai_get_computer_driver(u8);
u8 *race_get_rival_driver_name(s32);
u8 race_is_knockout_side_human(void *, s32);
s32 race_get_knockout_side_of_car(void *, s32);
u8 race_is_head_to_head_stage(void);
u8 race_get_current_turn(void);
s32 race_get_head_to_head_driver(u8, u8);
void race_write_competitor_name(s32);
s32 sys_is_debug_display_on(void);
s32 trk_get_car_route_point(void *);
s32 trk_get_route_point_count(void);
void sprintf();
void text_set_unused_value(s32);
#define PRINT(s) text_draw_string(2, (s), x, D_80049A00->h * 67 / 480, D_800D7198, 0x11)

void menu_draw_watched_driver(void) {
    s32 x;
    s32 a;
    u8 *s;

    text_draw_string(2, text_get_string(0x47), D_80049A00->w * 30 / 640, D_80049A00->h * 67 / 480, D_800D7198, 0x11);
    x = D_80049A00->w * 30 / 640 + D_80049A00->w * 8 / 640 + text_measure_width(2, text_get_string(0x47));
    D_800DED5C.x = x;
    D_800DED5C.y = D_80049A00->h * 37 / 480;
    D_800DED5C.w = 2;
    D_800DED5C.h = D_80049A00->h * 41 / 480;
    x = x + D_800DED5C.w + D_80049A00->w * 8 / 640;
    gfx_draw_color_box(D_80049A00->ot, &D_800DED5C, D_800D7198, 0);
    if (race_is_shared_results_stage()) {
        if (D_8004C660.mode == 4) {
            PRINT(race_get_knockout_short_name(D_800D7194, cam_get_watched_car(1)));
        } else {
            PRINT(race_get_player_driver_name(cam_get_watched_car(1)));
        }
    } else if (race_has_rival_cars() && race_get_view_count() == 1) {
        if (ai_get_computer_driver(cam_get_watched_car(0)) == -1) {
            PRINT(race_get_player_driver_name(cam_get_watched_car(0)));
        } else {
            PRINT(race_get_rival_driver_name(cam_get_watched_car(0)));
        }
    } else if (D_8004C660.mode == 4) {
        if (race_is_knockout_side_human(D_800D7194, race_get_knockout_side_of_car(D_800D7194, cam_get_watched_car(0)))) {
            PRINT(race_get_knockout_short_name(D_800D7194, race_get_knockout_side_of_car(D_800D7194, cam_get_watched_car(0))));
        } else {
            PRINT(race_get_knockout_driver_name(D_800D7194, race_get_knockout_side_of_car(D_800D7194, cam_get_watched_car(0))));
        }
    } else if (race_is_head_to_head_stage()) {
        race_write_competitor_name(race_get_head_to_head_driver(race_get_current_turn(), cam_get_watched_car(0)));
        PRINT(D_80054B6C);
    } else if (ai_get_computer_driver(race_get_current_turn() + cam_get_watched_car(0)) == -1) {
        PRINT(race_get_player_driver_name(race_get_current_turn() + cam_get_watched_car(0)));
    } else {
        PRINT(race_get_rival_driver_name(ai_get_computer_driver(race_get_current_turn() + cam_get_watched_car(0))));
    }
    if (sys_is_debug_display_on() != 0) {
        a = trk_get_car_route_point(D_800DE5D0);
        sprintf(D_80054B6C, D_8005B834, a, trk_get_route_point_count());
        text_draw_string(0, D_80054B6C, 24, D_80049A00->h * 460 / 480, D_800D7198, 0x21);
    }
    text_set_unused_value(0);
}
