/* menu_get_page_after_profile_setup - Tells which menu page to open once a new player profile has been filled in and saved. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF5C;

s32 menu_get_page_after_profile_setup(void) {
    return D_8009AF5C;
}
