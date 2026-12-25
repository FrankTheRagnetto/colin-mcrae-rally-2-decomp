/* snd_set_master_volume - Sets the overall loudness of everything the sound chip plays, from silent to full. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 mask; s16 left, right; } SpuAttr;
extern SpuAttr D_80054CA4;

void snd_set_master_volume(s32 arg0) {
    s32 vol;

    if (arg0 < 0) {
        arg0 = 0;
    }
    if (arg0 > 0x10000) {
        arg0 = 0x10000;
    }
    vol = (arg0 * 0x3FFF) >> 0x10;
    D_80054CA4.mask = 3;
    D_80054CA4.left = vol;
    D_80054CA4.right = vol;
    SpuSetCommonAttr(&D_80054CA4);
}
