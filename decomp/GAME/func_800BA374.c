/* race_run_knockout_screen - Runs the challenge's knockout table between races: shows the duels, counts up the times, launches the next race, slides winners to the next round and ends the cup after the final. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u8 b[12]; } P;
typedef struct { u32 b0 : 3, kind : 3, b6 : 6, b12 : 4, b16 : 5, b21 : 1, b22 : 1, b23 : 1, b24 : 8; P r1[1]; P r2[2]; P r4[4]; P r8[8]; } S;
typedef struct { s32 a, b, c; } Q;
extern s32 D_800D724C;
extern u8 D_800D7250;
extern u8 D_800D7252;
extern u8 D_800D7253;
extern s32 D_800D7254;
extern s32 D_800D7258;
extern u32 D_800D725C;
extern s8 D_800E155F;
extern s8 D_800E172F;
extern s32 D_800E18F0;
extern u8 *D_800E18F4;
extern u8 D_800E18F8;
extern u8 D_800E18F9;
extern u8 D_800E18FA;
extern u8 D_800E18FB;
extern s32 D_800E18FC;
extern s32 D_800E1900;
extern s32 D_800E1904;
s8 ai_get_computer_driver(u8);
void race_get_knockout_pair(s32 *, s32 *);
S *race_get_knockout_bracket(void);
void trk_select_knockout_stage(void);
u8 race_get_view_count(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void pad_update_all(void);
Q *pad_get_state(s32);
void sys_request_state_change(u8 *, u8, u8, u32);
s32 menu_step_page(s32, s32);
s32 menu_step_slide(u8);
void menu_start_slide(u8 *, s32, s32, s32, s32, s32, s32);
u8 menu_is_slide_running(u8 *);
void menu_stop_slide(u8 *);
void menu_stop_all_slides(void);
void replay_prepare_recordings(void);
void race_request_exit(void);
void race_request_knockout_match(void);
u8 race_is_knockout_match_set_up(void);
void gfx_update_screen_fade(u8, u8);
void gfx_fade_out_and_in(s32, void (*)(void), s32, s32);
void gfx_set_fade_darkness(u8, s32, u8);
u8 gfx_is_fading(u8);
void car_set_pad_port(s32, s32);
void race_record_knockout_result(void);
void snd_mute_engines(void);
void snd_stop_effects(void);
void snd_mute_tyre_sounds(void);
void race_generate_rival_times(s32);
void replay_free_recordings(void);
void menu_setup_knockout_board(void);
void race_setup_knockout_players(void);
u8 race_is_knockout_winner_human(P *);
s32 race_get_knockout_match(void);
void race_start_knockout_match(void);
void race_exit_knockout(void);
u8 race_has_knockout_bye(s32);

static __inline__ u8 ready(void) {
    s32 a, b;

    race_get_knockout_bracket();
    race_get_knockout_pair(&a, &b);
    if (ai_get_computer_driver(a) != -1 && ai_get_computer_driver(b) != -1) {
        return 1;
    }
    return 0;
}

static __inline__ u8 any(S *s) {
    P *p = NULL;
    s32 n = 0;
    s32 i;

    switch (s->kind) {
    case 1:
        n = 8;
        p = s->r8;
        break;
    case 2:
        n = 4;
        p = s->r4;
        break;
    case 3:
        n = 2;
        p = s->r2;
        break;
    case 4:
        n = 1;
        p = s->r1;
        break;
    }
    for (i = 0; i < n; i++) {
        if (race_is_knockout_winner_human(p)) {
            return 1;
        }
        p++;
    }
    return 0;
}

void race_run_knockout_screen(u8 *arg0, u8 arg1) {
    S *s;
    s32 i, j, t;

    s = race_get_knockout_bracket();
    snd_mute_engines();
    snd_mute_tyre_sounds();
    snd_stop_effects();
    D_800E18F4 = arg0;
    D_800E18F0 = arg1;
    for (i = 0; i < 2; i++) {
        gfx_update_screen_fade(i, 0);
        gfx_set_fade_darkness(i, 0x10000, 0);
    }
    if (gfx_is_fading(0)) {
        return;
    }
    if (D_800D7252) {
        pad_update_all();
        if (!menu_is_slide_running(&D_800E18FA) && !menu_is_slide_running(&D_800E18F9)) {
            t = menu_step_page(D_800D724C, pad_get_state(0)->c);
        } else {
            t = menu_step_page(D_800D724C, 0);
        }
        if (t != 0) {
            D_800E155F = 0;
            D_800E172F = 1;
            D_800D724C = t;
        }
    }
    if (menu_is_slide_running(&D_800E18F8)) {
        D_800E18FC = menu_step_slide(D_800E18F8);
    }
    if (menu_is_slide_running(&D_800E18FB)) {
        D_800E1900 = menu_step_slide(D_800E18FB);
    } else {
        D_800E1900 = 0;
    }
    gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
    switch (D_800D725C) {
    case 0:
        menu_stop_all_slides();
        D_800E18FC = 0;
        if (s->kind == 1) {
            menu_start_slide(&D_800E18F8, 2, 13, 0, 0, 0x10000, 0);
            menu_start_slide(&D_800E18FB, 2, 7, 0, 0, 0x10000, 0);
        }
        s->b23 = 0;
        s->b22 = 0;
        s->b21 = 0;
        menu_setup_knockout_board();
        D_800D725C = 1;
        for (j = 0; j < 2; j++) {
            if (j >= race_get_view_count()) {
                car_set_pad_port(j, -1);
            }
        }
        break;
    case 1:
        if (D_800D7250) {
            race_generate_rival_times(1);
            D_800D725C = 2;
        }
        break;
    case 2:
        if (race_has_knockout_bye(race_get_knockout_match())) {
            D_800D725C = 5;
            race_record_knockout_result();
            D_800D7258 = 0;
            D_800D7254 = 0;
        }
        if (D_800D7250) {
            race_setup_knockout_players();
            replay_free_recordings();
            replay_prepare_recordings();
            if (ready()) {
                D_800D725C = 3;
                race_record_knockout_result();
                D_800D7258 = 0;
                D_800D7254 = 0;
            } else {
                D_800E1904 = race_get_knockout_match();
                D_800D725C = 4;
            }
        }
        break;
    case 3:
        if (D_800D7250) {
            D_800D725C = 5;
            menu_start_slide(&D_800E18FB, 2, 7, 0, 0, 0x10000, 0);
        }
        break;
    case 4:
        if (!race_is_knockout_match_set_up()) {
            race_request_knockout_match();
        } else {
            gfx_fade_out_and_in(0, race_start_knockout_match, 0, 0);
            if (race_get_view_count() == 2) {
                gfx_fade_out_and_in(1, NULL, 0, 0);
            }
        }
        break;
    case 5:
        if (!s->b22) {
            D_800D725C = 2;
        } else if (s->kind == 4) {
            if (D_800D7250) {
                D_800D725C = 7;
            }
        } else if (D_800D7250) {
            D_800E18FC = 0x10000;
            menu_start_slide(&D_800E18FA, 2, 13, 0, 0x10000, 0, 0);
            D_800D725C = 6;
        }
        break;
    case 6:
        if (menu_is_slide_running(&D_800E18FA)) {
            D_800E18FC = menu_step_slide(D_800E18FA);
        } else if (!menu_is_slide_running(&D_800E18F9)) {
            menu_stop_slide(&D_800E18FA);
            D_800E18FC = 0;
            menu_start_slide(&D_800E18F9, 2, 13, 0, 0, 0x10000, 1);
        } else {
            D_800E18FC = menu_step_slide(D_800E18F9);
            if (!menu_is_slide_running(&D_800E18F9)) {
                D_800E18FC = 0;
            }
            if (D_800D7250 || !menu_is_slide_running(&D_800E18F9)) {
                menu_stop_all_slides();
                D_800E18FC = 0;
                D_800E1900 = 0;
                D_800D7253 = any(race_get_knockout_bracket());
                s->kind++;
                s->b12 = 0;
                s->b21 = 1;
                s->b22 = 0;
                trk_select_knockout_stage();
                race_request_exit();
                for (j = 0; j < *D_800E18F4; j++) {
                    sys_request_state_change(D_800E18F4, j, 1, 2);
                }
                D_800D725C = 0;
            }
        }
        break;
    case 7:
        gfx_fade_out_and_in(0, race_exit_knockout, 0, 0);
        if (race_get_view_count() == 2) {
            gfx_fade_out_and_in(1, NULL, 0, 0);
        }
        break;
    }
    D_800D7250 = 0;
}
