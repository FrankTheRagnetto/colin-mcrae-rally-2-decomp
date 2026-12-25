/* race_get_championship_place - Tells which place a competitor holds in the championship, counting from 0. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct {
    u8 pad0[0x10];
    s8 unk10[0x50];
    s8 unk60[1];
} Info;

extern Info D_80050640;

s8 race_get_championship_place(s32 arg0) {
    return D_80050640.unk10[arg0];
}
