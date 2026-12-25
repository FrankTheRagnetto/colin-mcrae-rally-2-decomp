/* menu_open_loaded_driver_page - In the driver management menu, takes one of the already loaded driver profiles, gives it to the first player and opens the next page for it. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;

void menu_open_loaded_driver_page(void *arg0) {
    s32 temp_s0;

    temp_s0 = save_find_free_profile(M2C_FIELD(arg0, s8 *, 7) - 2);
    menu_set_edited_player(0);
    save_assign_profile_slot((race_get_player_count() & 0xFF) - D_8009B588, temp_s0);
    race_enter_human_player((race_get_player_count() - D_8009B588) & 0xFF, 0);
    menu_request_page(menu_get_driver_details_page());
    D_8009B588 -= 1;
}
