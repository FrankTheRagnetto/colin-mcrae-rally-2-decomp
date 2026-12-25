/* menu_set_players_left - Sets how many players still have to choose their driver and car, normally all of them when the choosing starts. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_8009B588;

void menu_set_players_left(s8 arg0) {
    D_8009B588 = arg0;
}
