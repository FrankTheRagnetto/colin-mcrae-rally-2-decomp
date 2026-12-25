/* menu_choose_stage - Takes the stage picked from the list if it is unlocked, then opens what comes next: the weather choice, the two-driver or arcade race rules, or the next general page. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
extern s8 D_8009AF30[];
s32 race_get_player_count(void);
s32 race_get_game_mode(void);
void menu_request_page(s32);
s32 menu_get_start_race_page(void);
s32 menu_get_single_race_options(void);
s32 menu_get_duel_rules_page(void);

void menu_choose_stage(void *arg0, s32 arg1) {
    s32 v;

    trk_set_stage(M2C_FIELD(arg0, u8 *, 7));
    if (D_8009AF30[M2C_FIELD(arg0, s8 *, 7)] == 1) {
        if ((race_get_game_mode() & 0xFF) == 2) {
            menu_open_weather_choice(arg0, arg1, 1);
            return;
        }
        if ((race_get_game_mode() & 0xFF) == 6) {
            if ((race_get_player_count() & 0xFF) == 2) {
                v = menu_get_duel_rules_page();
            } else {
                v = menu_get_single_race_options();
            }
        } else {
            v = menu_get_start_race_page();
        }
        menu_request_page(v);
    }
}
