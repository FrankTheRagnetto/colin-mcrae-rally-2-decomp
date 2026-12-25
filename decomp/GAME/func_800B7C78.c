/* snd_play_split_result - Plays the short sound that tells a player whether a timing point went well or badly. Silent in demos and replays. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32;
u8 sys_is_attract_demo(void);
u8 replay_is_playing(u8);
s32 snd_get_speech_volume(void);
s32 snd_get_car_sample_base(s32);
void snd_play_effect(s32, s32);
void snd_play_split_result(s32 arg0, u8 arg1) {
    if (!sys_is_attract_demo() && !replay_is_playing(arg0)) {
        if (arg1) {
            snd_play_effect(snd_get_car_sample_base(arg0) + 0xD, snd_get_speech_volume() * 3 / 4);
        } else {
            snd_play_effect(snd_get_car_sample_base(arg0) + 0xE, snd_get_speech_volume());
            snd_play_effect(snd_get_car_sample_base(arg0) + 0xE, snd_get_speech_volume());
        }
    }
}
