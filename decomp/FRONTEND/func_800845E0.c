/* menu_create_driver_from_manager - In the driver management menu, starts a brand new driver profile: picks a free place, fills it with starting values and opens the page for typing the initials. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80098834;
extern u8 D_8009B588;

void menu_create_driver_from_manager(s32 arg0) {
    D_80098834 = 1;
    menu_set_edited_player(0);
    save_assign_profile_slot(menu_get_edited_player(), -1);
    save_reset_player_profile(menu_get_edited_player());
    race_enter_human_player(menu_get_edited_player() & 0xFF, 0);
    menu_set_parent_page(menu_get_driver_initials_page(), arg0);
    menu_set_page_after_name(menu_get_driver_name_page());
    menu_set_page_after_profile_setup(arg0);
    menu_set_name_entry_heading(text_get_string(0xB));
    D_8009B588 -= 1;
    menu_request_page(menu_get_driver_initials_page());
}
