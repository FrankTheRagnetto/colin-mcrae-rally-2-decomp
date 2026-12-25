/* replay_restart_after_fade - Starts the replay behind the end-of-stage screen again from its beginning: the player's car, the second car where there is one, the camera and the ghost. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
extern s32 D_800DA320[];
void replay_start_playback(s32, s32, s32, u8);
u8 race_get_game_mode(void);
s8 car_get_pad_port(s32);
void replay_stop_playback(s32);
u8 race_is_super_special_stage(void);
u8 race_is_time_trial(void);
s8 ai_get_computer_driver(u8);
u8 race_is_taking_turns(void);
void cam_snap_to_car(u8);
u8 race_is_ghost_enabled(void);
void ai_stop_ghost(void);
void ai_start_ghost(s32, s32);

void replay_restart_after_fade(u8 arg0) {
    s32 *p;
    s32 i;

    p = D_800DA320;
    replay_start_playback(p[arg0], 0, 0, arg0);
    if (race_get_game_mode() == 4) {
        for (i = 0; i < 2; i++, p++) {
            if (car_get_pad_port(i) == -1) {
                replay_stop_playback(*p);
                replay_start_playback(*p, 0, 0, i);
            }
        }
    } else if (race_is_super_special_stage() != 0) {
        for (i = 0; race_is_time_trial() ? i < 1 : i < 2; p++, i++) {
            if (ai_get_computer_driver(i) != -1 || (race_is_taking_turns() != 0 && i == 1)) {
                replay_stop_playback(*p);
                replay_start_playback(*p, 0, 0, i);
            }
        }
    }
    cam_snap_to_car(arg0);
    if (race_is_time_trial() != 0 && race_is_ghost_enabled() != 0) {
        ai_stop_ghost();
        ai_start_ghost(0, 0);
    }
}
