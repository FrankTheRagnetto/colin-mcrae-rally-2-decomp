/* menu_choose_card_profile - Loads the profile picked from a memory card for the current player and opens the car choice; an empty place or a profile another player is using only gives the error sound. */
typedef unsigned char u8; typedef signed char s8; typedef int s32;
typedef struct { u8 v; u8 a[0x13]; } Row;
typedef struct { u8 a[7]; s8 row; u8 b[0x13]; Row rows[5]; } M;
extern u8 D_8009B588;
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
void menu_set_parent_page(void *, void *);
void menu_request_page(void *);
void menu_play_sound(s32);
void race_enter_human_player(u8, u8);
u8 save_load_profile_from_list(s32, s32, s32);
s32 save_get_card_profile_count(s32);
void save_get_card_free_blocks(s32);
u8 save_is_card_profile_in_use(s32, s32);
u8 menu_is_profile_editing(void);
void save_load_profile_for_editing();
void *menu_get_driver_select_page(void);
void *menu_get_car_page(void);
void *menu_get_challenge_gearbox_page(void);
void *menu_get_arcade_champ_car_page(void);
void *menu_get_arcade_race_car_page(void);
void *menu_get_arcade_trial_car_page(void);

void menu_choose_card_profile(M *arg0, s32 arg1) {
    void *w;
    s32 n, k;
    u8 q, ok;

    if (menu_is_profile_editing()) {
        save_load_profile_for_editing(arg0, arg1);
        return;
    }
    D_8009B588++;
    switch (race_get_game_mode()) {
    case 4:
        w = menu_get_challenge_gearbox_page();
        break;
    case 5:
        w = menu_get_arcade_champ_car_page();
        break;
    case 6:
        w = menu_get_arcade_race_car_page();
        break;
    case 7:
        w = menu_get_arcade_trial_car_page();
        break;
    default:
        w = menu_get_car_page();
        break;
    }
    q = arg0->rows[arg0->row].v / 5;
    k = (u8)(arg0->rows[arg0->row].v % 5) + arg0->row * 5;
    n = save_get_card_profile_count(q);
    save_get_card_free_blocks(q);
    if (k < n && !save_is_card_profile_in_use(q, k)) {
        ok = save_load_profile_from_list(q, race_get_player_count() - D_8009B588, k);
        race_enter_human_player(race_get_player_count() - D_8009B588, 0);
        if (ok) {
            menu_set_parent_page(w, menu_get_driver_select_page());
            menu_request_page(w);
        }
    } else {
        menu_play_sound(4);
    }
    D_8009B588--;
}
