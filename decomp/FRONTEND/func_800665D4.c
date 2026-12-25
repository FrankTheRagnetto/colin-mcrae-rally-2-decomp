/* menu_get_elapsed_time - Tells how long the menus' stopwatch has been running, in hundredths of a second; one screen shows it as hours, minutes and seconds. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009A804;

s32 menu_get_elapsed_time(void) {
    return D_8009A804;
}
