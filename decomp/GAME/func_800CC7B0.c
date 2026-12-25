/* race_get_player_position_at_split - Gives a player's place in the rally standings at a chosen timing point of the stage. */
#include "m2c_macros.h"
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
typedef struct { u8 pad[4]; s8 a[0xB0]; s8 b[1][16]; } T;
extern T D_800E26EC;
s8 race_get_player_position_at_split(s32 arg0, s32 arg1) {
    return D_800E26EC.b[arg1][D_800E26EC.a[arg0]];
}
