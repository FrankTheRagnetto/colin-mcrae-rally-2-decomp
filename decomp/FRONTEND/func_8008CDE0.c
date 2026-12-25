/* menu_set_active_pad - Chooses whose controller drives the current menu page: the second one only when it is plugged in and the players race together, otherwise the first. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098854;

void menu_set_active_pad(s32 arg0) {
    if (arg0 == 1) {
        if ((pad_get_connected_mask() >= 2U) && !(race_is_taking_turns() & 0xFF)) {
            if ((race_get_game_mode() & 0xFF) != 4) {
                D_80098854 = arg0;
                return;
            }
            goto block_5;
        }
        goto block_6;
    }
block_5:
block_6:
    D_80098854 = 0;
}
