/* race_update_clock - The race timer: moves the clock on by one step, then notes split times, lap times, finish times and the running order for every car still racing. */
typedef int s32; typedef unsigned char u8;
typedef struct { u8 pad[0x83]; u8 x83; u8 pad2[4]; } Car;
typedef struct { u8 pad[0x22]; u8 off[4]; } Race;
extern Race D_800DA3DC;
extern Car D_800E9358[];
s32 race_get_tracked_car_count(void);
void race_advance_clock(void);
u8 race_is_arcade(void);
u8 race_is_super_special_stage(void);
u8 race_has_car_changed_point(s32);
void race_note_car_progress_time(s32);
void race_update_positions(void);
void race_check_car_timing(s32);
u8 race_is_duel_rule_on(void);
void race_check_time_gap_win(s32);

void race_update_clock(void) {
    s32 n = race_get_tracked_car_count();
    s32 i;

    race_advance_clock();
    if (race_is_arcade() || race_is_super_special_stage()) {
        for (i = 0; i < n; i++) {
            D_800E9358[i].x83 = 0;
        }
        for (i = 0; i < n; i++) {
            if (D_800DA3DC.off[i] == 0 && race_has_car_changed_point(i)) {
                race_note_car_progress_time(i);
            }
        }
        race_update_positions();
    }
    for (i = 0; i < n; i++) {
        if (D_800DA3DC.off[i] == 0) {
            race_check_car_timing(i);
            if (race_is_duel_rule_on()) {
                race_check_time_gap_win(i);
            }
        }
    }
}
