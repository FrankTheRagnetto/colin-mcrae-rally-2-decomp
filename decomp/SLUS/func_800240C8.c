/* race_get_championship_points - Tells how many championship points a competitor has. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { s16 lo, hi; } Fix;
typedef struct { Fix unk0[8]; Fix unk20[8]; } Unk80050640;
extern Unk80050640 D_80050640;

s16 race_get_championship_points(s32 arg0) {
    return D_80050640.unk20[arg0].hi;
}
