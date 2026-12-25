/* menu_get_page_after_initials - Tells which page to open once the player has finished typing the driver's three initials. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF58;

s32 menu_get_page_after_initials(void) {
    return D_8009AF58;
}
