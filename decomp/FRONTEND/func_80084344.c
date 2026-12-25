/* menu_choose_difficulty - Stores the difficulty the player picked; in the first arcade mode it also sets up a one-player game and goes on to its driver choice. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_choose_difficulty(void *arg0) {
    race_set_difficulty(M2C_FIELD(arg0, u8 *, 7));
    if ((race_get_game_mode() & 0xFF) == 5) {
        menu_start_single_arcade();
    }
}
