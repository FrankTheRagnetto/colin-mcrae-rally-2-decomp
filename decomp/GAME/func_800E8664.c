/* race_record_lap - When a car completes a lap, works out its lap time and checkpoint times, checks them against the records, and applies the two-driver winning rules. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 pad0[10]; s32 x28[9]; s32 x4C[12]; s32 x7C; s8 x80, x81, x82, x83, x84, x85, x86, x87; } P;
typedef struct { s16 x0, x2; s8 x4[2]; u8 x6; s8 x7, x8; } St;
extern u8 D_8005B208[];
extern s32 D_800DA3DC;
extern u8 D_800DA3FC;
extern P D_800E9358[];
extern s32 D_800E9688[][12][5];
extern St D_800E9C28;
extern u8 D_800E9C34[];
u8 race_get_active_cheats(void);
u8 race_is_catch_up_help_on(void);
u8 *race_get_player_driver_name(s32);
u8 race_get_view_count(void);
u8 race_is_arcade(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_time_trial(void);
u8 race_is_duel_rule_on(void);
s32 race_get_duel_rule(void);
s32 race_get_laps_to_lead(void);
s32 save_store_best_lap(s32);
s32 save_store_arcade_lap_record(s32, s32);
void race_store_lap_time(s32, s32);
s32 race_check_session_best_lap(s32, s32);
s32 strncmp(u8 *, u8 *, s32);
u8 race_get_current_turn(void);
void race_record_finish(s32);
u8 race_is_lap_completed_now(s32);
s32 race_get_last_checkpoint_lap(s32);

void race_record_lap(s32 arg0) {
    s32 lap, i, id;

    lap = race_get_last_checkpoint_lap(arg0);
    if (race_is_lap_completed_now(arg0)) {
        if (!race_is_head_to_head_stage()) {
            D_800E9688[arg0][lap][0] = D_800DA3DC;
            if (race_is_time_trial()) {
                D_800E9358[arg0].x4C[lap] = D_800DA3DC - D_800E9358[arg0].x7C;
                if (D_800E9358[arg0].x4C[lap] > 0x57E3F) {
                    D_800E9358[arg0].x4C[lap] = 0x57E3F;
                }
                D_800E9358[arg0].x28[0] = 0;
                for (i = 1; i < 5; i++) {
                    D_800E9358[arg0].x28[i] = D_800E9688[arg0][lap][i] - D_800E9358[arg0].x7C;
                    if (D_800E9358[arg0].x28[i] > 0x57E3F) {
                        D_800E9358[arg0].x28[i] = 0x57E3F;
                    }
                }
            } else {
                D_800E9358[arg0].x4C[lap] = D_800E9688[arg0][lap][0] - D_800E9688[arg0][lap - 1][0];
                for (i = 0; i < 5; i++) {
                    D_800E9358[arg0].x28[i] = D_800E9688[arg0][lap - 1][i] - D_800E9688[arg0][lap - 1][0];
                }
            }
        }
        if (arg0 < race_get_view_count() && !race_get_active_cheats() && !race_is_catch_up_help_on() && D_800DA3FC == 0 && strncmp(race_get_player_driver_name(0), D_8005B208, 3) != 0) {
            id = arg0 + race_get_current_turn();
            if (race_is_arcade()) {
                race_store_lap_time(id, D_800E9358[arg0].x4C[lap]);
                D_800E9C34[arg0] |= save_store_best_lap(id);
                D_800E9358[arg0].x84 = save_store_arcade_lap_record(arg0, id) & 1;
                D_800E9C34[2] |= D_800E9358[arg0].x84;
                D_800E9358[arg0].x85 = race_check_session_best_lap(arg0, id) & 1;
            }
        }
        if (race_is_duel_rule_on()) {
            if (race_get_duel_rule() == 2) {
                if (D_800E9358[arg0].x81 == 0) {
                    D_800E9C28.x4[arg0]++;
                }
                if (D_800E9C28.x4[arg0] == race_get_laps_to_lead()) {
                    D_800E9C28.x7 = 1;
                    race_record_finish(arg0);
                    race_record_finish(1 - arg0);
                }
            }
            if (race_get_duel_rule() == 1) {
                if (D_800E9C28.x6 == 0) {
                    if (D_800E9358[arg0].x81 == 0) {
                        D_800E9C28.x6 = 1;
                        D_800E9C28.x0 = 0;
                        D_800E9C28.x2 = 0;
                        D_800E9C28.x8 = arg0;
                    }
                } else {
                    D_800E9C28.x6 = 0;
                }
            }
        }
        D_800E9358[arg0].x7C = D_800DA3DC;
    }
}
