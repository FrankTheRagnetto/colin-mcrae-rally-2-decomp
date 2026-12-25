/* menu_update_controller_options - Keeps the controller settings page titled with the controller's number, and returns to the choice page if the controller is unplugged or swapped for another kind. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_80090980;
extern M2C_UNK D_80090984;
extern s32 D_80090A84;

void menu_update_controller_options(M2C_UNK **arg0) {
    if (pad_get_type(D_80090980) != D_80090A84) {
        menu_request_page(menu_get_controller_choice_page());
    }
    *arg0 = &D_80090984;
}
