/* menu_is_extra_entry_open - Tells whether the hidden extra entry of the main menu has been earned. (a best reading, not sure) */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern u32 D_8004C664;

s32 menu_is_extra_entry_open(void) {
    return ((u32) D_8004C664 >> 0x16) & 1;
}
