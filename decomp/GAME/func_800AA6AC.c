/* menu_open_stage_results - After a stage is finished, stores the players' times, records, places and points, then decides which results pages follow one another for that game mode and opens the first one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
struct Mn_;
typedef struct { s32 f0; s16 str, f6; s32 f8; struct Mn_ *next; s32 f10; } It;
typedef struct Mn_ { s32 f0; s16 f4; s8 count, cur; struct Mn_ *prev; s32 fC; It it[22]; s32 f1C8, f1CC; } Mn;
typedef struct { u8 name[4]; u32 a : 7; u32 id : 16; u32 b : 9; } Stg;
typedef struct { u8 p[0x654]; Stg r[11][11]; } Db;
typedef struct { u8 p[0x14]; u32 a : 3; u32 stage : 7; u32 r : 22; } Cfg;
typedef struct { u32 a : 3; u32 kind : 3; u32 b : 6; u32 idx : 4; u32 c : 6; u32 b22 : 1; u32 d : 9; u8 f4[12]; u8 f10[2][12]; u8 f28[4][12]; u8 f58[8][12]; } Cup;
extern Cfg D_8004C64C;
extern u8 D_8005B808[];
extern s32 D_800D718C;
extern Mn *D_800D7190;
extern u8 *D_800D7194;
extern s32 D_800D71A8;
extern s32 D_800D71AC[];
extern u8 D_800D71BC[];
extern u8 D_800D71C0[];
extern u8 D_800D71C4[];
extern s32 D_800D71C8;
extern Mn D_800DED64, D_800DEF34, D_800DF104, D_800DF2D4, D_800DF4A4, D_800DF674, D_800DF844, D_800DFA14, D_800DFBE4, D_800DFF84, D_800E0154, D_800E0324, D_800E04F4, D_800E06C4, D_800E0894, D_800E0A64, D_800E0E04;
extern u8 D_800E119D;
extern u8 D_800E119E;
extern s32 D_800E11A4[];
extern s32 D_800E11C8;
u8 race_get_player_count(void);
u8 race_get_difficulty(void);
u8 race_is_taking_turns(void);
u8 race_is_ghost_enabled(void);
u8 race_get_active_cheats(void);
u8 race_is_catch_up_help_on(void);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_time_trial(void);
u8 race_get_last_stage(s32,u8);
u8 race_is_duel_rule_on(void);
u8 race_get_current_turn(void);
u8 race_is_time_limit_reached(void);
u8 race_is_human_left_in_knockout(void);
s8 race_get_collision_loser(void);
s32 race_get_duel_rule(void);
s32 save_store_stage_record(s32,s32,u8*);
s32 save_insert_arcade_record(s32,s32,u8*);
s32 race_store_stage_time(s32,s32,s32);
s32 race_check_session_best_stage(s32,s32);
s32 race_get_record_split(s32);
s32 race_get_arcade_place(s32);
s32 race_get_arcade_points(s32);
s32 race_get_arcade_total_time(s32);
s32 race_get_championship_place(s32);
s32 race_get_championship_points(s32);
s32 race_get_rally_place(s32);
s32 race_get_rally_time(s32);
s32 strncmp(u8*,u8*,s32);
s32 menu_find_line_index(Mn*,s32);
s32 race_get_reward_flags(s32);
s32 race_get_split_time(s32,s32);
s32 race_get_finish_time(s32);
s32 race_get_final_split_number(void);
s32 race_get_player_competitor_number(s32);
void save_store_best_stage_time(s32,void*);
void save_store_best_rally(s32,void*);
void save_store_best_championship(s32,void*);
void save_store_best_arcade_result(s32,void*);
void save_insert_rally_record(s32,s32,u8*);
void save_insert_championship_record(s32,s32,u8*);
void race_reset_stage_win_count(s32);
void race_count_stage_win(s32,s32);
void race_reset_championship_tally(s32);
void race_add_rally_to_championship_tally(s32,s32,s32);
void race_store_rally_result(s32,s32,s32,s32);
void race_store_championship_result(s32,s32,s32);
void race_store_arcade_result(s32,s32,s32,s32);
void text_to_lowercase(u8*);
void sprintf(u8*,u8*);
void strcpy(u8*,u8*);
void menu_reset_navigation(void);
void race_add_stopwatch_seconds(s32,s32);
void ai_mark_new_ghost(s32);
void menu_build_results_pages(void);
void menu_build_stage_end_options(s32,Mn*);
void race_sort_turn_times(void);
void race_record_knockout_result(void);
s32 race_get_player_stage_position(s32);
void menu_knockout_result_page(void);
Db * save_get_records_table(void);
u8 * race_get_player_driver_name(u8);
void * save_get_player_records(s32);
Cup * race_get_knockout_bracket(void);
#define STAGE D_8004C64C.stage
#define LINK(a, b) a.it[0].next = &b; b.prev = &a;
#define END(f, m) m.it[0].next = &D_800E0894; menu_build_stage_end_options(f, &m);
#define LAST(f) if (D_800DEF34.it[0].next == &D_800DF104) { END(f, D_800DF104) } else { END(f, D_800DEF34) }
#define ONLY (track_get_stage() == race_get_last_stage(track_get_rally(), race_get_difficulty()))
#define BEST(best) best = 99; \
    for (i = 0; i < race_get_player_count(); i++) { \
        if (race_get_rally_place(15 - i) < best) best = race_get_rally_place(15 - i); \
    }
#define EXTRA if (dirty) { \
        m = STAGE == 5 ? &D_800E04F4 : &D_800DFA14; \
        m->it[0].next->prev = &D_800E0E04; \
        D_800E0E04.it[0].next = m->it[0].next; \
        D_800E0E04.prev = m; \
        m->it[0].next = &D_800E0E04; \
    }

static inline s32 getid2(Db *db, u8 l, u8 k) { return db->r[l][k].id; }

void menu_open_stage_results(void) {
    u8 dirty = 0;
    s32 i, k, t, t2, x, y, best, car, id, msg, x1, x2, id2, best2;
    s32 got;
    s32 fp;
    Mn *m;
    Cup *cup;
    Db *db;
    s32 loc, sub;

    if (race_get_collision_loser() != -1) race_add_stopwatch_seconds(race_get_collision_loser(), 0xB4);
    sprintf(D_800D71C4, save_get_records_table()->r[track_get_rally()][track_get_stage()].name);
    text_to_lowercase(D_800D71C4);
    for (i = 0; i < 10; i++) D_800E11A4[i] = race_get_record_split(i);
    D_800E11C8 = getid2(save_get_records_table(), track_get_rally(), track_get_stage());
    menu_reset_navigation();
    D_800E119E = 0;
    D_800E119D = 0;
    if (race_is_taking_turns() && race_get_current_turn() != race_get_player_count() - 1) D_800E119E = 0;
    else D_800E119E = 1;
    menu_build_stage_end_options(0, 0);
    menu_build_results_pages();
    if (STAGE != 4) {
        if (!race_get_active_cheats() && !race_is_catch_up_help_on() && !race_is_time_limit_reached() && strncmp(race_get_player_driver_name(0), D_8005B808, 3)) {
            for (i = 0; i < race_get_view_count(); i++) {
                car = i + race_get_current_turn();
                t = race_get_finish_time(i);
                if (t > 0) {
                    if (!race_is_arcade()) {
                        t2 = race_get_player_stage_position(car);
                        race_store_stage_time(car, 0, t);
                        if ((STAGE == 0 |\
| STAGE == 1)) {
                            if (track_get_stage() == 0) race_reset_stage_win_count(car);
                            race_count_stage_win(car, t2);
                        }
                        save_store_best_stage_time(car, save_get_player_records(car));
                        got = save_store_stage_record(i, car, race_get_player_driver_name(car));
                        fp = race_check_session_best_stage(i, car);
                    }
                    if (STAGE == 5) {
                        if (race_get_arcade_race() == 2) {
                            x2 = race_get_arcade_points(i);
                            x1 = race_get_arcade_place(i);
                            race_store_arcade_result(car, x1, x2, race_get_arcade_total_time(i));
                            save_store_best_arcade_result(car, save_get_player_records(car));
                            save_insert_arcade_record(i, car, race_get_player_driver_name(car));
                        }
                        if ((race_get_reward_flags(i) & 0x80) || (race_get_reward_flags(i) & 0x2000) || (race_get_reward_flags(i) & 0x1800) || (race_get_reward_flags(i) & 0x300) || (race_get_reward_flags(i) & 0x400)) dirty = 1;
                    }
                }
            }
            if (D_800E119E) {
                for (i = 0; i < race_get_player_count(); i++) {
                    car = i;
                    if ((STAGE == 0 |\
| STAGE == 1) && ONLY) {
                        id = race_get_player_competitor_number(i);
                        x = race_get_rally_time(id);
                        y = race_get_rally_place(id);
                        race_store_rally_result(i, x, y, race_get_championship_points(id));
                        if (STAGE == 0) {
                            if (track_get_rally() == 0) race_reset_championship_tally(i);
                            race_add_rally_to_championship_tally(i, x, y);
                        }
                        save_store_best_rally(car, save_get_player_records(car));
                        save_insert_rally_record(car, car, race_get_player_driver_name(car));
                        if ((race_get_reward_flags(i) & 0x80) || (race_get_reward_flags(i) & 0x2000)) dirty = 1;
                    }
                    if (STAGE == 0 && track_get_rally() == 7 && ONLY) {
                        id2 = race_get_player_competitor_number(car);
                        x2 = race_get_championship_points(id2);
                        race_store_championship_result(car, race_get_championship_place(id2), x2);
                        save_store_best_championship(car, save_get_player_records(car));
                        save_insert_championship_record(i, car, race_get_player_driver_name(car));
                    }
                }
            }
        }
        if (STAGE != 4 && save_get_records_table()) {
            D_800D71A8 = save_get_records_table()->r[track_get_rally()][track_get_stage()].id;
            strcpy(D_800D71C0, save_get_records_table()->r[track_get_rally()][track_get_stage()].name);
        }
    }
    if (got & 1) {
        D_800DEF34.it[0].next = &D_800DF104;
        if (race_is_arcade()) {
            if (race_is_duel_rule_on() && (race_get_duel_rule() == 1 || race_get_duel_rule() == 2)) {
                LINK(D_800DED64, D_800E0154)
            } else {
                LINK(D_800DF104, D_800E0154)
            }
        } else {
            LINK(D_800DF104, D_800DF2D4)
        }
    } else {
        if (race_is_arcade()) {
            if (race_get_duel_rule() == 1 || race_get_duel_rule() == 2) {
                LINK(D_800DED64, D_800E0154)
            } else {
                LINK(D_800DEF34, D_800E0154)
            }
        } else {
            LINK(D_800DEF34, D_800DF2D4)
        }
    }
    if (race_is_time_trial() && race_is_ghost_enabled() && (u8)fp) ai_mark_new_ghost(0);
    switch (STAGE) {
    case 0:
    case 1:
        D_800DF2D4.it[0].next = &D_800DF674;
        if (ONLY) D_800E119D = 1;
        else D_800E119D = 0;
        if (D_800E119D && D_800E119E) {
            if (STAGE == 0) {
                D_800DF674.it[0].next = &D_800DF844;
                D_800DF844.it[0].next = &D_800DFA14;
            } else {
                BEST(best)
                if (best >= 6) {
                    LINK(D_800DF674, D_800E0894)
                    menu_build_stage_end_options(0, &D_800DF674);
                } else {
                    D_800DF674.it[0].next = &D_800DFA14;
                    D_800DFA14.prev = &D_800DF674;
                    D_800DFA14.it[0].next = &D_800E0894;
                    menu_build_stage_end_options(0, &D_800DF674);
                }
            }
            if (STAGE == 0) {
                D_800DFA14.it[0].next = &D_800DFBE4;
                BEST(best)
                if (track_get_rally() == 7 && best < 6) {
                    D_800D71C8 = 0;
                    D_800DFBE4.it[0].next = &D_800DFF84;
                    menu_build_stage_end_options(0, &D_800DFF84);
                } else if (best >= 6) {
                    END(0, D_800DFA14)
                } else {
                    END(1, D_800DFBE4)
                }
            }
            EXTRA
        } else if (!race_is_taking_turns()) {
            END(1, D_800DF674)
        } else if (D_800E119E) {
            END(1, D_800DF674)
        } else LAST(1)
        msg = 0x25;
        break;
    case 2:
        if (race_is_taking_turns()) {
            if (race_get_current_turn() == race_get_player_count() - 1) {
                LINK(D_800DF2D4, D_800E0894)
            } else LAST(1)
        } else {
            menu_build_stage_end_options(0, &D_800DF2D4);
            D_800DF2D4.it[0].next = &D_800E0894;
        }
        msg = 0x23;
        break;
    case 3:
        if (!race_is_taking_turns()) {
            LAST(0)
        } else {
            D_800D71AC[race_get_current_turn()] = race_get_split_time(0, race_get_final_split_number());
            D_800D71BC[race_get_current_turn()] = race_get_current_turn();
            if (race_get_current_turn() == race_get_player_count() - 1) {
                race_sort_turn_times();
                if (D_800DEF34.it[0].next == &D_800DF104) {
                    LINK(D_800DF104, D_800DF4A4)
                } else {
                    LINK(D_800DEF34, D_800DF4A4)
                }
                menu_build_stage_end_options(0, &D_800DF4A4);
            } else LAST(1)
        }
        msg = 0x23;
        break;
    case 4:
        cup = race_get_knockout_bracket();
        switch (cup->kind) {
        case 1:
            D_800D7194 = cup->f58[cup->idx];
            break;
        case 2:
            D_800D7194 = cup->f28[cup->idx];
            break;
        case 3:
            D_800D7194 = cup->f10[cup->idx];
            break;
        case 4:
            D_800D7194 = cup->f4;
            break;
        }
        race_record_knockout_result();
        LINK(D_800DED64, D_800DEF34)
        D_800DEF34.it[0].next = (Mn *)menu_knockout_result_page;
        if (cup->b22 && cup->kind >= 4) menu_build_stage_end_options(0, (Mn *)menu_knockout_result_page);
        else menu_build_stage_end_options(race_is_human_left_in_knockout(), (Mn *)menu_knockout_result_page);
        msg = 0x27;
        break;
    case 5:
        if (race_get_arcade_level() != 2) {
            D_800E0154.it[0].next = &D_800E0324;
            D_800E0324.it[0].next = &D_800E04F4;
            if (race_get_arcade_race() == 2) {
                D_800E04F4.it[0].next = &D_800E06C4;
                D_800E0894.prev = &D_800E06C4;
            } else {
                END(1, D_800E04F4)
            }
        } else {
            LINK(D_800E0154, D_800E0894)
        }
        msg = 0x2B;
        if (race_get_arcade_level() == 2) msg = 0x29;
        EXTRA
        break;
    case 6:
    case 7:
        msg = 0x29;
        LINK(D_800E0154, D_800E0894)
        break;
    }
    i = menu_find_line_index(&D_800E0A64, 1000);
    D_800E0A64.it[i].str = msg;
    i = menu_find_line_index(&D_800E0894, 1000);
    D_800E0894.it[i].str = msg;
    D_800D718C = 0;
    D_800D7190 = &D_800DED64;
}
