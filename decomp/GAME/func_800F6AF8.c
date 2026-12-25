/* hud_play_duel_sounds - Plays the sounds of the special two-driver rules: beeps for the driver falling behind that rise in pitch over the last six seconds, a sound when a lap is led, and a closing sound. */
typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32;
extern s32 D_800E11F4;
extern u8 D_800E146C[];
extern u8 D_800E149C[];
extern u8 D_800E14AC[];
extern u8 D_800E14C0;
s32 race_get_duel_rule(void);
s32 race_get_winning_time_gap(void);
s32 snd_get_speech_volume(void);
void snd_play_split_result(s32, s32);
s32 snd_get_duel_sample_base(s32);
u8 race_is_lap_completed_now(s32);
s32 race_get_car_position(s32);
u8 race_get_laps_led(s32);
s32 race_get_duel_gap_time(void);
s32 race_get_duel_gap_leader(void);
u8 race_is_duel_gap_running(void);
u8 race_is_duel_decided(void);
s32 snd_play_effect(s32, s32);
void snd_set_effect_pitch(s32, s32);

void hud_play_duel_sounds(s32 arg0) {
    s32 t, vol;

    if (race_is_duel_decided()) {
        if (D_800E14C0 == 0) {
            D_800E14C0 = 1;
            if (race_get_duel_rule() == 1)
                snd_play_effect(snd_get_duel_sample_base(arg0) + 2, snd_get_speech_volume());
            else
                snd_play_effect(snd_get_duel_sample_base(arg0) + 1, snd_get_speech_volume());
        }
        return;
    }
    switch (race_get_duel_rule()) {
    case 1:
        if (race_is_lap_completed_now(arg0)) {
            if (race_get_car_position(arg0) == 0)
                snd_play_effect(snd_get_duel_sample_base(arg0) + 1, snd_get_speech_volume());
            else
                snd_play_split_result(arg0, 1);
            t = race_get_winning_time_gap();
            t -= race_get_duel_gap_time() / 100;
            D_800E11F4 = t;
        }
        if (race_is_duel_gap_running() && race_get_duel_gap_leader() != arg0) {
            t = race_get_winning_time_gap();
            t -= race_get_duel_gap_time() / 100;
            if (t < D_800E11F4) {
                D_800E11F4 = t;
                if (t >= 6)
                    vol = 0x3C00;
                else
                    vol = (6 - t) * 0x140 + 0x3C00;
                if (D_800E11F4 != 0)
                    snd_set_effect_pitch(snd_play_effect(snd_get_duel_sample_base(arg0), snd_get_speech_volume()), vol);
            }
        }
        break;
    case 2:
        if (race_is_lap_completed_now(arg0)) {
            if (D_800E149C[arg0] != race_get_laps_led(arg0)) {
                D_800E149C[arg0] = race_get_laps_led(arg0);
                D_800E146C[arg0] = 1;
                D_800E14AC[arg0] = 0x7D;
                snd_play_effect(snd_get_duel_sample_base(arg0) + 1, snd_get_speech_volume());
            }
        }
        break;
    }
}
