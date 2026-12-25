/* menu_service_finish_player_turn - Ends one player's visit to the service area: passes to the next player, or goes on towards the stage when everyone has finished. (a best reading, not sure) */
typedef int s32;
s32 menu_get_service_players_left(void);
void menu_set_service_players_left(s32);
void *menu_service_get_state_machine(void);
void sys_request_state_change(void *, s32, s32, s32);

void menu_service_finish_player_turn(void) {
    void *o = menu_service_get_state_machine();
    s32 n = menu_get_service_players_left() - 1;

    if (n != 0) {
        sys_request_state_change(o, 0, 1, 2);
    } else {
        n = 1;
        sys_request_state_change(o, 0, 0, 2);
    }
    menu_set_service_players_left(n);
}
