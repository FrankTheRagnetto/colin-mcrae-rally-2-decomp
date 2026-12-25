/* menu_set_service_players_left - Sets how many players still have to finish in the service area, which also decides whose turn it is. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8007BF70;

void menu_set_service_players_left(s32 arg0) {
    D_8007BF70 = arg0;
}
