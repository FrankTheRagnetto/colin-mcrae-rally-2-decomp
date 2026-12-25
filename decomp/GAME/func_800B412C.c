/* hud_update_race_info - Refreshes the race screen figures for one player every tick: running time, times to beat, position rows and the bar that shows how much of the stage is done. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a, b; } Pair;
typedef struct { u32 a : 7; u32 t : 16; u32 c : 9; s32 b; } Bits;
typedef struct { Pair e[12]; } Row;
typedef struct { u8 pad0[0x154]; Row r[7]; u8 pad3F4[0xCC]; Pair s[1][3]; } Rec;
typedef struct { u8 pad0[0x658]; Bits s[1][11]; } Rec2;
typedef struct { u8 pad[4]; s16 w, h; } Screen;
typedef struct { s32 p0, p4, seg, pC, p10, t; s32 pad[12]; } Prog;
typedef struct { s16 x, y, w, h; } Rect;
typedef struct { Rect r[20]; } Bar;
extern Screen *D_80049A00;
extern s32 D_800D7240;
extern u8 D_800D7244;
extern s32 D_800E11F8;
extern u8 D_800E11FC;
extern Prog D_800E1200[];
extern s32 D_800E1290[];
extern Pair D_800E12C0[];
extern Bar D_800E1320[];
extern s32 D_800E1474, D_800E1478;
extern u8 D_800E14A8[];
u8 race_get_game_mode(void);
u8 gfx_is_split_stacked(void);
Rec2 *save_get_records_table(void);
Rec *save_get_player_records(s32);
u8 track_get_rally(void);
u8 track_get_stage(void);
u8 race_get_arcade_level(void);
u8 race_get_arcade_race(void);
u8 race_is_super_special_stage(void);
u8 race_has_rival_cars(void);
u8 race_is_duel_rule_on(void);
s32 save_get_arcade_lap_record(void);
s32 race_get_record_split(s32);
u8 race_get_current_turn(void);
s32 race_get_clock(void);
s32 race_get_finish_time(s32);
void hud_reset_split_times(void);
void hud_layout_progress_bar(void);
void hud_pick_nearby_places(s32);
void hud_update_best_time_flash(s32);
void hud_update_time_gap(s32);
u8 race_has_car_finished(s32);
u16 race_get_best_progress(s32);
u8 race_has_rally_rival_times(void);
s32 race_get_split_time_by_place(s32, s32);
s32 race_get_current_lap_time(s32);
void hud_play_duel_sounds(s32);
void hud_update_position_rows(s32);
void hud_unused_race_update(void);

void hud_update_race_info(s32 p, u8 arg1) {
    s32 i, pos, dt, w, full, k, b;

    if (D_80049A00->w != D_800E11F8 || D_80049A00->h != D_800D7240 || D_800D7244 != (u8)gfx_is_split_stacked()) {
        hud_layout_progress_bar();
        D_800E11F8 = D_80049A00->w;
        D_800D7240 = D_80049A00->h;
        D_800D7244 = gfx_is_split_stacked();
    }
    if (D_800E11FC == 0 && (race_get_game_mode() != 7 || D_800E14A8[p] == 0)) {
        if (race_get_game_mode() == 3 || race_get_game_mode() == 7) {
            hud_reset_split_times();
            D_800E11FC = 1;
            if (race_get_game_mode() == 7) {
                D_800E1474 = save_get_arcade_lap_record();
                D_800E1478 = save_get_player_records(p + race_get_current_turn())->s[race_get_arcade_level()][race_get_arcade_race()].a;
            }
            if (race_get_game_mode() == 3) {
                D_800E1474 = save_get_records_table()->s[track_get_rally()][track_get_stage()].t;
                D_800E1478 = save_get_player_records(p + race_get_current_turn())->r[track_get_rally()].e[track_get_stage()].a;
            }
            for (i = 0; i < 12; i++) D_800E1290[i] = race_get_record_split(i);
        } else {
            if (race_has_rally_rival_times()) {
                D_800E11FC = 1;
                for (i = 0; i < 12; i++) D_800E1290[i] = race_get_split_time_by_place(0, i);
            }
            if (race_get_game_mode() == 6 || race_get_game_mode() == 5) {
                D_800E1474 = save_get_arcade_lap_record();
                D_800E1478 = save_get_player_records(p + race_get_current_turn())->s[race_get_arcade_level()][race_get_arcade_race()].a;
            }
        }
    }
    if (race_get_game_mode() == 5 || race_get_game_mode() == 6 || race_get_game_mode() == 7 || race_get_game_mode() == 4 || race_is_super_special_stage()) {
        hud_unused_race_update();
    }
    pos = race_get_best_progress(p);
    if (race_get_game_mode() == 7 || (race_get_game_mode() == 3 && race_is_super_special_stage())) {
        D_800E1200[p].t = race_get_current_lap_time(p);
        if (race_get_game_mode() == 3) {
            if (race_has_car_finished(p) && !arg1) D_800E1200[p].t = race_get_finish_time(p);
        }
    } else {
        D_800E1200[p].t = race_get_clock();
        if (race_has_car_finished(p) && !arg1) D_800E1200[p].t = race_get_finish_time(p);
    }
    if (arg1) D_800E1200[p].t = 0;
    hud_update_best_time_flash(p);
    race_has_rally_rival_times();
    D_800E1320[p].r[18].x = D_800E1320[p].r[D_800E1200[p].seg].x;
    D_800E1320[p].r[18].y = D_800E1320[p].r[D_800E1200[p].seg].y;
    D_800E1320[p].r[18].h = D_800E1320[p].r[D_800E1200[p].seg].h;
    full = D_800E1320[p].r[D_800E1200[p].seg].w;
    dt = D_800E12C0[D_800E1200[p].seg + 1].a - D_800E12C0[D_800E1200[p].seg].a; b = pos - D_800E12C0[D_800E1200[p].seg].a;
    if (dt != 0) w = full * b / dt;
    else w = 0;
    D_800E1320[p].r[18].w = w;
    D_800E1320[p].r[19].x = D_800E1320[p].r[18].x + w;
    D_800E1320[p].r[19].y = D_800E1320[p].r[18].y;
    D_800E1320[p].r[19].w = full - w;
    D_800E1320[p].r[19].h = D_800E1320[p].r[18].h;
    hud_update_time_gap(p);
    if (race_has_rival_cars() && race_is_duel_rule_on()) hud_play_duel_sounds(p);
    if (race_get_game_mode() != 5 && race_get_game_mode() != 6 && race_get_game_mode() != 7 && !race_is_super_special_stage()) {
        hud_pick_nearby_places(p);
    } else {
        hud_update_position_rows(p);
    }
    if (D_800E14A8[p] != 0) D_800E14A8[p]--;
}
