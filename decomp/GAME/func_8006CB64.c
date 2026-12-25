/* race_update_demo_state - Runs the self-playing demo: starts a recorded drive with no vibration and leaves when the recording ends or the lap is done. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#define NULL 0
typedef struct { u8 unk0; u8 pad1[7]; } Item;
typedef struct { s32 unk0; Item *unk4; } Menu;
extern u8 D_800D6BC2;
extern u8 D_800D6BC3;
extern u8 D_800DA2B4;
extern s32 D_800DA320[];
void replay_start_playback(s32, s32, s32, s32);
u8 race_get_game_mode(void);
void car_set_pad_port(s32, s32);
void pad_disable_vibration(void);
s32 race_get_lap(s32);
u8 replay_is_playing(s32);
u8 *race_get_state_table(void);
void sys_request_state_change(u8 *, u8, s32, s32);
void race_request_exit(void);
void race_run_tick(u8, s32);

void race_update_demo_state(Menu *arg0, u8 arg1) {
    u8 f;
    s32 i;

    if (D_800D6BC2 != 0) {
        D_800D6BC2 = 0;
        D_800D6BC3 = 1;
        replay_start_playback(D_800DA320[0], 0, 0, 0);
    }
    if (race_get_game_mode() == 6) {
        car_set_pad_port(0, -1);
    }
    if (arg1 == 0) {
        pad_disable_vibration();
        f = 1;
        if (race_get_game_mode() == 6) {
            f = race_get_lap(0) > 0;
        } else if (replay_is_playing(0) != 0) {
            f = 0;
        }
        if (f != 0) {
            for (i = 0; i < *race_get_state_table(); i++) {
                sys_request_state_change(race_get_state_table(), i, 1, 3);
            }
            race_request_exit();
        }
        race_run_tick(arg0->unk4[arg1].unk0, 1);
        D_800DA2B4 = 1;
    }
}
