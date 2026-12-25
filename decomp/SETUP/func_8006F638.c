/* menu_service_init - Prepares the menus of the service area and makes the main one the first to appear. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80077CAC;
extern s32 D_80077CB0;

void menu_service_init(void) {
    menu_reset_navigation();
    menu_service_build_main();
    menu_service_build_setup_page();
    menu_service_build_stage_page();
    D_80077CAC = 0;
    D_80077CB0 = menu_service_get_main();
}
