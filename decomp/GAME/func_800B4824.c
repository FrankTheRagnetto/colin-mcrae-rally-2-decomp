/* hud_draw_race_info - Draws one player's race information: messages such as a new best lap, then the parts switched on in the options: times to beat or positions, the clock panel and the time gap at checkpoints. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 x, y, w, h; } R;
typedef struct { u8 c[4]; } Col;
extern u8 D_80054B6C[];
extern Col D_8005B8D0;
extern u8 D_8005B8E4[];
extern u8 D_800D722C[];
extern u8 D_800D7238[];
extern u8 D_800E146C[];
extern u8 D_800E1470[];
extern u8 D_800E14B0[];
extern u8 D_800E14D0[];
u8 race_get_game_mode(void);
u8 race_is_taking_turns(void);
u8 gfx_is_split_stacked(void);
u8 *save_get_player_race_display(u8);
u8 race_is_knockout_human_duel(void);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
s32 sys_is_debug_display_on(void);
u8 *text_get_string(s32);
u8 race_get_current_turn(void);
s32 race_get_clock(void);
s32 car_get(s32);
u8 race_has_car_finished(s32);
s32 trk_get_car_route_point(s32);
s32 trk_get_route_point_count(void);
R *gfx_get_view_area(s32);
u8 race_is_duel_decided(void);
s32 race_get_finish_place(s32);
void hud_unused_head_to_head_panel(s32, R *);
void hud_draw_best_times_panel(s32, R *);
void hud_draw_nearby_rankings(s32, R *);
void hud_draw_arcade_panel(s32, R *);
void hud_draw_clock_panel(s32, R *);
void hud_draw_stage_map(s32, R *);
void hud_draw_split_gap(s32, R *);
s32 sprintf(u8 *, u8 *, ...);
void text_draw_string(s32, u8 *, s16, s16, Col *, s32);
void hud_draw_message(u8 *, u8 *, s32, s32, s32, s32);

static __inline__ u8 single(void) {
    if (race_get_view_count() < 2 || race_is_taking_turns() || race_get_game_mode() == 4) {
        if (!race_is_knockout_human_duel()) {
            return 0;
        }
    }
    return 1;
}

void hud_draw_race_info(s32 arg0) {
    Col c = D_8005B8D0;
    R r = *gfx_get_view_area(arg0);
    s32 a, b;
    R *pr = &r;
    Col *pc = &c;

    if (sys_is_debug_display_on()) {
        a = trk_get_car_route_point(car_get(arg0));
        b = trk_get_route_point_count();
        sprintf(D_80054B6C, D_8005B8E4, a, b, race_get_clock() / 100);
        text_draw_string(0, D_80054B6C, 0x18, pr->y + pr->h, pc, 0x21);
    }
    if (race_is_duel_rule_on()) {
        if (race_is_duel_decided()) {
switch (race_get_duel_rule()) { case 1: if (race_get_finish_place(arg0) == 0) {                hud_draw_message(text_get_string(0xBE), D_800D7238, arg0, 0, -1, -1);} break; case 2: if (race_get_finish_place(arg0) == 0) {                hud_draw_message(text_get_string(0xBE), D_800D7238, arg0, 0, -1, -1);} break; }
        }
    } else if (single() && (race_is_arcade() || race_is_super_special_stage()) && race_has_car_finished(arg0)) {
        if (race_get_finish_place(arg0) == 0) {
            hud_draw_message(text_get_string(0xBE), D_800D7238, arg0, 0, -1, -1);
        }
    }
    if (D_800E146C[arg0]) {
        sprintf(D_80054B6C, text_get_string(0xBD));
        hud_draw_message(D_80054B6C, D_800D722C, arg0, 1, -1, -1);
    }
    if (D_800E14B0[arg0]) {
        sprintf(D_80054B6C, text_get_string(0x30));
        hud_draw_message(D_80054B6C, D_800D722C, arg0, 1, -1, -1);
    }
    if (D_800E14D0[arg0]) {
        sprintf(D_80054B6C, text_get_string(0x6A));
        hud_draw_message(D_80054B6C, D_800D722C, arg0, 1, -1, -1);
    }
    if (D_800E1470[arg0]) {
        sprintf(D_80054B6C, text_get_string(0x83));
        hud_draw_message(D_80054B6C, D_800D722C, arg0, 1, -1, -1);
    }
    if (*save_get_player_race_display(race_get_current_turn() + arg0) & 4) {
        if (race_get_game_mode() == 7 || race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 3) {
            if (!single() || gfx_is_split_stacked()) {
                hud_draw_best_times_panel(arg0, pr);
            }
        } else if (race_is_head_to_head_stage()) {
            hud_unused_head_to_head_panel(arg0, pr);
        } else if (race_get_game_mode() == 2 || race_get_game_mode() == 0 || race_get_game_mode() == 1) {
            hud_draw_nearby_rankings(arg0, pr);
        }
    }
    if (*save_get_player_race_display(race_get_current_turn() + arg0) & 8) {
        if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7 || race_is_super_special_stage()) {
            hud_draw_arcade_panel(arg0, pr);
        } else {
            hud_draw_clock_panel(arg0, pr);
        }
    }
    if (*save_get_player_race_display(race_get_current_turn() + arg0) & 0x80) {
        if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7 || race_is_super_special_stage()) {
            hud_draw_stage_map(arg0, pr);
        }
        hud_draw_split_gap(arg0, pr);
    }
}
