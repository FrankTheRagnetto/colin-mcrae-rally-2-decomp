/* race_load_cars_state - Loading step before a race: loads the cars and takes the loading bar to 100 percent; if they cannot be loaded it gives the race up. */
typedef unsigned char u8; typedef int s32;
void sys_set_program(s32);
s32 race_is_taking_turns(void);
void race_close_down(void);
void race_mark_not_set_up(void);
s32 car_prepare_for_race(void);
void trk_reset_all_route_progress();
void sys_request_state_change();
void menu_draw_loading_bar();
void gfx_set_background_dimmed();
extern s32 D_800D9188;

void race_load_cars_state(u8 *arg0, s32 arg1) {
    s32 i;

    if (!(arg1 & 0xFF)) {
        trk_reset_all_route_progress();
        if (!(car_prepare_for_race() & 0xFF)) {
            for (i = 0; i < *arg0; i++) {
                sys_request_state_change(arg0, i & 0xFF, 1, 3);
            }
            sys_set_program(1);
            race_close_down();
            race_mark_not_set_up();
            return;
        }
        menu_draw_loading_bar(0x64, 1);
        if (race_is_taking_turns() & 0xFF) {
            gfx_set_background_dimmed(0, 0, 0, 0);
        } else {
            gfx_set_background_dimmed(0, 0x78, 0x90, 0xB5);
        }
    }
    D_800D9188 = 1;
    sys_request_state_change(arg0, arg1 & 0xFF, 0, 2);
}
