/* menu_leave_for_race - Last step of the menus: starts the game that was chosen, or, if nobody has touched the controller, sets up and starts the self-playing demo. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
u8 race_get_player_count(void);
u8 race_get_game_mode(void);
u8 sys_is_attract_demo(void);
void race_set_duel_rules_on(s32);
void race_set_up_attract_demo(void);
void menu_request_exit(s8, s8, s8);

static inline s32 chk(void) {
    if (race_get_player_count() == 2 && race_get_game_mode() == 6) return 1; return 0;
}

void menu_leave_for_race(void) {
    s32 x;
    race_set_duel_rules_on(chk());
    if (sys_is_attract_demo()) {
        race_set_up_attract_demo();
        menu_request_exit(0, 0, 1);
    } else {
        menu_request_exit(1, 0, 0);
    }
}

