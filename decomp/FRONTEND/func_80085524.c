/* menu_get_main_choice_change_time - Tells when the main menu selection last changed, so its pictures can be timed from that moment. */
typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;
#define NULL 0
#include "m2c_macros.h"
extern s32 D_8009AF54;

s32 menu_get_main_choice_change_time(void) {
    return D_8009AF54;
}
