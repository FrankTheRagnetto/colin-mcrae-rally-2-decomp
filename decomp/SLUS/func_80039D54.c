/* snd_stop_music_on_restart - Stops the disc music when a race is restarted: silences it, takes the drive out of music mode and cancels any repeat. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8004A01C;
extern u8 D_8004A028;
extern s8 D_8004A029;
extern M2C_UNK D_8005A05C;
extern M2C_UNK func_80039984;

void snd_stop_music_on_restart(void) {
    s32 temp_v0;

    if (D_8004A028 != 0) {
        temp_v0 = CdReadyCallback(0);
        if (temp_v0 != &func_80039984) {
            CdReadyCallback(temp_v0);
        }
        M2C_FIELD(&D_8005A05C, s32 *, 0) = 0x2C0;
        M2C_FIELD(&D_8005A05C, s32 *, 0x18) = 1;
        M2C_FIELD(&D_8005A05C, s16 *, 0x10) = 0;
        M2C_FIELD(&D_8005A05C, s16 *, 0x12) = 0;
        SpuSetCommonAttr(&D_8005A05C);
        D_8004A01C &= 0x80;
        CdControlB(0xE, &D_8004A01C, 0);
    }
    D_8004A028 = 0;
    D_8004A029 = 0;
}
