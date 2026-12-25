/* trk_get_stage_forecast - Gives the weather forecast shown to the player for a stage, which can differ from the weather that really comes. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050434;

void *trk_get_stage_forecast(s32 arg0) {
    return (__typeof__(D_80050434) *)((char *)&D_80050434 + (arg0 * 4));
}
