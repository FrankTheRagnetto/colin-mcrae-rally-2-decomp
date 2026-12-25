/* menu_get_controller_choice_page - Hands back the page where the player picks which controller to set up, so other pages can link to it or jump back to it. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_80099C64;

M2C_UNK *menu_get_controller_choice_page(void) {
    return &D_80099C64;
}
