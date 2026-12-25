/* menu_update_player_count_page - Keeps the number-of-players page moving; on the page for up to eight players it also works out again what can be chosen when a controller is plugged in or pulled out. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF84;
extern M2C_UNK D_8009B160;

void menu_update_player_count_page(s32 arg0) {
    if (arg0 == menu_get_challenge_players_page()) {
        if (D_8009AF84 != pad_get_connected_mask()) {
            menu_open_knockout_player_count(arg0, 0);
        }
    }
    menu_slide_title(&D_8009B160);
}
