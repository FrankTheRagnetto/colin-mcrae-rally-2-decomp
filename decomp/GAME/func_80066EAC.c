/* menu_choose_resume_race - Runs when the player picks the continue line of the pause menu: closes the menu and lets the race go on, with the music back up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_choose_resume_race(void) {
    menu_resume_race();
}
