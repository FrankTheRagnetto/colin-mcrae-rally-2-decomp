/* menu_pick_arcade_series - Confirms the arcade championship series: starts from its first race, sets three laps and moves on to the next page. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_pick_arcade_series(void *arg0) {
    race_set_arcade_level(M2C_FIELD(arg0, u8 *, 7));
    race_set_arcade_race(0);
    race_set_lap_count(3);
    menu_request_page(menu_get_start_race_page());
}
