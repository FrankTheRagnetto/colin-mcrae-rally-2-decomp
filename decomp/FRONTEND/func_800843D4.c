/* menu_choose_play_together_or_turns - When two drivers choose how to play, stores whether they drive at the same time or one after the other, then starts signing in the drivers one by one. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern void *D_80098824;
extern s8 D_8009B588;

void menu_choose_play_together_or_turns(void *arg0) {
    race_set_taking_turns(M2C_FIELD(arg0, u8 *, 7));
    D_80098824 = arg0;
    menu_set_parent_page(menu_get_driver_select_page(), arg0);
    D_8009B588 = race_get_player_count();
}
