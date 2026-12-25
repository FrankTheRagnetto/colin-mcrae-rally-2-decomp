/* race_restart_from_setup - The second kind of restart, offered in two game modes, time trial included: ends the run and leaves the race program, instead of starting again on the spot. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 *race_get_state_table(void);
void sys_request_state_change(u8 *, s32, s32, s32);
void race_request_restart(void);
void race_request_restart_via_setup(void);
void menu_resume_race(void);
void race_restart_from_setup(void) {
    u8 i;
    for (i = 0; i < *race_get_state_table(); i++) {
        sys_request_state_change(race_get_state_table(), i, 1, 3);
    }
    race_request_restart();
    race_request_restart_via_setup();
    menu_resume_race();
}
