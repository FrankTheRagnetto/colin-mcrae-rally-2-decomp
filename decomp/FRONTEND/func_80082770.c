/* menu_confirm_gearbox - Stores manual or automatic gears for the current player, then opens the profile screen of the next player or, after the last one, the rally list, the challenge set-up or the start. */
typedef int s32; typedef unsigned char u8;
extern u8 D_8009B588;
void menu_set_active_pad(s32);
s32 race_get_player_count(void);
u8 race_get_game_mode(void);
void save_set_player_auto_gears(u8, u8);
void menu_set_parent_page(void *, u8 *);
void menu_request_page(void *);
void menu_start_guest_player(u8 *, s32);
void menu_unlock_rally_rows(void);
void *menu_get_start_race_page(void);
void *menu_get_rally_page(void);
void *menu_get_driver_select_page(void);
void *menu_get_driver_initials_page(void);
void *menu_get_challenge_settings_page(void);

void menu_confirm_gearbox(u8 *arg0, s32 arg1) {
    menu_set_active_pad(0);
    save_set_player_auto_gears(race_get_player_count() - 1 - D_8009B588, arg0[0x1B]);
    if (D_8009B588 == 0) {
        switch (race_get_game_mode()) {
        case 0:
            menu_request_page(menu_get_start_race_page());
            break;
        case 1:
        case 2:
        case 3:
            menu_unlock_rally_rows();
            menu_set_parent_page(menu_get_rally_page(), arg0);
            menu_request_page(menu_get_rally_page());
            break;
        case 4:
            menu_set_parent_page(menu_get_challenge_settings_page(), arg0);
            menu_request_page(menu_get_challenge_settings_page());
            break;
        case 5:
        case 6:
        case 7:
            break;
        }
    } else {
        menu_set_parent_page(menu_get_driver_select_page(), arg0);
        if (race_get_game_mode() != 4) {
            menu_request_page(menu_get_driver_select_page());
        } else {
            menu_start_guest_player(arg0, arg1);
            menu_request_page(menu_get_driver_initials_page());
        }
    }
}
