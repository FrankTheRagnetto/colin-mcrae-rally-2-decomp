/* hud_check_lap_records - When a lap is completed, checks whether it is a new record, the player's personal best or the best of the session, and switches on the matching messages for about four seconds. */
typedef unsigned char u8; typedef short s16; typedef int s32;
extern s32 D_800D71DC;
extern u8 D_800E146C[];
extern u8 D_800E1470[];
extern s32 D_800E1478;
extern u8 D_800E14A0[];
extern u8 D_800E14AC[];
extern u8 D_800E14B0[];
extern u8 D_800E14CC[];
extern u8 D_800E14D0[];
u8 race_is_catch_up_help_on(void);
u8 *race_get_player_driver_name(u8);
u8 save_is_player_guest(u8);
u8 race_is_arcade(void);
u8 race_has_rival_cars(void);
void race_is_duel_rule_on(void);
void sprintf();
s32 race_get_current_turn(void);
u8 race_is_lap_completed_now(s32);
s32 race_get_last_checkpoint_lap(s32);
s32 race_get_lap_time(s32, s32);
u8 race_is_new_lap_record(s32);

void hud_check_lap_records(s32 arg0) {
    s32 t;

    if (race_is_lap_completed_now(arg0)) {
        t = race_get_lap_time(arg0, race_get_last_checkpoint_lap(arg0));
        D_800E14B0[arg0] = 0;
        D_800E146C[arg0] = 0;
        D_800E1470[arg0] = 0;
        D_800E14D0[arg0] = 0;
        D_800E14CC[arg0] = 0;
        if (!race_is_catch_up_help_on() || !race_is_arcade()) {
            if (race_is_new_lap_record(arg0)) {
                D_800E14B0[arg0] = 1;
                D_800E14AC[arg0] = 0x7D;
            }
            if ((D_800E1478 == 0 || t < D_800E1478) && !save_is_player_guest(race_get_current_turn() + arg0)) {
                D_800E14D0[arg0] = 1;
                D_800E14AC[arg0] = 0x7D;
            }
        }
        if (D_800D71DC == 0 || t < D_800D71DC) {
            D_800D71DC = t;
            sprintf(D_800E14A0, race_get_player_driver_name(race_get_current_turn() + arg0));
            D_800E1470[arg0] = 1;
            D_800E14AC[arg0] = 0x7D;
        }
        if (race_has_rival_cars())
            race_is_duel_rule_on();
        D_800E14CC[arg0] = 1;
        D_800E14AC[arg0] = 0x7D;
    }
}
