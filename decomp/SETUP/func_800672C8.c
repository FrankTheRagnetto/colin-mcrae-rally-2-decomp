/* menu_begin_setup_turn - Starts the set-up screens for the player whose turn it is: shows that car, hides the others, turns the cars to their starting angle and puts the menu back at the beginning. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
typedef struct { s32 a[2]; } B8;
void sys_fill_memory(void *, s32, s32);
u8 race_get_player_count(void);
s32 menu_get_service_player(void);
void car_show_or_hide_in_setup(s32, s32);
void menu_start_car_turn(s32, B8 *);
void menu_service_reset_main(void);
void sys_request_state_change(s32, s32, s32, s32);
void menu_begin_setup_turn(s32 arg0, u8 arg1) {
    B8 buf;
    s32 i;
    sys_fill_memory(&buf, 0, 8);
    for (i = 0; i < race_get_player_count(); i++) {
        if (i == menu_get_service_player()) {
            car_show_or_hide_in_setup(i, 1);
        } else {
            car_show_or_hide_in_setup(i, 0);
        }
        menu_start_car_turn(i, &buf);
    }
    menu_service_reset_main();
    sys_request_state_change(arg0, arg1, 0, 2);
}
