/* menu_choose_arcade_players - Stores the choice of one or two players for an arcade race, sets five opponents for one player or none for two, and opens the driver page. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 pad[7]; u8 unk7; } Menu;
s32 race_get_player_count(void);
void menu_set_parent_page(void *, s32);
void menu_request_page(s32);
void menu_set_players_left(u8);
void menu_set_driver_return_page(s32);
void *menu_get_driver_select_page(void);
void race_set_player_count(u8);
void race_set_rival_count();
void race_set_taking_turns();

void menu_choose_arcade_players(Menu *arg0) {
    race_set_player_count(arg0->unk7 + 1);
    if ((race_get_player_count() & 0xFF) == 1) {
        race_set_rival_count(5);
    } else {
        race_set_rival_count(0);
    }
    menu_set_players_left(race_get_player_count());
    race_set_taking_turns(0);
    menu_set_parent_page(menu_get_driver_select_page(), (s32)arg0);
    menu_set_driver_return_page((s32)arg0);
    menu_request_page((s32)menu_get_driver_select_page());
}
