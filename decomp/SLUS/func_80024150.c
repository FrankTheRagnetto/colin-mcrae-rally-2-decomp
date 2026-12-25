/* race_set_championship_points - Puts back a competitor's championship points from the saved driver list. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80050640;

void race_set_championship_points(s32 arg0, s32 arg1) {
    ((struct { u8 p[32]; s32 a[1]; } *)&D_80050640)->a[arg0] = (s32) (arg1 << 0x10);
}
