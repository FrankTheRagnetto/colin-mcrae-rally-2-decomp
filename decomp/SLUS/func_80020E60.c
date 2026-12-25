/* trk_get_prepared_rally - Tells for which rally the weather and car set-ups were last prepared, so that they are done once per rally. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_800504C1;

s8 trk_get_prepared_rally(void) {
    return D_800504C1;
}
