/* menu_confirm_knockout_gearbox - Stores the gears choice of a knock-out driver, then calls the next driver to sign in, or opens the knock-out settings when everybody is in. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;
s32 race_get_player_count(void);
void menu_set_parent_page(void *, s32);
void menu_request_page(s32);
void *menu_get_driver_select_page(void);
void *menu_get_challenge_settings_page(void);

void menu_confirm_knockout_gearbox(void *arg0) {
    s32 n;
    s32 var_v0;

    n = race_get_player_count() - 1;
    save_set_player_auto_gears((n - D_8009B588) & 0xFF, M2C_FIELD(arg0, u8 *, 0x1B));
    if (D_8009B588 == 0) {
        menu_unlock_rally_rows();
        var_v0 = (s32) menu_get_challenge_settings_page();
    } else {
        menu_set_parent_page(menu_get_driver_select_page(), (s32) arg0);
        var_v0 = (s32) menu_get_driver_select_page();
    }
    menu_request_page(var_v0);
}
