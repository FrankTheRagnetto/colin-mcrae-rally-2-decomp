/* race_play_countdown_calls - During the countdown, has the voice call the last three seconds and sets the start lights for races against other cars. */
typedef unsigned char u8; typedef int s32; typedef unsigned int u32;
extern s32 D_800D6EE0;
extern s32 D_800DB210;
extern u8 D_800DB214[][5];
extern s32 D_800DB3C0[];
extern void *D_800DE5D0[];
u8 race_has_rival_cars(void);
s32 race_get_countdown_time(void);
void snd_queue_speech(s32);
void trk_advance_start_lights(void);
s32 trk_get_car_route_point(void *);
void snd_play_codriver_queue(void);

void race_play_countdown_calls(s32 arg0) {
    s32 t = 500 - race_get_countdown_time();
    s32 q = t / 100;

    D_800DB210 = -1;
    D_800DB3C0[arg0] = trk_get_car_route_point(D_800DE5D0[arg0]);
    if (race_has_rival_cars()) {
        if (t % 100 < 0x14) {
            D_800DB210 = 6;
        } else if (q < 5) {
            D_800DB210 = q + 1;
        } else {
            D_800DB210 = -1;
        }
    }
    snd_play_codriver_queue();
    if (arg0 > 0 && D_800DB214[arg0 - 1][q] != 0) {
        D_800DB214[arg0][q] = 1;
        return;
    }
    if (arg0 == 0 && D_800DB214[0][q] == 0) {
        D_800DB214[0][q] = 1;
        trk_advance_start_lights();
        if (q == 2) {
            snd_queue_speech(D_800D6EE0 + 0x39);
        }
        if (q == 1) {
            snd_queue_speech(D_800D6EE0 + 0x3A);
        }
        if (q == 0) {
            snd_queue_speech(D_800D6EE0 + 0x3B);
        }
    }
    D_800DB3C0[arg0] = trk_get_car_route_point(D_800DE5D0[arg0]) - 1;
}
