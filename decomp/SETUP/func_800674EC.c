/* menu_get_service_players_left - Tells how many players still have to finish in the service area, the current one included. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007BF70;

s32 menu_get_service_players_left(void) {
    return D_8007BF70;
}
