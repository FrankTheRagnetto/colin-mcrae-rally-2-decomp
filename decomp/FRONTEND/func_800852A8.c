/* menu_get_players_left - Tells how many players still have their turn to come in the driver and car screens; the screens subtract it from the player count to know whose turn it is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B588;

u8 menu_get_players_left(void) {
    return D_8009B588;
}
