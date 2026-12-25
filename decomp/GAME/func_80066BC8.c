/* menu_close_race_display - Leaves the race screen pause page: either puts the old display choices back, or keeps the new ones, copies most of them to the general settings and marks the profile as changed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_800D6B78;
extern u8 D_800DA204;
extern u8 D_800DA205;

void menu_close_race_display(s32 arg0, s32 arg1) {
    s32 temp_a1;

    temp_a1 = arg1 & 0xFF;
    if (temp_a1 != 0) {
        save_set_player_race_display((D_800D6B78 + race_get_current_turn()) & 0xFF, &D_800DA204);
        return;
    }
    save_set_player_race_display((D_800D6B78 + race_get_current_turn()) & 0xFF, &D_800DA205);
    hud_set_default_times_shown(((u8) D_800DA205 >> 2) & 1);
    hud_set_default_clock_shown(((u8) D_800DA205 >> 3) & 1);
    hud_set_default_progress_shown((u8) D_800DA205 >> 7);
    hud_set_default_codriver_signs(D_800DA205 & 3);
    save_mark_profile_changed(D_800D6B78 + (race_get_current_turn() & 0xFF));
}
