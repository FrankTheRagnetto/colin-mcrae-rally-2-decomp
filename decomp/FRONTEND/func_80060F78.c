/* menu_stub_always_no - Always answers «no»; asked once when the menus open for the first time, and the answer only selects an option of the menu set-up. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
s32 menu_stub_always_no(void) {
    return 0;
}
