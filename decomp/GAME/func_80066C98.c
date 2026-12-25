/* race_restart - Starts the run again after the player confirmed it in the pause menu: asks every player's game state to end, marks a restart and closes the pause. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 *race_get_state_table(void);
void sys_request_state_change(u8 *, s32, s32, s32);
void race_request_restart(void);
void menu_resume_race(void);
void race_restart(void) {
    u8 i;
    for (i = 0; i < *race_get_state_table(); i++) {
        sys_request_state_change(race_get_state_table(), i, 1, 3);
    }
    race_request_restart();
    menu_resume_race();
}
