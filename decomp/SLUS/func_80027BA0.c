/* snd_shut_down - Silences everything, forgets all voices and sound banks and closes the sound chip. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 mask; s16 l, r; } CAttr;
typedef struct { s32 mask; s32 mode; s16 l, r; } RAttr;
typedef struct { u8 a[7]; u8 b7, b8, b9; s32 unkC; } Ch;
extern s32 D_80049A94;
extern u8 D_80049A9B;
extern RAttr D_80054C64;
extern CAttr D_80054CA4;
extern s32 D_80054D24[];
extern s32 D_80054D34[];
extern Ch D_80054D44[];
extern s32 D_80054EC4[];
void SpuQuit(void);
void SpuSetCommonAttr(CAttr *);
void SpuSetVoiceAttr(RAttr *);

s32 snd_shut_down(void) {
    s32 i, j;

    D_80054CA4.mask = 3;
    D_80054CA4.l = 0;
    D_80054CA4.r = 0;
    SpuSetCommonAttr(&D_80054CA4);
    D_80054C64.mask = 0xFFFFFF;
    D_80054C64.mode = 3;
    D_80054C64.l = 0;
    D_80054C64.r = 0;
    SpuSetVoiceAttr(&D_80054C64);
    for (i = 0; i < 24; i++) {
        Ch *c;
        D_80054EC4[i] = 2;
        c = &D_80054D44[i];
        c->b7 = 0;
        c->b8 = 0;
        c->b9 = 0xFF;
        c->unkC = 0;
    }
    SpuQuit();
    for (j = 0; j < D_80049A94; j++) {
        D_80054D24[j] = 0;
        D_80054D34[j] = 0;
    }
    D_80049A94 = 0;
    D_80049A9B = 0;
    return 1;
}
