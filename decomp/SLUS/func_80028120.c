/* snd_silence_all_voices - Silences all 24 sound channels at once and marks them free. */
typedef unsigned char u8; typedef short s16; typedef int s32;
typedef struct { s32 voice; s32 mask; s16 volL, volR; } Attr;
typedef struct { s32 x0; u8 p4[3]; u8 x7, x8, x9; u8 pA[2]; s32 xC; } Voice;
extern Attr D_80054C64;
extern Voice D_80054D44[];
extern s32 D_80054EC4[];
void SpuSetVoiceAttr(Attr *);

void snd_silence_all_voices(void) {
    s32 i;

    D_80054C64.voice = 0xFFFFFF;
    D_80054C64.mask = 3;
    D_80054C64.volL = 0;
    D_80054C64.volR = 0;
    SpuSetVoiceAttr(&D_80054C64);
    for (i = 0; i < 24; i++) {
        D_80054EC4[i] = 2;
        D_80054D44[i].x7 = 0;
        D_80054D44[i].x8 = 0;
        D_80054D44[i].x9 = 0xFF;
        D_80054D44[i].xC = 0;
    }
}
