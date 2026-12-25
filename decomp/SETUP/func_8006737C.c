/* menu_update_setup_screen - Runs one turn of the set-up screens: moves the opening animations, reads the player's choices in the menu, and turns and settles the car on show. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_update_setup_screen(void) {
    menu_start_setup_animations();
    menu_update_effects();
    menu_service_update();
    menu_animate_service_cars();
}
