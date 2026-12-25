/* menu_update_arcade_players_page - Keeps the two-player choice switched off in the arcade menu while no second controller is plugged in, then does the usual page update. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { u8 pad[0x28]; u32 lo:16, flag:1, hi:15; } S;
u32 pad_get_connected_mask();
void menu_update_arcade_players_page(S *arg0) {
    if (pad_get_connected_mask() < 2) {
        arg0->flag = 0;
    } else {
        arg0->flag = 1;
    }
    menu_update_player_count_page(arg0);
}
