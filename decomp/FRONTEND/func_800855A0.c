/* save_load_profile_for_editing - Loads the driver picked from the memory card list when the player is only managing profiles, then opens that driver's own page; an empty place just makes an error sound. */
typedef int s32; typedef unsigned char u8; typedef signed char s8;
typedef struct { u8 pad[7]; u8 val; u8 pad2[0xC]; } Item;
typedef struct { u8 pad[7]; s8 row; u8 pad2[0xC]; Item item[1]; } Menu;
void menu_set_edited_player(s32);
void save_assign_profile_slot(s32, s32);
void save_reset_player_profile(s32);
void race_enter_human_player(u8, u8);
s32 save_get_card_profile_count(s32);
u8 save_load_profile_from_list(s32, s32, s32);
s32 menu_get_driver_details_page(void);
void menu_request_page(s32);
void menu_play_sound(s32);

void save_load_profile_for_editing(Menu *arg0) {
    u8 page;
    s32 idx;

    menu_set_edited_player(0);
    save_assign_profile_slot(0, -1);
    save_reset_player_profile(0);
    race_enter_human_player(0, 0);
    page = arg0->item[arg0->row].val / 5;
    idx = (u8)(arg0->item[arg0->row].val % 5) + arg0->row * 5;
    if (idx < save_get_card_profile_count(page)) {
        if (save_load_profile_from_list(page, 0, idx)) {
            menu_request_page(menu_get_driver_details_page());
        }
    } else {
        menu_play_sound(4);
    }
}
