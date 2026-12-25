/* race_quit - The quit line of the pause menu: ends the run for every player, marks that the race must be left, and closes the pause. In challenge mode it also leaves a mark on the knockout board. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 *race_get_state_table(void);
void sys_request_state_change(u8 *, s32, s32, s32);
void race_request_exit(void);
u8 race_get_game_mode(void);
s32 *race_get_knockout_bracket(void);
void menu_resume_race(void);
void race_quit(void) {
    u8 i;
    for (i = 0; i < *race_get_state_table(); i++) {
        sys_request_state_change(race_get_state_table(), i, 1, 3);
    }
    if (race_get_game_mode() == 4) {
        *race_get_knockout_bracket() |= 0x800000;
    }
    race_request_exit();
    menu_resume_race();
}
