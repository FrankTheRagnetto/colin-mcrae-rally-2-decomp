/* menu_close_driver_initials - Leaves the initials page. If the player went back during a knock-out sign-in, returns to the previous driver, or to the page asking how many drivers when there is none. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
extern u8 D_80054B6C[];
extern s32 D_8009AF50;
extern u8 D_8009B588;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
void menu_request_page(void *);
void menu_set_diagonals_allowed(s8);
void menu_set_name_entry_heading(u8 *);
u8 menu_is_profile_editing(void);
void menu_set_name_entry_active(s8);
void menu_set_edited_player(s32);
void *menu_get_challenge_players_page(void);
void menu_set_active_pad(s32);
s32 text_get_string(s32);
void sprintf(u8 *, s32, s32);

void menu_close_driver_initials(s32 arg0, u8 arg1) {
    menu_set_active_pad(0);
    menu_set_diagonals_allowed(0);
    if (arg1) {
        menu_set_name_entry_active(0);
        if (race_get_game_mode() == 4 && menu_is_profile_editing() == 0) {
            if (--D_8009AF50 > 0) {
                s32 n;
                s32 str;

                D_8009B588++;
                n = race_get_player_count() - 1;
                menu_set_edited_player(n - D_8009B588);
                str = text_get_string(0xC5);
                sprintf(D_80054B6C, str, race_get_player_count() - D_8009B588);
                menu_set_name_entry_heading(D_80054B6C);
            } else {
                menu_request_page(menu_get_challenge_players_page());
            }
        }
    }
}
