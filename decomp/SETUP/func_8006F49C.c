/* menu_service_build_setup_page - Builds the page where one chosen car set-up setting is changed; it returns to the service area's main menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK menu_skip_slider_update;
extern M2C_UNK D_8006DDB4;
extern M2C_UNK D_8006EA54;
extern M2C_UNK D_8007C200;
extern M2C_UNK D_8007C3D0;

void menu_service_build_setup_page(void) {
    menu_init_page(&D_8007C3D0, 0, -1, 0, &D_8007C200, 0, 1, 0, 1);
    menu_add_value_line(&D_8007C3D0, 0, -1, 0x65, 0, 0, 0, &D_8006EA54, 0);
    menu_set_page_hooks(&D_8007C3D0, 0, &menu_skip_slider_update, &D_8006DDB4, 0);
    menu_finish_page(&D_8007C3D0, 0);
}
