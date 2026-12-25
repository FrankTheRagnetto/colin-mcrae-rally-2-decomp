/* menu_pick_arcade_track - Stores the arcade track picked, sets five rivals for one player or none for two, then opens the race options for a single race, or sets three laps and moves on for a time trial. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[7]; s8 f7; } P;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
void race_set_arcade_race(u8);
void menu_request_page(void *);
void race_set_arcade_level(u8);
void race_set_lap_count(s32);
void race_set_rival_count(s32);
void *menu_get_start_race_page(void);
void *menu_get_single_race_options(void);
void *menu_get_duel_rules_page(void);

void menu_pick_arcade_track(P *arg0) {
    race_set_arcade_level(arg0->f7 / 3);
    race_set_arcade_race(arg0->f7 % 3);
    if (race_get_player_count() == 2) {
        race_set_rival_count(0);
    } else {
        race_set_rival_count(5);
    }
    if (race_get_game_mode() == 6) {
        if (race_get_player_count() == 2) {
            menu_request_page(menu_get_duel_rules_page());
        } else {
            menu_request_page(menu_get_single_race_options());
        }
    } else {
        race_set_lap_count(3);
        menu_request_page(menu_get_start_race_page());
    }
}
