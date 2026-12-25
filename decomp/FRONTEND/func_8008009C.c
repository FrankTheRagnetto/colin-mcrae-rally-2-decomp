/* menu_choose_player_count - Stores how many people will play, frees all driver places, and opens the next screen: profile choice, name entry for the challenge, or for two players in rally modes the question of how to share the race. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 a[7]; u8 n; } P;
typedef struct { s32 a, b; void *unk8; u8 c[0x1AC]; void (*cb)(void); } W;
extern P *D_80098824;
extern u8 D_8009B588;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
void menu_set_parent_page();
void menu_request_page(void *);
void race_set_player_count(u8);
void race_set_taking_turns(s32);
void race_reset_knockout_players(void);
void save_detach_all_profiles(void);
void menu_enable_card_entries(void);
void menu_start_guest_player();
void menu_update_car_choice_strip(void);
void *menu_get_championship_turns_page(void);
void *menu_get_single_rally_turns_page(void);
void *menu_get_single_stage_turns_page(void);
void *menu_get_driver_select_page(void);
void *menu_get_driver_initials_page(void);
void *menu_get_car_page(void);
W *menu_get_gearbox_page(void);

static inline void go(P *p, s32 mode) {
    race_set_taking_turns(mode);
    D_80098824 = p;
    menu_set_parent_page(menu_get_driver_select_page(), p);
    D_8009B588 = race_get_player_count();
    menu_request_page(menu_get_driver_select_page());
}

void menu_choose_player_count(P *arg0, s32 arg1) {
    race_set_player_count(arg0->n + 1);
    save_detach_all_profiles();
    menu_enable_card_entries();
    if (race_get_game_mode() == 4) {
        race_reset_knockout_players();
        race_set_taking_turns(0);
        menu_get_gearbox_page()->cb = 0;
        menu_get_gearbox_page()->unk8 = menu_get_driver_initials_page();
        menu_set_parent_page(menu_get_driver_initials_page(), arg0);
        D_8009B588 = race_get_player_count();
        menu_start_guest_player(arg0, arg1);
        return;
    }
    menu_get_gearbox_page()->cb = menu_update_car_choice_strip;
    menu_get_gearbox_page()->unk8 = menu_get_car_page();
    if (race_get_player_count() == 1) {
        go(arg0, 0);
    } else if (race_get_game_mode() == 3) {
        go(arg0, 1);
    } else if (race_get_player_count() == 2) {
        switch (race_get_game_mode()) {
        case 0:
            menu_request_page(menu_get_championship_turns_page());
            break;
        case 1:
            menu_request_page(menu_get_single_rally_turns_page());
            break;
        case 2:
            menu_request_page(menu_get_single_stage_turns_page());
            break;
        }
    } else {
        go(arg0, 1);
    }
}
