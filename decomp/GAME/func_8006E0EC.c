/* race_get_reward_flags - Gives the list of rewards a player has just earned, such as a won car or an unlocked extra. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_800DA2F0;

s32 race_get_reward_flags(s32 arg0) {
    return *((__typeof__(D_800DA2F0) *)((char *)(__typeof__(D_800DA2F0) *)((char *)&D_800DA2F0 + (arg0 * 4))));
}
