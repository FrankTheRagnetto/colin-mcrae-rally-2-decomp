/* menu_get_service_player - Tells which player is working in the service area now, counting from 0. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007BF70;

s32 menu_get_service_player(void) {
    return (race_get_player_count() & 0xFF) - D_8007BF70;
}
