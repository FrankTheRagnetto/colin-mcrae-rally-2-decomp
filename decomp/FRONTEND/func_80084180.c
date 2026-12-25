/* menu_close_driver_choice - When the player backs out of the driver choice before anyone has been chosen, returns to the menu they came from. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_80098824;
extern u8 D_8009B588;
u8 race_get_player_count(void);
void menu_request_page(s32);
void menu_set_active_pad(s32);

void menu_close_driver_choice(s32 arg0, u8 arg1) {
    menu_set_active_pad(0);
    if (arg1 != 0 && D_8009B588 == race_get_player_count()) {
        D_8009B588 = race_get_player_count();
        menu_request_page(D_80098824);
    }
}
