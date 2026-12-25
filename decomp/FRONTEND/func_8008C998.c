/* menu_build_all_pages - Builds every page when the menus open, puts the cursors back on the last kind of game played, and adds a row with a long scrolling text (it looks like the credits) once 30 minutes have been spent racing. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80098848;
extern s32 D_8009884C;
extern s8 D_80098850;
extern s32 D_800A3D70;

void menu_build_all_pages(s32 arg0, s32 arg1) {
    s32 temp_v1;
    void *temp_s0;
    void *temp_s0_2;

    D_800A3D70 = sys_get_clock_hundredths();
    if (!(menu_is_extra_entry_open() & 0xFF) && (save_get_total_driving_time(0) > 0x2BF20U)) {
        menu_set_extra_entry_open(1);
    }
    menu_reset_navigation();
    menu_set_sounds_enabled(0);
    menu_set_sounds(-1, -1, -1, -1, -1);
    menu_build_main_page();
    D_80098850 = 0;
    menu_build_language_page();
    menu_build_driver_details_page();
    menu_build_unused_driver_page();
    menu_build_driver_profile_page();
    menu_build_driver_details();
    menu_build_trophy_page();
    menu_build_rally_modes_page();
    menu_build_championship_start();
    menu_build_race_launch();
    menu_build_arcade_modes();
    menu_build_championship_players(race_get_player_count() & 0xFF);
    menu_build_arcade_race_players(race_get_player_count() & 0xFF);
    menu_build_championship_difficulty(race_get_difficulty() & 0xFF);
    menu_build_arcade_race_difficulty(race_get_difficulty() & 0xFF);
    menu_build_championship_cars();
    menu_build_championship_gearbox();
    menu_build_arcade_race_cars();
    menu_build_arcade_race_gearbox();
    menu_build_time_trial_cars();
    menu_build_time_trial_gearbox();
    menu_build_arcade_series();
    menu_build_arcade_race_tracks();
    menu_build_time_trial_tracks();
    menu_build_options_page();
    menu_build_display_options_page();
    menu_build_screen_position();
    menu_build_unused_display_page();
    menu_build_sound_options_page();
    menu_build_game_records_page();
    menu_build_championship_records();
    menu_build_game_rally_records_page();
    menu_build_game_stage_records_page();
    menu_build_arcade_records();
    menu_build_arcade_lap_records();
    menu_build_driver_records_page();
    menu_build_own_championship();
    menu_build_driver_rally_records_page();
    menu_build_driver_stage_records_page();
    menu_build_own_arcade_records();
    menu_build_own_lap_records();
    menu_build_settings_file();
    menu_build_controller_pages();
    menu_build_cheats_page();
    menu_build_credits();
    menu_build_championship_players_page(race_get_player_count() & 0xFF);
    menu_build_rally_players_page(race_get_player_count() & 0xFF);
    menu_build_stage_players_page(race_get_player_count() & 0xFF);
    menu_build_time_trial_players_page(race_get_player_count() & 0xFF);
    menu_build_challenge_players_page(race_get_player_count() & 0xFF);
    menu_build_championship_difficulty_page(race_get_difficulty() & 0xFF);
    menu_build_rally_difficulty_page(race_get_difficulty() & 0xFF);
    menu_build_stage_difficulty_page(race_get_difficulty() & 0xFF);
    menu_build_championship_turns_page(race_is_taking_turns() & 0xFF);
    menu_build_rally_turns_page(race_is_taking_turns() & 0xFF);
    menu_build_stage_turns_page(race_is_taking_turns() & 0xFF);
    menu_build_player_profile_page();
    menu_build_card_profile_list_page();
    menu_build_initials_entry_page();
    menu_build_full_name_entry_page();
    menu_build_profile_date();
    menu_build_rally_car_choice();
    menu_build_rally_gearbox_choice();
    menu_build_knockout_gearbox();
    menu_build_rally_choice();
    menu_build_stage_choice();
    menu_build_weather_choice();
    menu_build_single_race_options();
    menu_build_duel_options();
    menu_build_challenge_rivals_page();
    menu_build_knockout_setup();
    menu_build_exit_without_choice();
    D_80098848 = 0;
    D_8009884C = menu_get_first_page(arg0 & 0xFF);
    if (arg1 & 0xFF) {
        M2C_FIELD(menu_get_main_page(), s8 *, 7) = 1;
        menu_set_main_choice(1);
        M2C_FIELD(menu_get_rally_modes_page(), s8 *, 7) = 2;
        M2C_FIELD(menu_get_arcade_page(), s8 *, 7) = 1;
    } else {
        temp_v1 = race_get_game_mode() & 0xFF;
        if (temp_v1 >= 0) {
            if (temp_v1 < 5) {
                temp_s0 = menu_get_rally_modes_page();
                M2C_FIELD(temp_s0, s8 *, 7) = race_get_game_mode();
                M2C_FIELD(menu_get_main_page(), s8 *, 7) = 1;
                menu_set_main_choice(1);
                M2C_FIELD(menu_get_arcade_page(), s8 *, 7) = 1;
            } else if (temp_v1 < 8) {
                temp_s0_2 = menu_get_arcade_page();
                M2C_FIELD(temp_s0_2, s8 *, 7) = (s8) (race_get_game_mode() - 5);
                M2C_FIELD(menu_get_main_page(), s8 *, 7) = 2;
                menu_set_main_choice(2);
                M2C_FIELD(menu_get_rally_modes_page(), s8 *, 7) = 2;
            }
        }
    }
    menu_load_difficulty_names();
}
