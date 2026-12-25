/* menu_restart_wait_clock - Notes the present time as the starting point for measuring how long a menu screen has been showing. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8004DA14;

void menu_restart_wait_clock(void) {
    D_8004DA14 = sys_get_clock_hundredths();
}
