/* menu_update_screen_position_page - Every moment the screen position page is open, lets the pad move the picture so it sits centred on the television. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_update_screen_position_page(void) {
    menu_adjust_screen_position();
}
