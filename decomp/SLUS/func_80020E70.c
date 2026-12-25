/* trk_set_prepared_rally - Remembers for which rally the weather and car set-ups have been prepared; minus one means none yet. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800504C1;

void trk_set_prepared_rally(s8 arg0) {
    D_800504C1 = arg0;
}
