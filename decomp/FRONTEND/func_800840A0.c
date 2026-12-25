/* menu_open_rally_modes - When the rally game menu opens, sets the number of laps of the coming race to one. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_open_rally_modes(void) {
    race_set_lap_count(1);
}
