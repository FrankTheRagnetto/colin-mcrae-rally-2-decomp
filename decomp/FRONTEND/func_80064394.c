/* save_detach_player_profile - Frees one player's place: no profile is attached to it any more and it no longer counts as a human player. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
typedef struct { u32 f; u8 pad[0x2C]; } E; extern E D_8004E050[];

void save_detach_player_profile(s32 arg0) {
    u32 *temp_a1;
    u32 temp_a0;

    { E *p = D_8004E050; temp_a1 = (u32 *)((arg0 * 0x30) + (u32)p); }
    temp_a0 = *temp_a1;
    if (((temp_a0 >> 0x12) & 0xF) != 0xF) {
        *temp_a1 = (temp_a0 | 0x3C0000) & ~0x2000;
    }
}
