/* snd_mute_tyre_sounds - Silences all the tyre and road surface sounds, for example when the game is paused. */
typedef unsigned char u8; typedef int s32;
typedef struct { u8 pad0[0x1C]; s32 voices[10]; u8 pad44[0x70]; } Channel;
extern Channel D_800E1FA8[6];
u8 snd_is_playing(s32);
void snd_set_effect_volume(s32, s32);

void snd_mute_tyre_sounds(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 10; j++) {
            if (snd_is_playing(D_800E1FA8[i].voices[j])) {
                snd_set_effect_volume(D_800E1FA8[i].voices[j], 0);
            }
        }
    }
}
