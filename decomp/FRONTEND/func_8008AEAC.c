/* menu_pick_arcade_race_gearbox - Stores automatic or manual gears for an arcade single race, then opens the next page: the difficulty when alone, straight to the track list when two play, or the driver page if someone still has to choose. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;

void menu_pick_arcade_race_gearbox(void *arg0) {
    void *temp_s0;
    void *var_v0;
    s32 n;

    n = race_get_player_count() - 1;
    save_set_player_auto_gears((n - D_8009B588) & 0xFF, M2C_FIELD(arg0, u8 *, 0x1B));
    if (D_8009B588 == 0) {
        if ((race_get_player_count() & 0xFF) == 2) {
            M2C_FIELD(menu_get_driver_select_page(), void **, 8) = arg0;
            M2C_FIELD(menu_get_arcade_race_track_page(), void **, 8) = arg0;
            var_v0 = menu_get_arcade_race_track_page();
        } else {
            temp_s0 = menu_get_arcade_race_track_page();
            M2C_FIELD(temp_s0, void **, 8) = menu_get_arcade_race_level_page();
            M2C_FIELD(menu_get_arcade_race_level_page(), void **, 8) = arg0;
            var_v0 = menu_get_arcade_race_level_page();
        }
    } else {
        var_v0 = menu_get_driver_select_page();
    }
    menu_request_page(var_v0);
}
