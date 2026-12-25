/* race_restart_through_setup - The second kind of restart, offered after a single rally or a time trial: it leaves the race and goes back through the program that comes before it, instead of starting again on the spot. (a best reading, not sure) */
typedef int s32; typedef unsigned char u8;
u8 *race_get_state_table(void);
void race_request_restart(void);
void race_request_restart_via_setup(void);
void sys_request_state_change();

void race_restart_through_setup(void) {
    u8 i;

    for (i = 0; i < *race_get_state_table(); i++) {
        sys_request_state_change(race_get_state_table(), i, 1, 3);
    }
    race_request_restart();
    race_request_restart_via_setup();
}
