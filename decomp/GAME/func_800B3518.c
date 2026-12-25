/* race_restart_when_dark - Asks for the race to be started again, for every player at once. */
typedef int s32; typedef unsigned char u8;
u8 *race_get_state_table(void);
void race_request_restart(void);
void sys_request_state_change();

void race_restart_when_dark(void) {
    u8 i;

    for (i = 0; i < *race_get_state_table(); i++) {
        sys_request_state_change(race_get_state_table(), i, 1, 3);
    }
    race_request_restart();
}
