/* menu_stop_showing_frames - Tells the menus to stop putting new frames on screen, used while a saved game is being loaded. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s8 D_80090E84;

void menu_stop_showing_frames(void) {
    D_80090E84 = 1;
}
