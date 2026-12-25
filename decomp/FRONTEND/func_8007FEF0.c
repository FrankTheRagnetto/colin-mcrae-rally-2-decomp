/* menu_choose_rally_mode - Acts on the choice of rally game type (championship, single rally, single stage, time trial or challenge) and puts the player count menu on the number used last time. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 p0[7]; s8 sel; } M;
typedef struct { u8 p0[0x1B]; s8 cur; } Menu;
u8 race_get_player_count(void);
void trk_set_rally(s32);
void trk_set_stage(s32);
void race_set_game_mode(s32);
Menu *menu_get_championship_players_page(void);
Menu *menu_get_rally_players_page(void);
Menu *menu_get_stage_players_page(void);
Menu *menu_get_time_trial_players_page(void);
Menu *menu_get_challenge_players_page(void);

void menu_choose_rally_mode(M *arg0) {
    switch (arg0->sel) {
    case 0:
        race_set_game_mode(0);
        trk_set_rally(0);
        trk_set_stage(0);
        if (race_get_player_count() < 5) {
            menu_get_championship_players_page()->cur = race_get_player_count() - 1;
        } else {
            menu_get_championship_players_page()->cur = 0;
        }
        break;
    case 1:
        race_set_game_mode(1);
        trk_set_stage(0);
        if (race_get_player_count() < 5) {
            menu_get_rally_players_page()->cur = race_get_player_count() - 1;
        } else {
            menu_get_rally_players_page()->cur = 0;
        }
        break;
    case 2:
        race_set_game_mode(2);
        if (race_get_player_count() < 5) {
            menu_get_stage_players_page()->cur = race_get_player_count() - 1;
        } else {
            menu_get_stage_players_page()->cur = 0;
        }
        break;
    case 3:
        race_set_game_mode(3);
        if (race_get_player_count() < 5) {
            menu_get_time_trial_players_page()->cur = race_get_player_count() - 1;
        } else {
            menu_get_time_trial_players_page()->cur = 0;
        }
        break;
    case 4:
        race_set_game_mode(4);
        if (race_get_player_count() < 9) {
            menu_get_challenge_players_page()->cur = race_get_player_count() - 1;
        } else {
            menu_get_challenge_players_page()->cur = 0;
        }
        break;
    }
}
