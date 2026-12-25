/* trk_get_forecast_fog_flag - Finds a second mark per stage which, when set, makes the forecast screen show one special value instead of the normal weather; the menus only ever set it to no. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_80050498[];

void *trk_get_forecast_fog_flag(s32 arg0) {
    return arg0 + D_80050498;
}
