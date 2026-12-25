/* menu_update_main_menu - Runs the main menu each tick: slides the title, animates the background, and after about 30 seconds without a button starts the self-playing demo. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF68;

void menu_update_main_menu(void) {
    s32 temp_s0;

    menu_slide_title(menu_get_main_menu_strip());
    menu_update_main_animation();
    temp_s0 = sys_get_clock_hundredths();
    if (pad_get_any_buttons_held() != 0) {
        D_8009AF68 = sys_get_clock_hundredths();
    }
    if ((temp_s0 - D_8009AF68) >= 0xBEB) {
        sys_set_attract_demo(1);
        menu_request_page(menu_get_start_race_page());
    }
}
