/* race_quit_from_results - The quit choice after a race: tells the game to leave for good. In the knockout tournament it also marks the tournament board as abandoned. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
u8 *race_get_state_table();
s32 *race_get_knockout_bracket();
void sys_request_state_change();
void race_request_exit(void);
extern u32 D_8004C660;

void race_quit_from_results(void) {
    s32 *p;
    s32 i;
    u32 n;

    i = 0;
    while (1) {
        n = (u8)i;
        if (n >= *race_get_state_table()) break;
        i++;
        sys_request_state_change(race_get_state_table(), n, 1, 3);
    }
    if (((D_8004C660 >> 3) & 0x7F) == 4) {
        p = race_get_knockout_bracket();
        *p |= 0x800000;
    }
    race_request_exit();
}
