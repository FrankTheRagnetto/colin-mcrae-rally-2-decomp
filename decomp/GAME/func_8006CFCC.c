/* race_choose_what_comes_next - When everyone is done with the end screen, decides what follows: next player's go, a restart, the next stage, the service area, or back to the menus. */
typedef unsigned char u8;
typedef signed char s8;
typedef int s32;
typedef unsigned int u32;
typedef struct { u8 id; u8 pad[7]; } Evt;
typedef struct { u8 n; Evt *e; } EvtList;

extern u8 D_800D6BC0;
extern u8 D_800D6BC1;
extern s8 D_800D6BC6;
extern s32 D_800DA2A0;
extern u8 D_800DA2A4;
extern s32 D_800DA2AC;
extern u8 D_800DA2B4;
extern u8 D_800DA2C8;
extern s32 D_800DA2E8;
extern s32 D_800DA320[];
void sys_set_program(s32);
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
u8 race_is_taking_turns(void);
u8 sys_is_attract_demo(void);
u8 race_is_ghost_enabled(void);
void save_get_total_driving_time(s32 **);
void race_draw_knockout_bracket(void);
u8 race_advance_to_next_stage(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
void trk_set_stage(s32);
void race_set_arcade_race(s32);
u8 race_advance_arcade_championship(void);
u8 race_get_view_count(void);
void car_clear_carried_state(void);
u8 race_is_super_special_stage(void);
u8 race_is_time_trial(void);
void car_set_rally_default_setups(void);
u8 race_get_last_stage(s32, u8);
void save_note_new_records(void);
void save_count_new_records(void);
void race_take_back_rally_points(void);
void gfx_set_background_dimmed(s32, s32, s32, s32);
void snd_silence_all_voices(void);
void sys_run_cleanups(s32);
void sys_request_state_change(void *, u8, u8, u32);
s32 sys_get_clock_hundredths(void);
void menu_build_pause_menus(void);
void race_restart_in_place(EvtList *, u8, s32);
void race_mark_not_set_up(void);
void race_advance_turn(s32);
void race_reset_turn(void);
u8 race_get_current_turn(void);
s32 race_get_player_setup(void);
void car_unload_after_race(void);
void car_save_damage_for_next_stage(s32);
void ai_stop_ghost(void);
void ai_swap_ghost_recording(s32 *, s32, s32);
void replay_stop_recording(s32);
void replay_stop_playback(s32);
u8 race_end_knockout_if_over(void);
u8 race_is_knockout_rerun(void);
void race_clear_knockout_rerun(void);
void snd_reset_tyre_sounds(void);
void race_reset_knockout_screen(void);

#define ALL(a, b) for (i = 0; i < arg0->n; i++) sys_request_state_change(arg0, i, a, b)
#define START() \
    D_800DA2AC = 1; \
    snd_silence_all_voices(); \
    if (D_800DA2A4 == 0) { \
        sys_run_cleanups(D_800DA2A0); \
        D_800DA2A4 = 1; \
    } \
    race_mark_not_set_up()
#define LADDER() \
    if (race_advance_to_next_stage() == 0) { \
        sys_set_program(1); \
    } else if (track_get_stage() == 0) { \
        sys_set_program(2); \
    } else if (track_get_stage() == 2 || track_get_stage() == 4 || track_get_stage() == 6 || track_get_stage() == 8 || track_get_stage() == 10) { \
        sys_set_program(3); \
    }

void race_choose_what_comes_next(EvtList *arg0, u8 arg1) {
    s32 *p;
    s32 i;
    s32 n;
    u8 who;
    u8 done;
    u8 lap;

    done = 0;
    for (i = 0; i < arg0->n; i++) {
        if (arg0->e[i].id != 9) return;
    }
    if (arg1 != 0) return;
    if (race_is_taking_turns() == 0) {
        gfx_set_background_dimmed(1, 0x78, 0x90, 0xB5);
    }
    race_get_game_mode();
    save_note_new_records();
    menu_build_pause_menus();
    D_800DA2B4 = 1;
    who = race_get_current_turn();
    if (D_800D6BC0 != 0) {
        race_reset_turn();
        switch (race_get_game_mode()) {
        case 0:
            lap = track_get_stage();
            if (lap == race_get_last_stage(track_get_rally(), race_get_difficulty())) {
                race_take_back_rally_points();
            }
        case 1:
            sys_set_program(3);
            trk_set_stage(0);
            ALL(0, 3);
            car_clear_carried_state();
            car_set_rally_default_setups();
            START();
            return;
        case 2:
        case 3:
            car_clear_carried_state();
            if (D_800DA2C8 != 0) {
                sys_set_program(3);
                ALL(0, 3);
                START();
                return;
            }
            if (race_get_player_setup() == 4) {
                race_restart_in_place(arg0, who, 0);
                car_unload_after_race();
                snd_silence_all_voices();
                snd_reset_tyre_sounds();
                sys_request_state_change(arg0, arg1, 3, 2);
                return;
            }
            break;
        case 4:
            car_clear_carried_state();
            D_800D6BC6 = -1;
            if (race_is_knockout_rerun() == 0) {
                ALL(0, 3);
                START();
                race_draw_knockout_bracket();
                race_reset_knockout_screen();
                return;
            }
            break;
        case 5:
            race_set_arcade_race(0);
            ALL(0, 3);
            car_clear_carried_state();
            START();
            return;
        }
        race_restart_in_place(arg0, who, 1);
        if (race_get_game_mode() != 4) return;
        if (race_is_knockout_rerun() == 0) return;
    }
    if (D_800D6BC1 != 0) {
        if (sys_is_attract_demo() == 0) {
            save_get_total_driving_time(&p);
            *p += sys_get_clock_hundredths() - D_800DA2E8;
            D_800DA2E8 = sys_get_clock_hundredths();
        }
        for (i = 0; i < race_get_view_count(); i++) {
            car_save_damage_for_next_stage(i);
        }
        car_save_damage_for_next_stage(arg1);
        if (race_get_game_mode() != 4) {
            save_count_new_records();
        }
        if (race_get_game_mode() != 4) {
            ALL(0, 2);
            sys_set_program(1);
            START();
        } else if (race_end_knockout_if_over() != 0) {
            ALL(0, 2);
            sys_set_program(1);
            START();
        } else {
            car_unload_after_race();
            snd_silence_all_voices();
            snd_reset_tyre_sounds();
            ALL(7, 2);
        }
        D_800D6BC1 = 0;
        return;
    }
    switch (race_get_player_setup()) {
    case 0:
        switch (race_get_game_mode()) {
        case 0:
        case 1:
            ALL(0, 2);
            LADDER();
            START();
            done = 1;
            break;
        case 2:
            ALL(0, 2);
            sys_set_program(1);
            START();
            done = 1;
            break;
        case 3:
            ALL(0, 2);
            sys_set_program(1);
            START();
            done = 1;
            break;
        case 5:
            ALL(0, 2);
            if (race_advance_arcade_championship() == 0) {
                sys_set_program(1);
            }
            START();
            done = 1;
            break;
        case 6:
            ALL(0, 2);
            sys_set_program(1);
            START();
            done = 1;
            break;
        case 7:
            ALL(0, 2);
            sys_set_program(1);
            START();
            done = 1;
            break;
        }
        break;
    case 1:
        switch (race_get_game_mode()) {
        case 0:
        case 1:
            ALL(0, 2);
            LADDER();
            START();
            done = 1;
            break;
        case 2:
            ALL(0, 2);
            if (arg1 != arg0->n - 1) return;
            sys_set_program(1);
            START();
            done = 1;
            break;
        case 5:
            ALL(0, 2);
            if (race_advance_arcade_championship() == 0) {
                sys_set_program(1);
            }
            START();
            done = 1;
            break;
        case 6:
            ALL(0, 2);
            sys_set_program(1);
            START();
            done = 1;
            break;
        }
        break;
    case 4:
        switch (race_get_game_mode()) {
        case 0:
        case 1:
            if (race_get_current_turn() + 1 == race_get_player_count()) {
                sys_request_state_change(arg0, arg1, 0, 2);
                LADDER();
                START();
                done = 1;
            } else {
                car_unload_after_race();
                snd_silence_all_voices();
                if (race_is_time_trial() == 0) {
                    done = 1;
                }
                snd_reset_tyre_sounds();
                sys_request_state_change(arg0, arg1, 3, 2);
                race_advance_turn(0);
            }
            break;
        case 2:
            if (race_get_current_turn() + 1 == race_get_player_count()) {
                sys_request_state_change(arg0, arg1, 0, 2);
                sys_set_program(1);
                START();
                done = 1;
            } else {
                sys_request_state_change(arg0, arg1, 3, 2);
                car_unload_after_race();
                done = 1;
                snd_silence_all_voices();
                snd_reset_tyre_sounds();
                race_advance_turn(0);
            }
            break;
        case 3:
            if (race_get_current_turn() + 1 == race_get_player_count()) {
                sys_request_state_change(arg0, arg1, 0, 2);
                sys_set_program(1);
                START();
                done = 1;
            } else {
                car_unload_after_race();
                snd_silence_all_voices();
                snd_reset_tyre_sounds();
                sys_request_state_change(arg0, arg1, 3, 2);
                race_advance_turn(0);
            }
            break;
        }
        break;
    case 2:
    case 3:
        for (i = 0; i < arg0->n; i++) {
            if (race_is_knockout_rerun() == 0) {
                sys_request_state_change(arg0, i, 0, 2);
            }
        }
        if (race_get_game_mode() == 4) {
            race_clear_knockout_rerun();
        }
        break;
    }
    if (done == 0) {
        if (race_get_game_mode() != 4) { if (race_is_super_special_stage() == 0) n = race_get_view_count(); else n = 2; } else n = 2;
        for (i = 0; i < n; i++) {
            replay_stop_playback(D_800DA320[i]);
            replay_stop_recording(D_800DA320[i]);
        }
        if (race_is_time_trial() != 0 && race_is_ghost_enabled() != 0) {
            ai_stop_ghost();
        }
        if (race_is_time_trial() != 0 && race_is_ghost_enabled() != 0) {
            for (i = 0; i < race_get_view_count(); i++) {
                ai_swap_ghost_recording(&D_800DA320[i], i, i + who);
            }
        }
    }
}
