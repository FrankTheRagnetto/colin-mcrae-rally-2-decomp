/* race_update_finished_state - After the finish line: lets the car roll on for a few seconds, stops the recording, then once every player is done works out the results and records and opens the end-of-stage menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
#define NULL 0
typedef struct { u8 id; u8 p[7]; } It;
typedef struct { u8 n; u8 p[3]; It *list; } Menu;
extern u8 D_800D6BC5;
extern s8 D_800DA2B4;
extern u32 D_800DA2C0[];
extern s32 D_800DA2D4;
extern u8 D_800DA2E0[];
extern s32 D_800DA2F0[];
extern s32 D_800DA300[];
extern void *D_800DA320[];
extern u8 D_800E57D0[];
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 race_get_difficulty(void);
u8 race_is_taking_turns(void);
u8 race_is_ghost_enabled(void);
u8 race_get_active_cheats(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_view_count(void);
u8 race_has_opponents_on_track(void);
u8 race_is_arcade(void);
u8 race_has_rival_cars(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);
u8 race_get_last_stage(u8, u8);
s32 sys_request_state_change(void *, u8, u8, u32);
void sys_skip_next_drawing(void);
u32 sys_get_clock_hundredths(void);
u8 race_get_current_turn(void);
s32 race_get_split_time(s32, s32);
s32 race_get_finish_time(s32);
u8 gfx_is_fading(u8);
void ai_stop_ghost(void);
void replay_stop_recording(void *);
s32 race_get_final_split_number(void);
s32 race_get_player_competitor_number(s32);
void race_add_stage_times_to_overall(void);
s32 race_get_finisher_count(void);
void race_add_result_to_arcade_standings(void);
s32 ai_get_head_to_head_rival(u8);
void race_run_tick(u8, s32);
void race_estimate_unfinished_times(void);
void race_insert_split_time(s32, s32, s32);
void gfx_set_race_view_distances(s32);
void race_add_rally_points(void);
void save_award_race_unlocks(void);
void menu_open_stage_results(void);
static inline u8 me(void) { if (race_get_current_turn() == race_get_player_count() - 1) return 1; return 0; }
void race_update_finished_state(Menu *arg0, u8 arg1) {
    u32 limit;
    u8 i, n, done; u8 last;
    s32 k;
    if (D_800D6BC5 < 100) D_800D6BC5++;
    limit = 400;
    if (race_has_rival_cars() && race_get_player_count() == 2) limit = 800;
    if (sys_get_clock_hundredths() - D_800DA2C0[arg1] >= limit && D_800DA2E0[arg1] == 0) {
        D_800DA2D4++;
        D_800DA2E0[arg1] = 1;
        replay_stop_recording(D_800DA320[arg1]);
    }
    if (arg1 == 0) {
        n = 0;
        for (i = 0; i < race_get_view_count(); i++) {
            if (gfx_is_fading(i)) n++;
        }
        done = 0;
        if (D_800DA2D4 == race_get_view_count()) done = n == 0;
        race_run_tick(arg0->list[arg1].id, 1);
        if (done) {
            for (i = 0; i < arg0->n; i++) sys_request_state_change(arg0, i, 0, 2);
            if (race_has_opponents_on_track() || race_is_arcade()) race_estimate_unfinished_times();
            if (race_is_head_to_head_stage()) {
                if (D_800E57D0[0]) {
                    race_insert_split_time(race_get_player_competitor_number(0), race_get_finish_time(0), race_get_final_split_number());
                }
                if (D_800E57D0[1]) {
                    race_insert_split_time(race_get_player_competitor_number(1), race_get_finish_time(1), race_get_final_split_number());
                }
            }
            if ((race_has_opponents_on_track() || race_is_arcade()) && race_is_head_to_head_stage() && race_get_view_count() == 1 && race_get_finisher_count() < 2) {
                race_insert_split_time(ai_get_head_to_head_rival(race_get_current_turn()), race_get_split_time(1, 2), race_get_final_split_number());
            }
            if (race_get_view_count() >= 2) {
                gfx_set_race_view_distances(0);
                sys_skip_next_drawing();
            }

            { u8 b = race_is_taking_turns(); last = 1; if (b) last = me(); }
            if (last && (race_get_game_mode() == 0 || race_get_game_mode() == 1)) {
                race_add_stage_times_to_overall();
                if (race_get_game_mode() == 0 && track_get_stage() == race_get_last_stage(track_get_rally(), race_get_difficulty())) race_add_rally_points();
            }
            if (race_get_game_mode() == 5) race_add_result_to_arcade_standings();
            if (((race_is_taking_turns() && race_get_current_turn() == race_get_player_count() - 1) || !race_is_taking_turns()) && race_get_game_mode() != 4) {
                if (race_get_active_cheats()) {
                    for (k = 0; k < race_get_player_count(); k++) {
                        D_800DA2F0[k] = 0;
                        D_800DA300[k] = 0;
                    }
                } else {
                    save_award_race_unlocks();
                }
            }
            menu_open_stage_results();
            if (race_is_time_trial() && race_is_ghost_enabled()) ai_stop_ghost();
        }
        D_800DA2B4 = 1;
    }
}
