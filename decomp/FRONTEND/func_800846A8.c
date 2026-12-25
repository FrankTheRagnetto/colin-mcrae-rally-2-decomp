/* menu_link_card_page_back - Runs when the submenu line at the top of the two driver menus is chosen: tells the page about to open to come back to this menu afterwards. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"

void menu_link_card_page_back(s32 arg0) {
    M2C_FIELD(menu_get_load_driver_page(), s32 *, 8) = arg0;
}
