/* menu_confirm_driver_birth_date - Confirms the date chosen for a new driver, stores it in the profile, tries to save the profile to the memory card, and moves on when that has gone well. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80098834;

void menu_confirm_driver_birth_date(void *arg0) {
    save_set_profile_date(menu_get_edited_player(), M2C_FIELD(arg0, u8 *, 0x43) + 1, M2C_FIELD(arg0, u8 *, 0x2F) + 1, M2C_FIELD(arg0, u8 *, 0x1B));
    if (save_store_player_profile(menu_get_edited_player()) & 0xFF) {
        menu_request_page(menu_get_page_after_profile_setup());
        D_80098834 = 0;
        if (menu_is_profile_editing() & 0xFF) {
            race_enter_human_player(menu_get_edited_player() & 0xFF, 0);
            save_detach_player_profile(menu_get_edited_player());
        }
    }
}
