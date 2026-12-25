/* menu_get_first_page - Picks the page the menus open on: the language choice if no language has been chosen yet, otherwise the main menu. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u8 D_8009B58C[];
extern u8 D_8009B75C[];

u8 *menu_get_first_page(void) {
    if ((text_get_language() & 0xFF) == 6) {
        return D_8009B58C;
    }
    return D_8009B75C;
}
