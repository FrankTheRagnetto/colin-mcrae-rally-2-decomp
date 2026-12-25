/* race_update_driving_state - Runs the race while a player is driving: refreshes the stopwatch, checks whether they have crossed the finish, and if so ends their run and switches to a trackside view. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16; typedef int s32; typedef unsigned int u32;
typedef struct { s32 p0; u8 *p4; } Obj;
extern s8 D_800D6BC6;
extern s32 D_800DA2C0[];
extern s32 D_800DA2D0;
extern u8 D_800DA2D8[];
extern u8 D_800E57D0[];
u8 race_get_view_count(void);
u8 race_is_head_to_head_stage(void);
u8 race_is_duel_rule_on(void);
void sys_request_state_change(Obj *, u8, u8, u32);
s32 sys_get_clock_hundredths(void);
void race_run_tick(u8, s32);
void race_update_stopwatch(s32);
void cam_change_view(s32, s32, s32, s32, s32);
u8 cam_get_watched_car(u8);
void car_store_final_damage(s32);
u8 car_are_cars_touching(void);
u8 race_has_car_finished(s32);
s32 race_get_car_progress_point(s32);
s32 race_get_car_position(s32);
u8 race_is_duel_decided(void);
void race_retire_car_after_collision(s32);

void race_update_driving_state(Obj *arg0, u8 arg1) {
    u8 done;
    u8 last;

    race_update_stopwatch(arg1);
    done = race_has_car_finished(arg1);
    if (race_is_duel_rule_on() && race_is_duel_decided()) {
        done = 1;
    }
    if (race_is_head_to_head_stage() && car_are_cars_touching()) {
        if (__builtin_abs(race_get_car_progress_point(0) - race_get_car_progress_point(1)) < 3) {
            if (race_get_car_position(0) < race_get_car_position(1)) {
                D_800D6BC6 = 1;
            } else {
                D_800D6BC6 = 0;
            }
            if (arg1 == D_800D6BC6) {
                race_retire_car_after_collision(arg1);
                done = 1;
                D_800E57D0[arg1] = 1;
            }
        }
    }
    if (done) {
        D_800DA2D0++;
        D_800DA2D8[arg1] = 1;
        car_store_final_damage(arg1);
        D_800DA2C0[arg1] = sys_get_clock_hundredths();
        sys_request_state_change(arg0, arg1, 0, 2);
    }
    last = D_800DA2D0 == race_get_view_count();
    if (arg1 == 0) {
        race_run_tick(*arg0->p4, last);
    }
    if (done) {
        cam_change_view(arg1, 7, 0xFFFF, cam_get_watched_car(arg1), 0);
    }
}
