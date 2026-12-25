/* race_get_player_setup - Gives how the players share this race: alone, two at once, players taking turns, or a knock-out match. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_800DA348;

s32 race_get_player_setup(void) {
    return D_800DA348;
}
