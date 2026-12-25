/* menu_get_main_page - Gives access to the main menu page, the root of all the others. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern M2C_UNK D_8009B75C;

M2C_UNK *menu_get_main_page(void) {
    return &D_8009B75C;
}
