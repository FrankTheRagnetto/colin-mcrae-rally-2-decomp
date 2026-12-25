/* save_store_first_player_profile - Saves the first player's profile to the memory card when that line of the profile menu is confirmed. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void save_store_first_player_profile(void) {
    save_update_player_profile(0);
}
