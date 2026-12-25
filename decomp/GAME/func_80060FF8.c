/* race_update_ready_state - First moment of a stage: resets everything for a fresh start, puts each player's chosen camera in place, runs one turn of the race and then hands over to the countdown (or to the demo or special scene). (a best reading, not sure) */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 unk0; u8 pad[7]; } P;
typedef struct { s32 unk0; P *unk4; } A;
typedef struct { s32 unk0; u8 *unk4; } B;
extern s32 D_800D6B44;
extern s32 D_800D9188;
u8 race_get_game_mode(void);
u8 sys_is_attract_demo(void);
s32 cam_get_player_view(u8);
u8 race_get_view_count(void);
void car_clear_carried_state(void);
void car_set_rally_default_setups(void);
u8 race_is_championship_finale(void);
void sys_request_state_change(void *, u8, u8, s32);
void race_run_tick(s32, s32);
void race_request_clock_reset(void);
u8 race_get_current_turn(void);
B *race_get_state_table(void);
void race_prepare_start(void);
void cam_watch_car(u8, s32, u8, u8);
u8 cam_is_view_available(u8, s32);
void pad_enable_vibration(void);

void race_update_ready_state(A *arg0, u8 arg1) {
    s32 i;

    race_request_clock_reset();
    if (arg1 == 0) {
        if (D_800D9188 != 0) {
            race_prepare_start();
            D_800D6B44 = 1;
            D_800D9188 = 0;
            if (*race_get_state_table()->unk4 != 10) {
                pad_enable_vibration();
            }
        }
        for (i = 0; i < race_get_view_count(); i++) {
            if (!sys_is_attract_demo() && !race_is_championship_finale()) {
                if (cam_is_view_available(i, cam_get_player_view(race_get_current_turn() + i))) {
                    cam_watch_car(i, cam_get_player_view(race_get_current_turn() + i), i, 0);
                } else {
                    cam_is_view_available(i, 4);
                    cam_watch_car(i, 4, i, 0);
                }
            } else {
                cam_watch_car(i, 7, i, 0);
            }
        }
        D_800D6B44--;
        race_run_tick(arg0->unk4[arg1].unk0, 0);
    }
    if (D_800D6B44 <= 0) {
        if (sys_is_attract_demo()) {
            sys_request_state_change(arg0, arg1, 6, 2);
        } else if (race_get_game_mode() == 4) {
            sys_request_state_change(arg0, arg1, 5, 2);
        } else if (race_is_championship_finale()) {
            car_set_rally_default_setups();
            car_clear_carried_state();
            sys_request_state_change(arg0, arg1, 1, 2);
        } else {
            sys_request_state_change(arg0, arg1, 0, 2);
        }
    }
}
