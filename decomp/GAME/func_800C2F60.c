/* snd_play_body_scrape - Plays the sound of the car's body striking or scraping the ground when it is not on its wheels, using a special sample for hard scraping and a random one of four otherwise. (a best reading, not sure) */
typedef int s32; typedef unsigned char u8;
extern u8 *D_800E1D30;
s32 rand(void);
void snd_play_crash_effect(s32, u8 *, s32, s32);

void snd_play_body_scrape(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    if (arg2) {
        snd_play_crash_effect(arg0, D_800E1D30 + 4, arg1, arg3);
    } else {
        snd_play_crash_effect(arg0, D_800E1D30 + rand() % 4, arg1, arg3);
    }
}
