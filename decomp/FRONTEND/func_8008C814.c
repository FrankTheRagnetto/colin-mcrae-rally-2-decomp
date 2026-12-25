/* race_set_up_attract_demo - Prepares the self-playing demo shown when nobody touches the menus, alternating between an arcade race and a rally stage. */
typedef signed char s8; typedef unsigned char u8; typedef int s32;
typedef struct { s32 v[3]; } Tab;
extern s32 D_800499A0;
extern Tab D_8005B558, D_8005B564;
extern u8 D_8005B570[];
void race_save_setup_before_demo(void);
void race_set_player_car(u8, u8);
void trk_set_rally(u8);
void trk_set_stage(u8);
void race_set_arcade_race(s32);
void race_set_player_count(s32);
void race_set_game_mode(s32);
void race_set_difficulty(s32);
void save_set_player_name(s32, u8 *);
void race_enter_human_player(u8, u8);
void save_assign_profile_slot(s32, s32);
void save_reset_player_profile(s32);
void save_set_player_auto_gears(u8, u8);
void ai_choose_rival_cars(void);
void race_set_arcade_level(s32);
void race_set_lap_count(s32);
void race_set_rival_count(s32);
void race_set_fixed_weather(s8, s32);
void race_set_duel_rules_on(u8);

void race_set_up_attract_demo(void) {
    Tab a = D_8005B558;
    Tab b = D_8005B564;
    s32 i;

    i = D_800499A0;
    D_800499A0 = (i + 1) % 2;
    save_assign_profile_slot(0, -1);
    save_reset_player_profile(0);
    race_enter_human_player(0, 1);
    save_set_player_name(0, D_8005B570);
    race_set_player_car(0, 0);
    save_set_player_auto_gears(0, 1);
    race_save_setup_before_demo();
    if (i == 1) {
        race_set_game_mode(6);
        race_set_player_count(1);
        race_set_difficulty(2);
        race_set_duel_rules_on(0);
        race_set_rival_count(5);
        race_set_arcade_level(0);
        race_set_arcade_race(0);
        race_set_lap_count(1);
        ai_choose_rival_cars();
    } else {
        race_set_game_mode(2);
        race_set_fixed_weather(1, 0);
        race_set_player_count(1);
        race_set_difficulty(1);
        race_set_duel_rules_on(0);
        race_set_lap_count(1);
    }
    trk_set_rally(a.v[i]);
    trk_set_stage(b.v[i]);
}
