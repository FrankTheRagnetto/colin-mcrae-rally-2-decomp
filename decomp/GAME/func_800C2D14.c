/* snd_init_crash_effects - Prepares the crash sounds before a stage: says where the hits, scrapes and breakages start in the sound set and marks the four playing places as empty. */
typedef int s32;
extern s32 D_800E1D2C;
extern s32 D_800E1D30;
extern s32 D_800E1D34;
extern s32 D_800E1D38[4];

void snd_init_crash_effects(void) {
    s32 i;
    s32 v = -1;

    D_800E1D2C = 0x234;
    D_800E1D30 = 0x24E;
    D_800E1D34 = 0x254;
    for (i = 3; i >= 0; i--) {
        D_800E1D38[i] = v;
    }
}
