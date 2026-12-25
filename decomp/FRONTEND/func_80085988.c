/* menu_set_page_after_name - Notes which menu page to open once the player has finished typing a driver name. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF58;

void menu_set_page_after_name(s32 arg0) {
    D_8009AF58 = arg0;
}
