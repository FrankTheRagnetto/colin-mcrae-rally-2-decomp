/* snd_reset_tyre_sounds - Clears the tyre and road sounds of all six cars, so that nothing is remembered as playing, at the start of a stage or before the next driver's turn. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s16 a[4]; s32 pad[4]; s16 unk18, unk1A; s32 b[10]; s32 c[10]; s32 pad2[13]; s32 unkA0, unkA4, unkA8, pad3[2]; } E;
extern u8 D_800D7A64;
extern s32 D_800E1D98[], D_800E1DB8[], D_800E1E98[], D_800E1EB8[];
extern E D_800E1FA8[];
extern s32 D_800E23E8;
void snd_free_tyre_sounds(void);
void sys_register_cleanup(void (*)(void), s32);

void snd_reset_tyre_sounds(void) {
    s32 i, j, k;

    D_800E23E8 = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 10; j++) {
            D_800E1FA8[i].b[j] = -1;
            D_800E1FA8[i].c[j] = -1;
        }
        D_800E1FA8[i].unkA4 = 0;
        D_800E1FA8[i].unkA0 = 0;
        for (k = 0; k < 4; k++) {
            D_800E1FA8[i].a[k] = -1;
        }
        D_800E1FA8[i].unk1A = -1;
        D_800E1FA8[i].unk18 = -1;
        D_800E1FA8[i].unkA8 = 25;
        D_800E1D98[i] = 0;
        D_800E1DB8[i] = 0;
        D_800E1E98[i] = 0;
        D_800E1EB8[i] = 0;
    }
    if (D_800D7A64 == 0) {
        sys_register_cleanup(snd_free_tyre_sounds, 0);
        D_800D7A64 = 1;
    }
}
