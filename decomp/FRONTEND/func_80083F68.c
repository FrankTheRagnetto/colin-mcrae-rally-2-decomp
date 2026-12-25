/* menu_leave_without_choice - Closes the menus without any of the three marks that say which part of the game comes next; it belongs to an empty page that nothing seems to open. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_leave_without_choice(void) {
    menu_request_exit(0, 0, 0);
}
