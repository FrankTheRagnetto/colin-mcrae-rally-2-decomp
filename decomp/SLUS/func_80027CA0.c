/* snd_start_up - Starts the sound system from clean: 24 free voices, no sound bank, full overall volume; if it was already running it closes it first. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 p[7]; u8 u7, u8_, u9; s32 uC; } E;
typedef struct { s32 u0, u4; s16 u8_, uA; s32 pC, p10; s16 u14, p16; s32 p18, u1C, u20, u24, u28, u2C; s16 u30, u32_, u34, u36, u38; } A;
typedef struct { s32 u0; s16 u4, u6; } B;
extern s32 D_80049A94;
extern u8 D_80049A99;
extern u8 D_80049A9A;
extern u8 D_80049A9B;
extern A D_80054C64;
extern B D_80054CA4;
extern u8 D_80054CF4[];
extern s32 D_80054D24[];
extern s32 D_80054D34[];
extern E D_80054D44[];
extern s32 D_80054EC4[];
void snd_run_clean_up(void);
void snd_shut_down(void);
void SpuInitMalloc(s32, u8 *);
void SpuStart(void);
void SpuInit(void);
void SpuSetVoiceAttr(A *);
void sys_register_cleanup(void (*)(void), s32);
s32 SpuSetCommonAttr(B *);

s32 snd_start_up(void) {
    s32 i;

    if (D_80049A9B != 0) {
        snd_shut_down();
    }
    if (D_80049A9A == 0) {
        SpuInit();
        D_80049A9A = 1;
    }
    SpuStart();
    SpuInitMalloc(4, D_80054CF4);
    for (i = 0; i < 24; i++) {
        D_80054D44[i].u7 = 1;
        D_80054D44[i].u8_ = 0;
        D_80054D44[i].u9 = 0xFF;
        D_80054D44[i].uC = 0;
        D_80054EC4[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        D_80054D24[i] = 0;
        D_80054D34[i] = 0;
    }
    D_80049A94 = 0;
    D_80054C64.u4 = 0x1FF93;
    D_80054C64.u0 = 0xFFFFFF;
    D_80054C64.u14 = 0x1000;
    D_80054C64.u8_ = 0;
    D_80054C64.uA = 0;
    D_80054C64.u1C = 0;
    D_80054C64.u20 = 0;
    D_80054C64.u24 = 1;
    D_80054C64.u28 = 1;
    D_80054C64.u2C = 3;
    D_80054C64.u30 = 0;
    D_80054C64.u32_ = 0;
    D_80054C64.u34 = 0;
    D_80054C64.u36 = 0;
    D_80054C64.u38 = 0xF;
    SpuSetVoiceAttr(&D_80054C64);
    if (D_80049A99 == 0) {
        D_80049A99 = 1;
        sys_register_cleanup(snd_run_clean_up, 0);
    }
    D_80054CA4.u0 = 3;
    D_80054CA4.u4 = 0x3FFF;
    D_80054CA4.u6 = 0x3FFF;
    SpuSetCommonAttr(&D_80054CA4);
    D_80049A9B = 1;
    return 1;
}
