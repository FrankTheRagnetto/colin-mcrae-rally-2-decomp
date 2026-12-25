/* menu_confirm_duel_rules - Stores the rules of a two-driver race: how it is won, the number that goes with that rule (laps, seconds of gap or laps in the lead), and the catch-up switch. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_confirm_duel_rules(void *arg0) {
    u32 temp_v0;

    race_set_rival_count(0);
    race_set_duel_rule(M2C_FIELD(arg0, u8 *, 0x1B));
    race_set_catch_up_help(M2C_FIELD(arg0, u8 *, 0x43));
    temp_v0 = race_get_duel_rule();
    switch (temp_v0) {                              /* irregular */
    case 0:
        race_set_lap_count((M2C_FIELD(arg0, u8 *, 0x2F) + 1) & 0xFF);
        race_set_saved_laps(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        break;
    case 1:
        race_set_duel_time_gap(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        race_save_duel_time_gap(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        break;
    case 2:
        race_set_duel_laps_to_lead(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        race_save_duel_laps_led(M2C_FIELD(arg0, u8 *, 0x2F) + 1);
        break;
    }
    menu_request_page(menu_get_start_race_page());
}
