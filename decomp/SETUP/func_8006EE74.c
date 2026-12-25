/* menu_toggle_stage_picture - When the player confirms a stage in the service area, enlarges its picture, or shrinks it back. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_toggle_stage_picture(void) {
    menu_map_start_zoom(0, 0);
}
